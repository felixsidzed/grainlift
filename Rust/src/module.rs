#![allow(unsafe_op_in_unsafe_fn)]

use std::ffi::{CStr, c_char};

use cranelift_module::*;
use cranelift_codegen::ir;
use cranelift_object::{ObjectModule, ObjectProduct, ObjectBuilder};

use crate::core::grainliftIsa;
use crate::handle::define_handle;
use crate::codegen::grainliftContext;
use crate::{GrainliftErrorCode, ffi_fn};
use crate::ir::{grainliftFuncRef, grainliftFunctionBuilder, grainliftSignature};

define_handle!(grainliftObjectModule, ObjectModule);
define_handle!(grainliftObjectBuilder, ObjectBuilder);
define_handle!(grainliftObjectProduct, ObjectProduct);
define_handle!(grainliftDataIdDescription, DataDescription);

#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftDataId { id: u32 }
#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftFuncId { id: u32 }
#[repr(C)] #[derive(Copy, Clone)] pub struct grainliftGlobalValue { id: u32 }

impl Default for grainliftDataId { fn default() -> Self { Self { id: u32::MAX } } }
impl Default for grainliftFuncId { fn default() -> Self { Self { id: u32::MAX } } }
impl Default for grainliftGlobalValue { fn default() -> Self { Self { id: u32::MAX } } }

impl From<DataId> for grainliftDataId { fn from(v: DataId) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftDataId> for DataId { fn from(v: grainliftDataId) -> Self { DataId::from_u32(v.id) } }
impl From<FuncId> for grainliftFuncId { fn from(v: FuncId) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftFuncId> for FuncId { fn from(v: grainliftFuncId) -> Self { FuncId::from_u32(v.id) } }
impl From<ir::GlobalValue> for grainliftGlobalValue { fn from(v: ir::GlobalValue) -> Self { Self { id: v.as_u32() } } }
impl From<grainliftGlobalValue> for ir::GlobalValue { fn from(v: grainliftGlobalValue) -> Self { ir::GlobalValue::from_u32(v.id) } }

#[repr(C)]
#[derive(Copy, Clone, Debug, PartialEq, Eq)]
pub enum GrainliftLinkage {
	Import = 0,
	Local = 1,
	Preemptible = 2,
	Export = 3,
}

impl From<GrainliftLinkage> for Linkage {
	fn from(l: GrainliftLinkage) -> Self {
		match l {
			GrainliftLinkage::Import => Linkage::Import,
			GrainliftLinkage::Local => Linkage::Local,
			GrainliftLinkage::Preemptible => Linkage::Preemptible,
			GrainliftLinkage::Export => Linkage::Export,
		}
	}
}

ffi_fn!(/// * result must be freed with `grainlift_data_desc_free`.
fn grainlift_data_desc_new() -> *mut grainliftDataIdDescription {
	grainliftDataIdDescription::into_ptr(DataDescription::new())
});

/// * `d` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_data_desc_free(d: *mut grainliftDataIdDescription) {
	grainliftDataIdDescription::free_ptr(d);
}

ffi_fn!(/// * `d` - non-null, does not take ownership
/// * `data` - valid buffer of atleast `len` bytes
fn grainlift_data_desc_define(d: *mut grainliftDataIdDescription, data: *const u8, len: usize) {
	(&mut grainliftDataIdDescription::from_ptr(d)).define(std::slice::from_raw_parts(data, len).into());
});

ffi_fn!(/// * `d` - non-null, does not take ownership
fn grainlift_data_desc_define_zeroinit(d: *mut grainliftDataIdDescription, len: usize) {
	(&mut grainliftDataIdDescription::from_ptr(d)).define_zeroinit(len);
});

ffi_fn!(/// * `d` - non-null, does not take ownership
fn grainlift_data_desc_clear(d: *mut grainliftDataIdDescription) {
	(&mut grainliftDataIdDescription::from_ptr(d)).clear();
});

ffi_fn!(/// * `d` - non-null, does not take ownership
fn grainlift_data_desc_set_align(d: *mut grainliftDataIdDescription, align: u64) {
	(&mut grainliftDataIdDescription::from_ptr(d)).set_align(align);
});

ffi_fn!(/// * `d` - non-null, does not take ownership
fn grainlift_data_desc_set_used(d: *mut grainliftDataIdDescription, used: bool) {
	(&mut grainliftDataIdDescription::from_ptr(d)).set_used(used);
});

ffi_fn!(/// * `d` - non-null, does not take ownership
/// * `seg` - non-null, valid null-terminated UTF-8 string
/// * `sec` - non-null, valid null-terminated UTF-8 string
fn grainlift_data_desc_set_segment_section(d: *mut grainliftDataIdDescription, seg: *const c_char, sec: *const c_char, macho_flags: u32) {
	if d.is_null() || seg.is_null() || sec.is_null() { return GrainliftErrorCode::NullPointer; }
	
	(&mut grainliftDataIdDescription::from_ptr(d)).set_segment_section(
		match CStr::from_ptr(seg).to_str() { Ok(s) => s, Err(_) => return GrainliftErrorCode::InvalidUtf8 },
		match CStr::from_ptr(sec).to_str() { Ok(s) => s, Err(_) => return GrainliftErrorCode::InvalidUtf8 },
		macho_flags
	);
	GrainliftErrorCode::Ok
});

macro_rules! sig { ($s:expr) => { (&mut grainliftSignature::from_ptr($s)) }; }
macro_rules! module { ($m:expr) => { (&mut grainliftObjectModule::from_ptr($m)) }; }
macro_rules! func_builder { ($b:expr) => { (&mut grainliftFunctionBuilder::from_ptr($b)) }; }

ffi_fn!(/// * `isa` - non-null, transfers ownership
/// * `name` - non-null, valid null-terminated UTF-8 string
/// * result must be freed with `grainlift_object_builder_free`.
fn grainlift_object_builder_new(isa: *mut grainliftIsa, name: *const c_char) -> *mut grainliftObjectBuilder {
	if isa.is_null() || name.is_null() { return std::ptr::null_mut(); }
	let isa = crate::core::grainliftIsa::take_ptr(isa);
	let name = match CStr::from_ptr(name).to_str() { Ok(s) => s, Err(_) => return std::ptr::null_mut() };
	
	match ObjectBuilder::new(isa, name, default_libcall_names()) {
		Ok(b) => grainliftObjectBuilder::into_ptr(b),
		Err(_) => std::ptr::null_mut(),
	}
});

/// * `ob` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_object_builder_free(ob: *mut grainliftObjectBuilder) {
	grainliftObjectBuilder::free_ptr(ob);
}

