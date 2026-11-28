#include <freetype2/ft2build.h>
#include <iostream>
#include FT_FREETYPE_H

/*
 * Text: Drawing Text to UI using Freetype library
 * current progression is still placeholder because some important math feature
 * still not yet available to this project
 *
 * TODO: Make this feature work properly
 * */

namespace craft {

class Text {
public:
  int init() {
    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {
      std::cout << "ERROR::FREETYPE: Could not init FreeType Library"
                << std::endl;
      return -1;
    }

    FT_Face face;
    if (FT_New_Face(ft, "src/includes/Text/fonts/Roboto/Roboto.ttf", 0,
                    &face)) {
      std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
      return -1;
    }

    FT_Set_Pixel_Sizes(face, 0, 48);

    if (FT_Load_Char(face, 'X', FT_LOAD_RENDER)) {
      std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
      return -1;
    }
    return 0;
  }
};

} // namespace craft
