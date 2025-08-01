#pragma once

#include "texture.h"
#include "shader.h"

enum TextureType {
    TEXTURE_ATLAS,
    TEXTURE_COUNT
};

enum ShaderType {
    SHADER_CHUNK,
    SHADER_COUNT
};

void assets_init(void);
void assets_destroy(void);

Texture2D *assets_get_texture2d(enum TextureType type);
Shader *assets_get_shader(enum ShaderType type);
