#pragma once
#include <gl/GL.h>

#include "../format.h"

namespace stiif {
	inline GLenum gl_data_format(pixel_format format) {
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_R)) {
			return GL_RED;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_RG)) {
			return GL_RG;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_RGB)) {
			return GL_RGB;
		}
		if (static_cast<uint8_t>(format) & static_cast<uint8_t>(pixel_format::_CHANNELS_RGBA)) {
			return GL_RGBA;
		}
		STIIF_ASSERT(false, "Uknown pixel format");
		return GL_NONE;
	}
	inline GLenum gl_internal_format(pixel_format format) {
		switch (format)
		{
		case stiif::pixel_format::R_8:
			return GL_R8;
		case stiif::pixel_format::R_G_8:
			return GL_RG8;
		case stiif::pixel_format::R_G_B_8:
			return GL_RGB8;
		case stiif::pixel_format::R_G_B_A_8:
			return GL_RGBA8;
		case stiif::pixel_format::R_16:
			return GL_R16;
		case stiif::pixel_format::R_G_16:
			return GL_RG16;
		case stiif::pixel_format::R_G_B_16:
			return GL_RGB16;
		case stiif::pixel_format::R_G_B_A_16:
			return GL_RGBA16;
		case stiif::pixel_format::R_16F:
			return GL_R16F;
		case stiif::pixel_format::R_G_16F:
			return GL_RG16F;
		case stiif::pixel_format::R_G_B_16F:
			return GL_RGB16F;
		case stiif::pixel_format::R_G_B_A_16F:
			return GL_RGBA16F;
		case stiif::pixel_format::R_32F:
			return GL_R32F;
		case stiif::pixel_format::R_G_32F:
			return GL_RG32F;
		case stiif::pixel_format::R_G_B_32F:
			return GL_RGB32F;
		case stiif::pixel_format::R_G_B_A_32F:
			return GL_RGBA32F;

		// not supported
		case stiif::pixel_format::R_8F:
			//return GL_R8F;
		case stiif::pixel_format::R_G_8F:
			//return GL_RG8F;
		case stiif::pixel_format::R_G_B_8F:
			//return GL_RGB16F;
		case stiif::pixel_format::R_G_B_A_8F:
			//return GL_RGBA8F;
		case stiif::pixel_format::R_32:
			//return GL_R32;
		case stiif::pixel_format::R_G_32:
			//return GL_RG32;
		case stiif::pixel_format::R_G_B_32:
			//return GL_RGB32;
		case stiif::pixel_format::R_G_B_A_32:
			//return GL_RGBA32;
			STIIF_ASSERT(false, "Pixel format not supported for opengl");
			return 0;
		}
		STIIF_ASSERT(false, "Uknown pixel format");
		return GL_NONE;
	}

	inline constexpr GLenum gl_data_type(pixel_format format) {
		return is_format_float(format) ? GL_FLOAT : GL_UNSIGNED_BYTE;
	}
}