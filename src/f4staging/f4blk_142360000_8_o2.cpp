// src/f4staging/f4blk_142360000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142368000
namespace f4m_142368000 {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = 1.0f;
        this->M[0][1] = 0.0f;
        this->M[0][2] = 0.0f;
        this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f;
        this->M[1][1] = 1.0f;
        this->M[1][2] = 0.0f;
        this->M[1][3] = 0.0f;
    }

    Matrix2x4<T>& SetParlToParl(const T* src, const T* dst);
};

// src: PC_PDB_2019 0x142368000
Matrix2x4<float> LineToMatrix2D(float x1, float y1, float x2, float y2) {
    Matrix2x4<float> m;
    float dx = (x2 - x1) * 0.5f;
    float dy = (y2 - y1) * 0.5f;
    float parl[6];
    parl[0] = x1 - dy;
    parl[1] = y1 + dx;
    parl[2] = x1 + dy;
    parl[3] = y1 - dx;
    parl[4] = x2 + dy;
    parl[5] = y2 - dx;
    float dst[6] = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f };
    m.SetParlToParl(parl, dst);
    return m;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142368000

// @f4 0x1423680f0
namespace f4m_1423680f0 {
struct Localm38;
struct Object;

struct Localm38
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
};

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

void FUN_1421da180(float, void*, void*);

Object* FUN_1423680f0(Object* apThis, float afArg1, float afArg2, float afArg3, float afArg4, float afArg5, float afArg6)
{
	Localm38 kLocalm38;
	kLocalm38.f18 = afArg1;
	kLocalm38.f24 = afArg4;
	apThis->u0 = 0x3f800000;
	apThis->u8 = 0;
	apThis->u10 = 0;
	kLocalm38.f2c = afArg6;
	kLocalm38.f1c = afArg2;
	kLocalm38.f20 = afArg3;
	apThis->u14 = 0x3f800000;
	apThis->u1c = 0;
	kLocalm38.u0 = 0;
	kLocalm38.f28 = afArg5;
	kLocalm38.u8 = 0x3f800000;
	kLocalm38.u10 = 0x3f800000;
	kLocalm38.u14 = 0x3f800000;
	FUN_1421da180(afArg6, &kLocalm38.f18, &kLocalm38);
	return apThis;
}
}   // namespace f4m_1423680f0

// @f4 0x142368190
namespace f4m_142368190 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142368190

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline T       Lerp(T a, T b, T f)
    { return (b - a) * f + a; }
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
     static Color __stdcall Blend    (Color c1, Color c2, float factor);
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
}}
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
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
class GradientRecord
{
public:
    GradientRecord(UByte r, Color c) : Ratio(r), ColorV(c) {}
    UByte   Ratio;
    Color   ColorV;
    GradientRecord LerpTo(const GradientRecord& r2, float ratio) const
    {
        return GradientRecord((UByte)Alg::Lerp((float)Ratio, (float)r2.Ratio, ratio), Color::Blend(ColorV, r2.ColorV, ratio));
    }
};
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
public:
    bool            SetRecordCount(UInt16 count, bool tmpHeap=false);
    UInt16          GetRecordCount() const      { return RecordCount; }
    float           GetFocalRatio() const       { return FocalRatio; }
    GradientType    GetGradientType() const     { return (GradientType)Type; }
    void            SetLerp(const GradientData* data1, const GradientData* data2, float morphRatio);
    const GradientRecord& At(unsigned index) const
    {
        return pRecords[index];
    }
private:
    bool                LinearRGB;
    UByte               Type;
    UInt16              RecordCount;
    GradientRecord*     pRecords;
    float               FocalRatio;
};
}}
namespace Scaleform { namespace Render {
void GradientData::SetLerp(const GradientData* data1, const GradientData* data2, float morphRatio)
{
    Type = (UByte)data1->GetGradientType();
    SetRecordCount(data1->GetRecordCount(), true);
    for(UInt16 i = 0; i < RecordCount; ++i)
        pRecords[i] = data1->At(i).LerpTo(data2->At(i), morphRatio);
    FocalRatio = Alg::Lerp(data1->GetFocalRatio(), data2->GetFocalRatio(), morphRatio);
}
}}
}   // namespace f4m_142368190

