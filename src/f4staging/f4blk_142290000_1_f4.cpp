// src/f4staging/f4blk_142290000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142291600
namespace f4m_142291600 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::ChangeUrlFormat (GFX_ENABLE_CSS branch)
// src: PC_PDB_2019 0x142291600

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

class Range
{
public:
    SPInt Index;
    UPInt Length;
    SPInt NextIndex() const { return Index + Length; }
    SPInt LastIndex() const { return Index + Length - 1; }
    SPInt FirstIndex() const { return Index; }
    bool  Intersects(const Range& r) const { return (r.LastIndex() >= FirstIndex()) && (LastIndex() >= r.FirstIndex()); }
};

namespace Render { namespace Text {

class TextFormat
{
    unsigned char data[0x50];
public:
    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat  Merge(const TextFormat& fmt) const;
    TextFormat& operator=(const TextFormat& fmt);
};

class Style
{
public:
    TextFormat mTextFormat;
};

class StyleManagerBase
{
public:
    enum KeyType { CSS_Tag = 0, CSS_Class = 1, CSS_None = 2 };
    virtual ~StyleManagerBase() {}
    virtual const Style* GetStyle1(KeyType type, const void* name) const = 0;
    virtual const Style* GetStyle(KeyType type, const char* name, UPInt len = (UPInt)-1) const = 0;
};

class StyledText
{
public:
    void Remove(UPInt startPos, UPInt length);
    UPInt InsertStyledText(const StyledText& text, UPInt startPos, UPInt strLen);
};

class DocView
{
    unsigned char pad[0x10];
public:
    StyledText* pDocument;
    StyledText* GetStyledText() const { return pDocument; }
    void SetTextFormat(const TextFormat& fmt, UPInt startPos, UPInt endPos);
    void RemoveText(UPInt startPos, UPInt endPos)
    {
        UPInt len = (endPos >= startPos) ? endPos - startPos : 0;
        pDocument->Remove(startPos, len);
    }
    UPInt InsertStyledText(const StyledText& text, UPInt startPos, UPInt strLen = (UPInt)-1)
    {
        return pDocument->InsertStyledText(text, startPos, strLen);
    }
};

} }

namespace GFx {

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() {}
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class TextField
{
public:
    enum LinkEvent { Link_press, Link_release, Link_rollover, Link_rollout };
    bool ChangeUrlFormat(LinkEvent event, unsigned mouseIndex, const Scaleform::Range* purlRange);
};

class AvmTextFieldBase
{
public:
    virtual ~AvmTextFieldBase() {}
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22();
    virtual bool HasStyleSheet() const;
    virtual void NotifyChanged();
    virtual void OnLinkEventEx(TextField::LinkEvent event, unsigned pos, unsigned controllerIndex);
};

}
}

extern unsigned char DAT_142ddd15c[];
extern const char DAT_142ee0940[];
extern const char DAT_142ee0930[];
extern const char DAT_142ee0928[];
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template<class C> class Ptr
{
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C& operator*() const { return *pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

template<class T> struct ArrayData
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
};

template<class T> class ArrayBase
{
public:
    ArrayData<T> Data;
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }
};

template<class T> class RangeData : public Range
{
    T Data;
public:
    T& GetData() { return Data; }
    const T& GetData() const { return Data; }
};

template<class T> class RangeDataArray
{
public:
    typedef RangeData<T> TypedRangeData;
    ArrayBase<TypedRangeData> Ranges;
    TypedRangeData& operator[](UPInt position) { return Ranges[position]; }
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
};

namespace GFx {

struct CSSHolderBase
{
    virtual ~CSSHolderBase() {}

    struct UrlZone
    {
        Ptr<Render::Text::StyledText> SavedFmt;
        unsigned HitCount;
        unsigned OverCount;
    };
    RangeDataArray<UrlZone> UrlZones;
    struct MouseStateType
    {
        unsigned UrlZoneIndex;
        bool OverBit;
        bool HitBit;
    } MouseState[4];

    virtual bool HasASStyleSheet() const = 0;
    virtual const Render::Text::StyleManagerBase* GetTextStyleManager() const = 0;
};

template<class T> struct AutoPtr
{
    T* pObject;
    T* operator->() const { return pObject; }
};

class TextFieldImpl
{
public:
    unsigned char pad0[0x6d];
    unsigned char AvmObjOffset;
    unsigned char pad1[0xe0 - 0x6e];
    Render::Text::DocView* pDocument;
    unsigned char pad2[0x108 - 0xe8];
    AutoPtr<CSSHolderBase> pCSSData;

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() { return (AvmDisplayObjBase*)((unsigned*)this + AvmObjOffset); }
    AvmTextFieldBase* GetAvmTextField() { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
    bool HasStyleSheet()
    {
        if (HasAvmObject())
            return GetAvmTextField()->HasStyleSheet();
        return false;
    }
};

} }

