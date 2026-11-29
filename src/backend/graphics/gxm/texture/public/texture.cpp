#include "../../private.h"

#include <cstring>

namespace ryo {
    SceGxmTextureFormat _gxm_format(ryo::TexturePixelFormat format) {
        if (format == ryo::TEXTURE_PIXEL_FORMAT_RGBA8_UNORM)
            return SCE_GXM_TEXTURE_FORMAT_A8B8G8R8;
        if (format == ryo::TEXTURE_PIXEL_FORMAT_BGRA8_UNORM)
            return SCE_GXM_TEXTURE_FORMAT_A8R8G8B8;
        return static_cast<SceGxmTextureFormat>(0);
    }

    void _finish(const ryo::InternalTexture& texture) {
        if (!texture.renderer || !texture.renderer->valid() || !texture.renderer->internal || !texture.renderer->internal->context)
            return;

        sceGxmFinish(texture.renderer->internal->context);
    }

    void _copy_rows(uint8_t* dst, uint32_t dstPitch, const uint8_t* src, uint32_t srcPitch, uint32_t width, uint32_t height) {
        const uint32_t rowSize = width * 4;
        for (uint32_t y = 0; y < height; ++y)
            memcpy(dst + static_cast<size_t>(y) * dstPitch, src + static_cast<size_t>(y) * srcPitch, rowSize);
    }

    void _release(ryo::InternalTexture* texture) {
        if (!texture)
            return;

        if (texture->mem != nullptr && texture->memId >= 0) {
            _finish(*texture);
            _memory_free_gpu(texture->mem, texture->memId);
        }

        delete texture;
    }

    Texture::Texture(const Renderer& renderer, TextureDesc desc) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!renderer.internal->inFrame, "Renderer is in a frame");
        RYO_ENSURE_VOID(desc.width > 0 && desc.height > 0, "Invalid dimensions");
        RYO_ENSURE_VOID(desc.initialPixels != nullptr || desc.updatable, "Initial pixels are required for immutable textures");

        const SceGxmTextureFormat format = _gxm_format(desc.format);
        if (format == static_cast<SceGxmTextureFormat>(0)) {
            error_set("Unsupported texture pixel format");
            return;
        }

        const uint32_t tightPitch = desc.width * 4;
        const unsigned int sourcePitch = desc.bytesPerRow != 0 ? desc.bytesPerRow : tightPitch;
        RYO_ENSURE_VOID(sourcePitch >= tightPitch && sourcePitch % 4 == 0, "Invalid bytesPerRow");

        const uint32_t alignedWidth = (desc.width + 7) & ~7u;
        const uint32_t stride = alignedWidth * 4;
        const size_t size = static_cast<size_t>(stride) * desc.height;

        void* mem = nullptr;
        SceUID memId = -1;

        if (!_memory_alloc_gpu_rw("texture", size, _MEMORY_TYPE_UNCACHE, mem, memId)) {
            error_set("Failed to allocate gpu memory: %s", error_get());
            if (mem)
                _memory_free_gpu(mem, memId);
            return;
        }

        if (desc.initialPixels) {
            _copy_rows(
                static_cast<uint8_t*>(mem), stride,
                static_cast<const uint8_t*>(desc.initialPixels), sourcePitch,
                desc.width, desc.height
            );
        }

        SceGxmTexture texture;
        int result = sceGxmTextureInitLinearStrided(&texture, mem, format, desc.width, desc.height, stride);
        if (result < 0) {
            _memory_free_gpu(mem, memId);
            error_set("sceGxmTextureInitLinearStrided failed 0x%08X", result);
            return;
        }

        InternalTexture* intern = new InternalTexture;
        intern->renderer = &renderer;
        intern->texture = texture;
        intern->format = format;
        intern->mem = mem;
        intern->memId = memId;
        intern->width = desc.width;
        intern->height = desc.height;
        intern->stride = stride;
        intern->updatable = desc.updatable;

        internal = intern;
    }

    Texture::Texture(InternalTexture* intern) {
        internal = intern;
    }

    Texture::~Texture() {
        _release(internal);
    }

    Texture::Texture(Texture&& other) : internal(other.internal) {
        other.internal = nullptr;
    }

    Texture& Texture::operator=(Texture&& other) {
        if (this == &other)
            return *this;

        _release(internal);
        internal = other.internal;
        other.internal = nullptr;

        return *this;
    }

    bool Texture::valid() const {
        return internal != nullptr && internal->mem != nullptr;
    }

    bool Texture::update(const void* pixels, unsigned int bytesPerRow) {
        RYO_ENSURE(internal && internal->updatable, false, "Texture is not updatable");
        return update_region(0, 0, internal->width, internal->height, pixels, bytesPerRow);
    }

    bool Texture::update_region(unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, unsigned int bytesPerRow) {
        RYO_ENSURE(internal && internal->updatable, false, "Texture is not updatable");
        RYO_ENSURE(pixels != nullptr, false, "Pixels pointer is null");
        RYO_ENSURE(width > 0 && height > 0, false, "Invalid region dimensions");
        RYO_ENSURE(x <= internal->width && width <= internal->width - x
                && y <= internal->height && height <= internal->height - y, false, "Region is outside the texture");
        RYO_ENSURE(internal->renderer && internal->renderer->valid() && internal->renderer->internal, false, "Invalid renderer");

        const uint32_t tightPitch = width * 4;
        const unsigned int sourcePitch = bytesPerRow != 0 ? bytesPerRow : tightPitch;
        RYO_ENSURE(sourcePitch >= tightPitch && sourcePitch % 4 == 0, false, "Invalid bytesPerRow");

        _finish(*internal);
        _copy_rows(
            static_cast<uint8_t*>(internal->mem) + static_cast<size_t>(y) * internal->stride + x * 4,
            internal->stride,
            static_cast<const uint8_t*>(pixels),
            sourcePitch,
            width,
            height
        );

        return true;
    }
}
