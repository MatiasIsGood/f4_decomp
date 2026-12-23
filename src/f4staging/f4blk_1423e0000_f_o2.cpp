// src/f4staging/f4blk_1423e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1423ef150
namespace f4m_1423ef150 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423ef150
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
template <typename T>
struct CachedValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    UPInt GetLength() const;
};
}}}
namespace Scaleform { namespace Render {
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
public:
    class Builder
    {
    };
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
};
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
public:
    virtual void AddDrawCursorInfo(TextLayout::Builder& bld) =0;
    virtual bool IsReadOnly() const = 0;
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    enum ViewNotificationMasks
    {
        ViewNotify_SignificantMask          = 0x100,
        ViewNotify_FormatChange             = 0x1,
        ViewNotify_TextChange               = 0x2,
        ViewNotify_ScrollingParamsChange    = 0x4,
        ViewNotify_SignificantFormatChange  = ViewNotify_SignificantMask | ViewNotify_FormatChange,
        ViewNotify_SignificantTextChange    = ViewNotify_SignificantMask | ViewNotify_TextChange,
    };
    UPInt   GetLength() const { return pDocument->GetLength(); }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
};
}}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class Clipboard : public State
{
};
class TextKeyMap : public State
{
};
}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
class CompositionString : public CompositionStringBase
{
};
class EditorKit : public Render::Text::EditorKitBase
{
protected:
    enum
    {
        Flags_ReadOnly              = 1,
        Flags_Selectable            = 2,
        Flags_UseRichClipboard      = 4,
        Flags_CursorBlink           = 8,
        Flags_CursorTimerBlocked    = 0x10,
        Flags_MouseCaptured         = 0x20,
        Flags_ShiftPressed          = 0x40,
        Flags_OverwriteMode         = 0x80,
        Flags_WideCursor            = 0x100,
        Flags_LastDoubleClick       = 0x200,
        Flags_Focused               = 0x400
    };
    Ptr<DocView>        pDocView;
    Ptr<Clipboard>  pClipboard;
    Ptr<TextKeyMap>     pKeyMap;
    Ptr<CompositionString> pComposStr;
    struct RestrictParams : public NewOverrideBase<StatMV_Text_Mem>
    {
    };
    AutoPtr<RestrictParams> pRestrict;
    UPInt               CursorPos;
    CachedValue<RectF>  CursorRect;
    Double              CursorTimer;
    Double              LastAdvanceTime;
    float               LastHorizCursorPos;
    Render::PointF      LastMousePos;
    UInt32              LastClickTime;
    UInt32              ActiveSelectionBkColor;
    UInt32              ActiveSelectionTextColor;
    UInt32              InactiveSelectionBkColor;
    UInt32              InactiveSelectionTextColor;
    UInt16              Flags;
    virtual void OnDocumentChanged(unsigned notifyMask);
public:
    bool IsSelectable() const{ return (Flags & Flags_Selectable) != 0; }
    void SetCursorPos(UPInt pos, bool selectionAllowed);
    void SetCursorPos(UPInt pos) { SetCursorPos(pos, IsSelectable()); }
};
}}}
namespace Scaleform { namespace GFx { namespace Text {
void EditorKit::OnDocumentChanged(unsigned notifyMask)
{
    if (notifyMask & DocView::ViewNotify_SignificantTextChange)
    {
        if (!IsReadOnly() || IsSelectable())
        {
            SetCursorPos(0);
        }
    }
    else
    {
        if (CursorPos > pDocView->GetLength())
            SetCursorPos(pDocView->GetLength());
    }
}
}}}
}   // namespace f4m_1423ef150

// @f4 0x1423ef1d0
namespace f4m_1423ef1d0 {
// src: Scaleform GFx 4.3.28, GFx/Text/Text_EditorKit.cpp, EditorKit::OnKeyDown
// src: PC_PDB_2019 0x1423ef1d0
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;
typedef unsigned char UByte;

namespace Alg {
template <typename T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; }
template <typename T> inline const T PMax(const T a, const T b) { return (b < a) ? a : b; }
}

