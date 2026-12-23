// src/f4staging/f4blk_1423d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423df460
namespace f4m_1423df460 {
struct Log_1423df460
{
    virtual ~Log_1423df460();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423df460 { unsigned char unknown[0x20]; Log_1423df460* log; };
struct Runtime_1423df460 { unsigned char unknown[0x80]; Services_1423df460* services; };
struct Binding_1423df460 { unsigned char unknown[0x28]; Runtime_1423df460* runtime; };
extern const char DAT_142f0e678[];

void FUN_1423df460(const Binding_1423df460* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f0e678);
}
}   // namespace f4m_1423df460

// @f4 0x1423df490
namespace f4m_1423df490 {
struct Self;
struct Result;
void FUN_1423df4b0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423df490(Self* self, Result** out)
{
    *out = 0;
    FUN_1423df4b0(self, out);
    return out;
}
}   // namespace f4m_1423df490

// @f4 0x1423df4b0
namespace f4m_1423df4b0 {
// src: PC_PDB_2019 0x1423df4b0

extern "C" {
    void* FUN_142080150(void* traits);
    void* FUN_1423dba10(void* mem, void* traits);
    void  FUN_1420c6790(void* p);
    void  FUN_1420c6890(void* p);
}

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_filters {

class BitmapFilter {
public:
    char  pad00[0x28];
    void* Traits;
    char  pad30[0x10];
    void* FilterData;
};

struct BlurFilterData {
    char     pad00[0x1c];
    uint32_t Passes;
    float    BlurX;
    float    BlurY;
};

struct RCBase {
    char     pad00[0x20];
    uint32_t RefCount;
};

}} // Instances::fl_filters

template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Value {
public:
    uint32_t Flags;
    union Extra {
        void* pWeakProxy;
        Extra() : pWeakProxy(0) {}
    } Bonus;
    union VU {
        uint64_t v[2];
        VU() {}
    } value;
    Value() : Flags(0) {}
private:
    void ReleaseWeakRef();
public:
    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef()) ReleaseWeakRef();
            else FUN_1420c6890(this);
        }
    }
};

namespace Instances { namespace fl_filters {

class BlurFilter : public BitmapFilter {
public:
    void clone(SPtr<BitmapFilter>& result);
};

}} // Instances::fl_filters
}}} // Scaleform::GFx::AS3

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_filters;

static inline double TwipsToPixels(float x) { return (double)(x * 0.05f); }
static inline float  PixelsToTwips(double x) { return (float)x * 20.0f; }

void BlurFilter::clone(SPtr<BitmapFilter>& result)
{
    void* traits = Traits;
    void* mem = FUN_142080150(traits);
    BlurFilter* r = mem ? (BlurFilter*)FUN_1423dba10(mem, traits) : 0;

    uint32_t passes = ((BlurFilterData*)FilterData)->Passes;
    uint32_t qual = passes < 15 ? passes : 15;
    double blurX = TwipsToPixels(((BlurFilterData*)FilterData)->BlurX);
    double blurY = TwipsToPixels(((BlurFilterData*)FilterData)->BlurY);

    Value tempResult;

    ((BlurFilterData*)r->FilterData)->BlurX = PixelsToTwips(blurX);
    ((BlurFilterData*)r->FilterData)->BlurY = PixelsToTwips(blurY);
    ((BlurFilterData*)r->FilterData)->Passes = qual;

    BitmapFilter* old = result.pObject;
    if ((void*)r != (void*)old) {
        if (old) {
            if ((uintptr_t)old & 1)
                result.pObject = (BitmapFilter*)((uintptr_t)old - 1);
            else {
                uint32_t refs = ((RCBase*)old)->RefCount;
                if ((refs & 0x3fffff) != 0) {
                    ((RCBase*)old)->RefCount = refs - 1;
                    FUN_1420c6790(old);
                }
            }
        }
        result.pObject = r;
    }
    tempResult.Release();
}
}   // namespace f4m_1423df4b0

// @f4 0x1423df5e0
namespace f4m_1423df5e0 {
struct Self;
struct Result;
void FUN_1423df600(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423df5e0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423df600(self, out);
    return out;
}
}   // namespace f4m_1423df5e0

// @f4 0x1423df600
namespace f4m_1423df600 {
struct RefCounted_1423df600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;   
};

struct Variant_1423df600 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

