#include <glad/glad.h>
#include <string.h>

#include "shader.h"
#include "util/util.h"

static void check_compile_errors(unsigned int object, const char *type)
{
    int success;
    char log[1024];
    if (strcmp(type, "PROGRAM") == 0) {
        glGetProgramiv(object, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(object, 1024, NULL, log);
            ERROR_EXIT("Shader linking error type: %s\n%s", type, log);
        }
    } else {
        glGetShaderiv(object, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(object, 1024, NULL, log);
            ERROR_EXIT("Shader compile error type: %s\n%s", type, log);
        }
    }
}

Shader shader_load(const char *vs_path, const char *fs_path)
{
    const char *vs_source = file_read_text(vs_path);
    const char *fs_source = file_read_text(fs_path);

    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vs_source, NULL);
    glCompileShader(vertex);
    check_compile_errors(vertex, "VERTEX");

    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fs_source, NULL);
    glCompileShader(fragment);
    check_compile_errors(fragment, "FRAGMENT");

    Shader shader;
    shader.id = glCreateProgram();
    glAttachShader(shader.id, vertex);
    glAttachShader(shader.id, fragment);
    glLinkProgram(shader.id);
    check_compile_errors(shader.id, "PROGRAM");

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    free((char *)vs_source);
    free((char *)fs_source);

    return shader;
}

void shader_use(Shader *shader) {
    glUseProgram(shader->id);
}

void shader_destroy(Shader *shader) {
    glDeleteShader(shader->id);
}

void shader_set_int(Shader *shader, const char *name, int value) {
    glUniform1i(glGetUniformLocation(shader->id, name), value);
}

void shader_set_float(Shader *shader, const char *name, float value) {
    glUniform1f(glGetUniformLocation(shader->id, name), value);
}

void shader_set_vec2(Shader *shader, const char *name, vec2 value) {
    glUniform2fv(glGetUniformLocation(shader->id, name), 1, value);
}

void shader_set_vec3(Shader *shader, const char *name, vec3 value) {
    glUniform3fv(glGetUniformLocation(shader->id, name), 1, value);
}

void shader_set_vec4(Shader *shader, const char *name, vec4 value) {
    glUniform4fv(glGetUniformLocation(shader->id, name), 1, value);
}

void shader_set_mat4(Shader *shader, const char *name, mat4 value) {
    glUniformMatrix4fv(glGetUniformLocation(shader->id, name), 1, GL_FALSE, (float *)value);
}
