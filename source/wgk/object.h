/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_OBJECT_H
#define WGK_OBJECT_H

#include "wgk/name.h"
#include "wgk/object_handle.h"

#include <type_traits>

namespace wgk {

class object {
public:
	object() = default;

	object(const object& other) = delete;
	object(object&& other) = delete;

	virtual ~object() = default;

	object& operator=(const object& other) = delete;
	object& operator=(object&& other) = delete;

	static std::uint64_t get_static_type();
	virtual std::uint64_t get_type() const;
	virtual bool is_a(std::uint64_t type) const;

	const name& get_name() const;
	void set_name(const name& name);

	object_handle get_handle() const;

	virtual void on_create() {}
	virtual void on_destroy() {}

private:
	template <std::uint32_t>
	friend class object_pool;

	object_handle m_handle;
	name m_name;
};

template <typename t>
t* cast(object* obj);

template <typename t>
const t* cast(const object* obj);

} /* namespace wgk */

#if !defined WGK_OBJECT_TPP
#include "wgk/object.tpp"
#endif /* WGK_OBJECT_TPP */

#endif /* WGK_OBJECT_H */