// @f4 0x142368290
namespace f4m_142368290 {
uint64_t FUN_1421da180(float, uint64_t, uint64_t);

uint64_t FUN_142368290(uint64_t arg1, uint64_t arg2, float arg3, float arg4, float arg5, float arg6)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
        float value4;
        float value5;
        float value6;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg3;
    localState1.value3 = arg5;
    localState1.value5 = arg5;
    localState1.value6 = arg6;
    localState1.value2 = arg4;
    localState1.value4 = arg4;
    const uint64_t callResult1 = FUN_1421da180(arg6, arg2, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_142368290

// @f4 0x1423682d0
namespace f4m_1423682d0 {
class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void* Alloc(unsigned __int64 size, const int* pAlignment);
    virtual void V11();
    virtual void Free(void* p);
    virtual void V13();
    virtual void* AllocAutoHeap(const void* p, unsigned __int64 size, const int* pAlignment);
};

extern MemoryRouter* DAT_146577eb0;

namespace Scaleform
{
template <class T, int StatType>
class RefCountBase
{
public:
    virtual ~RefCountBase();

    volatile int RefCount;
    int pad0C;
};

namespace Render
{

struct GradientRecord
{
    uint8_t Byte0;
    uint8_t pad1[3];
    uint32_t Dword4;
};

class GradientData : public RefCountBase<GradientData, 257>
{
public:
    bool LinearRGB;               // 10
    uint8_t Type;                 // 11
    uint16_t RecordCount;         // 12
    uint32_t pad14;               // 14
    GradientRecord* pRecords;     // 18
    float FocalRatio;             // 20
    uint32_t pad24;               // 24
    const GradientData* pMorphTo; // 28

    bool SetRecordCount(unsigned short count, bool tmpHeap);
};

// src: PC_PDB_2019 0x1423682d0
bool GradientData::SetRecordCount(unsigned short count, bool tmpHeap)
{
    if (count == RecordCount)
        return true;

    GradientRecord* pNewRecords;
    if (tmpHeap)
    {
        pNewRecords = (GradientRecord*)DAT_146577eb0->Alloc((unsigned __int64)count << 3, 0);
    }
    else
    {
        pNewRecords = (GradientRecord*)DAT_146577eb0->AllocAutoHeap(this, (unsigned __int64)count << 3, 0);
    }

    if (!pNewRecords)
        return false;

    if (pRecords)
    {
        unsigned short oldCount = RecordCount;
        unsigned short copyCount = (count < oldCount) ? count : oldCount;
        unsigned int copyCount32 = copyCount;
        if (copyCount32)
        {
            GradientRecord* pDst = pNewRecords;
            __int64 negBase = -(__int64)pNewRecords;
            unsigned __int64 n = copyCount32;
            do
            {
                GradientRecord* pSrc = (GradientRecord*)((__int64)pRecords + (__int64)pDst + negBase);
                pDst->Byte0 = pSrc->Byte0;
                pDst->Dword4 = pSrc->Dword4;
                ++pDst;
            }
            while (--n);
        }

        DAT_146577eb0->Free(pRecords);
    }

    pRecords = pNewRecords;
    RecordCount = count;
    return true;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1423682d0

// @f4 0x1423683d0
namespace f4m_1423683d0 {
extern "C" float FUN_142936d92(float base, float exponent);
extern "C" float FUN_142937a44(float value);

static inline int64_t convertChannel_1423683d0(uint8_t value, float gamma)
{
    float normalized = (float)value / 255.0f;
    float corrected = FUN_142936d92(normalized, gamma) * 65535.0f + 0.5f;
    return (int64_t)FUN_142937a44(corrected);
}

uint16_t* FUN_1423683d0(uint16_t* dst, const uint8_t* src, float gamma)
{
    uint8_t first = src[2];
    uint16_t alpha = src[3];
    dst[0] = (uint16_t)convertChannel_1423683d0(first, gamma);
    dst[1] = (uint16_t)convertChannel_1423683d0(src[1], gamma);
    dst[2] = (uint16_t)convertChannel_1423683d0(src[0], gamma);
    dst[3] = (alpha << 8) | alpha;
    return dst;
}
}   // namespace f4m_1423683d0

// @f4 0x1423684d0
namespace f4m_1423684d0 {
// The input scale.  src: reasoned name
extern "C" float DAT_142c75d78;

// The output scale.  src: reasoned name
extern "C" float DAT_142c4c1a0;

// The rounding offset.  src: reasoned name
extern "C" float DAT_142c4b1a0;

// Raises the base to the exponent.  src: CRT
extern "C" float powf(float aBase, float aExponent);

// Rounds down.  src: CRT
extern "C" float floorf(float aValue);

// Scales the byte through the power curve.
// src: reasoned name
long long FUN_1423684d0(unsigned char a1, float a2)
{
    float v = (float)a1 / DAT_142c75d78;
    float p = powf(v, a2);
    return (long long)floorf(p * DAT_142c4c1a0 + DAT_142c4b1a0);
}
}   // namespace f4m_1423684d0

// @f4 0x142368510
namespace f4m_142368510 {
// The input scale.  src: reasoned name
extern "C" float DAT_142c75d78;

// The output scale.  src: reasoned name
extern "C" float DAT_142c4c1a0;

// The rounding offset.  src: reasoned name
extern "C" float DAT_142c4b1a0;

// Raises the base to the exponent.  src: CRT
extern "C" float powf(float aBase, float aExponent);

// Rounds down.  src: CRT
extern "C" float floorf(float aValue);

// Scales the byte through the power curve.
// src: reasoned name
long long FUN_142368510(unsigned short a1, float a2)
{
    float v = (float)a1 / DAT_142c4c1a0;
    float p = powf(v, a2);
    return (long long)floorf(p * DAT_142c75d78 + DAT_142c4b1a0);
}
}   // namespace f4m_142368510

// @f4 0x142368550
namespace f4m_142368550 {
void FUN_142368550(char *argument1,uint16_t *argument2,uint16_t *argument3,int argument4,uint32_t argument5)



{

  argument5 = argument5 | argument5 << 8;

  *argument1 = (char)((int)(((uint32_t)*argument3 - (uint32_t)*argument2) * argument4) / (int)argument5) +

             (char)*argument2;

  argument1[1] = (char)((int)(((uint32_t)argument3[1] - (uint32_t)argument2[1]) * argument4) / (int)argument5) +

               (char)argument2[1];

  argument1[2] = (char)((int)(((uint32_t)argument3[2] - (uint32_t)argument2[2]) * argument4) / (int)argument5) +

               (char)argument2[2];

  argument1[3] = (char)((int)(((uint32_t)argument3[3] - (uint32_t)argument2[3]) * argument4) / (int)argument5) +

               (char)argument2[3];

  return;

}
}   // namespace f4m_142368550
