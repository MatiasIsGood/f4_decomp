// src/f4staging/f4blk_1423b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423b20f0
namespace f4m_1423b20f0 {
namespace Scaleform {

template <int Stat>
class NewOverrideBase {
};

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

class MemoryHeap;

class String {
public:
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };

    enum {
        Flag_HeapTypeBits = 0x03
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(Flag_HeapTypeBits));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    size_t GetSize() const {
        return GetData()->Size & ~(static_cast<size_t>(1) << (sizeof(size_t) * 8 - 1));
    }

    size_t GetLength() const;
    bool IsEmpty() const { return GetLength() == 0; }

private:
    size_t HeapTypeBits;
};

class StringDH : public String {
private:
    MemoryHeap* pHeap;
};

namespace Render {
namespace Text {

class Allocator;
class HTMLImageTagDesc;
class FontHandle;

inline int16_t TwipsToPixels(int16_t v) {
    return static_cast<int16_t>(v / 20);
}

inline float TwipsToPixels(float v) {
    return v * 0.05f;
}

class ParagraphFormat : public NewOverrideBase<74> {
public:
    enum AlignType {
        Align_Left    = 0,
        Align_Right   = 1,
        Align_Justify = 2,
        Align_Center  = 3
    };

    enum PresentMaskBits {
        PresentMask_Alignment   = 0x0001,
        PresentMask_BlockIndent = 0x0002,
        PresentMask_Indent      = 0x0004,
        PresentMask_Leading     = 0x0008,
        PresentMask_LeftMargin  = 0x0010,
        PresentMask_RightMargin = 0x0020,
        PresentMask_TabStops    = 0x0040,
        PresentMask_Bullet      = 0x0080,
        PresentMask_AlignShift  = 9,
        PresentMask_AlignMask   = 3,
        PresentMask_BulletValue = 0x8000
    };

    bool IsAlignmentSet() const   { return (PresentMask & PresentMask_Alignment) != 0; }
    bool IsBlockIndentSet() const { return (PresentMask & PresentMask_BlockIndent) != 0; }
    bool IsIndentSet() const      { return (PresentMask & PresentMask_Indent) != 0; }
    bool IsLeadingSet() const     { return (PresentMask & PresentMask_Leading) != 0; }
    bool IsLeftMarginSet() const  { return (PresentMask & PresentMask_LeftMargin) != 0; }
    bool IsRightMarginSet() const { return (PresentMask & PresentMask_RightMargin) != 0; }
    bool IsTabStopsSet() const    { return (PresentMask & PresentMask_TabStops) != 0; }
    bool IsBulletSet() const      { return (PresentMask & PresentMask_Bullet) != 0; }

    AlignType GetAlignment() const {
        return static_cast<AlignType>((PresentMask >> PresentMask_AlignShift) & PresentMask_AlignMask);
    }

    uint32_t GetBlockIndent() const { return BlockIndent; }
    int32_t GetIndent() const       { return Indent; }
    int32_t GetLeading() const      { return Leading; }
    uint16_t GetLeftMargin() const  { return LeftMargin; }
    uint16_t GetRightMargin() const { return RightMargin; }
    bool IsBullet() const           { return IsBulletSet() && (PresentMask & PresentMask_BulletValue) != 0; }

    const unsigned int* GetTabStops(unsigned int* psize) const;

public:
    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
};

class TextFormat : public NewOverrideBase<74> {
public:
    enum FormatBits {
        Format_Bold      = 0x01,
        Format_Italic    = 0x02,
        Format_Underline = 0x04,
        Format_Kerning   = 0x08
    };

    enum PresentMaskBits {
        PresentMask_Color         = 0x0001,
        PresentMask_LetterSpacing = 0x0002,
        PresentMask_FontList      = 0x0004,
        PresentMask_FontSize      = 0x0008,
        PresentMask_Bold          = 0x0010,
        PresentMask_Italic        = 0x0020,
        PresentMask_Underline     = 0x0040,
        PresentMask_Kerning       = 0x0080,
        PresentMask_Url           = 0x0100
    };

    bool IsColorSet() const         { return (PresentMask & PresentMask_Color) != 0; }
    bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    bool IsFontListSet() const      { return (PresentMask & PresentMask_FontList) != 0; }
    bool IsFontSizeSet() const      { return (PresentMask & PresentMask_FontSize) != 0; }
    bool IsBoldSet() const          { return (PresentMask & PresentMask_Bold) != 0; }
    bool IsItalicSet() const        { return (PresentMask & PresentMask_Italic) != 0; }
    bool IsUnderlineSet() const     { return (PresentMask & PresentMask_Underline) != 0; }
    bool IsKerningSet() const       { return (PresentMask & PresentMask_Kerning) != 0; }
    bool IsUrlSet() const           { return (PresentMask & PresentMask_Url) != 0 && !Url.IsEmpty(); }

