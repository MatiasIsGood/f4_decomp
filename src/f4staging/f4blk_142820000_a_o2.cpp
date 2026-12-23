// src/f4staging/f4blk_142820000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14282a020
namespace f4m_14282a020 {
struct LandscapeMaterial {
    char data[0x190];
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned int*);
extern LandscapeMaterial* FUN_142829c20(void*);

LandscapeMaterial* FUN_14282a020(const LandscapeMaterial*)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(sizeof(LandscapeMaterial), 0, false);
    if (memory)
        return FUN_142829c20(memory);
    return NULL;
}
}   // namespace f4m_14282a020

// @f4 0x14282a080
namespace f4m_14282a080 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        unsigned int uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }
    long m_uiRefCount;
};

class NiTexture : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    T *m_pObject;
    NiPointer &operator=(const NiPointer &ptr) {
        T *pOld = m_pObject;
        T *pNew = ptr.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiColorA {
public:
    float r, g, b, a;
};

class BSShaderMaterial {
public:
    virtual void CopyMembers(const BSShaderMaterial *apSource);
    char pad[0xc0 - 8];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
};

extern void FUN_142825c70(BSLightingShaderMaterialBase *self, const BSShaderMaterial *apSource);

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase {
public:
    bool bLandscape_WetnessControl_UseScreenSpaceReflections[3];
    float fLandscape_WetnessControl_SpecScale[3];
    float fLandscape_WetnessControl_SpecPowerScale[3];
    float fLandscape_WetnessControl_SpecMin[3];
    float fLandscape_WetnessControl_EnvMapScale[3];
    float fLandscape_WetnessControl_FresnelPower[3];
    float fLandscape_WetnessControl_Metalness[3];
    unsigned int uiNumLandscapeTextures;
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];
    NiPointer<NiTexture> spLandscapeNormalTexture[3];
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];
    NiPointer<NiTexture> spLandscapeLODBlendTexture;
    NiPointer<NiTexture> spLandscapeNoiseTexture;
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;
    NiColorA kLandBlendParams;
    float fTerrainTexOffsetX;
    float fTerrainTexOffsetY;
    float fTerrainTexFade;

    virtual void CopyMembers(const BSShaderMaterial *apSource);
};

// src: PC_PDB_2019 0x14282a080
void BSLightingShaderMaterialLandscape::CopyMembers(const BSShaderMaterial *apSource) {
    FUN_142825c70(this, apSource);
    const BSLightingShaderMaterialLandscape *pSource = static_cast<const BSLightingShaderMaterialLandscape *>(apSource);
    for (unsigned int i = 0; i < 3; ++i) {
        spLandscapeDiffuseTexture[i] = pSource->spLandscapeDiffuseTexture[i];
        spLandscapeNormalTexture[i] = pSource->spLandscapeNormalTexture[i];
        spLandscapeSmoothSpecTexture[i] = pSource->spLandscapeSmoothSpecTexture[i];
    }
    spLandscapeLODBlendTexture = pSource->spLandscapeLODBlendTexture;
    spLandscapeNoiseTexture = pSource->spLandscapeNoiseTexture;
    kLandBlendParams = pSource->kLandBlendParams;
    fTerrainTexOffsetX = pSource->fTerrainTexOffsetX;
    fTerrainTexOffsetY = pSource->fTerrainTexOffsetY;
    fTerrainTexFade = pSource->fTerrainTexFade;
    uiNumLandscapeTextures = pSource->uiNumLandscapeTextures;
}
}   // namespace f4m_14282a080

// @f4 0x14282a240
namespace f4m_14282a240 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x128];
    unsigned char m128; // +0x128
    uint8_t pad129[0x2f];
    Object6* m158; // +0x158
    Object7* m160; // +0x160
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
    uint8_t pad20[0x10];
    Object5* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_1428266e0(void*);

