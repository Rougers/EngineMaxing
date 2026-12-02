#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

uniform mat4 u_Model;
uniform mat4 u_Projection;
uniform vec4 u_UVRect;

out vec2 v_TexCoord;

void main()
{
    v_TexCoord = mix(
        u_UVRect.xy,
        u_UVRect.zw,
        aTexCoord
    );

    gl_Position =
        u_Projection *
        u_Model *
        vec4(aPos, 1.0);
}