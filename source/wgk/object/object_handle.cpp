/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/object/object_handle.h"

namespace wgk {

object_handle::operator bool() const {
	return !is_null();
}

bool object_handle::operator!() const {
	return is_null();
}

bool object_handle::operator==(const object_handle& other) const {
	return m_index == other.m_index && m_generation == other.m_generation;
}

bool object_handle::operator!=(const object_handle& other) const {
	return !(*this == other);
}

std::uint32_t object_handle::get_index() const {
	return m_index;
}

std::uint32_t object_handle::get_generation() const {
	return m_generation;
}

bool object_handle::is_null() const {
	return m_generation == 0;
}

object_handle::object_handle(std::uint32_t index, std::uint32_t generation) {
	m_index = index;
	m_generation = generation;
}

} /* namespace wgk */
