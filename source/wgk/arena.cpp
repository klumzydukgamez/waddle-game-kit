/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_ARENA_TPP
#define WGK_ARENA_TPP

#include "wgk/arena.h"

namespace wgk {

arena::arena(void* buffer, std::size_t capacity) {
	m_buffer = static_cast<std::uint8_t*>(buffer);
	m_capacity = capacity;
}

void* arena::allocate(std::size_t size, std::size_t alignment) {
	if (!m_buffer) {
		/* no memory */
		return nullptr;
	}
	std::uintptr_t base = reinterpret_cast<std::uintptr_t>(m_buffer);
	std::uintptr_t current = base + m_offset;
	std::uintptr_t aligned = (current + (alignment - 1)) & ~(alignment - 1);
	std::size_t padding = aligned - current;
	if (m_offset + padding + size > m_capacity) {
		/* out of memory */
		return nullptr;
	}
	m_offset += padding + size;
	return reinterpret_cast<void*>(aligned);
}

void arena::reset() {
	m_offset = 0;
}

std::size_t arena::get_usage() const {
	return m_offset;
}

std::size_t arena::get_capacity() const {
	return m_capacity;
}

} /* namespace wgk */

#endif /* WGK_ARENA_TPP */
