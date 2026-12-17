
#pragma once

#include <utility>
#include "ryolib/runtime/ref.h"

namespace ryo {
    template<typename T, typename... Args>
        requires std::is_base_of_v<Object, T>
    Ref<T> Make(Args&&... args) {
        T* object = new T(std::forward<Args>(args)...);

        return Ref<T>(object->getControl(), AdoptRef);
    }
}
