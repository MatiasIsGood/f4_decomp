// src/f4staging/f4blk_140650000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140655180
namespace f4m_140655180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
    uint8_t pad58[0x30];
    Object4* m88;
    uint8_t pad90[0x2dc];
    int m36c;
    uint8_t pad370[0x24];
    int m394;
    uint8_t pad398[0x88];
    Object2* m420;
    Object3* m428;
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void* vf50(void*);
};

struct Object3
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void* vf50(void*);
};

struct Object4
{
    uint8_t pad0[0x512];
    unsigned char m512;
};

extern void* DAT_1458cee98;
void* FUN_140646710(void*, void*);
void FUN_14064da60(void*, float);
void* FUN_140f0d920(void*, void*);

void FUN_140655180(Object* apArg1, void* apArg2)
{
    if (apArg1->m420 != 0)
    {
        apArg1->m420->vf50(apArg2);
        FUN_140f0d920(DAT_1458cee98, apArg1->m420);
    }
    if (apArg1->m428 != 0)
    {
        apArg1->m428->vf50(apArg2);
        FUN_140f0d920(DAT_1458cee98, apArg1->m428);
    }
    if (apArg1->m88 != 0)
    {
        if (((unsigned int)(apArg1->m36c - 2)) <= 1)
        {
            apArg1->m88->m512 = 1;
            void* weather = apArg1->m50;
            if (weather != 0 || (weather = apArg1->m48) != 0)
            {
                FUN_140646710(apArg1->m88, weather);
            }
        }
    }
    apArg1->m394 &= -0x400001;
    FUN_14064da60(apArg1, 0.0f);
}
}   // namespace f4m_140655180

// @f4 0x140655250
namespace f4m_140655250 {
void FUN_140651ae0(void*);
void FUN_140657800(void*);

void FUN_140655250(void* apArg1)
{
    FUN_140651ae0(apArg1);
    FUN_140657800(apArg1);
}
}   // namespace f4m_140655250

// @f4 0x140655540
namespace f4m_140655540 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140655540 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1459db980;

struct Vol140655540_420_uint64_t
{
    uint8_t pad0[0x420];
    uint64_t volatile f;
};

struct Vol140655540_428_uint64_t
{
    uint8_t pad0[0x428];
    uint64_t volatile f;
};

