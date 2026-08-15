use std::env;
use std::path::PathBuf;

fn main() {
	let target = std::env::var("TARGET").unwrap_or_default();
	if target.contains("windows") {
		println!("cargo:rustc-link-lib=ntdll");
	}

	let manifiest = PathBuf::from(env::var("CARGO_MANIFEST_DIR").unwrap());

	let config = cbindgen::Config::from_file(manifiest.join("cbindgen.toml"))
		.expect("failed to read cbindgen.toml");

	// TODO: dont make it single header
	cbindgen::Builder::new()
		.with_crate(&manifiest)
		.with_config(config)
		.generate()
		.expect("Unable to generate bindings")
		.write_to_file(manifiest.join("../C/grainlift.h"));

	println!("cargo:rerun-if-changed=cbindgen.toml");
	println!("cargo:rerun-if-changed=src/lib.rs");
}
