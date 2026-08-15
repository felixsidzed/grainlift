#include "DataDescription.h"

#include "grainlift.h"

namespace GRAINLIFT_NS {
	DataDescription::DataDescription() : raw(grainlift_data_desc_new()) {}

	DataDescription::~DataDescription() {
		if (raw)
			grainlift_data_desc_free(raw);
	}

	DataDescription::DataDescription(DataDescription&& other) noexcept : raw(other.raw) {
		other.raw = nullptr;
	}

	DataDescription& DataDescription::operator=(DataDescription&& other) noexcept {
		if (this != &other) {
			if (raw)
				grainlift_data_desc_free(raw);
			raw = other.raw;
			other.raw = nullptr;
		}
		return *this;
	}

	void DataDescription::clear() { grainlift_data_desc_clear(raw); }

	void DataDescription::define(const std::vector<uint8_t>& data) {
		define(data.data(), data.size());
	}

	void DataDescription::define(const uint8_t* data, size_t len) {
		grainlift_data_desc_define(raw, data, len);
	}

	void DataDescription::defineZeroInit(size_t len) {
		grainlift_data_desc_define_zeroinit(raw, len);
	}

	void DataDescription::setAlign(uint64_t align) {
		grainlift_data_desc_set_align(raw, align);
	}

	void DataDescription::setSegmentSection(const std::string& segment, const std::string& section, uint32_t machoFlags) {
		grainlift_data_desc_set_segment_section(raw, segment.c_str(), section.c_str(), machoFlags);
	}

	void DataDescription::setUsed(bool used) {
		grainlift_data_desc_set_used(raw, used);
	}
}
