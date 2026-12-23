// src/f4staging/f4blk_142360000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <windows.h>

// @f4 0x142367030
namespace f4m_142367030 {
struct FilterStage
{
    uint8_t operation;
    uint32_t operand;

    bool Equals(const FilterStage& other) const
    {
        return operation == other.operation && operand == other.operand;
    }
};

struct FilterDescription
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t filterType;
    uint8_t mode;
    uint8_t quality;
    uint16_t stageCount;
    const FilterStage* stages;
    float strength;
};

bool FUN_142367030(const FilterDescription* filter, const FilterDescription* other)
{
    const uint16_t count = filter->stageCount;
    if (count != other->stageCount || filter->quality != other->quality ||
        filter->strength != other->strength || filter->mode != other->mode)
    {
        return false;
    }

    for (uint32_t index = 0; index < count; ++index)
    {
        if (!filter->stages[index].Equals(other->stages[index]))
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_142367030

// @f4 0x1423670b0
namespace f4m_1423670b0 {
struct Object
{
    uint8_t unknown000;
    uint8_t unknown001[0x3];
    uint32_t unknown004;
};

bool FUN_1423670b0(const Object* first, const Object* second)
{
    if (first->unknown000 == second->unknown000 && first->unknown004 == second->unknown004)
        return true;
    return false;
}
}   // namespace f4m_1423670b0

// @f4 0x1423670d0
namespace f4m_1423670d0 {
struct ActionKey {
    bool operator==(const ActionKey& other) const { return type == other.type && id == other.id; }
    bool operator!=(const ActionKey& other) const;

    uint8_t type;
    uint32_t id;
};

bool ActionKey::operator!=(const ActionKey& other) const {
    return !(*this == other);
}
}   // namespace f4m_1423670d0

// @f4 0x1423670f0
namespace f4m_1423670f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_1423670f0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423670f0

// @f4 0x142367130
namespace f4m_142367130 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_142367130(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142367130

// @f4 0x142367170
namespace f4m_142367170 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142f00338[];
void FUN_14210ead0(Object*);

Object* FUN_142367170(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142f00338;
    if (value != 0)
    {
        DAT_146577eb0->vf12(value);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142367170

// @f4 0x1423671d0
namespace f4m_1423671d0 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142f00340[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14232efc0(unsigned __int64, Object*);
void FUN_14210ec90(unsigned __int64);
void FUN_142137e00(Object*);

Object* FUN_1423671d0(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f00340;
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_14232efc0(v0, apThis);
	}
	unsigned __int64 v1 = apThis->u30;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	FUN_142137e00(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423671d0

// @f4 0x142367250
namespace f4m_142367250 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp, GradientData::CalcImageSize
// src: PC_PDB_2019 0x142367250

extern "C" float sqrtf(float);
extern "C" double fabs(double);
extern "C" int abs(int);
extern const unsigned DAT_142f002e0[18];

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef unsigned short UInt16;

class Color
{
public:
    union {
        struct { UByte Blue, Green, Red, Alpha; };
        unsigned Raw;
    };
    UByte GetRed() const { return Red; }
    UByte GetGreen() const { return Green; }
    UByte GetBlue() const { return Blue; }
    UByte GetAlpha() const { return Alpha; }
};

class GradientRecord
{
public:
    UByte Ratio;
    Color ColorV;
};

enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};

class GradientData
{
    enum { DefaultImageSize = 64 };
public:
    UInt16 GetRecordCount() const { return RecordCount; }
    unsigned CalcImageSize() const;
private:
    char          pad[16];
    bool          LinearRGB;
    UByte         Type;
    UInt16        RecordCount;
    GradientRecord* pRecords;
    float         FocalRatio;
    const GradientData* pMorphTo;
    static unsigned const ImageSizeTable_unused[1];
};

unsigned GradientData::CalcImageSize() const
{
    unsigned i;
    float maxSlope = 0;
    for (i = 1; i < GetRecordCount(); ++i)
    {
        float slope;
        const GradientRecord& g1 = pRecords[i - 1];
        const GradientRecord& g2 = pRecords[i];
        float dx = (float)g2.Ratio - (float)g1.Ratio;
        if (dx > 0)
        {
            slope = abs((int)g1.ColorV.GetRed()   - (int)g2.ColorV.GetRed())   / dx;
            if (slope > maxSlope) maxSlope = slope;
            slope = abs((int)g1.ColorV.GetGreen() - (int)g2.ColorV.GetGreen()) / dx;
            if (slope > maxSlope) maxSlope = slope;
            slope = abs((int)g1.ColorV.GetBlue()  - (int)g2.ColorV.GetBlue())  / dx;
            if (slope > maxSlope) maxSlope = slope;
            slope = abs((int)g1.ColorV.GetAlpha() - (int)g2.ColorV.GetAlpha()) / dx;
            if (slope > maxSlope) maxSlope = slope;
        }
    }

    if (maxSlope == 0)
        return DefaultImageSize;

    if (LinearRGB)
        maxSlope *= 1.5f;

    if (Type == GradientFocalPoint)
    {
        float r = (float)fabs(FocalRatio);
        if (r > 0.5f)
            maxSlope /= 1.01f - r;
    }

    if (maxSlope < 0)
        maxSlope = 0;

    maxSlope = sqrtf((maxSlope + 0.18f) * 5);
    unsigned idx = (unsigned)maxSlope;

    if (idx >= sizeof(DAT_142f002e0) / sizeof(unsigned))
        idx  = sizeof(DAT_142f002e0) / sizeof(unsigned) - 1;

    return DAT_142f002e0[idx];
}

}}
}   // namespace f4m_142367250

// @f4 0x142367740
namespace f4m_142367740 {
// src: PC_PDB_2019 0x142367740
namespace Scaleform
{
namespace Render
{

struct FocalRadialGradient
{
    float Radius;
    float FocusX;
    float FocusY;
    float Radius2;
    float Multiplier;

    float Calculate(float x, float y) const;
};

float FocalRadialGradient::Calculate(float x, float y) const
{
    float dx = x - FocusX;
    float dy = y - FocusY;
    float cross = FocusY * dx - FocusX * dy;
    float disc = Radius2 * (dx * dx + dy * dy) - cross * cross;
    return Multiplier * (sqrtf(fabs(disc)) + (FocusY * dy + FocusX * dx));
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142367740

// @f4 0x142367cf0
namespace f4m_142367cf0 {
void* FUN_142367cf0(void* value)
{
    return value;
}
}   // namespace f4m_142367cf0

// @f4 0x142367d00
namespace f4m_142367d00 {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float FUN_142367d00(Obj* self) { return self->m_value; }
}   // namespace f4m_142367d00

// @f4 0x142367d10
namespace f4m_142367d10 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_142367d10()
{
    return 0x1;
}
}   // namespace f4m_142367d10

// @f4 0x142367d20
namespace f4m_142367d20 {
struct Getter142367d20 {
    void* f00;
    void* f08;
    unsigned char f10;
    unsigned char value11;
};

unsigned char FUN_142367d20(Getter142367d20* self) {
    return self->value11;
}
}   // namespace f4m_142367d20

// @f4 0x142367d30
namespace f4m_142367d30 {
// src: Scaleform GFx 4.3.28, Render/Render_Gradients.cpp, GradientData::GetHashValue
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern "C" void* memcpy(void* dst, const void* src, UPInt n);

struct ColorStub
{
    UInt32 Raw;
};

class GradientRecord
{
public:
    UByte Ratio;
    ColorStub ColorV;

    unsigned GetHashValue() const
    {
        return Ratio ^ (ColorV.Raw ^ (ColorV.Raw >> 16));
    }
};

enum GradientTypeStub { GradientLinearStub };

class RefCountBaseStub
{
public:
    virtual ~RefCountBaseStub();
    int RefCount;
};

class GradientData : public RefCountBaseStub
{
public:
    UByte Pad0[1];
    UByte Type;
    UInt16 RecordCount;
    GradientRecord* pRecords;
    float FocalRatio;
    bool LinearRGB;
    const GradientData* pMorphTo;

    UPInt GetHashValue(float morphRatio) const;
};

UPInt GradientData::GetHashValue(float morphRatio) const
{
    unsigned i;
    UPInt hashCode = Type;
    for (i = 0; i < RecordCount; i++)
    {
        hashCode ^= pRecords[i].GetHashValue();
    }
    if (pMorphTo)
    {
        UInt32 t;
        memcpy(&t, &morphRatio, 4);
        hashCode ^= (t & 0xFFFF) ^ (t >> 16);
    }
    return hashCode;
}
} // Scaleform
}   // namespace f4m_142367d30

// @f4 0x142367d90
namespace f4m_142367d90 {
// A key of a byte and a 32-bit value.
struct ByteAndValueKey_142367d90
{
	unsigned char m_byte;   // 00
	unsigned int m_value;   // 04

	unsigned int FUN_142367d90() const;
};

// Hash of the key: the value folded with its high half and the byte.
unsigned int ByteAndValueKey_142367d90::FUN_142367d90() const
{
	return (m_value >> 16) ^ m_byte ^ m_value;
}
}   // namespace f4m_142367d90

// @f4 0x142367da0
namespace f4m_142367da0 {
// Returns the fixed value 0x3; what the value means is not known yet.
int FUN_142367da0()
{
    return 0x3;
}
}   // namespace f4m_142367da0

// @f4 0x142367db0
namespace f4m_142367db0 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_142367db0()
{
    return 0x1;
}
}   // namespace f4m_142367db0

// @f4 0x142367dc0
namespace f4m_142367dc0 {
void* FUN_142367dc0(void* value)
{
    return value;
}
}   // namespace f4m_142367dc0

// @f4 0x142367dd0
namespace f4m_142367dd0 {
struct Getter142367dd0 {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void* FUN_142367dd0(Getter142367dd0* self) {
    return self->value18;
}
}   // namespace f4m_142367dd0

// @f4 0x142367de0
namespace f4m_142367de0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword38To0And3CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[14];
    dest[1] = src[15];
    return dest;
}
}   // namespace f4m_142367de0

// @f4 0x142367df0
namespace f4m_142367df0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Load_Acquire (Kernel/SF_Atomic.h:666), Store_Release (Kernel/SF_Atomic.h:719), Load_Acquire (Kernel/SF_Atomic.h:720).
// src: PC_PDB_2019 0x142367df0

namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline T* operator -> () const     { return this->Load_Acquire(); }
    inline operator T* () const        { return this->Load_Acquire(); }
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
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
class TextureManager;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
};
class TextureManagerLocks : public RefCountBase<TextureManagerLocks, StatRender_TextureManager_Mem>
{
public:
    TextureManager* pManager;
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    TextureManager* GetTextureManager() const { return pManagerLocks ? pManagerLocks->pManager : 0; }
protected:
    Ptr<TextureManagerLocks> pManagerLocks;
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
    void    initTexture_NoAddRef(Texture* ptexture);
};
}}
namespace Scaleform { namespace Render {
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
};
class PrimitiveFillManager;
class GradientImage : public Image
{
public:
    virtual Texture*        GetTexture(TextureManager* pmanager);
private:
    PrimitiveFillManager*   pManager;
    Ptr<GradientData>       pData;
    ImageSize               Size;
};
}}
namespace Scaleform { namespace Render {
Texture* GradientImage::GetTexture(TextureManager* pmanager)
{
    if (pTexture && pTexture->GetTextureManager() == pmanager)
    {
        return pTexture;
    }
    if (!pmanager)
        return 0;
    pTexture = 0;
    Texture* ptexture =
        pmanager->CreateTexture(GetFormat(),
                                1,
                                Size,
                                ImageUse_Wrap,
                                this);
    initTexture_NoAddRef(ptexture);
    return ptexture;
}
}}
}   // namespace f4m_142367df0