ffi_fn!(/// * `builder` - non-null, transfers ownership
/// * result must be freed with `grainlift_module_free`.
fn grainlift_module_new(builder: *mut grainliftObjectBuilder) -> *mut grainliftObjectModule {
	if builder.is_null() { return std::ptr::null_mut(); }
	match ObjectModule::new(grainliftObjectBuilder::take_ptr(builder)) {
		m => grainliftObjectModule::into_ptr(m),
	}
});

/// * `m` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_module_free(m: *mut grainliftObjectModule) {
	unsafe { grainliftObjectModule::free_ptr(m) };
}

ffi_fn!(/// * `m` - non-null, does not take ownership
/// * `name` - non-null, valid null-terminated UTF-8 string
fn grainlift_module_declare_data(m: *mut grainliftObjectModule, name: *const c_char, linkage: GrainliftLinkage, writable: bool, tls: bool) -> grainliftDataId {
	if m.is_null() || name.is_null() { return grainliftDataId::default(); }
	let name = match CStr::from_ptr(name).to_str() { Ok(s) => s, Err(_) => return grainliftDataId::default() };
	match module!(m).declare_data(name, linkage.into(), writable, tls) {
		Ok(id) => id.into(),
		Err(_) => grainliftDataId::default(),
	}
});

ffi_fn!(/// * `m` - non-null, does not take ownership
/// * `b` - non-null, does not take ownership
fn grainlift_module_declare_data_in_func(m: *mut grainliftObjectModule, data_id: grainliftDataId, b: *mut grainliftFunctionBuilder) -> grainliftGlobalValue {
	if m.is_null() || b.is_null() { return grainliftGlobalValue::default(); }
	let gv = module!(m).declare_data_in_func(data_id.into(), &mut func_builder!(b).builder.func);
	gv.into()
});

