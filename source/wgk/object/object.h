/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_OBJECT_H
#define WGK_OBJECT_H

#include "wgk/name.h"
#include "wgk/object/object_handle.h"
#include "wgk/object/object_lifetime.h"

#include <type_traits>

#define WGK_OBJECT(name, parent, lifetime)                      \
	static std::uint64_t get_static_type() {                    \
		static const std::uint64_t type = wgk::hash_str(#name); \
		return type;                                            \
	}                                                           \
	std::uint64_t get_type() const override {                   \
		return get_static_type();                               \
	}                                                           \
	bool is_a(std::uint64_t type) const override {              \
		return type == get_static_type() || parent::is_a(type); \
	}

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

	object_lifetime get_lifetime() const;

	virtual void on_create() {}
	virtual void on_destroy() {}

private:
	template <std::uint32_t>
	friend class object_pool;

	name m_name;
	object_handle m_handle;
	object_lifetime m_lifetime;
};

template <typename t>
t* cast(object* obj);

template <typename t>
const t* cast(const object* obj);

} /* namespace wgk */

#if !defined WGK_OBJECT_TPP
#include "wgk/object/object.tpp"
#endif /* WGK_OBJECT_TPP */

#endif /* WGK_OBJECT_H */
