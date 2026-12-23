// src/f4staging/f4blk_142280000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14228f8b0
namespace f4m_14228f8b0 {
extern void* DAT_142ee02d0;
void FUN_14210ec90(void* pObj);

namespace Scaleform {

class RefCountVImpl {
public:
    virtual void v0();
    virtual uint32_t GetCaps() const;

    int32_t RefCount;
};

class Translator : public RefCountVImpl {
public:
    uint64_t unk10;
    uint32_t wwMode;

    bool IsBidirectional() const {
        return (static_cast<uint8_t>(GetCaps() >> 2) & 1) != 0;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject) {
            FUN_14210ec90(pObject);
        }
    }

    T*& GetRawRef() { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

class StateBag {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Translator* GetStateAddRef(int32_t stateType) const;
};

class MovieStateHolder {
public:
    uint64_t unk00;
    uint64_t unk08;
    StateBag stateBag;
};

class MovieImpl {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieStateHolder* pStateHolder;
};

namespace Render {
namespace Text {
class DocView {
public:
    class DocumentListener {
    public:
        void* vftable;
        int32_t RefCount;
        uint32_t pad0C;
        uint8_t HandlersMask;

        DocumentListener(uint8_t mask) : RefCount(1), HandlersMask(mask) {}
    };
};
}
}

namespace GFx {

class TextField {
public:
    MovieImpl* pMovieImpl;
    uint64_t unk08[33];

    class TextDocumentListener : public Render::Text::DocView::DocumentListener {
    public:
        TextDocumentListener();

        TextField* GetTextField() {
            return reinterpret_cast<TextField*>(reinterpret_cast<char*>(this) - 0x110);
        }
    };

    TextDocumentListener DocumentListener;
};

// src: PC_PDB_2019 0x14228f8b0
TextField::TextDocumentListener::TextDocumentListener()
    : Render::Text::DocView::DocumentListener(0x0e) {
    vftable = &DAT_142ee02d0;
    Ptr<Translator> pTranslator;
    pTranslator.GetRawRef() = GetTextField()->pMovieImpl->pStateHolder->stateBag.GetStateAddRef(1);
    if (pTranslator) {
        if (pTranslator->wwMode != 0) {
            HandlersMask |= 0x01;
        }
        if (pTranslator->IsBidirectional()) {
            HandlersMask |= 0x10;
        }
    }
}

}
}
}   // namespace f4m_14228f8b0

// @f4 0x14228f930
namespace f4m_14228f930 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::TextField
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.h, Src/GFx/GFx_TextFieldDef.h, Src/Render/Text/Text_DocView.h (layouts)
// src: PC_PDB_2019 0x14228f930 (Scaleform::GFx::TextField::TextField, GFx_TextField.obj)
// Local type stand-ins (Q5): only the members and virtual slots this constructor touches; the rest is padding.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;
typedef unsigned char    UInt8;
typedef unsigned short   UInt16;
typedef unsigned int     UInt32;

struct AllocInfo;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h, MemoryHeap (virtual slots 0-9 precede Alloc)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void  CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void  DestroyArena(UPInt arena) = 0;
    virtual bool  ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void  SetLimitHandler(void* handler) = 0;
    virtual void  SetLimit(UPInt newLimit) = 0;
    virtual void  AddRef() = 0;
    virtual void  Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h
class RefCountImplCore
{
protected:
    int RefCount;
public:
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz, MemoryHeap* heap) { return heap->Alloc(sz); }
    void  operator delete(void* p, MemoryHeap* heap);
};

template<class C, int Stat> class RefCountBase            : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template<class C, int Stat> class RefCountBaseNTS         : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> {};
template<class C, int Stat> class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> {};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h, Ptr
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* operator->() const { return pObject; }
    operator C*() const   { return pObject; }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_AutoPtr.h, AutoPtr
