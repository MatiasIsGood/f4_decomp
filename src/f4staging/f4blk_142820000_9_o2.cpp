// src/f4staging/f4blk_142820000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x142829010
namespace f4m_142829010 {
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

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0 : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_142829010(const CountedCopyC0& a_other);
};

// Copies the base part through FUN_142825c70, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0::FUN_142829010(const CountedCopyC0& a_other)
{
	FUN_142825c70(a_other);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = a_other.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_142829010

// @f4 0x142829070
namespace f4m_142829070 {
// BSLightingShaderMaterialDismemberment::ComputeCRC32  // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSTextureSetVTable
{
    void* slots[42];
};

// src: PDB 1.10.155
struct BSTextureSet
{
    BSTextureSetVTable* vtable;
};

// src: PDB 1.10.155
struct BSLightingShaderMaterialDismemberment
{
    char pad[0x78];
    BSTextureSet* spTextureSet;  // 0x78
};

unsigned int FUN_142825e70(BSLightingShaderMaterialDismemberment* self, unsigned int auiUnique, bool aCombining);
void FUN_141b10470(unsigned int* crc, const char* filename, int caseMode, unsigned int initial);

unsigned int FUN_142829070(BSLightingShaderMaterialDismemberment* self, unsigned int auiUnique, bool aCombining)
{
    unsigned int result = FUN_142825e70(self, auiUnique, aCombining);
    BSTextureSet* textureSet = self->spTextureSet;
    unsigned int crc = result;
    if (textureSet != nullptr)
    {
        typedef const char* (*GetTextureFilenameFn)(BSTextureSet*, int);
        const char* filename = ((GetTextureFilenameFn)textureSet->vtable->slots[41])(textureSet, 3);
        FUN_141b10470(&crc, filename, 2, crc);
        return crc;
    }
    return result;
}
}   // namespace f4m_142829070

// @f4 0x1428290d0
namespace f4m_1428290d0 {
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


// A derived part with one counted pointer at +0xc0; FUN_1428266e0 resets the base part.
struct CountedResetC0 : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_1428266e0();
	void FUN_1428290d0();
};

// Resets the base part through FUN_1428266e0, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void CountedResetC0::FUN_1428290d0()
{
	FUN_1428266e0();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace f4m_1428290d0

// @f4 0x142829120
namespace f4m_142829120 {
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

// src: RTTI (.?AVBSLightingShaderMaterialDismemberment@@)
class BSLightingShaderMaterialDismemberment : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* dismemberTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its extra texture (reasoned name), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialDismemberment* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->dismemberTexture) {
        textures[count++] = material->dismemberTexture;
    }
    return count;
}
}   // namespace f4m_142829120

// @f4 0x142829190
namespace f4m_142829190 {
int FUN_142829190(void* self) { return 20; }
}   // namespace f4m_142829190

// @f4 0x1428291a0
namespace f4m_1428291a0 {
void FUN_1428267d0();

void FUN_1428291a0(void)
{
    FUN_1428267d0();
    return;
}
}   // namespace f4m_1428291a0

// @f4 0x1428291b0
namespace f4m_1428291b0 {
void FUN_142826a20();

void FUN_1428291b0(void)
{
    FUN_142826a20();
    return;
}
}   // namespace f4m_1428291b0

// @f4 0x1428291c0
namespace f4m_1428291c0 {
// Two constant tables of texture slots (read-only data): five entries shared by the material classes, then this
// class's own one.
extern const int DAT_1430967d8[];
extern const int DAT_143096820[];

// Registers a table of slots of the material with the given object.
void FUN_1427bce40(void* a_target, void* a_source, const int* a_slots, int a_count, int a_flags);

// A BSLightingShaderMaterialFace as this method sees it: nothing of its own is read.
struct FaceMaterialSlots
{
	void FUN_1428291c0(void* a_source, void* a_target);
};

// Registers the material's texture slots: the five shared ones, then the class's own one.
void FaceMaterialSlots::FUN_1428291c0(void* a_source, void* a_target)
{
	FUN_1427bce40(a_target, a_source, DAT_1430967d8, 5, 0);
	FUN_1427bce40(a_target, a_source, DAT_143096820, 1, 0);
}
}   // namespace f4m_1428291c0

