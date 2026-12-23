// src/f4staging/f4blk_142290000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142293470
namespace f4m_142293470 {
namespace Scaleform {
namespace Render {

template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect& rc) { SetRect(rc); }

    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

typedef Rect<float> RectF;

namespace Text {

class EditorKit;

class DocView
{
public:
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKit* GetEditorKit() const { return pEditorKit; }
    int GetHScrollOffset();
    int GetVScrollOffset();

    unsigned char reserved[0xd8];
    EditorKit* pEditorKit;
};

} // namespace Text
} // namespace Render

bool FUN_1423ed890(void* editorKit, unsigned __int64 charIndex,
                   Scaleform::Render::RectF* pcursorRect,
                   unsigned int* plineIndex, unsigned int* pglyphIndex,
                   bool avoidComposStr, void* plineAlignment);
unsigned int FUN_142289840(void* docView);
unsigned int FUN_14228a800(void* docView);

namespace GFx {

class TextField
{
public:
    Scaleform::Render::RectF GetCursorBounds(unsigned __int64 cursorPos,
                                             float* phscroll, float* pvscroll);

    unsigned char reserved[0xe0];
    Scaleform::Render::Text::DocView* pDocument;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142293470
Scaleform::Render::RectF Scaleform::GFx::TextField::GetCursorBounds(
    unsigned __int64 cursorPos, float* phscroll, float* pvscroll)
{
    if (pDocument->HasEditorKit())
    {
        Scaleform::Render::Text::EditorKit* peditor = pDocument->GetEditorKit();
        Scaleform::Render::RectF newCursorRect;
        if (FUN_1423ed890(peditor, cursorPos, &newCursorRect, 0, 0, false, 0))
        {
            if (phscroll)
                *phscroll = float(FUN_142289840(pDocument));
            if (pvscroll)
                *pvscroll = float(FUN_14228a800(pDocument));
            return newCursorRect;
        }
    }
    if (phscroll)
        *phscroll = 0;
    if (pvscroll)
        *pvscroll = 0;
    return Scaleform::Render::RectF();
}
}   // namespace f4m_142293470
