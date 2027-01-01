#pragma once

namespace ryo {
    class IValidatable {
    public:
        virtual ~IValidatable() = default;

        virtual bool isValid() const = 0;
    };
}