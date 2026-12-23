// src/f4staging/f4blk_141100000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1411060e0
namespace f4m_1411060e0 {
class CombatInventoryItem;
class CombatInventory
{
public:
    bool CanEquip(unsigned int slot, CombatInventoryItem* item);
};
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    CombatInventory* inventory;         // 0x50
};
struct CombatBehaviorOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    CombatController* controller;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorOwner* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;      // the combat behavior thread that runs now

class CombatBehaviorEquipContext
{
public:
    bool FUN_1411060e0() const;

    unsigned int slot;                  // 0x00
    CombatInventoryItem* item;          // 0x08
};

// Condition of the "Check Equip" node: the item can still be equipped in the slot.
bool CombatBehaviorEquipContext::FUN_1411060e0() const
{
    CombatInventory* inventory = DAT_146a8c8f0->behavior->controller->inventory;
    return inventory->CanEquip(slot, item);
}
}   // namespace f4m_1411060e0

// @f4 0x141106120
namespace f4m_141106120 {
uint64_t FUN_14103ea30(uint64_t, uint32_t, uint64_t);

extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint8_t FUN_141106120(uint64_t arg1)
{
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value371 = DAT_146a8c8f0;
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value371 + 0x158);
    const uint32_t value481 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value411 + 0x68);
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(value501 + 0x50);
    FUN_14103ea30(value541, value481, value281);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
    return 1;
}
}   // namespace f4m_141106120

