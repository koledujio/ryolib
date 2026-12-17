
#pragma once

#include "ryolib/runtime/weak.h"

namespace ryo {
    template<typename T>
    Weak<T>::Weak(std::nullptr_t) {}

    template<typename T>
    Weak<T>::Weak(const Weak<T>& other) {
        m_control = other.m_control;

        if (m_control != nullptr)
            m_control->retainWeak();
    }

    template<typename T>
    Weak<T>::Weak(Weak<T>&& other) noexcept {
        m_control = other.m_control;
        other.m_control = nullptr;
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Weak<T>::Weak(const Weak<U>& other) {
        m_control = other.m_control;

        if (m_control != nullptr)
            m_control->retainWeak();
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Weak<T>::Weak(Weak<U>&& other) noexcept {
        m_control = other.m_control;
        other.m_control = nullptr;
    }

    template<typename T>
    Weak<T>::Weak(const Ref<T>& ref) {
        const Object* const obj = ref.get();

        if (obj != nullptr) {
            m_control = obj->getControl();
            m_control->retainWeak();
        }
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Weak<T>::Weak(const Ref<U>& ref) {
        const Object* const obj = ref.get();

        if (obj != nullptr) {
            m_control = obj->getControl();
            m_control->retainWeak();
        }
    }

    template<typename T>
    Weak<T>::~Weak() {
        if (m_control != nullptr)
            m_control->releaseWeak();
    }

    template<typename T>
    Weak<T>& Weak<T>::operator=(const Weak<T>& other) {
        ObjectControl* newControl = other.m_control;

        if (newControl != nullptr)
            newControl->retainWeak();

        if (m_control != nullptr)
            m_control->releaseWeak();

        m_control = newControl;
        return *this;
    }

    template<typename T>
    Weak<T>& Weak<T>::operator=(Weak<T>&& other) noexcept {
        if (this == &other)
            return *this;

        if (m_control != nullptr)
            m_control->releaseWeak();

        m_control = other.m_control;
        other.m_control = nullptr;

        return *this;
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Weak<T>& Weak<T>::operator=(const Weak<U>& other) {
        ObjectControl* newControl = other.m_control;

        if (newControl != nullptr)
            newControl->retainWeak();

        if (m_control != nullptr)
            m_control->releaseWeak();

        m_control = newControl;
        return *this;
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Weak<T>& Weak<T>::operator=(Weak<U>&& other) noexcept {
        if (m_control != nullptr)
            m_control->releaseWeak();

        m_control = other.m_control;
        other.m_control = nullptr;

        return *this;
    }

    template<typename T>
    Weak<T>& Weak<T>::operator=(const Ref<T>& ref) {
        ObjectControl* newControl = nullptr;

        if (const Object* object = ref.get(); object != nullptr)
            newControl = object->getControl();

        if (newControl != nullptr)
            newControl->retainWeak();

        if (m_control != nullptr)
            m_control->releaseWeak();

        m_control = newControl;
        return *this;
    }

    template<typename T>
    template<typename U>
        requires std::is_convertible_v<U*, T*>
    Weak<T>& Weak<T>::operator=(const Ref<U>& ref) {
        ObjectControl* newControl = nullptr;

        if (const Object* object = ref.get(); object != nullptr)
            newControl = object->getControl();

        if (newControl != nullptr)
            newControl->retainWeak();

        if (m_control != nullptr)
            m_control->releaseWeak();

        m_control = newControl;
        return *this;
    }

    template<typename T>
    Ref<T> Weak<T>::lock() const {
        return Ref<T>(m_control);
    }

    template<typename T>
    bool Weak<T>::expired() const {
        return m_control == nullptr || m_control->getObject() == nullptr;
    }

    template<typename T>
    void Weak<T>::reset() {
        if (m_control != nullptr) {
            m_control->releaseWeak();
            m_control = nullptr;
        }
    }
}