void FUN_14282a240(Object* apArg1)
{
    FUN_1428266e0(apArg1);
    Object2* cur = (Object2*)&apArg1->m128;
    __int64 cur2 = 3;
    do
    {
        if ((((Object2*)((uint8_t*)cur - 0x18))->m0) != 0)
        {
            Object3* value3 = ((Object2*)((uint8_t*)cur - 0x18))->m0;
            ((Object2*)((uint8_t*)cur - 0x18))->m0 = 0;
            long count0 = _InterlockedDecrement((long*)&value3->m8);
            if (count0 == 0)
            {
                value3->vf1();
            }
        }
        if ((((Object2*)((uint8_t*)cur - 0x18))->m18) != 0)
        {
            Object4* value4 = ((Object2*)((uint8_t*)cur - 0x18))->m18;
            ((Object2*)((uint8_t*)cur - 0x18))->m18 = 0;
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf1();
            }
        }
        if ((((Object2*)((uint8_t*)cur - 0x18))->m30) != 0)
        {
            Object5* value5 = ((Object2*)((uint8_t*)cur - 0x18))->m30;
            ((Object2*)((uint8_t*)cur - 0x18))->m30 = 0;
            if (_InterlockedDecrement((long*)&value5->m8) == 0)
            {
                value5->vf1();
            }
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    if (apArg1->m158 != 0)
    {
        Object6* value6 = apArg1->m158;
        apArg1->m158 = 0;
        if (_InterlockedDecrement((long*)&value6->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m160 != 0)
    {
        Object7* value7 = apArg1->m160;
        apArg1->m160 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
}
}   // namespace f4m_14282a240

// @f4 0x14282a320
namespace f4m_14282a320 {
// Lists a landscape material's textures into the array and returns how many it wrote: the base material's four,
// then per landscape layer its diffuse and normal texture (and the smooth/spec texture where the normal texture is
// set), then the LOD blend, noise and detail normal textures; empty slots are skipped.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiTexture)
class NiTexture;

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (BSLightingShaderMaterialLandscape); the members as F4SE 0.6.23 NiMaterials.h names them, at the offsets
// this build uses (the landscape members sit 0x20 lower than F4SE's comments).
class BSLightingShaderMaterialLandscape
{
public:
    uint32_t FUN_14282a320(NiTexture** textures) const;

    uint8_t unknown000[0x48];
    NiPointer<NiTexture> spDiffuseTexture;                    // 48
    NiPointer<NiTexture> spNormalTexture;                     // 50
    NiPointer<NiTexture> spRimSoftLightingTexture;            // 58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;         // 60
    uint8_t unknown068[0xA4];
    uint32_t uiNumLandscapeTextures;                          // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];        // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];         // 128
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];     // 140
    NiPointer<NiTexture> spLandscapeLODBlendTexture;          // 158
    NiPointer<NiTexture> spLandscapeNoiseTexture;             // 160
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;      // 168
};

uint32_t BSLightingShaderMaterialLandscape::FUN_14282a320(NiTexture** textures) const
{
    uint32_t count = 0;
    if (spDiffuseTexture.get()) {
        textures[count++] = spDiffuseTexture.get();
    }
    if (spNormalTexture.get()) {
        textures[count++] = spNormalTexture.get();
    }
    if (spRimSoftLightingTexture.get()) {
        textures[count++] = spRimSoftLightingTexture.get();
    }
    if (spSmoothnessSpecMaskTexture.get()) {
        textures[count++] = spSmoothnessSpecMaskTexture.get();
    }
    for (uint32_t i = 0; i < uiNumLandscapeTextures; ++i) {
        if (spLandscapeDiffuseTexture[i].get()) {
            textures[count++] = spLandscapeDiffuseTexture[i].get();
        }
        if (spLandscapeNormalTexture[i].get()) {
            textures[count++] = spLandscapeNormalTexture[i].get();
        }
        if (spLandscapeNormalTexture[i].get()) {
            textures[count++] = spLandscapeSmoothSpecTexture[i].get();
        }
    }
    if (spLandscapeLODBlendTexture.get()) {
        textures[count++] = spLandscapeLODBlendTexture.get();
    }
    if (spLandscapeNoiseTexture.get()) {
        textures[count++] = spLandscapeNoiseTexture.get();
    }
    if (spLandscapeDetailNormalTexture.get()) {
        textures[count++] = spLandscapeDetailNormalTexture.get();
    }
    return count;
}
}   // namespace f4m_14282a320

// @f4 0x14282a420
namespace f4m_14282a420 {
int FUN_14282a420(void* self) { return 19; }
}   // namespace f4m_14282a420

// @f4 0x14282a430
namespace f4m_14282a430 {
extern float DAT_1438c7c80;
extern float DAT_1438c7c84;
extern float DAT_1438c7c88;
extern float DAT_1438c7c8c;
extern float DAT_1438c7c90;
extern float DAT_1438c7c94;
extern uint8_t DAT_1438c7ca0;
extern float DAT_1438c7cb8;
extern float DAT_1438c7cd0;
extern float DAT_1438c7ce8;
extern float DAT_1438c7d00;
extern float DAT_1438c7d18;
extern float DAT_1438c7d30;
extern uint8_t DAT_146722da1;

uint32_t FUN_14282a430()
{
    DAT_146722da1 = DAT_1438c7ca0;
    DAT_1438c7c80 = DAT_1438c7cb8;
    DAT_1438c7c84 = DAT_1438c7cd0;
    DAT_1438c7c88 = DAT_1438c7ce8;
    DAT_1438c7c8c = DAT_1438c7d00;
    DAT_1438c7c90 = DAT_1438c7d18;
    DAT_1438c7c94 = DAT_1438c7d30;
    return DAT_1438c7ca0;
}
}   // namespace f4m_14282a430

// @f4 0x14282a4b0
namespace f4m_14282a4b0 {
// Gamebryo NiRefObject: vtable then the reference count.
class NiRefObject
{
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }

    uint32_t m_uiRefCount;      // 0x08
};

class NiTexture : public NiRefObject
{
};

// Gamebryo NiPointer (src: Gamebryo SDK).
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject)
    {
        T* object = ptr.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }

    T* m_pObject;
};

