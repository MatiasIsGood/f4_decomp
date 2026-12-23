// src/f4staging/f4blk_140130000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140138050
namespace f4m_140138050 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140138050(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138050

// @f4 0x1401380a0
namespace f4m_1401380a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401380a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401380a0

// @f4 0x1401380f0
namespace f4m_1401380f0 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
};
extern void* DAT_142c57c48[];

Object* FUN_1401380f0(Object* apThis)
{
	apThis->pVtable = DAT_142c57c48;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401380f0

// @f4 0x140138110
namespace f4m_140138110 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* DAT_142c57c48[];
extern void* DAT_142c4bf38[];

void FUN_140138110(Object* apThis)
{
	apThis->pVtable = DAT_142c57c48;
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140138110

// @f4 0x140138150
namespace f4m_140138150 {
// Does nothing (an empty override or callback).
void FUN_140138150()
{
}
}   // namespace f4m_140138150

// @f4 0x140138160
namespace f4m_140138160 {
// Clears an attack data component's data: releases its attack data map.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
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

// src: RTTI (BGSAttackDataMap)
class BGSAttackDataMap : public NiRefObject
{
};

// src: RTTI (BGSAttackDataForm); attackDataMap after CommonLibF4 FormComponents.h.
class BGSAttackDataForm
{
public:
    virtual ~BGSAttackDataForm();

    void FUN_140138160();

    NiPointer<BGSAttackDataMap> attackDataMap;
};

void BGSAttackDataForm::FUN_140138160()
{
    attackDataMap = 0;
}
}   // namespace f4m_140138160

// @f4 0x140138190
namespace f4m_140138190 {
class AttackData {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class BaseFormComponent {
public:
    virtual void V00();
};

class BGSAttackDataForm : public BaseFormComponent {
public:
    AttackData* data;
};

struct AttackHolder {
    void* unk00;
    AttackData* data;
};

void FUN_140138190(AttackHolder* self, BaseFormComponent* component)
{
    BGSAttackDataForm* form = dynamic_cast<BGSAttackDataForm*>(component);
    if (form) {
        AttackData* source = form->data;
        AttackData* old = self->data;
        if (source) {
            if (old == source)
                return;
            _InterlockedIncrement((long*)&source->refCount);
            self->data = source;
        } else {
            if (!old)
                return;
            self->data = 0;
        }
        if (old) {
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
                old->DeleteThis();
        }
    }
}
}   // namespace f4m_140138190

// @f4 0x140138210
namespace f4m_140138210 {
extern "C" void FUN_140138380(void* self);
extern "C" void FUN_1406a3ef0(void* self, void* a, void* b);

extern "C" void FUN_140138210(void* self, void* a, void* b)
{
    if (b == nullptr) {
        return;
    }
    FUN_140138380(self);
    FUN_1406a3ef0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8), a, b);
}
}   // namespace f4m_140138210

// @f4 0x140138380
namespace f4m_140138380 {
// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t refCount;         // +0x08
};

// The owner holding one reference-counted slot.  src: reasoned name
struct Owner {
    char pad00[8];
    RefCounted* object;       // +0x08
};

extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* memoryManager, int32_t* state);
extern "C" RefCounted* FUN_1406a3dd0(void* memory);