template<class T>
class AutoPtr
{
public:
    AutoPtr(T* p = 0) : pObject(p), Owner(true) {}
private:
    T*   pObject;
    bool Owner;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h, StringLH
class StringLH
{
    void* pData;
public:
    StringLH();
};

class Log;

namespace Render {

template<class T> class RectData;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {};
typedef Rect<float> RectF;

// src: Scaleform GFx 4.3.28, Src/Render/Render_Color.h, Color (union verbatim)
class Color
{
public:
    struct Rgb32
    {
        UByte Blue;
        UByte Green;
        UByte Red;
        UByte Alpha;
    };
    union
    {
        Rgb32  Channels;
        UInt32 Raw;
    };
    Color(UByte red, UByte green, UByte blue, UByte a8 = 0) { SetRGBA(red, green, blue, a8); }
    UInt32 ToColor32() const { return Raw; }
    void SetRGBA(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red   = r;
        Channels.Green = g;
        Channels.Blue  = b;
        Channels.Alpha = a;
    }
};

class TreeNode {};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

class FilterSet : public RefCountBase<FilterSet, 1> {};

namespace Text {

class Allocator : public RefCountBaseNTS<Allocator, 1> {};
class FontManagerBase : public RefCountBase<FontManagerBase, 1> {};

// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.h, StyledText
class StyledText : public RefCountBaseNTS<StyledText, 1>
{
protected:
    void* StyledTextData[6];      // pTextAllocator, Paragraphs, default formats
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte RTFlags;
public:
    void SetNewLine0D() { RTFlags |= RTFlags_NewLine0D; }
};

class EditorKitBase : public RefCountBase<EditorKitBase, 1>
{
public:
    virtual void AddDrawCursorInfo(void* bld) = 0;
    virtual bool IsReadOnly() const = 0;
};

// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.h, DocView
class DocView : public RefCountBase<DocView, 1>
{
public:
    class DocumentListener : public RefCountBaseNTS<DocumentListener, 1> {};
    class DocumentText : public StyledText {};
    enum UseType { UseInternally, UseExternally };

    DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog);

    StyledText* GetStyledText() const { return pDocument; }
    void SetDocumentListener(DocumentListener* pdocumentListener) { pDocumentListener = pdocumentListener; }
    void SetBorderColor(UInt32 c)     { BorderColor = c; }
    void SetBackgroundColor(UInt32 c) { BackgroundColor = c; }
    void SetMultiline()               { Flags |= Flags_Multiline; }
    void ClearMultiline()             { Flags &= (~Flags_Multiline); }
    void SetWordWrap();
    void SetPasswordMode()            { Flags |= Flags_PasswordMode; }
    void SetUseDeviceFont()           { Flags |= Flags_UseDeviceFont; }
    void SetAAForReadability()        { Flags |= Flags_AAReadability; }
    void EnableBidirectionalText()    { FlagsEx |= FlagsEx_BidiEnabled; }
    void SetViewRect(const RectF& rect) { SetViewRect(rect, UseExternally); }
    void SetMaxLength(UPInt maxLen)   { MaxLength = unsigned(maxLen); }
    EditorKitBase* GetEditorKit()     { return pEditorKit; }
protected:
    void SetViewRect(const RectF& rect, UseType ut);

    Ptr<DocumentText>      pDocument;
    Ptr<FontManagerBase>   pFontManager;
    Ptr<DocumentListener>  pDocumentListener;
    UByte                  ViewData[0xc8 - 0x28];    // highlight, selection, line buffer, view rect, text size
    unsigned               MaxLength;
    unsigned               MaxVScroll[2];
    Ptr<EditorKitBase>     pEditorKit;
    UByte                  FilterData[0x130 - 0xe0]; // TextFilter Filter
    Ptr<Log>               pLog;
    UInt32                 BorderColor, BackgroundColor;
    UInt16                 FormatCounter;
    float                  Outline;
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8,
        Flags_PasswordMode  = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit       = 0x80
    };
    UInt8                  Flags;
    UInt8                  AlignProps;
    enum
    {
        FlagsEx_FauxBold    = 0x1,
        FlagsEx_FauxItalic  = 0x2,
        FlagsEx_BidiEnabled = 0x4,
        FlagsEx_ForceVector = 0x8
    };
    UInt8                  FlagsEx;
    UByte                  RunTimeData[0x150 - 0x14b];
};

} // namespace Text
} // namespace Render

