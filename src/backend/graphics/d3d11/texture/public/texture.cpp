#include "../../private.h"

#include <cstring>
#include <new>

namespace ryo {
    bool _upload(const ryo::InternalTexture& texture) {
        if (!texture.renderer || !texture.renderer->context) {
            ryo::errorSet("Invalid renderer");
            return false;
        }

        D3D11_MAPPED_SUBRESOURCE mapped{};
        HRESULT hr = texture.renderer->context->Map(
            texture.texture, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped
        );
        if (FAILED(hr)) {
            ryo::errorSet("Failed to map texture HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            return false;
        }

        const size_t tightPitch = static_cast<size_t>(texture.width) * 4;
        uint8_t* dst = static_cast<uint8_t*>(mapped.pData);
        for (int y = 0; y < texture.height; ++y) {
            std::memcpy(
                dst + static_cast<size_t>(y) * mapped.RowPitch,
                texture.shadow + static_cast<size_t>(y) * tightPitch,
                tightPitch
            );
        }

        texture.renderer->context->Unmap(texture.texture, 0);
        return true;
    }

    void _release(ryo::InternalTexture* texture) {
        if (!texture)
            return;

        delete[] texture->shadow;
        if (texture->srv)
            texture->srv->Release();
        if (texture->texture)
            texture->texture->Release();
        delete texture;
    }

    Texture::Texture(const Renderer& renderer, TextureDesc desc) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!renderer.m_internal->inFrame, "Renderer is in a frame");
        RYO_ENSURE_VOID(desc.width > 0 && desc.height > 0, "Invalid dimensions");
        RYO_ENSURE_VOID(desc.initialPixels != nullptr || desc.updatable, "Initial pixels are required for immutable textures");

        DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;
        if (desc.format == TEXTURE_PIXEL_FORMAT_BGRA8_UNORM) {
            format = DXGI_FORMAT_B8G8R8A8_UNORM;
        } else if (desc.format != TEXTURE_PIXEL_FORMAT_RGBA8_UNORM) {
            errorSet("Unsupported texture pixel format");
            return;
        }

        const size_t tightPitch = static_cast<size_t>(desc.width) * 4;
        const unsigned int sourcePitch = desc.bytesPerRow != 0 ? desc.bytesPerRow : static_cast<unsigned int>(tightPitch);
        RYO_ENSURE_VOID(sourcePitch >= tightPitch && sourcePitch % 4 == 0, "Invalid bytesPerRow");

        D3D11_TEXTURE2D_DESC textureDesc = {};
        textureDesc.Width = desc.width;
        textureDesc.Height = desc.height;
        textureDesc.MipLevels = 1;
        textureDesc.ArraySize = 1;
        textureDesc.Format = format;
        textureDesc.SampleDesc.Count = 1;
        textureDesc.SampleDesc.Quality = 0;
        textureDesc.Usage = desc.updatable ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
        textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        textureDesc.CPUAccessFlags = desc.updatable ? D3D11_CPU_ACCESS_WRITE : 0;
        textureDesc.MiscFlags = 0;

        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem = desc.initialPixels;
        initData.SysMemPitch = desc.initialPixels ? sourcePitch : 0;
        initData.SysMemSlicePitch = 0;

        ID3D11Texture2D* tex = nullptr;
        HRESULT hr = renderer.m_internal->device->CreateTexture2D(&textureDesc, desc.initialPixels ? &initData : nullptr, &tex);
        if (FAILED(hr)) {
            errorSet("Failed to create Texture2D HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            return;
        }

        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
        srvDesc.Format = format;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MostDetailedMip = 0;
        srvDesc.Texture2D.MipLevels = 1;

        ID3D11ShaderResourceView* srv = nullptr;
        hr = renderer.m_internal->device->CreateShaderResourceView(tex, &srvDesc, &srv);
        if (FAILED(hr)) {
            errorSet("Failed to create shader resource view HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            tex->Release();
            return;
        }

        InternalTexture* intern = new InternalTexture;
        intern->texture = tex;
        intern->srv = srv;
        intern->renderer = renderer.m_internal;
        intern->format = format;
        intern->width = static_cast<int>(desc.width);
        intern->height = static_cast<int>(desc.height);
        intern->updatable = desc.updatable;

        if (desc.updatable) {
            intern->shadow = new (std::nothrow) uint8_t[tightPitch * desc.height];
            if (!intern->shadow) {
                errorSet("Failed to allocate texture shadow buffer");
                _release(intern);
                return;
            }

            if (desc.initialPixels) {
                const uint8_t* src = static_cast<const uint8_t*>(desc.initialPixels);
                for (unsigned int y = 0; y < desc.height; ++y) {
                    std::memcpy(
                        intern->shadow + static_cast<size_t>(y) * tightPitch,
                        src + static_cast<size_t>(y) * sourcePitch,
                        tightPitch
                    );
                }
            } else {
                std::memset(intern->shadow, 0, tightPitch * desc.height);
            }
        }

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
        return m_internal != nullptr && m_internal->srv != nullptr && m_internal->texture != nullptr;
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
        const unsigned int sourcePitch = bytesPerRow != 0 ? bytesPerRow : static_cast<unsigned int>(tightPitch);
        RYO_ENSURE(sourcePitch >= tightPitch && sourcePitch % 4 == 0, false, "Invalid bytesPerRow");

        const size_t texturePitch = static_cast<size_t>(m_internal->width) * 4;
        const uint8_t* src = static_cast<const uint8_t*>(pixels);
        for (unsigned int row = 0; row < height; ++row) {
            std::memcpy(
                m_internal->shadow + (static_cast<size_t>(y + row) * texturePitch) + x * 4,
                src + static_cast<size_t>(row) * sourcePitch,
                tightPitch
            );
        }

        return _upload(*m_internal);
    }
}
