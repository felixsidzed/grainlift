#pragma once

#include "grainlift.h"

#include <cstdint>

namespace GRAINLIFT_NS {
	enum class Type : int {
		I8 = GrainliftType::I8,
		I16 = GrainliftType::I16,
		I32 = GrainliftType::I32,
		I64 = GrainliftType::I64,
		I128 = GrainliftType::I128,
		F32 = GrainliftType::F32,
		F64 = GrainliftType::F64,
	};

	enum class FloatCC : int {
		Eq = GrainliftFloatCC::FOEq,
		Neq = GrainliftFloatCC::FONeq,
		Lt = GrainliftFloatCC::FOLt,
		Le = GrainliftFloatCC::FOLe,
		Gt = GrainliftFloatCC::FOGt,
		Ge = GrainliftFloatCC::FOGe,
	};

	enum class IntCC : int {
		Eq = GrainliftIntCC::IEq,
		Neq = GrainliftIntCC::INeq,
		SLt = GrainliftIntCC::ISLt,
		SLe = GrainliftIntCC::ISLe,
		SGt = GrainliftIntCC::ISGt,
		SGe = GrainliftIntCC::ISGe,
		ULt = GrainliftIntCC::IULt,
		ULe = GrainliftIntCC::IULe,
		UGt = GrainliftIntCC::IUGt,
		UGe = GrainliftIntCC::IUGe,
	};

	enum class TrapCode : int {
		StackOverflow = GrainliftTrapCode::StackOverflow,
		IntegerOverflow = GrainliftTrapCode::IntegerOverflow,
		HeapOutOfBounds = GrainliftTrapCode::HeapOutOfBounds,
		IntegerDivisionByZero = GrainliftTrapCode::IntegerDivisionByZero,
		BadConversionToInteger = GrainliftTrapCode::BadConversionToInteger,
	};

	enum class ErrorCode : int {
		Ok = GrainliftErrorCode::Ok,
		NullPointer = GrainliftErrorCode::NullPointer,
		InvalidUtf8 = GrainliftErrorCode::InvalidUtf8,
		InvalidArgument = GrainliftErrorCode::InvalidArgument,
		Panic = GrainliftErrorCode::Panic,
		CodegenError = GrainliftErrorCode::CodegenError,
		ModuleError = GrainliftErrorCode::ModuleError,
	};

	enum class Linkage : int {
		Import = GrainliftLinkage::Import,
		Local = GrainliftLinkage::Local,
		Preemptible = GrainliftLinkage::Preemptible,
		Export = GrainliftLinkage::Export,
	};

	enum class CallConv : int {
		Fast = GrainliftCallConv::Fast,
		Tail = GrainliftCallConv::Tail,
		SystemV = GrainliftCallConv::SystemV,
		WindowsFastcall = GrainliftCallConv::WindowsFastcall,
		AppleAarch64 = GrainliftCallConv::AppleAarch64,
		Probestack = GrainliftCallConv::Probestack,
		Winch = GrainliftCallConv::Winch,
		PreserveAll = GrainliftCallConv::PreserveAll,
	};

	#define define_handle(name, T) struct name { \
			uint32_t raw = 0; \
			name() = default; \
			explicit name(T raw) : raw(raw.id) {} \
			explicit name(uint32_t raw) : raw(raw) {} \
			operator T() const { return {raw}; } \
			bool operator==(const name &other) const { return raw == other.raw; } \
			bool operator!=(const name &other) const { return raw != other.raw; } \
		}

	define_handle(Block, grainliftBlock);
	define_handle(Value, grainliftValue);
	define_handle(FuncRef, grainliftFuncRef);
	define_handle(Variable, grainliftVariable);
	define_handle(SigRef, grainliftSigRef);
	define_handle(StackSlot, grainliftStackSlot);
	define_handle(DataId, grainliftDataId);
	define_handle(GlobalValue, grainliftGlobalValue);
	define_handle(FuncId, grainliftFuncId);

	#undef GRAINLIFT_DEFINE_HANDLE
}