extern NiPointer<NiTexture> DAT_146542000;     // default texture
extern NiPointer<NiTexture> DAT_146541ff8;     // default (normal) texture

// Stand-in for BSLightingShaderMaterialBase; its constructor is FUN_142825a00.
class BSLightingShaderMaterialBase_FUN_142825a00
{
public:
    BSLightingShaderMaterialBase_FUN_142825a00();
    virtual ~BSLightingShaderMaterialBase_FUN_142825a00();

    char pad008[0xC0 - 0x8];
};

// src: RTTI (class name)
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase_FUN_142825a00
{
public:
    BSLightingShaderMaterialLODLandscape();
    virtual ~BSLightingShaderMaterialLODLandscape();

    NiPointer<NiTexture> spParentDiffuseTexture;    // 0xC0
    NiPointer<NiTexture> spParentNormalTexture;     // 0xC8
    NiPointer<NiTexture> spLandscapeNoiseTexture;   // 0xD0
    uint64_t valueD8;                               // 0xD8
    uint64_t valueE0;                               // 0xE0
    uint32_t valueE8;                               // 0xE8
};

BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape()
    : spParentDiffuseTexture(DAT_146542000),
      spParentNormalTexture(DAT_146541ff8),
      spLandscapeNoiseTexture(DAT_146541ff8),
      valueD8(0),
      valueE0(0),
      valueE8(0)
{
}
}   // namespace f4m_14282a4b0

// @f4 0x14282a560
namespace f4m_14282a560 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy FUN_142825c70 copies the words at +0xc to +0x2c (through FUN_14283ad60), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void FUN_142825c70(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialLODLandscape@@6B@ at DAT_1430964a8, the vtable this teardown installs).
extern void* DAT_1430964a8;

