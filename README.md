# Streamlined Transfer Intermediate Image Format (STIIF)

**STIIF** (Streamlined Transfer Intermediate Image Format) is a versatile and efficient image format designed for high-performance applications. It supports a wide range of image types, including HDR (High Dynamic Range) and LDR (Low Dynamic Range) images, with various bit depths and channel counts. STIIF is optimized for fast loading and transferring of image data, making it ideal for GPU processing and other performance-critical tasks.

## Features

- **Flexible Format Support**: STIIF can handle any bit depth and channel count, accommodating both simple and complex image types.
- **High Performance**: No compression means images can be directly loaded into memory, allowing for quick access and fast rendering.
- **Versatile Usage**: Supports HDR and LDR images, with dedicated functions for handling floating-point HDR data.
- **OpenGL Integration**: Easy integration with OpenGL using utility functions to convert STIIF formats to OpenGL formats.
- **Inline or DLL Usage**: Use STIIF as an inline library or as a DLL for maximum flexibility.

## Getting Started

### Prerequisites

- C++17 or later
- Premake 5 or later

### Installation

1. Clone the repository:
    ```bash
    git clone https://github.com/stulu08/stiif.git
    ```

2. Generate the project files using Premake:
    ```bash
    premake5 vs2022
    ```

### Configuration Options

STIIF provides several configuration options to customize its behavior depending on your project's needs. These options can be set by defining specific macros before including the STIIF headers.

Here’s an overview of the available options from `stiif/core.h`:

```cpp
#pragma once

// When using STIIF_INLINE, no linking or building is required.
#define STIIF_INLINE

// Define custom assert handling
#define STIIF_ASSERT(expr, msg) custom_assert(expr, msg)

// Define if stb_image is already linked and linking erros occure
#define STIIF_NO_BUILD_STBI
```

### Usage

#### Loading an Image

You can easily load an image using the `stiif::read_image` function:

```cpp
#include <stiif/stiif.h>

stiif::image* img;
img = stiif::read_image("filename.stiif");
```

#### Saving an Image

To save an image in STIIF format, use the `stiif::write_image` function:

```cpp
#include <stiif/stiif.h>

stiif::write_image(img, "output_filename.stiif");
```

#### Converting from Other Formats

STIIF provides functions to convert images from other formats:

- For standard LDR images:
  ```cpp
  img = stiif::convert("image.png");
  ```

- For floating-point HDR images:
  ```cpp
  img = stiif::convertf("image.hdr");
  ```

#### Accessing a Pixel

You can access a specific pixel in the image using the `stiif::get_pixel` function. The pixel will be returned in the correct format based on the image type:

```cpp
auto pixel = stiif::get_pixel(img, x, y);
```

### OpenGL Integration

STIIF supports easy integration with OpenGL through utility functions. These functions help you convert `stiif::pixel_format` to the corresponding OpenGL formats:

- **Get OpenGL Data Format**:
  ```cpp
  #include <stiif/extra/gl_conversion.h>
  
  GLenum format = gl_data_format(stiif_format);
  ```

- **Get OpenGL Internal Format**:
  ```cpp
  GLenum internalFormat = gl_internal_format(stiif_format);
  ```

- **Get OpenGL Data Type**:
  ```cpp
  GLenum dataType = gl_data_type(stiif_format);
  ```

### File Structure

The STIIF format is designed for simplicity and performance, with a straightforward file structure:

```
[ Header (11 bytes) ]
[ width (2 bytes) ] [ height (2 bytes) ]
[ start offset (2 bytes) ] [ format (1 byte) ]

[ image data ]
```

### Pixel Storage Format

Pixels are stored in the following array structure:

```
0 -> R
1 -> G
2 -> B
3 -> A
```

### Supported Formats

STIIF supports every combination of:

- **Component Count**: 1, 2, 3, 4 components (e.g., R, RG, RGB, RGBA)
- **Bit Depth**: 8, 16, 32 bits per channel

This flexibility allows STIIF to handle a wide range of image types and qualities, from simple grayscale images to high-definition, high-dynamic-range color images.

## License

This project is licensed under the BSD 3-Clause License - see the [LICENSE](LICENSE) file for details.