// src/f4staging/f4blk_142820000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x142827270
namespace f4m_142827270 {
extern char DAT_1430967d8[];
void* FUN_1427bce40(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls FUN_1427bce40 for the third argument with the 5-entry table at 0x1430967d8.
void* FUN_142827270(void* unused1, void* b, void* a)
{
    return FUN_1427bce40(a, b, DAT_1430967d8, 5, 0);
}
}   // namespace f4m_142827270

// @f4 0x1428272a0
namespace f4m_1428272a0 {
void FUN_14282bff0();

void FUN_1428272a0(void)
{
    FUN_14282bff0();
    return;
}
}   // namespace f4m_1428272a0

// @f4 0x1428272b0
namespace f4m_1428272b0 {
void FUN_14282c0c0();

void FUN_1428272b0(void)
{
    FUN_14282c0c0();
    return;
}
}   // namespace f4m_1428272b0

// @f4 0x1428272c0
namespace f4m_1428272c0 {
class BSLightingShaderMaterial;

void FUN_1428272c0(BSLightingShaderMaterial*)
{
}
}   // namespace f4m_1428272c0

// @f4 0x1428272d0
namespace f4m_1428272d0 {
void FUN_142827000();

void FUN_1428272d0(void)
{
    FUN_142827000();
    return;
}
}   // namespace f4m_1428272d0

// @f4 0x142827390
namespace f4m_142827390 {
int FUN_142827390()
{
    return 0;
}
}   // namespace f4m_142827390

// @f4 0x1428273a0
namespace f4m_1428273a0 {
class BSLightingShaderMaterialBase;
void FUN_142825a00(BSLightingShaderMaterialBase* material) throw();
void FUN_142825b50(BSLightingShaderMaterialBase* material) throw();

// The common part of the lighting shader materials.  src: modding community (base class name)
// Its own constructor and destructor are out of line in the game; here they are the two calls.
class __declspec(novtable) BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialBase() throw() { FUN_142825a00(this); }
    ~BSLightingShaderMaterialBase() throw() { FUN_142825b50(this); }