void FUN_140655540(uint8_t* a0)
{
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = DAT_1459db980;
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x420) == (uint64_t)a0)) {
            t1 = ((Vol140655540_420_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
            if ((t1 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x420) = (uint64_t)0;
                r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                if ((r2 == 0)) {
                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x428);
            if ((t3 == (uint64_t)a0)) {
                t4 = ((Vol140655540_428_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
                if ((t4 != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x428) = (uint64_t)0;
                    r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    if ((r5 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))(t4);
                        return;
                    } else {
                        return;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        }
    } else {
        return;
    }
}
}   // namespace f4m_140655540

// @f4 0x1406555b0
namespace f4m_1406555b0 {
// The singleton that starts the chain.  src: reasoned name
struct WorldRoot {
    uint8_t pad000[0x48];
    void* m_pField48;           // 0x48
};

// The middle object of the chain.  src: reasoned name
struct WorldMiddle {
    uint8_t pad000[0xfc0];
    void* m_pFieldFC0;          // 0xfc0
};

// The object whose payload is returned.  src: reasoned name
struct WorldLeaf {
    uint8_t pad000[0x20];
    void* m_pField20;           // 0x20
};

// The global root of the chain.  src: reasoned name
extern "C" WorldRoot* DAT_1459db980;

// Returns the leaf payload through the world chain, or null.  src: reasoned name
void* FUN_1406555b0()
{
    WorldRoot* root = DAT_1459db980;
    if (!root)
        return 0;

    WorldMiddle* middle = (WorldMiddle*)root->m_pField48;
    if (!middle)
        return 0;

    WorldLeaf* leaf = (WorldLeaf*)middle->m_pFieldFC0;
    return leaf ? leaf->m_pField20 : 0;
}
}   // namespace f4m_1406555b0

// @f4 0x1406555e0
namespace f4m_1406555e0 {
struct Type_1459db980;
struct Type1_48;
struct Type2_fc0;

struct Type_1459db980
{
	char pad00[0x48];
	Type1_48* p48;
};

struct Type1_48
{
	char pad00[0xfc0];
	Type2_fc0* pfc0;
};

struct Type2_fc0
{
	char pad00[0x30];
	unsigned int u30;
};

extern Type_1459db980* DAT_1459db980;

unsigned char FUN_1406555e0()
{
	Type_1459db980* v0 = DAT_1459db980;
	if (v0)
	{
	Type1_48* v1 = v0->p48;
	if (v1)
	{
	Type2_fc0* v2 = v1->pfc0;
	if (v2)
	{
	unsigned int v3 = v2->u30 >> 2;
	if (((unsigned char)(v3) & 1))
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1406555e0

// @f4 0x140655620
namespace f4m_140655620 {
// src: PC_PDB_2019 0x140655620
// void Sky::ClearReferenceEffects() (Shared/Sky/Sky.cpp): detaches the current and the last reference effect from
// their controllers and lets go of them.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* old = m_pObject;
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (ReferenceEffect, reduced)
class ReferenceEffect : public NiRefObject
{
public:
    char unk10[0x30 - 0x10];
    void* pController;   // 30
};

// src: PC_PDB_2019 (Sky, reduced)
class Sky
{
public:
    virtual ~Sky();

    void ClearReferenceEffects();

    char unk008[0x420 - 0x008];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;   // 420
    NiPointer<ReferenceEffect> spLastReferenceEffect;      // 428
};

void Sky::ClearReferenceEffects()
{
    if (spCurrentReferenceEffect) {
        spCurrentReferenceEffect->pController = 0;
        spCurrentReferenceEffect = 0;
    }
    if (spLastReferenceEffect) {
        spLastReferenceEffect->pController = 0;
        spLastReferenceEffect = 0;
    }
}
}   // namespace f4m_140655620

// @f4 0x1406556f0
namespace f4m_1406556f0 {
// A texture; its reference count sits at 0x08.  src: PC_PDB_2019 NiTexture (NiRefObject)
class NiTexture {
public:
    virtual ~NiTexture();

    uint32_t m_uiRefCount;
};

// The shader of a cloud layer.
struct Unknown1406556f0Shader {
    const void* const* vtable;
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
    NiTexture* texture80;
    NiTexture* texture88;
};

// A cloud layer's geometry.  src: PC_PDB_2019 BSGeometry
class BSGeometry {
public:
    virtual ~BSGeometry();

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
    Unknown1406556f0Shader* shaderProperty;
};

// The cloud layers of the sky.  src: PC_PDB_2019 Clouds
class Clouds {
public:
    const void* const* vtable;
    void* pRoot;
    BSGeometry* spClouds[32];
    void* hTransTexture[32];
    NiTexture* spTransTexture[32];
    float pColors[96];
    float fAlpha[32];
    uint16_t usNumLayers;
    bool bForceUpdate;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1406556f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<NiPointer<NiTexture>> on the heap allocator.
struct Unknown1406556f0TextureArray {
    void Add(NiTexture* apTexture)
    {
        Unknown1406556f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiTexture** slot = static_cast<NiTexture**>(allocator.data) + index;
            if (slot) {
                *slot = apTexture;
                if (apTexture) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&apTexture->m_uiRefCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The sky.  src: PC_PDB_2019 Sky
class Sky {
public:
    virtual ~Sky();

    void StoreCloudTextures();

    void* spRoot;
    void* spMoonsRoot;
    void* spAuroraRoot;
    void* hAurora3d;
    void* pExtLightingOverride;
    uint32_t hCurrentRoom;
    uint32_t hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    void* pCurrentClimate;
    void* pCurrentWeather;
    void* pLastWeather;
    void* pDefaultWeather;
    void* pOverrideWeather;
    void* pCurrentRegion;
    void* pAtmosphere;
    void* pStars;
    void* pSun;
    Clouds* pClouds;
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
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    Unknown1406556f0TextureArray cloudTextures;
};

// Keeps a reference to both textures of every cloud layer.  src: PC_PDB_2019 0x1406556f0
void Sky::StoreCloudTextures()
{
    if (pClouds) {
        for (int i = 0; i < pClouds->usNumLayers; ++i) {
            Unknown1406556f0Shader* shader = pClouds->spClouds[i]->shaderProperty;
            cloudTextures.Add(shader->texture80);
            cloudTextures.Add(shader->texture88);
        }
    }
}
}   // namespace f4m_1406556f0

// @f4 0x140655860
namespace f4m_140655860 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiTexture : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { T* p = m_pObject; if (p && AtomicDecrement(&p->m_uiRefCount) == 0) p->DeleteThis(); }
    void Clear() throw()
    {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            if (AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
        }
    }
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* Data() { return (T*)this->data; }
    void Clear()
    {
        if (this->data) {
            T* p = Data();
            uint32_t count = this->size;
            if (count) {
                uint64_t n = count;
                do {
                    p->~T();
                    p++;
                } while (--n);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class Sky {
public:
    void ClearStoredCloudTextures();

    char pad[0x438];
    BSTArrayT<NiPointer<NiTexture>, BSTArrayHeapAllocator> StoredCloudTexturesA;
};

// src: PC_PDB_2019 0x140655860
void Sky::ClearStoredCloudTextures()
{
    for (uint32_t i = 0; i < StoredCloudTexturesA.size; i++)
        StoredCloudTexturesA.Data()[i].Clear();
    StoredCloudTexturesA.Clear();
}
}   // namespace f4m_140655860

// @f4 0x140655920
namespace f4m_140655920 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140655920Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object whose count sits at 0x08.
struct Unknown140655920Object {
    const void* const* vtable;
    uint32_t refCount;
};

// A BSTArray of references to Unknown140655920Object on the heap allocator.
struct Unknown140655920Array {
    void Push(Unknown140655920Object* object)
    {
        Unknown140655920Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140655920Object*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown140655920Object** slot = static_cast<Unknown140655920Object**>(allocator.data) + index;
            if (slot) {
                *slot = object;
                if (object) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The part of an entry that holds two objects.
struct Unknown140655920Data {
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
    Unknown140655920Object* first;
    Unknown140655920Object* second;
};

// An entry of the owner.
struct Unknown140655920Entry {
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    Unknown140655920Data* data;
};

// The owner of the entries: up to 160 entry pointers and their count.
struct Unknown140655920Owner {
    uint64_t unk00;
    uint64_t unk08;
    Unknown140655920Entry* entries[160];
    uint16_t count;
};

// The object returned by FUN_14006b2a0.
struct Unknown140655920Globals {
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    void* unk738;
};

// A singleton whose value at 0x48 is cleared.
struct Unknown140655920Singleton {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

Unknown140655920Globals* FUN_14006b2a0();
float FUN_140d1dae0(void* object);
extern Unknown140655920Singleton* DAT_1458d3300;
extern void* DAT_1458d0ac0;

class Unknown140655920 {
public:
    void FUN_14064c030(uint32_t flag);
    void FUN_14064d320(uint32_t state);
    void FUN_140651ae0();
    void FUN_14064da60(float value);
    void FUN_140655920();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Unknown140655920Owner* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    float unk358;
    float unk35c;
    float unk360;
    uint32_t unk364;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint32_t unk390;
    uint32_t flag0 : 1;
    uint32_t flag1 : 1;
    uint32_t flags : 30;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    Unknown140655920Array objects;
};

// Resets the state, then collects the two objects of every entry of the owner into the array at 0x450.
void Unknown140655920::FUN_140655920()
{
    void* value = FUN_14006b2a0()->unk738;
    FUN_14064c030(0);
    FUN_14064d320(3);
    FUN_140651ae0();
    unk58 = value;
    unk48 = value;
    unk360 = 1.0f;
    unk60 = nullptr;
    unk50 = nullptr;
    DAT_1458d3300->unk48 = nullptr;
    float scale = FUN_140d1dae0(DAT_1458d0ac0);
    unk358 = scale;
    unk35c = scale;
    flag1 = 1;
    flag0 = 0;
    FUN_14064da60(0.0f);
    if (owner) {
        for (int i = 0; i < owner->count; ++i) {
            Unknown140655920Data* data = owner->entries[i]->data;
            objects.Push(data->first);
            objects.Push(data->second);
        }
    }
    FUN_14064c030(1);
}
}   // namespace f4m_140655920

// @f4 0x140655b20
namespace f4m_140655b20 {
// addr: 0x140655b20
// src: PC_PDB_2019 0x140655b20
// src: public symbol name Sky::ClearWorldMapSkyTextures

class NiRefObject_140655b20 {
public:
    virtual ~NiRefObject_140655b20();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (lNewCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140655b20 {
public:
    ~NiPointer_140655b20() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer_140655b20& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiTexture_140655b20 : public NiRefObject_140655b20 {};

template <class T, class Allocator>
class BSTArray_140655b20 : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }

    void Clear() {
        if (this->data) {
            const uint32_t uiCount = this->size;
            if (uiCount) {
                T* pItem = static_cast<T*>(this->data);
                for (uint64_t i = uiCount; i != 0; --i) {
                    pItem->~T();
                    ++pItem;
                }
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }
};

class Sky_140655b20 {
public:
    virtual ~Sky_140655b20();

    void FUN_140655b20();

    void* pUnknown008[134];
    BSTArray_140655b20<NiPointer_140655b20<NiTexture_140655b20>, BSTArrayHeapAllocator> StoredCloudTexturesA;
    BSTArray_140655b20<NiPointer_140655b20<NiTexture_140655b20>, BSTArrayHeapAllocator> StoredWorldMapCloudTexturesA;
};

void Sky_140655b20::FUN_140655b20() {
    for (uint32_t i = 0; i < StoredCloudTexturesA.size; ++i) {
        StoredWorldMapCloudTexturesA[i] = nullptr;
    }
    StoredWorldMapCloudTexturesA.Clear();
}
}   // namespace f4m_140655b20

// @f4 0x140655be0
namespace f4m_140655be0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1459db988;
void FUN_141ac88c0(uint64_t, uint8_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_140656e00(uint64_t);

void FUN_140655be0(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t *destination2;
  int64_t value3;
  int64_t *destination4;
  
  destination4 = *(int64_t **)(argument1 + 0x370);
  if (destination4 != (int64_t *)0x0) {
    do {
      if (*destination4 == 0) break;
      FUN_141ac88c0((uint64_t)(*destination4),(uint8_t)(1));
      value1 = *destination4;
      if (DAT_1438cce00 != 2) {
        FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
      }
      FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
      destination4 = (int64_t *)destination4[1];
    } while (destination4 != (int64_t *)0x0);
    destination2 = *(uint64_t **)(argument1 + 0x370);
    value1 = destination2[1];
    while (value1 != 0) {
      value1 = *(int64_t *)(destination2[1] + 8);
      *(uint64_t *)(destination2[1] + 8) = 0;
      value3 = destination2[1];
      if (value3 != 0) {
        FUN_140656e00((uint64_t)(value3));
        if (DAT_1438cce00 != 2) {
          FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value3),(uint64_t)(0));
      }
      destination2[1] = value1;
    }
    *destination2 = 0;
    DAT_1459db988 = 0;
    if (argument2 != '\0') {
      value1 = *(int64_t *)(argument1 + 0x370);
      if (value1 != 0) {
        FUN_140656e00((uint64_t)(value1));
        if (DAT_1438cce00 != 2) {
          FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
      }
      *(uint64_t *)(argument1 + 0x370) = 0;
    }
  }
  return;
}
}   // namespace f4m_140655be0

// @f4 0x140655e10
namespace f4m_140655e10 {
// Removes the first entry whose id matches the given one from the owner's entry list, moving the last entry
// into the gap.

struct Entry
{
    uint32_t id;
    uint32_t value;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

class EntryOwner
{
public:
    void FUN_140655e10(const uint32_t* key);

    char       unknown_00[0x468];
    EntryArray entries;             // 0x468
};

void EntryOwner::FUN_140655e10(const uint32_t* key)
{
    EntryArray* arr = &entries;
    uint32_t size = arr->size;
    uint32_t found = (uint32_t)-1;
    uint32_t i = 0;
    if (size)
    {
        size_t off = 0;
        do
        {
            if (found != (uint32_t)-1)
                break;
            if (*(uint32_t*)((uint8_t*)entries.data + off) == *key)
                found = i;
            ++i;
            off += 8;
        } while (i < size);
    }
    if (found < entries.size)
    {
        uint32_t count = 1;
        uint32_t avail = size - found - 1;
        if (avail < count)
            count = avail;
        arr->MoveItems(entries.data, found, size - count, count, 8);
        --arr->size;
    }
}
}   // namespace f4m_140655e10

// @f4 0x140655ec0
namespace f4m_140655ec0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData()
    {
        return static_cast<T*>(this->data);
    }

    T& operator[](uint32_t index)
    {
        return GetData()[index];
    }

    uint32_t GetSize() const
    {
        return this->size;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t tail = this->size - index - 1;
        uint32_t moved = tail < 1 ? tail : 1;
        this->MoveItems(this->data, index, this->size - moved, moved, sizeof(T));
        --this->size;
    }
};

class Sky {
public:
    class SkyStaticRefData {
    public:
        uint64_t data;
    };

    virtual ~Sky();

    uint8_t pad008[0x460];
    BSTArray<SkyStaticRefData, BSTArrayHeapAllocator> SkyStaticRefDataA;

    bool UpdateSkyStaticReference(SkyStaticRefData& refData);
    void UpdateSkyStaticReferences();
};

// src: PC_PDB_2019 0x140655ec0
void Sky::UpdateSkyStaticReferences()
{
    for (uint32_t i = 0; i < SkyStaticRefDataA.GetSize(); ++i) {
        SkyStaticRefData& refData = SkyStaticRefDataA[i];
        if (!UpdateSkyStaticReference(refData)) {
            SkyStaticRefDataA.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_140655ec0