// @f4 0x142829220
namespace f4m_142829220 {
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


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A texture as the material sees it: a counted object with a word of flags at +0x18.
class MaterialTexture : public NiRefObject
{
public:
	void* m_unk10;  // 10
	unsigned int m_flags18;  // 18
};

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own method
// FUN_14282bff0 does the base textures), then the texture pointer at +0xc0.
struct FaceMaterialTextures : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_14282bff0(MaterialTextureTarget* a_target);
	void FUN_142829220(MaterialTextureTarget* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 3; then flag 0x40 of that texture is cleared.
void FaceMaterialTextures::FUN_142829220(MaterialTextureTarget* a_target)
{
	FUN_14282bff0(a_target);
	a_target->Unk2B(3, &m_objectC0, 0);
	if (m_objectC0.m_object) {
		static_cast<MaterialTexture*>(m_objectC0.m_object)->m_flags18 &= ~0x40;
	}
}
}   // namespace f4m_142829220

// @f4 0x142829270
namespace f4m_142829270 {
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


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A texture as the material sees it: a counted object with a word of flags at +0x18.
class MaterialTexture : public NiRefObject
{
public:
	void* m_unk10;  // 10
	unsigned int m_flags18;  // 18
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own method
// FUN_14282c0c0 loads the base textures), then the texture pointer at +0xc0.
struct FaceMaterialLoad : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_14282c0c0(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
	void FUN_142829270(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 3; then flag 0x40 of that texture is cleared.
void FaceMaterialLoad::FUN_142829270(MaterialTextureTarget* a_target, MaterialTextureNames* a_names)
{
	FUN_14282c0c0(a_target, a_names);
	a_target->Unk2A(&a_names->m_unk18, 3, &m_objectC0, false);
	if (m_objectC0.m_object) {
		static_cast<MaterialTexture*>(m_objectC0.m_object)->m_flags18 &= ~0x40;
	}
}
}   // namespace f4m_142829270

// @f4 0x1428292e0
namespace f4m_1428292e0 {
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


// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at DAT_143096228, the vtable this constructor installs).
extern void* DAT_143096228;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541ff8;

// A BSLightingShaderMaterialFace: the base material part (built by FUN_142825a00), then one counted
// texture pointer at +0xc0.
struct FaceMaterialCtor : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_142825a00();
	FaceMaterialCtor* FUN_1428292e0();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
FaceMaterialCtor* FaceMaterialCtor::FUN_1428292e0()
{
	FUN_142825a00();
	m_unk00 = &DAT_143096228;
	m_objectC0.m_object = DAT_146541ff8;
	NiRefObject* object = DAT_146541ff8;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace f4m_1428292e0

// @f4 0x142829330
namespace f4m_142829330 {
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

// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at DAT_143096228, the vtable this teardown installs).
extern void* DAT_143096228;

// A BSLightingShaderMaterialFace: the base material part (torn down by FUN_142825b50), then one counted texture
// pointer at +0xc0.
struct FaceMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* FUN_142829330();
	void* FUN_142825b50();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* FaceMaterial::FUN_142829330()
{
	m_unk00 = &DAT_143096228;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return FUN_142825b50();
}
}   // namespace f4m_142829330

// @f4 0x142829430
namespace f4m_142829430 {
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

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0B : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_142829430(const CountedCopyC0B& a_other);
};

// Copies the base part through FUN_142825c70, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0B::FUN_142829430(const CountedCopyC0B& a_other)
{
	FUN_142825c70(a_other);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = a_other.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_142829430

// @f4 0x142829490
namespace f4m_142829490 {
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


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class MaterialTextureSet : public NiRefObject
{
public:
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual const char* Unk29(int a_slot);
};

// Folds a string into a running hash value.
void FUN_141b10470(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own hash
// FUN_142825e70), the texture set at +0x78 in it.
struct FaceMaterialHash : CountedCopyBase
{
	unsigned int FUN_142825e70();
	unsigned int FUN_142829490();
};

// The material's hash: the base part's, then folded with the name of the texture set's slot 5 when there is a
// texture set.
unsigned int FaceMaterialHash::FUN_142829490()
{
	unsigned int hash = FUN_142825e70();
	if (m_object78.m_object) {
		FUN_141b10470(&hash, static_cast<MaterialTextureSet*>(m_object78.m_object)->Unk29(5), 2, hash);
	}
	return hash;
}
}   // namespace f4m_142829490

// @f4 0x1428294f0
namespace f4m_1428294f0 {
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


// A derived part with one counted pointer at +0xc0; FUN_1428266e0 resets the base part.
struct CountedResetC0E : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_1428266e0();
	void FUN_1428294f0();
};

// Resets the base part through FUN_1428266e0, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void CountedResetC0E::FUN_1428294f0()
{
	FUN_1428266e0();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace f4m_1428294f0

// @f4 0x142829540
namespace f4m_142829540 {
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

// src: RTTI (.?AVBSLightingShaderMaterialFace@@)
class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* faceTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its extra face texture (reasoned name), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialFace* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->faceTexture) {
        textures[count++] = material->faceTexture;
    }
    return count;
}
}   // namespace f4m_142829540

// @f4 0x1428295b0
namespace f4m_1428295b0 {
int FUN_1428295b0(void* self) { return 4; }
}   // namespace f4m_1428295b0

// @f4 0x1428295c0
namespace f4m_1428295c0 {
extern char DAT_143096828[];
void* FUN_1427bce40(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls FUN_1427bce40 for the third argument with the 6-entry table at 0x143096828.
void* FUN_1428295c0(void* unused1, void* b, void* a)
{
    return FUN_1427bce40(a, b, DAT_143096828, 6, 0);
}
}   // namespace f4m_1428295c0

// @f4 0x1428295f0
namespace f4m_1428295f0 {
// src: PC_PDB_2019 0x1428295f0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146541fb0;
extern uint64_t DAT_146541ff8;

void FUN_1428295f0(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, 0, (self + 0x48), (uint8_t)0x1);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 1), (self + 0x50), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 2), (self + 0x58), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 7), (self + 0x60), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, 3, (self + 0x68), (uint8_t)0x1);
    t0 = *(uint64_t*)(self + 0x60);
    if ((t0 == DAT_146541ff8)) {
        t1 = DAT_146541fb0;
        if ((t0 != t1)) {
            if ((t1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                v0 = t1;
            } else {
                v0 = (uint64_t)0;
            }
            *(uint64_t*)(self + 0x60) = v0;
            if ((t0 != (uint64_t)0)) {
                r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
                if ((r2 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
                }
            }
        }
    }
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 5), (self + 0xc0), 0);
}
}   // namespace f4m_1428295f0

// @f4 0x1428296e0
namespace f4m_1428296e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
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
    virtual void vf42(void*, int, void*, unsigned char);
    virtual void vf43(int, void*, unsigned char);
};

struct Object2
{
    uint8_t pad0[0x48];
    unsigned char m48;
    uint8_t pad49[0x7];
    unsigned char m50;
    uint8_t pad51[0x7];
    unsigned char m58;
    uint8_t pad59[0x7];
    Object4* m60;
    unsigned char m68;
    uint8_t pad69[0x57];
    unsigned char mc0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    uint8_t pad0[0x28];
    unsigned char m28;
};

extern Object4* DAT_146541fb0;
extern Object4* DAT_146541ff8;

void FUN_1428296e0(Object2* apArg1, Object* apArg2, Object5* apArg3)
{
    apArg2->vf43(0, &apArg1->m48, 1);
    apArg2->vf43(1, &apArg1->m50, 0);
    apArg2->vf43(2, &apArg1->m58, 0);
    apArg2->vf43(7, &apArg1->m60, 0);
    apArg2->vf43(3, &apArg1->m68, 1);

    Object4* oldTexture = apArg1->m60;
    if (oldTexture == DAT_146541ff8)
    {
        Object4* newTexture = DAT_146541fb0;
        if (oldTexture != newTexture)
        {
            if (newTexture != 0)
            {
                _InterlockedIncrement((long*)&newTexture->m8);
            }
            apArg1->m60 = newTexture;
            if (oldTexture != 0)
            {
                long count0 = _InterlockedDecrement((long*)&oldTexture->m8);
                if (count0 == 0)
                {
                    oldTexture->vf1();
                }
            }
        }
    }

    apArg2->vf42(&apArg3->m28, 5, &apArg1->mc0, 0);
}
}   // namespace f4m_1428296e0

// @f4 0x1428297f0
namespace f4m_1428297f0 {
struct Object
{
	void** pVtable;
	char pad08[0xb8];
	unsigned __int64 uc0;
	unsigned __int64 uc8;
};
extern void* DAT_1430962c8[];
void FUN_142825a00(Object* apThis);

Object* FUN_1428297f0(Object* apThis)
{
	FUN_142825a00(apThis);
	apThis->pVtable = DAT_1430962c8;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	return apThis;
}
}   // namespace f4m_1428297f0

// @f4 0x142829830
namespace f4m_142829830 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_1430962c8;
extern "C" void FUN_142825b50(Obj*);
void FUN_142829830(Obj* self) { self->m_value = &DAT_1430962c8; FUN_142825b50(self); }
}   // namespace f4m_142829830

