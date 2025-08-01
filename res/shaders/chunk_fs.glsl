#version 330 core
in vec3 v_normal;
in vec2 v_texcoord;
in float v_shade;

out vec4 frag_color;

uniform sampler2D u_texture;

void main()
{
    vec4 tex = texture(u_texture, v_texcoord);
    frag_color = vec4(tex.rgb * v_shade, tex.a);
}
