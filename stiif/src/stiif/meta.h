#pragma once
#include <cstdint>

#include "core.h"

namespace stiif {
	// max size of meta name
	#define STIIF_META_NAME_MAX 32
	
	// max size of meta value
	#define STIIF_META_VALUE_MAX UINT8_MAX

	struct meta_data {
		char* name = nullptr;
		void* value = nullptr;
		uint8_t size = 0;
	};
	struct meta_info {
		meta_info* next = nullptr;
		union {
			meta_data data = meta_data();
			struct {
				char* name;
				char* value;
				uint8_t size;
			};
		};
	};
}