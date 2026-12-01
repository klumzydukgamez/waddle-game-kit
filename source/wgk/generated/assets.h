/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#if !defined WGK_GENERATED_ASSETS_H
#define WGK_GENERATED_ASSETS_H

#include <cstddef>
#include <cstdint>

namespace wgk::asset {

enum class shader {
	wgk_skibidi,
	wgk_test,
	count
};

enum class texture {
	wgk_hello,
	wgk_unknown,
	count
};

namespace raw {

extern const char* const wgk_test_frag;
extern const char* const wgk_test_vert;

extern const std::uint8_t* const wgk_hello_png;
extern const std::size_t wgk_hello_png_size;

extern const std::uint8_t* const wgk_unknown_png;
extern const std::size_t wgk_unknown_png_size;

} /* namespace raw */

} /* namespace wgk::asset */

#endif /* WGK_GENERATED_ASSETS_H */