// Creates the owner's object once and stores it with an added reference.
// src: reasoned name
void FUN_140138380(Owner* self)
{
    if (self->object != NULL)
        return;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    RefCounted* object = (RefCounted*)((MemoryManager*)DAT_1438cc980)->Allocate(0x48, 0, false);
    if (object != NULL)
        object = FUN_1406a3dd0(object);

    RefCounted* previous = self->object;
    if (previous != object) {
        if (object != NULL)
            _InterlockedIncrement((long*)&object->refCount);

        self->object = object;

        if (previous != NULL && _InterlockedDecrement((long*)&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_140138380

// @f4 0x140138410
namespace f4m_140138410 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void FUN_140138410(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_140138410(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_140138410

// @f4 0x140138450
namespace f4m_140138450 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140138450(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140138450

// @f4 0x140138460
namespace f4m_140138460 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140138460(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138460

// @f4 0x1401384e0
namespace f4m_1401384e0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401384e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401384e0

// @f4 0x140138570
namespace f4m_140138570 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140138570(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140138570

// @f4 0x140138590
namespace f4m_140138590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140138590(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140138590

// @f4 0x1401385e0
namespace f4m_1401385e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401385e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401385e0

// @f4 0x140138630
namespace f4m_140138630 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void FUN_1400041b0(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_1400041b0(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool FUN_140138630(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140138630

// @f4 0x140138700
namespace f4m_140138700 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140138700(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140138700

// @f4 0x140138740
namespace f4m_140138740 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140138740(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140138740

// @f4 0x1401387a0
namespace f4m_1401387a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct RefObject1401387a0 {
    virtual ~RefObject1401387a0();
    virtual void DeleteThis();

    volatile long refCount;
};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw() {}
};

// src: RTTI
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual ~BGSAttackDataForm() throw()
    {
        RefObject1401387a0* map = attackDataMap;
        if (map && _InterlockedDecrement(&map->refCount) == 0)
            map->DeleteThis();
    }

    RefObject1401387a0* attackDataMap;
};

// Deleting destructor: drops the attack data map and frees the component when asked to.
BGSAttackDataForm* FUN_1401387a0(BGSAttackDataForm* form, uint32_t flags)
{
    form->BGSAttackDataForm::~BGSAttackDataForm();
    if (flags & 1)
        FUN_141b0f2e0(GetMemoryManager(), form, false);
    return form;
}
}   // namespace f4m_1401387a0

// @f4 0x140138930
namespace f4m_140138930 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140138930(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138930

// @f4 0x140138980
namespace f4m_140138980 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140138980(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140138980

// @f4 0x1401389d0
namespace f4m_1401389d0 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
};
extern void* DAT_142c57da8[];

Object* FUN_1401389d0(Object* apThis)
{
	apThis->pVtable = DAT_142c57da8;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401389d0

// @f4 0x1401389f0
namespace f4m_1401389f0 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_1401389f0(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_1401389f0

// @f4 0x140138a10
namespace f4m_140138a10 {
struct Object_140138a10
{
    void FUN_140138a10();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object_140138a10::FUN_140138a10()
{
    value = 0;
}
}   // namespace f4m_140138a10

// @f4 0x140138a20
namespace f4m_140138a20 {
// Does nothing (an empty override or callback).
void FUN_140138a20()
{
}
}   // namespace f4m_140138a20

// @f4 0x140138a30
namespace f4m_140138a30 {
// Does nothing (an empty override or callback).
void FUN_140138a30()
{
}
}   // namespace f4m_140138a30

// @f4 0x140138a40
namespace f4m_140138a40 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d5ca0[];
extern unsigned char DAT_1436cdee8[];

void FUN_140138a40(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142936c62(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436d5ca0), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    return;
}
}   // namespace f4m_140138a40

// @f4 0x140138a90
namespace f4m_140138a90 {
// An object with a 32-bit mask at +0x8.
struct MaskHolder_140138a90
{
	void* unk00;          // 00
	unsigned int m_mask;  // 08

	bool FUN_140138a90(const MaskHolder_140138a90& a_other) const;
};

// True when the two masks share a bit.
bool MaskHolder_140138a90::FUN_140138a90(const MaskHolder_140138a90& a_other) const
{
	return (m_mask & a_other.m_mask) != 0;
}
}   // namespace f4m_140138a90

// @f4 0x140138aa0
namespace f4m_140138aa0 {
// A 32-bit set at +0x08.  src: reasoned name
struct BitSet {
    char unknown000[8];
    uint32_t bits;

    bool FUN_140138aa0(int bit) const;
};

bool BitSet::FUN_140138aa0(int bit) const
{
    if (bit >= 32)
        return false;
    return (bits & (1 << bit)) ? true : false;
}
}   // namespace f4m_140138aa0

// @f4 0x140138ac0
namespace f4m_140138ac0 {
extern "C" void FUN_140138ac0(void* rcx, uint32_t edx, uint8_t r8b)
{
    struct TargetStruct {
        uint8_t unk00[0x8];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << edx;

    if (r8b != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace f4m_140138ac0

// @f4 0x140138af0
namespace f4m_140138af0 {
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* SelectSubObject(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = *(unsigned char*)((char*)self + 0x1a);
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140138af0

// @f4 0x140138b20
namespace f4m_140138b20 {
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* FUN_140138b20(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = *(unsigned char*)((char*)self + 0x1a);
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140138b20

// @f4 0x140138b50
namespace f4m_140138b50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140138b50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140138b50

// @f4 0x140138b60
namespace f4m_140138b60 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140138b60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138b60

// @f4 0x140138be0
namespace f4m_140138be0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140138be0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138be0

// @f4 0x140138c70
namespace f4m_140138c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140138c70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140138c70

// @f4 0x140138cc0
namespace f4m_140138cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140138cc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140138cc0

// @f4 0x140138d40
namespace f4m_140138d40 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140138d40(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140138d40

// @f4 0x140138d60
namespace f4m_140138d60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140138d60(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140138d60

// @f4 0x140138da0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140138da0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_140138da0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140138da0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140138df0
namespace f4m_140138df0 {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7BGSBlockBashData@@6B@. Explicit ABI storage view.
extern const unsigned char DAT_142c57df8[];
struct Fields {void* first;void* second;};
struct BGSBlockBashData {const void* vtable;Fields fields;BGSBlockBashData* FUN_140138df0();};
BGSBlockBashData* BGSBlockBashData::FUN_140138df0(){vtable=DAT_142c57df8;memset(&fields,0,sizeof(fields));return this;}
}   // namespace f4m_140138df0

// @f4 0x140138e10
namespace f4m_140138e10 {
// Sets a block-bash component's data to its defaults: no impact data set, no alternate block material.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class BGSImpactDataSet;
class BGSMaterialType;

// src: RTTI (BGSBlockBashData)
class BGSBlockBashData
{
public:
    virtual ~BGSBlockBashData();

    void FUN_140138e10();

    BGSImpactDataSet* blockBashImpactDataSet;
    BGSMaterialType* altBlockMaterialType;
};

void BGSBlockBashData::FUN_140138e10()
{
    blockBashImpactDataSet = 0;
    altBlockMaterialType = 0;
}
}   // namespace f4m_140138e10

// @f4 0x140138e30
namespace f4m_140138e30 {
// Does nothing (an empty override or callback).
void FUN_140138e30()
{
}
}   // namespace f4m_140138e30

// @f4 0x140138e40
namespace f4m_140138e40 {
extern "C" void* FUN_140153690(void* self, int index);
extern "C" void FUN_1401549f0(uint32_t* index, void* file);
extern "C" void* FUN_140152c90(uint32_t index);

struct Cls_140138e40 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140138e40(Cls_140138e40* self, void* form)
{
    if (form == nullptr) {
        return;
    }
    if (self->unk08 != nullptr) {
        uint32_t idx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->unk08));
        void* file = FUN_140153690(form, -1);
        FUN_1401549f0(&idx, file);
        void* result = FUN_140152c90(idx);
        if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x68) {
            self->unk08 = result;
        } else {
            self->unk08 = nullptr;
        }
    }
    if (self->unk10 != nullptr) {
        uint32_t idx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->unk10));
        void* file = FUN_140153690(form, -1);
        FUN_1401549f0(&idx, file);
        void* result = FUN_140152c90(idx);
        if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x66) {
            self->unk10 = result;
        } else {
            self->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_140138e40

// @f4 0x140138f10
namespace f4m_140138f10 {
class BGSImpactDataSet;
class BGSSoundDescriptorForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    void FUN_140138f10(BaseFormComponent* source);

    BGSImpactDataSet* bashImpact;
    BGSSoundDescriptorForm* blockSound;
};

void BGSBlockBashData::FUN_140138f10(BaseFormComponent* source)
{
    if (const BGSBlockBashData* data = dynamic_cast<BGSBlockBashData*>(source))
    {
        bashImpact = data->bashImpact;
        blockSound = data->blockSound;
    }
}
}   // namespace f4m_140138f10

// @f4 0x140138f60
namespace f4m_140138f60 {
// addr: 0x140138f60
// src: reasoned from the virtual call at vtable slot +0x20 and the two form offsets

struct Sub_140138f60 { char pad[8]; };

struct Provider_140138f60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Sub_140138f60* Get();
};

struct Form_140138f60 {
    char pad0[0x1a];
    uint8_t type;
    char pad1[0x138 - 0x1b];
    Sub_140138f60 sub138;
    char pad2[0x1f0 - 0x140];
    Sub_140138f60 sub1f0;
};

Sub_140138f60* FUN_140138f60(Form_140138f60* form, Provider_140138f60* prov)
{
    Sub_140138f60* result;
    if (prov) {
        result = prov->Get();
        if (result)
            return result;
    } else {
        result = 0;
    }
    if (result == 0) {
        if (form) {
            int type = form->type;
            switch (type) {
            case 0x1d:
                return &form->sub1f0;
            case 0x2b:
                return &form->sub138;
            }
        }
    }
    return result;
}
}   // namespace f4m_140138f60

// @f4 0x140138fc0
namespace f4m_140138fc0 {
// FUN_140138fc0: assigns a form (of form type 0x68) to the owner's attached data. Creates the
// data when needed, seeding it from a_source's settings for source form types 0x1d and 0x2b, and
// removes the data again when it ends up empty.

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

struct SourceSettings
{
    void* unk00;
};

class SourceForm : public TESForm
{
public:
    unsigned char pad01b[0x11d];
    SourceSettings typeSettings2B;
    unsigned char pad140[0xb0];
    SourceSettings typeSettings1D;
};

inline SourceSettings* GetSourceSettings(SourceForm* a_source)
{
    unsigned int formType = a_source->formType;
    switch (formType) {
    case 0x1d:
        return &a_source->typeSettings1D;
    case 0x2b:
        return &a_source->typeSettings2B;
    default:
        return 0;
    }
}

class AttachedData
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05();
    virtual void InitFrom(SourceSettings* a_settings);

    TESForm* form;
    void* unk10;
};

class DataOwner
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual AttachedData* GetData();
    virtual void RemoveData();
    virtual void CreateData();

    void FUN_140138fc0(TESForm** a_form, SourceForm* a_source);
};

void DataOwner::FUN_140138fc0(TESForm** a_form, SourceForm* a_source)
{
    TESForm* form = *a_form;
    if (!form || form->formType != 0x68) {
        form = 0;
    }
    AttachedData* data = GetData();
    if (form && !data) {
        CreateData();
        data = GetData();
        if (a_source) {
            SourceSettings* settings = GetSourceSettings(a_source);
            if (settings) {
                data->InitFrom(settings);
            }
        }
    }
    if (data) {
        data->form = form;
        if (!form && !data->unk10) {
            RemoveData();
        }
    }
}
}   // namespace f4m_140138fc0
