#pragma once

#include <type_traits>
#include <cstddef>

#include "object.h"

namespace ryo {
    struct AdoptRefTag {};
    inline constexpr AdoptRefTag AdoptRef{};

    template<typename T>
    class Ref final {
    public:
        Ref() = default;
        Ref(std::nullptr_t);
        explicit Ref(const Object* object);
        explicit Ref(ObjectControl* objectControl);
        explicit Ref(ObjectControl* objectControl, AdoptRefTag);

        Ref(const Ref<T>& other);

        Ref(Ref<T>&& other) noexcept;

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Ref(const Ref<U>& other);

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Ref(Ref<U>&& other) noexcept;

        ~Ref();

        Ref<T>& operator=(const Ref<T>& other);
        Ref<T>& operator=(Ref<T>&& other) noexcept;

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Ref<T>& operator=(const Ref<U>& other);

        template<typename U>
            requires std::is_convertible_v<U*, T*>
        Ref<T>& operator=(Ref<U>&& other) noexcept;

        T* get() const;
        T* operator->() const;
        T& operator*() const;
        explicit operator bool() const;

        void reset();

    protected:
        ObjectControl* m_control = nullptr;

        template<typename U>
        friend class Ref; // ugh i hate the friend keyword so much, but i think it's the only good way here
    };

    template<typename T, typename... Args>
        requires std::is_base_of_v<Object, T>
    Ref<T> Make(Args&&... args);
}

#include "implementation/ref.h"
#include "implementation/ref_make.h"