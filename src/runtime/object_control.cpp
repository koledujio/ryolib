#include "private.h"

#include "ryolib/runtime/object.h"

#include <climits>

namespace ryo {
    ObjectControl::ObjectControl(Object* object, void (*suicideCallback)(Object*))
    : m_object(object), m_suicideCallback(suicideCallback)
    {}

    Object* ObjectControl::getObject() const {
        return m_object.load();
    }

    bool ObjectControl::retain() {
        unsigned int count = m_strongRefCount.load(std::memory_order_relaxed);

        while (count != 0 && count != UINT_MAX) {
            if (m_strongRefCount.compare_exchange_weak(count, count + 1, std::memory_order_relaxed))
                return true;
        }

        return false;
    }

    void ObjectControl::retainWeak() {
        m_weakRefCount.fetch_add(1, std::memory_order_relaxed);
    }

    bool ObjectControl::release() {
        if (m_strongRefCount.fetch_sub(1, std::memory_order_acq_rel) != 1)
            return false;

        Object* object = m_object.exchange(nullptr, std::memory_order_acq_rel);

        m_suicideCallback(object);
        releaseWeak();

        return true;
    }

    bool ObjectControl::releaseWeak() {
        if (m_weakRefCount.fetch_sub(1, std::memory_order_acq_rel) != 1)
            return false;

        delete this;
        return true;
    }
}