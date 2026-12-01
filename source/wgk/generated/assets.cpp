/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

/* This is a generated file, do not edit! */

#include "wgk/generated/assets.h"

static const char emb_wgk_test_frag[] = {
#embed "wgk/test.frag" suffix(, 0)
};
static const char emb_wgk_test_vert[] = {
#embed "wgk/test.vert" suffix(, 0)
};

static const std::uint8_t emb_wgk_hello_png[] = {
#embed "wgk/hello.png"
};

static const std::uint8_t emb_wgk_unknown_png[] = {
#embed "wgk/unknown.png"
};

namespace wgk::asset::raw {

const char* const wgk_test_frag = emb_wgk_test_frag;
const char* const wgk_test_vert = emb_wgk_test_vert;

const std::uint8_t* const wgk_hello_png = emb_wgk_hello_png;
const std::size_t wgk_hello_png_size = sizeof(emb_wgk_hello_png);

const std::uint8_t* const wgk_unknown_png = emb_wgk_unknown_png;
const std::size_t wgk_unknown_png_size = sizeof(emb_wgk_unknown_png);

} /* namespace wgk::asset::raw */
