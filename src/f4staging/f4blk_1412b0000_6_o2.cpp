// src/f4staging/f4blk_1412b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1412b6690
namespace f4m_1412b6690 {
extern const char DAT_142d8d2b0[];  // "LoadScreen01:0"

extern "C" void FUN_1412b6710(void* pManager, void* apChild, int eLightScheme);
extern "C" void* FUN_141b41d40(void* pString, const char* pValue);
extern "C" void FUN_141b41e60(void* pString);
extern "C" void FUN_1427bc790(void* pObject, int flag, bool bEnable, bool bOther, unsigned int count);
extern "C" void FUN_1428201d0(void* pObject);

// src: PDB 1.10.155
struct UI3DSceneManager {
    char pad[0x88];
    int eLightScheme;
};

struct NiAVObject {
    void** vtable;
};

typedef NiAVObject* (*GetObjectByNameFn)(NiAVObject*, void*);

void FUN_1412b6690(UI3DSceneManager* pManager, NiAVObject* apNewChild)  // src: PDB 1.10.155 UI3DSceneManager::AttachChild
{
    FUN_1412b6710(pManager, apNewChild, pManager->eLightScheme);

    void** vtable = apNewChild->vtable;
    BSFixedString name;
    void* pName = FUN_141b41d40(&name, DAT_142d8d2b0);
    NiAVObject* foundChild = ((GetObjectByNameFn)vtable[0x170 / 8])(apNewChild, pName);
    FUN_141b41e60(&name);

    if (foundChild != nullptr)
    {
        FUN_1427bc790(foundChild, 0x37, true, false, 0x40);
        FUN_1428201d0(foundChild);
    }
}
}   // namespace f4m_1412b6690

// @f4 0x1412b67e0
namespace f4m_1412b67e0 {
// The spin-lock entry point at 0x1400244d0 takes the lock pointer and a thread id.
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t threadId);

// src: RTTI / shared symbol map.  BSGeometry::UpdateShaderProperty().
class BSGeometry {
public:
    unsigned int UpdateShaderProperty();
};

// A render object whose virtual method at vtable slot 0x1e8 applies a geometry.
class RenderObject {
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual void Unk44() = 0;
    virtual void Unk45() = 0;
    virtual void Unk46() = 0;
    virtual void Unk47() = 0;
    virtual void Unk48() = 0;
    virtual void Unk49() = 0;
    virtual void Unk50() = 0;
    virtual void Unk51() = 0;
    virtual void Unk52() = 0;
    virtual void Unk53() = 0;
    virtual void Unk54() = 0;
    virtual void Unk55() = 0;
    virtual void Unk56() = 0;
    virtual void Unk57() = 0;
    virtual void Unk58() = 0;
    virtual void Unk59() = 0;
    virtual void Unk60() = 0;
    virtual void ApplyGeometry(BSGeometry* geometry) = 0;
};

// src: modding community (BSTriShape-derived render state container layout).
struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSSpinLock lock;              // 0x20
    uint64_t unk28;
    RenderObject* objects[8];     // 0x30
};

void FUN_1412b67e0(Owner* self, BSGeometry* geometry, int index)
{
    BSSpinLock* lock = &self->lock;
    FUN_1400244d0(lock, 0);

    geometry->UpdateShaderProperty();

    if (index >= 1 && index <= 7) {
        RenderObject* object = self->objects[index];
        object->ApplyGeometry(geometry);
    }

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1412b67e0

// @f4 0x1412b6870
namespace f4m_1412b6870 {
// src: PC_PDB_2019 0x1412b6870
//
// UI3DSceneManager::PushLightScheme drops the current menu light scheme, refreshes the queued
// lights and pushes the requested scheme, which also stores its colour on the scheme's light.

extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

enum INTERFACE_LIGHT_SCHEME
{
    LIGHT_SCHEME_NONE = 0
};

class BSCullingProcess
{
};

class MenuLight
{
public:
    void ClearLights();

    unsigned char m_reserved[0x60];  // 0x00
    float m_color[3];                // 0x60
};

class ShadowSceneNode
{
public:
    void ProcessQueuedLights(BSCullingProcess* pculling);
};

// The stack of light schemes of the 3D scene; the element count and the heap block come from
// the shared array types.
class LightSchemeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push(INTERFACE_LIGHT_SCHEME scheme)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(INTERFACE_LIGHT_SCHEME));
        if (index != (uint32_t)-1)
        {
            INTERFACE_LIGHT_SCHEME* pitem = (INTERFACE_LIGHT_SCHEME*)data + index;
            if (pitem)
                *pitem = scheme;
        }
    }
};