    bool IsBold() const      { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const    { return (FormatFlags & Format_Italic) != 0; }
    bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }
    bool IsKerning() const   { return (FormatFlags & Format_Kerning) != 0; }

    uint32_t GetColor32() const        { return ColorV; }
    float GetLetterSpacing() const     { return static_cast<float>(TwipsToPixels(LetterSpacing)); }
    float GetFontSize() const          { return TwipsToPixels(static_cast<float>(FontSize)); }
    const String& GetUrl() const       { return Url; }
    const String& GetFontList() const;

public:
    Allocator* pAllocator;
    unsigned int RefCount;
    StringDH FontList;
    StringDH Url;
    Ptr<HTMLImageTagDesc> pImageDesc;
    Ptr<FontHandle> pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

} // namespace Text
} // namespace Render

namespace GFx {

struct ASStringNode {
    uint8_t Pad00[0x18];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASStringNode* CreateStringNode(const char* pstr, size_t length);

    ASString CreateEmptyString() {
        return ASString(&EmptyStringNode);
    }

    ASString CreateString(const char* pstr) {
        return ASString(CreateStringNode(pstr));
    }

    ASString CreateString(const String& str) {
        return ASString(CreateStringNode(str.ToCStr(), str.GetSize()));
    }

public:
    uint8_t Pad00[0x68];
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class Traits;

class StringManager {
public:
    ASString CreateEmptyString() {
        return pStringManager->CreateEmptyString();
    }

    ASString CreateString(const char* pstr) {
        return pStringManager->CreateString(pstr);
    }

    ASString CreateString(const String& str) {
        return pStringManager->CreateString(str);
    }

public:
    uint8_t Pad00[0x208];
    ASStringManager* pStringManager;
};

class Value {
public:
    typedef double Number;

    enum KindType {
        kUndefined = 0,
        kBoolean   = 1,
        kInt       = 2,
        kUInt      = 3,
        kNumber    = 4,
        kThunkFunction = 9,
        kString    = 10
    };

    enum {
        kindMask      = 0x1F,
        weakRefOffset = 9,
        weakRefMask   = 1 << weakRefOffset
    };

    struct VStruct {
        void* _1;
        void* _2;
    };

    union VU {
        bool _bool;
        int32_t _int;
        uint32_t _uint;
        Number _number;
        VStruct _struct;
    };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    explicit Value(bool v) : Flags(kBoolean) {
        Bonus.pWeakProxy = NULL;
        value._bool = v;
    }

    explicit Value(uint32_t v) : Flags(kUInt) {
        Bonus.pWeakProxy = NULL;
        value._uint = v;
    }

    explicit Value(Number v) : Flags(kNumber) {
        Bonus.pWeakProxy = NULL;
        value._number = v;
    }

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (IsRefCounted()) {
            Release();
        }
    }

    Value& operator=(const Value& other) {
        Assign(other);
        return *this;
    }

    Value& operator=(const ASString& other) {
        Assign(other);
        return *this;
    }

    void Assign(const Value& other);
    void Assign(const ASString& other);

    static const Value& GetNull();

private:
    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }

    bool IsRefCounted() const {
        return GetKind() > kThunkFunction;
    }

    bool IsWeakRef() const {
        return ((Flags >> weakRefOffset) & 1) != 0;
    }

    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void FUN_1420c6890();

public:
    uint32_t Flags;
    union {
        void* pWeakProxy;
    } Bonus;
    VU value;
};

template <int Stat>
class RefCountBaseGC {
public:
    enum {
        RefCount_Mask = 0x3FFFFF,
        AddRef_ClearMask = 0x8FBFFFFF
    };

    void AddRef() const {
        RefCount = (RefCount + 1) & AddRef_ClearMask;
    }

    void Release() const {
        if (RefCount & RefCount_Mask) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    uint8_t Pad00[0x20];
    mutable uint32_t RefCount;
    uint32_t Pad24;
};

template <class T>
class SPtr {
public:
    SPtr(const Pickable<T>& p) : pObject(p.GetPtr()) {}

    ~SPtr() {
        Release();
    }

    SPtr& operator=(const SPtr& other) {
        SetPtr(other.pObject);
        return *this;
    }

    SPtr& operator=(T* p) {
        SetPtr(p);
        return *this;
    }