    virtual void Unknown0();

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

// The default lighting shader material.  src: RTTI
class BSLightingShaderMaterial : public BSLightingShaderMaterialBase {
public:
    virtual void Unknown0();
};

struct MaterialDatabase {
    BSLightingShaderMaterialBase* FUN_14285fb00(BSLightingShaderMaterialBase* prototype, bool unknown1,
                                                bool unknown2) throw();
};

extern MaterialDatabase* DAT_1459d96a0;
extern BSLightingShaderMaterialBase* DAT_146722da8;

// Creates the shared default lighting material on first use, from a freshly built prototype.
void FUN_1428273a0()
{
    if (!DAT_146722da8) {
        BSLightingShaderMaterial prototype;
        DAT_146722da8 = DAT_1459d96a0->FUN_14285fb00(&prototype, false, false);
    }
}
}   // namespace f4m_1428273a0

// @f4 0x142827400
namespace f4m_142827400 {
struct Registry;
struct Registration;

extern Registry* DAT_1459d96a0;
extern Registration* DAT_146722da8;

void FUN_14285ffa0(Registry* registry, Registration* registration);

void FUN_142827400()
{
    FUN_14285ffa0(DAT_1459d96a0, DAT_146722da8);
    DAT_146722da8 = 0;
}
}   // namespace f4m_142827400

// @f4 0x142827430
namespace f4m_142827430 {
struct RefCounted_142827430 {
    void* vtable;                    
    long refCount;                   
};

struct Material_142827430 {
    void* vtable;                    
    char unk08[0xb8];                
    RefCounted_142827430* unkC0;     
    RefCounted_142827430* unkC8;     
    float unkD0;                     
    uint8_t unkD4;
    uint8_t unkD4_hi;                  
};

extern char DAT_143095e68;
extern RefCounted_142827430* DAT_146541fc8;
extern RefCounted_142827430* DAT_146541ff8;

void FUN_142825a00(void* self);

Material_142827430* FUN_142827430(Material_142827430* self)
{
    FUN_142825a00(self);
    self->vtable = &DAT_143095e68;

    self->unkC0 = DAT_146541fc8;
    RefCounted_142827430* first = DAT_146541fc8;
    if (first)
        _InterlockedIncrement(&first->refCount);
    self->unkC0 = first;

    self->unkC8 = DAT_146541ff8;
    RefCounted_142827430* second = DAT_146541ff8;
    if (second)
        _InterlockedIncrement(&second->refCount);
    self->unkC8 = second;

    self->unkD0 = 1.0f;
    self->unkD4 = 0x0; self->unkD4_hi = 0x0;
    return self;
}
}   // namespace f4m_142827430

// @f4 0x1428274c0
namespace f4m_1428274c0 {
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

// src: RTTI (??_7BSLightingShaderMaterialEnvmap@@6B@ at DAT_143095e68, the vtable this teardown installs).
extern void* DAT_143095e68;

// A BSLightingShaderMaterialEnvmap: the base material part (torn down by FUN_142825b50), then two
// counted texture pointers at +0xc0 and +0xc8.
struct EnvmapMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void FUN_1428274c0();
	void FUN_142825b50();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0 and +0xc8 to null, runs
// the two pointers' destructors last to first, then the base part's teardown.
void EnvmapMaterial::FUN_1428274c0()
{
	m_unk00 = &DAT_143095e68;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectC8.Release();
	m_objectC0.Release();
	FUN_142825b50();
}
}   // namespace f4m_1428274c0

// @f4 0x142827570
namespace f4m_142827570 {
// FUN_142827570: BSLightingShaderMaterialEnvmap, virtual function slot 1 (Create): allocates a
// new envmap material from the small-block pool and constructs it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void* FUN_141b0efd0(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class BSLightingShaderMaterialEnvmap
{
public:
    virtual void Unk_00();
    virtual BSLightingShaderMaterialEnvmap* FUN_142827570();

    BSLightingShaderMaterialEnvmap* FUN_142827430();
};

BSLightingShaderMaterialEnvmap* BSLightingShaderMaterialEnvmap::FUN_142827570()
{
    if (DAT_1438cce00.state != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xd8, 0, false);
    if (memory) {
        return static_cast<BSLightingShaderMaterialEnvmap*>(memory)->FUN_142827430();
    }
    return 0;
}
}   // namespace f4m_142827570

// @f4 0x1428275d0
namespace f4m_1428275d0 {
// Copies an envmap material's members from another: its base material's members, then the two envmap textures,
// the envmap scale and the two screen-space reflection flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    // src: CommonLibF4 NiRefObject.h
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiTexture)
class NiTexture : public NiRefObject
{
};

class BSShaderMaterial;

class BSLightingShaderMaterialBase
{
public:
    void FUN_142825c70(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialEnvmap); the members as F4SE 0.6.23 NiMaterials.h names them.
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    void FUN_1428275d0(BSShaderMaterial* source);

    NiPointer<NiTexture> spEnvTexture;                     // C0
    NiPointer<NiTexture> spEnvMaskTexture;                 // C8
    float fEnvmapScale;                                    // D0
    bool bUseScreenSpaceReflections;                       // D4
    bool bWetnessControl_UseScreenSpaceReflections;        // D5
};

void BSLightingShaderMaterialEnvmap::FUN_1428275d0(BSShaderMaterial* source)
{
    BSLightingShaderMaterialBase::FUN_142825c70(source);
    BSLightingShaderMaterialEnvmap* other = reinterpret_cast<BSLightingShaderMaterialEnvmap*>(source);
    spEnvTexture = other->spEnvTexture;
    spEnvMaskTexture = other->spEnvMaskTexture;
    fEnvmapScale = other->fEnvmapScale;
    bUseScreenSpaceReflections = other->bUseScreenSpaceReflections;
    bWetnessControl_UseScreenSpaceReflections = other->bWetnessControl_UseScreenSpaceReflections;
}
}   // namespace f4m_1428275d0

