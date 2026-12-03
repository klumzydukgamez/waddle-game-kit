/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_NAME_H
#define WGK_NAME_H

#include <cstddef>
#include <cstdint>

namespace wgk {

std::uint64_t hash_str(const char* str);

class name {
public:
	name();
	name(const char* str);

	name(const name& other) = default;
	name(name&& other) = default;

	~name() = default;

	name& operator=(const name& other) = default;
	name& operator=(name&& other) = default;

	name& operator=(const char* str);

	bool operator==(const name& other);
	bool operator!=(const name& other);
	bool operator==(const char* str) const;
	bool operator!=(const char* str) const;

	const char* get_str() const;
	void set_str(const char* str);

	std::uint64_t get_hash() const;
	[[deprecated("implement")]]
	void set_hash(std::uint64_t hash);

	bool is_empty() const;

private:
	static constexpr std::size_t s_MAX_LENGTH = 32; /* max 31 chars */

	std::uint64_t m_hash = 0;
	char m_str[s_MAX_LENGTH];
};

} /* namespace wgk */

#endif /* WGK_NAME_H */