    T* operator->() const { return pObject; }

private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    void SetPtr(T* p) {
        if (p != pObject) {
            if (p) {
                p->AddRef();
            }
            Release();
            pObject = p;
        }
    }

public:
    T* pObject;
};

namespace Impl {

class SparseArray {
public:
    void Resize(size_t newSize);
    void Set(size_t ind, const Value& v);
};

} // namespace Impl

namespace Instances {

namespace fl {

class Object : public RefCountBaseGC<328> {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const;
    StringManager& GetStringManager() const;

public:
    Traits* pTraits;
    uint8_t Pad30[0x10];
};

class Array : public Object {
public:
    void Resize(int32_t size) { SA.Resize(size); }
    void Set(size_t ind, const Value& v) { SA.Set(ind, v); }

public:
    Impl::SparseArray SA;
};

} // namespace fl

} // namespace Instances

class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }
    Pickable<Instances::fl::Array> MakeArray() const;

public:
    uint8_t Pad00[0x10];
    StringManager* StringManagerRef;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

public:
    uint8_t Pad00[0x80];
    VM* pVM;
};

inline VM& Instances::fl::Object::GetVM() const {
    return GetTraits().GetVM();
}

inline StringManager& Instances::fl::Object::GetStringManager() const {
    return GetVM().GetStringManager();
}

namespace Instances {
namespace fl_text {

class TextFormat : public fl::Object {
public:
    void SetTextFormat(const Render::Text::ParagraphFormat& parafmt, const Render::Text::TextFormat& fmt);

public:
    Value mAlign;
    Value mBlockIndent;
    Value mBullet;
    Value mBold;
    Value mColor;
    Value mFont;
    Value mItalic;
    Value mIndent;
    Value mKerning;
    Value mLeading;
    Value mLeftMargin;
    Value mRightMargin;
    Value mLetterSpacing;
    Value mSize;
    SPtr<fl::Array> mTabStops;
    Value mTarget;
    Value mUnderline;
    Value mUrl;
};

// src: PC_PDB_2019 0x1423b20f0
void TextFormat::SetTextFormat(const Render::Text::ParagraphFormat& parafmt, const Render::Text::TextFormat& fmt) {
    StringManager& sm = GetStringManager();
    ASString NullString = sm.CreateEmptyString();
    Value n = Value::GetNull();
    Value r;

    if (parafmt.IsAlignmentSet()) {
        const char* palign = "left";
        switch (parafmt.GetAlignment()) {
        case Render::Text::ParagraphFormat::Align_Center:
            palign = "center";
            break;
        case Render::Text::ParagraphFormat::Align_Right:
            palign = "right";
            break;
        case Render::Text::ParagraphFormat::Align_Justify:
            palign = "justify";
            break;
        default:
            break;
        }
        mAlign = sm.CreateString(palign);
    } else {
        mAlign = NullString;
    }

    mBlockIndent = parafmt.IsBlockIndentSet() ? Value(parafmt.GetBlockIndent()) : n;
    mBold = fmt.IsBoldSet() ? Value(fmt.IsBold()) : n;
    mItalic = fmt.IsItalicSet() ? Value(fmt.IsItalic()) : n;
    mUnderline = fmt.IsUnderlineSet() ? Value(fmt.IsUnderline()) : n;
    mBullet = parafmt.IsBulletSet() ? Value(parafmt.IsBullet()) : n;
    mColor = fmt.IsColorSet() ? Value(Value::Number(fmt.GetColor32() & 0xFFFFFFu)) : n;
    mFont = fmt.IsFontListSet() ? sm.CreateString(fmt.GetFontList()) : NullString;
    mIndent = parafmt.IsIndentSet() ? Value(Value::Number(parafmt.GetIndent())) : n;
    mKerning = fmt.IsKerningSet() ? Value(fmt.IsKerning()) : n;
    mLeading = parafmt.IsLeadingSet() ? Value(Value::Number(parafmt.GetLeading())) : n;
    mLeftMargin = parafmt.IsLeftMarginSet() ? Value(Value::Number(parafmt.GetLeftMargin())) : n;
    mLetterSpacing = fmt.IsLetterSpacingSet() ? Value(Value::Number(fmt.GetLetterSpacing())) : n;
    mRightMargin = parafmt.IsRightMarginSet() ? Value(Value::Number(parafmt.GetRightMargin())) : n;
    mSize = fmt.IsFontSizeSet() ? Value(Value::Number(fmt.GetFontSize())) : n;
    mTarget = NullString;
    mUrl = fmt.IsUrlSet() ? sm.CreateString(fmt.GetUrl()) : NullString;

    if (parafmt.IsTabStopsSet()) {
        unsigned int num = 0;
        const unsigned int* ptabstops = parafmt.GetTabStops(&num);
        SPtr<fl::Array> arr = GetVM().MakeArray();
        arr->Resize(num);
        for (unsigned int i = 0; i < num; ++i) {
            arr->Set(i, Value(Value::Number(ptabstops[i])));
        }
        mTabStops = arr;
    } else {
        mTabStops = NULL;
    }
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b20f0
