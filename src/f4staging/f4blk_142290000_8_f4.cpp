// src/f4staging/f4blk_142290000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142298370
namespace f4m_142298370 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::SetFilters (with TextField::SetTextFilters and DocView::SetFilters inlined)
// src: PC_PDB_2019 0x142298370

extern void* DAT_142ee00a8;

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;
typedef size_t UPInt;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
    void Release();
};

class RefCountNTSImplCore;
void FUN_14210eae0(RefCountNTSImplCore* self);

class RefCountNTSImplCore
{
public:
    ~RefCountNTSImplCore() { FUN_14210eae0(this); }
    void* vtable;
    unsigned RefCount;
};

class RefCountBaseNTS : public RefCountNTSImplCore
{
public:
    RefCountBaseNTS() { RefCount = 1; vtable = &DAT_142ee00a8; }
    RefCountBaseNTS& operator = (const RefCountBaseNTS&) { return *this; }
};

template<class C> class Ptr
{
public:
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    operator C* () const { return pObject; }
    C* operator -> () const { return pObject; }
private:
    C* pObject;
};

namespace Render {

class Filter;
class FilterSet;
unsigned FUN_142328b70(const FilterSet* fs);

class FilterSet : public RefCountVImpl
{
public:
    unsigned GetFilterCount() const { return FUN_142328b70(this); }
    const Filter* GetFilter(UPInt index) const;
};

struct PointF
{
    float x, y;
    PointF(float ax, float ay) : x(ax), y(ay) {}
    PointF& operator = (const PointF& o) { x = o.x; y = o.y; return *this; }
    bool operator == (const PointF& o) const { return x == o.x && y == o.y; }
};

struct Color
{
    union
    {
        UInt32 Raw;
        struct { UByte Blue, Green, Red, Alpha; } Channels;
    };
    void SetRGBA(unsigned r, unsigned g, unsigned b, unsigned a)
    {
        Channels.Red = (UByte)r;
        Channels.Green = (UByte)g;
        Channels.Blue = (UByte)b;
        Channels.Alpha = (UByte)a;
    }
    bool operator == (const Color& c) const { return Raw == c.Raw; }
};

struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];

    BlurFilterParams()
        : Mode(0), Passes(1), BlurX(100), BlurY(100), Offset(0,0), Strength(1)
    {
        Colors[0].SetRGBA(0,0,0,0xFF);
        Colors[1].SetRGBA(0,0,0,0);
    }

    bool operator==(const BlurFilterParams& b) const
    {
        return (Mode == b.Mode && BlurX == b.BlurX && BlurY == b.BlurY && Passes == b.Passes);
    }

    BlurFilterParams& operator = (const BlurFilterParams& b)
    {
        Mode = b.Mode;
        Passes = b.Passes;
        BlurX = b.BlurX;
        BlurY = b.BlurY;
        float sx = b.Offset.x, sy = b.Offset.y;
        Offset.x = sx;
        Offset.y = sy;
        Strength = b.Strength;
        Colors[0] = b.Colors[0];
        Colors[1] = b.Colors[1];
        return *this;
    }

    bool EqualsAll(const BlurFilterParams& b) const;
};

namespace Text {

struct TextFilter : public RefCountBaseNTS
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UByte            ShadowAlpha;

    TextFilter()
    {
        SetDefaultShadow();
    }

    void SetDefaultShadow();
    void LoadFilterDesc(const Filter* filter);

    bool operator==(const TextFilter& f)
    {
        return  BlurX         ==  f.BlurX &&
                BlurY         ==  f.BlurY &&
                BlurStrength  ==  f.BlurStrength &&
                ShadowParams.EqualsAll(f.ShadowParams) &&
                ShadowFlags   ==  f.ShadowFlags &&
                ShadowAlpha   ==  f.ShadowAlpha &&
                ShadowAngle   ==  f.ShadowAngle &&
                ShadowDistance==  f.ShadowDistance &&
                ShadowAngle   ==  f.ShadowAngle;
    }
};

class DocView
{
public:
    bool SetFilters(const TextFilter& f) { if ( Filter == f ) { return false; } Filter = f; return true; }
private:
    char       pad[0xe0];
    TextFilter Filter;
};

}

class TreeNode
{
public:
    virtual ~TreeNode() {}
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase() {}
    Render::TreeNode* GetRenderNode() const;
private:
    char pad[0xd0];
};

class TextField : public DisplayObjectBase
{
public:
    virtual void SetFilters(const Render::FilterSet* filters);

private:
    void SetTextFilters(const Render::Text::TextFilter& f)
    {
        if (pDocument)
        {
            if (pDocument->SetFilters(f))
                SetDirtyFlag();
        }
    }

    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    void*                                    pDef;
    Ptr<Render::Text::DocView>               pDocument;
    void*                                    pBinding;
    Ptr<Render::FilterSet>                   pFilters;
};

}

}

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x142298370
void TextField::SetFilters(const Render::FilterSet* filters)
{
    using namespace Render;
    using namespace Render::Text;
    if (!filters)
        return;

    pFilters = const_cast<FilterSet*>(filters);
    TextFilter tf;
    for (unsigned i = 0; i< filters->GetFilterCount(); i++)
    {
        const Filter* filter = filters->GetFilter(i);
        if ( filter )
            tf.LoadFilterDesc(filter);
    }

    SetTextFilters(tf);
}

}}
}   // namespace f4m_142298370
