#pragma once

#include <glad/glad.h>
#include <string>

class Shader {
private:
  unsigned int programId = 0;

  unsigned int compile(const std::string &source, GLenum type);
  void trace(unsigned int shader);

public:
  int build(const char *vertPath, const char *fragPath);
  void use();
  unsigned int getId() const;
  void setVec2(const char *name, float x, float y);
  void setFloat(const char *name, float value);
  ~Shader();
};
