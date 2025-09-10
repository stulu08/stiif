#pragma once
#include "core.h"
#include "format.h"
#include "pixel.h"
#include "image.h"
#include "meta.h"
#include "convert.h"

/*
--------- File Structure ---------

[ Header (11 bytes) ]
[ width (2 bytes) ] [ height (2 bytes) ]
[ start offset (2 bytes) ] [ format (1 byte) ]

[ image data ]

-----------------------------------

Pixel are stored as following array

	0 -> R
	1 -> G
	2 -> B
	3 -> A


Supported are every combination between
	
	1, 2, 3, 4 components

	with each

	8, 16, 32 depth 

	pixels

*/

namespace stiif {
	STIIF_API image* create_empty_image();

	STIIF_API pixel_u get_pixel(const image* image, size_t x, size_t y);

	STIIF_API pixel_uf get_pixelf(const image* image, size_t x, size_t y);

	STIIF_API header construct_header(size_t width, size_t height, pixel_format format = pixel_format::R_G_B_A_8);

	STIIF_API void create_header(image* img, size_t width, size_t height, pixel_format format = pixel_format::R_G_B_A_8);

	STIIF_API void allocate_pixel_data(image* img);

	STIIF_API image* read_image(const char* fName);

	// returns non zero on success
	STIIF_API int write_image(const image* img, const char* fName);

	STIIF_API void free_image(image*& img);

	// will result in an image with byte storage with either 8 or 16 bit per component
	STIIF_API image* convert(const char* fName);
	// will result in an image with floating point storage with 32 bit per component for hdr and 8 bit for other
	STIIF_API image* convertf(const char* fName);

	STIIF_API meta_info* add_meta(image* img, const char* name, const void* value, size_t value_size);
	STIIF_API meta_info* set_meta(const image* img, const char* name, const void* value, size_t value_size);
	STIIF_API meta_info* get_meta(const image* img, const char* name);
	STIIF_API bool remove_meta(image* img, const char* name);
	STIIF_API bool clear_meta(const image* img);
	STIIF_API size_t save_meta_info(FILE* file, const meta_info* info);
	STIIF_API meta_info* load_meta_info(FILE* file, image* img);

}


#ifdef STIIF_INLINE
#define STIIF_CPP
#include "stiif.cpp"
#undef STIIF_CPP
#endif