// @f4 0x142827690
namespace f4m_142827690 {
// src: reasoned (a texture: its name from slot 41)
class Texture_142827690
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
    virtual const char* GetName(uint32_t kind); // slot 41
};

void FUN_141b10470(uint32_t* crc, const char* text, uint32_t flags, uint32_t seed); // CRC-32 of a string
void FUN_141b107a0(uint32_t* crc, uint32_t value, uint32_t seed);                  // CRC-32 of a dword

// src: RTTI
class BSLightingShaderMaterialEnvmap
{
public:
    uint32_t FUN_142827690(void* unused0, void* unused1);
    uint32_t FUN_142825e70(); // the base material's CRC

    uint8_t            unk00[0x78];
    Texture_142827690* envTexture; // 0x78
    uint8_t            unk80[0x50];
    uint32_t           envMapScale; // 0xD0, the float's bits
};

// Virtual slot 3: the material's CRC (base, environment texture name, environment map scale).
uint32_t BSLightingShaderMaterialEnvmap::FUN_142827690(void* unused0, void* unused1)
{
    uint32_t crc = FUN_142825e70();
    if (envTexture)
        FUN_141b10470(&crc, envTexture->GetName(4), 2, crc);
    uint32_t result;
    FUN_141b107a0(&result, envMapScale, crc);
    return result;
}
}   // namespace f4m_142827690

// @f4 0x142827700
namespace f4m_142827700 {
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

// A derived part with two counted pointers at +0xc0 and +0xc8; FUN_1428266e0 resets the base part.
struct CountedResetC0C8B : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void FUN_1428266e0();
	void FUN_142827700();
};

// Resets the base part through FUN_1428266e0, then sets each counted pointer at +0xc0 and +0xc8 to null,
// releasing what it held (store before release).
void CountedResetC0C8B::FUN_142827700()
{
	FUN_1428266e0();
	m_objectC0 = 0;
	m_objectC8 = 0;
}
}   // namespace f4m_142827700

// @f4 0x142827770
namespace f4m_142827770 {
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

// src: RTTI (.?AVBSLightingShaderMaterialEnvmap@@)
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* envmapTexture;  // C0
    NiSourceTexture* envmapMaskTexture;  // C8
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the environment map and its mask, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialEnvmap* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->envmapTexture) {
        textures[count++] = material->envmapTexture;
    }
    if (material->envmapMaskTexture) {
        textures[count++] = material->envmapMaskTexture;
    }
    return count;
}
}   // namespace f4m_142827770

// @f4 0x142827800
namespace f4m_142827800 {
int FUN_142827800(void* self) { return 1; }
}   // namespace f4m_142827800

// @f4 0x142827810
namespace f4m_142827810 {
struct SaveStream142827810 {
    virtual ~SaveStream142827810();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;
};

struct SaveContext142827810 {
    uint8_t unk000[0x3a0];
    SaveStream142827810* stream;
};

struct Object142827810 {
    uint8_t unk00[0xd0];
    uint32_t value;
    bool flagA;
    bool flagB;
};

void FUN_1428267d0(Object142827810* object, SaveContext142827810* context);

// Saves the base part, then the value and the two flags.
void FUN_142827810(Object142827810* object, SaveContext142827810* context)
{
    FUN_1428267d0(object, context);

    SaveStream142827810* stream = context->stream;
    stream->position += stream->Write(&object->value, 4);
    stream = context->stream;
    stream->position += stream->Write(&object->flagA, 1);
    stream = context->stream;
    stream->position += stream->Write(&object->flagB, 1);
}
}   // namespace f4m_142827810

