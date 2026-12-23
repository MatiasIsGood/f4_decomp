// src/f4staging/f4blk_142810000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x142811510
namespace f4m_142811510 {
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
namespace BSDeferredDecal {
class BSDFDecal;
}

// src: modding community (NiPointer layout)
template <class T>
class NiPointer {
    T* m_pObject;
};

// src: modding community (scene object layouts)
class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
    unsigned short m_usExtraDataSize;
    unsigned short m_usMaxSize;
};

class NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    unsigned int m_uFlags;
    void* m_pUserData;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

private:

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiNode : public NiAVObject {
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(NiNode) == 0x140, "NiNode layout");

// src: PDB 1.10.155 (light colors)
class NiColor {
public:
    float r;
    float g;
    float b;
};

// src: PDB 1.10.155 (NiColor::BLACK)
extern const NiColor DAT_145c0a048;

// src: PDB 1.10.155 (NiLight color accessors)
class NiLight : public NiAVObject {
public:
    void SetAmbientColor(const NiColor& color)
    {
        m_kAmb = color;
    }

    void SetDiffuseColor(const NiColor& color)
    {
        m_kDiff = color;
    }

private:
    NiColor m_kAmb;
    NiColor m_kDiff;
};

// src: PC_PDB_2019 0x141bc2d70
class NiDirectionalLight : public NiLight {
public:
    NiDirectionalLight() throw();  // Q14: No exception cleanup around construction.
    static void* operator new(size_t) throw()
    {
        // Use the allocation size of the full engine class.
        return MemoryManager::Instance().Allocate(0x190, 16, true);
    }

};

// src: PDB 1.10.155 (BSLight virtual functions)
class BSLight : public NiRefObject {
public:
    BSLight() throw();  // Q14: No exception cleanup around construction.
    static void* operator new(size_t) throw()
    {
        // Use the allocation size of the full engine class.
        return MemoryManager::Instance().Allocate(0x190, 16, true);
    }

    virtual ~BSLight();

    virtual void SetLight(NiLight* apLight);
};

// src: PC_PDB_2019 0x142811510
class ShadowSceneNode : public NiNode {
public:
    void SetCloudSunLight(NiDirectionalLight* apLight);

private:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator> DecalList;
    BSNonReentrantSpinLock DecalListLock;
    BSLight* pSunLight;
    BSLight* pCloudSunLight;
};

// src: PC_PDB_2019 0x142811510
void ShadowSceneNode::SetCloudSunLight(NiDirectionalLight* apLight)
{
    BSLight* oldCloudSunLight = pCloudSunLight;
    if (oldCloudSunLight) {
        delete oldCloudSunLight;
        pCloudSunLight = nullptr;
    }

    // Q14: Keep the existing-light branch separate from the fallback.
    if (apLight) {
        pCloudSunLight = new BSLight();
        pCloudSunLight->SetLight(apLight);
        return;
    }

    apLight = new NiDirectionalLight();
    apLight->SetAmbientColor(DAT_145c0a048);
    apLight->SetDiffuseColor(DAT_145c0a048);

    pCloudSunLight = new BSLight();
    pCloudSunLight->SetLight(apLight);
}
}   // namespace f4m_142811510

// @f4 0x142811650
namespace f4m_142811650 {
// src: PC_PDB_2019 0x142811650 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* FUN_14285a930(uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

void FUN_142811650(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* r0;
    uint8_t* r1;
    if ((*(uint64_t*)(self + 0x210) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x210))))(*(uint64_t*)(self + 0x210), 1);
        *(uint64_t*)(self + 0x210) = (uint64_t)0;
    }
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        r0 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)0x190, 0x10, true);
        if (((uint64_t)r0 != (uint64_t)0)) {
            r1 = FUN_14285a930(r0);
            v0 = r1;
            v1 = r1;
        } else {
            v0 = 0;
            v1 = 0;
        }
        *(uint64_t*)(self + 0x210) = (uint64_t)v1;
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(v1) + 0x10))(v1, a1);
        v2 = v1;
        v3 = a1;
    } else {
        v2 = 0;
        v3 = 0;
    }
}
}   // namespace f4m_142811650

// @f4 0x142811700
namespace f4m_142811700 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiLight;

// src: PC_PDB_2019 (BSLight: its light at 0xb8)
class BSLight
{
public:
    char cLightData[0xb8];
    NiPointer<NiLight> spLight;   // 0xb8
};

// src: PC_PDB_2019 (ShadowSceneNode: the active lights at 0x158, the shadow lights at 0x170)
class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);

    char cNodeData[0x158];
    BSTArray<NiPointer<BSLight> > kActiveLights;   // 0x158
    BSTArray<NiPointer<BSLight> > kShadowLights;   // 0x170
};

