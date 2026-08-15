pub mod codegen;
pub mod core;
pub mod error;
mod handle;
pub mod ir;
pub mod module;
pub mod builder;
pub mod display;

pub use error::{grainlift_clear_last_error, grainlift_last_error_message, grainlift_string_free, GrainliftErrorCode};
