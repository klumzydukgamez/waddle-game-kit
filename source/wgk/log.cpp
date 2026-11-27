/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/log.h"

#include <SDL3/SDL_time.h>

#include <emscripten/console.h>

namespace wgk::log {

void log(level lvl, const char* fmt, va_list args) {
	SDL_Time ticks;
	SDL_DateTime dateTime;
	SDL_GetCurrentTime(&ticks);
	SDL_TimeToDateTime(ticks, &dateTime, true);

	char buffer[1024];
	SDL_vsnprintf(buffer, sizeof(buffer), fmt, args);

	char formatted[2024];
	switch (lvl) {
		case level::info:
			SDL_snprintf(
				formatted, sizeof(formatted),
				"%0.2d:%0.2d:%0.2d [INFO] %s",
				dateTime.hour, dateTime.minute, dateTime.second,
				buffer
			);
			emscripten_console_log(formatted);
			break;
		case level::trace:
			SDL_snprintf(
				formatted, sizeof(formatted),
				"%0.2d:%0.2d:%0.2d [TRACE] %s",
				dateTime.hour, dateTime.minute, dateTime.second,
				buffer
			);
			emscripten_console_trace(formatted);
			break;
		case level::warning:
			SDL_snprintf(
				formatted, sizeof(formatted),
				"%0.2d:%0.2d:%0.2d [WARNING] %s",
				dateTime.hour, dateTime.minute, dateTime.second,
				buffer
			);
			emscripten_console_warn(formatted);
			break;
		case level::error:
			SDL_snprintf(
				formatted, sizeof(formatted),
				"%0.2d:%0.2d:%0.2d [ERROR] %s",
				dateTime.hour, dateTime.minute, dateTime.second,
				buffer
			);
			emscripten_console_error(formatted);
			break;
		case level::failure:
			SDL_snprintf(
				formatted, sizeof(formatted),
				"%0.2d:%0.2d:%0.2d [FAILURE] %s",
				dateTime.hour, dateTime.minute, dateTime.second,
				buffer
			);
			emscripten_console_error(formatted);
			break;
		default:
			break;
	}
}

void log(level lvl, const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	log(lvl, fmt, args);
	va_end(args);
}

void info(const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	log(level::info, fmt, args);
	va_end(args);
}

void trace(const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	log(level::trace, fmt, args);
	va_end(args);
}

void warning(const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	log(level::warning, fmt, args);
	va_end(args);
}

void error(const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	log(level::error, fmt, args);
	va_end(args);
}

void failure(const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	log(level::failure, fmt, args);
	va_end(args);
}

} /* namespace wgk::log */