class KeyModifiers
{
public:
    UByte States;
};

namespace Render {

template<typename T>
class __declspec(align(16)) Rect
{
public:
    T x1, y1, x2, y2;
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    Rect& operator = (const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
};
typedef Rect<float> RectF;

namespace Text {

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void ReservedE1();
    virtual bool IsReadOnly() const;
    void* pEditorKitBaseData;
};

class StyledText
{
public:
    UPInt GetLength() const;
};

class DocView
{
public:
    enum CommandType
    {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar
    };
    struct DeleteCharCommand
    {
        UPInt   PosAt;
        DeleteCharCommand(UPInt pos):PosAt(pos) {}
    };
    struct DeleteTextCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
        DeleteTextCommand(UPInt startPos, UPInt endPos):
        BeginPos(startPos), EndPos(endPos) {}
    };

    class DocumentListener
    {
    public:
        virtual void ReservedD0();
        virtual void ReservedD1();
        virtual void ReservedD2();
        virtual void ReservedD3();
        virtual void ReservedD4();
        virtual void ReservedD5();
        virtual void ReservedD6();
        virtual unsigned Editor_OnKey(EditorKitBase& , unsigned keyCode);
        virtual wchar_t  Editor_OnCharacter(EditorKitBase& , wchar_t srcChar);
        virtual void     Editor_OnChanged(EditorKitBase& );
    };

    char padV0[0x10];
    StyledText* pDocument;
    char padV1[0x20 - 0x18];
    DocumentListener* pDocumentListener;
    char padV2[0x38 - 0x28];
    UPInt BeginSelection;
    UPInt EndSelection;
    char padV3[0x70 - 0x48];
    unsigned FirstVisibleLine;

    StyledText* GetStyledText() const { return pDocument; }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    UPInt GetBeginSelection() const      { return Alg::PMin(BeginSelection, EndSelection); }
    UPInt GetEndSelection()   const      { return Alg::PMax(BeginSelection, EndSelection); }
    unsigned GetVScrollOffsetValue() const { return FirstVisibleLine; }

    unsigned GetLineIndexOfChar(UPInt charIndex);
    UPInt GetLineOffset(unsigned lineIndex);
    UPInt GetLineLength(unsigned lineIndex, bool* phasNewLine = 0);
    unsigned GetBottomVScroll();
    UPInt GetCursorPosInLine(unsigned lineIndex, float horizPos);
    unsigned GetLinesCount();
    UPInt EditCommand(CommandType cmdId, const void* cmd);
    void SetSelection(UPInt startPos, UPInt endPos, bool noNotification = true);
    void SetDefaultTextAndParaFormat(UPInt pos);
};

class LineBuffer
{
public:
    class Line
    {
    public:
        enum Alignment { Align_Left };
    };
};

} // Text
} // Render

namespace GFx {

class TextKeyMap
{
public:
    enum KeyAction
    {
        KeyAct_None,
        KeyAct_ToggleSelectionMode,
        KeyAct_EnterSelectionMode,
        KeyAct_LeaveSelectionMode,
        KeyAct_Left,
        KeyAct_Right,
        KeyAct_Up,
        KeyAct_Down,
        KeyAct_PageUp,
        KeyAct_PageDown,
        KeyAct_LineHome,
        KeyAct_LineEnd,
        KeyAct_PageHome,
        KeyAct_PageEnd,
        KeyAct_DocHome,
        KeyAct_DocEnd,
        KeyAct_Backspace,
        KeyAct_Delete,
        KeyAct_Return,
        KeyAct_Copy,
        KeyAct_Paste,
        KeyAct_Cut,
        KeyAct_SelectAll
    };
    enum KeyState
    {
        State_Down,
        State_Up
    };
    struct KeyMapEntry
    {
        KeyAction           Action;
        unsigned            KeyCode;
        unsigned            SpecKeysPressed;
        KeyState            mState;
    };
    const KeyMapEntry* Find(unsigned keyCode, const KeyModifiers& specKeys, KeyState state) const;
};

class Clipboard
{
public:
    void ReservedC();
};

namespace Text {

using Render::RectF;
using Render::Text::DocView;
using Render::Text::EditorKitBase;
using Render::Text::LineBuffer;

class EditorKit : public EditorKitBase
{
public:
    enum
    {
        Flags_ReadOnly              = 1,
        Flags_Selectable            = 2,
        Flags_UseRichClipboard      = 4,
        Flags_ShiftPressed          = 0x40
    };