class UI3DSceneManager
{
public:
    void PushLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);

    unsigned char m_reserved0[8];           // 0x00
    BSCullingProcess* pCullingProcess;      // 0x08
    unsigned char m_reserved1[0x28 - 0x10]; // 0x10
    ShadowSceneNode* pShadowScene;          // 0x28
    MenuLight* Lights[8];                   // 0x30
    MenuLight** ppCurrentLights;            // 0x70
    unsigned char m_reserved2[0x88 - 0x78]; // 0x78
    unsigned int CurrentScheme;             // 0x88
    LightSchemeArray SchemeStack;           // 0x90
};

void UI3DSceneManager::PushLightScheme(INTERFACE_LIGHT_SCHEME aeScheme)
{
    if (CurrentScheme != 0)
    {
        MenuLight* pcurrent = ppCurrentLights[CurrentScheme];
        if (pcurrent)
            pcurrent->ClearLights();
    }

    pShadowScene->ProcessQueuedLights(pCullingProcess);

    MenuLight* plight = Lights[aeScheme];
    plight->m_color[0] = DAT_145c08da0;
    plight->m_color[1] = DAT_145c08da4;
    plight->m_color[2] = DAT_145c08da8;

    SchemeStack.push(aeScheme);
    CurrentScheme = aeScheme;
}
}   // namespace f4m_1412b6870

// @f4 0x1412b6940
namespace f4m_1412b6940 {
enum INTERFACE_LIGHT_SCHEME {
    kLightScheme_None = 0
};

class BSCullingProcess;
struct BSShaderAccumulator;
struct NiCamera;
struct ShadowSceneNode {
    void ProcessQueuedLights(BSCullingProcess* apCullingProcess);
};
struct NiNode;
struct MenuLight {
    void ClearLights();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
    T* data() { return static_cast<T*>(Allocator::data); }
    uint32_t size() const { return BSTArrayBase::size; }
    T& operator[](uint32_t index) { return data()[index]; }

    T* rbegin() {
        if (size() == 0) return 0;
        return &data()[size() - 1];
    }
    T* rend() {
        if (size() == 0) return 0;
        return data() - 1;
    }

    void erase(T* apItem) {
        T* pData = data();
        uint32_t idx = static_cast<uint32_t>(apItem - pData);
        if (BSTArrayBase::size == 1) {
            if (pData) {
                BSTArrayBase::size = 0;
            }
        } else {
            MoveItems(pData, idx, idx + 1, BSTArrayBase::size - idx - 1, sizeof(T));
            --BSTArrayBase::size;
        }
    }

    T& back() { return data()[size() - 1]; }
};

class UI3DSceneManager {
public:
    void PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);

    uint64_t unk00;
    BSCullingProcess* p3dInterfaceCullingProcess;
    BSShaderAccumulator* sp3dInterfaceAccum;
    NiCamera* spUICamera;
    BSSpinLock ScenegraphLock;
    ShadowSceneNode* pShadowNode;
    NiNode* pSchemeParentNodesA[8];
    BSTArray<MenuLight*, BSTArrayHeapAllocator> LightingSchemes;
    INTERFACE_LIGHT_SCHEME eLightScheme;
    uint32_t pad8c;
    BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator> LightSchemeStackA;
};

// src: PC_PDB_2019 0x1412b6940
void UI3DSceneManager::PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme) {
    INTERFACE_LIGHT_SCHEME eNewScheme = kLightScheme_None;

    for (INTERFACE_LIGHT_SCHEME* it = LightSchemeStackA.rbegin(); it != LightSchemeStackA.rend(); --it) {
        if (*it == aeScheme) {
            LightSchemeStackA.erase(it);
            break;
        }
    }

    if (LightSchemeStackA.size() > 0) {
        eNewScheme = LightSchemeStackA.back();
    }

    if (eLightScheme != kLightScheme_None) {
        MenuLight* pLight = LightingSchemes[eLightScheme];
        if (pLight) {
            pLight->ClearLights();
        }
    }

    pShadowNode->ProcessQueuedLights(p3dInterfaceCullingProcess);
    eLightScheme = eNewScheme;
}
}   // namespace f4m_1412b6940

