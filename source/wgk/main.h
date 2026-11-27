/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_MAIN_H
#define WGK_MAIN_H

#include <SDL3/SDL_events.h>

namespace wgk::main {

bool init();
bool event(const SDL_Event& event);
bool iterate();
void quit();

} /* namespace wgk::main */

#endif /* WGK_MAIN_H */
