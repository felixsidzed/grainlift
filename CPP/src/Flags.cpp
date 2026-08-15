#include "Flags.h"

#include <utility>

#include "Error.h"
#include "grainlift.h"

namespace GRAINLIFT_NS {
	Flags::~Flags() {
		if (raw)
			grainlift_flags_free(raw);
	}

	Flags::Flags(Flags&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	Flags& Flags::operator=(Flags&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_flags_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	std::string Flags::display() const {
		char* s = grainlift_display_flags(raw);
		if (!s)
			return {};
		std::string result(s);
		grainlift_string_free(s);
		return result;
	}

	FlagsBuilder::FlagsBuilder() : raw(grainlift_flags_builder_new()) {}

	FlagsBuilder::~FlagsBuilder() {
		if (raw)
			grainlift_flags_builder_free(raw);
	}

	FlagsBuilder::FlagsBuilder(FlagsBuilder&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	FlagsBuilder& FlagsBuilder::operator=(FlagsBuilder&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_flags_builder_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	void FlagsBuilder::set(const std::string& key, const std::string& value) {
		auto code = grainlift_flags_builder_set(raw, key.c_str(), value.c_str());
		checkError((ErrorCode)code);
	}

	Flags FlagsBuilder::finish() {
		grainliftFlags* f = grainlift_flags_builder_finish(raw);
		raw = nullptr;
		return Flags(f);
	}
}