// @f4 0x1412b6bc0
namespace f4m_1412b6bc0 {
// src: PC_PDB_2019 0x1412b6bc0 (declaration types; members are read and written at byte offsets)

extern __m128 DAT_142c5aeb0;
extern __m128 DAT_142c5aec0;
extern __m128 DAT_142c5aed0;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_141ba3be0(uint8_t*, uint8_t*);
void FUN_141bac520(uint8_t*, uint8_t*);

void FUN_1412b6bc0(uint8_t* self)
{
    uint64_t l28[4];
    uint64_t t0;
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;
    float t9;
    __m128 t10;
    __m128 t11;
    uint64_t t12;
    t0 = *(uint64_t*)(self + 0x18);
    if ((t0 != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x60) = *(uint32_t*)(self + 0xc0);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x64) = *(uint32_t*)(self + 0xc4);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x68) = *(uint32_t*)(self + 0xc8);
        t1 = *(float*)(self + 0xdc);
        t2 = *(float*)(self + 0xd8);
        t3 = *(float*)(self + 0xd4);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x30) = *(uint32_t*)(self + 0xd0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x34) = t3;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x38) = t2;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x3c) = t1;
        t4 = *(float*)(self + 0xe4);
        t5 = *(float*)(self + 0xe8);
        t6 = *(float*)(self + 0xec);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x40) = *(uint32_t*)(self + 0xe0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x44) = t4;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x48) = t5;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x4c) = t6;
        t7 = *(float*)(self + 0xf4);
        t8 = *(float*)(self + 0xf8);
        t9 = *(float*)(self + 0xfc);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x50) = *(uint32_t*)(self + 0xf0);
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x54) = t7;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x58) = t8;
        *(float*)((uint8_t*)(uint8_t*)t0 + 0x5c) = t9;
        FUN_141bac520((uint8_t*)t0, (self + 0x100));
        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l28 + 0x18) = 0;
        *(float*)(self + 0xc0) = DAT_145c08da0;
        *(float*)(self + 0xc4) = DAT_145c08da4;
        *(float*)(self + 0xc8) = DAT_145c08da8;
        t10 = DAT_142c5aec0;
        t11 = DAT_142c5aed0;
        *(__m128*)(self + 0xd0) = DAT_142c5aeb0;
        *(__m128*)(self + 0xe0) = t10;
        *(__m128*)(self + 0xf0) = t11;
        t12 = ((uint64_t*)(self + 0x18))[0];
        *(float*)((uint8_t*)l28) = 0.0f;
        FUN_141ba3be0((uint8_t*)t12, ((uint8_t*)l28));
    }
}
}   // namespace f4m_1412b6bc0

// @f4 0x1412b6d20
namespace f4m_1412b6d20 {
struct Object;
struct Arg1;
struct Type2_18;
struct Localm28;

struct Object
{
	char pad00[0x18];
	Type2_18* p18;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type2_18
{
	char pad00[0x60];
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

void FUN_141ba3be0(Type2_18*, void*);

void FUN_1412b6d20(Object* apThis, Arg1* apArg1)
{
	Localm28 kLocalm28;
	Type2_18* v0 = apThis->p18;
	if (v0)
	{
	v0->u60 = apArg1->u0;
	v0->u64 = apArg1->u4;
	unsigned int v1 = apArg1->u8;
	v0->u68 = v1;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 0;
	kLocalm28.u18 = 0;
	kLocalm28.f0 = 0.0f;
	FUN_141ba3be0(v0, &kLocalm28);
	}
}
}   // namespace f4m_1412b6d20

// @f4 0x1412b6d70
namespace f4m_1412b6d70 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class NiUpdateData
{
public:
    float time;
    void* camera;
    void* unk;
    uint32_t flags;
    NiUpdateData() : time(0.0f), camera(0), unk(0), flags(0) {}
};

class NiAVObject
{
public:
    void Update(NiUpdateData& data);
};

class NiCamera : public NiAVObject
{
public:
    bool LookAtWorldPoint(const NiPoint3& akPoint, const NiPoint3& akUp);
};

class UI3DSceneManager
{
public:
    void SetCameraLookAt(const NiPoint3& akPos);

