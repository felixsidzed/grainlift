use std::any::Any;
use std::ffi::CString;
use std::cell::RefCell;
use std::os::raw::c_char;

#[repr(i32)]
#[derive(Copy, Clone, PartialEq, Eq)]
pub enum GrainliftErrorCode {
	Ok = 0,
	NullPointer = 1,
	InvalidUtf8 = 2,
	InvalidArgument = 3,
	Panic = 4,
	CodegenError = 5,
	ModuleError = 6,
}

impl Default for GrainliftErrorCode {
	fn default() -> Self {
		GrainliftErrorCode::Panic
	}
}

thread_local! {
	static LAST_ERROR: RefCell<Option<CString>> = RefCell::new(None);
}

pub fn set_last_error(msg: impl Into<Vec<u8>>) {
	let c = CString::new(msg).unwrap_or_else(|_| CString::new("??unrepresentable").unwrap());
	LAST_ERROR.with(|e| *e.borrow_mut() = Some(c));
}

pub fn report_panic(e: Box<dyn Any + Send>) {
	let msg = e
		.downcast_ref::<&str>()
		.map(|s| s.to_string())
		.or_else(|| e.downcast_ref::<String>().cloned())
		.unwrap_or_else(|| "u got this:pray:".to_string());
	set_last_error(msg);
}

#[unsafe(no_mangle)]
pub extern "C" fn grainlift_last_error_message() -> *const c_char {
	LAST_ERROR.with(|e| match &*e.borrow() {
		Some(c) => c.as_ptr(),
		None => std::ptr::null(),
	})
}

#[unsafe(no_mangle)]
pub extern "C" fn grainlift_clear_last_error() {
	LAST_ERROR.with(|e| *e.borrow_mut() = None);
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn grainlift_string_free(s: *mut c_char) {
	if !s.is_null() {
		unsafe { drop(CString::from_raw(s)); }; // retard language proving my readme
	}
}

#[macro_export]
macro_rules! ffi_fn {
	($(#[$attr:meta])* fn $name:ident($($arg:ident : $ty:ty),* $(,)?) -> $ret:ty $body:block) => {
		$(#[$attr])*
		#[unsafe(no_mangle)]
		pub unsafe extern "C" fn $name($($arg: $ty),*) -> $ret {
			match ::std::panic::catch_unwind(::std::panic::AssertUnwindSafe(|| { $body })) {
				Ok(v) => v,
				Err(e) => { $crate::error::report_panic(e); Default::default() }
			}
		}
	};

	($(#[$attr:meta])* fn $name:ident($($arg:ident : $ty:ty),* $(,)?) $body:block) => {
		$(#[$attr])*
		#[unsafe(no_mangle)]
		pub unsafe extern "C" fn $name($($arg: $ty),*) {
			let _ = ::std::panic::catch_unwind(::std::panic::AssertUnwindSafe(|| { $body }));
		}
	};
}
