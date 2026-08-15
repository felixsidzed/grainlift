#pragma once

#include <string>
#include <vector>
#include <cstdint>

struct grainliftDataIdDescription;

namespace GRAINLIFT_NS {
	class DataDescription {
	public:
		grainliftDataIdDescription* raw = nullptr;

		DataDescription();
		~DataDescription();

		DataDescription(DataDescription&& other) noexcept;
		DataDescription(const DataDescription&) = delete;
		DataDescription &operator=(const DataDescription&) = delete;
		DataDescription &operator=(DataDescription&& other) noexcept;

		void clear();
		void setUsed(bool used);
		void setAlign(uint64_t align);
		void defineZeroInit(size_t len);
		void define(const uint8_t* data, size_t len);
		void define(const std::vector<uint8_t>& data);
		void setSegmentSection(const std::string& segment, const std::string& section, uint32_t machoFlags = 0);
	};
}
