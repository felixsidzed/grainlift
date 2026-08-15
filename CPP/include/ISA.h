#pragma once

#include <string>
#include <cstdint>

#include "Flags.h"

struct grainliftIsa;

namespace GRAINLIFT_NS {
	class ISA {
	public:
		grainliftIsa* raw = nullptr;

		static ISA lookup(const std::string& triple, const Flags& flags);

		~ISA();
		ISA(const ISA&) = delete;
		ISA(ISA&& other) noexcept;
		ISA &operator=(const ISA&) = delete;
		ISA &operator=(ISA&& other) noexcept;
		explicit ISA(grainliftIsa* raw) : raw(raw) {};

		uint8_t pointerBits() const;
		std::string display() const;

		grainliftIsa* release() {
			grainliftIsa* p = raw;
			raw = nullptr;
			return p;
		}
	};
}
