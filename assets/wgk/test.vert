/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#version 300 es

out vec3 vColor;

const vec2 gVertices[3] = vec2[3](
	vec3( 0.0,  0.5), /* top */
	vec3(-0.5, -0.5), /* bottom left */
	vec3( 0.5, -0.5)  /* bottom right */
);

const vec3 gColors[3] = vec3[3](
	vec3(1.0, 0.0, 0.0), /* top */
	vec3(0.0, 1.0, 0.0), /* bottom left */
	vec3(0.0, 0.0, 1.0)  /* bottom right */
);

void main() {
	vColor = gColors[gl_VertexID];
	gl_Position = vec4(gVertices[gl_VertexID], 0.0, 1.0);
}