// @f4 0x142829850
namespace f4m_142829850 {
// The shared memory manager and its initialisation state.  src: shared header note
extern "C" uint8_t DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" uint8_t DAT_1430962c8[];  // src: RTTI - BSLightingShaderMaterialSkinTint vtable
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void FUN_142825a00(void* material);

// One lighting shader material: its vtable and the two payload pointers the
// factory clears.  src: RTTI (??_7BSLightingShaderMaterialSkinTint@@6B@)
struct BSLightingShaderMaterialSkinTint
{
    void* m_pVtable;          // 0x00
    uint8_t m_auGap08[0xb8];  // 0x08
    void* m_pPayloadC0;       // 0xc0
    void* m_pPayloadC8;       // 0xc8
};

// Allocates and constructs a skin-tint lighting material, or returns NULL.
// src: RTTI (??_7BSLightingShaderMaterialSkinTint@@6B@)
BSLightingShaderMaterialSkinTint* FUN_142829850()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    BSLightingShaderMaterialSkinTint* material =
        (BSLightingShaderMaterialSkinTint*)((MemoryManager*)DAT_1438cc980)->Allocate(0xd0, 0, false);

    if (material != NULL)
    {
        FUN_142825a00(material);
        material->m_pVtable = DAT_1430962c8;
        material->m_pPayloadC0 = NULL;
        material->m_pPayloadC8 = NULL;
        return material;
    }

