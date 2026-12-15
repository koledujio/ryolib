#include "../private.h"

#include <cstdlib>

namespace ryo {
    static bool _stencilCommandAdd(InternalStencil* stencil, StencilCommand command) {
        if (stencil->commandCount >= stencil->commandCapacity) {
            const size_t newCapacity = stencil->commandCapacity == 0 ? 8 : stencil->commandCapacity + 8;

            StencilCommand* newCommands = static_cast<StencilCommand*>(realloc(stencil->commands, sizeof(StencilCommand) * newCapacity));

            if (!newCommands)
                return false;

            stencil->commands = newCommands;
            stencil->commandCapacity = newCapacity;
        }

        stencil->commands[stencil->commandCount++] = command;

        return true;
    }

    static void _stencilDestroy(InternalStencil* stencil) {
        if (!stencil)
            return;

        if (stencil->commands)
            free(stencil->commands);

        delete stencil;
    }

    Stencil::Stencil(const Renderer& renderer) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");

        InternalStencil* intern = new InternalStencil;
        intern->renderer = renderer.m_internal;
        intern->commands = nullptr;
        intern->commandCount = 0;
        intern->commandCapacity = 0;

        m_internal = intern;
    }

    Stencil::~Stencil() {
        _stencilDestroy(m_internal);
    }

    Stencil::Stencil(Stencil&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Stencil& Stencil::operator=(Stencil&& other) {
        if (&other == this)
            return *this;

        _stencilDestroy(m_internal);

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Stencil::valid() const {
        return (m_internal != nullptr);
    }

    bool Stencil::clear() {
        RYO_ENSURE(valid(), false, "Invalid stencil");

        m_internal->commandCount = 0;

        return true;
    }

    bool Stencil::empty() const {
        RYO_ENSURE(valid(), true, "Invalid stencil");

        return m_internal->commandCount == 0;
    }
    
    bool Stencil::drawRectangle(const Matrix4& matrix, const Camera* camera) {
        RYO_ENSURE(valid(), false, "Invalid stencil");

        StencilCommand cmd = {};
        cmd.shape = _STENCIL_SHAPE_RECTANGLE;
        cmd.matrix = matrix;
        cmd.radius = 0.0f;
        if (camera) {
            cmd.camera = *camera;
            cmd.hasCamera = true;
        }

        return _stencilCommandAdd(m_internal, cmd);
    }

    bool Stencil::drawRoundedRectangle(const Matrix4& matrix, float radius, const Camera* camera) {
        RYO_ENSURE(valid(), false, "Invalid stencil");

        StencilCommand cmd = {};
        cmd.shape = _STENCIL_SHAPE_ROUNDED_RECTANGLE;
        cmd.matrix = matrix;
        cmd.radius = radius;
        if (camera) {
            cmd.camera = *camera;
            cmd.hasCamera = true;
        }

        return _stencilCommandAdd(m_internal, cmd);
    }

    bool Stencil::drawOval(const Matrix4& matrix, const Camera* camera) {
        RYO_ENSURE(valid(), false, "Invalid stencil");

        StencilCommand cmd = {};
        cmd.shape = _STENCIL_SHAPE_OVAL;
        cmd.matrix = matrix;
        cmd.radius = 0.0f;
        if (camera) {
            cmd.camera = *camera;
            cmd.hasCamera = true;
        }

        return _stencilCommandAdd(m_internal, cmd);
    }
}