// A BSLightingShaderMaterialLODLandscape: the base material part (torn down by FUN_142825b50), then four counted
// texture pointers at +0xc0 to +0xd8.
struct LODLandscapeMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0
	NiPointer<NiRefObject> m_objectD8;  // d8

	void FUN_14282a560();
	void FUN_142825b50();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0, +0xc8, +0xd0 to null, runs
// the four pointers' destructors last to first, then the base part's teardown.
void LODLandscapeMaterial::FUN_14282a560()
{
	m_unk00 = &DAT_1430964a8;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
	m_objectD8.Release();
	m_objectD0.Release();
	m_objectC8.Release();
	m_objectC0.Release();
	FUN_142825b50();
}
}   // namespace f4m_14282a560

// @f4 0x14282a660
namespace f4m_14282a660 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned int alignment, bool aligned);

// src: RTTI (the vtable this method sits in, slot 1)
class BSLightingShaderMaterialLODLandscape
{
public:
    BSLightingShaderMaterialLODLandscape* FUN_14282a4b0();
    virtual ~BSLightingShaderMaterialLODLandscape();
    virtual BSLightingShaderMaterialLODLandscape* FUN_14282a660();
};

// Creates a new, default material of this type from the engine heap.
BSLightingShaderMaterialLODLandscape* BSLightingShaderMaterialLODLandscape::FUN_14282a660()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xf0, 0, false);
    if (memory)
        return ((BSLightingShaderMaterialLODLandscape*)memory)->FUN_14282a4b0();
    return 0;
}
}   // namespace f4m_14282a660

// @f4 0x14282a6c0
namespace f4m_14282a6c0 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) { return count == 0; }

    long refCount;
};

class NiTexture : public NiRefObject {};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = object;
        T* replacement = other.object;
        if (previous != replacement) {
            if (replacement) {
                replacement->IncRefCount();
            }
            object = replacement;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create();
    virtual void CopyMembers(const BSShaderMaterial* other);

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

// The base of the lighting materials; its part of the copy is FUN_142825c70.
class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    void FUN_142825c70(const BSShaderMaterial* other);
};

// The material of distant landscape.  src: RTTI; member names from the modding community
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
    virtual void FUN_14282a6c0(const BSShaderMaterial* other);

    NiPointer<NiTexture> parentDiffuseTexture;
    NiPointer<NiTexture> parentNormalTexture;
    NiPointer<NiTexture> landscapeNoiseTexture;
    NiPointer<NiTexture> landscapeDetailTexture;
    float terrainTexOffsetX;
    float terrainTexOffsetY;
    float terrainTexFade;
};

// Copies the other material into this one: the base's part, then the landscape textures and the texture placement.
void BSLightingShaderMaterialLODLandscape::FUN_14282a6c0(const BSShaderMaterial* other)
{
    FUN_142825c70(other);

    const BSLightingShaderMaterialLODLandscape* source = static_cast<const BSLightingShaderMaterialLODLandscape*>(other);
    parentDiffuseTexture = source->parentDiffuseTexture;
    parentNormalTexture = source->parentNormalTexture;
    landscapeNoiseTexture = source->landscapeNoiseTexture;
    terrainTexOffsetX = source->terrainTexOffsetX;
    terrainTexOffsetY = source->terrainTexOffsetY;
    terrainTexFade = source->terrainTexFade;
}
}   // namespace f4m_14282a6c0

// @f4 0x14282a7b0
namespace f4m_14282a7b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy FUN_142825c70 copies the words at +0xc to +0x2c (through FUN_14283ad60), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void FUN_142825c70(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with three counted pointers at +0xc0, +0xc8 and +0xd0; FUN_1428266e0 resets the base part.
struct CountedResetC0D0 : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void FUN_1428266e0();
	void FUN_14282a7b0();
};

// Resets the base part through FUN_1428266e0, then sets each counted pointer at +0xc0, +0xc8, +0xd0 to null,
// releasing what it held (store before release).
void CountedResetC0D0::FUN_14282a7b0()
{
	FUN_1428266e0();
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
}
}   // namespace f4m_14282a7b0

