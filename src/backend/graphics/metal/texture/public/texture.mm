#include "../../private.h"

#include <cstring>

namespace ryo {
    MTLPixelFormat _metalFormat(ryo::TexturePixelFormat format) {
        if (format == ryo::TEXTURE_PIXEL_FORMAT_RGBA8_UNORM)
            return MTLPixelFormatRGBA8Unorm;
        if (format == ryo::TEXTURE_PIXEL_FORMAT_BGRA8_UNORM)
            return MTLPixelFormatBGRA8Unorm;
        return MTLPixelFormatInvalid;
    }

    bool _upload(id<MTLTexture> texture, unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, size_t bytesPerRow) {
        if (!texture) {
            ryo::errorSet("Invalid texture");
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
        RYO_ENSURE_VOID(!renderer.m_internal->inFrame, "Renderer is in a frame");
        RYO_ENSURE_VOID(desc.width > 0 && desc.height > 0, "Invalid dimensions");
        RYO_ENSURE_VOID(desc.initialPixels != nullptr || desc.updatable, "Initial pixels are required for immutable textures");

        MTLPixelFormat format = _metalFormat(desc.format);
        if (format == MTLPixelFormatInvalid) {
            errorSet("Unsupported texture pixel format");
            return;
        }

        const size_t tightPitch = static_cast<size_t>(desc.width) * 4;
        const size_t sourcePitch = desc.bytesPerRow != 0 ? static_cast<size_t>(desc.bytesPerRow) : tightPitch;
        RYO_ENSURE_VOID(sourcePitch >= tightPitch && sourcePitch % 4 == 0, "Invalid bytesPerRow");

        MTLTextureDescriptor* textureDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:desc.width height:desc.height mipmapped:NO];
        id<MTLTexture> mtlTexture = [renderer.m_internal->device newTextureWithDescriptor:textureDesc];
        if (!mtlTexture) {
            errorSet("Failed to create Metal texture");
            return;
        }

        if (desc.initialPixels && !_upload(mtlTexture, 0, 0, desc.width, desc.height, desc.initialPixels, sourcePitch)) {
            [mtlTexture release];
            return;
        }

        InternalTexture* intern = new InternalTexture;
        intern->texture = mtlTexture;
        intern->renderer = renderer.m_internal;
        intern->format = format;
        intern->width = static_cast<int>(desc.width);
        intern->height = static_cast<int>(desc.height);
        intern->updatable = desc.updatable;

        m_internal = intern;
    }

    Texture::Texture(InternalTexture* intern) {
        m_internal = intern;
    }

    Texture::~Texture() {
        _release(m_internal);
    }

    Texture::Texture(Texture&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Texture& Texture::operator=(Texture&& other) {
        if (this == &other)
            return *this;

        _release(m_internal);
        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Texture::valid() const {
        return m_internal != nullptr && m_internal->texture != nil;
    }

    bool Texture::update(const void* pixels, unsigned int bytesPerRow) {
        RYO_ENSURE(m_internal && m_internal->updatable, false, "Texture is not updatable");
        return updateRegion(0, 0, static_cast<unsigned int>(m_internal->width), static_cast<unsigned int>(m_internal->height), pixels, bytesPerRow);
    }

    bool Texture::updateRegion(unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, unsigned int bytesPerRow) {
        RYO_ENSURE(m_internal && m_internal->updatable, false, "Texture is not updatable");
        RYO_ENSURE(pixels != nullptr, false, "Pixels pointer is null");
        RYO_ENSURE(width > 0 && height > 0, false, "Invalid region dimensions");

        const unsigned int textureWidth = static_cast<unsigned int>(m_internal->width);
        const unsigned int textureHeight = static_cast<unsigned int>(m_internal->height);
        RYO_ENSURE(x <= textureWidth && width <= textureWidth - x
                && y <= textureHeight && height <= textureHeight - y, false, "Region is outside the texture");
        RYO_ENSURE(m_internal->renderer, false, "Invalid renderer");

        const size_t tightPitch = static_cast<size_t>(width) * 4;
        const size_t sourcePitch = bytesPerRow != 0 ? static_cast<size_t>(bytesPerRow) : tightPitch;
        RYO_ENSURE(sourcePitch >= tightPitch && sourcePitch % 4 == 0, false, "Invalid bytesPerRow");

        return _upload(m_internal->texture, x, y, width, height, pixels, sourcePitch);
    }
}
