#include <glad/glad.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "texture.h"
#include "util/util.h"

Texture2D texture2d_load(const char *path, bool flip_vertically)
{
    Texture2D tex = {0};

    stbi_set_flip_vertically_on_load(flip_vertically);

    unsigned char *data = stbi_load(path, &tex.width, &tex.height, &tex.channels, 4);
    if (!data)
        ERROR_EXIT("Failed to load texture: %s", path);

    glGenTextures(1, &tex.id);
    glBindTexture(GL_TEXTURE_2D, tex.id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tex.width, tex.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, -1);

    stbi_image_free(data);
    return tex;
}

void texture2d_bind(const Texture2D *texture, int unit)
{
    glActiveTexture(GL_TEXTURE + unit);
    glBindTexture(GL_TEXTURE_2D, texture->id);
}

void texture2d_destroy(Texture2D *texture)
{
    if (texture->id) {
        glDeleteTextures(1, &texture->id);
        texture->id = 0;
    }
}
