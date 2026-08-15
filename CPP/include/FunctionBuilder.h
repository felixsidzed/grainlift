#pragma once

#include <vector>
#include <cstdint>

#include "ISA.h"
#include "Types.h"
#include "Function.h"
#include "Signature.h"

struct grainliftFunctionBuilder;

// essentially like ur mostly gonna use this

namespace GRAINLIFT_NS {
	class FunctionBuilder {
	public:
		bool finalized = false;
		grainliftFunctionBuilder* raw = nullptr;

		FunctionBuilder(Function& func, FunctionBuilderContext& ctx);
		~FunctionBuilder();

		FunctionBuilder(const FunctionBuilder&) = delete;
		FunctionBuilder(FunctionBuilder&& other) noexcept;
		FunctionBuilder &operator=(const FunctionBuilder&) = delete;
		FunctionBuilder &operator=(FunctionBuilder&& other) noexcept;

		// blocks
		Block createBlock();
		void sealAllBlocks();
		void sealBlock(Block block);
		void switchToBlock(Block block);
		size_t blockParamsCount(Block block);
		Value blockParam(Block block, size_t index);
		void appendBlockParamsForFunctionParams(Block block);

		// varaibles
		Value useVar(Variable var);
		Variable declareVar(Type ty);
		void defVar(Variable var, Value value);

		// fuck you
		FuncRef declareFuncRef(const Signature &sig);

		// shit idk misc
		void trap(TrapCode code);
		void jump(Block block, const std::vector<Value>& args = {});
		void brif(Value cond, Block thenBlock, const std::vector<Value>& thenArgs, Block elseBlock, const std::vector<Value>& elseArgs);

		// calls
		void ret(const std::vector<Value>& values = {});
		std::vector<Value> call(FuncRef funcRef, const std::vector<Value> &args, size_t maxResults = 8);
		std::vector<Value> callIndirect(SigRef sigRef, Value callee, const std::vector<Value> &args, size_t maxResults = 8);

		// cosntants
		Value iconst(Type ty, int64_t imm);
		Value f32const(float imm);
		Value f64const(double imm);

		// arithmethic
		Value ineg(Value arg);
		Value iadd(Value lhs, Value rhs);
		Value isub(Value lhs, Value rhs);
		Value imul(Value lhs, Value rhs);
		Value sdiv(Value lhs, Value rhs);
		Value udiv(Value lhs, Value rhs);
		Value srem(Value lhs, Value rhs);
		Value urem(Value lhs, Value rhs);
		Value smax(Value lhs, Value rhs);
		Value smin(Value lhs, Value rhs);
		Value umax(Value lhs, Value rhs);
		Value umin(Value lhs, Value rhs);
		Value saddSat(Value lhs, Value rhs);
		Value ssubSat(Value lhs, Value rhs);
		Value uaddSat(Value lhs, Value rhs);
		Value usubSat(Value lhs, Value rhs);

		Value clz(Value arg);
		Value ctz(Value arg);
		Value bnot(Value arg);
		Value bswap(Value arg);
		Value bitrev(Value arg);
		Value popcnt(Value arg);
		Value bor(Value lhs, Value rhs);
		Value band(Value lhs, Value rhs);
		Value bxor(Value lhs, Value rhs);
		Value ishl(Value lhs, Value rhs);
		Value sshr(Value lhs, Value rhs);
		Value ushr(Value lhs, Value rhs);
		Value rotl(Value lhs, Value rhs);
		Value rotr(Value lhs, Value rhs);
		Value select(Value a, Value b, Value c);
		Value bitselect(Value a, Value b, Value c);

		// compari son
		Value icmp(IntCC cc, Value lhs, Value rhs);
		Value fcmp(FloatCC cc, Value lhs, Value rhs);

		// arithmethic 2
		Value fneg(Value arg);
		Value fabs(Value arg);
		Value fsqrt(Value arg);
		Value ceil(Value arg);
		Value floor(Value arg);
		Value trunc(Value arg);
		Value nearest(Value arg);
		Value fadd(Value lhs, Value rhs);
		Value fsub(Value lhs, Value rhs);
		Value fmul(Value lhs, Value rhs);
		Value fdiv(Value lhs, Value rhs);
		Value fmax(Value lhs, Value rhs);
		Value fmin(Value lhs, Value rhs);
		Value fma(Value a, Value b, Value c);
		Value fcopysign(Value lhs, Value rhs);

		// convert
		Value bitcast(Type ty, Value val);
		Value ireduce(Type ty, Value val);
		Value sextend(Type ty, Value val);
		Value uextend(Type ty, Value val);
		Value fpromote(Type ty, Value val);
		Value fdemote(Type ty, Value val);
		Value fcvtFromSint(Type ty, Value val);
		Value fcvtFromUint(Type ty, Value val);
		Value fcvtToSint(Type ty, Value val);
		Value fcvtToUint(Type ty, Value val);

		// memory
		Value load(Type ty, Value ptr, int offset);
		void store(Value val, Value ptr, int offset);
		Value stackAddr(Type pointerType, StackSlot slot, int offset);
		Value stackLoad(Type pointerType, Type ty, StackSlot slot, int offset);
		void stackStore(Type pointerType, Value val, StackSlot slot, int offset);

		void finalize(const ISA& isa);
	};
}
