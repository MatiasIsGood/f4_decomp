// src/f4staging/f4blk_1407d0000_d_f5_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "NiPointer.h"

// @f4 0x1407dd210
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1407dd210 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class BSFixedString;
class NiCamera;
class TESWaterForm;
class TESWorldSpace;
struct Sky;
class BSGeometry;
class NiAVObject;
class TESWaterObject;
class TESWaterReflections;
class TESWaterNormals;
class TESWaterDisplacement;
class BSCullingProcess;
class NiUpdateData;

struct NiFrustum
{
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiUpdateData
{
public:
    float unknown000;
    uint32_t unknown004;
    uint64_t unknown008;
    uint64_t unknown010;
    uint32_t unknown018;
    uint32_t unknown01c;
};

struct WaterGeometryData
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
    uint32_t unk070;
    uint32_t unknown074;
};

class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();
    virtual void unknownVirtual010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual BSGeometry* IsGeometry();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknownVirtual078();
    virtual void unknown080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown160b();
    virtual void SetAppCulled(bool appCulled);
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();

    void Update(NiUpdateData& updateData);
    // Q14: world axes read through by-value accessors
    NiPoint3 GetWorldDirection() const { NiPoint3 kVector; kVector.x = kWorldRow0.x; kVector.y = kWorldRow0.y; kVector.z = kWorldRow0.z; return kVector; }
    NiPoint3 GetWorldUpVector() const { NiPoint3 kVector; kVector.x = kWorldRow1.x; kVector.y = kWorldRow1.y; kVector.z = kWorldRow1.z; return kVector; }
    NiPoint3 GetWorldRightVector() const { NiPoint3 kVector; kVector.x = kWorldRow2.x; kVector.y = kWorldRow2.y; kVector.z = kWorldRow2.z; return kVector; }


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
    NiPoint3 kWorldRow0;
    float unknown07c;
    NiPoint3 kWorldRow1;
    float unknown08c;
    NiPoint3 kWorldRow2;
    float unknown09c;
    NiPoint3 unknown0a0;
    uint32_t unk0ac;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unknown108;
    uint64_t unk110;
    uint64_t unk118;
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    WaterGeometryData* unknown138;
};

class NiCamera : public NiAVObject
{
public:
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    NiFrustum m_kViewFrustum;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
};

class BSCullingProcess
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    const NiCamera* m_pkCamera;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
};

class TESWaterDisplacement : public NiRefObject
{
public:
    unsigned int SetStencilBit();

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint8_t ucFlags;
    uint8_t unk029;
    uint16_t unk02a;
    uint32_t unk02c;
    NiPointer<NiAVObject> spDisplacementGeometry;
};

struct WaterObjectWordFlag
{
    uint64_t unk000;
    uint64_t unk008;
    uint16_t unknown010;
};

struct WaterObjectByteFlag
{
    uint64_t unk000;
    uint64_t unk008;
    uint8_t unknown010;
};

class TESWaterObject : public NiRefObject
{
public:
    uint64_t unk010;
    uint64_t unk018;
    NiAVObject* unknown020;
    NiAVObject* unknown028;
    uint64_t unk030;
    WaterObjectWordFlag* unknown038;
    WaterObjectByteFlag* unknown040;
    TESWaterDisplacement* unknown048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint8_t unknown068;
    uint8_t unk069;
    uint16_t unk06a;
    uint32_t unk06c;
};

class TESWaterReflections : public NiRefObject
{
public:
    bool Update();

    uint16_t usFlags;
    uint16_t unk012;
    uint32_t unk014;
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
};

