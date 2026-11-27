/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/state.h"

#include <SDL3/SDL_assert.h>

namespace wgk {

state_proxy::operator state&() const {
	SDL_assert(m_ptr != nullptr);
	return *m_ptr;
}

state* state_proxy::operator->() const {
	SDL_assert(m_ptr != nullptr);
	return m_ptr;
}

state*& state_proxy::get_ptr() {
	return m_ptr;
}

void state_proxy::set_ptr(state* state) {
	m_ptr = state;
}

state_proxy g_state = {};

} /* namespace wgk */
