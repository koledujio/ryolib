#include "../../private.h"

namespace ryo {
    Renderer::Renderer(const RendererConfig& config) {}
    Renderer::Renderer(const RendererConfig& config, const Renderer& renderer) {}
    Renderer::~Renderer() {}

    Renderer::Renderer(Renderer&&) {}
    Renderer& Renderer::operator=(Renderer&&) {return *this;}

    bool Renderer::valid() const {return true;}

    bool Renderer::resize(unsigned int width, unsigned int height) {return true;}
    bool Renderer::sizeGet(unsigned int& outWidth, unsigned int& outHeight) const {outWidth = 1000; outHeight = 1000; return true;}
    bool Renderer::contentScaleGet(float &outScale) {return 1.0f;}
    bool Renderer::contentScaleSet(float scale) {return true;}
    bool Renderer::vsyncGet(bool& outEnabled) const {outEnabled = true; return true;}
    bool Renderer::vsyncSet(bool enabled) {return enabled;}

    const Pipeline& Renderer::pipelineBuiltinGet(BuiltinPipeline builtinPipeline) const {
        static const Pipeline invalidPipeline;

        return invalidPipeline;
    }
}