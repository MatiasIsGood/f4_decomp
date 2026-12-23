// src/f4staging/f4blk_142130000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142134070
namespace f4m_142134070 {
extern void FUN_1421281b0(void);

int * FUN_142134070(int *argument1,int *argument2)
{
  int value1;
  int64_t value2;

  value1 = *argument2;
  *argument1 = value1;
  value2 = *(int64_t *)(argument2 + 2);
  *(int64_t *)(argument1 + 2) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    FUN_1421281b0();
  }
  return argument1;
}
}   // namespace f4m_142134070

// @f4 0x142134120
namespace f4m_142134120 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_1421247a0(void*, Object*, void*);

void* FUN_142134120(void* apArg1, Object* apArg2)
{
    FUN_1421247a0(apArg1, apArg2, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142134120

// @f4 0x142134140
namespace f4m_142134140 {
void FUN_1421247a0(void*, void*, void*);

void* FUN_142134140(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1421247a0(apArg1, apArg3, apArg2);
    return apArg1;
}
}   // namespace f4m_142134140

// @f4 0x142134190
namespace f4m_142134190 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void FUN_142122aa0(void*, void*);

void* FUN_142134190(Object2* apArg1, Object* apArg2)
{
    FUN_142122aa0(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_142134190

// @f4 0x1421341c0
namespace f4m_1421341c0 {
void FUN_142122ec0(void*);

void* FUN_1421341c0(void* apArg1)
{
    FUN_142122ec0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421341c0

// @f4 0x1421341e0
namespace f4m_1421341e0 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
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
    virtual void* vf10(void*, int);
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eba320[];
extern unsigned char DAT_142eba330[];

Object* FUN_1421341e0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m18 = apArg3;
    (&apArg1->m0)[0] = DAT_142d274a0;
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = DAT_142eba320;
    int zero = 0;
    apArg1->m10 = (apArg2->vf10(apArg3, zero));
    (&apArg1->m0)[0] = DAT_142eba330;
    return apArg1;
}
}   // namespace f4m_1421341e0

// @f4 0x142134330
namespace f4m_142134330 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
    int m14;
    int m18;
    int m1c;
    unsigned char m20;
    uint8_t pad21[0x17];
    void* m38;
    unsigned char m40;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142eba360[];
extern "C" void FUN_142136d10(Object2*, uint64_t, unsigned char);

Object* FUN_142134330(Object* apArg1, uint32_t apArg2, unsigned char apArg3)
{
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eba360;
    (&apArg1->m10)[0] = 0x30;
    apArg1->m14 = 3;
    apArg1->m18 = 0x400;
    apArg1->m1c = 0x400;
    Object2* sub = (Object2*)&apArg1->m20;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = apArg3;
    FUN_142136d10(sub, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_142134330

// @f4 0x1421343c0
namespace f4m_1421343c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_1421343c0(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_1421343c0

// @f4 0x142134450
namespace f4m_142134450 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_142134450(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_142134450

// @f4 0x1421344c0
namespace f4m_1421344c0 {
// src: PC_PDB_2019 0x1421344c0
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<...>

struct SF_RefObject {
    uint64_t reserved0;
    volatile long refCount;
};

struct SF_AllocVtbl {
    uint8_t reserved[0x60];
    void (*Deallocate)(void* alloc, void* ptr);
};

struct SF_Allocator {
    SF_AllocVtbl* vtbl;
};

extern SF_Allocator* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy {
    uint8_t reserved[8];
};

template <class T, int N>
struct AllocatorLH {};

namespace GFx {
namespace ImportData {

struct Symbol {
    SF_RefObject* pRef;
    uint64_t reserved8;
};

}  // namespace ImportData
}  // namespace GFx
}  // namespace Scaleform

struct ArrayData {
    Scaleform::GFx::ImportData::Symbol* Data;
    uint64_t Size;
    Scaleform::ArrayDefaultPolicy Policy;
};

void FUN_1421344c0(ArrayData* self) {
    uint64_t count = self->Size;
    Scaleform::GFx::ImportData::Symbol* elem = self->Data + count - 1;
    if (count) {
        do {
            SF_RefObject* obj = reinterpret_cast<SF_RefObject*>(reinterpret_cast<uintptr_t>(elem->pRef) & ~static_cast<uintptr_t>(3));
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                SF_Allocator* alloc = DAT_146577eb0;
                alloc->vtbl->Deallocate(alloc, obj);
            }
            --elem;
        } while (--count);
    }
    SF_Allocator* alloc = DAT_146577eb0;
    alloc->vtbl->Deallocate(alloc, self->Data);
}
}   // namespace f4m_1421344c0

// @f4 0x142134540
namespace f4m_142134540 {
// src: PC_PDB_2019 0x142134540
class MemMgr_142134540
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_142134540* DAT_146577eb0;

struct Elem_142134540
{
	virtual ~Elem_142134540();

	char m_pad[0x38];
};

class Array_142134540
{
public:
	Elem_142134540* m_pData;
	unsigned __int64 m_uiSize;

	~Array_142134540();
};

// src: PC_PDB_2019 0x142134540
Array_142134540::~Array_142134540()
{
	Elem_142134540* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem_142134540* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem_142134540();
			--p;
		} while (--uiCount != 0);
	}

	if (m_pData != 0)
	{
		MemMgr_142134540& mgr = *DAT_146577eb0;
		mgr.Free(m_pData);
	}
}
}   // namespace f4m_142134540

// @f4 0x1421345b0
namespace f4m_1421345b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_1421345b0(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_1421345b0

// @f4 0x142134630
namespace f4m_142134630 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_142134630(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = argument1[1];
  value1 = (uint64_t *)(*argument1 + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_142134630

// @f4 0x1421346f0
namespace f4m_1421346f0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

struct GlobalHeap
{
    static MemoryHeap& get() { return *DAT_146577eb0; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};
template <class T> struct FixedSizeHash {};

namespace GFx {

class Resource
{
public:
    void Release();
};

class ImageResource : public Resource {};
struct ResourceId { unsigned int Id; };

template <class T>
class ResourcePtr
{
public:
    ~ResourcePtr() throw()
    {
        if (Type == 0 && pResource)
            pResource->Release();
    }
    int Type;
    Resource* pResource;
};

}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<GFx::ResourceId, GFx::ResourcePtr<GFx::ImageResource>, FixedSizeHash<GFx::ResourceId> > ImageNode_1421346f0;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    ImageNode_1421346f0 value;      // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421346f0
template <>
HashSetBase<ImageNode_1421346f0, ImageNode_1421346f0::NodeHashF, ImageNode_1421346f0::NodeAltHashF,
            AllocatorLH<GFx::ResourceId, 261>, HashsetCachedNodeEntry<ImageNode_1421346f0, ImageNode_1421346f0::NodeHashF> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421346f0

// @f4 0x142134890
namespace f4m_142134890 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eba320[];
void FUN_14210ead0(void*);

void FUN_142134890(Object* apArg1)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    DAT_146577eb0->vf12(value);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142134890

// @f4 0x142134910
namespace f4m_142134910 {
struct Object_142138f80;

struct RefCountedBlock_142134910
{
    uint64_t unk00;              
    long refCount;               
};

struct Owner_142134910
{
    uint8_t unk00[0x20];         
    uintptr_t blockB;            
    uint8_t unk28[0x8];          
    uintptr_t blockA;            
};

struct Allocator_142134910
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_142138f80* DAT_146577eb0;

void FUN_14210eae0(Owner_142134910* owner);

void FUN_142134910(Owner_142134910* owner)
{
    RefCountedBlock_142134910* first = (RefCountedBlock_142134910*)(owner->blockA & ~(uintptr_t)3);
    if (_InterlockedDecrement(&first->refCount) == 0)
        (*reinterpret_cast<Allocator_142134910**>(&DAT_146577eb0))->unk60(first);

    RefCountedBlock_142134910* second = (RefCountedBlock_142134910*)(owner->blockB & ~(uintptr_t)3);
    if (_InterlockedDecrement(&second->refCount) == 0)
        (*reinterpret_cast<Allocator_142134910**>(&DAT_146577eb0))->unk60(second);

    FUN_14210eae0(owner);
}
}   // namespace f4m_142134910

// @f4 0x142134a00
namespace f4m_142134a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_14210eae0(void*);
void FUN_142128e20(void*);

void FUN_142134a00(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        FUN_142128e20(apArg1->m18);
    }
    FUN_14210eae0(apArg1);
}
}   // namespace f4m_142134a00

// @f4 0x142134a50
namespace f4m_142134a50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eba320[];
void FUN_14210ead0(void*);

void FUN_142134a50(Object* apArg1)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    DAT_146577eb0->vf12(value);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142134a50

// @f4 0x142134a90
namespace f4m_142134a90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void FUN_14210ead0(void*);

void FUN_142134a90(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2();
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142134a90

// @f4 0x142134ac0
namespace f4m_142134ac0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14210eae0(uint64_t);
extern void FUN_1421346f0(uint64_t);

void FUN_142134ac0(int64_t argument1)
{
  uint64_t *value1;
  int64_t value2;

  FUN_1421346f0((uint64_t)(argument1 + 0x38));
  value2 = *(int64_t *)(argument1 + 0x28);
  value1 = (uint64_t *)(*(int64_t *)(argument1 + 0x20) + -0x40 + value2 * 0x40);
  for (; value2 != 0; value2 = value2 + -1) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
    value1 = value1 + -8;
  }
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  FUN_14210eae0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142134ac0

// @f4 0x142134b60
namespace f4m_142134b60 {
struct Object;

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
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_142134b60(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x102;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142134b60

// @f4 0x142134c30
namespace f4m_142134c30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142134c30(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142134c30

// @f4 0x142134c70
namespace f4m_142134c70 {
// src: PC_PDB_2019 0x142134c70
namespace Scaleform
{
	class Unnamed_142134c70;
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_142134c70>;
}
}   // namespace f4m_142134c70

// @f4 0x142134cb0
namespace f4m_142134cb0 {
// src: PC_PDB_2019 0x142134cb0
namespace Scaleform
{
	class Unnamed_142134cb0;
	void FUN_14210ecb0(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ecb0(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_142134cb0>;
}
}   // namespace f4m_142134cb0

// @f4 0x142134d10
namespace f4m_142134d10 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void FUN_1421281b0(void*, Object*);
void FUN_142128e20(void*);

void* FUN_142134d10(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 == 0)
    {
        if (apArg2->m8 != 0)
        {
            FUN_1421281b0(apArg2->m8, apArg2);
        }
    }
    if (apArg1->m0 == 0)
    {
        if (apArg1->m8 != 0)
        {
            FUN_142128e20(apArg1->m8);
        }
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142134d10

// @f4 0x142134ef0
namespace f4m_142134ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void FUN_140003110(Object*);
void FUN_142128e20(void*, int);

Object* FUN_142134ef0(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            FUN_142128e20(apArg1->m10, apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134ef0

// @f4 0x142134f30
namespace f4m_142134f30 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142134f30(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134f30

// @f4 0x142134f70
namespace f4m_142134f70 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142134f70(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134f70

// @f4 0x142134fb0
namespace f4m_142134fb0 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142134fb0(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134fb0

// @f4 0x142134ff0
namespace f4m_142134ff0 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142134ff0(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142134ff0