// @f4 0x14282a840
namespace f4m_14282a840 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialLODLandscape@@)
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* parentDiffuseTexture;  // C0
    NiSourceTexture* parentNormalTexture;  // C8
    NiSourceTexture* landscapeNoiseTexture;  // D0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the landscape noise map and the parent diffuse and normal maps, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialLODLandscape* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->landscapeNoiseTexture) {
        textures[count++] = material->landscapeNoiseTexture;
    }
    if (material->parentDiffuseTexture) {
        textures[count++] = material->parentDiffuseTexture;
    }
    if (material->parentNormalTexture) {
        textures[count++] = material->parentNormalTexture;
    }
    return count;
}
}   // namespace f4m_14282a840

// @f4 0x14282a8e0
namespace f4m_14282a8e0 {
int FUN_14282a8e0(void* self) { return 18; }
}   // namespace f4m_14282a8e0

// @f4 0x14282a8f0
namespace f4m_14282a8f0 {
struct SnowMaterial
{
    const void* dispatch;
    uint8_t baseMaterial[0xb8];
    uint32_t snowParameters[4];
};

extern const void* DAT_143096548[];
extern uint32_t DAT_143848ca0;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;
void FUN_142825a00(SnowMaterial* material);

SnowMaterial* FUN_14282a8f0(SnowMaterial* material)
{
    FUN_142825a00(material);
    material->dispatch = DAT_143096548;
    material->snowParameters[0] = DAT_143848ca0;
    material->snowParameters[1] = DAT_143848ca4;
    material->snowParameters[2] = DAT_143848ca8;
    material->snowParameters[3] = DAT_143848cac;
    return material;
}
}   // namespace f4m_14282a8f0

// @f4 0x14282a950
namespace f4m_14282a950 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: modding community (NiColorA)
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

extern NiColorA DAT_143848ca0; // the default snow spark colour

class BSLightingShaderMaterialSnow;
void FUN_142825a00(BSLightingShaderMaterialSnow* material) throw(); // base class constructor

// src: RTTI
class BSLightingShaderMaterialSnow
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and the colour.
    BSLightingShaderMaterialSnow() : sparkleColor(DAT_143848ca0) {}
    virtual void unk00();
    virtual BSLightingShaderMaterialSnow* Create(); // slot 1

    uint8_t  unk08[0xB8];
    NiColorA sparkleColor; // 0xC0
};

// Virtual slot 1: creates a new snow material.
BSLightingShaderMaterialSnow* BSLightingShaderMaterialSnow::Create()
{
    BSLightingShaderMaterialSnow* material =
        static_cast<BSLightingShaderMaterialSnow*>(FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(BSLightingShaderMaterialSnow), 0, false));
    if (material)
    {
        FUN_142825a00(material);
        material->BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow();
        return material;
    }
    return NULL;
}
}   // namespace f4m_14282a950

// @f4 0x14282a9f0
namespace f4m_14282a9f0 {
// FUN_14282a9f0: BSLightingShaderMaterialSnow, virtual function slot 2 (copy from another
// material): copies the base material data, then the snow sparkle parameters.

class BSLightingShaderMaterialSnow
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void FUN_14282a9f0(const BSLightingShaderMaterialSnow* a_other);

    void FUN_142825c70(const BSLightingShaderMaterialSnow* a_other);

    unsigned char pad08[0xc0 - 0x8];
    unsigned int sparkleParams[4];
};

void BSLightingShaderMaterialSnow::FUN_14282a9f0(const BSLightingShaderMaterialSnow* a_other)
{
    FUN_142825c70(a_other);
    sparkleParams[0] = a_other->sparkleParams[0];
    sparkleParams[1] = a_other->sparkleParams[1];
    sparkleParams[2] = a_other->sparkleParams[2];
    sparkleParams[3] = a_other->sparkleParams[3];
}
}   // namespace f4m_14282a9f0

// @f4 0x14282aa50
namespace f4m_14282aa50 {
struct Object_14282aa50 {
    char pad00[0xc0];
    char key[0x10];  // C0
};
uint32_t FUN_142825e70(void* object);
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);