    return NULL;
}
}   // namespace f4m_142829850

// @f4 0x1428298d0
namespace f4m_1428298d0 {
struct SkinTintColor_1428298d0 {
    float red;
    float green;
    float blue;
    float alpha;
};

struct BSLightingShaderMaterialSkinTint {
    char unknown[0xc0];
    SkinTintColor_1428298d0 tintColor;

    void FUN_1428298d0(const BSLightingShaderMaterialSkinTint& source);
};

void FUN_142825c70(BSLightingShaderMaterialSkinTint* destination,
                   const BSLightingShaderMaterialSkinTint& source);

void BSLightingShaderMaterialSkinTint::FUN_1428298d0(const BSLightingShaderMaterialSkinTint& source)
{
    FUN_142825c70(this, source);
    tintColor = source.tintColor;
}
}   // namespace f4m_1428298d0

// @f4 0x142829930
namespace f4m_142829930 {
struct Object_142829930 {
    char pad00[0xc0];
    char key[0x10];  // C0
};
uint32_t FUN_142825e70(void* object);
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);

// Checksum of the 16-byte key at +0xc0, seeded with FUN_142825e70's value.
uint32_t FUN_142829930(Object_142829930* object)
{
    uint32_t result;
    FUN_141b10740(&result, object->key, 0x10, FUN_142825e70(object));
    return result;
}
}   // namespace f4m_142829930

// @f4 0x142829970
namespace f4m_142829970 {
int FUN_142829970(void* self) { return 5; }
}   // namespace f4m_142829970

// @f4 0x142829980
namespace f4m_142829980 {
struct NiStream;
struct ColorChannels { float red, green, blue; };

struct SkinTintMaterial {
    char base[0xC0];
    ColorChannels tint;
};

void FUN_1428267d0(SkinTintMaterial* material, NiStream* stream);
void FUN_141ba9c70(const ColorChannels* tint, NiStream* stream);

void FUN_142829980(SkinTintMaterial* material, NiStream* stream) {
    FUN_1428267d0(material, stream);
    FUN_141ba9c70(&material->tint, stream);
}
}   // namespace f4m_142829980