struct Holder_1423df600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void* FUN_142080150(void* object);
void* FUN_1423dbb60(void* a, void* b);
void FUN_1423e0550(Holder_1423df600* holder, void** out);
void FUN_1423e0700(void* a, Variant_1423df600* variant, void* c);
void FUN_1420c6790(RefCounted_1423df600* object);
void FUN_1420c6b30(Variant_1423df600* variant);
void FUN_1420c6890(Variant_1423df600* variant);

inline void Variant_1423df600::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

void FUN_1423df600(Holder_1423df600* holder, RefCounted_1423df600** slot)
{
    void* inner = (void*)holder->unk28;
    void* found = FUN_142080150(inner);
    RefCounted_1423df600* result = found != 0 ? (RefCounted_1423df600*)FUN_1423dbb60(found, inner) : 0;

    void* local = 0;
    Variant_1423df600 variant;
    variant.bits = 0;
    variant.value = 0;
    FUN_1423e0550(holder, &local);
    void* localCopy = local;
    FUN_1423e0700(result, &variant, localCopy);

    RefCounted_1423df600* previous = *slot;
    if (result != previous) {
        if (previous != 0) {
            if ((uintptr_t)previous & 1) {
                *slot = (RefCounted_1423df600*)((uintptr_t)previous - 1);
            } else {
                uint32_t count = previous->refCount;
                if ((count & 0x3fffff) != 0) {
                    previous->refCount = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        *slot = result;
    }

    variant.Release();

    if (localCopy != 0 && !((uintptr_t)localCopy & 1)) {
        RefCounted_1423df600* obj = (RefCounted_1423df600*)localCopy;
        uint32_t count = obj->refCount;
        if ((count & 0x3fffff) != 0) {
            obj->refCount = count - 1;
            FUN_1420c6790(obj);
        }
    }
}
}   // namespace f4m_1423df600

// @f4 0x1423df710
namespace f4m_1423df710 {
struct Self;
struct Result;
void FUN_1423df730(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423df710(Self* self, Result** out)
{
    *out = 0;
    FUN_1423df730(self, out);
    return out;
}
}   // namespace f4m_1423df710

// @f4 0x1423df730
namespace f4m_1423df730 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{
class Traits;
}
namespace Instances
{
namespace fl_filters
{
class DisplacementMapFilter;
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter*
FUN_1423dbc60(void* memory, Scaleform::GFx::AS3::InstanceTraits::Traits& traits);

namespace Scaleform
{
namespace Render
{
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// src: PC_PDB_2019, filter properties
union Color
{
    struct Channels
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    } channels;
    uint32_t Raw;

    float GetAlpha() const
    {
        if (!channels.Alpha)
            return 0.0f;
        return static_cast<float>(channels.Alpha) / 255.0f;
    }

    void SetAlpha(float alpha)
    {
        channels.Alpha = static_cast<uint8_t>(static_cast<unsigned>(alpha * 255.0f));
    }

    void SetRGB(Color color)
    {
        channels.Red = static_cast<uint8_t>(color.Raw >> 16);
        channels.Green = static_cast<uint8_t>(color.Raw >> 8);
        channels.Blue = color.channels.Blue;
    }
};

template <class T>
struct Point
{
    T x;
    T y;
};

struct DisplacementMapFilter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    DrawableImage* Map;
    Point<float> MapPoint;
    uint32_t ComponentX;
    uint32_t ComponentY;
    enum ModeType
    {
        Wrap,
        Clamp,
        Ignore,
        UseColor
    } Mode;
    float ScaleX;
    float ScaleY;
    Color FillColor;
};
}

namespace GFx
{
// src: PC_PDB_2019
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLowercase;
    void* pManager;
    int RefCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

    void operator=(const char* text);
};

// src: reasoned layout of the interned empty string
struct ASStringManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class BitmapData;
}
}

namespace InstanceTraits
{
class Traits;
}

struct StringManager
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    ASStringManager* pASStringManager;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;
};

// src: PC_PDB_2019
class Traits
{
public:
    void* Alloc() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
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
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
};
}

// src: PC_PDB_2019
template <unsigned Stat>
class RefCountBaseGC
{
    void ReleaseInternal() const;

public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;
};

class Object : public RefCountBaseGC<328>
{
public:
    InstanceTraits::Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
};

// src: PC_PDB_2019
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    void Release()
    {
        if (pObject && !(reinterpret_cast<uintptr_t>(pObject) & 1))
            pObject->Release();
    }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.pObject;
        }
        return *this;
    }

    SPtr& SetPtr(T* object);

    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_display::BitmapData>&