// @f4 0x1428278b0
namespace f4m_1428278b0 {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class EnvmapBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: the file version at +8, its input stream at +0x398)
struct EnvmapStream {
    uint8_t unk000[8];
    uint32_t version;              // 08
    uint8_t unk00C[0x38c];
    EnvmapBinaryStream* input;     // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void EnvmapLoadBinary(EnvmapStream& stream, T& value)
{
    EnvmapBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

// src: RTTI (.?AVBSLightingShaderMaterialEnvmap@@); the fields this function loads
struct BSLightingShaderMaterialEnvmapView {
    uint8_t unk00[0xd0];
    float envmapScale;      // D0
    bool unkD4;             // D4
    bool unkD5;             // D5
};

void FUN_142826a20(BSLightingShaderMaterialEnvmapView* material, EnvmapStream& stream);   // the base material's load

// src: RTTI (slot 13 of BSLightingShaderMaterialEnvmap's vtable); the function's name is not known. Loads the base
// material and the envmap scale, then (from stream version 0x7D) the two flags at +0xD4 and +0xD5.
void FUN_1428278b0(BSLightingShaderMaterialEnvmapView* material, EnvmapStream& stream)
{
    FUN_142826a20(material, stream);
    EnvmapLoadBinary(stream, material->envmapScale);
    if (stream.version >= 0x7d) {
        EnvmapLoadBinary(stream, material->unkD4);
        EnvmapLoadBinary(stream, material->unkD5);
    }
}
}   // namespace f4m_1428278b0

// @f4 0x142827950
namespace f4m_142827950 {
extern unsigned char DAT_1430967d8[];
extern unsigned char DAT_143096800[];

void FUN_1427bce40(void* object, void* target, unsigned char* name, uint32_t index, uint32_t flags);

void FUN_142827950(void* object, void* target, void* source)
{
    FUN_1427bce40(source, target, DAT_1430967d8, 5, 0);
    FUN_1427bce40(source, target, DAT_143096800, 1, 0);
}
}   // namespace f4m_142827950

// @f4 0x1428279b0
namespace f4m_1428279b0 {
// src: PC_PDB_2019 0x1428279b0

class BSTextureSet;

class NiTexture {
public:
    void** m_vtable;
    volatile long m_refCount;
};

template <class T> class NiPointer {
public:
    T* p;
    NiPointer() throw() : p(0) {}
    NiPointer& operator=(T* v) throw()
    {
        T* old = p;
        if (old != v) {
            if (v) _InterlockedIncrement(&v->m_refCount);
            p = v;
            if (old) {
                long remaining = _InterlockedDecrement(&old->m_refCount);
                if (remaining == 0)
                    ((void (*)(T*))old->m_vtable[1])(old);
            }
        }
        return *this;
    }
    NiPointer& operator=(int v) throw() { return operator=((T*)v); }
    operator T*() const throw() { return p; }
};

class BSLightingShaderMaterialBase {
protected:
    virtual void OnLoadTextureSet(BSTextureSet const* apTextureSet);
    void LoadBaseTextures(BSTextureSet const* apTextureSet);
};

extern "C" {
    extern NiTexture* DAT_146541ff8;
    extern NiTexture* DAT_146542000;
    extern NiTexture* DAT_146541fc8;
}

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
    char pad0[0xb8];
    NiPointer<NiTexture> spEnvTexture;
    NiPointer<NiTexture> spEnvMaskTexture;
public:
    void OnLoadTextureSet(BSTextureSet const* apTextureSet);
};

void BSLightingShaderMaterialEnvmap::OnLoadTextureSet(BSTextureSet const* apTextureSet)
{
    BSLightingShaderMaterialBase::LoadBaseTextures(apTextureSet);
    void** vt = *(void***)apTextureSet;
    ((void (*)(BSTextureSet const*, unsigned int, NiPointer<NiTexture>*, bool))vt[43])(
        apTextureSet, 4, &spEnvTexture, true);

    if (spEnvMaskTexture == DAT_146541ff8)
        spEnvMaskTexture = 0;
    if (spEnvTexture == DAT_146542000)
        spEnvTexture = DAT_146541fc8;
}
}   // namespace f4m_1428279b0

