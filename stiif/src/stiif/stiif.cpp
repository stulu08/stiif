#include "core.h"

#include <cstdio>
#include <cstring>

#ifdef STIIF_INLINE
#pragma once
#else
#include "stiif.h"
#endif

#if !defined(STIIF_INLINE) || defined(STIIF_CPP)

#ifdef STIIF_BUILD_STBI
#define STB_IMAGE_IMPLEMENTATION
#endif
#include "stb_image/stb_image.h"

#define STIIF_INLINE inline

namespace stiif {
	STIIF_INLINE image* create_empty_image() {
		return new image();
	}

	STIIF_INLINE pixel_u get_pixel(const image* image, size_t x, size_t y) {
		pixel_u pixel;

		size_t channel_size = get_channel_bit_depth(image->head.format);
		uint8_t channels = get_channel_count(image->head.format);

		if (channel_size == 8) {
			pixel_8 p = pixel_8(image->data_8 + STIIF_INDEX(x, y, image->head.width) * channels, channels);
			pixel.red = p.red;
			pixel.green = p.green;
			pixel.blue = p.blue;
			pixel.alpha = p.alpha;
		}
		else if (channel_size == 16) {
			pixel_16 p = pixel_16(image->data_16 + STIIF_INDEX(x, y, image->head.width) * channels, channels);
			pixel.red = p.red;
			pixel.green = p.green;
			pixel.blue = p.blue;
			pixel.alpha = p.alpha;
		}
		else {
			pixel = pixel_32(image->data_32 + STIIF_INDEX(x, y, image->head.width) * channels, channels);
		}


		return pixel;
	}

	STIIF_INLINE pixel_uf get_pixelf(const image* image, size_t x, size_t y) {
		pixel_uf pixel;

		size_t channel_size = get_channel_bit_depth(image->head.format);
		uint8_t channels = get_channel_count(image->head.format);

		if (channel_size == 8) {
			pixel_8f p = pixel_8f(image->data_8f + STIIF_INDEX(x, y, image->head.width) * channels, channels);
			pixel.red = p.red;
			pixel.green = p.green;
			pixel.blue = p.blue;
			pixel.alpha = p.alpha;
		}
		else if (channel_size == 16) {
			pixel_16f p = pixel_16f(image->data_16f + STIIF_INDEX(x, y, image->head.width) * channels, channels);
			pixel.red = p.red;
			pixel.green = p.green;
			pixel.blue = p.blue;
			pixel.alpha = p.alpha;
		}
		else {
			pixel = pixel_32f(image->data_32f + STIIF_INDEX(x, y, image->head.width) * channels, channels);
		}


		return pixel;
	}

	STIIF_INLINE header construct_header(size_t width, size_t height, pixel_format format) {
		header head;
		strcpy_s(head.header_data, STIIF_HEADER);
		head.width = static_cast<uint16_t>(width);
		head.height = static_cast<uint16_t>(height);
		head.format = format;
		return head;
	}