// @f4 0x141106180
namespace f4m_141106180 {
uint64_t FUN_14103e730(uint64_t, uint32_t);
uint64_t FUN_14104d8d0(uint64_t, uint64_t);

extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint32_t FUN_141106180(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value61 == 0)) {
        const uint64_t value401 = DAT_146a8c8f0;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401 + 0x158);
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value441 + 0x68);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value511 + 0x50);
        const uint32_t value591 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult611 = FUN_14103e730(value551, value591);
        if (!(callResult611 == 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult821 = FUN_14104d8d0(value711 + 0x28, callResult611);
            if (!(static_cast<uint32_t>(callResult821) != 0)) {
                const uint32_t value911 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                return (static_cast<uint32_t>((static_cast<int32_t>(value911) >> 8)) & 15);
            } else {
                if (!(static_cast<uint32_t>(callResult821) != 1)) {
                    const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                    return (static_cast<uint32_t>((static_cast<int32_t>(value1111) >> 12)) & 15);
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_141106180

// @f4 0x141106210
namespace f4m_141106210 {
// A growable byte buffer that values are appended to.
struct OutputStream;

void FUN_140d0a110(OutputStream* stream, uint32_t size) throw();

struct OutputStream {
    uint64_t unk00;
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;
};

static void Append(OutputStream* stream, uint32_t value) throw()
{
    uint32_t end = stream->position + 4;
    if (end > stream->capacity) {
        FUN_140d0a110(stream, end);
    }
    *reinterpret_cast<uint32_t*>(stream->buffer + stream->position) = value;
    stream->position = end;
}

static void Append(OutputStream* stream, uint8_t value) throw()
{
    uint32_t end = stream->position + 1;
    if (end > stream->capacity) {
        FUN_140d0a110(stream, end);
    }
    stream->buffer[stream->position] = value;
    stream->position = end;
}

struct Record {
    void FUN_141106210(OutputStream* stream) throw();

    uint32_t id;
    uint32_t unk04;
    void* target;
    uint8_t flag;
};

void FUN_1411073f0(Record* record) throw();
void FUN_14108bad0(OutputStream* stream, void* target) throw();

// Writes the record: its target, then its id and its flag.
void Record::FUN_141106210(OutputStream* stream) throw()
{
    FUN_1411073f0(this);
    FUN_14108bad0(stream, target);
    Append(stream, id);
    Append(stream, flag);
}
}   // namespace f4m_141106210

// @f4 0x1411062a0
namespace f4m_1411062a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

struct ValueRecord;

void FUN_141107290(ValueRecord* a_record, LoadSource* a_source);
NiRefObject* FUN_14108b010(LoadSource* a_source);
void FUN_140d06e20(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// A value, a reference-counted object and a flag, loaded in that order after the record's first part.
struct ValueRecord
{
	unsigned int           m_value;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	bool                   m_flag;    // 10

	void FUN_1411062a0(LoadSource* a_source);
};

void ValueRecord::FUN_1411062a0(LoadSource* a_source)
{
	FUN_141107290(this, a_source);
	m_object = FUN_14108b010(a_source);
	FUN_140d06e20(a_source, &m_value, 4, 4);
	FUN_140d06e20(a_source, &m_flag, 1, 1);
}
}   // namespace f4m_1411062a0

// @f4 0x1411067c0
namespace f4m_1411067c0 {
void FUN_141106320();

void FUN_1411067c0(void)
{
    FUN_141106320();
    return;
}
}   // namespace f4m_1411067c0

// @f4 0x1411069a0
namespace f4m_1411069a0 {
struct Actor;

// A pointer handle whose 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// Combat handle with its cached smart pointer, raw pointer and original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char DAT_1438cce04[];  // hNull handle bits  // src: PDB 1.10.155
extern "C" unsigned DAT_1467347b4;  // module TLS index

extern "C" void FUN_140023870(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer

// Refcounted subobject embedded in Actor; slot 1 deletes the object.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

// src: PDB 1.10.155
struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;
    char pad30[0x134 - 0x30];
    unsigned weaponStateBits;  // ActorState bits: nWeaponState at bit 1
};

struct ActorSmartPtr  // src: PDB 1.10.155
{
    Actor* m_pObject;
};

// src: PDB 1.10.155
struct CombatController
{
    char pad0[0x68];
    ActorHandle hAttacker;
    char pad6C[0x178 - 0x6C];
    ActorSmartPtr spCachedAttacker;
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    char pad0[0x68];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x158];
    CombatBehaviorController* pController;
};

// Per-thread combat behavior thread slot.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern "C" void FUN_1410c7be0(CombatBehaviorThread* thread);  // Ascend

// src: PDB 1.10.155
class CombatBehaviorEquipSpell
{
public:
    void Update();  // src: PC_PDB_2019 0x1411069a0
};

// src: PC_PDB_2019 0x1411069a0
void CombatBehaviorEquipSpell::Update()
{
    CombatController* controller = DAT_146a8c8f0->pController->pCombatController;

    unsigned iBitsLocal = controller->hAttacker.iBits;
    Actor* attacker = controller->spCachedAttacker.m_pObject;

    unsigned* selected = (unsigned*)DAT_1438cce04;
    if (attacker == nullptr)
        selected = &iBitsLocal;
    unsigned iBits = *selected;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        FUN_140023870(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    int weaponState = (int)((current->weaponStateBits >> 1) & 7);
    if (weaponState >= 3)
        FUN_1410c7be0(DAT_146a8c8f0);

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_1411069a0

// @f4 0x141106a90
namespace f4m_141106a90 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141106a90(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141106a90

// @f4 0x141106ac0
namespace f4m_141106ac0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141106ac0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141106ac0

// @f4 0x141106b20
namespace f4m_141106b20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141106b20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141106b20

// @f4 0x141106ba0
namespace f4m_141106ba0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141106ba0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141106ba0

// @f4 0x141106c20
namespace f4m_141106c20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141106c20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141106c20

// @f4 0x141106cb0
namespace f4m_141106cb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141106cb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141106cb0

// @f4 0x141106cd0
namespace f4m_141106cd0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141106cd0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141106cd0

// @f4 0x141106d20
namespace f4m_141106d20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141106d20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141106d20

// @f4 0x141106d70
namespace f4m_141106d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141106d70(ManagedObject* const& object)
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
}   // namespace f4m_141106d70

// @f4 0x141106df0
namespace f4m_141106df0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141106df0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141106df0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141106df0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141106df0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141106df0(void* context, Entry141106df0** item)
{
    EntryManager141106df0* manager = DAT_1458cd0a0;
    Entry141106df0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141106df0

// @f4 0x141106e40
namespace f4m_141106e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141106e40(ManagedObject* const& object)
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
}   // namespace f4m_141106e40

// @f4 0x141106ec0
namespace f4m_141106ec0 {
struct EntryFilter141106ec0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_141106ec0(const EntryFilter141106ec0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141106ec0

// @f4 0x141106f00
namespace f4m_141106f00 {
void FUN_1400115b0(void* apArg1);

int FUN_141106f00(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141106f00

// @f4 0x141106f90
namespace f4m_141106f90 {
struct Form_141106f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141106f90
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141106f90** form);

struct Functor_141106f90
{
    const uint8_t* formType;
    Collector_141106f90** collector;

    uint32_t operator()(Form_141106f90** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141106f90(Functor_141106f90* self, Form_141106f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_141106f90
