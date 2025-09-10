#pragma once
#include "core.h"

#include <cstdint>

namespace stiif {
	enum class pixel_format : uint8_t {
		// byte only for formal reason, always true if float not true
		_STORAGE_BYTE = 0x00,
		_STORAGE_FLOAT = 0x01,

		_CHANNELS_R = 0x02,
		_CHANNELS_RG = 0x04,
		_CHANNELS_RGB = 0x08,
		_CHANNELS_RGBA = 0x10,

		_DEPTH_8 = 0x20,
		_DEPTH_16 = 0x40,
		_DEPTH_32 = 0x80,

		R_8 = _CHANNELS_R | _DEPTH_8,
		R_G_8 = _CHANNELS_RG | _DEPTH_8,
		R_G_B_8 = _CHANNELS_RGB | _DEPTH_8,
		R_G_B_A_8 = _CHANNELS_RGBA | _DEPTH_8,

		R_16 = _CHANNELS_R | _DEPTH_16,
		R_G_16 = _CHANNELS_RG | _DEPTH_16,
		R_G_B_16 = _CHANNELS_RGB | _DEPTH_16,
		R_G_B_A_16 = _CHANNELS_RGBA | _DEPTH_16,

		R_32 = _CHANNELS_R | _DEPTH_32,
		R_G_32 = _CHANNELS_RG | _DEPTH_32,
		R_G_B_32 = _CHANNELS_RGB | _DEPTH_32,
		R_G_B_A_32 = _CHANNELS_RGBA | _DEPTH_32,

		R_8F = _CHANNELS_R | _DEPTH_8 | _STORAGE_FLOAT,
		R_G_8F = _CHANNELS_RG | _DEPTH_8 | _STORAGE_FLOAT,
		R_G_B_8F = _CHANNELS_RGB | _DEPTH_8 | _STORAGE_FLOAT,
		R_G_B_A_8F = _CHANNELS_RGBA | _DEPTH_8 | _STORAGE_FLOAT,

		R_16F = _CHANNELS_R | _DEPTH_16 | _STORAGE_FLOAT,
		R_G_16F = _CHANNELS_RG | _DEPTH_16 | _STORAGE_FLOAT,
		R_G_B_16F = _CHANNELS_RGB | _DEPTH_16 | _STORAGE_FLOAT,
		R_G_B_A_16F = _CHANNELS_RGBA | _DEPTH_16 | _STORAGE_FLOAT,

		R_32F = _CHANNELS_R | _DEPTH_32 | _STORAGE_FLOAT,
		R_G_32F = _CHANNELS_RG | _DEPTH_32 | _STORAGE_FLOAT,
		R_G_B_32F = _CHANNELS_RGB | _DEPTH_32 | _STORAGE_FLOAT,
		R_G_B_A_32F = _CHANNELS_RGBA | _DEPTH_32 | _STORAGE_FLOAT,
	};

	inline constexpr uint8_t get_channel_count(pixel_format format) {
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_R)) {
			return 1;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_RG)) {
			return 2;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_RGB)) {
			return 3;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_RGBA)) {
			return 4;
		}
		STIIF_ASSERT(false, "Uknown pixel format");
		return 0;
	}
	// in bits
	inline constexpr size_t get_channel_bit_depth(pixel_format format) {
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_DEPTH_8)) {
			return 8;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_DEPTH_16)) {
			return 16;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_DEPTH_32)) {
			return 32;
		}
		STIIF_ASSERT(false, "Uknown pixel format");
		return 0;
	}
	// in bits
	inline constexpr size_t get_bit_depth(pixel_format format) {
		return get_channel_bit_depth(format) * get_channel_count(format);
	}
	// in bytes
	inline constexpr size_t get_channel_size(pixel_format format) {
		return static_cast<size_t>(get_channel_bit_depth(format) / 8.0f);
	}
	// in bytes
	inline constexpr size_t get_pixel_size(pixel_format format) {
		return get_channel_size(format) * get_channel_count(format);
	}
	inline constexpr bool is_format_float(pixel_format format) {
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_STORAGE_FLOAT)) {
			return true;
		}
		return false;
	}
}