	STIIF_INLINE void create_header(image* img, size_t width, size_t height, pixel_format format) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");
		img->head = construct_header(width, height, format);
	}

	STIIF_INLINE void allocate_pixel_data(image* img) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");

		size_t data_count = img->head.width * img->head.height * get_pixel_size(img->head.format);
		img->_dataPtr = new uint8_t[data_count];
	}

	STIIF_INLINE image* read_image(const char* fName) {
		// open file
		FILE* file = fopen(fName, "rb");
		STIIF_ASSERT(file != nullptr, "File could not be opened");
		if (!file) {
			return nullptr;
		}

		// create empty image
		image* img = create_empty_image();
		STIIF_ASSERT(img != nullptr, "Image could not be created");
		if (!img) {
			fclose(file);
			return nullptr;
		}

		// read the header into buffer
		size_t header_size_read = fread(&img->head, sizeof(header), 1, file);
		STIIF_ASSERT(header_size_read == 1, "Header could not be read from file");
		if (header_size_read != 1) {
			fclose(file);
			return nullptr;
		}
		// check for header id data
		if (strncmp(img->head.header_data, STIIF_HEADER, sizeof(STIIF_HEADER)) != 0) {
			fclose(file);
			STIIF_ASSERT(false, "Header id invalid");
			return nullptr;
		}

		// read meta data
		while (ftell(file) < img->head.start_offset) {
			load_meta_info(file, img);
		}

		// allocate memory for pixel data
		allocate_pixel_data(img);

		// read pixel data
		const size_t pixel_size = get_pixel_size(img->head.format);
		const size_t channel_size = get_channel_size(img->head.format);
		const size_t channel_count = get_channel_count(img->head.format);
		const size_t expected_read = img->head.width * img->head.height * channel_count;

		// check if file is even big enough
		if (fseek(file, 0, SEEK_END) != 0) {
			fclose(file);
			STIIF_ASSERT(false, "fseek failed");
			return nullptr;
		}

		const size_t file_size = ftell(file);
		const size_t expected_file_size = (expected_read * channel_size) + img->head.start_offset;

		STIIF_ASSERT(file_size == expected_file_size, "File has contains not enough data");

		// jump to data offset for reading pixel data
		if (fseek(file, img->head.start_offset, SEEK_SET) != 0) {
			fclose(file);
			STIIF_ASSERT(false, "fseek failed");
			return nullptr;
		}

#ifdef FAST_MODE
		const size_t total_read = fread(img->_dataPtr, channel_size, expected_read, file);
		STIIF_ASSERT(ferror(file) == 0, "File error occured");
#else
		size_t total_read = 0;
		for (size_t y = 0; y < img->head.height; y++) {
			for (size_t x = 0; x < img->head.width; x++) {

				const size_t index = STIIF_INDEX(x, y, img->head.width) * pixel_size;
				// write channels from pixel to file
				const size_t read = fread(img->data_8 + index, channel_size, channel_count, file);
				total_read += read;

				const size_t file_pos = ftell(file);

				STIIF_ASSERT(ferror(file) == 0, "File error occured");
				STIIF_ASSERT(feof(file) == 0, "End of file reached before operation could finish");
				STIIF_ASSERT(read == channel_count, "Error reading data from file");
			}
		}
#endif

		STIIF_ASSERT(total_read == expected_read, "Operation finished incomplete");

		fclose(file);
		return img;
	}

	STIIF_INLINE int write_image(const image* img, const char* fName) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");

		// open file
		FILE* file = fopen(fName, "wb");
		STIIF_ASSERT(file != nullptr, "File could not be opened");
		if (!file) {
			return 0;
		}

		// write header to file
		size_t header_written = fwrite(&img->head, sizeof(header), 1, file);
		STIIF_ASSERT(header_written == 1, "Writing header failed");
		if (header_written != 1) {
			fclose(file);
			return 0;
		}
		// store offset for data start
		size_t pixel_start_pos = sizeof(header) * header_written;

		// write meta to file
		for (meta_info* info = img->meta; info; info = info->next) {
			pixel_start_pos += save_meta_info(file, info);
		}

		// jump to start_offset location
		if (fseek(file, offsetof(header, header::start_offset), SEEK_SET) != 0) {
			fclose(file);
			STIIF_ASSERT(false, "fseek failed");
			return 0;
		}
		// writing the offset of the pixel data start
		STIIF_ASSERT(header_written == 1, "Writing starting position failed");
		if (fwrite(&pixel_start_pos, sizeof(header::start_offset), 1, file) != 1) {
			fclose(file);
			return 0;
		}
		// jump back to pixel data start
		if (fseek(file, (long)pixel_start_pos, SEEK_SET) != 0) {
			fclose(file);
			STIIF_ASSERT(false, "fseek failed");
			return 0;
		}

		// write pixel data
		const size_t pixel_size = get_pixel_size(img->head.format);
		const size_t channel_size = get_channel_size(img->head.format);
		const size_t channel_count = get_channel_count(img->head.format);
		const size_t expected_written = img->head.width * img->head.height * channel_count;

#ifdef FAST_MODE
		const size_t total_written = fwrite(img->_dataPtr, channel_size, expected_written, file);
		STIIF_ASSERT(ferror(file) == 0, "File error occured");
