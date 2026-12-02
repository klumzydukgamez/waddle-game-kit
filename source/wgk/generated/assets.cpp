/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#include "wgk/generated/assets.h"

static const char emb_wgk_test_vert[] = {
#embed "wgk/test.vert" suffix(, 0)
};
static const char emb_wgk_test_frag[] = {
#embed "wgk/test.frag" suffix(, 0)
};

static const std::uint8_t emb_wgk_unknown_png[] = {
#embed "wgk/unknown.png"
};

namespace wgk::asset {

namespace raw {

const char* const g_wgk_test_vert = emb_wgk_test_vert;
const char* const g_wgk_test_frag = emb_wgk_test_frag;

const std::uint8_t* const g_wgk_unknown_png = emb_wgk_unknown_png;
const std::size_t g_wgk_unknown_png_size = sizeof(emb_wgk_unknown_png);

} /* namespace raw */

namespace payload {

material g_materials[WGK_MATERIAL_ASSET_COUNT] = {
	[WGK_ASSET_TO_INDEX(asset::material::wgk_test)] = {
		&raw::g_wgk_test_vert,
		&raw::g_wgk_test_frag
	}
};

texture g_textures[WGK_TEXTURE_ASSET_COUNT] = {
	[WGK_ASSET_TO_INDEX(asset::texture::wgk_unknown)] = {
		&raw::g_wgk_unknown_png,
		&raw::g_wgk_unknown_png_size
	}
};

} /* namespace payload */

} /* namespace wgk::asset */
