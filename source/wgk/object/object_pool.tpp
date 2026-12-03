/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_OBJECT_POOL_TPP
#define WGK_OBJECT_POOL_TPP

#include "wgk/object/object_pool.h"

#include <cassert>
#include <new>

namespace wgk {

template <std::uint32_t tm_MAX_OBJECTS>
object_pool<tm_MAX_OBJECTS>::object_pool(arena* const (&arenas)[WGK_OBJECT_LIFETIME_COUNT]) {
	for (std::size_t i = 0; i < WGK_OBJECT_LIFETIME_COUNT; i++) {
		assert(arenas[i] != nullptr && "Arena pionter cannot be null."); /* reword message */
		m_arenas[i] = arenas[i];
	}
}

template <std::uint32_t tm_MAX_OBJECTS>
object_pool<tm_MAX_OBJECTS>::~object_pool() {
	flush();
}

template <std::uint32_t tm_MAX_OBJECTS>
template <typename tm_t, typename... tm_args>
object_handle object_pool<tm_MAX_OBJECTS>::create(const name& name, tm_args&&... args) {
	static_assert(std::is_base_of_v<object, tm_t>, "tm_t must inherit from object."); /* reword message */
	return create<tm_t>(tm_t::s_DEFAULT_LIFETIME, name, std::forward<tm_args>(args)...);
}

template <std::uint32_t tm_MAX_OBJECTS>
template <typename tm_t, typename... tm_args>
object_handle object_pool<tm_MAX_OBJECTS>::create(object_lifetime lifetime, const name& name, tm_args&&... args) {
	static_assert(std::is_base_of_v<object, tm_t>, "tm_t must inherit from object."); /* reword message */

	if (WGK_OBJECT_LIFETIME_TO_INDEX(lifetime) >= WGK_OBJECT_LIFETIME_COUNT) {
		/* invalid lifetime */
		return {};
	}

	if (name.is_empty()) {
		/* empty name */
		return {};
	}

	std::uint32_t slotIndex = f_pop_slot_index();
	if (slotIndex == s_INVALID_INDEX) {
		/* no free slots */
		return {};
	}

	void* mem = m_arenas[WGK_OBJECT_LIFETIME_TO_INDEX(lifetime)]->allocate(sizeof(tm_t), alignof(tm_t));
	if (!mem) {
		/* failed to allocate */
		f_push_slot_index(slotIndex);
		return {};
	}

	auto* instance = new (mem) tm_t(static_cast<tm_args&&>(args)...);

	t_slot& slot = m_slots[slotIndex];
	slot.instance = instance;
	if (slot.generation == 0)
		slot.generation = 1;
	slot.alive = true;
	slot.lifetime = lifetime;

	instance->m_handle = object_handle(slotIndex, slot.generation);
	instance->m_lifetime = lifetime;
	instance->set_name(name);
	m_activeCount++;

	instance->on_create();

	return instance->m_handle;
}

template <std::uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::destroy(object_handle handle) {
	object* object = get(handle);
	if (!object) {
		/* invalid handle */
		return;
	}

	t_slot& slot = m_slots[handle.m_index];

	object->on_destroy();
	object->~object();

	slot.instance = nullptr;
	slot.generation++;
	if (slot.generation == 0)
		slot.generation = 1;
	slot.alive = false;

	f_push_slot_index(handle.m_index);
	m_activeCount--;
}

template <std::uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::flush() {
	for (std::size_t i = 0; i < WGK_OBJECT_LIFETIME_COUNT; i++) {
		flush(WGK_INDEX_TO_OBJECT_LIFETIME(i));
	}
}

template <std::uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::flush(object_lifetime lifetime) {
	if (WGK_OBJECT_LIFETIME_TO_INDEX(lifetime) >= WGK_OBJECT_LIFETIME_COUNT) {
		/* invalid lifetime */
		return;
	}

	for (std::uint32_t i = 0; i < m_nextSlot; i++) {
		t_slot& slot = m_slots[i];
		if (slot.alive && slot.lifetime == lifetime) {
			object* object = slot.instance;
			object->on_destroy();
			object->~object();

			slot.instance = nullptr;
			slot.generation++;
			if (slot.generation == 0)
				slot.generation = 1;
			slot.alive = false;

			f_push_slot_index(i);
			m_activeCount--;
		}
	}

	m_arenas[WGK_OBJECT_LIFETIME_TO_INDEX(lifetime)]->reset();
}

template <std::uint32_t tm_MAX_OBJECTS>
template <typename tm_t>
tm_t* object_pool<tm_MAX_OBJECTS>::get(object_handle handle) {
	static_assert(std::is_base_of_v<object, tm_t>, "tm_t must inherit from object."); /* reword message */
	if (!handle || handle.m_index >= m_nextSlot) {
		/* invalid handle */
		return nullptr;
	}
	const t_slot& slot = m_slots[handle.m_index];
	if (!slot.alive || slot.generation != handle.m_generation) {
		/* invalid slot */
		return nullptr;
	}

	if constexpr (std::is_same_v<tm_t, object>)
		return slot.instance;
	else
		return cast<tm_t>(slot.instance);
}

template <std::uint32_t tm_MAX_OBJECTS>
template <typename tm_t>
const tm_t* object_pool<tm_MAX_OBJECTS>::get(object_handle handle) const {
	static_assert(std::is_base_of_v<object, tm_t>, "tm_t must inherit from object."); /* reword message */
	if (!handle || handle.m_index >= m_nextSlot) {
		/* invalid handle */
		return nullptr;
	}
	const t_slot& slot = m_slots[handle.m_index];
	if (!slot.alive || slot.generation != handle.m_generation) {
		/* invalid slot */
		return nullptr;
	}

	if constexpr (std::is_same_v<tm_t, object>)
		return slot.instance;
	else
		return cast<tm_t>(slot.instance);
}

template <std::uint32_t tm_MAX_OBJECTS>
object_handle object_pool<tm_MAX_OBJECTS>::find(const name& name) const {
	if (name.is_empty()) {
		/* empty name */
		return {};
	}
	for (std::uint32_t i = 0; i < m_nextSlot; i++) {
		t_slot& slot = m_slots[i];
		if (slot.alive && slot.instance->get_name() == name)
			return m_slots[i].instance->get_handle();
	}
	/* failed to find */
	return {};
}

template <std::uint32_t tm_MAX_OBJECTS>
std::uint32_t object_pool<tm_MAX_OBJECTS>::f_pop_slot_index() {
	if (m_slotHead != s_INVALID_INDEX) {
		std::uint32_t index = m_slotHead;
		m_slotHead = m_slots[index].next;
		m_slots[index].next = s_INVALID_INDEX;
		return index;
	}
	if (m_nextSlot < tm_MAX_OBJECTS)
		return m_nextSlot++;
	/* out of slots */
	return s_INVALID_INDEX;
}

template <std::uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::f_push_slot_index(std::uint32_t index) {
	m_slots[index].next = m_slotHead;
	m_slotHead = index;
}

} /* namespace wgk */

#endif /* WGK_OBJECT_POOL_TPP */
