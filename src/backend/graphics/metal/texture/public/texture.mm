#include "../../private.h"

#include <cstring>

namespace ryo {
    MTLPixelFormat _metal_format(ryo::TexturePixelFormat format) {
        if (format == ryo::TEXTURE_PIXEL_FORMAT_RGBA8_UNORM)
            return MTLPixelFormatRGBA8Unorm;
        if (format == ryo::TEXTURE_PIXEL_FORMAT_BGRA8_UNORM)
            return MTLPixelFormatBGRA8Unorm;
        return MTLPixelFormatInvalid;
    }

    bool _upload(id<MTLTexture> texture, unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, size_t bytesPerRow) {
        if (!texture) {
            ryo::error_set("Invalid texture");
            return false;
        }

        MTLRegion region = MTLRegionMake2D(x, y, width, height);
        [texture replaceRegion:region mipmapLevel:0 withBytes:pixels bytesPerRow:bytesPerRow];
        return true;
    }

    void _release(ryo::InternalTexture* texture) {
        if (!texture)
            return;

        if (texture->texture)
            [texture->texture release];

        delete texture;
    }

    Texture::Texture(const Renderer& renderer, TextureDesc desc) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer handle");
        RYO_ENSURE_VOID(!renderer.internal->inFrame, "Renderer is in a frame");
        RYO_ENSURE_VOID(desc.width > 0 && desc.height > 0, "Invalid dimensions");
        RYO_ENSURE_VOID(desc.initialPixels != nullptr || desc.updatable, "Initial pixels are required for immutable textures");

        MTLPixelFormat format = _metal_format(desc.format);
        if (format == MTLPixelFormatInvalid) {
            error_set("Unsupported texture pixel format");
            return;
        }

        const size_t tightPitch = static_cast<size_t>(desc.width) * 4;
        const size_t sourcePitch = desc.bytesPerRow != 0 ? static_cast<size_t>(desc.bytesPerRow) : tightPitch;
        RYO_ENSURE_VOID(sourcePitch >= tightPitch && sourcePitch % 4 == 0, "Invalid bytesPerRow");

        MTLTextureDescriptor* textureDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:desc.width height:desc.height mipmapped:NO];
        id<MTLTexture> mtlTexture = [renderer.internal->device newTextureWithDescriptor:textureDesc];
        if (!mtlTexture) {
            error_set("Failed to create Metal texture");
            return;
        }

        if (desc.initialPixels && !_upload(mtlTexture, 0, 0, desc.width, desc.height, desc.initialPixels, sourcePitch)) {
            [mtlTexture release];
            return;
        }

        InternalTexture* intern = new InternalTexture;
        intern->texture = mtlTexture;
        intern->renderer = renderer.internal;
        intern->format = format;
        intern->width = static_cast<int>(desc.width);
        intern->height = static_cast<int>(desc.height);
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
        return internal != nullptr && internal->texture != nil;
    }

    bool Texture::update(const void* pixels, unsigned int bytesPerRow) {
        RYO_ENSURE(internal && internal->updatable, false, "Texture is not updatable");
        return update_region(0, 0, static_cast<unsigned int>(internal->width), static_cast<unsigned int>(internal->height), pixels, bytesPerRow);
    }

    bool Texture::update_region(unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, unsigned int bytesPerRow) {
        RYO_ENSURE(internal && internal->updatable, false, "Texture is not updatable");
        RYO_ENSURE(pixels != nullptr, false, "Pixels pointer is null");
        RYO_ENSURE(width > 0 && height > 0, false, "Invalid region dimensions");

        const unsigned int textureWidth = static_cast<unsigned int>(internal->width);
        const unsigned int textureHeight = static_cast<unsigned int>(internal->height);
        RYO_ENSURE(x <= textureWidth && width <= textureWidth - x
                && y <= textureHeight && height <= textureHeight - y, false, "Region is outside the texture");
        RYO_ENSURE(internal->renderer, false, "Invalid renderer");

        const size_t tightPitch = static_cast<size_t>(width) * 4;
        const size_t sourcePitch = bytesPerRow != 0 ? static_cast<size_t>(bytesPerRow) : tightPitch;
        RYO_ENSURE(sourcePitch >= tightPitch && sourcePitch % 4 == 0, false, "Invalid bytesPerRow");

        return _upload(internal->texture, x, y, width, height, pixels, sourcePitch);
    }
}
