// src/f4staging/f4blk_142290000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142298620
namespace f4m_142298620 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::SetHeight
// src: PC_PDB_2019 0x142298620
namespace Scaleform {

typedef double Double;

struct RectF
{
    float x1, y1, x2, y2;
};

namespace Render {
namespace Text {

class DocView
{
public:
    const RectF& FUN_14228a840();
    void FUN_14228dd60(const RectF& rect, unsigned ut);
};

}
}

namespace GFx {

extern "C" void* FUN_1421e6400(void* pthis);
extern "C" void  FUN_1423f2a90(void* p);

class TextField
{
public:
    virtual void SetHeight(Double height);

private:
    char                        pad0[208];
    void*                       pDef;
    Render::Text::DocView*      pDocument;
    char                        pad1[20];
    unsigned long               Flags;
};

static inline Double PixelsToTwips(Double pixels)
{
    return pixels * 20.0;
}

void TextField::SetHeight(Double height)
{
    float newHeight = float(PixelsToTwips(height));
    const RectF& src = pDocument->FUN_14228a840();
    RectF viewRect;
    float y1 = src.y1;
    float x2 = src.x2;
    viewRect.x1 = src.x1;
    viewRect.y1 = y1;
    viewRect.x2 = x2;
    viewRect.y2 = newHeight + y1;
    pDocument->FUN_14228dd60(viewRect, 1);
    Flags |= 0x2000;
    FUN_1423f2a90(FUN_1421e6400(this));
}

}
}
}   // namespace f4m_142298620
