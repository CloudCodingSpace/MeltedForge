#version 450

layout (location = 0) out vec4 outColor;

layout (location = 0) in vec2 uv;

layout (set = 1, binding = 0) uniform sampler2D u_DiffuseTex;
layout (set = 1, binding = 1) uniform sampler2D u_NormalTex;
layout (set = 1, binding = 2) uniform sampler2D u_MetallicRoughness;
layout (set = 1, binding = 3) uniform sampler2D u_EmissionTex;
layout (set = 1, binding = 4) uniform sampler2D u_AoMap;

void main() {
    if(texture(u_DiffuseTex, uv).a < 0.5)
        discard;

    outColor = vec4(1.0);
    return;
}
