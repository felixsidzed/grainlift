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

struct grainliftObjectModule;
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

	class ObjectModule {
	public:
		grainliftObjectModule* raw = nullptr;

		explicit ObjectModule(ObjectBuilder&& builder);
		~ObjectModule();

		ObjectModule(const ObjectModule&) = delete;
		ObjectModule(ObjectModule&& other) noexcept;
		ObjectModule& operator=(const ObjectModule&) = delete;
		ObjectModule& operator=(ObjectModule&& other) noexcept;

		DataId declareData(const std::string& name, Linkage linkage, bool writable, bool tls);
		FuncId declareFunction(const std::string& name, Linkage linkage, const Signature& sig);

		GlobalValue declareDataInFunc(DataId dataId, FunctionBuilder& builder);
		FuncRef declareFuncInFunc(FuncId funcId, FunctionBuilder& builder);

		void defineData(DataId dataId, const DataDescription& desc);
		void defineFunction(FuncId funcId, const Context& ctx);

		ObjectProduct finish();
	};
}
