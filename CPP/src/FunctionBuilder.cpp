#include "FunctionBuilder.h"

#include "grainlift.h"

namespace GRAINLIFT_NS {
	FunctionBuilder::FunctionBuilder(Function& func, FunctionBuilderContext& ctx)
		: raw(grainlift_function_builder_new(func.raw, ctx.raw)) {
	}

	FunctionBuilder::~FunctionBuilder() {
		if (raw && !finalized)
			grainlift_function_builder_free(raw);
	}

	FunctionBuilder::FunctionBuilder(FunctionBuilder&& other) noexcept
		: raw(other.raw), finalized(other.finalized) {
		other.raw = nullptr;
	}

	FunctionBuilder& FunctionBuilder::operator=(FunctionBuilder&& other) noexcept {
		if (this != &other) {
			if (raw && !finalized)
				grainlift_function_builder_free(raw);
			raw = other.raw;
			finalized = other.finalized;
			other.raw = nullptr;
		}
		return *this;
	}

	Block FunctionBuilder::createBlock() {
		return Block(grainlift_builder_create_block(raw));
	}

	void FunctionBuilder::appendBlockParamsForFunctionParams(Block block) {
		grainlift_builder_append_block_params_for_function_params(raw, block);
	}

	Value FunctionBuilder::blockParam(Block block, size_t index) {
		return Value(grainlift_builder_block_param(raw, block, index));
	}

	size_t FunctionBuilder::blockParamsCount(Block block) {
		return grainlift_builder_block_params_count(raw, block);
	}

	void FunctionBuilder::switchToBlock(Block block) {
		grainlift_builder_switch_to_block(raw, block);
	}

	void FunctionBuilder::sealBlock(Block block) {
		grainlift_builder_seal_block(raw, block);
	}

	void FunctionBuilder::sealAllBlocks() { grainlift_builder_seal_all_blocks(raw); }

	Variable FunctionBuilder::declareVar(Type ty) {
		return Variable(grainlift_builder_declare_var(raw, (GrainliftType)ty));
	}

	void FunctionBuilder::defVar(Variable var, Value value) {
		grainlift_builder_def_var(raw, var, value);
	}

	Value FunctionBuilder::useVar(Variable var) {
		return Value(grainlift_builder_use_var(raw, { var.raw }));
	}

	FuncRef FunctionBuilder::declareFuncRef(const Signature& sig) {
		return FuncRef(grainlift_builder_declare_func_ref(raw, sig.raw));
	}

	void FunctionBuilder::jump(Block block, const std::vector<Value>& args) {
		std::vector<grainliftValue> vargs(args.begin(), args.end());
		grainlift_builder_ins_jump(raw, block, vargs.empty() ? nullptr : vargs.data(), vargs.size());
	}

	void FunctionBuilder::brif(Value cond, Block thenBlock, const std::vector<Value>& thenArgs, Block elseBlock, const std::vector<Value>& elseArgs) {
		std::vector<grainliftValue> rawThen(thenArgs.begin(), thenArgs.end());
		std::vector<grainliftValue> rawElse(elseArgs.begin(), elseArgs.end());
		grainlift_builder_ins_brif(raw, cond, thenBlock,
			rawThen.empty() ? nullptr : rawThen.data(), rawThen.size(),
			elseBlock,
			rawElse.empty() ? nullptr : rawElse.data(), rawElse.size());
	}

	void FunctionBuilder::ret(const std::vector<Value>& values) {
		std::vector<grainliftValue> vvals(values.begin(), values.end());
		grainlift_builder_ins_return(raw, vvals.empty() ? nullptr : vvals.data(), vvals.size());
	}

	void FunctionBuilder::trap(TrapCode code) {
		grainlift_builder_ins_trap(raw, (GrainliftTrapCode)code);
	}

	std::vector<Value> FunctionBuilder::call(FuncRef funcRef, const std::vector<Value>& args, size_t maxResults) {
		std::vector<grainliftValue> rawArgs(args.begin(), args.end());
		std::vector<grainliftValue> rawResults(maxResults);
		size_t n = grainlift_builder_ins_call(raw, funcRef,
			rawArgs.empty() ? nullptr : rawArgs.data(), rawArgs.size(),
			rawResults.empty() ? nullptr : rawResults.data(), rawResults.size());
		std::vector<Value> results;
		results.reserve(n);
		for (size_t i = 0; i < n; ++i)
			results.emplace_back(rawResults[i]);
		return results;
	}

