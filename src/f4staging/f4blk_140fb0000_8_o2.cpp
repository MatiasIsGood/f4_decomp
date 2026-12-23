// src/f4staging/f4blk_140fb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"

// @f4 0x140fb80c0
namespace f4m_140fb80c0 {
// Reasoned: sets mode 8 in the flags at 0x260 (clearing bits 0, 1, 4 and 5).
struct FUN_140fb80c0_Object
{
    void FUN_140fb80c0();

    uint8_t  unk000[0x260];
    volatile uint64_t flags; // 0x260, updated by other threads
};

void FUN_140fb80c0_Object::FUN_140fb80c0()
{
    flags = (flags & ~(uint64_t)0x33) | 8;
}
}   // namespace f4m_140fb80c0

// @f4 0x140fb80e0
namespace f4m_140fb80e0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class FlameHandleRefObject {
public:
    virtual ~FlameHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct FlameShooterReference {
    uint8_t unk00[0x20];
    FlameHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct FlameShooterPointer {
    FlameShooterReference* object;

    FlameShooterPointer() : object(0) {}
    ~FlameShooterPointer()
    {
        if (object) {
            FlameHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct FlameRefHandle {
    uint32_t value;

    FlameRefHandle(const FlameRefHandle& other) : value(other.value) {}
};

extern FlameShooterReference* DAT_1459d6fd0;  // the player's reference

bool FUN_14000ac90(const FlameRefHandle& handle, FlameShooterPointer& reference) throw();  // LookupREFRByHandle

// src: reasoned layout from this function: a global holding two projectiles while its mode (+0x40) is 1
struct FlameProjectileTracker {
    uint8_t unk00[0x40];
    int mode;           // 40
    uint8_t unk44[0x14];
    void* projectileA;  // 58
    void* projectileB;  // 60
};

extern FlameProjectileTracker* DAT_1458e2a30;

// src: RTTI (.?AVFlameProjectile@@, a Projectile); fields from this function
struct FlameProjectileView {
    uint8_t unk000[0x1a8];
    FlameRefHandle shooter;  // 1A8
};

// src: RTTI (slot 233 of FlameProjectile's vtable); the function's name is not known. True when the tracker holds
// this projectile (in mode 1) and the projectile's shooter is the player.
bool FUN_140fb80e0(FlameProjectileView* projectile)
{
    bool result = false;
    FlameProjectileTracker* tracker = DAT_1458e2a30;
    if (tracker->mode == 1 && (projectile == tracker->projectileA || projectile == tracker->projectileB)) {
        FlameShooterPointer shooter;
        FUN_14000ac90(FlameRefHandle(projectile->shooter), shooter);
        result = shooter.object && shooter.object == DAT_1459d6fd0;
    }
    return result;
}
}   // namespace f4m_140fb80e0

// @f4 0x140fb8180
namespace f4m_140fb8180 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct FlameProjectileSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(FlameProjectileSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void FlameProjectileWrite(FlameProjectileSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVFlameProjectile@@, a Projectile); fields from this function
struct FlameProjectileSaveView {
    uint8_t unk000[0x270];
    float unk270;  // 270
    float unk274;  // 274
};

void FUN_140fcd580(FlameProjectileSaveView* projectile, FlameProjectileSaveBuffer* buffer);  // the base projectile's save

// src: RTTI (slot 17 of FlameProjectile's vtable); the function's name is not known. Saves the base projectile, then
// its two floats at +0x270 and +0x274.
void FUN_140fb8180(FlameProjectileSaveView* projectile, FlameProjectileSaveBuffer* buffer)
{
    FUN_140fcd580(projectile, buffer);
    FlameProjectileWrite(buffer, projectile->unk270);
    FlameProjectileWrite(buffer, projectile->unk274);
}
}   // namespace f4m_140fb8180

// @f4 0x140fb8210
namespace f4m_140fb8210 {
// Loads a flame projectile from a save: the projectile's own state, then its expiration timer and cone angle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer
{
public:
    void FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void FUN_140fcdaa0(BGSLoadFormBuffer* buffer);   // Projectile::LoadGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (FlameProjectile); fields after CommonLibF4 Projectiles.h.
class FlameProjectile : public Projectile
{
public:
    void FUN_140fb8210(BGSLoadFormBuffer* buffer);

    float expirationTimer;
    float coneAngle;
};

void FlameProjectile::FUN_140fb8210(BGSLoadFormBuffer* buffer)
{
    Projectile::FUN_140fcdaa0(buffer);
    buffer->FUN_140d06e20(&expirationTimer, sizeof(expirationTimer), sizeof(expirationTimer));
    buffer->FUN_140d06e20(&coneAngle, sizeof(coneAngle), sizeof(coneAngle));
}
}   // namespace f4m_140fb8210

// @f4 0x140fb8270
namespace f4m_140fb8270 {
void FUN_140fcdf10();

void FUN_140fb8270(void)
{
    FUN_140fcdf10();
    return;
}
}   // namespace f4m_140fb8270

// @f4 0x140fb8280
namespace f4m_140fb8280 {
void FUN_140fcdf70();

void FUN_140fb8280(void)
{
    FUN_140fcdf70();
    return;
}
}   // namespace f4m_140fb8280

// @f4 0x140fb8290
namespace f4m_140fb8290 {
// Reverts a flame projectile: the projectile's own revert, then its expiration timer and cone angle go back to
// zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void FUN_140fce030(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (FlameProjectile); fields after CommonLibF4 Projectiles.h.
class FlameProjectile : public Projectile
{
public:
    void FUN_140fb8290(BGSLoadFormBuffer* buffer);

    float expirationTimer;
    float coneAngle;
};

void FlameProjectile::FUN_140fb8290(BGSLoadFormBuffer* buffer)
{
    Projectile::FUN_140fce030(buffer);
    expirationTimer = 0.0f;
    coneAngle = 0.0f;
}
}   // namespace f4m_140fb8290

// @f4 0x140fb82d0
namespace f4m_140fb82d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fb82d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb82d0

// @f4 0x140fb8350
namespace f4m_140fb8350 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fb8350(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb8350

// @f4 0x140fb83e0
namespace f4m_140fb83e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fb83e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fb83e0

// @f4 0x140fb8430
namespace f4m_140fb8430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fb8430(ManagedObject* const& object)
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
}   // namespace f4m_140fb8430

// @f4 0x140fb84b0
namespace f4m_140fb84b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fb84b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fb84b0

// @f4 0x140fb84d0
namespace f4m_140fb84d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fb84d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fb84d0

// @f4 0x140fb8548
namespace f4m_140fb8548 {
// src: RTTI FlameProjectile, TESForm and BSHandleRefObject subobjects
// Only the two bases involved in the destructor adjustment are shown.
class FlameProjectile : public TESForm, public BSHandleRefObject
{
public:
    FlameProjectile();
    virtual ~FlameProjectile();
};

// src: PC_PDB_2019 0x140fb8548
// The secondary table uses the adjusting entry for the virtual destructor.
FlameProjectile::FlameProjectile()
{
}
}   // namespace f4m_140fb8548

// @f4 0x140fb8554
namespace f4m_140fb8554 {
struct FlameProjectilePrimaryBase_140fb8554 {
    virtual ~FlameProjectilePrimaryBase_140fb8554();
    char pad[0x28];
};

struct FlameProjectileSecondaryBase_140fb8554 {
    virtual ~FlameProjectileSecondaryBase_140fb8554();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8554, public FlameProjectileSecondaryBase_140fb8554 {
public:
    // src: RTTI 0x140fb8554
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8554() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8554<FlameProjectile>();
}   // namespace f4m_140fb8554

// @f4 0x140fb8560
namespace f4m_140fb8560 {
struct FlameProjectilePrimaryBase_140fb8560 {
    virtual ~FlameProjectilePrimaryBase_140fb8560();
    char pad[0x30];
};

struct FlameProjectileSecondaryBase_140fb8560 {
    virtual ~FlameProjectileSecondaryBase_140fb8560();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8560, public FlameProjectileSecondaryBase_140fb8560 {
public:
    // src: RTTI 0x140fb8560
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8560() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8560<FlameProjectile>();
}   // namespace f4m_140fb8560

// @f4 0x140fb856c
namespace f4m_140fb856c {
struct FlameProjectilePrimaryBase_140fb856c {
    virtual ~FlameProjectilePrimaryBase_140fb856c();
    char pad[0x38];
};

struct FlameProjectileSecondaryBase_140fb856c {
    virtual ~FlameProjectileSecondaryBase_140fb856c();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb856c, public FlameProjectileSecondaryBase_140fb856c {
public:
    // src: RTTI 0x140fb856c
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb856c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb856c<FlameProjectile>();
}   // namespace f4m_140fb856c

// @f4 0x140fb8578
namespace f4m_140fb8578 {
struct FlameProjectilePrimaryBase_140fb8578 {
    virtual ~FlameProjectilePrimaryBase_140fb8578();
    char pad[0x40];
};

struct FlameProjectileSecondaryBase_140fb8578 {
    virtual ~FlameProjectileSecondaryBase_140fb8578();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8578, public FlameProjectileSecondaryBase_140fb8578 {
public:
    // src: RTTI 0x140fb8578
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8578() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8578<FlameProjectile>();
}   // namespace f4m_140fb8578

// @f4 0x140fb8584
namespace f4m_140fb8584 {
struct FlameProjectilePrimaryBase_140fb8584 {
    virtual ~FlameProjectilePrimaryBase_140fb8584();
    char pad[0x48];
};

struct FlameProjectileSecondaryBase_140fb8584 {
    virtual ~FlameProjectileSecondaryBase_140fb8584();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8584, public FlameProjectileSecondaryBase_140fb8584 {
public:
    // src: RTTI 0x140fb8584
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8584() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8584<FlameProjectile>();
}   // namespace f4m_140fb8584

// @f4 0x140fb8590
namespace f4m_140fb8590 {
struct FlameProjectilePrimaryBase_140fb8590 {
    virtual ~FlameProjectilePrimaryBase_140fb8590();
    char pad[0x50];
};

struct FlameProjectileSecondaryBase_140fb8590 {
    virtual ~FlameProjectileSecondaryBase_140fb8590();
};

class FlameProjectile : public FlameProjectilePrimaryBase_140fb8590, public FlameProjectileSecondaryBase_140fb8590 {
public:
    // src: RTTI 0x140fb8590
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable_140fb8590() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb8590<FlameProjectile>();
}   // namespace f4m_140fb8590

// @f4 0x140fb85a0
namespace f4m_140fb85a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlameProjectile;

void FUN_140fc9df0(FlameProjectile* object);  // FlameProjectile's destructor

// src: RTTI (slot 0 of FlameProjectile's vtable, .?AVFlameProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlameProjectile* object, unsigned int flags)
{
    FUN_140fc9df0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fb85a0

// @f4 0x140fb86c0
namespace f4m_140fb86c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fb86c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fb86c0

// @f4 0x140fb8710
namespace f4m_140fb8710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fb8710(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fb8710

// @f4 0x140fb8cb0
namespace f4m_140fb8cb0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x8];
	void** pVtable30;
	void** pVtable38;
	void** pVtable40;
	void** pVtable48;
	void** pVtable50;
	void** pVtable58;
	char pad60[0x210];
	unsigned __int64 u270;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d55db8[];
extern void* DAT_142d56510[];
extern void* DAT_142d56528[];
extern void* DAT_142d56540[];
extern void* DAT_142d56558[];
extern void* DAT_142d56578[];
extern void* DAT_142d56650[];
extern void* DAT_142d56678[];
void FUN_140183860(unsigned __int64);
void FUN_1400abb50(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_140fc9df0(Object*);

void FUN_140fb8cb0(Object* apThis)
{
	apThis->pVtable = DAT_142d55db8;
	apThis->pVtable20 = DAT_142d56510;
	apThis->pVtable30 = DAT_142d56528;
	apThis->pVtable38 = DAT_142d56540;
	apThis->pVtable40 = DAT_142d56558;
	apThis->pVtable48 = DAT_142d56578;
	apThis->pVtable50 = DAT_142d56650;
	apThis->pVtable58 = DAT_142d56678;
	unsigned __int64 v0 = apThis->u270;
	if (v0)
	{
	FUN_140183860(v0);
	}
	unsigned __int64 v1 = apThis->u270;
	if (v1)
	{
	FUN_1400abb50(v1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	}
	FUN_140fc9df0(apThis);
}
}   // namespace f4m_140fb8cb0

// @f4 0x140fb8fd0
namespace f4m_140fb8fd0 {
class GrenadeProjectile;

bool FUN_140fb8fd0(const GrenadeProjectile*)
{
    return true;
}
}   // namespace f4m_140fb8fd0

// @f4 0x140fb8fe0
namespace f4m_140fb8fe0 {
// src: RTTI -- GrenadeProjectile, virtual function slot 205.
// Broadcasts the projectile's "third person" state flag to the global event source.
extern "C" {
extern void* DAT_145ac64f0;   // event source global (loaded by value)
void FUN_140d5f820(void* source, void* target, bool flag);
}

struct GrenadeStateFlags {
    unsigned __int64 low : 9;
    unsigned __int64 inThirdPerson : 1;   // +0x260, bit 9
    unsigned __int64 rest : 54;
};

void FUN_140fb8fe0(void* self)
{
    GrenadeStateFlags* flags = (GrenadeStateFlags*)((char*)self + 0x260);
    bool flag = ~flags->inThirdPerson & 1;
    FUN_140d5f820(DAT_145ac64f0, self, flag);
}
}   // namespace f4m_140fb8fe0