// Checksum of the 16-byte key at +0xc0, seeded with FUN_142825e70's value.
uint32_t FUN_14282aa50(Object_14282aa50* object)
{
    uint32_t result;
    FUN_141b10740(&result, object->key, 0x10, FUN_142825e70(object));
    return result;
}
}   // namespace f4m_14282aa50

// @f4 0x14282aa90
namespace f4m_14282aa90 {
int FUN_14282aa90(void* self) { return 14; }
}   // namespace f4m_14282aa90

// @f4 0x14282aaa0
namespace f4m_14282aaa0 {
struct NiStream;

struct SnowColor {
    float red;
    float green;
    float blue;
};

// src: RTTI and SaveBinary symbol
class BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
    char base[0xc0];
};

struct SnowMaterial : BSLightingShaderMaterial {
    SnowColor tint;
};

extern void FUN_141ba9c70(const SnowColor* color, NiStream* stream);

void FUN_14282aaa0(SnowMaterial* material, NiStream* stream)
{
    material->SaveBinary(stream);
    FUN_141ba9c70(&material->tint, stream);
}
}   // namespace f4m_14282aaa0

// @f4 0x14282aae0
namespace f4m_14282aae0 {
struct SnowMaterialStream_14282aae0;

struct SnowColor_14282aae0 {
    float red;
    float green;
    float blue;
    float alpha;
};

struct BSLightingShaderMaterialSnow {
    char unknown[0xc0];
    SnowColor_14282aae0 color;

    void FUN_14282aae0(SnowMaterialStream_14282aae0* stream);
};

void FUN_142826a20(BSLightingShaderMaterialSnow* material, SnowMaterialStream_14282aae0* stream);
void FUN_141ba9bc0(SnowColor_14282aae0* color, SnowMaterialStream_14282aae0* stream);

void BSLightingShaderMaterialSnow::FUN_14282aae0(SnowMaterialStream_14282aae0* stream)
{
    FUN_142826a20(this, stream);
    FUN_141ba9bc0(&color, stream);
}
}   // namespace f4m_14282aae0

// @f4 0x14282ab20
namespace f4m_14282ab20 {
extern uint8_t DAT_1430965e8[];
extern uint64_t DAT_146541fc8;
extern uint64_t DAT_146541ff8;
void FUN_142825a00();

uint64_t * FUN_14282ab20(uint64_t *argument1)

{
  int64_t value1;
  
  FUN_142825a00();
  *argument1 = (uint64_t)DAT_1430965e8;
  argument1[0x18] = DAT_146541ff8;
  value1 = DAT_146541ff8;
  if (DAT_146541ff8 != 0) {
        _InterlockedIncrement((long *)((int *)(DAT_146541ff8 + 8)));
  }
  argument1[0x18] = value1;
  argument1[0x19] = DAT_146541fc8;
  value1 = DAT_146541fc8;
  if (DAT_146541fc8 != 0) {
        _InterlockedIncrement((long *)((int *)(DAT_146541fc8 + 8)));
  }
  argument1[0x19] = value1;
  argument1[0x1a] = DAT_146541ff8;
  value1 = DAT_146541ff8;
  if (DAT_146541ff8 != 0) {
        _InterlockedIncrement((long *)((int *)(DAT_146541ff8 + 8)));
  }
  argument1[0x1a] = value1;
  *(uint32_t *)(argument1 + 0x1b) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xdc) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x1c) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0xe4) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x1d) = 0x3f800000;
  return argument1;
}
}   // namespace f4m_14282ab20

// @f4 0x14282abf0
namespace f4m_14282abf0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy FUN_142825c70 copies the words at +0xc to +0x2c (through FUN_14283ad60), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void FUN_142825c70(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialMultiLayerParallax@@6B@ at DAT_1430965e8, the vtable this teardown installs).
extern void* DAT_1430965e8;

