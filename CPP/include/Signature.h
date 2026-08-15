#pragma once

#include <string>

#include "Types.h"

struct grainliftSignature;

namespace GRAINLIFT_NS {
    class Signature {
    public:
        grainliftSignature* raw = nullptr;

        explicit Signature(CallConv cc);
        ~Signature();

        Signature(const Signature&) = delete;
        Signature& operator=(const Signature&) = delete;
        Signature(Signature&& other) noexcept;
        Signature& operator=(Signature&& other) noexcept;

        void addParam(Type ty);
        void addReturn(Type ty);

        std::string display() const;
    };
}
