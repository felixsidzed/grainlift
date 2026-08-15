#include "Error.h"

#include "grainlift.h"

namespace GRAINLIFT_NS {
	Error::Error(ErrorCode code, std::string message)
		: std::runtime_error(std::move(message)), code(code) {}

	std::string lastErrorMessage() {
		const char* msg = grainlift_last_error_message();
		return msg ? std::string(msg) : "";
	}

	void checkError(ErrorCode code) {
		if (code == ErrorCode::Ok)
			return;
		std::string msg = lastErrorMessage();
		grainlift_clear_last_error();
		if (msg.empty())
			msg = "grainlift error";
		throw Error(code, std::move(msg));
	}
}
