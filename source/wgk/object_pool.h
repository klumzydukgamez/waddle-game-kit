/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_OBJECT_POOL_H
#define WGK_OBJECT_POOL_H

#include "wgk/arena.h"
#include "wgk/object_lifetime.h"
#include "wgk/object.h"

namespace wgk {

template <std::uint32_t tm_MAX_OBJECTS = 4096>
class object_pool {
public:
	object_pool(arena* const (&arenas)[WGK_OBJECT_LIFETIME_COUNT]);

	object_pool(const object_pool& other) = delete;
	object_pool(object_pool&& other) = delete;

	~object_pool();

	object_pool& operator=(const object_pool& other) = delete;
	object_pool& operator=(object_pool&& other) = delete;

	template <typename tm_t = object, typename... tm_args>
	object_handle create(const name& name, tm_args&&... args);

	template <typename tm_t = object, typename... tm_args>
	object_handle create(object_lifetime lifetime, const name& name, tm_args&&... args);

	void destroy(object_handle handle);

	void flush();
	void flush(object_lifetime lifetime);

	template <typename tm_t = object>
	tm_t* get(object_handle handle);

	template <typename tm_t = object>
	const tm_t* get(object_handle handle) const;

	object_handle find(const name& name) const;

private:
	static constexpr std::uint32_t s_INVALID_INDEX = UINT32_MAX;

	struct t_slot {
		object* instance = nullptr;
		std::uint32_t generation = 1;
		std::uint32_t next = s_INVALID_INDEX;
		bool alive = false;
		object_lifetime lifetime = object_lifetime::level_transient;
	};

	void f_push_slot_index(std::uint32_t index);
	std::uint32_t f_pop_slot_index();

	arena* m_arenas[WGK_OBJECT_LIFETIME_COUNT];
	t_slot m_slots[tm_MAX_OBJECTS];
	std::uint32_t m_activeCount = 0;
	std::uint32_t m_nextSlot = 0;
	std::uint32_t m_slotHead = s_INVALID_INDEX;
};

} /* namespace wgk */

#if !defined WGK_OBJECT_POOL_TPP
#include "wgk/object_pool.tpp"
#endif /* WGK_OBJECT_POOL_TPP */

#endif /* WGK_OBJECT_POOL_H */
