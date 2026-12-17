#pragma once

#include <type_traits>
#include <cstddef>

#include "object.h"
#include "ref.h"

namespace ryo {
    template<typename T>
    class Weak final {
    public:
        Weak() = default;
        explicit Weak(std::nullptr_t);

        Weak(const Weak<T>& other);
        Weak(Weak<T>&& other) noexcept;

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Weak(const Weak<U>& other);

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Weak(Weak<U>&& other) noexcept;

        Weak(const Ref<T>& ref);

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Weak(const Ref<U>& ref);

        ~Weak();

        Weak<T>& operator=(const Weak<T>& other);
        Weak<T>& operator=(Weak<T>&& other) noexcept;

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Weak<T>& operator=(const Weak<U>& other);

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Weak<T>& operator=(Weak<U>&& other) noexcept;

        Weak<T>& operator=(const Ref<T>& ref);

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Weak<T>& operator=(const Ref<U>& ref);

        Ref<T> lock() const;
        bool expired() const;

        void reset();

    protected:
        ObjectControl* m_control = nullptr;

        template<typename U>
        friend class Weak;
    };
}

#include "implementation/weak.h"