// @f4 0x142827a70
namespace f4m_142827a70 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiTexture : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            if (p)
                _InterlockedIncrement(&p->refCount);
            m_pObject = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template <class T> class EntryDB;
    template <class T, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class A> class Entry;
    template <class E, class DB> class RHandleType { public: E* pEntry; };
}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

class BSTextureSet {
public:
    virtual void sv0();
    virtual void sv1();
    virtual void sv2();
    virtual void sv3();
    virtual void sv4();
    virtual void sv5();
    virtual void sv6();
    virtual void sv7();
    virtual void sv8();
    virtual void sv9();
    virtual void sv10();
    virtual void sv11();
    virtual void sv12();
    virtual void sv13();
    virtual void sv14();
    virtual void sv15();
    virtual void sv16();
    virtual void sv17();
    virtual void sv18();
    virtual void sv19();
    virtual void sv20();
    virtual void sv21();
    virtual void sv22();
    virtual void sv23();
    virtual void sv24();
    virtual void sv25();
    virtual void sv26();
    virtual void sv27();
    virtual void sv28();
    virtual void sv29();
    virtual void sv30();
    virtual void sv31();
    virtual void sv32();
    virtual void sv33();
    virtual void sv34();
    virtual void sv35();
    virtual void sv36();
    virtual void sv37();
    virtual void sv38();
    virtual void sv39();
    virtual void sv40();
    virtual void sv41();
    virtual void LoadTexture(TextureHandle* handle, unsigned int index, NiPointer<NiTexture>* out, bool flag) const;
};

class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();
    virtual void mv0();
    virtual void mv1();
    virtual void mv2();
    virtual void mv3();
    virtual void mv4();
    virtual void mv5();
    virtual void mv6();
    virtual void mv7();
    virtual void mv8();
    virtual void mv9();
    virtual void mv10();
    virtual void mv11();
    virtual void mv12();
    virtual void mv13();
    virtual void mv14();
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
protected:
    void LoadBaseTextures(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
    char pad08[0xc0 - 0x8];
};

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
    NiPointer<NiTexture> spEnvTexture;      // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;  // 0xc8
};

extern NiTexture* DAT_146541ff8;
extern NiTexture* DAT_146542000;
extern NiTexture* DAT_146541fc8;

// src: PC_PDB_2019 0x142827a70
void BSLightingShaderMaterialEnvmap::OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles)
{
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->LoadTexture(&apInHandles[4], 4, &spEnvTexture, true);
    if (spEnvMaskTexture.m_pObject == DAT_146541ff8)
        spEnvMaskTexture = 0;
    if (spEnvTexture.m_pObject == DAT_146542000)
        spEnvTexture = DAT_146541fc8;
}
}   // namespace f4m_142827a70

// @f4 0x142827b40
namespace f4m_142827b40 {
struct Source_142827b40 {
    char pad00[0x54];
    bool value;  // 54
};
struct Object_142827b40 {
    char pad00[0xd5];
    bool value;  // D5
};

// Takes the source's flag (+0x54) unless the object's flag (+0xd5) is already set.
void FUN_142827b40(Object_142827b40* object, Source_142827b40* source)
{
    if (!object->value) {
        object->value = source->value;
    }
}
}   // namespace f4m_142827b40

