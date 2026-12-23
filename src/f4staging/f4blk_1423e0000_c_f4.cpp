// src/f4staging/f4blk_1423e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423ec540
namespace f4m_1423ec540 {
extern char DAT_142f0f800[];
void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);

namespace Scaleform {

class RefCountImplCore {
protected:
    volatile int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
    RefCountImpl() { *reinterpret_cast<void**>(this) = DAT_142f0f800; }
    void AddRef() { FUN_14210ebf0(this); }
    void Release() { FUN_14210ec90(this); }
};

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    Ptr<C>& operator=(C* p) {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
};

template <class C>
class AutoPtr {
public:
    C* pObject;
    bool Owner;
    AutoPtr(C* p = 0, bool owner = true) : pObject(p), Owner(owner) {}
};

namespace Render {

template <class T>
class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};

template <class T>
class Point {
public:
    T x, y;
    Point() {}
};

template <class T>
class Rect {
public:
    T x1, y1, x2, y2;
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    void SetRect(T l, T t, const Size<T>& sz) { x1 = l; y1 = t; x2 = l + sz.Width; y2 = t + sz.Height; }
};

class Color {
public:
    unsigned int Raw;
    Color() {}
    Color(unsigned int c) : Raw(c) {}
    Color& operator=(unsigned int c) { Raw = c; return *this; }
};

namespace Text {

template <class T>
class __declspec(align(16)) CachedValue {
public:
    T Value;
    unsigned short FormatCounter;
    CachedValue() : FormatCounter(0) {}
};

class __declspec(novtable) EditorKitBase : public RefCountImpl {
};

class DocView : public RefCountImpl {
public:
    char pad[0xd8 - 0x10];
    Ptr<EditorKitBase> pEditorKit;
    void SetEditorKit(EditorKitBase* p) { pEditorKit = p; }
};

} // namespace Text
} // namespace Render

namespace GFx {
class Clipboard : public RefCountImpl {};
class TextKeyMap : public RefCountImpl {};
namespace Text {
class CompositionString : public RefCountImpl {};

class __declspec(novtable) EditorKit : public Scaleform::Render::Text::EditorKitBase {
public:
    struct RestrictParams;
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    Ptr<CompositionString> pComposStr;
    AutoPtr<RestrictParams> pRestrict;
    unsigned __int64 CursorPos;
    Render::Color CursorColor;
    int SelectPos;
    Render::Text::CachedValue<Render::Rect<float> > CursorRect;
    double CursorTimer;
    double LastAdvanceTime;
    float LastHorizCursorPos;
    Render::Point<float> LastMousePos;
    unsigned long LastClickTime;
    unsigned long ActiveSelectionBkColor;
    unsigned long ActiveSelectionTextColor;
    unsigned long InactiveSelectionBkColor;
    unsigned long InactiveSelectionTextColor;
    unsigned short Flags;

    EditorKit(Render::Text::DocView* pdocview);
};

// src: PC_PDB_2019 0x1423ec540
EditorKit::EditorKit(Render::Text::DocView* pdocview)
    : pDocView(pdocview)
{
    Flags = 0;
    CursorTimer = 0;
    CursorPos = 0;
    CursorColor = 0xFF000000;
    LastAdvanceTime = 0;
    LastHorizCursorPos = -1;
    LastClickTime = 0;
    CursorRect.Value.SetRect(0, 0, Render::Size<float>(0, 0));
    ActiveSelectionBkColor = 0xFF000000;
    ActiveSelectionTextColor = 0xFFFFFFFF;
    InactiveSelectionBkColor = 0xFF808080;
    InactiveSelectionTextColor = 0xFFFFFFFF;
    pdocview->SetEditorKit(this);
}
} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423ec540
