/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/log.h"
#include "wgk/state.h"

namespace wgk {

void material::use() const {
	glUseProgram(m_program);
}

bool material::m_create(asset::payload::material& payload) {
	m_program = glCreateProgram();

	return true;
}

void material::m_destroy() {
	if (m_program)
		glDeleteProgram(m_program);
}

material* get_material(asset::material material) {
	if (!WGK_VALID_MATERIAL_ASSET(material)) {
		log::warning("Attempt to access invalid material: %llu.", WGK_ASSET_TO_INDEX(material));
		return nullptr;
	}
	return &g_state->materials[WGK_ASSET_TO_INDEX(material)];
}

} /* namespace wgk */
