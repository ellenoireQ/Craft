#pragma once

#include <iostream>

#ifdef CRAFT_ENABLE_LOGGING
#define CRAFT_LOG(msg)                                                         \
  do {                                                                         \
    std::cout << "[Craft] " << msg << std::endl;                               \
  } while (0)
#else
#define CRAFT_LOG(msg) ((void)0)
#endif
