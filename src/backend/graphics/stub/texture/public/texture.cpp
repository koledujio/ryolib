#include "../../private.h"

namespace ryo {
    Texture::Texture(const Renderer& renderer, TextureDesc desc) {}

    Texture::Texture(InternalTexture* m_internal) {}

    Texture::~Texture() {}

    Texture::Texture(Texture&&) {}

    Texture& Texture::operator=(Texture&&) {return *this;}

    bool Texture::valid() const {return true;}

    bool Texture::update(const void* pixels, unsigned int bytesPerRow) {return true;}

    bool Texture::updateRegion(unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, unsigned int bytesPerRow) {return true;}
}
