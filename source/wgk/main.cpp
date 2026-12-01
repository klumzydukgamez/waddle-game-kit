/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/log.h"
#include "wgk/main.h"

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>
#undef main

#include <emscripten/emscripten.h>

SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv) {
	wgk::log::info("wgk::main::init entered.");
	if (!wgk::main::init()) {
		wgk::log::failure("wgk::main::init failed.");
		return SDL_APP_FAILURE;
	}
	wgk::log::info("wgk::main::init succeeded.");
	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
	if (!wgk::main::event(*event)) {
		wgk::log::info("wgk::main::event terminated.");
		return SDL_APP_SUCCESS;
	}
	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
	if (!wgk::main::iterate()) {
		wgk::log::info("wgk::main::iterate terminated.");
		return SDL_APP_SUCCESS;
	}
	return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
	wgk::log::info("wgk::main::quit entered.");
	wgk::main::quit();
	wgk::log::info("wgk::main::quit succeeded.");
	emscripten_force_exit(result == SDL_APP_SUCCESS ? 0 : 1);
}
