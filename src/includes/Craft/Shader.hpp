#pragma once

#include <fstream>
#include <glad/glad.h>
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

  static std::string load(const char *path) {
    std::ifstream file(path);
    if (!file) {
      return std::string{};
    }
    return std::string(std::istreambuf_iterator<char>(file),
                       std::istreambuf_iterator<char>());
  }

  static std::string withDefine(std::string source, const char *define) {
    size_t pos = 0;
    if (source.compare(0, 8, "#version") == 0) {
      pos = source.find('\n');
      pos = (pos == std::string::npos) ? source.size() : pos + 1;
    }
    source.insert(pos, std::string("#define ") + define + "\n");
    return source;
  }

  int link(const std::string &vertSource, const std::string &fragSource) {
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

public:
  int build(const char *vertPath, const char *fragPath) {
    return build_with_define(vertPath, fragPath, nullptr);
  }

  int build_with_define(const char *vertPath, const char *fragPath,
                        const char *define) {
    std::string vertSource = load(vertPath);
    std::string fragSource = load(fragPath);
    if (vertSource.empty() || fragSource.empty()) {
      std::cout << "ERROR::SHADER::FILE_NOT_FOUND" << std::endl;
      return -1;
    }

    if (define != nullptr) {
      vertSource = withDefine(vertSource, define);
      fragSource = withDefine(fragSource, define);
    }
    return link(vertSource, fragSource);
  }

  int build_single(const char *path, const char *define = nullptr) {
    std::string source = load(path);
    if (source.empty()) {
      std::cout << "ERROR::SHADER::FILE_NOT_FOUND" << std::endl;
      return -1;
    }

    std::string vertSource = withDefine(source, "VERTEX_SHADER");
    std::string fragSource = withDefine(source, "FRAGMENT_SHADER");
    if (define != nullptr) {
      vertSource = withDefine(vertSource, define);
      fragSource = withDefine(fragSource, define);
    }
    return link(vertSource, fragSource);
  }

  void use() { glUseProgram(programId); }
  unsigned int getId() const { return programId; }
  void setVec2(const char *name, float x, float y) {
    GLint location = glGetUniformLocation(programId, name);
    glUniform2f(location, x, y);
  }
  void setVec4(const char *name, float x, float y, float z, float k) {
    GLint location = glGetUniformLocation(programId, name);
    glUniform4f(location, x, y, z, k);
  }
  void setFloat(const char *name, float value) {
    GLint location = glGetUniformLocation(programId, name);
    glUniform1f(location, value);
  }
  void setMat4(const char *name, const float *value) {
    GLint location = glGetUniformLocation(programId, name);
    glUniformMatrix4fv(location, 1, GL_FALSE, value);
  }
  ~Shader() {
    if (programId != 0)
      glDeleteProgram(programId);
  }
};

} // namespace craft
