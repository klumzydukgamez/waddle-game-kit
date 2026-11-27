/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_STATE_H
#define WGK_STATE_H

#include <SDL3/SDL_video.h>

namespace wgk {

struct state {
	SDL_Window* window = nullptr;
	SDL_GLContext glContext = nullptr;
};

class state_proxy {
public:
	operator state&() const;
	state* operator->() const;

	state*& get_ptr();
	void set_ptr(state* state);

private:
	state* m_ptr = nullptr;
};

extern state_proxy g_state;

} /* namespace wgk */

#endif /* WGK_STATE_H */
