#![allow(unsafe_op_in_unsafe_fn)]

use std::ffi::CString;
use std::os::raw::c_char;

use crate::ffi_fn;
use crate::codegen::grainliftContext;
use crate::core::{grainliftFlags, grainliftIsa};
use crate::ir::{grainliftFunction, grainliftSignature};

ffi_fn!(/// * `f` - non-null, does not take ownership
/// * result must be freed with `grainlift_string_free`.
fn grainlift_display_flags(f: *mut grainliftFlags) -> *mut c_char {
	if f.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let flags_ref = grainliftFlags::from_ptr(f);
	match CString::new(flags_ref.to_string()) {
		Ok(s) => s.into_raw(),
		Err(e) => { crate::error::set_last_error(e.to_string()); std::ptr::null_mut() }
	}
});

ffi_fn!(/// * `isa` - non-null, does not take ownership
/// * result must be freed with `grainlift_string_free`.
fn grainlift_display_isa(isa: *mut grainliftIsa) -> *mut c_char {
	if isa.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let isa_ref = grainliftIsa::from_ptr(isa);
	match CString::new(isa_ref.to_string()) {
		Ok(s) => s.into_raw(),
		Err(e) => { crate::error::set_last_error(e.to_string()); std::ptr::null_mut() }
	}
});

ffi_fn!(/// * `func` - non-null, does not take ownership
/// * result must be freed with `grainlift_string_free`.
fn grainlift_display_function(func: *mut grainliftFunction) -> *mut c_char {
	if func.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let func_ref = grainliftFunction::from_ptr(func);
	match CString::new(func_ref.to_string()) {
		Ok(s) => s.into_raw(),
		Err(e) => { crate::error::set_last_error(e.to_string()); std::ptr::null_mut() }
	}
});

ffi_fn!(/// * `sig` - non-null, does not take ownership
/// * result must be freed with `grainlift_string_free`.
fn grainlift_display_signature(sig: *mut grainliftSignature) -> *mut c_char {
	if sig.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let sig_ref = grainliftSignature::from_ptr(sig);
	match CString::new(sig_ref.to_string()) {
		Ok(s) => s.into_raw(),
		Err(e) => { crate::error::set_last_error(e.to_string()); std::ptr::null_mut() }
	}
});

ffi_fn!(/// * `ctx` - non-null, does not take ownership
/// * result must be freed with `grainlift_string_free`.
fn grainlift_display_context(ctx: *mut grainliftContext) -> *mut c_char {
	if ctx.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let ctx_ref = grainliftContext::from_ptr(ctx);
	match CString::new(ctx_ref.func.to_string()) {
		Ok(s) => s.into_raw(),
		Err(e) => { crate::error::set_last_error(e.to_string()); std::ptr::null_mut() }
	}
});
