#include "../../private.h"

#include "ryolib/graphics/stencil.h"

namespace ryo {
    Stencil::Stencil(const Renderer &renderer) {

    }

    Stencil::~Stencil() {

    }

    Stencil::Stencil(Stencil &&) {

    }

    Stencil& Stencil::operator=(Stencil &&) {
        return *this;
    }

    bool Stencil::valid() const {
        return true;
    }

    bool Stencil::clear() {
        return true;
    }

    bool Stencil::empty() const {
        return true;
    }

    bool Stencil::drawRectangle(const Matrix4 &matrix, const Camera *camera) {
        return true;
    }

    bool Stencil::drawRoundedRectangle(const Matrix4 &matrix, float radius, const Camera *camera) {
        return true;
    }

    bool Stencil::drawOval(const Matrix4 &matrix, const Camera *camera) {
        return true;
    }
}
