use crate::ir::*;
use crate::ffi_fn;

use cranelift_codegen::ir;
use cranelift_codegen::ir::InstBuilder;
use cranelift_codegen::ir::immediates::Offset32;

macro_rules! builder_mut { ($b:expr) => { (&mut grainliftFunctionBuilder::from_ptr($b).builder) }; }

macro_rules! define_unops {
	($($name:ident => $op:ident),* $(,)?) => {$(
		ffi_fn!(/// * `b` - non-null, does not take ownership
		fn $name(b: *mut grainliftFunctionBuilder, arg: grainliftValue) -> grainliftValue {
			builder_mut!(b).ins().$op(arg.into()).into()
		});
	)*};
}

macro_rules! define_binops {
	($($name:ident => $op:ident),* $(,)?) => {$(
		ffi_fn!(/// * `b` - non-null, does not take ownership
		fn $name(b: *mut grainliftFunctionBuilder, lhs: grainliftValue, rhs: grainliftValue) -> grainliftValue {
			builder_mut!(b).ins().$op(lhs.into(), rhs.into()).into()
		});
	)*};
}

macro_rules! define_ternops {
	($($name:ident => $op:ident),* $(,)?) => {$(
		ffi_fn!(/// * `b` - non-null, does not take ownership
		fn $name(b: *mut grainliftFunctionBuilder, a: grainliftValue, b_val: grainliftValue, c: grainliftValue) -> grainliftValue {
			builder_mut!(b).ins().$op(a.into(), b_val.into(), c.into()).into()
		});
	)*};
}

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_create_block(b: *mut grainliftFunctionBuilder) -> grainliftBlock {
	builder_mut!(b).create_block().into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_append_block_params_for_function_params(b: *mut grainliftFunctionBuilder, block: grainliftBlock) {
	builder_mut!(b).append_block_params_for_function_params(block.into());
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_switch_to_block(b: *mut grainliftFunctionBuilder, block: grainliftBlock) {
	builder_mut!(b).switch_to_block(block.into());
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_seal_block(b: *mut grainliftFunctionBuilder, block: grainliftBlock) {
	builder_mut!(b).seal_block(block.into());
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_seal_all_blocks(b: *mut grainliftFunctionBuilder) {
	builder_mut!(b).seal_all_blocks();
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_block_params_count(b: *mut grainliftFunctionBuilder, block: grainliftBlock) -> usize {
	builder_mut!(b).func.dfg.block_params(block.into()).len()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_block_param(b: *mut grainliftFunctionBuilder, block: grainliftBlock, index: usize) -> grainliftValue {
	builder_mut!(b).func.dfg.block_params(block.into())[index].into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_declare_var(b: *mut grainliftFunctionBuilder, ty: GrainliftType) -> grainliftVariable {
	builder_mut!(b).declare_var(ty.to_ir()).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_def_var(b: *mut grainliftFunctionBuilder, var: grainliftVariable, value: grainliftValue) {
	builder_mut!(b).def_var(var.into(), value.into());
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_use_var(b: *mut grainliftFunctionBuilder, var: grainliftVariable) -> grainliftValue {
	builder_mut!(b).use_var(var.into()).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_iconst(b: *mut grainliftFunctionBuilder, ty: GrainliftType, imm: i64) -> grainliftValue {
	builder_mut!(b).ins().iconst(ty.to_ir(), imm).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_f32const(b: *mut grainliftFunctionBuilder, imm: f32) -> grainliftValue {
	builder_mut!(b).ins().f32const(imm).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_f64const(b: *mut grainliftFunctionBuilder, imm: f64) -> grainliftValue {
	builder_mut!(b).ins().f64const(imm).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_icmp(b: *mut grainliftFunctionBuilder, cc: GrainliftIntCC, lhs: grainliftValue, rhs: grainliftValue) -> grainliftValue {
	builder_mut!(b).ins().icmp(cc.to_ir(), lhs.into(), rhs.into()).into()
});

define_binops! {
	grainlift_builder_ins_iadd => iadd,
	grainlift_builder_ins_isub => isub,
	grainlift_builder_ins_imul => imul,
	grainlift_builder_ins_sdiv => sdiv,
	grainlift_builder_ins_udiv => udiv,
	grainlift_builder_ins_srem => srem,
	grainlift_builder_ins_urem => urem,
	grainlift_builder_ins_band => band,
	grainlift_builder_ins_bor => bor,
	grainlift_builder_ins_bxor => bxor,
	grainlift_builder_ins_ishl => ishl,
	grainlift_builder_ins_sshr => sshr,
	grainlift_builder_ins_ushr => ushr,
	grainlift_builder_ins_rotl => rotl,
	grainlift_builder_ins_rotr => rotr,
	grainlift_builder_ins_sadd_sat => sadd_sat,
	grainlift_builder_ins_uadd_sat => uadd_sat,
	grainlift_builder_ins_ssub_sat => ssub_sat,
	grainlift_builder_ins_usub_sat => usub_sat,
	grainlift_builder_ins_smin => smin,
	grainlift_builder_ins_umin => umin,
	grainlift_builder_ins_smax => smax,
	grainlift_builder_ins_umax => umax,
	grainlift_builder_ins_fadd => fadd,
	grainlift_builder_ins_fsub => fsub,
	grainlift_builder_ins_fmul => fmul,
	grainlift_builder_ins_fdiv => fdiv,
	grainlift_builder_ins_fmin => fmin,
	grainlift_builder_ins_fmax => fmax,
	grainlift_builder_ins_fcopysign => fcopysign,
}

define_unops! {
	grainlift_builder_ins_ineg => ineg,
	grainlift_builder_ins_bnot => bnot,
	grainlift_builder_ins_bswap => bswap,
	grainlift_builder_ins_bitrev => bitrev,
	grainlift_builder_ins_clz => clz,
	grainlift_builder_ins_ctz => ctz,
	grainlift_builder_ins_popcnt => popcnt,
	grainlift_builder_ins_fneg => fneg,
	grainlift_builder_ins_fabs => fabs,
	grainlift_builder_ins_fsqrt => sqrt,
	grainlift_builder_ins_ceil => ceil,
	grainlift_builder_ins_floor => floor,
	grainlift_builder_ins_trunc => trunc,
	grainlift_builder_ins_nearest => nearest,
}

define_ternops! {
	grainlift_builder_ins_select => select,
	grainlift_builder_ins_bitselect => bitselect,
	grainlift_builder_ins_fma => fma,
}

fn to_value_vec(ptr: *const grainliftValue, count: usize) -> Vec<ir::Value> {
	if ptr.is_null() || count == 0 {
		Vec::new()
	} else {
		unsafe { std::slice::from_raw_parts(ptr, count).iter().map(|v| (*v).into()).collect() }
	}
}

fn to_block_arg_vec(ptr: *const grainliftValue, count: usize) -> Vec<ir::BlockArg> {
	to_value_vec(ptr, count).into_iter().map(ir::BlockArg::Value).collect()
}

ffi_fn!(/// * `b` - non-null, does not take ownership
/// * `values` - valid array of `count` elements (or null if `count == 0`)
fn grainlift_builder_ins_return(b: *mut grainliftFunctionBuilder, values: *const grainliftValue, count: usize) {
	let vals = to_value_vec(values, count);
	builder_mut!(b).ins().return_(&vals);
});

ffi_fn!(/// * `b` - non-null, does not take ownership
/// * **args** - valid array of `count` elements (or null if `count == 0`)
fn grainlift_builder_ins_jump(b: *mut grainliftFunctionBuilder, block: grainliftBlock, args: *const grainliftValue, count: usize) {
	let vals = to_block_arg_vec(args, count);
	builder_mut!(b).ins().jump(block.into(), &vals);
});

ffi_fn!(/// * `b` - non-null, does not take ownership
/// * `then_args` - valid array of `then_count` elements (or null if `then_count == 0`)
/// * `else_args` - valid array of `else_count` elements (or null if `else_count == 0`)
fn grainlift_builder_ins_brif(
	b: *mut grainliftFunctionBuilder,
	cond: grainliftValue,
	then_block: grainliftBlock,
	then_args: *const grainliftValue,
	then_count: usize,
	else_block: grainliftBlock,
	else_args: *const grainliftValue,
	else_count: usize
) {
	let tv = to_block_arg_vec(then_args, then_count);
	let ev = to_block_arg_vec(else_args, else_count);
	builder_mut!(b).ins().brif(cond.into(), then_block.into(), &tv, else_block.into(), &ev);
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_fcmp(
	b: *mut grainliftFunctionBuilder,
	cc: GrainliftFloatCC,
	lhs: grainliftValue,
	rhs: grainliftValue
) -> grainliftValue {
	builder_mut!(b).ins().fcmp(cc.to_ir(), lhs.into(), rhs.into()).into()
});

macro_rules! define_conv_ops {
	($($name:ident => $op:ident),* $(,)?) => {$(
		ffi_fn!(/// * `b` - non-null, does not take ownership
		fn $name(b: *mut grainliftFunctionBuilder, ty: GrainliftType, val: grainliftValue) -> grainliftValue {
			builder_mut!(b).ins().$op(ty.to_ir(), val.into()).into()
		});
	)*};
}

define_conv_ops! {
	grainlift_builder_ins_uextend => uextend,
	grainlift_builder_ins_sextend => sextend,
	grainlift_builder_ins_ireduce => ireduce,
	grainlift_builder_ins_fcvt_to_sint => fcvt_to_sint,
	grainlift_builder_ins_fcvt_to_uint => fcvt_to_uint,
	grainlift_builder_ins_fcvt_from_sint => fcvt_from_sint,
	grainlift_builder_ins_fcvt_from_uint => fcvt_from_uint,
	grainlift_builder_ins_fpromote => fpromote,
	grainlift_builder_ins_fdemote => fdemote,
}

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_bitcast(b: *mut grainliftFunctionBuilder,ty: GrainliftType,val: grainliftValue)->grainliftValue {
    builder_mut!(b).ins().bitcast(ty.to_ir(),ir::MemFlagsData::new(),val.into()).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_load(
	b: *mut grainliftFunctionBuilder,
	ty: GrainliftType,
	ptr: grainliftValue,
	offset: i32
) -> grainliftValue {
	builder_mut!(b).ins().load(ty.to_ir(), ir::MemFlagsData::new(), ptr.into(), Offset32::new(offset)).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_store(
	b: *mut grainliftFunctionBuilder,
	val: grainliftValue,
	ptr: grainliftValue,
	offset: i32
) {
	builder_mut!(b).ins().store(ir::MemFlagsData::new(), val.into(), ptr.into(), Offset32::new(offset));
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_stack_addr(
	b: *mut grainliftFunctionBuilder,
	pointer_type: GrainliftType,
	slot: grainliftStackSlot,
	offset: i32
) -> grainliftValue {
	builder_mut!(b).ins().stack_addr(pointer_type.to_ir(), slot.into(), Offset32::new(offset)).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_stack_load(
	b: *mut grainliftFunctionBuilder,
	pointer_type: GrainliftType,
	ty: GrainliftType,
	slot: grainliftStackSlot,
	offset: i32
) -> grainliftValue {
	builder_mut!(b).ins().stack_load(pointer_type.to_ir(), ty.to_ir(), slot.into(), offset).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_stack_store(
	b: *mut grainliftFunctionBuilder,
	pointer_type: GrainliftType,
	val: grainliftValue,
	slot: grainliftStackSlot,
	offset: i32
) {
	builder_mut!(b).ins().stack_store(pointer_type.to_ir(), val.into(), slot.into(), offset);
});

ffi_fn!(/// * `b` - non-null, does not take ownership
/// * `sig` - non-null, does not take ownership, cloned internally
fn grainlift_builder_declare_func_ref(
	b: *mut grainliftFunctionBuilder,
	sig: *mut grainliftSignature
) -> grainliftFuncRef {
	let builder = builder_mut!(b);
	let signature = grainliftSignature::from_ptr(sig).clone();
	
	let ext_data = ir::ExtFuncData {
		name: ir::ExternalName::user(Default::default()),
		signature: builder.import_signature(signature),
		colocated: false,
		patchable: false, // ???
	};
	
	builder.import_function(ext_data).into()
});

ffi_fn!(/// * `b` - non-null, does not take ownership
/// * `args` - valid array of `count` elements (or null if `count == 0`)
/// * `out_results` - mutable array of `max_out_results` elements (or null if `max_out_results == 0`)
fn grainlift_builder_ins_call(
	b: *mut grainliftFunctionBuilder,
	func_ref: grainliftFuncRef,
	args: *const grainliftValue,
	count: usize,
	out_results: *mut grainliftValue,
	max_out_results: usize
) -> usize {
	let vals = to_value_vec(args, count);
	let builder = builder_mut!(b);
	let inst = builder.ins().call(func_ref.into(), &vals);
	let results = builder.inst_results(inst);
	
	let len = results.len();
	if len > 0 && !out_results.is_null() {
		let written = std::cmp::min(len, max_out_results);
		unsafe {
			let slice = std::slice::from_raw_parts_mut(out_results, written);
			for i in 0..written {
				slice[i] = results[i].into();
			}
		}
	}
	len
});

ffi_fn!(/// * `b` - non-null, does not take ownership
/// * `args` - valid array of `count` elements (or null if `count == 0`)
/// * `out_results` - mutable array of `max_out_results` elements (or null if `max_out_results == 0`)
fn grainlift_builder_ins_call_indirect(
	b: *mut grainliftFunctionBuilder,
	sig_ref: grainliftSigRef,
	callee: grainliftValue,
	args: *const grainliftValue,
	nargs: usize,
	out_results: *mut grainliftValue,
	max_out_results: usize
) -> usize {
	let vals = to_value_vec(args, nargs);
	let builder = builder_mut!(b);
	let inst = builder.ins().call_indirect(sig_ref.into(), callee.into(), &vals);
	let results = builder.inst_results(inst);
	
	let len = results.len();
	if len > 0 && !out_results.is_null() {
		let written = std::cmp::min(len, max_out_results);
		unsafe {
			let slice = std::slice::from_raw_parts_mut(out_results, written);
			for i in 0..written {
				slice[i] = results[i].into();
			}
		}
	}
	len
});

ffi_fn!(/// * `b` - non-null, does not take ownership
fn grainlift_builder_ins_trap(
	b: *mut grainliftFunctionBuilder,
	code: GrainliftTrapCode
) {
	builder_mut!(b).ins().trap(code.to_ir());
});
