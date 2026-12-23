// src/f4staging/f4blk_1422e0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422e0300
namespace f4m_1422e0300 {
namespace Scaleform {
namespace Render { namespace Text {
class FontManagerBase {
public:
    struct FontSearchPathInfo;
    virtual ~FontManagerBase();
};
} }
namespace GFx {
class FontHandle;
class FontManager : public Render::Text::FontManagerBase {
public:
    virtual FontHandle* CreateFontHandle(const char* pfontName, unsigned int matchFontFlags, bool allowListOfFonts, Render::Text::FontManagerBase::FontSearchPathInfo* searchInfo);
protected:
    FontHandle* CreateFontHandleFromName(const char* pfontName, unsigned int matchFontFlags, Render::Text::FontManagerBase::FontSearchPathInfo* searchInfo);
};

// src: PC_PDB_2019 0x1422e0300
FontHandle* FontManager::CreateFontHandle(const char* pfontName, unsigned int matchFontFlags, bool allowListOfFonts, Render::Text::FontManagerBase::FontSearchPathInfo* searchInfo)
{
    if (!allowListOfFonts)
        return CreateFontHandleFromName(pfontName, matchFontFlags, searchInfo);
    FontHandle* pHandle = 0;
    const char* pname = pfontName;
    const char* comma;
    do {
        char nameBuf[128];
        const char* name;
        comma = strchr(pname, ',');
        if (comma) {
            size_t len = comma - pname;
            if (len > 0x7f)
                continue;
            strncpy_s(nameBuf, 0x7f, pname, len);
            ++pname;
            nameBuf[len] = 0;
            pname += len;
            name = nameBuf;
        } else {
            name = pname;
        }
        pHandle = CreateFontHandleFromName(name, matchFontFlags, searchInfo);
    } while (!pHandle && comma);
    return pHandle;
}
} }
}   // namespace f4m_1422e0300
