/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/object/object.h"

namespace wgk {

const name& object::get_name() const {
	return m_name;
}

std::uint64_t object::get_static_type() {
	static const std::uint64_t type = hash_str("object");
	return type;
}

std::uint64_t object::get_type() const {
	return get_static_type();
}

bool object::is_a(std::uint64_t type) const {
	return type == get_static_type();
}

void object::set_name(const name& name) {
	m_name = name;
}

object_handle object::get_handle() const {
	return m_handle;
}

object_lifetime object::get_lifetime() const {
	return m_lifetime;
}

} /* namespace wgk */