// @f4 0x142367eb0
namespace f4m_142367eb0 {
// Returns zero.
int FUN_142367eb0() { return 0; }
}   // namespace f4m_142367eb0

// @f4 0x142367ec0
namespace f4m_142367ec0 {
namespace Scaleform {
namespace Render {

class FocalRadialGradient {
public:
    float Radius;
    float FocusX;
    float FocusY;
    float Radius2;
    float Multiplier;

    void Init(float r, float fx, float fy);
};

// src: PC_PDB_2019 0x142367ec0
void FocalRadialGradient::Init(float r, float fx, float fy) {
    Radius = r;
    FocusX = fx;
    FocusY = fy;
    Radius2 = r * r;

    float d = Radius2 - (FocusX * FocusX + FocusY * FocusY);
    if (d == 0.0f) {
        if (FocusX != 0.0f) {
            if (FocusX < 0.0f) {
                FocusX += 1.0f;
            } else {
                FocusX -= 1.0f;
            }
        }
        if (FocusY != 0.0f) {
            if (FocusY < 0.0f) {
                FocusY += 1.0f;
            } else {
                FocusY -= 1.0f;
            }
        }
        d = Radius2 - (FocusX * FocusX + FocusY * FocusY);
    }
    Multiplier = Radius / d;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142367ec0

// @f4 0x142367f90
namespace f4m_142367f90 {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;

namespace Alg {
template <class T>
inline T Lerp(T a, T b, T f) { return (b - a) * f + a; }
}  // namespace Alg

namespace Render {

class Color {
public:
    Color() {}
    Color(const Color& c) : Raw(c.Raw) {}

    static Color Blend(Color c1, Color c2, float f);

    UInt32 Raw;
};

class GradientRecord {
public:
    GradientRecord() {}
    GradientRecord(UByte ratio, Color c) : Ratio(ratio), ColorV(c) {}

    GradientRecord LerpTo(const GradientRecord& r2, float ratio) const;

    UByte Ratio;
    Color ColorV;
};

// src: PC_PDB_2019 0x142367f90
GradientRecord GradientRecord::LerpTo(const GradientRecord& r2, float ratio) const {
    return GradientRecord((UByte)Alg::Lerp<float>(Ratio, r2.Ratio, ratio), Color::Blend(ColorV, r2.ColorV, ratio));
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142367f90