class TESWaterNormals : public NiRefObject
{
public:
    void Update();

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) const { return reinterpret_cast<T*>(this->data)[index]; }
    unsigned int QSize() const { return this->size; }
    void* QBuffer() { return this->data; }
    unsigned int& QSize() { return this->size; }
    // Q14: own helper that forwards to BSTArrayBase::MoveItems
    void MoveItemsCall(void* buffer, unsigned int index, unsigned int count, unsigned int moveCount, unsigned int itemSize) { MoveItems(buffer, index, count, moveCount, itemSize); }
    void RemoveFast(unsigned int index, unsigned int count);
    // Q14: inline fast-remove used for normals and displacements
    void RemoveFastInline(unsigned int index, unsigned int count)
    {
        unsigned int remaining = this->size - index - count;
        unsigned int moveCount = remaining < count ? remaining : count;
        for (unsigned int i = 0; i < count; ++i)
            reinterpret_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, this->size - moveCount, moveCount, sizeof(T));
        this->size -= count;
    }
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& object);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoMemContext
{
    AutoMemContext(unsigned int context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

    unsigned int previousContext;
};

struct WaterShaderData
{
    uint64_t unk000;
    uint32_t unknown008;
    uint32_t unk00c;
    uint64_t unk010;
    uint64_t unk018;
    uint32_t unk020;
    uint32_t unknown024;
    float unknown028;
    float unknown02c;
    float unknown030;
    uint32_t unk034;
    uint64_t unk038;
    float unknown040;
    uint32_t unk044;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
};

class TESWaterForm
{
public:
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    WaterShaderData Data;
};

class TESWorldSpace
{
public:
    TESWaterForm* GetWaterType() const;
};

struct TESObjectCELL
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint16_t flags040;
    // Q14: sky-lighting cell flag bit (bit 7 of cell flags)
    bool UsesSkyLighting() const { return (flags040 & 0x80) != 0; }
    uint16_t unk042;
    uint32_t unk044;
};

struct NiColor
{
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor operator*(float scale) const { return NiColor(r * scale, g * scale, b * scale); }
    NiColor& operator*=(float scale) { r *= scale; g *= scale; b *= scale; return *this; }
    float r;
    float g;
    float b;
};

// Q14: gamma helper returning the converted colour by value
inline NiColor ToLinear(const NiColor& color)
{
    NiColor result;
    result.r = powf(color.r, 2.2f);
    result.g = powf(color.g, 2.2f);
    result.b = powf(color.b, 2.2f);
    return result;
}

struct Sky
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
    uint64_t unk0a0;
    NiColor kSkyColorA8;
    uint32_t unk0b4;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint32_t unk0f8;
    NiColor kSkyColorFC;
    NiColor kSkyColor108;
    uint32_t unk114;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    float unknown150;
    float unknown154;
    float unknown158;
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;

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
    TESObjectCELL* pInteriorCell;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    Sky* pSky;
};

class ImageSpaceEffectDepthOfField
{
public:
    void DoFog();
    void DoStandard();
};

struct DepthOfFieldHolder
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    ImageSpaceEffectDepthOfField* unknown030;
};

struct ImageSpaceManager
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    DepthOfFieldHolder* unknown018;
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
    uint32_t unk098;
    float unknown09c;
};

class BGSWaterAudio
{
public:
    void SetUnderWater(bool underWater);
};

struct NiColorA
{
    NiColorA() {}
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    NiColorA& operator=(const NiColor& color) { r = color.r; g = color.g; b = color.b; a = 0.0f; return *this; }
    float r;
    float g;
    float b;
    float a;
};

// Q14: gamma helper for NiColorA returning linear colour by value
inline NiColorA ToLinearA(const NiColorA& c)
{
    NiColorA r;
    r.r = powf(c.r, 2.2f);
    r.g = powf(c.g, 2.2f);
    r.b = powf(c.b, 2.2f);
    r.a = c.a;
    return r;
}

// Q14: unpack packed RGB colour and alpha into NiColorA
inline NiColorA MakeColor(unsigned int c, float a)
{
    NiColorA r;
    r.r = (unsigned char)c * (1.0f / 255.0f);
    r.g = (unsigned char)((unsigned short)c >> 8) * (1.0f / 255.0f);
    r.b = (unsigned char)(c >> 16) * (1.0f / 255.0f);
    r.a = a;
    return r;
}

class TESWaterSystem
{
public:
    void UpdateWaterSystem(BSCullingProcess* apCullingProcess);
    void HideAllDisplacementWater();
    void ResetAllStencilBits();
    void UpdateWaterDisplacementGeometry();
    void UpdateWaterDisplacementSimulation();
    bool ComputeWaterVisibility(TESWaterObject* waterObject, const NiPoint3& point, BSCullingProcess* cullingProcess);

