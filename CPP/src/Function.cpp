#include "Function.h"

#include "grainlift.h"

namespace GRAINLIFT_NS {
	Function::Function(const std::string& name, const Signature& sig)
		: raw(grainlift_function_new(name.c_str(), sig.raw)) {
	}

	Function::Function(const Signature& sig)
		: raw(grainlift_function_new(nullptr, sig.raw)) {
	}

	Function::~Function() {
		if (raw)
			grainlift_function_free(raw);
	}

	Function::Function(Function&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	Function& Function::operator=(Function&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_function_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	std::string Function::display() const {
		char* s = grainlift_function_display(raw);
		if (!s)
			return {};
		std::string result(s);
		grainlift_string_free(s);
		return result;
	}

	FunctionBuilderContext::FunctionBuilderContext()
		: raw(grainlift_function_builder_context_new()) {
	}

	FunctionBuilderContext::~FunctionBuilderContext() {
		if (raw)
			grainlift_function_builder_context_free(raw);
	}

	FunctionBuilderContext::FunctionBuilderContext(FunctionBuilderContext&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	FunctionBuilderContext& FunctionBuilderContext::operator=(FunctionBuilderContext&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_function_builder_context_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}
}
