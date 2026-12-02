/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/main.h"
#include "wgk/log.h"
#include "wgk/state.h"

#include <SDL3/SDL_init.h>

namespace wgk::main {

void quit() {
	if (!g_state.get_ptr()) {
		log::warning("Skipping cleanup, null state.");
		SDL_Quit();
		return;
	}

	for (int i = 0; i < WGK_MATERIAL_ASSET_COUNT; i++) {
		g_state->materials[i].m_destroy();
	}

	if (g_state->glContext) {
		SDL_GL_DestroyContext(g_state->glContext);
		g_state->glContext = nullptr;
	}

	if (g_state->window) {
		SDL_DestroyWindow(g_state->window);
		g_state->window = nullptr;
	}

	g_state->~state();
	SDL_free(g_state.get_ptr());
	g_state.set_ptr(nullptr);

	SDL_Quit();
}

} /* namespace wgk::main */
