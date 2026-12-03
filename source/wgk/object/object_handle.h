/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_OBJECT_HANDLE_H
#define WGK_OBJECT_HANDLE_H

#include <cstdint>

namespace wgk {

class object_handle {
public:
	object_handle() = default;

	object_handle(const object_handle& other) = default;
	object_handle(object_handle&& other) = default;

	~object_handle() = default;

	object_handle& operator=(const object_handle& other) = default;
	object_handle& operator=(object_handle&& other) = default;

	explicit operator bool() const;
	bool operator!() const;

	bool operator==(const object_handle& other) const;
	bool operator!=(const object_handle& other) const;

	std::uint32_t get_index() const;
	std::uint32_t get_generation() const;
	bool is_null() const;

private:
	template <std::uint32_t>
	friend class object_pool;

	object_handle(std::uint32_t index, std::uint32_t generation);

	std::uint32_t m_index = 0;
	std::uint32_t m_generation = 0;
};

} /* namespace wgk */

#endif /* WGK_OBJECT_HANDLE_H */