    DocView* pDocView;
    Clipboard* pClipboard;
    TextKeyMap* pKeyMap;
    char padE0[0x40 - 0x28];
    UPInt CursorPos;
    char padE1[0x80 - 0x48];
    float LastHorizCursorPos;
    char padE2[0xa0 - 0x84];
    unsigned short Flags;

    DocView* GetDocument() const { return pDocView; }
    void ClearShiftPressed()   { Flags &= (~Flags_ShiftPressed); }
    void SetShiftPressed()     { Flags |= Flags_ShiftPressed; }
    bool IsShiftPressed() const{ return (Flags & Flags_ShiftPressed) != 0; }
    bool IsSelectable() const{ return (Flags & Flags_Selectable) != 0; }
    bool DoesUseRichClipboard() const{ return (Flags & Flags_UseRichClipboard) != 0; }

    void SetCursorPos(UPInt pos, bool selectionAllowed);
    void SetCursorPos(UPInt pos) { SetCursorPos(pos, IsSelectable()); }
    bool CalcCursorRectOnScreen
        (UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex = 0, unsigned* pglyphIndex = 0, bool avoidComposStr = true,
         LineBuffer::Line::Alignment* plineAlignment = 0);
    void CopyToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);
    void CutToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);
    UPInt PasteFromClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);

    bool OnKeyDown(int keyCode, const KeyModifiers& specKeysState);
};

