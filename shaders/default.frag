// shaders/basic.frag
#version 450
// layout(location = 0) in vec2 vUV;
layout(location = 0) out vec4 outColor;

// layout(set = 2, binding = 0) uniform sampler2D tex;

void main() { outColor = vec4(1, 0, 0, 1); }