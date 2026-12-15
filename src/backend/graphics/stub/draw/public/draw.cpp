#include "../../private.h"

namespace ryo {
    void Renderer::drawPassBegin(RenderTarget* renderTarget, const Color* clearColor) {}
    void Renderer::drawPassEnd() {}

    bool Renderer::drawRectColor(const Color& color, const Matrix4& matrix, const DrawSettings* settings) const {return true;}
    bool Renderer::drawRectTexture(const Texture& texture, SamplerType samplerType, const Color& color, const Matrix4& matrix, const DrawSettings* settings) const {return true;}
    bool Renderer::drawMeshTexture(const Buffer& vertexBuffer, const Buffer& indexBuffer, uint32_t indexCount, const Texture& texture, SamplerType samplerType, const Color& color, const Matrix4& matrix, const DrawSettings* settings) const {return true;}
}