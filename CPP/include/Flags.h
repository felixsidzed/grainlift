#pragma once

#include <string>

struct grainliftFlags;
struct grainliftFlagsBuilder;

namespace GRAINLIFT_NS {
	class Flags {
	public:
		grainliftFlags* raw = nullptr;

		~Flags();
		explicit Flags(grainliftFlags* raw) : raw(raw) {};

		Flags(const Flags&) = delete;
		Flags(Flags&& other) noexcept;
		Flags &operator=(const Flags&) = delete;
		Flags &operator=(Flags&& other) noexcept;

		std::string display() const;
	};

	class FlagsBuilder {
	public:
		grainliftFlagsBuilder* raw = nullptr;

		FlagsBuilder();
		~FlagsBuilder();

		FlagsBuilder(FlagsBuilder&& other) noexcept;
		FlagsBuilder(const FlagsBuilder&) = delete;
		FlagsBuilder &operator=(const FlagsBuilder&) = delete;
		FlagsBuilder &operator=(FlagsBuilder&& other) noexcept;

		Flags finish();
		void set(const std::string &key, const std::string &value);
	};
}
