#pragma once
#pragma once
#include <string>

#include "../format.h"

namespace stiif {
	inline std::string format_to_string(pixel_format p_format) {
		std::string format;
		format.reserve(9);

		if (static_cast<uint8_t>(p_format) & static_cast<uint8_t>(stiif::pixel_format::_CHANNELS_R)) {
			format += "R_";
		}
		if (static_cast<uint8_t>(p_format) & static_cast<uint8_t>(stiif::pixel_format::_CHANNELS_RG)) {
			format += "RG_";
		}
		if (static_cast<uint8_t>(p_format) & static_cast<uint8_t>(stiif::pixel_format::_CHANNELS_RGB)) {
			format += "RGB_";
		}
		if (static_cast<uint8_t>(p_format) & static_cast<uint8_t>(stiif::pixel_format::_CHANNELS_RGBA)) {
			format += "RGBA_";
		}
		if (static_cast<uint8_t>(p_format) & static_cast<uint8_t>(stiif::pixel_format::_DEPTH_8)) {
			format += "8";
		}
		if (static_cast<uint8_t>(p_format) & static_cast<uint8_t>(stiif::pixel_format::_DEPTH_16)) {
			format += "16";
		}
		if (static_cast<uint8_t>(p_format) & static_cast<uint8_t>(stiif::pixel_format::_DEPTH_32)) {
			format += "32";
		}
		if (stiif::is_format_float(p_format)) {
			format += "F";
		}
		return format;
	}
}

namespace std {
	inline string to_string(stiif::pixel_format format) {
		return stiif::format_to_string(format);
	}
}