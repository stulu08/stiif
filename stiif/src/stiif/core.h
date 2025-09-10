#pragma once

// when using STIIF_INLINE no linking or building is required
// use for inline -> #define STIIF_INLINE
#ifdef STIIF_INLINE
#undef STIIF_INLINE
#define STIIF_INLINE inline
#endif

// define own assert handling
#ifndef STIIF_ASSERT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#define STIIF_ASSERT(expr, msg) if(!(expr)){fprintf(stderr, "Error assertion failed: %s\n", msg); assert(expr); exit(-1); }
#endif

// define if stbi is already staticly linked or using STIIF_INLINE
#ifndef STIIF_NO_BUILD_STBI
#define STIIF_BUILD_STBI
#endif

// faster file io
#define FAST_MODE

#ifdef _WIN32
	#if !defined(STIIF_STATIC) && !defined(STIIF_INLINE)
		#ifdef STIIF_BUILD
			#define STIIF_API __declspec(dllexport)
		#else	
			#define STIIF_API __declspec(dllimport)
		#endif
	#else
		#define STIIF_API
	#endif
#endif