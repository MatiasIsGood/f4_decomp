// src/f4staging/f4blk_142400000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142404710
namespace f4m_142404710 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13f60[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142404710();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142404710()
{
    FUN_142166e80(this);
    vftable = DAT_142f13f60;
    return this;
}
}   // namespace f4m_142404710

// @f4 0x142404740
namespace f4m_142404740 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f13fc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142404740();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142404740()
{
    FUN_14205f840(this);
    vftable = DAT_142f13fc0;
    return this;
}
}   // namespace f4m_142404740

// @f4 0x142404770
namespace f4m_142404770 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f140e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142404770();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142404770()
{
    FUN_142166e80(this);
    vftable = DAT_142f140e0;
    return this;
}
}   // namespace f4m_142404770

// @f4 0x1424047a0
namespace f4m_1424047a0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
	void** pVtable70;
};
extern void* DAT_142f14140[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142eb3fa0[];
extern void* DAT_142ca0dd4[];
extern void* DAT_142eb3fa8[];
extern void* DAT_142eb3fb0[];
extern void* DAT_142eb3fb8[];

Object* FUN_1424047a0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f14140;
	apThis->pVtable50 = DAT_142eb3fa0;
	apThis->pVtable58 = DAT_142ca0dd4;
	apThis->pVtable60 = DAT_142eb3fa8;
	apThis->pVtable68 = DAT_142eb3fb0;
	apThis->pVtable70 = DAT_142eb3fb8;
	return apThis;
}
}   // namespace f4m_1424047a0

// @f4 0x142404800
namespace f4m_142404800 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f14210[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142404800();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142404800()
{
    FUN_142166e80(this);
    vftable = DAT_142f14210;
    return this;
}
}   // namespace f4m_142404800

// @f4 0x142404830
namespace f4m_142404830 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f14270[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142404830();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142404830()
{
    FUN_14205f840(this);
    vftable = DAT_142f14270;
    return this;
}
}   // namespace f4m_142404830

// @f4 0x142404860
namespace f4m_142404860 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f14360[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142404860();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142404860()
{
    FUN_142166e80(this);
    vftable = DAT_142f14360;
    return this;
}
}   // namespace f4m_142404860

// @f4 0x142404890
namespace f4m_142404890 {
extern "C" void FUN_14205f840(void* self);
extern "C" void* DAT_142f143c0;
extern "C" const char DAT_142f14348[];
extern "C" const char DAT_142c9c200[];
extern "C" const char DAT_142f14338[];

extern "C" void* FUN_142404890(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_14205f840(self);
    *reinterpret_cast<void**>(p) = &DAT_142f143c0;
    *reinterpret_cast<const char**>(p + 0x50) = DAT_142f14348;
    *reinterpret_cast<const char**>(p + 0x58) = DAT_142c9c200;
    *reinterpret_cast<const char**>(p + 0x60) = DAT_142f14338;
    return self;
}
}   // namespace f4m_142404890