    uint64_t unk000;
    BSFixedString* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
    BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator> WaterReflections;
    BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
    BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator> WaterDisplacements;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    TESWaterForm* pCurrentWaterType;
    uint64_t unk098;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    uint8_t unk0a9;
    uint16_t unk0aa;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    uint8_t unknown0b3;
    unsigned int iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    uint8_t unk0bd;
    uint16_t unk0be;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    bool bSkipNextUpdate;
    uint8_t unk109;
    uint16_t unk10a;
    uint32_t unk10c;
    TESObjectCELL* pLastWaterCell;
    BSSpinLock WaterLock;
    NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

extern bool DAT_146721c19;
extern BGSWaterAudio* DAT_145a57a20;
extern bool DAT_146732cf8;
extern unsigned int DAT_14378e3a8;
extern ImageSpaceManager* DAT_1467220e8;
extern TES* DAT_145aa4288;
extern float DAT_146721cd8;
extern unsigned int DAT_146721ccc;
extern NiColorA DAT_146732d00;
extern NiColorA DAT_146732d10;
extern NiColorA DAT_146732d20;
extern NiColorA DAT_146732d30;
extern NiColorA DAT_146732d40;
extern NiColorA DAT_146732d50;
extern NiColorA DAT_146723070;
extern NiColorA DAT_143848ca0;
extern NiColorA DAT_143848cb0;
extern float DAT_146721ba0;

namespace
{
    bool DoesNearFrustumCenterIntersectWaterPlane(const NiCamera& camera, TESWaterForm*& waterForm, float& waterHeight);
}

// src: PC_PDB_2019 0x1407dd210
void TESWaterSystem::UpdateWaterSystem(BSCullingProcess* apCullingProcess)
{
    AutoMemContext memContext(0x22);
    float kNearQuadZ[4];

    iAccumulationCount = 0;
    iGlobalGetWaterGeometryCount = 0;
    const NiPoint3& viewPoint = apCullingProcess->m_pkCamera->unknown0a0;
    if (bSkipNextUpdate)
    {
        bSkipNextUpdate = false;
        return;
    }

    DAT_146721c19 = false;
    if (!bWaterEnabled)
    {
        if (bUnderWater)
            DAT_145a57a20->SetUnderWater(false);
        bUnderWater = false;
        DAT_146732cf8 = false;
        return;
    }

    if (iLastFrameCounter == DAT_14378e3a8 && !bForceWaterUpdate)
        return;
    iLastFrameCounter = DAT_14378e3a8;
    bForceWaterUpdate = false;

    // Q14: BSSpinLock::TryLock written out; the game inlined the try-acquire here
    unsigned long threadId = GetCurrentThreadId();
    bool locked;
    if (WaterLock.owningThread == threadId)
    {
        _InterlockedIncrement((long*)&WaterLock.lockCount);
        locked = true;
    }
    else
    {
        locked = _InterlockedCompareExchange((long*)&WaterLock.lockCount, 1, 0) == 0;
        if (locked)
        {
            WaterLock.owningThread = threadId;
            _mm_mfence();
        }
    }

    if (locked)
    {
        const NiCamera* pCamera = apCullingProcess->m_pkCamera;
        // Q14: frustum reference local, axis copies and in-place scaling order the loads like the game
        const NiFrustum& kFrustum = pCamera->GetViewFrustum();
        NiPoint3 kDir = pCamera->GetWorldDirection();
        NiPoint3 kUp = pCamera->GetWorldUpVector();
        kUp *= kFrustum.m_fTop;
        NiPoint3 kRight = pCamera->GetWorldRightVector();
        kRight *= kFrustum.m_fRight;
        kNearQuadZ[0] = ((kUp + kDir + kRight) * 15.0f + pCamera->unknown0a0).z;
        kNearQuadZ[1] = ((kUp + kDir - kRight) * 15.0f + pCamera->unknown0a0).z;
        kNearQuadZ[2] = ((kDir - kUp + kRight) * 15.0f + pCamera->unknown0a0).z;
        kNearQuadZ[3] = ((kDir - kUp - kRight) * 15.0f + pCamera->unknown0a0).z;

        // Q14: first pair compared before the loop, which keeps the game's compare order
        float minZ = kNearQuadZ[0] < kNearQuadZ[1] ? kNearQuadZ[0] : kNearQuadZ[1];
        for (int i = 2; i < 4; ++i)
            minZ = minZ < kNearQuadZ[i] ? minZ : kNearQuadZ[i];
        float maxZ = kNearQuadZ[0];
        for (int i = 1; i < 4; ++i)
            maxZ = maxZ > kNearQuadZ[i] ? maxZ : kNearQuadZ[i];

        // Q14: depth-of-field pointer read once before the branches
        ImageSpaceEffectDepthOfField* pDepthOfField = DAT_1467220e8->unknown018->unknown030;
        if (minZ == maxZ)
        {
            DAT_146721cd8 = bUnderWater ? 1.0f : 0.0f;
        }
        else if (bUnderWater || bPartiallyUnderWater)
        {
            float factor = (fCameraWaterHeight - minZ) / (maxZ - minZ);
            if (factor > 1.0f)
                factor = 1.0f;
            if (factor < 0.0f)
                DAT_146721cd8 = 0.0f;
            else
                DAT_146721cd8 = factor;
        }
        else
        {
            DAT_146721cd8 = 0.0f;
        }
        if (DAT_146721cd8 == 0.0f)
        {
            DAT_146721ccc = 0;
            pDepthOfField->DoStandard();
        }
        else if (DAT_146721cd8 < 0.5f)
        {
            DAT_146721ccc = 1;
        }
        else if (DAT_146721cd8 < 1.0f)
        {
            DAT_146721ccc = 2;
        }
        else
        {
            DAT_146721ccc = 3;
            pDepthOfField->DoFog();
        }

        // Q14: scope block and reused tmp for the sky colours
        {
            float fMult = DAT_1467220e8->unknown09c;
            TES* pTES = DAT_145aa4288;
            NiColor tmp;
            tmp = ToLinear(pTES->pSky->kSkyColor108);
            tmp *= fMult;
            DAT_146732d00 = tmp;
            tmp = ToLinear(pTES->pSky->kSkyColorFC);
            tmp *= fMult;
            DAT_146732d10 = tmp;
            tmp = ToLinear(pTES->pSky->kSkyColorA8);
            tmp *= fMult;
            DAT_146732d20 = tmp;
        }

        NiColorA color;
        if (DAT_145aa4288->GetWorldSpace() && DAT_145aa4288->GetWorldSpace()->GetWaterType())
        {
            unsigned int colour = DAT_145aa4288->GetWorldSpace()->GetWaterType()->Data.unknown008;
            // Q14: water type fetched again after the colour read
            TESWaterForm* pWaterType = DAT_145aa4288->GetWorldSpace()->GetWaterType();
            DAT_146732d30 = ToLinearA(MakeColor(colour, pWaterType->Data.unknown040));
        }
        else
        {
            DAT_146732d30 = DAT_143848cb0;
        }

        HideAllDisplacementWater();
        ResetAllStencilBits();

        // Q14: scope block so these locals share the game's stack slot
        {
        float waterHeight = FLT_MAX;
        bPartiallyUnderWater = false;
        TESWaterForm* pwaterForm = 0;
        bool bNearFrustum = DoesNearFrustumCenterIntersectWaterPlane(*pCamera, pwaterForm, waterHeight);
        if (bNearFrustum)
        {
            bPartiallyUnderWater = true;
            fCameraWaterHeight = waterHeight;
        }

        if (WaterObjects.QSize() > 0)
        {
            for (int index = (int)WaterObjects.QSize() - 1; index >= 0; --index)
            {
                TESWaterObject* waterObject = WaterObjects[index];
                BSGeometry* geometry = waterObject->unknown020->IsGeometry();
                if (geometry)
                {
                    if (geometry->GetRefCount() == 1)
                    {
                        NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterObjects[index]));
                        WaterObjects.RemoveFast(index, 1);
                    }
                    else
                    {
                        WaterGeometryData* geometryData = geometry->unknown138;
                        geometryData->unknown074 = 0;
                        if (!(waterObject->unknown020->unknown108 & 1) && ComputeWaterVisibility(waterObject, viewPoint, apCullingProcess))
                        {
                            waterObject->unknown068 |= 1;
                            if (waterObject->unknown038 && !bUnderWater)
                                waterObject->unknown038->unknown010 |= 1;
                            if (waterObject->unknown040)
                                waterObject->unknown040->unknown010 |= 1;
                            if (waterObject->unknown048)
                            {
                                unsigned int stencilBit = waterObject->unknown048->SetStencilBit();
                                if (stencilBit)
                                {
                                    waterObject->unknown048->ucFlags |= 1;
                                    geometryData->unknown074 = 1 << stencilBit;
                                }
                            }
                            if (waterObject->unknown028 && !(waterObject->unknown028->unknown108 & 1))
                            {
                                NiUpdateData tmp;
                                tmp.unknown000 = DAT_146721ba0;
                                tmp.unknown008 = 0;
                                tmp.unknown010 = 1;
                                tmp.unknown018 = 0;
                                waterObject->unknown028->Update(tmp);
                            }
                        }
                        else
                        {
                            WaterObjects[index]->unknown068 &= ~1;
                        }
                    }
                }
            }
        }

        if (bNearFrustum && pwaterForm)
        {
            unsigned int colour = pwaterForm->Data.unknown024;
            unsigned char r = (unsigned char)colour;
            unsigned char g = (unsigned char)((unsigned short)colour >> 8);
            unsigned char b = (unsigned char)(colour >> 16);
            color.a = 1.0f;
            color.r = r * (1.0f / 255.0f);
            color.g = g * (1.0f / 255.0f);
            color.b = b * (1.0f / 255.0f);
            DAT_146732d40 = ToLinearA(color);
            color.r = pwaterForm->Data.unknown030;
            color.g = pwaterForm->Data.unknown02c;
            color.b = pwaterForm->Data.unknown028;
            color.a = 0.0f;
            DAT_146732d50 = color;
        }
        else if (bUnderWater && pCurrentWaterType)
        {
            unsigned int colour = pCurrentWaterType->Data.unknown024;
            unsigned char r = (unsigned char)colour;
            unsigned char g = (unsigned char)((unsigned short)colour >> 8);
            unsigned char b = (unsigned char)(colour >> 16);
            color.a = 1.0f;
            color.r = r * (1.0f / 255.0f);
            color.g = g * (1.0f / 255.0f);
            color.b = b * (1.0f / 255.0f);
            DAT_146732d40 = ToLinearA(color);
            color.r = pCurrentWaterType->Data.unknown030;
            color.g = pCurrentWaterType->Data.unknown02c;
            color.b = pCurrentWaterType->Data.unknown028;
            color.a = 0.0f;
            DAT_146732d50 = color;
        }
        }