SPtr<Instances::fl_display::BitmapData>::SetPtr(Instances::fl_display::BitmapData* object);

// src: PC_PDB_2019
class Value
{
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    Value() : Flags(0), ValueData(0) {}
    void Release()
    {
        const uint32_t flags = Flags;
        const int kind = static_cast<int>(flags & 0x1f);
        if (kind > 9)
        {
            if (static_cast<uint8_t>(flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned Flags;
    unsigned Bonus;
    uint64_t ValueData;
    uint64_t ClosureData;
};

namespace Instances
{
namespace fl_display
{
class BitmapData : public Object
{
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
};
}

namespace fl_geom
{
// src: reasoned layout of the map point coordinates
class Point : public Object
{
public:
    double x;
    double y;
};
}

namespace fl_filters
{
// src: PC_PDB_2019
class BitmapFilter : public Object
{
public:
    Render::DisplacementMapFilter* pFilter;
};

class DisplacementMapFilter : public BitmapFilter
{
protected:
    explicit DisplacementMapFilter(InstanceTraits::Traits& traits);

public:
    void clone(SPtr<BitmapFilter>& result);

    void alphaGet(double& result) const
    {
        result = pFilter->FillColor.GetAlpha();
    }

    void colorGet(uint32_t& result) const
    {
        Render::Color color = pFilter->FillColor;
        color.channels.Alpha = 0;
        result = color.Raw;
    }

    void componentXGet(uint32_t& result) const { result = pFilter->ComponentX; }
    void componentYGet(uint32_t& result) const { result = pFilter->ComponentY; }
    void scaleXGet(double& result) const { result = pFilter->ScaleX; }
    void scaleYGet(double& result) const { result = pFilter->ScaleY; }

    void alphaSet(const Value&, double alpha)
    {
        pFilter->FillColor.SetAlpha(static_cast<float>(alpha));
    }

    void colorSet(const Value&, uint32_t rgb)
    {
        Render::Color color;
        color.Raw = rgb;
        pFilter->FillColor.SetRGB(color);
    }

    void componentXSet(const Value&, uint32_t value) { pFilter->ComponentX = value; }
    void componentYSet(const Value&, uint32_t value) { pFilter->ComponentY = value; }

    void scaleXSet(const Value&, double value) { pFilter->ScaleX = static_cast<float>(value); }
    void scaleYSet(const Value&, double value) { pFilter->ScaleY = static_cast<float>(value); }

    void mapBitmapSet(const Value&, fl_display::BitmapData* bitmapData)
    {
        MapBitmap.SetPtr(bitmapData);
        Render::DrawableImage* image = 0;
        if (MapBitmap.pObject)
            image = bitmapData->getDrawableImageFromBitmapData(bitmapData);
        Render::DisplacementMapFilter* filter = pFilter;
        if (image)
            image->AddRef();
        if (filter->Map)
            filter->Map->Release();
        filter->Map = image;
    }

    void mapPointGet(SPtr<fl_geom::Point>& result)
    {
        result.pObject->x = pFilter->MapPoint.x;
        result.pObject->y = pFilter->MapPoint.y;
    }

    const char* getModeName() const
    {
        switch (pFilter->Mode)
        {
        case Render::DisplacementMapFilter::Wrap:
            return "wrap";
        case Render::DisplacementMapFilter::Clamp:
            return "clamp";
        case Render::DisplacementMapFilter::Ignore:
            return "ignore";
        case Render::DisplacementMapFilter::UseColor:
            return "color";
        default:
            return "wrap";
        }
    }

    static void mapPointSet(Render::DisplacementMapFilter& filter, const Value&, fl_geom::Point* point)
    {
        double x = 0.0;
        double y = 0.0;
        if (point)
        {
            x = point->x;
            y = point->y;
        }
        filter.MapPoint.x = static_cast<float>(x);
        filter.MapPoint.y = static_cast<float>(y);
    }

    static void modeSet(Render::DisplacementMapFilter& filter, const Value&, const ASString& mode)
    {
        const char* text = mode.pNode->pData;
        if (strcmp(text, "wrap") == 0 || strcmp(text, "clamp") == 0 || strcmp(text, "ignore") == 0)
            filter.Mode = Render::DisplacementMapFilter::Wrap;
        else
            filter.Mode = Render::DisplacementMapFilter::Wrap;
    }

    SPtr<fl_display::BitmapData> MapBitmap;
};

// src: PC_PDB_2019 0x1423df730
void DisplacementMapFilter::clone(SPtr<BitmapFilter>& result)
{
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.Alloc();
    DisplacementMapFilter* filter = memory ? FUN_1423dbc60(memory, traits) : 0;
    SPtr<fl_display::BitmapData> mapBitmap;
    ASString mode(&pTraits->pVM->pStringManager->pASStringManager->EmptyStringNode);

    double alpha;
    uint32_t color;
    uint32_t componentX;
    uint32_t componentY;
    alphaGet(alpha);
    colorGet(color);
    componentXGet(componentX);
    componentYGet(componentY);
    mapBitmap = MapBitmap;

    SPtr<fl_geom::Point> mapPoint;
    mapPointGet(mapPoint);
    mode = getModeName();

    double scaleX;
    double scaleY;
    scaleXGet(scaleX);
    scaleYGet(scaleY);

    Value tempResult;
    filter->alphaSet(tempResult, alpha);
    filter->colorSet(tempResult, color);
    filter->componentXSet(tempResult, componentX);
    filter->componentYSet(tempResult, componentY);

    filter->mapBitmapSet(tempResult, mapBitmap.pObject);

    Render::DisplacementMapFilter* renderFilter = filter->pFilter;
    mapPointSet(*renderFilter, tempResult, mapPoint.pObject);
    modeSet(*renderFilter, tempResult, mode);

    filter->scaleXSet(tempResult, scaleX);
    filter->scaleYSet(tempResult, scaleY);
    result.Pick(filter);
    tempResult.Release();
    mode.Release();
    mapBitmap.Release();
}
}
}
}
}
}
}   // namespace f4m_1423df730

