#include "Signature.h"

#include "grainlift.h"

namespace GRAINLIFT_NS {
	Signature::Signature(CallConv cc)
		: raw(grainlift_signature_new((GrainliftCallConv)cc)) {
	}

	Signature::~Signature() {
		if (raw)
			grainlift_signature_free(raw);
	}

	Signature::Signature(Signature&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	Signature& Signature::operator=(Signature&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_signature_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	void Signature::addParam(Type ty) {
		grainlift_signature_add_param(raw, (GrainliftType)ty);
	}

	void Signature::addReturn(Type ty) {
		grainlift_signature_add_return(raw, (GrainliftType)ty);
	}

	std::string Signature::display() const {
		char* s = grainlift_display_signature(raw);
		if (!s)
			return {};
		std::string result(s);
		grainlift_string_free(s);
		return result;
	}
}