#else
		size_t total_written = 0;
		for (size_t y = 0; y < img->head.height; y++) {
			for (size_t x = 0; x < img->head.width; x++) {

				const size_t index = STIIF_INDEX(x, y, img->head.width) * pixel_size;
				// write channels from pixel to file
				size_t written = fwrite(img->data_8 + index, channel_size, channel_count, file);
				total_written += written;

				STIIF_ASSERT(ferror(file) == 0, "File error occured");
				STIIF_ASSERT(written == channel_count, "Error writing data to file");
			}
		}
#endif
		STIIF_ASSERT(total_written == expected_written, "Operation finished incomplete");


		fclose(file);

		return 1;
	}

	STIIF_INLINE void free_image(image*& img) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");
		if (img) {
			clear_meta(img);
			if (img->_dataPtr) {
				delete[] img->_dataPtr;
			}
			delete img;
		}

		img = nullptr;
	}

	STIIF_INLINE image* convert(const char* fName) {
		// read file info using stb
		int width, height, channels;
		if (stbi_info(fName, &width, &height, &channels) == 0) {
			STIIF_ASSERT(false, "Error reading file info");
			return nullptr;
		}
		pixel_format format;

		bool is_16_bit = stbi_is_16_bit(fName);

		// determine format
		if (is_16_bit) {
			switch (channels) {
			case 1:
				format = pixel_format::R_16;
				break;
			case 2:
				format = pixel_format::R_G_16;
				break;
			case 3:
				format = pixel_format::R_G_B_16;
				break;
			case 4:
				format = pixel_format::R_G_B_A_16;
				break;
			default:
				STIIF_ASSERT(false, "Format not supported");
				return nullptr;
			}
		}
		else {
			switch (channels) {
			case 1:
				format = pixel_format::R_8;
				break;
			case 2:
				format = pixel_format::R_G_8;
				break;
			case 3:
				format = pixel_format::R_G_B_8;
				break;
			case 4:
				format = pixel_format::R_G_B_A_8;
				break;
			default:
				STIIF_ASSERT(false, "Format not supported");
				return nullptr;
			}
		}

		// create empty image
		image* img = create_empty_image();
		create_header(img, width, height, format);

		allocate_pixel_data(img);

		// load and convert image
		if (is_16_bit) {
			uint16_t* data = stbi_load_16(fName, &width, &height, &channels, (int)get_channel_count(format));
			for (size_t y = 0; y < height; y++) {
				for (size_t x = 0; x < width; x++) {
					size_t index = STIIF_INDEX(x, y, width) * channels;
					uint16_t* pixel_ptr = data + index;
					uint16_t* destination = img->data_16 + index;

					for (uint8_t channel = 0; channel < channels; channel++) {
						*(destination + channel) = *(pixel_ptr + channel);
					}
				}
			}
			stbi_image_free(data);
		}
		else {
			uint8_t* data = stbi_load(fName, &width, &height, &channels, (int)get_channel_count(format));
			for (size_t y = 0; y < height; y++) {
				for (size_t x = 0; x < width; x++) {
					size_t index = STIIF_INDEX(x, y, width) * channels;
					uint8_t* pixel_ptr = data + index;
					uint8_t* destination = img->data_8 + index;

					for (uint8_t channel = 0; channel < channels; channel++) {
						*(destination + channel) = *(pixel_ptr + channel);
					}
				}
			}
			stbi_image_free(data);
		}

		return img;
	}

	STIIF_INLINE image* convertf(const char* fName) {
		// read file info using stb
		int width, height, channels;
		if (stbi_info(fName, &width, &height, &channels) == 0) {
			STIIF_ASSERT(false, "Error reading file info");
			return nullptr;
		}

		pixel_format format = pixel_format::_STORAGE_FLOAT;

		bool is_hdr = stbi_is_hdr(fName);
		if (is_hdr)
			format = (pixel_format)((uint8_t)format | (uint8_t)pixel_format::_DEPTH_32);
		else
			format = (pixel_format)((uint8_t)format | (uint8_t)pixel_format::_DEPTH_8);


		switch (channels) {
		case 1:
			format = (pixel_format)((uint8_t)format | (uint8_t)pixel_format::_CHANNELS_R);
			break;
		case 2:
			format = (pixel_format)((uint8_t)format | (uint8_t)pixel_format::_CHANNELS_RG);
			break;
		case 3:
			format = (pixel_format)((uint8_t)format | (uint8_t)pixel_format::_CHANNELS_RGB);
			break;
		case 4:
			format = (pixel_format)((uint8_t)format | (uint8_t)pixel_format::_CHANNELS_RGBA);
			break;
		default:
			STIIF_ASSERT(false, "Format not supported");
			return nullptr;
		}

		// create empty image
		image* img = create_empty_image();
		create_header(img, width, height, format);

		allocate_pixel_data(img);

		if (is_hdr) {
			float32_t* data = stbi_loadf(fName, &width, &height, &channels, (int)get_channel_count(format));
			for (size_t y = 0; y < height; y++) {
				for (size_t x = 0; x < width; x++) {
					float32_t* pixel_ptr = ((float32_t*)data) + (STIIF_INDEX(x, y, width) * channels);
					float32_t* destination = img->data_32f + (STIIF_INDEX(x, y, width) * channels);

					for (uint8_t channel = 0; channel < channels; channel++) {
						*(destination + channel) = *(pixel_ptr + channel);
					}
				}
			}
			stbi_image_free(data);
		}
		else {
			float8_t* data = (float8_t*)stbi_loadf(fName, &width, &height, &channels, (int)get_channel_count(format));
			for (size_t y = 0; y < height; y++) {
				for (size_t x = 0; x < width; x++) {
					float8_t* pixel_ptr = data + (STIIF_INDEX(x, y, width) * channels);
					float8_t* destination = img->data_8f + (STIIF_INDEX(x, y, width) * channels);

					for (uint8_t channel = 0; channel < channels; channel++) {
						*(destination + channel) = *(pixel_ptr + channel);
					}
				}
			}
			stbi_image_free(data);
		}


		return img;
	}

	STIIF_INLINE meta_info* add_meta(image* img, const char* name, const void* value, size_t value_size) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");
		meta_info* ele = new meta_info();

		size_t name_size = strnlen_s(name, STIIF_META_NAME_MAX);
		STIIF_ASSERT(name_size <= STIIF_META_NAME_MAX, "Meta name to long");
		ele->name = new char[name_size + 1];
		strncpy_s(ele->name, name_size + 1, name, STIIF_META_NAME_MAX);

		STIIF_ASSERT(value_size <= STIIF_META_VALUE_MAX, "Meta value size to big");
		ele->value = new char[value_size];
		ele->size = (uint8_t)value_size;
		memcpy_s(ele->value, value_size, value, value_size);

		if (!img->meta) {
			img->meta = ele;
			return ele;
		}

		// get last element
		meta_info* last = img->meta;
		while (last) {
			if (last->next == nullptr) {
				last->next = ele;
				return ele;
			}
			last = last->next;
		}
		return nullptr;
	}

	STIIF_INLINE meta_info* set_meta(const image* img, const char* name, const void* value, size_t value_size) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");
		for (meta_info* info = img->meta; info; info = info->next) {
			if (strncmp(info->name, name, STIIF_META_NAME_MAX) != 0)
				continue;

			if (info->value)
				delete[] info->value;

			STIIF_ASSERT(value_size <= STIIF_META_VALUE_MAX, "Meta value size to big");
			info->value = new char[value_size];
			info->size = (uint8_t)value_size;
			memcpy_s(info->value, value_size, value, value_size);

			return info;
		}
		STIIF_ASSERT(img->meta != nullptr, "Image does not contain meta data with specified name");
		return nullptr;
	}

	STIIF_INLINE meta_info* get_meta(const image* img, const char* name) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");
		STIIF_ASSERT(img->meta != nullptr, "Image does not contain any meta data");
		for (meta_info* info = img->meta; info; info = info->next) {
			if (strncmp(info->name, name, STIIF_META_NAME_MAX) != 0)
				continue;
			return info;
		}
		STIIF_ASSERT(img->meta != nullptr, "Image does not contain meta data with specified name");
		return nullptr;
	}

	STIIF_INLINE bool remove_meta(image* img, const char* name) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");
		for (meta_info* info = img->meta, *prev = nullptr; info; info = info->next) {
			if (strncmp(info->name, name, STIIF_META_NAME_MAX) != 0) {
				prev = info;
				continue;
			}

			// delete meta
			if (info->name)
				delete[] info->name;
			info->name = nullptr;

			if (info->value)
				delete[] info->value;
			info->value = nullptr;

			// restory list
			if (prev) {
				if (info->next) {
					prev->next = info->next;
				}
				else {
					prev->next = nullptr;
				}
			}
			else {
				if (info->next) {
					img->meta = info->next;
				}
				else {
					img->meta = nullptr;
				}
			}
			
			delete info;
			return true;
		}
		return false;
	}

	STIIF_INLINE bool clear_meta(const image* img) {
		STIIF_ASSERT(img != nullptr, "Empty image provided");
		meta_info* last = img->meta;
		while (last) {
			if (last->name)
				delete last->name;
			if (last->value)
				delete last->value;

			meta_info* del = last;
			if (last->next == nullptr) {
				delete del;
				break;
			}
			else {
				last = last->next;
				delete del;
			}

		}
		return true;
	}

	STIIF_INLINE size_t save_meta_info(FILE* file, const meta_info* info) {
		STIIF_ASSERT(file != nullptr, "Invalid file provided");
		STIIF_ASSERT(info != nullptr, "Invalid meta info provided");

		STIIF_ASSERT(info->name != nullptr, "Invalid meta name provided");
		STIIF_ASSERT(info->value != nullptr, "Invalid meta value provided");

		const size_t name_size = strnlen_s(info->name, STIIF_META_NAME_MAX);
		STIIF_ASSERT(name_size > 0, "Invalid meta name provided");
		STIIF_ASSERT(name_size < STIIF_META_NAME_MAX, "Invalid meta name provided");
		STIIF_ASSERT(info->name[name_size] == '\0', "Meta name not null terminated");

		const size_t value_size = info->size;
		STIIF_ASSERT(value_size > 0, "Invalid meta value provided");
		STIIF_ASSERT(value_size < STIIF_META_VALUE_MAX, "Invalid meta value provided");

		const size_t size_size = sizeof(info->size);
		STIIF_ASSERT(size_size > 0, "Invalid meta value provided");

		// write name
		const size_t name_written = fwrite(info->name, sizeof(info->name[0]), name_size + 1, file);
		STIIF_ASSERT(name_written == (name_size + 1), "Error writing meta name");

		// write value size
		const size_t size_written = fwrite(&info->size, size_size, 1, file);
		STIIF_ASSERT(size_written == 1, "Error writing meta value size");

		// write value
		const size_t value_written = fwrite(info->value, value_size, 1, file);
		STIIF_ASSERT(value_written == 1, "Error writing meta value");

		return (name_written * sizeof(info->name[0])) + (size_written * size_size) + (value_written * value_size);
	}

	STIIF_INLINE meta_info* load_meta_info(FILE* file, image* img) {
		STIIF_ASSERT(file != nullptr, "Invalid file provided");
		STIIF_ASSERT(img != nullptr, "Invalid image provided");

		// read name
		char* name = new char[STIIF_META_NAME_MAX + 1];
		size_t name_size = 0;
		for (name_size = 0; name_size < STIIF_META_NAME_MAX; name_size++) {
			char c;
			STIIF_ASSERT(fread(&c, sizeof(c), 1, file) == 1, "Error reading meta name");

			name[name_size] = c;
			if (c == '\0') {
				break;
			}
		}
		STIIF_ASSERT(name_size > 0, "Error reading meta name");
		STIIF_ASSERT(name[name_size] == '\0', "Error reading meta name");

		// read value size
		uint8_t size = 0;
		STIIF_ASSERT(fread(&size, sizeof(size), 1, file) == 1, "Error reading meta value size");
		STIIF_ASSERT(size > 0, "Error reading meta value size");

		// read value
		char* value = new char[STIIF_META_VALUE_MAX];
		STIIF_ASSERT(fread(value, size, 1, file) == 1, "Error reading meta value");

		auto* meta = add_meta(img, name, value, size);

		delete[] value;
		delete[] name;

		return meta;
	}
}

#endif