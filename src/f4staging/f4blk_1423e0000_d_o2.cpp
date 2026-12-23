// src/f4staging/f4blk_1423e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>

// @f4 0x1423ed030
namespace f4m_1423ed030 {
extern "C" void* DAT_146577eb0;

struct Cls_1423ed030 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct RefCount_1423ed030 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1423ed030* FUN_1423ed030(Cls_1423ed030* self, uint32_t flags)
{
    RefCount_1423ed030* ref = reinterpret_cast<RefCount_1423ed030*>(self->unk18 & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        void** vt = *reinterpret_cast<void***>(DAT_146577eb0);
        reinterpret_cast<void(*)(void*, void*)>(vt[0xC])(DAT_146577eb0, ref);
    }
    void** vt2 = *reinterpret_cast<void***>(DAT_146577eb0);
    reinterpret_cast<void(*)(void*, void*)>(vt2[0xC])(DAT_146577eb0, self->vtable);
    if (flags & 1) {
        void** vt3 = *reinterpret_cast<void***>(DAT_146577eb0);
        reinterpret_cast<void(*)(void*, void*)>(vt3[0xC])(DAT_146577eb0, self);
    }
    return self;
}
}   // namespace f4m_1423ed030

// @f4 0x1423ed3c0
namespace f4m_1423ed3c0 {
// src: PC_PDB_2019 0x1423ed3c0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Rect;
        template <class T> class Point;

        // src: PDB 1.10.155 (members)
        template <>
        class Rect<float>
        {
        public:
            float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (members)
        template <>
        class Point<float>
        {
        public:
            float x;
            float y;
        };

        namespace TextLayout
        {
            class Builder;
        }

        namespace Text
        {
            class EditorKitBase;

            // src: PDB 1.10.155 (member)
            class LineBufferGeometry
            {
            public:
                unsigned int FirstVisibleLinePos;
            };

            // src: PDB 1.10.155 (members, GetFirstVisibleLineIndex)
            class LineBuffer
            {
            public:
                unsigned int GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }

                uint8_t unknown000[0x20];
                LineBufferGeometry Geom;
            };

            // src: PDB 1.10.155 (members, accessors, listener slots)
            class DocView
            {
            public:
                struct LineFormatDesc;

                class DocumentListener
                {
                public:
                    virtual ~DocumentListener();
                    virtual bool View_OnLineFormat(DocView& view, LineFormatDesc& desc);
                    virtual bool View_PrepareBidiText(DocView& view, const wchar_t* text, unsigned __int64 length,
                                                      wchar_t* result, unsigned int* indices, bool* flags);
                    virtual void View_OnHScroll(DocView& view, unsigned int value);
                    virtual void View_OnVScroll(DocView& view, unsigned int value);
                    virtual void View_OnMaxScrollChanged(DocView& view);
                    virtual void View_OnChanged(DocView& view);
                    virtual unsigned int Editor_OnKey(EditorKitBase& editor, unsigned int keyCode);
                    virtual wchar_t Editor_OnCharacter(EditorKitBase& editor, wchar_t ch);
                    virtual void Editor_OnChanged(EditorKitBase& editor);
                    virtual void Editor_OnCursorMoved(EditorKitBase& editor);
                    virtual void Editor_OnCursorBlink(EditorKitBase& editor, bool cursorState);
                };

                DocumentListener* GetDocumentListener() const { return pDocumentListener; }
                unsigned int GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
                const Rect<float>& GetViewRect();
                unsigned __int64 GetCursorPosInLine(unsigned int lineIndex, float x);
                unsigned int GetBottomVScroll();
                unsigned int GetLinesCount();

                uint8_t unknown000[0x20];
                Ptr<DocumentListener> pDocumentListener;
                uint8_t unknown028[0x28];
                LineBuffer mLineBuffer;
            };

            // src: PDB 1.10.155 (slots)
            class EditorKitBase
            {
            public:
                virtual ~EditorKitBase();
                virtual void AddDrawCursorInfo(TextLayout::Builder& builder) = 0;
                virtual bool IsReadOnly() const = 0;

                uint8_t unknown008[0x8];
            };
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base, members, flag helpers, SetCursorPos)
            class EditorKit : public Render::Text::EditorKitBase
            {
            public:
                virtual void AddDrawCursorInfo(Render::TextLayout::Builder& builder);
                virtual bool IsReadOnly() const;

