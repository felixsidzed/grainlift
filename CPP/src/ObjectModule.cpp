#include "ObjectModule.h"

#include "Error.h"
#include "grainlift.h"

namespace GRAINLIFT_NS {
	ObjectProduct::~ObjectProduct() {
		if (raw)
			grainlift_object_product_free(raw);
	}

	ObjectProduct::ObjectProduct(ObjectProduct&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	ObjectProduct& ObjectProduct::operator=(ObjectProduct&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_object_product_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	std::vector<uint8_t> ObjectProduct::emit() {
		size_t outLen = 0;
		uint8_t* outBytes = nullptr;
		grainlift_object_product_emit(raw, &outBytes, &outLen);
		raw = nullptr;
		std::vector<uint8_t> result(outBytes, outBytes + outLen);
		return result;
	}

	ObjectBuilder::ObjectBuilder(ISA&& isa, const std::string& name)
		: raw(grainlift_object_builder_new(isa.release(), name.c_str())) {
	}

	ObjectBuilder::~ObjectBuilder() {
		if (raw)
			grainlift_object_builder_free(raw);
	}

	ObjectBuilder::ObjectBuilder(ObjectBuilder&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	ObjectBuilder& ObjectBuilder::operator=(ObjectBuilder&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_object_builder_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	grainliftObjectBuilder* ObjectBuilder::release() {
		grainliftObjectBuilder* p = raw;
		raw = nullptr;
		return p;
	}

	ObjectModule::ObjectModule(ObjectBuilder&& builder) : raw(grainlift_module_new(builder.release())) {}

	ObjectModule::~ObjectModule() {
		if (raw)
			grainlift_module_free(raw);
	}

	ObjectModule::ObjectModule(ObjectModule&& other) noexcept : raw(other.raw) { other.raw = nullptr; }

	ObjectModule& ObjectModule::operator=(ObjectModule&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_module_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	DataId ObjectModule::declareData(const std::string& name, Linkage linkage, bool writable, bool tls) {
		return DataId(grainlift_module_declare_data(raw, name.c_str(), (GrainliftLinkage)linkage, writable, tls));
	}

	FuncId ObjectModule::declareFunction(const std::string& name, Linkage linkage, const Signature& sig) {
		return FuncId(grainlift_module_declare_function(raw, name.c_str(), (GrainliftLinkage)linkage, sig.raw));
	}

	GlobalValue ObjectModule::declareDataInFunc(DataId dataId, FunctionBuilder& builder) {
		return GlobalValue(grainlift_module_declare_data_in_func(raw, dataId, builder.raw));
	}

	FuncRef ObjectModule::declareFuncInFunc(FuncId funcId, FunctionBuilder& builder) {
		return FuncRef(grainlift_module_declare_func_in_func(raw, funcId, builder.raw));
	}

	void ObjectModule::defineData(DataId dataId, const DataDescription& desc) {
		auto code = grainlift_module_define_data(raw, dataId, desc.raw);
		checkError((ErrorCode)code);
	}

	void ObjectModule::defineFunction(FuncId funcId, const Context& ctx) {
		auto code = grainlift_module_define_function(raw, funcId, ctx.raw);
		checkError((ErrorCode)code);
	}

	ObjectProduct ObjectModule::finish() {
		grainliftObjectProduct* p = grainlift_module_finish(raw);
		raw = nullptr;
		return ObjectProduct(p);
	}
}
