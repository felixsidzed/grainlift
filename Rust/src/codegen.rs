use cranelift_codegen::Context;
use cranelift_codegen::control::ControlPlane;

use crate::ffi_fn;
use crate::core::grainliftIsa;
use crate::handle::define_handle;
use crate::ir::grainliftFunction;
use crate::error::GrainliftErrorCode;

define_handle!(grainliftContext, Context);

ffi_fn!(/// * result must be freed with `grainlift_context_free`.
fn grainlift_context_new() -> *mut grainliftContext {
	grainliftContext::into_ptr(Context::new())
});

/// * `ctx` - non-null, transfers ownership
#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_context_free(ctx: *mut grainliftContext) {
	unsafe { grainliftContext::free_ptr(ctx) };
}

ffi_fn!(/// * `ctx` - non-null, does not take ownership
fn grainlift_context_clear(ctx: *mut grainliftContext) {
	grainliftContext::from_ptr(ctx).clear();
});

ffi_fn!(/// * `ctx` - non-null, does not take ownership
/// * `func` - non-null, does not take ownership, cloned internally
fn grainlift_context_set_function(ctx: *mut grainliftContext, func: *mut grainliftFunction) -> GrainliftErrorCode {
	if ctx.is_null() || func.is_null() { return GrainliftErrorCode::NullPointer; }
	grainliftContext::from_ptr(ctx).func = grainliftFunction::from_ptr(func).clone();
	GrainliftErrorCode::Ok
});

ffi_fn!(/// * `ctx` - non-null, does not take ownership
/// * `isa` - non-null, does not take ownership
fn grainlift_context_compile(ctx: *mut grainliftContext, isa: *mut grainliftIsa) -> GrainliftErrorCode {
	if ctx.is_null() || isa.is_null() { return GrainliftErrorCode::NullPointer; }
	let isa_ref = grainliftIsa::from_ptr(isa);
	let mut ctrl_plane = ControlPlane::default();
	match grainliftContext::from_ptr(ctx).compile(isa_ref.as_ref(), &mut ctrl_plane) {
		Ok(_) => GrainliftErrorCode::Ok,
		Err(_) => { crate::error::set_last_error("unspecified error code"); GrainliftErrorCode::CodegenError }
	}
});

ffi_fn!(/// * `ctx` - non-null, does not take ownership
fn grainlift_context_compiled_code_size(ctx: *mut grainliftContext) -> usize {
	if ctx.is_null() { return 0; }
	match grainliftContext::from_ptr(ctx).compiled_code() {
		Some(c) => c.code_buffer().len(),
		None => 0,
	}
});

ffi_fn!(/// * `ctx` - non-null, does not take ownership
/// * `out` - mutable buffer of atleast `out_len` bytes
fn grainlift_context_compiled_code_copy(ctx: *mut grainliftContext, out: *mut u8, out_len: usize) -> GrainliftErrorCode {
	if ctx.is_null() || out.is_null() { return GrainliftErrorCode::NullPointer; }
	let code = match grainliftContext::from_ptr(ctx).compiled_code() {
		Some(c) => c.code_buffer(),
		None => {
			crate::error::set_last_error("no compiled code; call grainliftContextCompile first");
			return GrainliftErrorCode::InvalidArgument;
		}
	};
	let n = code.len().min(out_len);
	unsafe { std::ptr::copy_nonoverlapping(code.as_ptr(), out, n) };
	GrainliftErrorCode::Ok
});