// The scene's light (active or shadow-casting) for the light; null when it has none.
// src: PC_PDB_2019 0x142811700
BSLight* ShadowSceneNode::GetLight(NiLight* apLight)
{
    for (BSTArray<NiPointer<BSLight> >::const_iterator it = kActiveLights.begin(), itEnd = kActiveLights.end(); it != itEnd; ++it)
    {
        BSLight* pLight = *it;
        if (pLight && pLight->spLight == apLight)
            return pLight;
    }
    for (BSTArray<NiPointer<BSLight> >::const_iterator it = kShadowLights.begin(), itEnd = kShadowLights.end(); it != itEnd; ++it)
    {
        BSLight* pLight = *it;
        if (pLight && pLight->spLight == apLight)
            return pLight;
    }
    return 0;
}
}   // namespace f4m_142811700

// @f4 0x142811790
namespace f4m_142811790 {
class NiLight;  // src: RTTI

struct SceneLight  // src: reasoned name for the light record stored in the scene array
{
    std::aligned_storage<0xB8, 8>::type precedingFields;
    NiLight* light;
};

struct SceneLights  // src: reasoned name for the owner of the light array
{
    std::aligned_storage<0x1A0, 8>::type precedingFields;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase lights;

    SceneLight* FUN_142811790(const NiLight* light) const;
};

// src: reasoned as a lookup by the underlying light pointer
SceneLight* SceneLights::FUN_142811790(const NiLight* light) const
{
    SceneLight** end = nullptr;
    SceneLight** current = nullptr;
    if (lights.size != 0) {
        current = static_cast<SceneLight**>(allocator.data);
    }
    if (lights.size != 0) {
        end = static_cast<SceneLight**>(allocator.data) + lights.size;
    }

    while (current != end) {
        SceneLight* entry = *current;
        if (entry && entry->light == light) {
            return entry;
        }
        ++current;
    }

    return nullptr;
}
}   // namespace f4m_142811790

// @f4 0x1428117e0
namespace f4m_1428117e0 {
// FUN_1428117e0: returns entry a_index of the pointer array whose data is at +0x158.
// src: reasoned (name unknown)
struct Object_1428117e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    void**   data;  // 158

    void* FUN_1428117e0(uint32_t a_index);
};