// A BSLightingShaderMaterialMultiLayerParallax: the base material part (torn down by FUN_142825b50), then three
// counted texture pointers at +0xc0 to +0xd0.
struct MultiLayerParallaxMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void FUN_14282abf0();
	void FUN_142825b50();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0, +0xc8, +0xd0 to null, runs
// the three pointers' destructors last to first, then the base part's teardown.
void MultiLayerParallaxMaterial::FUN_14282abf0()
{
	m_unk00 = &DAT_1430965e8;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
	m_objectD0.Release();
	m_objectC8.Release();
	m_objectC0.Release();
	FUN_142825b50();
}
}   // namespace f4m_14282abf0

// @f4 0x14282acd0
namespace f4m_14282acd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_14282ab20(void*);

void FUN_14282acd0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 240, 0, 0);
    if (result != 0) {
        FUN_14282ab20(result);
    }
}
}   // namespace f4m_14282acd0

// @f4 0x14282ad30
namespace f4m_14282ad30 {
struct BSShaderMaterial;
struct BSLightingShaderMaterialMultiLayerParallax;

void FUN_142825c70(BSLightingShaderMaterialMultiLayerParallax* apThis);

struct RefCounted
{
    virtual void Unknown() = 0;
    virtual void Release() = 0;
    long refCount;
};

struct BSShaderMaterial
{
    uint8_t pad0[0xc0];
    RefCounted* spTexture0;
    RefCounted* spTexture1;
    RefCounted* spTexture2;
    uint32_t valueD8;
    uint32_t valueDC;
    uint32_t valueE0;
    uint32_t valueE4;
    uint32_t valueE8;
};

struct BSLightingShaderMaterialMultiLayerParallax
{
    virtual void FUN_14282ad30(const BSShaderMaterial* apSource);

    uint8_t pad8[0xb8];
    RefCounted* spTexture0;
    RefCounted* spTexture1;
    RefCounted* spTexture2;
    uint32_t valueD8;
    uint32_t valueDC;
    uint32_t valueE0;
    uint32_t valueE4;
    uint32_t valueE8;
};

static inline void AssignSmartPointer(RefCounted*& apDest, RefCounted* const& arSource)
{
    RefCounted* oldPtr = apDest;
    RefCounted* newPtr = arSource;

    if (oldPtr != newPtr)
    {
        if (newPtr != 0)
            _InterlockedIncrement(&newPtr->refCount);

        apDest = newPtr;

        if (oldPtr != 0)
        {
            long count0 = _InterlockedDecrement(&oldPtr->refCount);
            if (count0 == 0)
                oldPtr->Release();
        }
    }
}

void BSLightingShaderMaterialMultiLayerParallax::FUN_14282ad30(const BSShaderMaterial* apSource)
{
    FUN_142825c70(this);

    AssignSmartPointer(spTexture0, apSource->spTexture0);
    AssignSmartPointer(spTexture1, apSource->spTexture1);
    AssignSmartPointer(spTexture2, apSource->spTexture2);

    valueD8 = apSource->valueD8;
    valueDC = apSource->valueDC;
    valueE0 = apSource->valueE0;
    valueE4 = apSource->valueE4;
    valueE8 = apSource->valueE8;
}
}   // namespace f4m_14282ad30

// @f4 0x14282ae40
namespace f4m_14282ae40 {
// A multi-layer parallax material's CRC: the base material's, then the names of the texture set's height and
// environment textures (upper case), then the parallax values and the envmap scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerator names)
enum TextureTypeEnum
{
    TEXTYPE_HEIGHT = 3,
    TEXTYPE_ENV = 4
};

enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

// BSCRC32::GenerateCRC, the string and the data forms (src: PDB 1.10.155)
uint32_t FUN_141b10470(uint32_t& crc, const char* string, ForceCaseMode forceCase, uint32_t initialValue);
void FUN_141b10740(uint32_t& crc, const void* data, uint32_t byteCount, uint32_t initialValue);

// src: RTTI (BSTextureSet); slots 01-28 named by their offset, GetTextureFilename (29) from the PDB 1.10.155
class BSTextureSet
{
public:
    virtual ~BSTextureSet();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual const char* GetTextureFilename(TextureTypeEnum type) const = 0;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const
    {
        return _ptr;
    }

