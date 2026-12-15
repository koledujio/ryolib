#include "../private.h"

namespace ryo {
    bool Renderer::drawRectColor(const Color& color, const Matrix4& matrix, const DrawSettings* settings) const {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        Matrix4 mvp = matrix;
        if (settings && settings->camera) {
            int width = 0, height = 0;
            _drawGetTargetSize(*m_internal, width, height);
            mvp = _drawComputeCameraVp(*settings->camera, (float)width / (float)height) * matrix;
        }
        Matrix4 mvpTransposed = mvp.transpose();

        float col[4] = {color.r, color.g, color.b, color.a};

        const Pipeline& pipeline = settings && settings->pipelineOverride
            ? *settings->pipelineOverride
            : *m_internal->defaultColorPipeline;

        DrawCall call{
            pipeline,
            *m_internal->quadVertexBuffer,
            sizeof(PositionVertex),
            *m_internal->quadIndexBuffer,
            6,
            nullptr,
            nullptr,
            0,
            mvpTransposed.m,
            sizeof(Matrix4),
            col,
            sizeof(col),
            settings ? settings->cullMode : CULL_MODE_NONE,
            settings ? settings->windingOrder : WINDING_ORDER_COUNTER_CLOCKWISE,
            settings ? settings->fillMode : FILL_MODE_SOLID,
            settings ? settings->depthMode : DEPTH_MODE_READ_WRITE,
            settings ? settings->stencil : nullptr
        };

        return drawEx(call);
    }
}