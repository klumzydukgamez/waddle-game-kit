/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#if !defined WGK_GENERATED_ASSETS_H
#define WGK_GENERATED_ASSETS_H

#include <cstddef>
#include <cstdint>

#define WGK_ASSET_TO_INDEX(asset) static_cast<std::size_t>(asset)

#define WGK_MATERIAL_ASSET_COUNT static_cast<std::size_t>(wgk::asset::material::count)
#define WGK_TEXTURE_ASSET_COUNT static_cast<std::size_t>(wgk::asset::texture::count)

#define WGK_VALID_MATERIAL_ASSET(material) (WGK_ASSET_TO_INDEX(material) > WGK_ASSET_TO_INDEX(wgk::asset::material::unknown) && WGK_ASSET_TO_INDEX(material) < WGK_MATERIAL_ASSET_COUNT)
#define WGK_VALID_TEXTURE_ASSET(texture) (WGK_ASSET_TO_INDEX(texture) > WGK_ASSET_TO_INDEX(wgk::asset::texture::unknown) && WGK_ASSET_TO_INDEX(texture) < WGK_TEXTURE_ASSET_COUNT)

namespace wgk::asset {

enum class material {
	unknown = -1,
	wgk_test = 0,
	count = 1
};

enum class texture {
	unknown = -1,
	wgk_unknown = 0,
	count = 1
};

namespace raw {

extern const char* const g_wgk_test_vert;
extern const char* const g_wgk_test_frag;

extern const std::uint8_t* const g_wgk_unknown_png;
extern const std::size_t g_wgk_unknown_png_size;

} /* namespace raw */

namespace payload {

struct material {
	const char* const* vert = nullptr;
	const char* const* frag = nullptr;
};
extern material g_materials[WGK_MATERIAL_ASSET_COUNT];

struct texture {
	const std::uint8_t* const* data = nullptr;
	const std::size_t* const size = nullptr;
};
extern texture g_textures[WGK_TEXTURE_ASSET_COUNT];

} /* namespace payload */

} /* namespace wgk::asset */

#endif /* WGK_GENERATED_ASSETS_H */