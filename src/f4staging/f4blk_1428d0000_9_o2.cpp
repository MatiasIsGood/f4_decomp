// src/f4staging/f4blk_1428d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1428d9030
namespace f4m_1428d9030 {
class ImageSpaceEffectUpsampleDynamicResolution;

bool FUN_1428d9030(const ImageSpaceEffectUpsampleDynamicResolution*)
{
    return false;
}
}   // namespace f4m_1428d9030

// @f4 0x1428d9110
namespace f4m_1428d9110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d8de0(void*, int);

void* FUN_1428d9110(void* apArg1, int apArg2)
{
    FUN_1428d8de0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428d9110

// @f4 0x1428d9170
namespace f4m_1428d9170 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0x98];
	unsigned char u1b8;
};
extern void* DAT_14309e418[];
void FUN_1428c8150(Object* apThis);
extern void* DAT_14309e4b0[];
extern void* DAT_14309e4c8[];

Object* FUN_1428d9170(Object* apThis)
{
	FUN_1428c8150(apThis);
	apThis->pVtable = DAT_14309e418;
	apThis->u1b8 = 1;
	apThis->pVtable10 = DAT_14309e4b0;
	apThis->pVtable118 = DAT_14309e4c8;
	return apThis;
}
}   // namespace f4m_1428d9170

// @f4 0x1428d91c0
namespace f4m_1428d91c0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
};
extern void* DAT_14309e418[];
extern void* DAT_14309e4b0[];
extern void* DAT_14309e4c8[];
void FUN_1428c8290(Object* apThis);

void FUN_1428d91c0(Object* apThis)
{
	apThis->pVtable = DAT_14309e418;
	apThis->pVtable10 = DAT_14309e4b0;
	apThis->pVtable118 = DAT_14309e4c8;
	FUN_1428c8290(apThis);
}
}   // namespace f4m_1428d91c0

// @f4 0x1428d9200
namespace f4m_1428d9200 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSImagespaceComputeShader (src: RTTI)
struct BSImagespaceComputeShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
    char unknown18[0x100];
    const void* const* vtableImageSpaceEffect;
};

// src: RTTI vtable ??_7BSImagespaceComputeShader@@6B@
extern const void* const DAT_14309e418[];
// src: RTTI vtable ??_7BSImagespaceComputeShader@@6BBSReloadShaderI@@@
extern const void* const DAT_14309e4b0[];
// src: RTTI vtable ??_7BSImagespaceComputeShader@@6BImageSpaceEffect@@@
extern const void* const DAT_14309e4c8[];
void FUN_1428c8290(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSImagespaceComputeShader vtable)
BSImagespaceComputeShader* BSImagespaceComputeShader_ScalarDeletingDestructor(BSImagespaceComputeShader* object, uint32_t flags)
{
    object->vtable = DAT_14309e418;
    object->vtableBSReloadShaderI = DAT_14309e4b0;
    object->vtableImageSpaceEffect = DAT_14309e4c8;
    FUN_1428c8290(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428d9200

// @f4 0x1428d9510
namespace f4m_1428d9510 {
uint64_t FUN_1428c92e0(uint64_t);
class DispatchInterface1428d9510_52 {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1428d9510_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_14309e548[];

uint64_t FUN_1428d9510(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309e548);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value191 + 0x40);
    if (!(value261 == 0)) {
        *reinterpret_cast<uint64_t*>(value191 + 0x40) = 0;
        const uint32_t atomicValue431 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value261 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value261);
            reinterpret_cast<DispatchInterface1428d9510_34*>(value261)->Invoke();
        }
    }
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value551 + 0xe0);
    if (!(value621 == 0)) {
        const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value621);
        reinterpret_cast<DispatchInterface1428d9510_52*>(value621)->Invoke(1);
    }
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    *reinterpret_cast<uint64_t*>(value881 + 0xe0) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x140) = 0;
    return FUN_1428c92e0(arg1);
}
}   // namespace f4m_1428d9510