    char pad00[0x18];
    NiCamera* spUICamera;
};

// src: PC_PDB_2019 0x1412b6d70
void UI3DSceneManager::SetCameraLookAt(const NiPoint3& akPos)
{
    if (spUICamera)
    {
        NiPoint3 up(0.0f, 0.0f, 1.0f);
        spUICamera->LookAtWorldPoint(akPos, up);
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace f4m_1412b6d70

// @f4 0x1412b6de0
namespace f4m_1412b6de0 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f, unsigned int auiFlags = 0)
        : fTime(afTime), pCamera(0), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraDataList;
};

class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);

    void* m_pkParent;
    NiTransform m_kLocal;
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class UI3DSceneManager
{
public:
    void SetCameraRotate(const NiMatrix3& akRot);

    void* unk00;
    void* p3dInterfaceCullingProcess;
    void* sp3dInterfaceAccum;
    NiPointer<NiCamera> spUICamera;
};

// src: PC_PDB_2019 0x1412b6de0
void UI3DSceneManager::SetCameraRotate(const NiMatrix3& akRot)
{
    if (spUICamera)
    {
        spUICamera->m_kLocal.m_Rotate = akRot;
        NiUpdateData data;
        spUICamera->Update(data);
    }
}
}   // namespace f4m_1412b6de0

// @f4 0x1412b6e90
namespace f4m_1412b6e90 {
// Gamebryo NiFrustum: the constructor NiFrustum(bool) 0x141bae200 zeroes the six planes and stores bOrtho at 0x18;
// NiCamera::SetViewFrustum 0x141bac520 reads left, right, top, bottom (0x00-0x0C), near (0x10) and far (0x14).
class NiFrustum
{
public:
    NiFrustum(bool bOrtho);

    float fLeft;    // 0x00
    float fRight;   // 0x04
    float fTop;     // 0x08
    float fBottom;  // 0x0C
    float fNear;    // 0x10
    float fFar;     // 0x14
    bool bOrtho;    // 0x18
};

// Gamebryo NiCamera: only the members from the frustum on. SetViewFrustum copies the frustum to 0x160 and raises
// its near plane to fFar / fMaxFarNearRatio (0x180) when that is larger: the largest far/near ratio the camera takes.
class NiCamera
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);

    unsigned char unk00[0x160];    // NiAVObject and the rest of the camera state
    NiFrustum m_kFrustum;          // 0x160
    unsigned char unk17C[4];       // 0x17C
    float fMaxFarNearRatio;        // 0x180
};

// Gamebryo NiPointer<T>: a reference-counted pointer that converts to T*.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The 3D scene the interface renders into (288 bytes). Layout from the PDB up to the camera; the base
// (BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>) keeps its size as an unnamed field until its
// type is in include/.
class UI3DSceneManager
{
public:
    void SetCameraFOV(float afFOV);

    void* unk00;                                 // 0x00  BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>
    void* unk08;                                 // 0x08  BSCullingProcess* p3dInterfaceCullingProcess
    void* unk10;                                 // 0x10  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum
    NiPointer<NiCamera> spUICamera;              // 0x18
};

extern const float DAT_14377c708;    // 15.0: near plane of the interface camera
extern const float DAT_14377c720;    // 15000.0: far plane of the interface camera
extern unsigned int DAT_146541f68;   // the two values whose ratio scales top and bottom (height over width, as
extern unsigned int DAT_146541f6c;   // uPipboyTargetHeight / uPipboyTargetWidth do in SetCameraFrustumForPipboy)
extern const float DAT_143809f40;    // 0.017453292 (DEG_TO_RAD)

// src: PC_PDB_2019 0x1412b6e90
void UI3DSceneManager::SetCameraFOV(float afFOV)
{
    if (spUICamera)
    {
        NiFrustum fr(false);
        NiCamera* pCamera = spUICamera;   // read once: it stays in a register across the calls
        fr.fFar = DAT_14377c720;
        fr.fNear = DAT_14377c708;
        pCamera->fMaxFarNearRatio = fr.fFar / fr.fNear;
        const float fAspect = (float)DAT_146541f6c / (float)DAT_146541f68;
        const float fTan = tanf(afFOV * DAT_143809f40 * 0.15f);
        fr.bOrtho = false;
        fr.fLeft = -(fTan * 0.75f);
        fr.fRight = fTan * 0.75f;
        fr.fBottom = -(fTan * fAspect * 0.75f);
        fr.fTop = fTan * fAspect * 0.75f;
        pCamera->SetViewFrustum(fr);
    }
}
}   // namespace f4m_1412b6e90