bool EditorKit::OnKeyDown(int keyCode, const KeyModifiers& specKeysState)
{
    DocView* pdocument = GetDocument();
    UPInt len = pdocument->GetStyledText()->GetLength();
    bool rv = false;
    UPInt newPos = CursorPos;

    if (pdocument->GetDocumentListener())
    {
        keyCode = pdocument->GetDocumentListener()->Editor_OnKey(*this, keyCode);
    }
    bool  needChangeNotify = false, noActions = false, isShiftPressed = IsShiftPressed();
    float lastHorizCursorPos = -1;
    UPInt beginSel = pDocView->GetBeginSelection(),
          endSel   = pDocView->GetEndSelection();

    if (pKeyMap)
    {
        const TextKeyMap::KeyMapEntry* pke = pKeyMap->Find(keyCode, specKeysState, TextKeyMap::State_Down);
        if (!pke)
            noActions = true;
        else
        {
            switch(pke->Action)
            {
            case TextKeyMap::KeyAct_EnterSelectionMode:
                if (IsSelectable())
                {
                    isShiftPressed = true;
                }
                noActions = true;
                break;
            case TextKeyMap::KeyAct_Left:
                {
                    if (newPos == (UPInt)-1)
                        newPos = len;
                    if (newPos > 0)
                        newPos -= 1;
                    if (!IsShiftPressed())
                    {
                        if (beginSel != endSel)
                            newPos = Alg::PMin(beginSel, endSel);
                    }
                    break;
                }
            case TextKeyMap::KeyAct_Right:
                {
                    if (newPos == (UPInt)-1)
                        newPos = len;
                    else if (newPos < len)
                        newPos += 1;
                    if (!IsShiftPressed())
                    {
                        if (beginSel != endSel)
                            newPos = Alg::PMax(beginSel, endSel);
                    }
                    break;
                }
            case TextKeyMap::KeyAct_LineHome:
                {
                    unsigned lineIndex = pDocView->GetLineIndexOfChar(CursorPos);
                    if (lineIndex != ~0u)
                    {
                        newPos = pDocView->GetLineOffset(lineIndex);
                    }
                    break;
                }
            case TextKeyMap::KeyAct_LineEnd:
                {
                    unsigned lineIndex = pDocView->GetLineIndexOfChar(CursorPos);
                    if (lineIndex != ~0u)
                    {
                        bool hasNewLine = false;
                        UPInt len = pDocView->GetLineLength(lineIndex, &hasNewLine);
                        if (hasNewLine)
                            --len;
                        newPos = pDocView->GetLineOffset(lineIndex) + len;
                    }
                }
                break;

            case TextKeyMap::KeyAct_DocHome:
                newPos = 0;
                break;

            case TextKeyMap::KeyAct_DocEnd:
                newPos = len;
                break;

            case TextKeyMap::KeyAct_PageHome:
                {
                    unsigned lineIndex = pDocView->GetVScrollOffsetValue();
                    newPos = pDocView->GetLineOffset(lineIndex);
                    break;
                }
            case TextKeyMap::KeyAct_PageEnd:
                {
                    unsigned lineIndex = pDocView->GetBottomVScroll();
                    bool     hasNewLine = false;
                    UPInt    len = pDocView->GetLineLength(lineIndex, &hasNewLine);
                    if (hasNewLine)
                        --len;
                    newPos = pDocView->GetLineOffset(lineIndex) + len;
                    break;
                }
            case TextKeyMap::KeyAct_PageUp:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (LastHorizCursorPos < 0)
                            lastHorizCursorPos = cursorRect.x1;
                        else
                            lastHorizCursorPos = LastHorizCursorPos;

                        unsigned bottomV = pDocView->GetBottomVScroll();
                        unsigned numLinesOnScreen = bottomV - pDocView->GetVScrollOffsetValue() + 1;
                        unsigned li = lineIndex;
                        if (li < numLinesOnScreen)
                            newPos = 0;
                        else
                        {
                            li -= numLinesOnScreen;
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                        }
                    }
                    break;
                }
            case TextKeyMap::KeyAct_PageDown:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (LastHorizCursorPos < 0)
                            lastHorizCursorPos = cursorRect.x1;
                        else
                            lastHorizCursorPos = LastHorizCursorPos;

                        unsigned bottomV = pDocView->GetBottomVScroll();
                        unsigned numLinesOnScreen = bottomV - pDocView->GetVScrollOffsetValue() + 1;
                        unsigned li = lineIndex + numLinesOnScreen;
                        if (li >= pDocView->GetLinesCount())
                            newPos = len;
                        else
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                    }
                    break;
                }

            case TextKeyMap::KeyAct_Up:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (!IsShiftPressed() && beginSel != endSel)
                    {
                        newPos = Alg::PMin(beginSel, endSel);
                    }
                    else if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (lineIndex > 0)
                        {
                            if (LastHorizCursorPos < 0)
                                lastHorizCursorPos = cursorRect.x1;
                            else
                                lastHorizCursorPos = LastHorizCursorPos;

                            unsigned li = lineIndex - 1;
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                        }
                        else
                            newPos = 0;
                    }
                    break;
                }
            case TextKeyMap::KeyAct_Down:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (!IsShiftPressed() && beginSel != endSel)
                    {
                        newPos = Alg::PMax(beginSel, endSel);
                    }
                    else if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (lineIndex + 1 < pDocView->GetLinesCount())
                        {
                            if (LastHorizCursorPos < 0)
                                lastHorizCursorPos = cursorRect.x1;
                            else
                                lastHorizCursorPos = LastHorizCursorPos;

                            unsigned li = lineIndex + 1;
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                        }
                        else
                            newPos = len;
                    }
                    break;
                }

            case TextKeyMap::KeyAct_Backspace:
                {
                    if (!IsReadOnly())
                    {
                        ClearShiftPressed();
                        if (beginSel == endSel)
                        {
                            DocView::DeleteCharCommand cmd(newPos);
                            newPos -= pDocView->EditCommand(DocView::Cmd_BackspaceChar, &cmd);
                            needChangeNotify = true;
                        }
                        else
                        {
                            DocView::DeleteTextCommand cmd(beginSel, endSel);
                            pDocView->EditCommand(DocView::Cmd_DeleteText, &cmd);
                            newPos = Alg::PMin(beginSel, endSel);
                            needChangeNotify = true;
                        }
                    }
                    break;
                }
            case TextKeyMap::KeyAct_Delete:
                {
                    if (!IsReadOnly())
                    {
                        ClearShiftPressed();
                        if (beginSel == endSel)
                        {
                            if (CursorPos < len)
                            {
                                DocView::DeleteCharCommand cmd(newPos);
                                pDocView->EditCommand(DocView::Cmd_DeleteChar, &cmd);
                                needChangeNotify = true;
                            }
                        }
                        else
                        {
                            DocView::DeleteTextCommand cmd(beginSel, endSel);
                            pDocView->EditCommand(DocView::Cmd_DeleteText, &cmd);
                            newPos = Alg::PMin(beginSel, endSel);
                            needChangeNotify = true;
                        }
                    }
                    break;
                }

            case TextKeyMap::KeyAct_SelectAll:
                {
                    beginSel = 0;
                    endSel   = newPos = len;
                    SetCursorPos(newPos);
                    pDocView->SetSelection(beginSel, endSel);
                    noActions = true;
                }
                break;
            case TextKeyMap::KeyAct_Copy:
            case TextKeyMap::KeyAct_Cut:
                if (pClipboard)
                {
                    if (IsReadOnly() || pke->Action == TextKeyMap::KeyAct_Copy)
                    {
                        ClearShiftPressed();
                        CopyToClipboard(beginSel, endSel, DoesUseRichClipboard());
                        noActions = true;
                    }
                    else
                    {
                        ClearShiftPressed();
                        CutToClipboard(beginSel, endSel, DoesUseRichClipboard());
                        newPos = Alg::PMin(beginSel, endSel);
                        needChangeNotify = true;
                    }
                }
                break;
            case TextKeyMap::KeyAct_Paste:
                {
                    UPInt _newPos = PasteFromClipboard(beginSel, endSel, DoesUseRichClipboard());
                    if (_newPos != (UPInt)-1)
                    {
                        newPos = _newPos;
                        needChangeNotify = true;
                    }
                }
                break;

            default: noActions = true; break;
            }
        }
    }
    else
        noActions = true;

    if (!noActions)
    {
        if (CursorPos != newPos)
        {
            SetCursorPos(newPos);
            LastHorizCursorPos = lastHorizCursorPos;
            rv = true;
        }
        else if ((!IsShiftPressed() && beginSel != endSel))
        {
            SetCursorPos(newPos);
            rv = true;
        }

        if (needChangeNotify)
        {
            if (!rv)
                pDocView->SetDefaultTextAndParaFormat(CursorPos);

            if (pdocument->GetDocumentListener())
            {
                pdocument->GetDocumentListener()->Editor_OnChanged(*this);
            }
        }
    }
    if (isShiftPressed)
        SetShiftPressed();
    return rv;
}

}}}
}   // namespace f4m_1423ef1d0

