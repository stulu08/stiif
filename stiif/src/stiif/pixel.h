#pragma once
#include <cstdint>

#include "core.h"

namespace stiif {
#define STIIF_INDEX(x,y,width) ((y) * (width) + (x))
	using float8_t = uint8_t;
	using float16_t = uint16_t;
	using float32_t = float;

	template<class depth_type>
	struct pixel_r {
		inline constexpr pixel_r()
			: red(0) {}
		inline constexpr pixel_r(std::nullptr_t)
			: red(0) {}
		inline pixel_r(const depth_type* data_source)
			: red(*(data_source + 0)) {}

		depth_type red;
	};
	using pixel_r_8 = pixel_r<uint8_t>;
	using pixel_r_16 = pixel_r<uint16_t>;
	using pixel_r_32 = pixel_r<uint32_t>;
	using pixel_r_8f = pixel_r<float8_t>;
	using pixel_r_16f = pixel_r<float16_t>;
	using pixel_r_32f = pixel_r<float32_t>;

	template<class depth_type>
	struct pixel_rg {
		inline constexpr pixel_rg()
			: red(0), green(0) {}
		inline constexpr pixel_rg(std::nullptr_t)
			: red(0), green(0) {}
		inline pixel_rg(const depth_type* data_source)
			: red(*(data_source + 0)), green(*(data_source + 1)) {}

		depth_type red;
		depth_type green;
	};
	using pixel_rg_8 = pixel_rg<uint8_t>;
	using pixel_rg_16 = pixel_rg<uint16_t>;
	using pixel_rg_32 = pixel_rg<uint32_t>;
	using pixel_rg_8f = pixel_rg<float8_t>;
	using pixel_rg_16f = pixel_rg<float16_t>;
	using pixel_rg_32f = pixel_rg<float32_t>;

	template<class depth_type>
	struct pixel_rgb {
		inline constexpr pixel_rgb()
			: red(0), green(0), blue(0) {}
		inline constexpr pixel_rgb(std::nullptr_t)
			: red(0), green(0), blue(0) {}
		inline pixel_rgb(const depth_type* data_source)
			: red(*(data_source + 0)), green(*(data_source + 1)), blue(*(data_source + 2)) {}

		depth_type red;
		depth_type green;
		depth_type blue;
	};
	using pixel_rgb_8 = pixel_rgb<uint8_t>;
	using pixel_rgb_16 = pixel_rgb<uint16_t>;
	using pixel_rgb_32 = pixel_rgb<uint32_t>;
	using pixel_rgb_8f = pixel_rgb<float8_t>;
	using pixel_rgb_16f = pixel_rgb<float16_t>;
	using pixel_rgb_32f = pixel_rgb<float32_t>;

	template<class depth_type>
	struct pixel_rgba {
		inline constexpr pixel_rgba()
			: red(0), green(0), blue(0), alpha(0) {}
		inline constexpr pixel_rgba(std::nullptr_t)
			: red(0), green(0), blue(0), alpha(0) {}
		inline pixel_rgba(const depth_type* data_source)
			: red(*(data_source + 0)), green(*(data_source + 1)), blue(*(data_source + 2)), alpha(*(data_source + 3)) {}

		depth_type red;
		depth_type green;
		depth_type blue;
		depth_type alpha;
	};
	using pixel_rgba_8 = pixel_rgba<uint8_t>;
	using pixel_rgba_16 = pixel_rgba<uint16_t>;
	using pixel_rgba_32 = pixel_rgba<uint32_t>;
	using pixel_rgba_8f = pixel_rgba<float8_t>;
	using pixel_rgba_16f = pixel_rgba<float16_t>;
	using pixel_rgba_32f = pixel_rgba<float32_t>;

	template<class depth_type>
	struct pixel {
		inline constexpr pixel()
			: red(0), green(0), blue(0), alpha(0) {}
		inline constexpr pixel(std::nullptr_t)
			: red(0), green(0), blue(0), alpha(0) {}
		inline pixel(const depth_type* data_source, uint8_t channels = 4) 
			: red(0), green(0), blue(0), alpha(0) {
			red = *(data_source + 0);
			if (channels > 1)
				green = *(data_source + 1);
			if (channels > 2)
				blue = *(data_source + 2);
			if (channels > 3)
				alpha = *(data_source + 3);
		}

		depth_type red;
		depth_type green;
		depth_type blue;
		depth_type alpha;
	};
	using pixel_8 = pixel<uint8_t>;
	using pixel_16 = pixel<uint16_t>;
	using pixel_32 = pixel<uint32_t>;
	using pixel_8f = pixel<float8_t>;
	using pixel_16f = pixel<float16_t>;
	using pixel_32f = pixel<float32_t>;

	// universa pixel
	using pixel_u = pixel<uint32_t>;
	// universa float pixel
	using pixel_uf = pixel<float32_t>;

	inline constexpr uint8_t pixel_8_max = UINT8_MAX;
	inline constexpr uint16_t pixel_16_max = UINT16_MAX;
	inline constexpr uint32_t pixel_32_max = UINT32_MAX;
}