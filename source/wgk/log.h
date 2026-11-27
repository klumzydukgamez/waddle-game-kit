/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_LOG_H
#define WGK_LOG_H

#include <SDL3/SDL_stdinc.h>

namespace wgk::log {

enum class level {
	info,
	trace,
	warning,
	error,
	failure
};

void log(level lvl, const char* fmt, va_list args);
void log(level lvl, const char* fmt, ...);

void info(const char* fmt, ...);
void trace(const char* fmt, ...);
void warning(const char* fmt, ...);
void error(const char* fmt, ...);
void failure(const char* fmt, ...);

} /* namespace wgk::log */

#endif /* WGK_LOG_H */
