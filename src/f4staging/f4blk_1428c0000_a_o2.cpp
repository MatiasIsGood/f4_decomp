// src/f4staging/f4blk_1428c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x1428ca000
namespace f4m_1428ca000 {
class BSShadowLight;

bool FUN_1428ca000(const BSShadowLight*)
{
    return false;
}
}   // namespace f4m_1428ca000

// @f4 0x1428ca010
namespace f4m_1428ca010 {
class BSShadowLight;

bool FUN_1428ca010(const BSShadowLight*)
{
    return false;
}
}   // namespace f4m_1428ca010

// @f4 0x1428ca020
namespace f4m_1428ca020 {
class BSShadowLight;

bool FUN_1428ca020(const BSShadowLight*)
{
    return true;
}
}   // namespace f4m_1428ca020

// @f4 0x1428ca030
namespace f4m_1428ca030 {
class BSShadowLight;

bool FUN_1428ca030(const BSShadowLight*)
{
    return false;
}
}   // namespace f4m_1428ca030

// @f4 0x1428ca040
namespace f4m_1428ca040 {
class BSShadowLight;

int FUN_1428ca040(const BSShadowLight*)
{
    return 0;
}
}   // namespace f4m_1428ca040

// @f4 0x1428ca050
namespace f4m_1428ca050 {
struct FUN_1428ca050_Struct {
    uint8_t unk000[0x198];
    uint8_t* array;
};

extern "C" void FUN_1428ca050(FUN_1428ca050_Struct* self, uint32_t index, uint8_t* out)
{
    uint8_t* elem = self->array + static_cast<uint64_t>(index) * 0xF0;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(elem));
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x10));
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x20));
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(out), v0);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x10), v1);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x20), v2);
    _mm_store_ps(reinterpret_cast<float*>(out + 0x30), v3);
}
}   // namespace f4m_1428ca050

// @f4 0x1428ca600
namespace f4m_1428ca600 {
// src: PC_PDB_2019 0x1428ca600 (BSShadowDirectionalLight::~BSShadowDirectionalLight, BSShader/BSShadowDirectionalLight.cpp)
// Detaches and deletes the full-frustum culling process, drops the full-frustum camera, deletes the culling process of
// every shadow map, then the BSShadowLight part is destroyed.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiCamera : public NiRefObject
{
};

// src: PC_PDB_2019 (BSCullingProcess, reduced: the destructor is virtual slot 24)
class BSCullingProcess
{
public:
    virtual void Unk00();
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
    virtual ~BSCullingProcess();
};

class BSGeometryListCullingProcess : public BSCullingProcess
{
public:
    char unk08[0x150 - 0x08];
    void* pGeometryList;   // 150
};

// src: PC_PDB_2019 (BSShadowLight shadow map entry, reduced)
struct ShadowMapData
{
    char unk00[0xe0];
    BSCullingProcess* pCullingProcess;   // e0
    char unke8[0xf0 - 0xe8];
};

// src: PC_PDB_2019 (BSShadowLight, reduced)
class BSShadowLight
{
public:
    virtual ~BSShadowLight();

    char unk08[0x190 - 0x08];
    unsigned int uiShadowMapCount;   // 190
    ShadowMapData* pShadowMaps;      // 198
    char unk1a0[0x200 - 0x1a0];
};

class BSShadowDirectionalLight : public BSShadowLight
{
public:
    virtual ~BSShadowDirectionalLight() throw();

    char unk200[0x2c0 - 0x200];
    NiPointer<NiCamera> spFullFrustumCamera;                  // 2c0
    BSGeometryListCullingProcess* pFullFrustumCullProc;       // 2c8
    bool bClipSpacePlanesReady;                               // 2d0
};

BSShadowDirectionalLight::~BSShadowDirectionalLight() throw()
{
    pFullFrustumCullProc->pGeometryList = 0;
    delete pFullFrustumCullProc;
    spFullFrustumCamera = 0;
    for (unsigned int i = 0; i < uiShadowMapCount; ++i)
    {
        delete pShadowMaps[i].pCullingProcess;
        pShadowMaps[i].pCullingProcess = 0;
    }
}
}   // namespace f4m_1428ca600

// @f4 0x1428ca700
namespace f4m_1428ca700 {
class BSShadowDirectionalLight;

void FUN_1428ca700(BSShadowDirectionalLight*)
{
}
}   // namespace f4m_1428ca700

// @f4 0x1428ca710
namespace f4m_1428ca710 {
// src: reasoned layout: one 0xF0-byte shadow cascade of the light
struct ShadowCascade {
    uint8_t unk00[0xf0];
};

// src: RTTI (.?AVBSShadowDirectionalLight@@, a BSShadowLight); fields from this function
struct BSShadowDirectionalLightView {
    void* vtable;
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
    uint32_t cascadeCount;     // 190
    uint32_t unk194;
    ShadowCascade* cascades;   // 198
};

bool FUN_141ccb850();  // whether the shared shadow state needs a reset
void FUN_141ccb8a0();  // resets it
void FUN_1428c9800(BSShadowDirectionalLightView* light, ShadowCascade* cascade);  // renders one cascade

// src: RTTI (slot 10 of BSShadowDirectionalLight's vtable); the function's name is not known. Resets the shared shadow
// state when needed, then handles every cascade whose bit is set in the mask.
void FUN_1428ca710(BSShadowDirectionalLightView* light, uint32_t mask)
{
    if (FUN_141ccb850()) {
        FUN_141ccb8a0();
    }
    for (uint32_t i = 0; i < light->cascadeCount; ++i) {
        if (mask & (1 << i)) {
            FUN_1428c9800(light, &light->cascades[i]);
        }
    }
}
}   // namespace f4m_1428ca710

// @f4 0x1428ca780
namespace f4m_1428ca780 {
int FUN_1428ca780(int handle, int value)
{
    (void)handle;
    return value;
}
}   // namespace f4m_1428ca780

// @f4 0x1428ca790
namespace f4m_1428ca790 {
struct Entry_1428ca790 {
    char pad00[0xc8];
    float value;  // C8
    char padcc[0x24];
};
struct Object_1428ca790 {
    char pad00[0x190];
    uint32_t count;            // 190
    char pad194[4];
    Entry_1428ca790* entries;  // 198
};

// Resets the value of every entry to 0.01.
void FUN_1428ca790(Object_1428ca790* object)
{
    for (uint32_t i = 0; i < object->count; ++i) {
        object->entries[i].value = 0.01f;
    }
}
}   // namespace f4m_1428ca790
