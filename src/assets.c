#include "assets.h"
#include "shader.h"
#include "texture.h"

static Shader shaders[SHADER_COUNT];
static Texture2D textures[TEXTURE_COUNT];

void assets_init(void)
{
    shaders[SHADER_CHUNK] = shader_load("./res/shaders/chunk_vs.glsl", "./res/shaders/chunk_fs.glsl");

    textures[TEXTURE_ATLAS] = texture2d_load("./res/textures/atlas.png", false);
}

void assets_destroy(void)
{
    for (int i = 0; i < SHADER_COUNT; i++)
        shader_destroy(&shaders[i]);

    for (int i = 0; i < TEXTURE_COUNT; i++)
        texture2d_destroy(&textures[i]);
}

Shader *assets_get_shader(enum ShaderType type)
{
    return &shaders[type];
}

Texture2D *assets_get_texture2d(enum TextureType type)
{
    return &textures[type];
}
