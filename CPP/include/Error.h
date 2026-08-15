#pragma once

#include <string>
#include <stdexcept>

#include "Types.h"

namespace GRAINLIFT_NS {
	class Error : public std::runtime_error {
	public:
		ErrorCode code;

		Error(ErrorCode code, std::string message);
	};

   void checkError(ErrorCode code);
	std::string lastErrorMessage();
}
