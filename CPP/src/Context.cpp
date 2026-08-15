#include "Context.h"

#include "Error.h"
#include "grainlift.h"

namespace GRAINLIFT_NS {
	Context::Context() : raw(grainlift_context_new()) {}

	Context::~Context() {
		if (raw)
			grainlift_context_free(raw);
	}

	Context::Context(Context&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	Context& Context::operator=(Context&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_context_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	void Context::clear() { grainlift_context_clear(raw); }

	void Context::setFunction(const Function& func) {
		auto code = grainlift_context_set_function(raw, func.raw);
		checkError((ErrorCode)code);
	}

	void Context::compile(const ISA& isa) {
		auto code = grainlift_context_compile(raw, isa.raw);
		checkError((ErrorCode)code);
	}

	size_t Context::compiledCodeSize() {
		return grainlift_context_compiled_code_size(raw);
	}

	std::vector<uint8_t> Context::compiledCode() {
		std::vector<uint8_t> buf(compiledCodeSize());
		auto code = grainlift_context_compiled_code_copy(raw, buf.empty() ? nullptr : buf.data(), buf.size());
		checkError((ErrorCode)code);
		return buf;
	}

	std::string Context::display() const {
		char* s = grainlift_display_context(raw);
		if (!s)
			return {};
		std::string result(s);
		grainlift_string_free(s);
		return result;
	}
}
