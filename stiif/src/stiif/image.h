#pragma once
#include <cstdint>

#include "core.h"
#include "format.h"
#include "pixel.h"
#include "meta.h"

namespace stiif {
#define STIIF_HEADER "\1STIIF-1.1"
	const char header_id_data[11] = STIIF_HEADER;

	struct header {
		char header_data[11] = STIIF_HEADER;
		uint16_t width = 0;
		uint16_t height = 0;
		uint16_t start_offset = sizeof(header);
		pixel_format format = pixel_format::R_G_B_A_8;
	};

	struct image {
		header head;
		meta_info* meta;
		union {
			uint8_t* data_8;
			uint16_t* data_16;
			uint32_t* data_32;
			uint64_t* data_64;

			float8_t* data_8f;
			float16_t* data_16f;
			float32_t* data_32f;

			void* _dataPtr;

			union {
				union {
					pixel_r_8* r8;
					pixel_rg_8* rg8;
					pixel_rgb_8* rgb8;
					pixel_rgba_8* rgba8;

					pixel_r_16* r16;
					pixel_rg_16* rg16;
					pixel_rgb_16* rgb16;
					pixel_rgba_16* rgba16;

					pixel_r_32* r32;
					pixel_rg_32* rg32;
					pixel_rgb_32* rgb32;
					pixel_rgba_32* rgba32;
				}b;
				union {
					pixel_r_8f* r8;
					pixel_rg_8f* rg8;
					pixel_rgb_8f* rgb8;
					pixel_rgba_8f* rgba8;

					pixel_r_16f* r16;
					pixel_rg_16f* rg16;
					pixel_rgb_16f* rgb16;
					pixel_rgba_16f* rgba16;

					pixel_r_32f* r32;
					pixel_rg_32f* rg32;
					pixel_rgb_32f* rgb32;
					pixel_rgba_32f* rgba32;
				}f;

			} data;
		};
	};
}