#pragma once

#include <string>

#include "Signature.h"

struct grainliftFunction;
struct grainliftFunctionBuilderContext;

namespace GRAINLIFT_NS {
	class Function {
	public:
		grainliftFunction* raw = nullptr;

		Function(const std::string& name, const Signature& sig);
		explicit Function(const Signature& sig);
		~Function();

		Function(Function&& other) noexcept;
		Function(const Function&) = delete;
		Function &operator=(const Function&) = delete;
		Function &operator=(Function&& other) noexcept;

		std::string display() const;
	};

	class FunctionBuilderContext {
	public:
		grainliftFunctionBuilderContext* raw = nullptr;

		FunctionBuilderContext();
		~FunctionBuilderContext();

		FunctionBuilderContext(const FunctionBuilderContext&) = delete;
		FunctionBuilderContext(FunctionBuilderContext&& other) noexcept;
		FunctionBuilderContext &operator=(const FunctionBuilderContext&) = delete;
		FunctionBuilderContext &operator=(FunctionBuilderContext&& other) noexcept;
	};
}
