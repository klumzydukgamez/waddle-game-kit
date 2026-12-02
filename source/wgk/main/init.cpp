/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/log.h"
#include "wgk/state.h"
#include "wgk/main.h"

#include <SDL3/SDL_init.h>

#include <new>

#include "wgk/generated/assets.h"

namespace wgk::main {

bool init() {
	void* memory = SDL_malloc(sizeof(state));
	if (!memory) {
		log::error("Failed to allocate state memory: %s.", SDL_GetError());
		return false;
	}
	g_state.set_ptr(new (memory) state());

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS)) {
		log::error("Failed to init SDL: %s.", SDL_GetError());
		return false;
	}

	if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3)) {
		log::error("Failed to set gl major version: %s.", SDL_GetError());
		return false;
	}
	if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0)) {
		log::error("Failed to set gl minor version: %s.", SDL_GetError());
		return false;
	}
	if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES)) {
		log::error("Failed to set gl profile: %s.", SDL_GetError());
		return false;
	}
	if (!SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1)) {
		log::error("Failed to set gl doublebuffer: %s.", SDL_GetError());
		return false;
	}

	g_state->window = SDL_CreateWindow(
		WGK_PROJECT_NAME,
		640, 360,
		SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
	);
	if (!g_state->window) {
		log::error("Failed to create SDL window: %s.", SDL_GetError());
		return false;
	}

	g_state->glContext = SDL_GL_CreateContext(g_state->window);
	if (!g_state->glContext) {
		log::error("Failed to create SDL gl context: %s.", SDL_GetError());
		return false;
	}

	for (int i = 0; i < WGK_MATERIAL_ASSET_COUNT; i++) {
		if (g_state->materials[i].m_create(asset::payload::g_materials[i]))
			log::info("Created material: %d.", i);
		else
			log::error("Failed to create material: %d.", i);
	}

	return true;
}

} /* namespace wgk::main */