ffi_fn!(/// * `m` - non-null, does not take ownership
/// * `b` - non-null, does not take ownership
fn grainlift_module_declare_func_in_func(m: *mut grainliftObjectModule, func_id: grainliftFuncId, b: *mut grainliftFunctionBuilder) -> grainliftFuncRef {
	if m.is_null() || b.is_null() { return grainliftFuncRef::default(); }
	let fr = module!(m).declare_func_in_func(func_id.into(), &mut func_builder!(b).builder.func);
	fr.into()
});

ffi_fn!(/// * `m` - non-null, does not take ownership
/// * `name` - non-null, valid null-terminated UTF-8 string
/// * `sig` - non-null, does not take ownership
fn grainlift_module_declare_function(m: *mut grainliftObjectModule, name: *const c_char, linkage: GrainliftLinkage, sig: *mut grainliftSignature) -> grainliftFuncId {
	if m.is_null() || name.is_null() || sig.is_null() { return grainliftFuncId::default(); }
	let name = match CStr::from_ptr(name).to_str() { Ok(s) => s, Err(_) => return grainliftFuncId::default() };
	match module!(m).declare_function(name, linkage.into(), sig!(sig)) {
		Ok(id) => id.into(),
		Err(_) => grainliftFuncId::default(),
	}
});

ffi_fn!(/// * `m` - non-null, does not take ownership
/// * `data_desc` - non-null, does not take ownership
fn grainlift_module_define_data(m: *mut grainliftObjectModule, data_id: grainliftDataId, data_desc: *const grainliftDataIdDescription) -> GrainliftErrorCode {
	if m.is_null() || data_desc.is_null() { return GrainliftErrorCode::NullPointer; }
	match module!(m).define_data(data_id.into(), grainliftDataIdDescription::from_ptr(data_desc as *mut _)) {
		Ok(_) => GrainliftErrorCode::Ok,
		Err(_) => GrainliftErrorCode::ModuleError,
	}
});

ffi_fn!(/// * `m` - non-null, does not take ownership
/// * `ctx` - non-null, does not take ownership
fn grainlift_module_define_function(m: *mut grainliftObjectModule, func_id: grainliftFuncId, ctx: *mut grainliftContext) -> GrainliftErrorCode {
	if m.is_null() || ctx.is_null() { return GrainliftErrorCode::NullPointer; }
	match module!(m).define_function(func_id.into(), &mut grainliftContext::from_ptr(ctx)) {
		Ok(_) => GrainliftErrorCode::Ok,
		Err(_) => GrainliftErrorCode::ModuleError,
	}
});

ffi_fn!(/// * `m` - non-null, transfers ownership
/// * result must be freed with `grainlift_object_product_free`.
fn grainlift_module_finish(m: *mut grainliftObjectModule) -> *mut grainliftObjectProduct {
	if m.is_null() { return std::ptr::null_mut(); }
	grainliftObjectProduct::into_ptr(grainliftObjectModule::take_ptr(m).finish())
});

ffi_fn!(/// * `product` - non-null, transfers ownership
/// * `out_bytes` - mutable buffer of atleast `out_len` bytes
fn grainlift_object_product_emit(product: *mut grainliftObjectProduct, out_bytes: *mut *mut u8, out_len: *mut usize) {
	if product.is_null() || out_bytes.is_null() || out_len.is_null() { return; }
	let bytes = match grainliftObjectProduct::take_ptr(product).emit() {
		Ok(b) => b,
		Err(_) => return,
	};
	let len = bytes.len();
	let mut boxed = bytes.into_boxed_slice();
	let ptr = boxed.as_mut_ptr();
	std::mem::forget(boxed);
	unsafe {
		*out_bytes = ptr;
		*out_len = len;
	}
});

/// * `product` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_object_product_free(product: *mut grainliftObjectProduct) {
	unsafe { grainliftObjectProduct::free_ptr(product); }
}