// @f4 0x1428299c0
namespace f4m_1428299c0 {
struct NiStream;

struct SkinTintColor {
    float red;
    float green;
    float blue;
};

struct SkinTintMaterial {
    char base[0xc0];
    SkinTintColor tint;
};

extern void FUN_142826a20(SkinTintMaterial*, NiStream*);
extern void FUN_141ba9bc0(SkinTintColor*, NiStream*);

void FUN_1428299c0(SkinTintMaterial* material, NiStream* stream)
{
    FUN_142826a20(material, stream);
    FUN_141ba9bc0(&material->tint, stream);
}
}   // namespace f4m_1428299c0

// @f4 0x142829a00
namespace f4m_142829a00 {
struct HairTintMaterial
{
    const void* dispatch;
    uint8_t baseMaterial[0xb8];
    float tintRed;
    float tintGreen;
    float tintBlue;
};

extern const void* DAT_143096368[];
extern const float DAT_143848c20;
extern const float DAT_143848c24;
extern const float DAT_143848c28;
void FUN_142825a00(HairTintMaterial* material);

HairTintMaterial* FUN_142829a00(HairTintMaterial* material)
{
    FUN_142825a00(material);
    material->dispatch = DAT_143096368;
    memcpy(&material->tintRed, &DAT_143848c20, sizeof(float));
    memcpy(&material->tintGreen, &DAT_143848c24, sizeof(float));
    memcpy(&material->tintBlue, &DAT_143848c28, sizeof(float));
    return material;
}
}   // namespace f4m_142829a00

