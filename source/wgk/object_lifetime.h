/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_OBJECT_LIFETIME_H
#define WGK_OBJECT_LIFETIME_H

namespace wgk {

enum class object_lifetime {
	frame_transient = 0,
	multi_frame_transient,
	level_transient,
	instance_persistent,
	disk_persistent,
	count
};

#define WGK_OBJECT_LIFETIME_COUNT static_cast<std::size_t>(wgk::object_lifetime::count)
#define WGK_OBJECT_LIFETIME_TO_INDEX(lifetime) static_cast<std::size_t>(lifetime)
#define WGK_INDEX_TO_OBJECT_LIFETIME(index) static_cast<wgk::object_lifetime>(index)

} /* namespace wgk */

#endif /* WGK_OJBECT_LIFETIME_H */
