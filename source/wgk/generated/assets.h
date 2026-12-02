/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#if !defined WGK_GENERATED_ASSETS_H
#define WGK_GENERATED_ASSETS_H

#include <cstddef>
#include <cstdint>

#define WGK_MATERIAL_ASSET_COUNT static_cast<std::size_t>(wgk::asset::material::count)
#define WGK_TEXTURE_ASSET_COUNT static_cast<std::size_t>(wgk::asset::texture::count)

namespace wgk::asset {

enum class material {
	wgk_test = 0,
	count = 1
};

enum class texture {
	wgk_unknown = 0,
	count = 1
};

namespace raw {

extern const char* const wgk_test_vert;
extern const char* const wgk_test_frag;

extern const std::uint8_t* const wgk_unknown_png;
extern const std::size_t wgk_unknown_png_size;

} /* namespace raw */

namespace payload {

extern struct {
	const char* const* vert = nullptr;
	const char* const* frag = nullptr;
} materials[WGK_MATERIAL_ASSET_COUNT];

extern struct {
	const std::uint8_t* const* data = nullptr;
	const std::size_t* const size = nullptr;
} textures[WGK_TEXTURE_ASSET_COUNT];

} /* namespace payload */

} /* namespace wgk::asset */

#endif /* WGK_GENERATED_ASSETS_H */