// @f4 0x1423ef8b0
namespace f4m_1423ef8b0 {
// What a lookup finds; its kind comes first.
struct LookupResult {
    uint32_t kind;
};

struct Scope;
LookupResult* FUN_1422f7920(Scope* scope, void* name, void* context, uint32_t searchParents) throw();

struct Member {
    bool IsChecked() const throw() { return (flags >> 1) & 1; }
    bool IsPending() const throw() { return (flags >> 6) & 1; }

    bool FUN_1423ef8b0(void* name, void* context) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Scope* scope;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint16_t flags;
};

// When the name resolves to something of kind 3 in the scope, a checked member stops being pending.
bool Member::FUN_1423ef8b0(void* name, void* context) throw()
{
    if (scope) {
        LookupResult* result = FUN_1422f7920(scope, name, context, 1);
        if (result && result->kind == 3) {
            if (IsChecked() && IsPending()) {
                flags &= ~0x40;
            }
        }
    }
    return true;
}
}   // namespace f4m_1423ef8b0

// @f4 0x1423ef910
namespace f4m_1423ef910 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x80];
	unsigned int u98;
	unsigned int u9c;
	unsigned short ua0;
};

void FUN_14228da60(unsigned __int64, unsigned int);
void FUN_14228d990(unsigned __int64, unsigned int);