// @f4 0x142827b60
namespace f4m_142827b60 {
extern "C" void FUN_142825a00(void* self);

// The eye material's vtable.  src: symbol
extern "C" void* DAT_143095f08[];

// A reference-counted object with the count at +0x08.  src: reasoned name
struct RefObject
{
    uint8_t m_auGap00[8];
    volatile long m_uRefCount;  // 0x08
};

extern "C" RefObject* DAT_146541fc8;
extern "C" RefObject* DAT_146541ff8;

extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

// The material being constructed.  src: reasoned name
struct EyeMaterial
{
    void* m_pVtable;        // 0x000
    uint8_t m_auGap008[0xb8];
    RefObject* m_pFieldC0;  // 0x0c0
    RefObject* m_pFieldC8;  // 0x0c8
    float m_fFieldD0;       // 0x0d0
    float m_fFieldD4;       // 0x0d4
    float m_fFieldD8;       // 0x0d8
    float m_fFieldDC;       // 0x0dc
    float m_fFieldE0;       // 0x0e0
    float m_fFieldE4;       // 0x0e4
    float m_fFieldE8;       // 0x0e8
};

// src: reasoned name — constructs the eye material.
EyeMaterial* FUN_142827b60(EyeMaterial* self)
{
    FUN_142825a00(self);
    self->m_pVtable = DAT_143095f08;

    RefObject* first = DAT_146541fc8;
    self->m_pFieldC0 = first;
    first = DAT_146541fc8;
    if (first)
        _InterlockedIncrement(&first->m_uRefCount);
    self->m_pFieldC0 = first;

    RefObject* second = DAT_146541ff8;
    self->m_pFieldC8 = second;
    second = DAT_146541ff8;
    if (second)
        _InterlockedIncrement(&second->m_uRefCount);
    self->m_pFieldC8 = second;

    self->m_fFieldE8 = 1.0f;
    self->m_fFieldD0 = DAT_145c08da0;
    self->m_fFieldD4 = DAT_145c08da4;
    self->m_fFieldD8 = DAT_145c08da8;
    self->m_fFieldDC = DAT_145c08da0;
    self->m_fFieldE0 = DAT_145c08da4;
    self->m_fFieldE4 = DAT_145c08da8;

    return self;
}
}   // namespace f4m_142827b60

// @f4 0x142827c40
namespace f4m_142827c40 {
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

// src: RTTI (??_7BSLightingShaderMaterialEye@@6B@ at DAT_143095f08, the vtable this teardown installs).
extern void* DAT_143095f08;

// A BSLightingShaderMaterialEye: the base material part (torn down by FUN_142825b50), then two
// counted texture pointers at +0xc0 and +0xc8.
struct EyeMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void FUN_142827c40();
	void FUN_142825b50();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0 and +0xc8 to null, runs
// the two pointers' destructors last to first, then the base part's teardown.
void EyeMaterial::FUN_142827c40()
{
	m_unk00 = &DAT_143095f08;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectC8.Release();
	m_objectC0.Release();
	FUN_142825b50();
}
}   // namespace f4m_142827c40

// @f4 0x142827cf0
namespace f4m_142827cf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_142827b60(void*);

void FUN_142827cf0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 240, 0, 0);
    if (result != 0) {
        FUN_142827b60(result);
    }
}
}   // namespace f4m_142827cf0

// @f4 0x142827d50
namespace f4m_142827d50 {
struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();
    long refCount; // +8
};

class BSShaderMaterial
{
public:
    char pad[0xc0];
    NiTexture* spEnvTexture;      // +0xc0
    NiTexture* spEnvMaskTexture;  // +0xc8
    NiPoint3 kEyeCenter[2];       // +0xd0
    float fEnvmapScale;           // +0xe8
};

struct BSLightingShaderMaterialBase
{
    void CopyMembers(const BSShaderMaterial* apSource);
};

struct BSLightingShaderMaterialEye
{
    char pad[0xb8];               // includes the vtable pointer and the base fields
    NiTexture* spEnvTexture;      // +0xc0
    NiTexture* spEnvMaskTexture;  // +0xc8
    NiPoint3 kEyeCenter[2];       // +0xd0
    float fEnvmapScale;           // +0xe8
    virtual void CopyMembers(const BSShaderMaterial* apSource);
};

