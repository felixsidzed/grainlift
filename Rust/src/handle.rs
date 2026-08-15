macro_rules! define_handle {
	($name:ident, $inner:ty) => {
		#[repr(C)]
		pub struct $name {
			_opaque: [u8; 1],
		}

		impl $name {
			#[inline]
			#[allow(dead_code)]
			pub(crate) fn from_ptr<'a>(ptr: *mut $name) -> &'a mut $inner {
				unsafe { &mut *(ptr as *mut $inner) }
			}

			#[inline]
			pub(crate) fn into_ptr(inner: $inner) -> *mut $name {
				Box::into_raw(Box::new(inner)) as *mut $name
			}

			#[inline]
			#[allow(dead_code)]
			pub(crate) fn take_ptr(ptr: *mut $name) -> $inner {
				unsafe { *Box::from_raw(ptr as *mut $inner) }
			}

			#[inline]
			pub(crate) unsafe fn free_ptr(ptr: *mut $name) {
				if !ptr.is_null() {
					unsafe { drop(Box::from_raw(ptr as *mut $inner)); }
				}
			}
		}
	};
}

pub(crate) use define_handle;
