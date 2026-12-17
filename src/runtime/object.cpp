#include "private.h"

#include "ryolib/runtime/object.h"

namespace ryo {
    Object::Object() {
        m_control = new ObjectControl(this, performSuicide);
    }

    ObjectControl* Object::getControl() const {
        return m_control;
    }

    void Object::performSuicide(Object* thisObject) {
        delete thisObject;
    }
}