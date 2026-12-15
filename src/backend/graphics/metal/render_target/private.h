#include "../private.h"

namespace ryo {
    id<MTLTexture> _renderTargetCreateColorTexture(id<MTLDevice> device, int width, int height);
    id<MTLTexture> _renderTargetCreateDepthTexture(id<MTLDevice> device, int width, int height);
}