        iAccumulationCount = 0;
        unsigned int updatedReflections = 0;
        if (WaterReflections.QSize() > 0)
        {
            for (int index = (int)WaterReflections.QSize() - 1; index >= 0; --index)
            {
                TESWaterReflections* reflection = WaterReflections[index];
                unsigned short flags = reflection->usFlags;
                bool stencil = (flags >> 1) & 1;
                if (reflection->GetRefCount() == 1)
                {
                    NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterReflections[index]));
                    WaterReflections.RemoveFast(index, 1);
                }
                else if (stencil)
                {
                    reflection->usFlags = flags | 0x800;
                }
                else
                {
                    if (updatedReflections >= 7)
                        reflection->usFlags = flags | 0x800;
                    if (reflection->Update())
                        ++updatedReflections;
                }
            }
        }

        if (WaterNormals.QSize() > 0)
        {
            for (int index = (int)WaterNormals.QSize() - 1; index >= 0; --index)
            {
                TESWaterNormals* normals = WaterNormals[index];
                if (normals->GetRefCount() == 1)
                {
                    NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterNormals[index]));
                    WaterNormals.RemoveFastInline(index, 1);
                }
                else
                {
                    normals->Update();
                }
            }
        }

        if (WaterDisplacements.QSize() > 0)
        {
            for (int index = (int)WaterDisplacements.QSize() - 1; index >= 0; --index)
            {
                TESWaterDisplacement* displacement = WaterDisplacements[index];
                if (displacement->GetRefCount() == 1)
                {
                    displacement->spDisplacementGeometry->SetAppCulled(true);
                    NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterDisplacements[index]));
                    WaterDisplacements.RemoveFastInline(index, 1);
                }
            }
        }

        UpdateWaterDisplacementGeometry();
        UpdateWaterDisplacementSimulation();
        WaterLock.Unlock();
    }

    TES* tes = DAT_145aa4288;
    if (tes->pInteriorCell && !tes->pInteriorCell->UsesSkyLighting())
    {
        DAT_146723070.r = DAT_143848ca0.r;
        DAT_146723070.g = DAT_143848ca0.g;
        DAT_146723070.b = DAT_143848ca0.b;
        DAT_146723070.a = DAT_143848ca0.a;
    }
    else
    {
        Sky* sky = DAT_145aa4288->pSky;
        DAT_146723070.r = sky->unknown150;
        DAT_146723070.g = sky->unknown154;
        DAT_146723070.b = sky->unknown158;
        DAT_146723070.a = 1.0f;
    }
}
}   // namespace f4m_1407dd210
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