bool Scaleform::GFx::TextField::ChangeUrlFormat(LinkEvent event, unsigned mouseIndex, const Scaleform::Range* purlRange)
{
    TextFieldImpl* self = (TextFieldImpl*)this;
    using namespace Scaleform::Render::Text;

    if (!self->HasStyleSheet())
        return false;

    bool needsUpdate = false;
    const char* styleName = 0;

    RangeData<CSSHolderBase::UrlZone>* purlZone = 0;
    switch (event)
    {
    case Link_press:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (self->pCSSData->MouseState[mouseIndex].HitBit)
                return needsUpdate;
            self->pCSSData->MouseState[mouseIndex].HitBit = true;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().HitCount > 0)
            {
                ++purlZone->GetData().HitCount;
                return needsUpdate;
            }
        }
        else
        {
            for (unsigned i = 0, zonesNum = (unsigned)self->pCSSData->UrlZones.Count(); i < zonesNum; ++i)
            {
                if (self->pCSSData->UrlZones[i].Intersects(*purlRange))
                {
                    purlZone = &self->pCSSData->UrlZones[i];
                    self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = i + 1;
                    self->pCSSData->MouseState[mouseIndex].HitBit = true;
                    break;
                }
            }
        }
        if (purlZone)
        {
            if (purlZone->GetData().HitCount++ == 0)
            {
                styleName = DAT_142ee0930;
            }
            else
                return needsUpdate;
        }
        break;
    case Link_release:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            CSSHolderBase::MouseStateType* msa = self->pCSSData->MouseState;
            if (!msa[mouseIndex].HitBit)
                return needsUpdate;
            msa[mouseIndex].HitBit = false;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            if (!self->pCSSData->MouseState[mouseIndex].OverBit)
                self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = 0;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().HitCount > 0)
            {
                --purlZone->GetData().HitCount;
                if (purlZone->GetData().HitCount != 0)
                    return needsUpdate;
                if (purlZone->GetData().OverCount > 0)
                    styleName = DAT_142ee0940;
            }
        }
        break;
    case Link_rollover:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (self->pCSSData->MouseState[mouseIndex].OverBit)
                return needsUpdate;
            self->pCSSData->MouseState[mouseIndex].OverBit = true;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().OverCount > 0)
            {
                ++purlZone->GetData().OverCount;

                if (self->HasAvmObject()) self->GetAvmTextField()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);
                return needsUpdate;
            }
        }
        else
        {
            for (unsigned i = 0, zonesNum = (unsigned)self->pCSSData->UrlZones.Count(); i < zonesNum; ++i)
            {
                if (self->pCSSData->UrlZones[i].Intersects(*purlRange))
                {
                    purlZone = &self->pCSSData->UrlZones[i];
                    self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = i + 1;
                    self->pCSSData->MouseState[mouseIndex].OverBit = true;

                    if (self->HasAvmObject()) self->GetAvmTextField()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);
                    break;
                }
            }
        }
        if (purlZone)
        {
            if (purlZone->GetData().HitCount == 0 && purlZone->GetData().OverCount++ == 0)
            {
                styleName = DAT_142ee0940;
            }
            else
                return needsUpdate;
        }
        break;
    case Link_rollout:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            CSSHolderBase::MouseStateType* msa = self->pCSSData->MouseState;
            if (!msa[mouseIndex].OverBit)
                return needsUpdate;
            msa[mouseIndex].OverBit = false;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (!self->pCSSData->MouseState[mouseIndex].HitBit)
                self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = 0;
            if (purlZone->GetData().OverCount > 0)
            {
                --purlZone->GetData().OverCount;

                if (self->HasAvmObject()) self->GetAvmTextField()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);

                if (purlZone->GetData().OverCount != 0)
                    return needsUpdate;
                if (purlZone->GetData().HitCount > 0)
                    styleName = DAT_142ee0930;
            }
        }
        break;
    }

    if (purlZone && purlZone->GetData().SavedFmt)
    {
        UPInt stPos = (UPInt)purlZone->FirstIndex();
        UPInt enPos = (UPInt)purlZone->NextIndex();
        self->pDocument->RemoveText(stPos, enPos);
        self->pDocument->InsertStyledText(*purlZone->GetData().SavedFmt.GetPtr(), stPos);
        needsUpdate = true;
    }

    if (styleName)
    {
        const Style* pstyle =
            self->pCSSData->GetTextStyleManager()->GetStyle(StyleManagerBase::CSS_Tag, styleName);
        if (pstyle && purlZone)
        {
            const Style* pAstyle =
                self->pCSSData->GetTextStyleManager()->GetStyle(StyleManagerBase::CSS_Tag, (const char*)DAT_142ddd15c);

            const Style* pALinkStyle =
                self->pCSSData->GetTextStyleManager()->GetStyle(StyleManagerBase::CSS_Tag, DAT_142ee0928);

            TextFormat fmt(DAT_146577eb0->GetHeapByAddress(this));
            if (pAstyle)
                fmt = fmt.Merge(pAstyle->mTextFormat);
            if (pALinkStyle)
                fmt = fmt.Merge(pALinkStyle->mTextFormat);
            fmt = fmt.Merge(pstyle->mTextFormat);

            UPInt stPos = (UPInt)purlZone->FirstIndex(), endPos = (UPInt)purlZone->NextIndex();

            self->pDocument->SetTextFormat(fmt, stPos, endPos);
            needsUpdate = true;
        }
    }
    return needsUpdate;
}
}   // namespace f4m_142291600
