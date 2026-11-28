// shaders/basic.vert
#version 450
// layout(location = 0) in vec3 inPos;
// layout(location = 1) in vec2 inUV;
// layout(location = 0) out vec2 vUV;

// layout(set = 1, binding = 0) uniform Transform { mat4 mvp; };

void main() {
  if (gl_VertexIndex == 0) {
    gl_Position = vec4(-0.5, -0.5, 0, 1);
  } else if (gl_VertexIndex == 1) {
    gl_Position = vec4(0, 0.5, 0, 1);
  } else if (gl_VertexIndex == 2) {
    gl_Position = vec4(0.5, -0.5, 0, 1);
  }
}