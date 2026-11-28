#pragma once

#include <glad/glad.h>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

namespace craft {

class Shader {
private:
  unsigned int programId = 0;

  void trace(unsigned int shader) {
    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
      glGetShaderInfoLog(shader, 512, nullptr, infoLog);
      std::cout << "ERROR::SHADER::COMPILATION_FAILED\n"
                << infoLog << std::endl;
    }
  }

  unsigned int compile(const std::string &source, GLenum type) {
    unsigned int shader = glCreateShader(type);
    const char *src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    trace(shader);
    return shader;
  }

public:
  int build(const char *vertPath, const char *fragPath) {
    auto load = [](const char *path) {
      std::ifstream file(path);
      if (!file) {
        return std::string{};
      }
      return std::string(std::istreambuf_iterator<char>(file),
                         std::istreambuf_iterator<char>());
    };

    std::string vertSource = load(vertPath);
    std::string fragSource = load(fragPath);
    if (vertSource.empty() || fragSource.empty()) {
      std::cout << "ERROR::SHADER::FILE_NOT_FOUND" << std::endl;
      return -1;
    }

    unsigned int vertShader = compile(vertSource, GL_VERTEX_SHADER);
    unsigned int fragShader = compile(fragSource, GL_FRAGMENT_SHADER);
    programId = glCreateProgram();
    glAttachShader(programId, vertShader);
    glAttachShader(programId, fragShader);
    glLinkProgram(programId);
    glUseProgram(programId);
    glDeleteShader(vertShader);
    glDeleteShader(fragShader);
    return 0;
  }

  void use() { glUseProgram(programId); }
  unsigned int getId() const { return programId; }
  void setVec2(const char *name, float x, float y) {
    GLint location = glGetUniformLocation(programId, name);
    glUniform2f(location, x, y);
  }
  void setFloat(const char *name, float value) {
    GLint location = glGetUniformLocation(programId, name);
    glUniform1f(location, value);
  }
  ~Shader() {
    if (programId != 0)
      glDeleteProgram(programId);
  }
};

} // namespace craft
