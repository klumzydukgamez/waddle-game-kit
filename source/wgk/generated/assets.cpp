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

const char* const wgk_test_vert = emb_wgk_test_vert;
const char* const wgk_test_frag = emb_wgk_test_frag;

const std::uint8_t* const wgk_unknown_png = emb_wgk_unknown_png;
const std::size_t wgk_unknown_png_size = sizeof(emb_wgk_unknown_png);

} /* namespace raw */

namespace payload {

decltype(materials) materials = {
	[static_cast<std::size_t>(material::wgk_test)] = {
		&raw::wgk_test_vert,
		&raw::wgk_test_frag
	}
};

decltype(textures) textures = {
	[static_cast<std::size_t>(texture::wgk_unknown)] = {
		&raw::wgk_unknown_png,
		&raw::wgk_unknown_png_size
	}
};

} /* namespace payload */

} /* namespace wgk::asset */