void FUN_1423ef910(Object* apThis)
{
	FUN_14228da60(apThis->u10, apThis->u9c);
	FUN_14228d990(apThis->u10, apThis->u98);
	apThis->ua0 = apThis->ua0 & 0xfb9f;
}
}   // namespace f4m_1423ef910

// @f4 0x1423ef950
namespace f4m_1423ef950 {
struct Rect { float x1, y1, x2, y2; };
struct Point { float x, y; };

extern const Rect &FUN_14228a840(void *self);
extern unsigned __int64 FUN_142122970();
extern unsigned __int64 FUN_142288e30(void *self, float x, float y);
extern void FUN_1423f0b30(void *self, unsigned __int64 pos, bool selectionAllowed);
extern void FUN_14228d860(void *self, unsigned __int64 startPos, unsigned __int64 endPos, bool highlightSelection);
extern unsigned __int64 FUN_14227c8a0(void *self);
extern int FUN_14212f5a0(wchar_t charCode);
extern int FUN_1423e5300(wchar_t charCode);

extern const unsigned short DAT_142eb5e00[];
extern const unsigned short DAT_142eb4d00[];

struct ParagraphPtrWrapper;
struct ParagraphArray {
  ParagraphPtrWrapper **Data;
  __int64 Size;
};
struct ParagraphIterator {
  ParagraphArray *pArray;
  __int64 CurIndex;
};
struct Paragraph {
  wchar_t *pText;
  char pad[0x30];
  unsigned __int64 StartIndex;
};
struct StyledText;
struct DocView {
  char pad[0x10];
  StyledText *pText;
};

extern void *FUN_14227ca50(void *self, ParagraphIterator *ret, unsigned __int64 index, unsigned __int64 *pindexInParagraph);

static __forceinline int TableTest(const unsigned short *t, wchar_t c)
{
  unsigned v = t[c >> 8];
  if (v == 0)
    return false;
  if (v == 1)
    return true;
  return (t[v + ((c >> 4) & 0xF)] & (1 << (c & 0xF))) != 0;
}

namespace Scaleform { namespace GFx { namespace Text {
struct EditorKit {
  void *vtbl;
  char pad[8];
  DocView *pDocView;
  char pad2[0x4C - 0x18];
  int SelectPos;
  char pad3[0x84 - 0x50];
  Point LastMousePos;
  unsigned LastClickTime;
  char pad4[0xA0 - 0x8C - 4 + 0];
  unsigned short Flags;

