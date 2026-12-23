// src/f4staging/f4blk_141120000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411240a0
namespace f4m_1411240a0 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	char pad170[0x20];
	volatile unsigned __int64 u190;
	volatile unsigned __int64 u198;
	volatile unsigned int u1a0;
	volatile unsigned char u1a4;
};
extern void* DAT_142d6cb88[];
void FUN_1411ed6e0(Object* apThis);

Object* FUN_1411240a0(Object* apThis)
{
	FUN_1411ed6e0(apThis);
	apThis->pVtable = DAT_142d6cb88;
	apThis->u168 = 0;
	apThis->u190 = 0;
	apThis->u198 = 0;
	apThis->u1a4 = 0;
	apThis->u1a0 = 0x10000;
	return apThis;
}
}   // namespace f4m_1411240a0

// @f4 0x141124170
namespace f4m_141124170 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* FUN_1411367e0();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* FUN_141124170(LayoutData8* object)
{
    DataLayout* layout = FUN_1411367e0();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_141124170

// @f4 0x1411241f0
namespace f4m_1411241f0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1411241f0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1411241f0

// @f4 0x141124280
namespace f4m_141124280 {
struct Object
{
	unsigned __int64 u0;
};
void FUN_141124170(Object* apThis);

Object* FUN_141124280(Object* apThis)
{
	FUN_141124170(apThis);
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_141124280

// @f4 0x141124310
namespace f4m_141124310 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlankingMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFlankingMovement (src: RTTI)
extern const void* const DAT_142d6b910[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "FlankingMovement": constructor of CombatBehaviorTreeFlankingMovement
CombatBehaviorTreeFlankingMovement* ConstructCombatBehaviorTreeFlankingMovement(CombatBehaviorTreeFlankingMovement* tree)
{
    FUN_1410c9500(tree, "FlankingMovement");
    tree->vtable = DAT_142d6b910;
    return tree;
}
}   // namespace f4m_141124310

// @f4 0x141124560
namespace f4m_141124560 {
void FUN_141124610(void* apThis);

void* FUN_141124560(void* apThis)
{
	FUN_141124610(apThis);
	return apThis;
}
}   // namespace f4m_141124560

// @f4 0x141124610
namespace f4m_141124610 {
struct Ref_141124610 {
    char pad[8];
    long refCount;
};

struct DstWrap_1408592b0 {
    void* table;
};

struct SrcTable_1408592b0 {
    void ScatterTable_CopyTo_1408592b0(DstWrap_1408592b0* dst);
    uint32_t pad0;
    uint32_t count;
    uint32_t free;
};


struct Obj_141124610 {
    uint64_t a, b, c;
    Ref_141124610* r18;
    Ref_141124610* r20;
    uint64_t table;
    SrcTable_1408592b0 src;
};

void FUN_14085cfa0(void* sub, uint32_t n);

Obj_141124610* FUN_141124610(Obj_141124610* self, const Obj_141124610* other) {
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->r18 = other->r18;
    Ref_141124610* p = other->r18;
    if (p)
        _InterlockedIncrement(&p->refCount);
    self->r18 = p;
    self->r20 = other->r20;
    Ref_141124610* q = other->r20;
    if (q)
        _InterlockedIncrement(&q->refCount);
    SrcTable_1408592b0* src = (SrcTable_1408592b0*)&other->src;
    uint64_t* dst = &self->table;
    self->r20 = q;
    FUN_14085cfa0(dst + 1, src->count - src->free);
    DstWrap_1408592b0 wrap;
    wrap.table = dst;
    src->ScatterTable_CopyTo_1408592b0(&wrap);
    return self;
}
}   // namespace f4m_141124610

// @f4 0x141124cd0
namespace f4m_141124cd0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_1411367e0(void* object);

void FUN_141124cd0(void* object) {
    PointerArray* children = FUN_1411367e0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141124cd0

// @f4 0x141124d30
namespace f4m_141124d30 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_1411367e0(void* object);

void FUN_141124d30(void* object) {
    PointerArray* children = FUN_1411367e0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141124d30

// @f4 0x141124e70
namespace f4m_141124e70 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1408638f0.
struct PointerOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void FUN_1408638f0();
};

// Tears down the member at +0x230 through FUN_140861d80, releases the pointers at +0x220, +0x218, +0x1f8, then tears the base part down.
struct TripleReleaseOwner : PointerOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	void*                  m_unk200;     // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	NiPointer<NiRefObject> m_object218;  // 218
	NiPointer<NiRefObject> m_object220;  // 220
	void*                  m_unk228;     // 228
	MemberAt30             m_member;       // 230

	void FUN_141124e70();
};

void TripleReleaseOwner::FUN_141124e70()
{
	FUN_140861d80(&m_member);
	m_object220.Release();
	m_object218.Release();
	m_object1F8.Release();
	PointerOwnerBase::FUN_1408638f0();
}
}   // namespace f4m_141124e70

// @f4 0x141124ef0
namespace f4m_141124ef0 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1408638f0.
struct PointerOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void FUN_1408638f0();
};

// Tears down the member at +0x230 through FUN_140861d80, releases the pointers at +0x220, +0x218, +0x1f8, then tears the base part down.
struct TripleReleaseOwnerB : PointerOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	void*                  m_unk200;     // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	NiPointer<NiRefObject> m_object218;  // 218
	NiPointer<NiRefObject> m_object220;  // 220
	void*                  m_unk228;     // 228
	MemberAt30             m_member;       // 230

	void FUN_141124ef0();
};

void TripleReleaseOwnerB::FUN_141124ef0()
{
	FUN_140861d80(&m_member);
	m_object220.Release();
	m_object218.Release();
	m_object1F8.Release();
	PointerOwnerBase::FUN_1408638f0();
}
}   // namespace f4m_141124ef0

// @f4 0x141124f70
namespace f4m_141124f70 {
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

struct MemberAt30
{
	void* m_data;  // 00
};

void FUN_140861d80(MemberAt30* a_member);

// The base part, torn down by FUN_1408638f0, which hands back a pointer.
struct CountedOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void* FUN_1408638f0();
};

// Tears down the member at +0x238 through FUN_140861d80, releases the pointers at +0x228, +0x220, +0x200, +0x1f8, then tears the base part down and returns what that teardown returns.
struct QuadReleaseOwner : CountedOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	NiPointer<NiRefObject> m_object200;  // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	void*                  m_unk218;     // 218
	NiPointer<NiRefObject> m_object220;  // 220
	NiPointer<NiRefObject> m_object228;  // 228
	void*                  m_unk230;     // 230
	MemberAt30             m_member;       // 238

	void* FUN_141124f70();
};

void* QuadReleaseOwner::FUN_141124f70()
{
	FUN_140861d80(&m_member);
	m_object228.Release();
	m_object220.Release();
	m_object200.Release();
	m_object1F8.Release();
	return CountedOwnerBase::FUN_1408638f0();
}
}   // namespace f4m_141124f70
