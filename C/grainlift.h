/* auto-generated with cbindgen. MIT License */

#pragma once

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

enum GrainliftType
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : int32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
    I8 = 0,
    I16 = 1,
    I32 = 2,
    I64 = 3,
    I128 = 4,
    F32 = 5,
    F64 = 6,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum GrainliftType GrainliftType;
#else
typedef int32_t GrainliftType;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

enum GrainliftFloatCC
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : int32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
    FOEq = 0,
    FONeq = 1,
    FOLt = 2,
    FOLe = 3,
    FOGt = 4,
    FOGe = 5,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum GrainliftFloatCC GrainliftFloatCC;
#else
typedef int32_t GrainliftFloatCC;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

enum GrainliftIntCC
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : int32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
    IEq = 0,
    INeq = 1,
    ISLt = 2,
    ISLe = 3,
    ISGt = 4,
    ISGe = 5,
    IULt = 6,
    IULe = 7,
    IUGt = 8,
    IUGe = 9,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum GrainliftIntCC GrainliftIntCC;
#else
typedef int32_t GrainliftIntCC;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

enum GrainliftTrapCode
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : int32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
    StackOverflow = 0,
    IntegerOverflow = 1,
    HeapOutOfBounds = 2,
    IntegerDivisionByZero = 3,
    BadConversionToInteger = 4,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum GrainliftTrapCode GrainliftTrapCode;
#else
typedef int32_t GrainliftTrapCode;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

enum GrainliftErrorCode
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : int32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
    Ok = 0,
    NullPointer = 1,
    InvalidUtf8 = 2,
    InvalidArgument = 3,
    Panic = 4,
    CodegenError = 5,
    ModuleError = 6,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum GrainliftErrorCode GrainliftErrorCode;
#else
typedef int32_t GrainliftErrorCode;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

typedef enum GrainliftLinkage {
    Import = 0,
    Local = 1,
    Preemptible = 2,
    Export = 3,
} GrainliftLinkage;

enum GrainliftCallConv
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : int32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
    Fast = 0,
    Tail = 1,
    SystemV = 2,
    WindowsFastcall = 3,
    AppleAarch64 = 4,
    Probestack = 5,
    Winch = 6,
    PreserveAll = 7,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum GrainliftCallConv GrainliftCallConv;
#else
typedef int32_t GrainliftCallConv;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

typedef struct grainliftFunctionBuilder {
    uint8_t _opaque[1];
} grainliftFunctionBuilder;

typedef struct grainliftBlock {
    uint32_t id;
} grainliftBlock;

typedef struct grainliftValue {
    uint32_t id;
} grainliftValue;

typedef struct grainliftFuncRef {
    uint32_t id;
} grainliftFuncRef;

typedef struct grainliftSignature {
    uint8_t _opaque[1];
} grainliftSignature;

typedef struct grainliftVariable {
    uint32_t id;
} grainliftVariable;

typedef struct grainliftSigRef {
    uint32_t id;
} grainliftSigRef;

typedef struct grainliftStackSlot {
    uint32_t id;
} grainliftStackSlot;

typedef struct grainliftContext {
    uint8_t _opaque[1];
} grainliftContext;

typedef struct grainliftIsa {
    uint8_t _opaque[1];
} grainliftIsa;

typedef struct grainliftFunction {
    uint8_t _opaque[1];
} grainliftFunction;

typedef struct grainliftDataIdDescription {
    uint8_t _opaque[1];
} grainliftDataIdDescription;

typedef struct grainliftFlags {
    uint8_t _opaque[1];
} grainliftFlags;

typedef struct grainliftFlagsBuilder {
    uint8_t _opaque[1];
} grainliftFlagsBuilder;

typedef struct grainliftFunctionBuilderContext {
    uint8_t _opaque[1];
} grainliftFunctionBuilderContext;

typedef struct grainliftDataId {
    uint32_t id;
} grainliftDataId;

typedef struct grainliftObjectModule {
    uint8_t _opaque[1];
} grainliftObjectModule;

typedef struct grainliftGlobalValue {
    uint32_t id;
} grainliftGlobalValue;

typedef struct grainliftFuncId {
    uint32_t id;
} grainliftFuncId;

typedef struct grainliftObjectProduct {
    uint8_t _opaque[1];
} grainliftObjectProduct;

