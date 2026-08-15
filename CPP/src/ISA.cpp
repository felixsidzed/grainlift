#include "ISA.h"

#include "grainlift.h"

namespace GRAINLIFT_NS {
	ISA ISA::lookup(const std::string& triple, const Flags& flags) {
		return ISA(grainlift_isa_lookup(triple.c_str(), flags.raw));
	}

	ISA::~ISA() {
		if (raw)
			grainlift_isa_free(raw);
	}

	ISA::ISA(ISA&& other) noexcept : raw(other.raw) { other.raw = nullptr; }

	ISA& ISA::operator=(ISA&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_isa_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	uint8_t ISA::pointerBits() const { return grainlift_isa_pointer_bits(raw); }

	std::string ISA::display() const {
		char* s = grainlift_display_isa(raw);
		if (!s)
			return {};
		std::string result(s);
		grainlift_string_free(s);
		return result;
	}
}
