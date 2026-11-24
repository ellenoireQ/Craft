#include "Shader.hpp"
#include <globe.hpp>
#include <iostream>

void Shader::trace(unsigned int shader) {
  int success;
  char infoLog[512];
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

  if (!success) {
    glGetShaderInfoLog(shader, 512, NULL, infoLog);
    std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
  }
}

unsigned int Shader::compile(const std::string &source, GLenum type) {
  unsigned int shader = glCreateShader(type);
  const char *src = source.c_str();
  glShaderSource(shader, 1, &src, NULL);
  glCompileShader(shader);
  trace(shader);
  return shader;
}

int Shader::build(const char *vertPath, const char *fragPath) {
  std::string vertSource = load_glsl(vertPath);
  std::string fragSource = load_glsl(fragPath);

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

void Shader::use() { glUseProgram(programId); }

unsigned int Shader::getId() const { return programId; }

void Shader::setVec2(const char *name, float x, float y) {
  GLint location = glGetUniformLocation(this->getId(), name);
  glUniform2f(location, x, y);
}

void Shader::setFloat(const char *name, float value) {
  GLint location = glGetUniformLocation(this->getId(), name);
  glUniform1f(location, value);
}

Shader::~Shader() {
  if (programId != 0) {
    glDeleteProgram(programId);
  }
}
