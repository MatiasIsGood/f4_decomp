// src/f4staging/f4blk_142820000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1428282d0
namespace f4m_1428282d0 {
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



extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialGlowmap@@6B@ at DAT_143095fa8, the vtable the inlined constructor installs).
extern void* DAT_143095fa8;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541ff8;

// A BSLightingShaderMaterialGlowmap (0xc8 bytes): the base material part (built by FUN_142825a00), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct GlowmapMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_142825a00();

	GlowmapMaterialNew()
	{
		FUN_142825a00();
		m_unk00 = &DAT_143095fa8;
		m_objectC0.m_object = DAT_146541ff8;
		NiRefObject* object = DAT_146541ff8;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
GlowmapMaterialNew* FUN_1428282d0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(GlowmapMaterialNew), 0, false);
	return new (memory) GlowmapMaterialNew;
}
}   // namespace f4m_1428282d0

// @f4 0x142828650
namespace f4m_142828650 {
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



extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialParallax@@6B@ at DAT_143096048, the vtable the inlined constructor installs).
extern void* DAT_143096048;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541fc0;

// A BSLightingShaderMaterialParallax (0xc8 bytes): the base material part (built by FUN_142825a00), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct ParallaxMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_142825a00();

	ParallaxMaterialNew()
	{
		FUN_142825a00();
		m_unk00 = &DAT_143096048;
		m_objectC0.m_object = DAT_146541fc0;
		NiRefObject* object = DAT_146541fc0;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
ParallaxMaterialNew* FUN_142828650()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(ParallaxMaterialNew), 0, false);
	return new (memory) ParallaxMaterialNew;
}
}   // namespace f4m_142828650

// @f4 0x142828f80
namespace f4m_142828f80 {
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



extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialDismemberment@@6B@ at DAT_143096188, the vtable the inlined constructor installs).
extern void* DAT_143096188;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541fc0;

// A BSLightingShaderMaterialDismemberment (0xc8 bytes): the base material part (built by FUN_142825a00), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct DismembermentMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void FUN_142825a00();

	DismembermentMaterialNew()
	{
		FUN_142825a00();
		m_unk00 = &DAT_143096188;
		m_objectC0.m_object = DAT_146541fc0;
		NiRefObject* object = DAT_146541fc0;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
DismembermentMaterialNew* FUN_142828f80()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(sizeof(DismembermentMaterialNew), 0, false);
	return new (memory) DismembermentMaterialNew;
}
}   // namespace f4m_142828f80
