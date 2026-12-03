/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_ARENA_H
#define WGK_ARENA_H

#include <cstddef>
#include <cstdint>

namespace wgk {

class arena {
public:
	arena(void* buffer, std::size_t capacity);

	arena(const arena&) = delete;
	arena(arena&&) = delete;

	~arena() = default;

	arena& operator=(const arena&) = delete;
	arena& operator=(arena&&) = delete;

	void* allocate(std::size_t size, std::size_t alignment = 16);
	void reset();

	std::size_t get_usage() const;
	std::size_t get_capacity() const;

private:
	std::uint8_t* m_buffer = nullptr;
	std::size_t m_capacity = 0;
	std::size_t m_offset = 0;
};

template <std::size_t tm_capacity>
class fixed_arena : public arena {
public:
	fixed_arena() : arena(m_storage, tm_capacity) {};

	fixed_arena(const fixed_arena& other) = delete;
	fixed_arena(fixed_arena&& other) = delete;

	~fixed_arena() = default;

	fixed_arena& operator=(const fixed_arena& other) = delete;
	fixed_arena& operator=(fixed_arena& other) = delete;

private:
	alignas(16) std::uint8_t m_storage[tm_capacity];
};

} /* namespace wgk */

#endif /* WGK_ARENA_H */
