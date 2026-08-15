#pragma once

#include <string>
#include <vector>
#include <cstdint>

#include "ISA.h"
#include "Types.h"
#include "Context.h"
#include "Signature.h"
#include "DataDescription.h"
#include "FunctionBuilder.h"

struct grainliftModule;
struct grainliftObjectBuilder;
struct grainliftObjectProduct;

namespace GRAINLIFT_NS {
	class ObjectProduct {
	public:
		grainliftObjectProduct* raw = nullptr;

		~ObjectProduct();
		explicit ObjectProduct(grainliftObjectProduct* raw) : raw(raw) {};

		ObjectProduct(const ObjectProduct&) = delete;
		ObjectProduct(ObjectProduct&& other) noexcept;
		ObjectProduct& operator=(const ObjectProduct&) = delete;
		ObjectProduct& operator=(ObjectProduct&& other) noexcept;

		std::vector<uint8_t> emit();
	};

	class ObjectBuilder {
	public:
		grainliftObjectBuilder* raw = nullptr;

		ObjectBuilder(ISA&& isa, const std::string& name);
		~ObjectBuilder();

		ObjectBuilder(const ObjectBuilder&) = delete;
		ObjectBuilder(ObjectBuilder&& other) noexcept;
		ObjectBuilder& operator=(const ObjectBuilder&) = delete;
		ObjectBuilder& operator=(ObjectBuilder&& other) noexcept;

		grainliftObjectBuilder* release();
	};

	class Module {
	public:
		grainliftModule* raw = nullptr;

		explicit Module(ObjectBuilder&& builder);
		~Module();

		Module(const Module&) = delete;
		Module(Module&& other) noexcept;
		Module& operator=(const Module&) = delete;
		Module& operator=(Module&& other) noexcept;

		DataId declareData(const std::string& name, Linkage linkage, bool writable, bool tls);
		FuncId declareFunction(const std::string& name, Linkage linkage, const Signature& sig);

		GlobalValue declareDataInFunc(DataId dataId, FunctionBuilder& builder);
		FuncRef declareFuncInFunc(FuncId funcId, FunctionBuilder& builder);

		void defineData(DataId dataId, const DataDescription& desc);
		void defineFunction(FuncId funcId, const Context& ctx);

		ObjectProduct finish();
	};
}
