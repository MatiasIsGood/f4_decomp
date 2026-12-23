// src/f4staging/f4blk_1422d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422d4310
namespace f4m_1422d4310 {
extern const unsigned char DAT_142ee6ad0[];
extern const unsigned char DAT_142ee6dc0[];

namespace Scaleform {
namespace Render {

class TreeRoot {
public:
    virtual void AddRef();
};

struct RectLong {
    int left;
    int top;
    int right;
    int bottom;
};

class DICommand_2d4310 {
public:
    virtual ~DICommand_2d4310();
};

template <class Derived, class Base>
class DICommandImpl_2d4310 : public Base {
public:
    TreeRoot* pRefCount;
};

struct DICommand_Draw : DICommandImpl_2d4310<DICommand_Draw, DICommand_2d4310> {
    TreeRoot* pRoot;
    RectLong ClipRect;
    bool HasClipRect;

    DICommand_Draw(const DICommand_Draw& other);
};

// src: PC_PDB_2019 0x1422d4310
DICommand_Draw::DICommand_Draw(const DICommand_Draw& other)
{
    *(const void**)this = DAT_142ee6ad0;
    TreeRoot* ref = other.pRefCount;
    if (ref)
        ((void(__fastcall*)(TreeRoot*))*(void**)(*(uint8_t**)ref + 8))(ref);
    pRefCount = other.pRefCount;
    *(const void**)this = DAT_142ee6dc0;
    pRoot = other.pRoot;
    int left = other.ClipRect.left;
    int bottom = other.ClipRect.bottom;
    int right = other.ClipRect.right;
    int top = other.ClipRect.top;
    ClipRect.left = left;
    ClipRect.top = top;
    ClipRect.right = right;
    ClipRect.bottom = bottom;
    HasClipRect = other.HasClipRect;
}

}
}
}   // namespace f4m_1422d4310