typedef struct grainliftObjectBuilder {
    uint8_t _opaque[1];
} grainliftObjectBuilder;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_append_block_params_for_function_params(struct grainliftFunctionBuilder *b, struct grainliftBlock block);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_block_param(struct grainliftFunctionBuilder *b, struct grainliftBlock block, size_t index);

/**
 * * `b` - non-null, does not take ownership
 */
size_t grainlift_builder_block_params_count(struct grainliftFunctionBuilder *b, struct grainliftBlock block);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftBlock grainlift_builder_create_block(struct grainliftFunctionBuilder *b);

/**
 * * `b` - non-null, does not take ownership
 * * `sig` - non-null, does not take ownership, cloned internally
 */
struct grainliftFuncRef grainlift_builder_declare_func_ref(struct grainliftFunctionBuilder *b, struct grainliftSignature *sig);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftVariable grainlift_builder_declare_var(struct grainliftFunctionBuilder *b, GrainliftType ty);

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_def_var(struct grainliftFunctionBuilder *b, struct grainliftVariable var, struct grainliftValue value);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_band(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_bitcast(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_bitrev(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_bitselect(struct grainliftFunctionBuilder *b,
                                                      struct grainliftValue a,
                                                      struct grainliftValue bVal,
                                                      struct grainliftValue c);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_bnot(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_bor(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 * * `then_args` - valid array of `then_count` elements (or null if `then_count == 0`)
 * * `else_args` - valid array of `else_count` elements (or null if `else_count == 0`)
 */
void grainlift_builder_ins_brif(struct grainliftFunctionBuilder *b,
                                struct grainliftValue cond,
                                struct grainliftBlock thenBlock,
                                const struct grainliftValue *thenArgs,
                                size_t thenCount,
                                struct grainliftBlock elseBlock,
                                const struct grainliftValue *elseArgs,
                                size_t elseCount);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_bswap(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_bxor(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 * * `args` - valid array of `count` elements (or null if `count == 0`)
 * * `out_results` - mutable array of `max_out_results` elements (or null if `max_out_results == 0`)
 */
size_t grainlift_builder_ins_call(struct grainliftFunctionBuilder *b,
                                  struct grainliftFuncRef funcRef,
                                  const struct grainliftValue *args,
                                  size_t count,
                                  struct grainliftValue *outResults,
                                  size_t maxOutResults);

/**
 * * `b` - non-null, does not take ownership
 * * `args` - valid array of `count` elements (or null if `count == 0`)
 * * `out_results` - mutable array of `max_out_results` elements (or null if `max_out_results == 0`)
 */
size_t grainlift_builder_ins_call_indirect(struct grainliftFunctionBuilder *b,
                                           struct grainliftSigRef sigRef,
                                           struct grainliftValue callee,
                                           const struct grainliftValue *args,
                                           size_t nargs,
                                           struct grainliftValue *outResults,
                                           size_t maxOutResults);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_ceil(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_clz(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_ctz(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_f32const(struct grainliftFunctionBuilder *b, float imm);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_f64const(struct grainliftFunctionBuilder *b, double imm);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fabs(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fadd(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fcmp(struct grainliftFunctionBuilder *b,
                                                 GrainliftFloatCC cc,
                                                 struct grainliftValue lhs,
                                                 struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fcopysign(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fcvt_from_sint(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fcvt_from_uint(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fcvt_to_sint(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fcvt_to_uint(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fdemote(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fdiv(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_floor(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fma(struct grainliftFunctionBuilder *b,
                                                struct grainliftValue a,
                                                struct grainliftValue bVal,
                                                struct grainliftValue c);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fmax(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fmin(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fmul(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fneg(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fpromote(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fsqrt(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_fsub(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_iadd(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_icmp(struct grainliftFunctionBuilder *b,
                                                 GrainliftIntCC cc,
                                                 struct grainliftValue lhs,
                                                 struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_iconst(struct grainliftFunctionBuilder *b, GrainliftType ty, int64_t imm);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_imul(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_ineg(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_ireduce(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_ishl(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_isub(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 * * **args** - valid array of `count` elements (or null if `count == 0`)
 */
void grainlift_builder_ins_jump(struct grainliftFunctionBuilder *b, struct grainliftBlock block, const struct grainliftValue *args, size_t count);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_load(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue ptr, int32_t offset);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_nearest(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_popcnt(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 * * `values` - valid array of `count` elements (or null if `count == 0`)
 */
void grainlift_builder_ins_return(struct grainliftFunctionBuilder *b, const struct grainliftValue *values, size_t count);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_rotl(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_rotr(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_sadd_sat(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_sdiv(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_select(struct grainliftFunctionBuilder *b,
                                                   struct grainliftValue a,
                                                   struct grainliftValue bVal,
                                                   struct grainliftValue c);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_sextend(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_smax(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_smin(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_srem(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_sshr(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_ssub_sat(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_stack_addr(struct grainliftFunctionBuilder *b,
                                                       GrainliftType pointerType,
                                                       struct grainliftStackSlot slot,
                                                       int32_t offset);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_stack_load(struct grainliftFunctionBuilder *b,
                                                       GrainliftType pointerType,
                                                       GrainliftType ty,
                                                       struct grainliftStackSlot slot,
                                                       int32_t offset);

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_ins_stack_store(struct grainliftFunctionBuilder *b,
                                       GrainliftType pointerType,
                                       struct grainliftValue val,
                                       struct grainliftStackSlot slot,
                                       int32_t offset);

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_ins_store(struct grainliftFunctionBuilder *b, struct grainliftValue val, struct grainliftValue ptr, int32_t offset);

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_ins_trap(struct grainliftFunctionBuilder *b, GrainliftTrapCode code);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_trunc(struct grainliftFunctionBuilder *b, struct grainliftValue arg);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_uadd_sat(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_udiv(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_uextend(struct grainliftFunctionBuilder *b, GrainliftType ty, struct grainliftValue val);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_umax(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_umin(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_urem(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_ushr(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_ins_usub_sat(struct grainliftFunctionBuilder *b, struct grainliftValue lhs, struct grainliftValue rhs);

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_seal_all_blocks(struct grainliftFunctionBuilder *b);

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_seal_block(struct grainliftFunctionBuilder *b, struct grainliftBlock block);

/**
 * * `b` - non-null, does not take ownership
 */
void grainlift_builder_switch_to_block(struct grainliftFunctionBuilder *b, struct grainliftBlock block);

/**
 * * `b` - non-null, does not take ownership
 */
struct grainliftValue grainlift_builder_use_var(struct grainliftFunctionBuilder *b, struct grainliftVariable var);

void grainlift_clear_last_error(void);

/**
 * * `ctx` - non-null, does not take ownership
 */
void grainlift_context_clear(struct grainliftContext *ctx);

/**
 * * `ctx` - non-null, does not take ownership
 * * `isa` - non-null, does not take ownership
 */
GrainliftErrorCode grainlift_context_compile(struct grainliftContext *ctx, struct grainliftIsa *isa);

/**
 * * `ctx` - non-null, does not take ownership
 * * `out` - mutable buffer of atleast `out_len` bytes
 */
GrainliftErrorCode grainlift_context_compiled_code_copy(struct grainliftContext *ctx, uint8_t *out, size_t outLen);

/**
 * * `ctx` - non-null, does not take ownership
 */
size_t grainlift_context_compiled_code_size(struct grainliftContext *ctx);

/**
 * * `ctx` - non-null, transfers ownership
 */
void grainlift_context_free(struct grainliftContext *ctx);

/**
 * * result must be freed with `grainlift_context_free`.
 */
struct grainliftContext *grainlift_context_new(void);

/**
 * * `ctx` - non-null, does not take ownership
 * * `func` - non-null, does not take ownership, cloned internally
 */
GrainliftErrorCode grainlift_context_set_function(struct grainliftContext *ctx, struct grainliftFunction *func);

/**
 * * `d` - non-null, does not take ownership
 */
void grainlift_data_desc_clear(struct grainliftDataIdDescription *d);

/**
 * * `d` - non-null, does not take ownership
 * * `data` - valid buffer of atleast `len` bytes
 */
void grainlift_data_desc_define(struct grainliftDataIdDescription *d, const uint8_t *data, size_t len);

/**
 * * `d` - non-null, does not take ownership
 */
void grainlift_data_desc_define_zeroinit(struct grainliftDataIdDescription *d, size_t len);

/**
 * * `d` - non-null, transfers ownership
 */
void grainlift_data_desc_free(struct grainliftDataIdDescription *d);

/**
 * * result must be freed with `grainlift_data_desc_free`.
 */
struct grainliftDataIdDescription *grainlift_data_desc_new(void);

/**
 * * `d` - non-null, does not take ownership
 */
void grainlift_data_desc_set_align(struct grainliftDataIdDescription *d, uint64_t align);

/**
 * * `d` - non-null, does not take ownership
 * * `seg` - non-null, valid null-terminated UTF-8 string
 * * `sec` - non-null, valid null-terminated UTF-8 string
 */
void grainlift_data_desc_set_segment_section(struct grainliftDataIdDescription *d, const char *seg, const char *sec, uint32_t machoFlags);

/**
 * * `d` - non-null, does not take ownership
 */
void grainlift_data_desc_set_used(struct grainliftDataIdDescription *d, bool used);

/**
 * * `ctx` - non-null, does not take ownership
 * * result must be freed with `grainlift_display_free`.
 */
char *grainlift_display_context(struct grainliftContext *ctx);

/**
 * * `f` - non-null, does not take ownership
 * * result must be freed with `grainlift_display_free`.
 */
char *grainlift_display_flags(struct grainliftFlags *f);

/**
 * * `s` - non-null, transfers ownership
 */
void grainlift_display_free(char *s);

/**
 * * `func` - non-null, does not take ownership
 * * result must be freed with `grainlift_display_free`.
 */
char *grainlift_display_function(struct grainliftFunction *func);

/**
 * * `isa` - non-null, does not take ownership
 * * result must be freed with `grainlift_display_free`.
 */
char *grainlift_display_isa(struct grainliftIsa *isa);

/**
 * * `sig` - non-null, does not take ownership
 * * result must be freed with `grainlift_display_free`.
 */
char *grainlift_display_signature(struct grainliftSignature *sig);

/**
 * * `b` - non-null, transfers ownership
 * * result must be freed with `grainlift_flags_free`.
 */
struct grainliftFlags *grainlift_flags_builder_finish(struct grainliftFlagsBuilder *b);

/**
 * * `b` - non-null, transfers ownership
 */
void grainlift_flags_builder_free(struct grainliftFlagsBuilder *b);

/**
 * * result must be freed with `grainlift_flags_builder_free`.
 */
struct grainliftFlagsBuilder *grainlift_flags_builder_new(void);

/**
 * * `b` - non-null, does not take ownership
 * * `key` - non-null, valid null-terminated UTF-8 string
 * * `value` - non-null, valid null-terminated UTF-8 string
 */
GrainliftErrorCode grainlift_flags_builder_set(struct grainliftFlagsBuilder *b, const char *key, const char *value);

/**
 * * `f` - non-null, transfers ownership
 */
void grainlift_flags_free(struct grainliftFlags *f);

/**
 * * `c` - non-null, transfers ownership
 */
void grainlift_function_builder_context_free(struct grainliftFunctionBuilderContext *c);

/**
 * * result must be freed with `grainlift_function_builder_context_free`.
 */
struct grainliftFunctionBuilderContext *grainlift_function_builder_context_new(void);

/**
 * * `b` - non-null, transfers ownership
 * * `isa` - non-null, does not take ownership
 */
void grainlift_function_builder_finalize(struct grainliftFunctionBuilder *b, struct grainliftIsa *isa);

/**
 * * `b` - non-null, transfers ownership
 */
void grainlift_function_builder_free(struct grainliftFunctionBuilder *b);

/**
 * * `func` - non-null, does not take ownership
 * * `fb_ctx` - non-null, does not take ownership
 * * result must be freed with `grainlift_function_builder_free`.
 */
struct grainliftFunctionBuilder *grainlift_function_builder_new(struct grainliftFunction *func, struct grainliftFunctionBuilderContext *fbCtx);

/**
 * * `f` - non-null, transfers ownership
 */
void grainlift_function_free(struct grainliftFunction *f);

/**
 * * `name` - valid null-terminated UTF-8 string or null
 * * `sig` - non-null, does not take ownership
 * * result must be freed with `grainlift_function_free`.
 */
struct grainliftFunction *grainlift_function_new(const char *name, struct grainliftSignature *sig);

/**
 * * `isa` - non-null, transfers ownership
 */
void grainlift_isa_free(struct grainliftIsa *isa);

/**
 * * `triple` - non-null, valid null-terminated UTF-8 string
 * * `flags` - non-null, does not take ownership, cloned internally
 */
struct grainliftIsa *grainlift_isa_lookup(const char *triple, struct grainliftFlags *flags);

/**
 * * `isa` - non-null, does not take ownership
 */
uint8_t grainlift_isa_pointer_bits(struct grainliftIsa *isa);

const char *grainlift_last_error_message(void);

/**
 * * `m` - non-null, does not take ownership
 * * `name` - non-null, valid null-terminated UTF-8 string
 */
struct grainliftDataId grainlift_module_declare_data(struct grainliftObjectModule *m,
                                                     const char *name,
                                                     enum GrainliftLinkage linkage,
                                                     bool writable,
                                                     bool tls);

/**
 * * `m` - non-null, does not take ownership
 * * `b` - non-null, does not take ownership
 */
struct grainliftGlobalValue grainlift_module_declare_data_in_func(struct grainliftObjectModule *m,
                                                                  struct grainliftDataId dataId,
                                                                  struct grainliftFunctionBuilder *b);

/**
 * * `m` - non-null, does not take ownership
 * * `b` - non-null, does not take ownership
 */
struct grainliftFuncRef grainlift_module_declare_func_in_func(struct grainliftObjectModule *m,
                                                              struct grainliftFuncId funcId,
                                                              struct grainliftFunctionBuilder *b);

/**
 * * `m` - non-null, does not take ownership
 * * `name` - non-null, valid null-terminated UTF-8 string
 * * `sig` - non-null, does not take ownership
 */
struct grainliftFuncId grainlift_module_declare_function(struct grainliftObjectModule *m,
                                                         const char *name,
                                                         enum GrainliftLinkage linkage,
                                                         struct grainliftSignature *sig);

/**
 * * `m` - non-null, does not take ownership
 * * `data_desc` - non-null, does not take ownership
 */
GrainliftErrorCode grainlift_module_define_data(struct grainliftObjectModule *m,
                                                struct grainliftDataId dataId,
                                                const struct grainliftDataIdDescription *dataDesc);

/**
 * * `m` - non-null, does not take ownership
 * * `ctx` - non-null, does not take ownership
 */
GrainliftErrorCode grainlift_module_define_function(struct grainliftObjectModule *m, struct grainliftFuncId funcId, struct grainliftContext *ctx);

/**
 * * `m` - non-null, transfers ownership
 * * result must be freed with `grainlift_object_product_free`.
 */
struct grainliftObjectProduct *grainlift_module_finish(struct grainliftObjectModule *m);

/**
 * * `m` - non-null, transfers ownership
 */
void grainlift_module_free(struct grainliftObjectModule *m);

/**
 * * `builder` - non-null, transfers ownership
 * * result must be freed with `grainlift_module_free`.
 */
struct grainliftObjectModule *grainlift_module_new(struct grainliftObjectBuilder *builder);

/**
 * * `ob` - non-null, transfers ownership
 */
void grainlift_object_builder_free(struct grainliftObjectBuilder *ob);

/**
 * * `isa` - non-null, transfers ownership
 * * `name` - non-null, valid null-terminated UTF-8 string
 * * result must be freed with `grainlift_object_builder_free`.
 */
struct grainliftObjectBuilder *grainlift_object_builder_new(struct grainliftIsa *isa, const char *name);

/**
 * * `product` - non-null, transfers ownership
 * * `out_bytes` - mutable buffer of atleast `out_len` bytes
 */
void grainlift_object_product_emit(struct grainliftObjectProduct *product, uint8_t **outBytes, size_t *outLen);

/**
 * * `product` - non-null, transfers ownership
 */
void grainlift_object_product_free(struct grainliftObjectProduct *product);

/**
 * * `sig` - non-null, does not take ownership
 */
void grainlift_signature_add_param(struct grainliftSignature *sig, GrainliftType ty);

/**
 * * `sig` - non-null, does not take ownership
 */
void grainlift_signature_add_return(struct grainliftSignature *sig, GrainliftType ty);

/**
 * * `s` - non-null, transfers ownership
 */
void grainlift_signature_free(struct grainliftSignature *s);

/**
 * * result must be freed with `grainlift_signature_free`.
 */
struct grainliftSignature *grainlift_signature_new(GrainliftCallConv cc);

void grainlift_string_free(char *s);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus
