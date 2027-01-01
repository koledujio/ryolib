
#pragma once

#include "ryolib/runtime/ref.h"

namespace ryo {
    template<typename T>
    Ref<T>::Ref(std::nullptr_t) {}

    template<typename T>
    Ref<T>::Ref(const Object* object) {
        if (!object)
            return;

        if (ObjectControl* control = object->getControl(); control && control->retain())
            m_control = control;
    }

    template<typename T>
    Ref<T>::Ref(ObjectControl* objectControl) {
        if (objectControl && objectControl->retain())
            m_control = objectControl;
    }

    template<typename T>
    Ref<T>::Ref(ObjectControl* objectControl, AdoptRefTag) {
        if (objectControl && objectControl->getObject() != nullptr)
            m_control = objectControl;
    }

    template<typename T>
    Ref<T>::Ref(const Ref<T>& other) {
        m_control = other.m_control;

        if (m_control != nullptr) {
            const bool result = m_control->retain();
            //RYO_ASSERT_NORETURN(result, "Object retain failed");
        }
    }

    template<typename T>
    Ref<T>::Ref(Ref<T>&& other) noexcept {
        m_control = other.m_control;
        other.m_control = nullptr;
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Ref<T>::Ref(const Ref<U>& other) {
        m_control = other.m_control;

        if (m_control != nullptr) {
            const bool result = m_control->retain();
            //RYO_ASSERT_NORETURN(result, "Object retain failed");
        }
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Ref<T>::Ref(Ref<U>&& other) noexcept {
        m_control = other.m_control;
        other.m_control = nullptr;
    }

    template<typename T>
    Ref<T>::~Ref() {
        if (m_control != nullptr)
            m_control->release();
    }

    template<typename T>
    Ref<T>& Ref<T>::operator=(const Ref<T>& other) {
        ObjectControl* newControl = other.m_control;

        if (newControl != nullptr) {
            const bool result = newControl->retain();
            //RYO_ASSERT_NORETURN(result, "Object retain failed");
        }

        if (m_control != nullptr)
            m_control->release();

        m_control = newControl;
        return *this;
    }

    template<typename T>
    Ref<T>& Ref<T>::operator=(Ref<T>&& other) noexcept {
        if (this == &other)
            return *this;

        if (m_control != nullptr)
            m_control->release();

        m_control = other.m_control;
        other.m_control = nullptr;

        return *this;
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Ref<T>& Ref<T>::operator=(const Ref<U>& other) {
        ObjectControl* newControl = other.m_control;

        if (newControl != nullptr) {
            const bool result = newControl->retain();
            //RYO_ASSERT_NORETURN(result, "Object retain failed");
        }

        if (m_control != nullptr)
            m_control->release();

        m_control = newControl;
        return *this;
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Ref<T>& Ref<T>::operator=(Ref<U>&& other) noexcept {
        if (m_control != nullptr)
            m_control->release();

        m_control = other.m_control;
        other.m_control = nullptr;

        return *this;
    }

    template<typename T>
    T* Ref<T>::get() const {
        if (m_control != nullptr)
            return static_cast<T*>(m_control->getObject());

        return nullptr;
    }

    template<typename T>
    T* Ref<T>::operator->() const {
        return get();
    }

    template<typename T>
    T& Ref<T>::operator*() const {
        return *get();
    }

    template<typename T>
    Ref<T>::operator bool() const {
        return get() != nullptr;
    }

    template<typename T>
    void Ref<T>::reset() {
        if (m_control != nullptr)
            m_control->release();

        m_control = nullptr;
    }
}