                void Advance(double timer);

                bool HasCursor() const { return !IsReadOnly(); }
                bool IsSelectable() const { return (Flags & 0x2) != 0; }
                void SetCursorBlink() { Flags |= 0x8; }
                void ClearCursorBlink() { Flags &= ~0x8; }
                bool IsCursorBlink() const { return (Flags & 0x8) != 0; }
                void ClearCursorTimerBlocked() { Flags &= ~0x10; }
                bool IsCursorTimerBlocked() const { return (Flags & 0x10) != 0; }
                bool IsMouseCaptured() const { return (Flags & 0x20) != 0; }

                void SetCursorPos(unsigned __int64 pos, bool selectionAllowed);
                void SetCursorPos(unsigned __int64 pos) { SetCursorPos(pos, IsSelectable()); }

                Ptr<Render::Text::DocView> pDocView;
                uint8_t unknown018[0x28];
                unsigned __int64 CursorPos;
                uint8_t unknown048[0x28];
                double CursorTimer;
                double LastAdvanceTime;
                float LastHorizCursorPos;
                Render::Point<float> LastMousePos;
                uint8_t unknown08c[0x14];
                unsigned short Flags;
            };

            void EditorKit::Advance(double timer)
            {
                double delta = timer - LastAdvanceTime;
                LastAdvanceTime = timer;

                if (HasCursor())
                {
                    if (CursorTimer + delta > 0.5)
                    {
                        if (!IsCursorTimerBlocked())
                        {
                            if (IsCursorBlink())
                            {
                                ClearCursorBlink();
                            }
                            else
                            {
                                SetCursorBlink();
                            }
                            if (pDocView->GetDocumentListener())
                            {
                                pDocView->GetDocumentListener()->Editor_OnCursorBlink(*this, IsCursorBlink());
                            }
                        }
                        CursorTimer = 0.0;
                        ClearCursorTimerBlocked();
                    }
                    else
                    {
                        CursorTimer += delta;
                    }
                }

                if (IsMouseCaptured())
                {
                    if (LastMousePos.y <= pDocView->GetViewRect().y1)
                    {
                        unsigned int line = pDocView->GetVScrollOffsetValue();
                        if (line > 0)
                        {
                            unsigned __int64 pos = pDocView->GetCursorPosInLine(line - 1, LastMousePos.y);
                            if (pos != CursorPos)
                            {
                                SetCursorPos(pos);
                            }
                        }
                    }
                    else if (LastMousePos.y >= pDocView->GetViewRect().y2)
                    {
                        unsigned int line = pDocView->GetBottomVScroll() + 1;
                        if (line < pDocView->GetLinesCount())
                        {
                            unsigned __int64 pos = pDocView->GetCursorPosInLine(line, LastMousePos.y);
                            if (pos != CursorPos)
                            {
                                SetCursorPos(pos);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ed3c0

// @f4 0x1423ed570
namespace f4m_1423ed570 {
void FUN_1423ed5a0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_1423ed570(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1423ed5a0(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, 0, 0);
}
}   // namespace f4m_1423ed570

// @f4 0x1423ed890
namespace f4m_1423ed890 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, EditorKit::CalcCursorRectOnScreen;
//      Src/Render/Text/Text_LineBuffer.h (BufferToView), Src/Render/Render_Types2D.h (Rect, Point)
// src: PC_PDB_2019 0x1423ed890
typedef unsigned __int64 UPInt;

namespace Scaleform {

template<class C> class Ptr
{
protected:
    C* pObject;
public:
    inline C* operator -> () const { return pObject; }
};

namespace Render {

template<class T>
class Point
{
public:
    T x, y;
    inline Point() {}
    inline Point(T x1, T y1) { x = x1; y = y1; }
    inline Point(const Point<T> &pt) { x = pt.x; y = pt.y; }
    inline Point<T>& Offset(const Point<T> &pt)  { return Offset(pt.x, pt.y); }
    inline Point<T>& Offset(T x2, T y2)          { x+=x2; y+=y2; return *this; }
};
typedef Point<float> PointF;

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<>
class __declspec(align(16)) RectData<float>
{
public:
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Point<T> BottomRight() const   { return Point<T>(x2, y2); }
    inline void SetTopLeft(const Point<T> &pt)        { x1 = pt.x; y1 = pt.y; }
    inline void SetBottomRight(const Point<T> &pt)    { x2 = pt.x; y2 = pt.y; }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
};
typedef Rect<float> RectF;

namespace Text {

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
};

class LineBuffer
{
public:
    struct Line
    {
        enum Alignment { Align_Left };
    };
    char                pad0[24];
    LineBufferGeometry  Geom;

    unsigned GetVScrollOffsetInFixp() const;
    unsigned GetHScrollOffset() const { return Geom.HScrollOffset; }

    template <class Pnt, class Rect>
    Pnt BufferToView(const Rect& viewRect, const Pnt& p) const
    {
        Pnt dp(p);
        dp.x += Geom.VisibleRect.x1 - viewRect.x1;
        dp.y += Geom.VisibleRect.y1 - viewRect.y1;
        return dp;
    }
};

class DocView
{
public:
    const RectF& GetViewRect();
    LineBuffer& GetLineBuffer() { return mLineBuffer; }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
private:
    char pad[8];
};

}}

namespace GFx { namespace Text {

class EditorKit : public Render::Text::EditorKitBase
{
public:
    bool CalcCursorRectInLineBuffer(UPInt charIndex, Render::RectF* pcursorRect, unsigned* plineIndex,
                                    unsigned* pglyphIndex, bool avoidComposStr,
                                    Render::Text::LineBuffer::Line::Alignment* plineAlignment);
    bool CalcCursorRectOnScreen(UPInt charIndex, Render::RectF* pcursorRect, unsigned* plineIndex,
                                unsigned* pglyphIndex, bool avoidComposStr,
                                Render::Text::LineBuffer::Line::Alignment* plineAlignment);
private:
    Ptr<Render::Text::DocView> pDocView;
};

bool EditorKit::CalcCursorRectOnScreen
(UPInt charIndex, Render::RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex, bool avoidComposStr,
 Render::Text::LineBuffer::Line::Alignment* plineAlignment)
{
    bool rv = CalcCursorRectInLineBuffer(charIndex, pcursorRect, plineIndex, pglyphIndex, avoidComposStr, plineAlignment);
    if (rv)
    {
        pcursorRect->Offset(Render::PointF(-float(pDocView->GetLineBuffer().GetHScrollOffset()),
            -float(pDocView->GetLineBuffer().GetVScrollOffsetInFixp())));
        const Render::RectF& rect = pDocView->GetViewRect();
        pcursorRect->SetTopLeft(pDocView->GetLineBuffer().BufferToView(rect, pcursorRect->TopLeft()));
        pcursorRect->SetBottomRight(pDocView->GetLineBuffer().BufferToView(rect, pcursorRect->BottomRight()));
        pcursorRect->Offset(Render::PointF(rect.x1, rect.y1));
    }
    return rv;
}

}}}
}   // namespace f4m_1423ed890

// @f4 0x1423eda20
namespace f4m_1423eda20 {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
private:
    int RefCount;
};

template<class T> class Ptr {
    T* pObject;
};
template<class T> class AutoPtr {
public:
    T* pObject;
    bool Owner;
};
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
};
template<class T> class RangeData {
    ptrdiff_t Index;
    size_t Length;
    T Data;
};

template<class T, class Array> class RangeDataArray {
    Array Ranges;
    size_t FindRangeIndex(ptrdiff_t index) const;
public:
    class Iterator {
        RangeDataArray* pArray;
        ptrdiff_t Index;
    public:
        Iterator() : pArray(0), Index(-1) {}
        Iterator(RangeDataArray* array, ptrdiff_t index) : pArray(array), Index(0) {
            if (index < 0)
                Index = 0;
            else if (size_t(index) >= array->Ranges.Size)
                Index = array->Ranges.Size - 1;
            else
                Index = index;
        }
        bool IsFinished() const { return Index < 0 || size_t(Index) >= pArray->Ranges.Size; }
    };
    Iterator GetIteratorAt(ptrdiff_t index) {
        size_t range = FindRangeIndex(index);
        if (range == size_t(-1))
            return Iterator();
        return Iterator(this, range);
    }
};

class String;
namespace Render { namespace Text { class DocView; }}
namespace GFx {
class Clipboard;
class TextKeyMap;
namespace Text {
class CompositionString;
class EditorKit : public RefCountImplCore {
    struct RestrictParams {
        RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> > Ranges;
    };
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    Ptr<CompositionString> pCompositionString;
    AutoPtr<RestrictParams> pRestrict;
public:
    bool CheckRestrict(wchar_t character) const;
};

// src: PC_PDB_2019 0x1423eda20
bool EditorKit::CheckRestrict(wchar_t character) const
{
    if (pRestrict.pObject)
        return !pRestrict.pObject->Ranges.GetIteratorAt(character).IsFinished();
    return true;
}
}}}
}   // namespace f4m_1423eda20

// @f4 0x1423edac0
namespace f4m_1423edac0 {
namespace Scaleform { namespace Render { namespace Text {

struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
};

class Highlighter
{
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
};

class DocView
{
public:
    Highlighter* CreateHighlighterManager();
    void UpdateHighlight(const HighlightDesc& desc);
};

}}}

namespace Scaleform { namespace GFx { namespace Text {

class EditorKit
{
public:
    Render::Text::DocView* GetDocument() const { return pDocView; }

