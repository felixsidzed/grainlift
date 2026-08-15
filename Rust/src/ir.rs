#![allow(unsafe_op_in_unsafe_fn)]

use std::os::raw::c_char;
use std::ffi::{CStr, CString};

use cranelift_codegen::isa::{CallConv};
use cranelift_codegen::ir::{self, AbiParam, StackSlot, condcodes::*};
use cranelift_frontend::{FunctionBuilder, FunctionBuilderContext, Variable};

use crate::ffi_fn;
use crate::handle::define_handle;

#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftBlock { id: u32, }
#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftValue { id: u32, }
#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftSigRef { id: u32, }
#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftFuncRef { id: u32, }
#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftVariable { id: u32, }
#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftStackSlot { id: u32, }

impl Default for grainliftBlock { fn default() -> Self { Self { id: u32::MAX } } }
impl Default for grainliftValue { fn default() -> Self { Self { id: u32::MAX } } }
impl Default for grainliftVariable { fn default() -> Self { Self { id: u32::MAX } } }
impl Default for grainliftStackSlot { fn default() -> Self { Self { id: u32::MAX } } }
impl Default for grainliftFuncRef { fn default() -> Self { Self { id: u32::MAX } } }
impl Default for grainliftSigRef { fn default() -> Self { Self { id: u32::MAX } } }