    T* _ptr;
};

// src: RTTI (BSLightingShaderMaterialBase); spTextureSet as F4SE 0.6.23 NiMaterials.h names it
class BSLightingShaderMaterialBase
{
public:
    // BSLightingShaderMaterialBase::ComputeCRC32 (src: PDB 1.10.155)
    uint32_t FUN_142825e70(uint32_t unique, bool combining) const;

    uint8_t unknown000[0x78];
    NiPointer<BSTextureSet> spTextureSet;  // 78
    uint8_t unknown080[0x40];
};

// src: RTTI (BSLightingShaderMaterialMultiLayerParallax); the members as F4SE 0.6.23 NiMaterials.h names them
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase
{
public:
    uint32_t ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown0C0[0x18];
    float fParallaxLayerThickness;    // D8
    float fParallaxRefractionScale;   // DC
    float fParallaxInnerLayerUScale;  // E0
    float fParallaxInnerLayerVScale;  // E4
    float fEnvmapScale;               // E8
};

// src: PDB 1.10.155 (function name)
uint32_t BSLightingShaderMaterialMultiLayerParallax::ComputeCRC32(uint32_t unique, bool combining) const
{
    uint32_t crc = BSLightingShaderMaterialBase::FUN_142825e70(unique, combining);
    if (spTextureSet.get()) {
        FUN_141b10470(crc, spTextureSet.get()->GetTextureFilename(TEXTYPE_HEIGHT), FORCE_CASE_UPPER, crc);
        FUN_141b10470(crc, spTextureSet.get()->GetTextureFilename(TEXTYPE_ENV), FORCE_CASE_UPPER, crc);
    }

    struct Databuffer
    {
        float fParallaxLayerThickness;
        float fParallaxRefractionScale;
        float fParallaxInnerLayerUScale;
        float fParallaxInnerLayerVScale;
        float fEnvmapScale;
    };

    Databuffer db;
    db.fParallaxLayerThickness = fParallaxLayerThickness;
    db.fParallaxRefractionScale = fParallaxRefractionScale;
    db.fParallaxInnerLayerUScale = fParallaxInnerLayerUScale;
    db.fParallaxInnerLayerVScale = fParallaxInnerLayerVScale;
    db.fEnvmapScale = fEnvmapScale;

    uint32_t result;
    FUN_141b10740(result, &db, sizeof(db), crc);
    return result;
}
}   // namespace f4m_14282ae40

// @f4 0x14282af20
namespace f4m_14282af20 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy FUN_142825c70 copies the words at +0xc to +0x2c (through FUN_14283ad60), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void FUN_142825c70(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with three counted pointers at +0xc0, +0xc8 and +0xd0; FUN_1428266e0 resets the base part.
struct CountedResetC0D0B : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void FUN_1428266e0();
	void FUN_14282af20();
};

// Resets the base part through FUN_1428266e0, then sets each counted pointer at +0xc0, +0xc8, +0xd0 to null,
// releasing what it held (store before release).
void CountedResetC0D0B::FUN_14282af20()
{
	FUN_1428266e0();
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
}
}   // namespace f4m_14282af20

// @f4 0x14282afb0
namespace f4m_14282afb0 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialMultiLayerParallax@@)
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* layer1Texture;  // C0
    NiSourceTexture* layer1NormalTexture;  // C8
    NiSourceTexture* layer2Texture;  // D0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its three extra layer textures (reasoned names), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialMultiLayerParallax* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->layer1Texture) {
        textures[count++] = material->layer1Texture;
    }
    if (material->layer1NormalTexture) {
        textures[count++] = material->layer1NormalTexture;
    }
    if (material->layer2Texture) {
        textures[count++] = material->layer2Texture;
    }
    return count;
}
}   // namespace f4m_14282afb0