	std::vector<Value> FunctionBuilder::callIndirect(SigRef sigRef, Value callee, const std::vector<Value>& args, size_t maxResults) {
		std::vector<grainliftValue> rawArgs(args.begin(), args.end());
		std::vector<grainliftValue> rawResults(maxResults);
		size_t n = grainlift_builder_ins_call_indirect(raw, sigRef, callee,
			rawArgs.empty() ? nullptr : rawArgs.data(), rawArgs.size(),
			rawResults.empty() ? nullptr : rawResults.data(), rawResults.size());
		std::vector<Value> results;
		results.reserve(n);
		for (size_t i = 0; i < n; ++i)
			results.emplace_back(rawResults[i]);
		return results;
	}

	Value FunctionBuilder::iconst(Type ty, int64_t imm) {
		return Value(grainlift_builder_ins_iconst(raw, (GrainliftType)ty, imm));
	}

	Value FunctionBuilder::f32const(float imm) {
		return Value(grainlift_builder_ins_f32const(raw, imm));
	}

	Value FunctionBuilder::f64const(double imm) {
		return Value(grainlift_builder_ins_f64const(raw, imm));
	}

	Value FunctionBuilder::iadd(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_iadd(raw, lhs, rhs));
	}

	Value FunctionBuilder::isub(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_isub(raw, lhs, rhs));
	}

	Value FunctionBuilder::imul(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_imul(raw, lhs, rhs));
	}

	Value FunctionBuilder::ineg(Value arg) {
		return Value(grainlift_builder_ins_ineg(raw, arg));
	}

	Value FunctionBuilder::sdiv(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_sdiv(raw, lhs, rhs));
	}

	Value FunctionBuilder::udiv(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_udiv(raw, lhs, rhs));
	}

	Value FunctionBuilder::srem(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_srem(raw, lhs, rhs));
	}

	Value FunctionBuilder::urem(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_urem(raw, lhs, rhs));
	}

	Value FunctionBuilder::smax(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_smax(raw, lhs, rhs));
	}

	Value FunctionBuilder::smin(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_smin(raw, lhs, rhs));
	}

	Value FunctionBuilder::umax(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_umax(raw, lhs, rhs));
	}

	Value FunctionBuilder::umin(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_umin(raw, lhs, rhs));
	}

	Value FunctionBuilder::saddSat(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_sadd_sat(raw, lhs, rhs));
	}

	Value FunctionBuilder::ssubSat(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_ssub_sat(raw, lhs, rhs));
	}

	Value FunctionBuilder::uaddSat(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_uadd_sat(raw, lhs, rhs));
	}

	Value FunctionBuilder::usubSat(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_usub_sat(raw, lhs, rhs));
	}

	Value FunctionBuilder::band(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_band(raw, lhs, rhs));
	}

	Value FunctionBuilder::bor(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_bor(raw, lhs, rhs));
	}

	Value FunctionBuilder::bxor(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_bxor(raw, lhs, rhs));
	}

	Value FunctionBuilder::bnot(Value arg) {
		return Value(grainlift_builder_ins_bnot(raw, arg));
	}

	Value FunctionBuilder::bitrev(Value arg) {
		return Value(grainlift_builder_ins_bitrev(raw, arg));
	}

	Value FunctionBuilder::bswap(Value arg) {
		return Value(grainlift_builder_ins_bswap(raw, arg));
	}

	Value FunctionBuilder::clz(Value arg) {
		return Value(grainlift_builder_ins_clz(raw, arg));
	}

	Value FunctionBuilder::ctz(Value arg) {
		return Value(grainlift_builder_ins_ctz(raw, arg));
	}

	Value FunctionBuilder::popcnt(Value arg) {
		return Value(grainlift_builder_ins_popcnt(raw, arg));
	}

	Value FunctionBuilder::ishl(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_ishl(raw, lhs, rhs));
	}

	Value FunctionBuilder::sshr(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_sshr(raw, lhs, rhs));
	}

	Value FunctionBuilder::ushr(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_ushr(raw, lhs, rhs));
	}

	Value FunctionBuilder::rotl(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_rotl(raw, lhs, rhs));
	}

	Value FunctionBuilder::rotr(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_rotr(raw, lhs, rhs));
	}

	Value FunctionBuilder::bitselect(Value a, Value b, Value c) {
		return Value(grainlift_builder_ins_bitselect(raw, a, b, c));
	}

	Value FunctionBuilder::select(Value a, Value b, Value c) {
		return Value(grainlift_builder_ins_select(raw, a, b, c));
	}

	Value FunctionBuilder::icmp(IntCC cc, Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_icmp(raw, (GrainliftIntCC)cc, lhs, rhs));
	}

	Value FunctionBuilder::fcmp(FloatCC cc, Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fcmp(raw, (GrainliftFloatCC)cc, lhs, rhs));
	}

	Value FunctionBuilder::fadd(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fadd(raw, lhs, rhs));
	}

	Value FunctionBuilder::fsub(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fsub(raw, lhs, rhs));
	}

	Value FunctionBuilder::fmul(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fmul(raw, lhs, rhs));
	}

	Value FunctionBuilder::fdiv(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fdiv(raw, lhs, rhs));
	}

	Value FunctionBuilder::fneg(Value arg) {
		return Value(grainlift_builder_ins_fneg(raw, arg));
	}

	Value FunctionBuilder::fabs(Value arg) {
		return Value(grainlift_builder_ins_fabs(raw, arg));
	}

	Value FunctionBuilder::fma(Value a, Value b, Value c) {
		return Value(grainlift_builder_ins_fma(raw, a, b, c));
	}

	Value FunctionBuilder::fmax(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fmax(raw, lhs, rhs));
	}

	Value FunctionBuilder::fmin(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fmin(raw, lhs, rhs));
	}

	Value FunctionBuilder::fcopysign(Value lhs, Value rhs) {
		return Value(grainlift_builder_ins_fcopysign(raw, lhs, rhs));
	}

	Value FunctionBuilder::fsqrt(Value arg) {
		return Value(grainlift_builder_ins_fsqrt(raw, arg));
	}

	Value FunctionBuilder::ceil(Value arg) {
		return Value(grainlift_builder_ins_ceil(raw, arg));
	}

	Value FunctionBuilder::floor(Value arg) {
		return Value(grainlift_builder_ins_floor(raw, arg));
	}

	Value FunctionBuilder::trunc(Value arg) {
		return Value(grainlift_builder_ins_trunc(raw, arg));
	}

	Value FunctionBuilder::nearest(Value arg) {
		return Value(grainlift_builder_ins_nearest(raw, arg));
	}

	Value FunctionBuilder::bitcast(Type ty, Value val) {
		return Value(grainlift_builder_ins_bitcast(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::ireduce(Type ty, Value val) {
		return Value(grainlift_builder_ins_ireduce(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::sextend(Type ty, Value val) {
		return Value(grainlift_builder_ins_sextend(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::uextend(Type ty, Value val) {
		return Value(grainlift_builder_ins_uextend(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::fpromote(Type ty, Value val) {
		return Value(grainlift_builder_ins_fpromote(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::fdemote(Type ty, Value val) {
		return Value(grainlift_builder_ins_fdemote(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::fcvtFromSint(Type ty, Value val) {
		return Value(grainlift_builder_ins_fcvt_from_sint(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::fcvtFromUint(Type ty, Value val) {
		return Value(grainlift_builder_ins_fcvt_from_uint(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::fcvtToSint(Type ty, Value val) {
		return Value(grainlift_builder_ins_fcvt_to_sint(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::fcvtToUint(Type ty, Value val) {
		return Value(grainlift_builder_ins_fcvt_to_uint(raw, (GrainliftType)ty, val));
	}

	Value FunctionBuilder::load(Type ty, Value ptr, int offset) {
		return Value(grainlift_builder_ins_load(raw, (GrainliftType)ty, ptr, offset));
	}

	void FunctionBuilder::store(Value val, Value ptr, int offset) {
		grainlift_builder_ins_store(raw, val, ptr, offset);
	}

	Value FunctionBuilder::stackAddr(Type pointerType, StackSlot slot, int offset) {
		return Value(grainlift_builder_ins_stack_addr(raw, (GrainliftType)pointerType, slot, offset));
	}

	Value FunctionBuilder::stackLoad(Type pointerType, Type ty, StackSlot slot, int offset) {
		return Value(grainlift_builder_ins_stack_load(raw, (GrainliftType)pointerType, (GrainliftType)ty, slot, offset));
	}

	void FunctionBuilder::stackStore(Type pointerType, Value val, StackSlot slot, int offset) {
		grainlift_builder_ins_stack_store(raw, (GrainliftType)pointerType, val, slot, offset);
	}

	void FunctionBuilder::finalize(const ISA& isa) {
		grainlift_function_builder_finalize(raw, isa.raw);
		finalized = true;
	}
}