void* Object_1428117e0::FUN_1428117e0(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1428117e0

// @f4 0x142811800
namespace f4m_142811800 {
// FUN_142811800: returns entry a_index of the pointer array whose data is at +0x170.
// src: reasoned (name unknown)
struct Object_142811800 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void**   data;  // 170

    void* FUN_142811800(uint32_t a_index);
};

void* Object_142811800::FUN_142811800(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_142811800

// @f4 0x142811820
namespace f4m_142811820 {
// FUN_142811820: returns entry a_index of the pointer array whose data is at +0x188.
// src: reasoned (name unknown)
struct Object_142811820 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    void**   data;  // 188

    void* FUN_142811820(uint32_t a_index);
};

void* Object_142811820::FUN_142811820(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_142811820

// @f4 0x142811c00
namespace f4m_142811c00 {
// ShadowSceneNode::GetActiveLightCount  // src: PDB 1.10.155


struct NiLight;

// A light pointer array: the allocator's block and the element count.
struct LightArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    NiLight** begin() const {
        return base.size == 0 ? 0 : (NiLight**)allocator.data;
    }
    NiLight** end() const {
        return base.size == 0 ? 0 : (NiLight**)allocator.data + base.size;
    }
};

struct NiLight {
    uint8_t pad_00[0x18];
    uint32_t lightType;
    uint8_t pad_1c[0x17c - 0x1c];
    uint8_t disabled;
};

struct ShadowSceneNode {
    uint8_t pad_000[0x158];
    LightArray lights;
};

uint16_t FUN_142811c00(ShadowSceneNode* self)
{
    uint16_t count = 0;
    NiLight** it = self->lights.begin();
    NiLight** end = self->lights.end();
    while (it != end) {
        NiLight* light = *it;
        if (!light || light->lightType == 0xff || light->disabled != 0) {
            ++it;
            continue;
        }
        ++count;
        ++it;
    }
    return count;
}
}   // namespace f4m_142811c00

// @f4 0x142811c60
namespace f4m_142811c60 {
struct Item_142811c60 {
    char pad00[0x1b0];
    uint32_t slot;  // 1B0
};
struct Object_142811c60 {
    char pad00[0x240];
    Item_142811c60** items;  // 240
};

// Sets count slots from first to the item, marking the items they held (other than it) unassigned (0xff).
void FUN_142811c60(Object_142811c60* object, Item_142811c60* item, uint32_t first, uint32_t count)
{
    for (uint32_t i = first; i < first + count; ++i) {
        Item_142811c60* old = object->items[i];
        if (old && old != item) {
            old->slot = 0xFF;
        }
        object->items[i] = item;
    }
}
}   // namespace f4m_142811c60

// @f4 0x142811cc0
namespace f4m_142811cc0 {
// FUN_142811cc0: returns entry a_index of the pointer array whose data is at +0x240.
// src: reasoned (name unknown)
struct Object_142811cc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    void**   data;  // 240

    void* FUN_142811cc0(uint32_t a_index);
};

void* Object_142811cc0::FUN_142811cc0(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_142811cc0

// @f4 0x142811ce0
namespace f4m_142811ce0 {
class BSShadowLight {
public:
    uint8_t unk000[0x1b0];
    uint32_t uiShadowAccumFlags;  // 1B0
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { T* first = 0; if (size) first = static_cast<T*>(data); return first; }
    T* end() { T* last; if (!size) last = 0; else last = static_cast<T*>(data) + size; return last; }
};

class ShadowSceneNode {
public:
    void InvalidateShadowAccumFlags();

    uint8_t unk000[0x240];
    BSTArray<BSShadowLight*, BSTArrayHeapAllocator> lShadowLightAccum;  // 240
};

// Marks every accumulated shadow light's flags invalid and clears the accumulation slots.
// src: PC_PDB_2019 0x142811ce0
void ShadowSceneNode::InvalidateShadowAccumFlags()
{
    for (BSShadowLight*& light : lShadowLightAccum) {
        if (light) {
            light->uiShadowAccumFlags = 0xff;
            light = 0;
        }
    }
}
}   // namespace f4m_142811ce0

// @f4 0x142811d30
namespace f4m_142811d30 {
class BSShadowLight;

struct LightArray_142811d30
{
    BSShadowLight** data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    BSShadowLight** begin() { return size == 0 ? 0 : data; }
    BSShadowLight** end() { return size == 0 ? 0 : data + size; }
};

class ShadowSceneNode
{
public:
    unsigned int GetShadowAccumCount();

    char pad00[0x240];
    LightArray_142811d30 lShadowLightAccum;     // 0x240
};

// src: PC_PDB_2019 0x142811d30
unsigned int ShadowSceneNode::GetShadowAccumCount()
{
    unsigned int count = 0;
    BSShadowLight* previous = 0;
    BSShadowLight** it = lShadowLightAccum.begin();
    BSShadowLight** last = lShadowLightAccum.end();
    for (; it != last; ++it)
    {
        BSShadowLight* light = *it;
        if (light && light != previous)
        {
            ++count;
            previous = light;
        }
    }
    return count;
}
}   // namespace f4m_142811d30

// @f4 0x142811d90
namespace f4m_142811d90 {
class NiLight;

class BSShadowLight
{
public:
    char pad00[0xb8];
    NiLight* pLight;        // 0xb8
};

struct ShadowLightAccum_142811d90
{
    BSShadowLight** data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    BSShadowLight** begin() { return size == 0 ? 0 : data; }
    BSShadowLight** end() { return size == 0 ? 0 : data + size; }
};

class ShadowSceneNode
{
public:
    bool IsShadowLightActive(NiLight* apLight);

    char pad00[0x240];
    ShadowLightAccum_142811d90 lShadowLightAccum;   // 0x240
};

// src: PC_PDB_2019 0x142811d90
bool ShadowSceneNode::IsShadowLightActive(NiLight* apLight)
{
    BSShadowLight** it = lShadowLightAccum.begin();
    BSShadowLight** last = lShadowLightAccum.end();
    for (; it != last; ++it)
    {
        BSShadowLight* light = *it;
        if (light && light->pLight == apLight)
            return true;
    }
    return false;
}
}   // namespace f4m_142811d90

// @f4 0x142811de0
namespace f4m_142811de0 {
// Reasoned: does the work only when given an object.
struct FUN_142811de0_Owner
{
    void FUN_1428138a0(void* object);
    void FUN_142811de0(void* object);
};

void FUN_142811de0_Owner::FUN_142811de0(void* object)
{
    if (object)
        FUN_1428138a0(object);
}
}   // namespace f4m_142811de0

// @f4 0x142811e00
namespace f4m_142811e00 {
// Does nothing (an empty override or callback).
void FUN_142811e00()
{
}
}   // namespace f4m_142811e00

// @f4 0x142811e10
namespace f4m_142811e10 {
void FUN_142811e10(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x238) = 0;
}
}   // namespace f4m_142811e10