// @f4 0x1423dfa90
namespace f4m_1423dfa90 {
struct Self;
struct Result;
void FUN_1423dfab0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423dfa90(Self* self, Result** out)
{
    *out = 0;
    FUN_1423dfab0(self, out);
    return out;
}
}   // namespace f4m_1423dfa90

// @f4 0x1423dfda0
namespace f4m_1423dfda0 {
struct Self;
struct Result;
void FUN_1423dfdc0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423dfda0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423dfdc0(self, out);
    return out;
}
}   // namespace f4m_1423dfda0

// @f4 0x1423dff80
namespace f4m_1423dff80 {
struct Color_1423dff80 { unsigned char rgb[3], alpha; };
struct Data_1423dff80 { unsigned char unknown[0x3c]; Color_1423dff80 color; };
struct Binding_1423dff80 { unsigned char unknown[0x40]; Data_1423dff80* data; };

void FUN_1423dff80(Binding_1423dff80* self, Color_1423dff80* result)
{
    Color_1423dff80 color = self->data->color;
    color.alpha = 0;
    *result = color;
}
}   // namespace f4m_1423dff80

// @f4 0x1423dffa0
namespace f4m_1423dffa0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint32_t color;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::colorGet(UInt32& result)
{
    result = pFilter->color & 0x00FFFFFF;       // without the alpha channel
}

}
}
}
}
}
}   // namespace f4m_1423dffa0

// @f4 0x1423dffb0
namespace f4m_1423dffb0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint32_t color;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::colorGet(UInt32& result)
{
    result = pFilter->color & 0x00FFFFFF;       // without the alpha channel
}

}
}
}
}
}
}   // namespace f4m_1423dffb0

// @f4 0x1423dffc0
namespace f4m_1423dffc0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        channels.red = static_cast<uint8_t>(rgb >> 16);
        channels.green = static_cast<uint8_t>(rgb >> 8);
        channels.blue = static_cast<uint8_t>(rgb);
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void colorSet(Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::colorSet(Value&, UInt32 value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace f4m_1423dffc0

// @f4 0x1423dffe0
namespace f4m_1423dffe0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        const uint8_t alpha = channels.alpha;
        raw = rgb;
        channels.alpha = alpha;
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void colorSet(Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::colorSet(Value&, UInt32 value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace f4m_1423dffe0

// @f4 0x1423dfff0
namespace f4m_1423dfff0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        const uint8_t alpha = channels.alpha;
        raw = rgb;
        channels.alpha = alpha;
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void colorSet(Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::colorSet(Value&, UInt32 value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace f4m_1423dfff0