// @f4 0x1428d95a0
namespace f4m_1428d95a0 {
class NiAVObject;

// src: reasoned. The culling accumulator's renderer; vtable slot 45 registers one object.
class ShadowAccumulator {
public:
    virtual ~ShadowAccumulator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void RegisterObject(NiAVObject* object);
};

// src: reasoned layout. The camera/accumulator pair the light renders through (accumulator at +0x48).
struct ShadowCullingProcess {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    ShadowAccumulator* accumulator;  // 48
};

// src: reasoned layout. One geometry entry of the light's list (32 bytes).
struct ShadowGeometryEntry {
    void* unk00;
    void* unk08;
    NiAVObject* object;  // 10
    uint8_t flags;       // 18
    uint8_t unk19;
    uint16_t unk1A;
    uint32_t unk1C;
};

// src: reasoned layout. The list of geometry the light casts shadows for.
struct ShadowGeometryList {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    ShadowGeometryEntry* entries;  // 168
    void* unk170;
    uint32_t entryCount;           // 178
};

// src: RTTI (.?AVBSShadowFrustumLight@@); fields from this function
class BSShadowFrustumLight {
public:
    virtual ~BSShadowFrustumLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    ShadowCullingProcess* culling;  // 198
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    ShadowGeometryList* geometry;   // 208
};

void FUN_1428c9580(BSShadowFrustumLight* light, ShadowCullingProcess* culling, void* argument);  // the base light's pass

// src: RTTI (slot 9 of BSShadowFrustumLight's vtable) and a reasoned name. With a geometry list, hands every entry not
// flagged as skipped to the accumulator; without one, runs the base light's pass.
void AccumulateShadowGeometry(BSShadowFrustumLight* light, void* argument)
{
    ShadowGeometryList* geometry = light->geometry;
    if (geometry) {
        ShadowAccumulator* accumulator = light->culling->accumulator;
        ShadowGeometryEntry* it = geometry->entryCount == 0 ? 0 : geometry->entries;
        ShadowGeometryEntry* end = geometry->entryCount == 0 ? 0 : geometry->entries + geometry->entryCount;
        for (; it != end; ++it) {
            if (!(it->flags & 1)) {
                accumulator->RegisterObject(it->object);
            }
        }
    } else {
        FUN_1428c9580(light, light->culling, argument);
    }
}
}   // namespace f4m_1428d95a0

// @f4 0x1428d9650
namespace f4m_1428d9650 {
uint64_t FUN_141d31770(uint64_t);
uint64_t FUN_1428c9800(uint64_t, uint64_t);

extern unsigned char DAT_14384fd30[];

uint64_t FUN_1428d9650(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    const uint64_t callResult1 = FUN_141d31770(reinterpret_cast<uintptr_t>(DAT_14384fd30));
    *reinterpret_cast<uint32_t*>(value1 + 0x50) = static_cast<uint32_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    return FUN_1428c9800(arg1, value4);
}
}   // namespace f4m_1428d9650

// @f4 0x1428d96a0
namespace f4m_1428d96a0 {
// src: symbol map
class NiPoint4
{
public:
    void Set(float fx, float fy, float fz, float fw)
    {
        x = fx;
        y = fy;
        z = fz;
        w = fw;
    }
    NiPoint4& operator=(const NiPoint4& p)  // src: PC_PDB_2019 0x140042b20
    {
        Set(p.x, p.y, p.z, p.w);
        return *this;
    }
    float x, y, z, w;
};

// src: symbol map
class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& m)  // src: PC_PDB_2019 0x140042ab0
    {
        for (int i = 0; i < 3; i++)
            entry[i] = m.entry[i];
        return *this;
    }
    NiPoint4 entry[3];
};

// src: symbol map
class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    float m_fOrtho;
};

// src: PC_PDB_2019 0x141ba3be0
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pOwner(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pOwner;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x141ba3be0
class NiAVObject
{
public:
    void Update(NiUpdateData& kData);  // src: PC_PDB_2019 0x141ba3be0
    char pad00[0x30];
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    char pad6c[0x120 - 0x6c];
};

// src: RTTI
class NiLight : public NiAVObject
{
public:
    char pad120[0x138 - 0x120];
    float m_fRadius;
};

// src: PC_PDB_2019 0x141bac520
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);  // src: PC_PDB_2019 0x141bac520
    char pad120[0x40];
    NiFrustum m_kViewFrustum;
};

struct ShadowMapData_1428d96a0
{
    char pad00[0x40];
    NiCamera* pCamera;
};

// src: PC_PDB_2019 0x14285bc60
class BSLight
{
public:
    virtual ~BSLight();  // src: PC_PDB_2019 0x14285aac0
    virtual void Func1();
    virtual void SetLight(NiLight* apLight);  // src: PC_PDB_2019 0x14285bc60
    char pad08[0xb8 - 0x08];
    NiAVObject* spLight;
};

// src: RTTI
class BSShadowLight : public BSLight
{
public:
    char padc0[0x198 - 0xc0];
    ShadowMapData_1428d96a0* pShadowMapData;
    char pad1a0[0x200 - 0x1a0];
};

// src: RTTI
class BSShadowFrustumLight : public BSShadowLight
{
public:
    virtual void SetLight(NiLight* apLight);
    float fNearClip;
    float fFarClip;
    void* pFocusObject;
};

// src: PC_PDB_2019 0x1428d96a0
void BSShadowFrustumLight::SetLight(NiLight* apLight)
{
    BSLight::SetLight(apLight);
    NiCamera* pCamera = pShadowMapData->pCamera;
    NiFrustum kfrustum = pCamera->m_kViewFrustum;
    kfrustum.m_fFar = apLight->m_fRadius;
    kfrustum.m_fNear = fNearClip;
    pCamera->SetViewFrustum(kfrustum);
    pCamera->m_Translate = spLight->m_Translate;
    pCamera->m_Rotate = spLight->m_Rotate;
    NiUpdateData kupdata;
    pCamera->Update(kupdata);
}
}   // namespace f4m_1428d96a0
