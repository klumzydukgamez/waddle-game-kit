/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "wgk/name.h"

#include <cstring>
#include <cstdio>

namespace wgk {

std::uint64_t hash_str(const char* str) {
	if (!str || str[0] == '\0')
		return 0;
	std::uint64_t hash = 14695981039346656037ULL; /* FNV-1a seed */
	while (*str != '\0') {
		hash ^= static_cast<std::uint64_t>(*str);
		hash *= 1099511628211ULL; /* FNV prime */
		++str;
	}
	return hash;
}

name::name() {
	m_str[0] = '\0';
}

name::name(const char* str) {
	set_str(str);
}

name& name::operator=(const char* str) {
	set_str(str);
	return *this;
}

bool name::operator==(const name& other) {
	return m_hash == other.m_hash;
}

bool name::operator!=(const name& other) {
	return m_hash != other.m_hash;
}

bool name::operator==(const char* str) const {
	return m_hash == hash_str(str);
}

bool name::operator!=(const char* str) const {
	return m_hash != hash_str(str);
}

const char* name::get_str() const {
	return m_str;
}

void name::set_str(const char* str) {
	if (!str || str[0] == '\0') {
		m_hash = 0;
		m_str[0] = '\0';
		return;
	}
	std::snprintf(m_str, s_MAX_LENGTH, "%s", str);
	m_hash = hash_str(m_str);
}

std::uint64_t name::get_hash() const {
	return m_hash;
}

/* Temporary implementation, breaks hash and str state synchronisation. */
void name::set_hash(std::uint64_t hash) {
	m_hash = hash;
	m_str[0] = '\0';
}

bool name::is_empty() const {
	return m_hash == 0;
}

} /* namespace wgk */
