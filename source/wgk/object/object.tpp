/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_OBJECT_TPP
#define WGK_OBJECT_TPP

#include "wgk/object/object.h"

namespace wgk {

template <typename t>
t* cast(object* obj) {
	static_assert(std::is_base_of_v<object, t>, "cast<t>: t must inherit from object.");
	if (obj && obj->is_a(t::get_static_type()))
		return static_cast<t*>(obj);
	return nullptr;
}

template <typename t>
const t* cast(const object* obj) {
	static_assert(std::is_base_of_v<object, t>, "cast<t>: t must inherit from object.");
	if (obj && obj->is_a(t::get_static_type()))
		return static_cast<const t*>(obj);
	return nullptr;
}

} /* namespace wgk */

#endif /* WGK_OBJECT_TPP */
