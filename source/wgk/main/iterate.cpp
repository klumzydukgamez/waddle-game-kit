/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/log.h"
#include "wgk/state.h"
#include "wgk/main.h"

namespace wgk::main {

bool iterate() {
	glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	if (!SDL_GL_SwapWindow(g_state->window))
		log::warning("Failed to swap SDL window: %s.", SDL_GetError());

	return true;
}

} /* namespace wgk::main */