// @f4 0x142829a50
namespace f4m_142829a50 {
extern uint8_t DAT_143096368[];
extern uint32_t DAT_143848c20;
extern uint32_t DAT_143848c24;
extern uint32_t DAT_143848c28;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_142825a00(uint64_t);

uint64_t * FUN_142829a50(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_142825a00((uint64_t)(destination1));
    *destination1 = (uint64_t)DAT_143096368;
    *(uint32_t *)(destination1 + 0x18) = DAT_143848c20;
    *(uint32_t *)((int64_t)destination1 + 0xc4) = DAT_143848c24;
    *(uint32_t *)(destination1 + 0x19) = DAT_143848c28;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_142829a50

// @f4 0x142829ae0
namespace f4m_142829ae0 {
// Copies the members of another hair tint lighting material: the base material's, then its tint color.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
class BSShaderMaterial;

// Layout after CommonLibF4 NiColor.h.
struct NiColor
{
    float r;
    float g;
    float b;
};

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase
{
public:
    void FUN_142825c70(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (three components, as
// the code copies and saves it).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void FUN_142829ae0(BSShaderMaterial* source);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::FUN_142829ae0(BSShaderMaterial* source)
{
    BSLightingShaderMaterialBase::FUN_142825c70(source);
    kTintColor = reinterpret_cast<BSLightingShaderMaterialHairTint*>(source)->kTintColor;
}
}   // namespace f4m_142829ae0

// @f4 0x142829b30
namespace f4m_142829b30 {
// The material's checksum: a CRC of its tint color, seeded with the base material's checksum for the flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// NiColor after CommonLibF4 NiColor.h.
struct NiColor
{
    float r;
    float g;
    float b;
};

void FUN_141b10740(uint32_t* out, const void* data, uint32_t size, uint32_t previous);   // CalculateCRC32_SIZE (src: F4SE 0.6.23 GameUtilities.h)

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialBase();
    uint32_t FUN_142825e70(uint32_t flags);   // the base material's ComputeCRC32

    unsigned char unknown008[0xB8];
};

// src: RTTI (BSLightingShaderMaterialHairTint); kTintColor after F4SE 0.6.23 NiMaterials.h (declared there as NiColorA;
// the checksum covers its three color values)
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    uint32_t FUN_142829b30(uint32_t flags);   // ComputeCRC32

    NiColor kTintColor;   // 0C0
};

uint32_t BSLightingShaderMaterialHairTint::FUN_142829b30(uint32_t flags)
{
    uint32_t result;
    FUN_141b10740(&result, &kTintColor, sizeof(kTintColor), BSLightingShaderMaterialBase::FUN_142825e70(flags));
    return result;
}
}   // namespace f4m_142829b30

// @f4 0x142829b70
namespace f4m_142829b70 {
int FUN_142829b70(void* self) { return 6; }
}   // namespace f4m_142829b70

// @f4 0x142829b80
namespace f4m_142829b80 {
// Saves a hair tint lighting material: the base material's data, then its tint color.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
struct NiStream;

// Layout after CommonLibF4 NiColor.h.
class NiColor
{
public:
    void FUN_141ba9a10(NiStream* stream);   // writes the color

    float r;
    float g;
    float b;
};

class BSLightingShaderMaterial
{
public:
    void SaveBinary(NiStream* stream);   // name from the shared symbol map
};

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase : public BSLightingShaderMaterial
{
public:
    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (saved as three
// components, so a color without alpha).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void FUN_142829b80(NiStream* stream);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::FUN_142829b80(NiStream* stream)
{
    BSLightingShaderMaterial::SaveBinary(stream);
    kTintColor.FUN_141ba9a10(stream);
}
}   // namespace f4m_142829b80

// @f4 0x142829bc0
namespace f4m_142829bc0 {
// Loads a hair tint lighting material: the base material's data, then its tint color; files older than version
// 0x7A kept the lookup scale in the tint's first component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the stream's header after CommonLibF4 NiStream.h.
struct BSStreamHeader
{
    uint32_t version;
};

struct NiStream
{
    unsigned char unknown000[0x8];
    BSStreamHeader header;
};

// Layout after CommonLibF4 NiColor.h.
class NiColor
{
public:
    void FUN_141ba9980(NiStream* stream);   // reads the color

    float r;
    float g;
    float b;
};

// src: RTTI (BSLightingShaderMaterialBase); fLookupScale as F4SE NiMaterials.h names it.
class BSLightingShaderMaterialBase
{
public:
    void FUN_142826a20(NiStream* stream);   // BSLightingShaderMaterialBase::LoadBinary

    unsigned char unknown000[0xB8];
    float fLookupScale;
    unsigned char unknown0BC[0x4];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (saved as three
// components, so a color without alpha).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void FUN_142829bc0(NiStream* stream);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::FUN_142829bc0(NiStream* stream)
{
    BSLightingShaderMaterialBase::FUN_142826a20(stream);
    kTintColor.FUN_141ba9980(stream);
    if (stream->header.version < 0x7A)
        fLookupScale = kTintColor.r;
}
}   // namespace f4m_142829bc0

// @f4 0x142829c20
namespace f4m_142829c20 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    unsigned IncRefCount() {
        return static_cast<unsigned>(_InterlockedIncrement(&refCount));
    }
    unsigned DecRefCount() {
        unsigned count = static_cast<unsigned>(_InterlockedDecrement(&refCount));
        if (count == 0) DeleteThis();
        return count;
    }
};
struct NiTexture : NiRefObject {};

struct TextureRef {
    NiTexture* texture;
    TextureRef& operator=(const TextureRef& rhs) {
        NiTexture* old = texture;
        NiTexture* next = rhs.texture;
        if (old != next) {
            if (next) next->IncRefCount();
            texture = next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    TextureRef() : texture(0) {}
    TextureRef(const TextureRef& other) : texture(other.texture) {
        NiTexture* next = other.texture;
        if (next) next->IncRefCount();
        texture = next;
    }
};
extern TextureRef DAT_146541ff8, DAT_146542000;
extern float DAT_1438c7c80, DAT_1438c7c84, DAT_1438c7c88, DAT_1438c7c8c, DAT_1438c7c90, DAT_1438c7c94;
struct TerrainColor {
    float r, g, b, a;
};
extern TerrainColor DAT_143848ca0;

struct __declspec(novtable) BSShaderMaterial {
    virtual ~BSShaderMaterial() {}
    virtual BSShaderMaterial* Create();
    unsigned references;
    float uvTransforms[8];
    unsigned hash, id;
};
struct __declspec(novtable) BSLightingShaderMaterialBase : BSShaderMaterial {
    BSLightingShaderMaterialBase();
    float specularColor[3];
    NiTexture* baseTextures[5];
    unsigned clampMode;
    void* textureSet;
    float alpha, refraction, smoothness, specularScale, fresnel;
    float wetness[6];
    float lighting[4];
    unsigned textureLock;
};
struct BSLightingShaderMaterialLandscape : BSLightingShaderMaterialBase {
    virtual BSShaderMaterial* Create();
    virtual ~BSLightingShaderMaterialLandscape();
    BSLightingShaderMaterialLandscape();
    unsigned char layerFlags[3];
    float layerWetness[6][3];
    unsigned layerCount;
    TextureRef diffuse[3], normal[3], masks[3], detail, noise, blend;
    TerrainColor terrainColor;
    void* terrainData;
    unsigned terrainFlags;
};
extern void FUN_142825a00(BSLightingShaderMaterialBase*);
inline BSLightingShaderMaterialBase::BSLightingShaderMaterialBase() { FUN_142825a00(this); }

// src: RTTI BSLightingShaderMaterialLandscape
BSLightingShaderMaterialLandscape::BSLightingShaderMaterialLandscape()
    : layerCount(0), detail(DAT_146541ff8), noise(DAT_146541ff8) {
    terrainColor = DAT_143848ca0;
    terrainData = 0;
    terrainFlags = 0;
    memset(layerFlags, 0, sizeof(layerFlags));
    for (int i = 0; i < 3; ++i) {
        diffuse[i] = DAT_146542000;
        normal[i] = DAT_146541ff8;
        layerWetness[0][i] = DAT_1438c7c80;
        layerWetness[1][i] = DAT_1438c7c84;
        layerWetness[2][i] = DAT_1438c7c88;
        layerWetness[3][i] = DAT_1438c7c8c;
        layerWetness[4][i] = DAT_1438c7c90;
        layerWetness[5][i] = DAT_1438c7c94;
    }
    smoothness = 1.f;
    fresnel = 5.f;
    wetness[0] = DAT_1438c7c80;
    wetness[1] = DAT_1438c7c84;
    wetness[2] = DAT_1438c7c88;
    wetness[3] = DAT_1438c7c8c;
    wetness[4] = DAT_1438c7c90;
    float metalness = DAT_1438c7c94;
    specularScale = 1.f;
    wetness[5] = metalness;
}
}   // namespace f4m_142829c20

// @f4 0x142829ea0
namespace f4m_142829ea0 {
extern "C" void FUN_142825b50(void* self);

struct RefObject_142829ea0
{
    virtual void unk00();
    virtual void Release();
    long refCount;
};

struct BSLightingShaderMaterialLandscape
{
    virtual ~BSLightingShaderMaterialLandscape();
    unsigned char pad08[0x108];
    RefObject_142829ea0* diffuse[3];
    RefObject_142829ea0* normal[3];
    RefObject_142829ea0* smoothSpec[3];
    RefObject_142829ea0* lodBlend;
    RefObject_142829ea0* noise;
    RefObject_142829ea0* detailNormal;
    unsigned char pad170[0x20];
};

static inline void ClearRef_142829ea0(RefObject_142829ea0*& slot)
{
    RefObject_142829ea0* object = slot;
    if (object)
    {
        slot = 0;
        long r = _InterlockedDecrement(&object->refCount);
        if (!r)
            object->Release();
    }
}

static inline void ReleaseRef_142829ea0(RefObject_142829ea0* object)
{
    if (object)
    {
        long r = _InterlockedDecrement(&object->refCount);
        if (!r)
            object->Release();
    }
}

// src: PC_PDB_2019 0x142829ea0
BSLightingShaderMaterialLandscape::~BSLightingShaderMaterialLandscape()
{
    RefObject_142829ea0** p = normal;
    for (size_t index = 3; index != 0; --index)
    {
        ClearRef_142829ea0(p[-3]);
        ClearRef_142829ea0(p[0]);
        ++p;
    }

    ClearRef_142829ea0(lodBlend);
    ClearRef_142829ea0(noise);

    ReleaseRef_142829ea0(detailNormal);
    ReleaseRef_142829ea0(noise);
    ReleaseRef_142829ea0(lodBlend);

    RefObject_142829ea0** q = &lodBlend;
    int count = 2;
    do {
        --q;
        ReleaseRef_142829ea0(q[0]);
    } while (--count >= 0);

    RefObject_142829ea0** r = smoothSpec;
    count = 2;
    do {
        --r;
        ReleaseRef_142829ea0(r[0]);
    } while (--count >= 0);

    RefObject_142829ea0** s = normal;
    count = 2;
    do {
        --s;
        ReleaseRef_142829ea0(s[0]);
    } while (--count >= 0);

    FUN_142825b50(this);
}
}   // namespace f4m_142829ea0
