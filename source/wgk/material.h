/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined WGK_MATERIAL_H
#define WGK_MATERIAL_H

#include "wgk/generated/assets.h"
#include "wgk/main.h"

#include <GLES3/gl3.h>

namespace wgk {

class material {
public:
	void use() const;

private:
	friend bool main::init();
	friend void main::quit();

	bool m_create(asset::payload::material& payload);
	void m_destroy();

	GLuint m_program = 0;
};

material* get_material(asset::material material);

} /* namespace wgk */

#endif /* WGK_MATERIAL_H */