// @f4 0x142404910
namespace f4m_142404910 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_142404910(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_142404910

// @f4 0x1424049c0
namespace f4m_1424049c0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1424049c0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1424049c0

// @f4 0x142404a40
namespace f4m_142404a40 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404a40(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404a40

// @f4 0x142404ac0
namespace f4m_142404ac0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404ac0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404ac0

// @f4 0x142404b40
namespace f4m_142404b40 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404b40(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404b40

// @f4 0x142404ba0
namespace f4m_142404ba0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404ba0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404ba0

// @f4 0x142404c10
namespace f4m_142404c10 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404c10(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404c10

// @f4 0x142404c70
namespace f4m_142404c70 {
extern "C" void FUN_14206bcd0(void* self);
extern "C" void FUN_1420c6790(void* self);

struct Cls_142404c70 {
    uint8_t unk00[0x70];
    void* ptr70;
};

extern "C" void FUN_142404c70(Cls_142404c70* self)
{
    void* p = self->ptr70;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptr70 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            FUN_14206bcd0(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((v & 0x3FFFFF) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v - 1;
            FUN_1420c6790(p);
        }
    }
    FUN_14206bcd0(self);
}
}   // namespace f4m_142404c70

// @f4 0x142404cc0
namespace f4m_142404cc0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404cc0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404cc0

// @f4 0x142404d30
namespace f4m_142404d30 {
// FUN_142404d30: Scaleform::GFx::AS3::ClassTraits::fl_ui::MouseCursor::~MouseCursor
// src: PDB 1.10.155

// Scaleform::GFx::AS3::Traits::~Traits
extern "C" __int64 FUN_14206e3c0(__int64);

// Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal
extern "C" void FUN_1420c6790(void*);

// Stand-in for the Traits object with refcount at offset 0x20
struct ScaleformTraits {
    char pad[0x20];
    unsigned int RefCount;
    char pad2[0x100 - 0x24]; // size doesn't matter, just for offset
};

// Stand-in for the class containing ITraits at offset 0xc8
struct MouseCursor {
    char pad[0xC8];
    ScaleformTraits* ITraits_pObject;
};

void FUN_142404d30(MouseCursor* cursor) {
    ScaleformTraits* pObject = cursor->ITraits_pObject;
    if (pObject != nullptr) {
        if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
            cursor->ITraits_pObject = reinterpret_cast<ScaleformTraits*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            FUN_14206e3c0(reinterpret_cast<__int64>(cursor));
            return;
        }
        unsigned int RefCount = pObject->RefCount;
        if ((RefCount & 0x3FFFFF) != 0) {
            pObject->RefCount = RefCount - 1;
            FUN_1420c6790(pObject);
        }
    }
    FUN_14206e3c0(reinterpret_cast<__int64>(cursor));
}
}   // namespace f4m_142404d30

// @f4 0x142404da0
namespace f4m_142404da0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404da0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404da0

// @f4 0x142404e10
namespace f4m_142404e10 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_142404e10(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_142404e10

// @f4 0x142404e80
namespace f4m_142404e80 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_142404e80(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142404e80

// @f4 0x142404ef0
namespace f4m_142404ef0 {
// Owner deleting destructor: releases the owner's resources and, when bit 0 of the flags is set, frees it to the heap
// at DAT_146577eb0.  src: symbol map (Owner::ReleaseResources)

class IMemoryHeap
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
	virtual void Free(void* a_memory);  // 60
};

extern IMemoryHeap* DAT_146577eb0;

class Owner
{
public:
	void ReleaseResources();
	Owner* FUN_142404ef0(uint32_t a_flags);
};

Owner* Owner::FUN_142404ef0(uint32_t a_flags)
{
	ReleaseResources();
	if (a_flags & 1)
		DAT_146577eb0->Free(this);
	return this;
}
}   // namespace f4m_142404ef0

// @f4 0x142404f30
namespace f4m_142404f30 {
class MemoryHeap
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_142219160(void* apThis);

void* FUN_142404f30(void* apThis, unsigned int auiFlags)
{
	FUN_142219160(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142404f30

// @f4 0x142404f70
namespace f4m_142404f70 {
extern "C" void FUN_1420c6790(void* object);
extern "C" void FUN_14206e3c0(void* self);

// The allocator singleton: a virtual interface whose Free slot the deleting destructor uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* DAT_146577eb0;

// The reference-counted object reached through the tagged slot.  src: reasoned name
struct RefCounted {
    char pad00[0x20];
    uint32_t count;  // 0x20
};

// The object that owns the tagged reference slot.  src: reasoned name
struct PackageDataOwner {
    char pad00[0xc8];
    void* slot;  // 0xc8
};

// Releases the tagged reference, destroys the object and frees its storage when asked.  src: reasoned name
PackageDataOwner* PackageDataOwner_Destroy(PackageDataOwner* self, unsigned int flags)
{
    void* tagged = self->slot;
    if (tagged != NULL) {
        if (((uintptr_t)tagged & 1) != 0) {
            self->slot = (void*)((uintptr_t)tagged - 1);
        } else {
            RefCounted* object = (RefCounted*)tagged;
            if ((object->count & 0x3fffff) != 0) {
                object->count = object->count - 1;
                FUN_1420c6790(object);
            }
        }
    }

    FUN_14206e3c0(self);

    if ((flags & 1) != 0)
        DAT_146577eb0->Free(self);
    return self;
}
}   // namespace f4m_142404f70

// @f4 0x142404fe0
namespace f4m_142404fe0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142404fe0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142404fe0
