#include "globe.hpp"
#include <iostream>

std::string load_glsl(const char *filePath) {
  std::ifstream filestream(filePath);
  std::ifstream fileStream(filePath);

  if (!fileStream.is_open()) {
    return "";
  }

  std::string fileContents = "";
  std::string currentLine;

  while (std::getline(fileStream, currentLine)) {
    fileContents += currentLine + "\n";
  }

  return fileContents;
}