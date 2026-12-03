/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_ACTOR_H
#define WGK_ACTOR_H

#include "wgk/object/object.h"

namespace wgk {

class actor : public object {
public:
	WGK_OBJECT(actor, object, object_lifetime::level)

private:
};

} /* namespace wgk */

#endif /* WGK_ACTOR_H */