impl From<ir::Block> for grainliftBlock { fn from(b: ir::Block) -> Self { Self { id: b.as_u32() } } }
impl From<grainliftBlock> for ir::Block { fn from(b: grainliftBlock) -> Self { ir::Block::from_u32(b.id) }  }
impl From<ir::Value> for grainliftValue { fn from(v: ir::Value) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftValue> for ir::Value { fn from(v: grainliftValue) -> Self { ir::Value::from_u32(v.id) } }
impl From<Variable> for grainliftVariable { fn from(v: Variable) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftVariable> for Variable { fn from(v: grainliftVariable) -> Self { Variable::from_u32(v.id) } }
impl From<StackSlot> for grainliftStackSlot { fn from(v: StackSlot) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftStackSlot> for StackSlot { fn from(v: grainliftStackSlot) -> Self { StackSlot::from_u32(v.id) } }
impl From<ir::FuncRef> for grainliftFuncRef { fn from(v: ir::FuncRef) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftFuncRef> for ir::FuncRef { fn from(v: grainliftFuncRef) -> Self { ir::FuncRef::from_u32(v.id) } }
impl From<ir::SigRef> for grainliftSigRef { fn from(v: ir::SigRef) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftSigRef> for ir::SigRef { fn from(v: grainliftSigRef) -> Self { ir::SigRef::from_u32(v.id) } }

#[repr(i32)]
#[derive(Copy, Clone)]
pub enum GrainliftType {
	I8 = 0,
	I16 = 1,
	I32 = 2,
	I64 = 3,
	I128 = 4,
	F32 = 5,
	F64 = 6,
}

impl GrainliftType {
	pub fn to_ir(self) -> ir::Type {
		match self {
			GrainliftType::I8 => ir::types::I8,
			GrainliftType::I16 => ir::types::I16,
			GrainliftType::I32 => ir::types::I32,
			GrainliftType::I64 => ir::types::I64,
			GrainliftType::I128 => ir::types::I128,
			GrainliftType::F32 => ir::types::F32,
			GrainliftType::F64 => ir::types::F64,
		}
	}
}

#[repr(i32)]
#[derive(Copy, Clone)]
pub enum GrainliftCallConv {
	Fast = 0,
	Tail = 1,
	SystemV = 2,
	WindowsFastcall = 3,
	AppleAarch64 = 4,
	Probestack = 5,
	Winch = 6,
	PreserveAll = 7,
}

impl GrainliftCallConv {
	pub fn to_ir(self) -> CallConv {
		match self {
			GrainliftCallConv::Fast => CallConv::Fast,
			GrainliftCallConv::Tail => CallConv::Tail,
			GrainliftCallConv::SystemV => CallConv::SystemV,
			GrainliftCallConv::WindowsFastcall => CallConv::WindowsFastcall,
			GrainliftCallConv::AppleAarch64 => CallConv::AppleAarch64,
			GrainliftCallConv::Probestack => CallConv::Probestack,
			GrainliftCallConv::Winch => CallConv::Winch,
			GrainliftCallConv::PreserveAll => CallConv::PreserveAll,
		}
	}
}

#[repr(i32)]
#[derive(Copy, Clone)]
pub enum GrainliftIntCC {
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
}

impl GrainliftIntCC {
	pub fn to_ir(self) -> IntCC {
		match self {
			GrainliftIntCC::IEq => IntCC::Equal,
			GrainliftIntCC::INeq => IntCC::NotEqual,
			GrainliftIntCC::ISLt => IntCC::SignedLessThan,
			GrainliftIntCC::ISLe => IntCC::SignedLessThanOrEqual,
			GrainliftIntCC::ISGt => IntCC::SignedGreaterThan,
			GrainliftIntCC::ISGe => IntCC::SignedGreaterThanOrEqual,
			GrainliftIntCC::IULt => IntCC::UnsignedLessThan,
			GrainliftIntCC::IULe => IntCC::UnsignedLessThanOrEqual,
			GrainliftIntCC::IUGt => IntCC::UnsignedGreaterThan,
			GrainliftIntCC::IUGe => IntCC::UnsignedGreaterThanOrEqual,
		}
	}
}

#[repr(i32)]
#[derive(Copy, Clone)]
pub enum GrainliftFloatCC {
	FOEq = 0,
	FONeq = 1,
	FOLt = 2,
	FOLe = 3,
	FOGt = 4,
	FOGe = 5,
}

impl GrainliftFloatCC {
	pub fn to_ir(self) -> FloatCC {
		match self {
			GrainliftFloatCC::FOEq => FloatCC::Equal,
			GrainliftFloatCC::FONeq => FloatCC::NotEqual,
			GrainliftFloatCC::FOLt => FloatCC::LessThan,
			GrainliftFloatCC::FOLe => FloatCC::LessThanOrEqual,
			GrainliftFloatCC::FOGt => FloatCC::GreaterThan,
			GrainliftFloatCC::FOGe => FloatCC::GreaterThanOrEqual,
		}
	}
}

#[repr(i32)]
#[derive(Copy, Clone)]
pub enum GrainliftTrapCode {
	StackOverflow = 0,
	IntegerOverflow = 1,
	HeapOutOfBounds = 2,
	IntegerDivisionByZero = 3,
	BadConversionToInteger = 4,
}

impl GrainliftTrapCode {
	pub fn to_ir(self) -> ir::TrapCode {
		match self {
			GrainliftTrapCode::StackOverflow => ir::TrapCode::STACK_OVERFLOW,
			GrainliftTrapCode::IntegerOverflow => ir::TrapCode::INTEGER_OVERFLOW,
			GrainliftTrapCode::HeapOutOfBounds => ir::TrapCode::HEAP_OUT_OF_BOUNDS,
			GrainliftTrapCode::IntegerDivisionByZero => ir::TrapCode::INTEGER_DIVISION_BY_ZERO,
			GrainliftTrapCode::BadConversionToInteger => ir::TrapCode::BAD_CONVERSION_TO_INTEGER,
		}
	}
}

#[repr(i32)]
#[derive(Copy, Clone)]
pub enum GrainliftBinOp {
	Iadd = 0,
	Isub = 1,
	Imul = 2,
	Sdiv = 3,
	Udiv = 4,
	Srem = 5,
	Urem = 6,
	Band = 7,
	Bor = 8,
	Bxor = 9,
	Ishl = 10,
	Sshr = 11,
	Ushr = 12,
	Fadd = 13,
	Fsub = 14,
	Fmul = 15,
	Fdiv = 16,
}

// ######################################## Signature

define_handle!(grainliftSignature, ir::Signature);

ffi_fn!(/// * result must be freed with `grainlift_signature_free`.
fn grainlift_signature_new(cc: GrainliftCallConv) -> *mut grainliftSignature {
	grainliftSignature::into_ptr(ir::Signature::new(cc.to_ir()))
});

/// * `s` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_signature_free(s: *mut grainliftSignature) {
	grainliftSignature::free_ptr(s);
}

ffi_fn!(/// * `sig` - non-null, does not take ownership
fn grainlift_signature_add_param(sig: *mut grainliftSignature, ty: GrainliftType) {
	grainliftSignature::from_ptr(sig).params.push(AbiParam::new(ty.to_ir()));
});

ffi_fn!(/// * `sig` - non-null, does not take ownership
fn grainlift_signature_add_return(sig: *mut grainliftSignature, ty: GrainliftType) {
	grainliftSignature::from_ptr(sig).returns.push(AbiParam::new(ty.to_ir()));
});

// ######################################## Function

define_handle!(grainliftFunction, ir::Function);

ffi_fn!(/// * `name` - valid null-terminated UTF-8 string or null
/// * `sig` - non-null, does not take ownership
/// * result must be freed with `grainlift_function_free`.
fn grainlift_function_new(name: *const c_char, sig: *mut grainliftSignature) -> *mut grainliftFunction {
	if sig.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let name_str = if name.is_null() {
		""
	} else {
		match CStr::from_ptr(name).to_str() {
			Ok(s) => s,
			Err(_) => { crate::error::set_last_error("invalid utf8"); return std::ptr::null_mut(); }
		}
	};
	let sig_ref = grainliftSignature::from_ptr(sig);
	let user_name = ir::UserFuncName::testcase(name_str);
	grainliftFunction::into_ptr(ir::Function::with_name_signature(user_name, sig_ref.clone()))
});

/// * `f` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_function_free(f: *mut grainliftFunction) {
	grainliftFunction::free_ptr(f);
}

ffi_fn!(/// * `func` - non-null, does not take ownership
fn grainlift_function_display(func: *mut grainliftFunction) -> *mut c_char {
	if func.is_null() { return std::ptr::null_mut(); }
	let s = grainliftFunction::from_ptr(func).to_string();
	CString::new(s).unwrap_or_default().into_raw()
});

// ######################################## FunctionBuilderContext

define_handle!(grainliftFunctionBuilderContext, FunctionBuilderContext);

ffi_fn!(/// * result must be freed with `grainlift_function_builder_context_free`.
fn grainlift_function_builder_context_new() -> *mut grainliftFunctionBuilderContext {
	grainliftFunctionBuilderContext::into_ptr(FunctionBuilderContext::new())
});

/// * `c` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_function_builder_context_free(c: *mut grainliftFunctionBuilderContext) {
	grainliftFunctionBuilderContext::free_ptr(c);
}

// ######################################## FunctionBuilderHandle

pub struct FunctionBuilderHandle {
	pub builder: FunctionBuilder<'static>,
}
define_handle!(grainliftFunctionBuilder, FunctionBuilderHandle);

ffi_fn!(/// * `func` - non-null, does not take ownership
/// * `fb_ctx` - non-null, does not take ownership
/// * result must be freed with `grainlift_function_builder_free`.
fn grainlift_function_builder_new(func: *mut grainliftFunction, fb_ctx: *mut grainliftFunctionBuilderContext) -> *mut grainliftFunctionBuilder {
	if func.is_null() || fb_ctx.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let func_ref: &'static mut ir::Function = std::mem::transmute(grainliftFunction::from_ptr(func));
	let ctx_ref: &'static mut FunctionBuilderContext = std::mem::transmute(grainliftFunctionBuilderContext::from_ptr(fb_ctx));
	let builder = FunctionBuilder::new(func_ref, ctx_ref);
	grainliftFunctionBuilder::into_ptr(FunctionBuilderHandle { builder })
});

/// * `b` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_function_builder_free(b: *mut grainliftFunctionBuilder) {
	grainliftFunctionBuilder::free_ptr(b);
}

/// * `b` - non-null, transfers ownership
/// * `isa` - non-null, does not take ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_function_builder_finalize(b: *mut grainliftFunctionBuilder, isa: *mut crate::core::grainliftIsa) {
	if b.is_null() {
		return;
	}
	let handle = Box::from_raw(b as *mut FunctionBuilderHandle);
	let _ = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| handle.builder.finalize(
		crate::core::grainliftIsa::from_ptr(isa).frontend_config()
	)));
}