  void OnMouseDown(float x, float y, int buttons);
};


}}}
// src: PC_PDB_2019 0x1423ef950
void Scaleform::GFx::Text::EditorKit::OnMouseDown(float x, float y, int buttons)
{
  if (!(buttons & 1))
    return;
  const Rect &viewRect = FUN_14228a840(pDocView);
  x = floorf(x - viewRect.x1);
  y = floorf(y - viewRect.y1);
  unsigned curTime = (unsigned)(FUN_142122970() / 1000);
  bool doubleClick = false, tripleClick = false;
  if (LastMousePos.x == x && LastMousePos.y == y && curTime <= LastClickTime + 300) {
    bool was = (bool)((Flags >> 9) & 1);
    if (was)
      tripleClick = true;
    else
      doubleClick = true;
    Flags |= 0x200;
  } else {
    Flags &= 0xFDFF;
  }
  LastMousePos.x = x;
  LastMousePos.y = y;
  LastClickTime = curTime;
  unsigned __int64 pos = FUN_142288e30(pDocView, x, y);
  if (pos == (unsigned __int64)-1)
    return;
  FUN_1423f0b30(this, pos, ((Flags >> 1) & 1));
  if (!(bool)((Flags >> 1) & 1) || (bool)((Flags >> 5) & 1))
    return;
  Flags |= 0x20;
  if (!doubleClick && !tripleClick) {
    if (!(bool)((Flags >> 6) & 1))
      FUN_14228d860(pDocView, pos, pos, true);
    return;
  }
  unsigned __int64 indexInPara;
  ParagraphIterator it;
  FUN_14227ca50(pDocView->pText, &it, pos, &indexInPara);
  if (!it.pArray || it.CurIndex < 0 || it.CurIndex >= (int)it.pArray->Size)
    return;
  Paragraph *para = (Paragraph *)it.pArray->Data[it.CurIndex];
  unsigned __int64 len = FUN_14227c8a0(para);
  unsigned __int64 end = indexInPara, start = indexInPara;
  if (doubleClick) {
    const wchar_t *text = para->pText;
    while (start > 0) {
      wchar_t c = text[start - 1];
      if (FUN_14212f5a0(c) || !FUN_1423e5300(c))
        break;
      --start;
    }
    while (end < len) {
      wchar_t c = text[end];
      if (TableTest(DAT_142eb5e00, c) || !TableTest(DAT_142eb4d00, c))
        break;
      ++end;
    }
  } else {
    start = 0;
    end = len;
  }
  unsigned __int64 base = para->StartIndex;
  FUN_1423f0b30(this, end + base, ((Flags >> 1) & 1));
  FUN_14228d860(pDocView, base + start, end + base, true);
}
}   // namespace f4m_1423ef950

// @f4 0x1423efcd0
namespace f4m_1423efcd0 {
struct GridMap {
    char pad[0x38];
    void* handle;
};

struct GridView {
    char pad0[0x10];
    GridMap* map;
    char pad1[0x84 - 0x18];
    float cellX;
    float cellY;
    char pad2[0xa0 - 0x8c];
    volatile unsigned char bits;
    bool Test(int n) const { unsigned char t = (unsigned char)(bits >> n); return (t & 1) != 0; }
};

float* FUN_14228a840(GridMap* m);
long long FUN_142288e30(GridMap* m, float x, float y);
void FUN_1423f0b30(GridView* v, long long id, bool b);
void FUN_14228d860(GridMap* m, void* h, long long id, bool b);

void FUN_1423efcd0(GridView* v, float x, float y)
{
    if (v->Test(5)) {
        float* origin = FUN_14228a840(v->map);
        float cx = floorf(x - origin[0]);
        float cy = floorf(y - origin[1]);
        v->cellY = cy;
        v->cellX = cx;
        long long id = FUN_142288e30(v->map, v->cellX, v->cellY);
        if (id != -1) {
            FUN_1423f0b30(v, id, v->Test(1));
            if (v->Test(1))
                FUN_14228d860(v->map, v->map->handle, id, true);
        }
    }
}
}   // namespace f4m_1423efcd0

// @f4 0x1423efda0
namespace f4m_1423efda0 {
struct TargetStruct
{
    uint8_t unk00[0xa0];
    uint16_t field_a0;
};

extern "C" void FUN_1423efda0(TargetStruct* self, void* arg1, void* arg2, uint8_t arg3)
{
    if (arg3 & 0x01)
    {
        return;
    }

    self->field_a0 &= 0xffdf;
}
}   // namespace f4m_1423efda0

// @f4 0x1423efdc0
namespace f4m_1423efdc0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x78];
	unsigned int u90;
	unsigned int u94;
	char pad98[0x8];
	unsigned short ua0;
};

void FUN_14228da60(unsigned __int64, unsigned int);
void FUN_14228d990(unsigned __int64, unsigned int);

void FUN_1423efdc0(Object* apThis)
{
	FUN_14228da60(apThis->u10, apThis->u94);
	FUN_14228d990(apThis->u10, apThis->u90);
	apThis->ua0 = apThis->ua0 | 0x400;
}
}   // namespace f4m_1423efdc0
