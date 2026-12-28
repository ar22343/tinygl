#version 430 core

layout (location = 0) out vec4 col;
layout (location = 0) in vec2 uv;

uniform sampler2D sampler;


void main() {

	if (texture(sampler, uv).x == 1.0 && texture(sampler, uv).y == 1.0 && texture(sampler, uv).z == 1.0) discard;

	col = texture(sampler, uv);

}