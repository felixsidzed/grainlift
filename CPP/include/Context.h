#pragma once

#include <vector>
#include <cstdint>

#include "ISA.h"
#include "Function.h"

struct grainliftContext;

namespace GRAINLIFT_NS {
	class Context {
	public:
		grainliftContext* raw = nullptr;

		Context();
		~Context();

		Context(const Context&) = delete;
		Context(Context&& other) noexcept;
		Context& operator=(const Context&) = delete;
		Context &operator=(Context&& other) noexcept;

		void clear();
		void compile(const ISA& isa);
		void setFunction(const Function& func);

		size_t compiledCodeSize();
		std::vector<uint8_t> compiledCode();

		std::string display() const;
	};
}