    char pad00[0x10];
    Render::Text::DocView* pDocView;    // 0x10
};

class CompositionString
{
public:
    void ClearHighlighting();
    EditorKit* GetEditorKit() const { return pEditorKit; }

    char pad00[0x18];
    EditorKit* pEditorKit;              // 0x18
    char pad20[0x78 - 0x20];
    bool HasHighlightingFlag;           // 0x78
    char pad79[0xd0 - 0x79];
    unsigned int HighlightIds[10];      // 0xd0
    unsigned char HighlightIdsUsed;     // 0xf8
};

// src: PC_PDB_2019 0x1423edac0
void CompositionString::ClearHighlighting()
{
    HasHighlightingFlag = false;
    Render::Text::Highlighter* phighlighter = GetEditorKit()->GetDocument()->CreateHighlighterManager();
    for (size_t i = 0; i < HighlightIdsUsed; ++i)
    {
        Render::Text::HighlightDesc* pdesc = phighlighter->GetHighlighterPtr(HighlightIds[i]);
        pdesc->StartPos = 0;
        pdesc->Length = 0;
        GetEditorKit()->GetDocument()->UpdateHighlight(*pdesc);
    }
    HighlightIdsUsed = 0;
}

}}}
}   // namespace f4m_1423edac0

// @f4 0x1423edf10
namespace f4m_1423edf10 {
class DispatchInterface1423edf10_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423edf10_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423edf10_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_1423edf10(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value101 == 0)) {
        const uint8_t value221 = *reinterpret_cast<const uint8_t*>(arg1 + 0x38);
        if (!(value221 == 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value101 + 0x18);
            const uint32_t atomicValue401 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value321 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue401 != 0)) {
                const uint64_t value461 = DAT_146577eb0;
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value461);
                reinterpret_cast<DispatchInterface1423edf10_38*>(value461)->Invoke((value321 & 0xfffffffffffffffcULL));
            }
            const uint64_t value591 = DAT_146577eb0;
            const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value101);
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface1423edf10_48*>(value591)->Invoke(value661);
            const uint64_t value751 = DAT_146577eb0;
            const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value751);
            reinterpret_cast<DispatchInterface1423edf10_58*>(value751)->Invoke(value101);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
}
}   // namespace f4m_1423edf10

// @f4 0x1423edfb0
namespace f4m_1423edfb0 {
extern "C" void* FUN_1423e8010(void* self, uint32_t id);
extern "C" void FUN_14228e4f0(void* self, void* ptr);

struct Cls_1423edfb0 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x88];
    uint16_t flagsA0;
};

extern "C" void FUN_1423edfb0(Cls_1423edfb0* self)
{
    self->flagsA0 &= 0xFEFF;
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->ptr10) + 0x28);
    if (p == nullptr) {
        return;
    }
    void* r = FUN_1423e8010(p, 0x7FFFFFFE);
    if (r == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 8) == nullptr) {
        return;
    }
    *reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 8) = nullptr;
    FUN_14228e4f0(self->ptr10, r);
}
}   // namespace f4m_1423edfb0