static inline void AssignTexture(NiTexture** slot, NiTexture* const* source)
{
    NiTexture* previous = *slot;
    NiTexture* incoming = *source;
    if (previous != incoming)
    {
        if (incoming != nullptr)
            _InterlockedIncrement(&incoming->refCount);
        *slot = incoming;
        if (previous != nullptr)
        {
            unsigned int newRefCount = _InterlockedDecrement(&previous->refCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }
}

void BSLightingShaderMaterialEye::CopyMembers(const BSShaderMaterial* apSource) // src: PC_PDB_2019 0x142827d50
{
    reinterpret_cast<BSLightingShaderMaterialBase*>(this)->CopyMembers(apSource);
    AssignTexture(&this->spEnvTexture, &apSource->spEnvTexture);
    AssignTexture(&this->spEnvMaskTexture, &apSource->spEnvMaskTexture);
    this->fEnvmapScale = apSource->fEnvmapScale;
    this->kEyeCenter[0] = apSource->kEyeCenter[0];
    this->kEyeCenter[1] = apSource->kEyeCenter[1];
}
}   // namespace f4m_142827d50

// @f4 0x142827e40
namespace f4m_142827e40 {
// An eye material's CRC: the base material's, then the name of the texture set's environment texture (upper case),
// then the envmap scale and both eye centres.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerator names)
enum TextureTypeEnum
{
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

// The point's own copy members, member-wise (src: PDB 1.10.155).
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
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

// src: RTTI (BSLightingShaderMaterialEye); the members as F4SE 0.6.23 NiMaterials.h names them, at the offsets this
// build uses (0x20 lower than F4SE's comments)
class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase
{
public:
    uint32_t ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown0C0[0x10];
    NiPoint3 kEyeCenter[2];  // D0
    float fEnvmapScale;      // E8
};

// src: PDB 1.10.155 (function name)
uint32_t BSLightingShaderMaterialEye::ComputeCRC32(uint32_t unique, bool combining) const
{
    uint32_t crc = BSLightingShaderMaterialBase::FUN_142825e70(unique, combining);
    if (spTextureSet.get()) {
        FUN_141b10470(crc, spTextureSet.get()->GetTextureFilename(TEXTYPE_ENV), FORCE_CASE_UPPER, crc);
    }

    struct Databuffer
    {
        float fEnvmapScale;
        NiPoint3 kEyeCenter[2];
    };

    Databuffer db;
    db.fEnvmapScale = fEnvmapScale;
    db.kEyeCenter[0] = kEyeCenter[0];
    db.kEyeCenter[1] = kEyeCenter[1];

    uint32_t result;
    FUN_141b10740(result, &db, sizeof(db), crc);
    return result;
}
}   // namespace f4m_142827e40

// @f4 0x142827f10
namespace f4m_142827f10 {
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

// A derived part with two counted pointers at +0xc0 and +0xc8; FUN_1428266e0 resets the base part.
struct CountedResetC0C8 : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void FUN_1428266e0();
	void FUN_142827f10();
};

// Resets the base part through FUN_1428266e0, then sets each counted pointer at +0xc0 and +0xc8 to null,
// releasing what it held (store before release).
void CountedResetC0C8::FUN_142827f10()
{
	FUN_1428266e0();
	m_objectC0 = 0;
	m_objectC8 = 0;
}
}   // namespace f4m_142827f10

// @f4 0x142827f80
namespace f4m_142827f80 {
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

// src: RTTI (.?AVBSLightingShaderMaterialEye@@)
class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* envmapTexture;  // C0
    NiSourceTexture* envmapMaskTexture;  // C8
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the eye environment map and its mask, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialEye* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->envmapTexture) {
        textures[count++] = material->envmapTexture;
    }
    if (material->envmapMaskTexture) {
        textures[count++] = material->envmapMaskTexture;
    }
    return count;
}
}   // namespace f4m_142827f80
