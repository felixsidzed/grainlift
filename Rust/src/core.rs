#![allow(unsafe_op_in_unsafe_fn)]

use std::ffi::CStr;
use std::sync::Arc;
use std::str::FromStr;
use std::os::raw::c_char;

use target_lexicon::Triple;
use cranelift_codegen::isa::{self, TargetIsa};
use cranelift_codegen::settings::{self, Configurable};

use crate::ffi_fn;
use crate::handle::define_handle;
use crate::error::GrainliftErrorCode;

define_handle!(grainliftFlags, settings::Flags);
define_handle!(grainliftIsa, Arc<dyn TargetIsa>);
define_handle!(grainliftFlagsBuilder, settings::Builder);

ffi_fn!(/// * result must be freed with `grainlift_flags_builder_free`.
fn grainlift_flags_builder_new() -> *mut grainliftFlagsBuilder {
	grainliftFlagsBuilder::into_ptr(settings::builder())
});

/// * `b` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_flags_builder_free(b: *mut grainliftFlagsBuilder) {
	grainliftFlagsBuilder::free_ptr(b);
}

ffi_fn!(/// * `b` - non-null, does not take ownership
/// * `key` - non-null, valid null-terminated UTF-8 string
/// * `value` - non-null, valid null-terminated UTF-8 string
fn grainlift_flags_builder_set(b: *mut grainliftFlagsBuilder, key: *const c_char, value: *const c_char) -> GrainliftErrorCode {
	if b.is_null() || key.is_null() || value.is_null() { return GrainliftErrorCode::NullPointer; }
	let key = match CStr::from_ptr(key).to_str() { Ok(s) => s, Err(_) => return GrainliftErrorCode::InvalidUtf8 };
	let value = match CStr::from_ptr(value).to_str() { Ok(s) => s, Err(_) => return GrainliftErrorCode::InvalidUtf8 };
	match grainliftFlagsBuilder::from_ptr(b).set(key, value) {
		Ok(()) => GrainliftErrorCode::Ok,
		Err(e) => { crate::error::set_last_error(e.to_string()); GrainliftErrorCode::InvalidArgument }
	}
});

ffi_fn!(/// * `b` - non-null, transfers ownership
/// * result must be freed with `grainlift_flags_free`.
fn grainlift_flags_builder_finish(b: *mut grainliftFlagsBuilder) -> *mut grainliftFlags {
	if b.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let builder = *Box::from_raw(b as *mut settings::Builder);
	grainliftFlags::into_ptr(settings::Flags::new(builder))
});

/// * `f` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_flags_free(f: *mut grainliftFlags) {
	grainliftFlags::free_ptr(f);
}

ffi_fn!(/// * `triple` - non-null, valid null-terminated UTF-8 string
/// * `flags` - non-null, does not take ownership, cloned internally
fn grainlift_isa_lookup(triple: *const c_char, flags: *mut grainliftFlags) -> *mut grainliftIsa {
	if triple.is_null() || flags.is_null() { crate::error::set_last_error("null pointer"); return std::ptr::null_mut(); }
	let triple_str = match CStr::from_ptr(triple).to_str() {
		Ok(s) => s,
		Err(_) => { crate::error::set_last_error("invalid utf8"); return std::ptr::null_mut(); }
	};
	let triple = match Triple::from_str(triple_str) {
		Ok(t) => t,
		Err(e) => { crate::error::set_last_error(e.to_string()); return std::ptr::null_mut(); }
	};
	let flags_ref = grainliftFlags::from_ptr(flags);
	let builder = match isa::lookup(triple) {
		Ok(b) => b,
		Err(e) => { crate::error::set_last_error(e.to_string()); return std::ptr::null_mut(); }
	};
	match builder.finish(flags_ref.clone()) {
		Ok(isa) => grainliftIsa::into_ptr(isa),
		Err(e) => { crate::error::set_last_error(e.to_string()); std::ptr::null_mut() }
	}
});

/// * `isa` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_isa_free(isa: *mut grainliftIsa) {
	grainliftIsa::free_ptr(isa);
}

ffi_fn!(/// * `isa` - non-null, does not take ownership
fn grainlift_isa_pointer_bits(isa: *mut grainliftIsa) -> u8 {
	if isa.is_null() { return 0; }
	grainliftIsa::from_ptr(isa).pointer_bits()
});