namespace GFx {

namespace Text {
class EditorKit : public Render::Text::EditorKitBase {};
}

class FontManager : public Render::Text::FontManagerBase {};
class MovieImpl;
class InteractiveObject;
class CharacterDef;
class MovieDefImpl;
class ResourceBinding {};

class ResourceId
{
    UInt32 Id;
public:
    ResourceId(const ResourceId& src) { Id = src.Id; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Resource.h, Resource
class Resource
{
    int   RefCount;
    void* pLib;
public:
    void AddRef();
    void Release();
    virtual ~Resource();
};

class CharacterDef : public Resource
{
    ResourceId Id;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextFieldDef.h, TextFieldDef
struct TextFieldDef : public CharacterDef
{
    void*           pFontHandle[2];  // ResourcePtr<FontResource> pFont
    ResourceId      FontId;
    StringLH        FontClass;
    Render::RectF   TextRect;
    float           TextHeight;
    Render::Color   ColorV;
    int             MaxLength;
    float           LeftMargin;
    float           RightMargin;
    float           Indent;
    float           Leading;
    StringLH        DefaultText;
    StringLH        VariableName;
    enum
    {
        Flags_WordWrap      = 0x1,
        Flags_Multiline     = 0x2,
        Flags_Password      = 0x4,
        Flags_ReadOnly      = 0x8,
        Flags_AutoSize      = 0x10,
        Flags_Selectable    = 0x20,
        Flags_Border        = 0x40,
        Flags_Html          = 0x80,
        Flags_UseDeviceFont = 0x100,
        Flags_HasLayout     = 0x200,
        Flags_AAReadability = 0x400,
        Flags_EmptyTextDef  = 0x800,
        Flags_WasStatic     = 0x1000
    };
    UInt16          Flags;
    enum alignment
    {
        ALIGN_LEFT = 0,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY
    };
    alignment       Alignment;

    bool IsWordWrap() const         { return (Flags & Flags_WordWrap) != 0; }
    bool IsMultiline() const        { return (Flags & Flags_Multiline) != 0; }
    bool IsPassword() const         { return (Flags & Flags_Password) != 0; }
    bool IsReadOnly() const         { return (Flags & Flags_ReadOnly) != 0; }
    bool IsAutoSize() const         { return (Flags & Flags_AutoSize) != 0; }
    bool IsSelectable() const       { return (Flags & Flags_Selectable) != 0; }
    bool IsBorder() const           { return (Flags & Flags_Border) != 0; }
    bool IsHtml() const             { return (Flags & Flags_Html) != 0; }
    bool DoesUseDeviceFont() const  { return (Flags & Flags_UseDeviceFont) != 0; }
    bool IsAAForReadability() const { return (Flags & Flags_AAReadability) != 0; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.h, MovieDefImpl::BindTaskData
class MovieDefImpl
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, 1>
    {
        friend class MovieDefImpl;
        UByte           TaskData[0x30 - 0x10];   // pHeap, pDataDef, pDefImpl_Unsafe, LoadFlags
        ResourceBinding Binding;
    };
    ResourceBinding& GetResourceBinding() { return pBindData->Binding; }
private:
    UByte             MovieDefData[0x38];        // MovieDef bases, pStateBag, pLoaderImpl, pBindStates
    Ptr<BindTaskData> pBindData;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.h, MovieImpl
class MovieImpl
{
public:
    MemoryHeap* GetMovieHeap() const { return pHeap; }
    Render::Text::Allocator* GetTextAllocator();
    FontManager* FindFontManager(MovieDefImpl* pdefImpl = 0);
private:
    UByte       MovieData[0x40];
    MemoryHeap* pHeap;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASMovieRootBase.h (pMovieImpl)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 1>
{
protected:
    MovieImpl* pMovieImpl;
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

template<class Derived>
class LogBase
{
protected:
    virtual bool IsVerboseActionErrors() const;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.h, DisplayObjectBase (virtual slots 1-66 precede GetFontManager)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>,
                          public LogBase<DisplayObjectBase>
{
public:
    virtual void* CreateRenderNode(void* context) const = 0;
    virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26();
    virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41();
    virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46();
    virtual void Slot47(); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56();
    virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot60(); virtual void Slot61();
    virtual void Slot62(); virtual void Slot63(); virtual void Slot64();
    virtual CharacterDef* GetCharacterDef() const = 0;
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual FontManager*  GetFontManager() const;
    Render::TreeNode* GetRenderNode() const;
    virtual Log* GetLog() const;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);
    ~InteractiveObject();
private:
    UByte InteractiveData[0xd8 - 0x20];  // DisplayObjectBase, DisplayObject and InteractiveObject members
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.h, TextField
class TextField : public InteractiveObject
{
public:
    class TextDocumentListener : public Render::Text::DocView::DocumentListener
    {
    public:
        TextDocumentListener();
    private:
        void* ListenerData[2];
    };
    struct ShadowParams;
    struct CSSHolderBase;

    TextField(TextFieldDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot,
              InteractiveObject* parent, ResourceId id);
    ~TextField();

    void SetHtml(bool v = true)              { (v) ? Flags |= Flags_Html : Flags &= (~Flags_Html); }
    void SetPassword(bool v = true)          { (v) ? Flags |= Flags_Password : Flags &= (~Flags_Password); }
    bool IsPassword() const                  { return (Flags & Flags_Password) != 0; }
    void SetMouseWheelEnabled(bool v = true) { (v) ? Flags |= Flags_MouseWheelEnabled : Flags &= (~Flags_MouseWheelEnabled); }
    void SetNeedUpdateLayoutFlag(bool v = true) { (v) ? Flags |= Flags_NeedUpdateLayout : Flags &= (~Flags_NeedUpdateLayout); }
    Ptr<Text::EditorKit> CreateEditorKit();
    Text::EditorKit* GetEditorKit() const    { return static_cast<Text::EditorKit*>(pDocument->GetEditorKit()); }
    TextFieldDef* GetTextFieldDef() const    { return pDef; }
    void SetInitialFormatsAsDefault();

protected:
    Ptr<TextFieldDef>              pDef;
    Ptr<Render::Text::DocView>     pDocument;
    ResourceBinding*               pBinding;
    mutable Ptr<Render::FilterSet> pFilters;
    enum
    {
        Flags_AutoSize          = 0x1,
        Flags_Html              = 0x2,
        Flags_Password          = 0x4,
        Flags_MouseWheelEnabled = 0x80,
        Flags_NeedUpdateLayout  = 0x10000
    };
    TextFieldDef::alignment        Alignment;
    UInt32                         Flags;
    StringLH                       OriginalTextValue;
private:
    AutoPtr<CSSHolderBase>         pCSSData;
    ShadowParams*                  pShadow;
    void*                          pImageDescAssoc;   // StringHashLH<Ptr<Text::ImageDesc> >*
    unsigned                       FocusedControllerIdx;
    TextDocumentListener           TextDocListener;
};

} // namespace GFx
} // namespace Scaleform

void FUN_14228d020(Scaleform::Render::Text::DocView* view);  // DocView::SetAutoSizeX (PDB 1.10.155)
void FUN_14228d040(Scaleform::Render::Text::DocView* view);  // DocView::SetAutoSizeY (PDB 1.10.155)

namespace Scaleform {
namespace GFx {

TextField::TextField(TextFieldDef* def,
                     MovieDefImpl* pbindingDefImpl,
                     ASMovieRootBase* pasRoot,
                     InteractiveObject* parent,
                     ResourceId id)
:
    InteractiveObject(pbindingDefImpl, pasRoot, parent, id),
    pDef(def)
{
    pImageDescAssoc = 0;
    if (pbindingDefImpl)
        pBinding = &pbindingDefImpl->GetResourceBinding();
    else
        pBinding = 0;

    Flags = 0;
    FocusedControllerIdx = ~0u;

    Alignment = def->Alignment;
    SetPassword(def->IsPassword());
    SetHtml(def->IsHtml());
    SetMouseWheelEnabled(true);
    pShadow = 0;

    MovieImpl* proot = pasRoot->GetMovieImpl();

    Ptr<Render::Text::Allocator> ptextAllocator = proot->GetTextAllocator();

    // First a font manager of the binding MovieDefImpl, then the parent's, then the first one in proot.
    FontManager* fontMgr = proot->FindFontManager(pbindingDefImpl);
    if (!fontMgr && parent)
        fontMgr = parent->GetFontManager();
    if (!fontMgr)
        fontMgr = proot->FindFontManager();

    pDocument =
        *new(proot->GetMovieHeap()) Render::Text::DocView(ptextAllocator, fontMgr, GetLog());
    pDocument->SetDocumentListener(&TextDocListener);
    pDocument->GetStyledText()->SetNewLine0D(); // Flash uses '\x0D' ('\r', #13) as a new-line char
    pDocument->EnableBidirectionalText();

    if (def->IsBorder())
    {
        // src: Scaleform GFx 4.3.28, GFx_TextField.cpp, TextField::SetBackgroundColor / SetBorderColor / SetDirtyFlag (inlined)
        pDocument->SetBackgroundColor(Render::Color(255, 255, 255, 255).ToColor32());
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
        pDocument->SetBorderColor(Render::Color(0, 0, 0, 255).ToColor32());
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    SetInitialFormatsAsDefault();

    if (def->MaxLength > 0)
        pDocument->SetMaxLength(UPInt(def->MaxLength));

    pDocument->SetViewRect(def->TextRect);
    if (def->DoesUseDeviceFont())
    {
        pDocument->SetUseDeviceFont();
        pDocument->SetAAForReadability();
    }
    if (def->IsMultiline())
        pDocument->SetMultiline();
    else
        pDocument->ClearMultiline();
    const bool autoSizeByX = (def->IsAutoSize() && !(def->IsWordWrap() && def->IsMultiline()));
    const bool autoSizeByY = def->IsAutoSize();
    if (autoSizeByX)
        FUN_14228d020(pDocument);
    if (autoSizeByY)
        FUN_14228d040(pDocument);
    if (def->IsWordWrap())
        pDocument->SetWordWrap();
    if (IsPassword())
        pDocument->SetPasswordMode();
    if (def->IsAAForReadability())
        pDocument->SetAAForReadability();
    // src: Scaleform GFx 4.3.28, GFx_TextField.cpp, TextField::IsReadOnly (inlined)
    const bool readOnly = GetEditorKit() ? GetEditorKit()->IsReadOnly() : GetTextFieldDef()->IsReadOnly();
    if (!readOnly || def->IsSelectable())
    {
        CreateEditorKit();
    }
    SetNeedUpdateLayoutFlag();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14228f930
