/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#version 300 es

precision mediump float;

in vec3 vColor;
out vec4 oColor;

void main() {
	oColor = vec4(vColor, 1.0);
}
