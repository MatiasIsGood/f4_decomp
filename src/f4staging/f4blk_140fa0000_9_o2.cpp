// src/f4staging/f4blk_140fa0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x140fa9590
namespace f4m_140fa9590 {
extern "C" void* FUN_140fce280(void* self);
extern "C" float FUN_142936e34(float x);
extern "C" float DAT_1437b2ad8;

struct Cls_140fa9590 {
    uint8_t unk00[0x278];
    float f278;
    uint32_t u27c;
};

struct Cls_140fce280 {
    uint8_t unk00[0x120];
    float f120;
    uint32_t u124;
};

extern "C" void FUN_140fa9590(Cls_140fa9590* self)
{
    Cls_140fce280* p = static_cast<Cls_140fce280*>(FUN_140fce280(self));
    float v = 0.0f;
    if (p->f120 > 0.0f) {
        v = FUN_142936e34(p->f120 * DAT_1437b2ad8);
    }
    self->f278 = v;
    self->u27c = p->u124;
}
}   // namespace f4m_140fa9590

// @f4 0x140fa9600
namespace f4m_140fa9600 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa9600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa9600

// @f4 0x140fa9680
namespace f4m_140fa9680 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa9680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa9680

// @f4 0x140fa9710
namespace f4m_140fa9710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa9710(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa9710

// @f4 0x140fa9760
namespace f4m_140fa9760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa9760(ManagedObject* const& object)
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
}   // namespace f4m_140fa9760

// @f4 0x140fa97e0
namespace f4m_140fa97e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fa97e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa97e0

// @f4 0x140fa9800
namespace f4m_140fa9800 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fa9800(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa9800

// @f4 0x140fa9870
namespace f4m_140fa9870 {
// Array of 32-bit values: heap block followed by the element count.
struct UInt32Array : BSTArrayHeapAllocator, BSTArrayBase {
};

// src: reasoned name (BSTArray<uint32_t>::Find: index of the first matching item at or after startIndex, or -1)
int UInt32Array_Find(UInt32Array* array, const uint32_t& item, uint32_t startIndex)
{
    int index = -1;
    for (uint32_t i = startIndex; i < array->size && index == -1; ++i) {
        if (static_cast<uint32_t*>(array->data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140fa9870

// @f4 0x140fa98c0
namespace f4m_140fa98c0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fa98c0

// @f4 0x140fa9914
namespace f4m_140fa9914 {
struct ConeProjectilePrimaryBase_140fa9914 {
    virtual ~ConeProjectilePrimaryBase_140fa9914();
    char pad[0x18];
};

struct ConeProjectileSecondaryBase_140fa9914 {
    virtual ~ConeProjectileSecondaryBase_140fa9914();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9914, public ConeProjectileSecondaryBase_140fa9914 {
public:
    // src: RTTI 0x140fa9914
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9914() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9914<ConeProjectile>();
}   // namespace f4m_140fa9914

// @f4 0x140fa9920
namespace f4m_140fa9920 {
struct ConeProjectilePrimaryBase_140fa9920 {
    virtual ~ConeProjectilePrimaryBase_140fa9920();
    char pad[0x28];
};

struct ConeProjectileSecondaryBase_140fa9920 {
    virtual ~ConeProjectileSecondaryBase_140fa9920();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9920, public ConeProjectileSecondaryBase_140fa9920 {
public:
    // src: RTTI 0x140fa9920
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9920() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9920<ConeProjectile>();
}   // namespace f4m_140fa9920

// @f4 0x140fa992c
namespace f4m_140fa992c {
// src: reasoned from the TESObjectREFR subobjects preceding the animation sink.
// Only the animation sink needs a separate virtual base interface here.
class ProjectilePrefix : public TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
};

// src: PC_PDB_2019 0x140fa992c
class Projectile : public ProjectilePrefix, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    Projectile();
    virtual ~Projectile();
};

// src: RTTI ConeProjectile, animation event sink destructor
class ConeProjectile : public Projectile
{
public:
    ConeProjectile();
    virtual ~ConeProjectile();
};

// The animation event sink dispatches destruction through an adjusting thunk.
ConeProjectile::ConeProjectile()
{
}
}   // namespace f4m_140fa992c

// @f4 0x140fa9938
namespace f4m_140fa9938 {
struct ConeProjectilePrimaryBase_140fa9938 {
    virtual ~ConeProjectilePrimaryBase_140fa9938();
    char pad[0x38];
};

struct ConeProjectileSecondaryBase_140fa9938 {
    virtual ~ConeProjectileSecondaryBase_140fa9938();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9938, public ConeProjectileSecondaryBase_140fa9938 {
public:
    // src: RTTI 0x140fa9938
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9938() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9938<ConeProjectile>();
}   // namespace f4m_140fa9938

// @f4 0x140fa9944
namespace f4m_140fa9944 {
// src: Reasoned from the TESObjectREFR base order.
// Only the animation graph interface needs independent virtual dispatch here.
// The preceding handle and event sinks occupy their usual positions.
class ProjectileFormPrefix : public TESForm
{
public:
    virtual ~ProjectileFormPrefix();

    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
};

// src: PC_PDB_2019 0x140fa9944
// Partial Projectile layout through the animation graph interface.
class Projectile : public ProjectileFormPrefix, public IAnimationGraphManagerHolder
{
public:
    virtual ~Projectile();
};

// src: RTTI ConeProjectile
class ConeProjectile : public Projectile
{
public:
    virtual ~ConeProjectile();
};

// src: RTTI ConeProjectile, animation graph destructor override
ConeProjectile::~ConeProjectile()
{
}
}   // namespace f4m_140fa9944

// @f4 0x140fa9950
namespace f4m_140fa9950 {
struct ConeProjectilePrimaryBase_140fa9950 {
    virtual ~ConeProjectilePrimaryBase_140fa9950();
    char pad[0x48];
};

struct ConeProjectileSecondaryBase_140fa9950 {
    virtual ~ConeProjectileSecondaryBase_140fa9950();
};

class ConeProjectile : public ConeProjectilePrimaryBase_140fa9950, public ConeProjectileSecondaryBase_140fa9950 {
public:
    // src: RTTI 0x140fa9950
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable_140fa9950() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa9950<ConeProjectile>();
}   // namespace f4m_140fa9950

// @f4 0x140fa995c
namespace f4m_140fa995c {
// src: PC_PDB_2019 0x140fa995c (Projectile layout)
// Model the interfaces preceding ActorValueOwner as embedded subobjects.
// Only the primary and ActorValueOwner destructor entries are needed here.
class Projectile : public TESForm
{
public:
    virtual ~Projectile();

    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationGraphSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryListSink;
    IAnimationGraphManagerHolder graphManagerHolder;
    IKeywordFormBase keywordForm;
};

// src: RTTI ConeProjectile, ActorValueOwner destructor thunk
class ConeProjectile : public Projectile, public ActorValueOwner
{
public:
    virtual ~ConeProjectile();
};

ConeProjectile::~ConeProjectile()
{
}
}   // namespace f4m_140fa995c

// @f4 0x140fa9970
namespace f4m_140fa9970 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ConeProjectile;

void FUN_140fa7890(ConeProjectile* object);  // ConeProjectile's destructor

// src: RTTI (slot 0 of ConeProjectile's vtable, .?AVConeProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ConeProjectile* object, unsigned int flags)
{
    FUN_140fa7890(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fa9970

// @f4 0x140fa99d0
namespace f4m_140fa99d0 {
// hknpBodyId
struct HknpBodyId {
    HknpBodyId(const HknpBodyId& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(HknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t HknpBodyIdArray::Add(HknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpBodyId));
    new (&static_cast<HknpBodyId*>(data)[index]) HknpBodyId(static_cast<HknpBodyId&&>(item));
    return index;
}
}   // namespace f4m_140fa99d0

// @f4 0x140fa9b50
namespace f4m_140fa9b50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa9b50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa9b50

// @f4 0x140fa9ba0
namespace f4m_140fa9ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa9ba0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa9ba0

// @f4 0x140fa9c10
namespace f4m_140fa9c10 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140fa9c10(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140fa9c10

// @f4 0x140fa9c70
namespace f4m_140fa9c70 {
// FUN_140fa9c70: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140fa9c70;

class Checker_140fa9c70 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140fa9c70* a_item);  // 20
};

struct Callback_140fa9c70 {
    bool*              result;   // 00
    Checker_140fa9c70* checker;  // 08

    uint32_t FUN_140fa9c70(void* a_key, Item_140fa9c70* a_item);
};

uint32_t Callback_140fa9c70::FUN_140fa9c70(void* a_key, Item_140fa9c70* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140fa9c70

// @f4 0x140fa9cb0
namespace f4m_140fa9cb0 {
// src: RTTI
class IExplosionFactory
{
public:
    IExplosionFactory() {}
    virtual ~IExplosionFactory();

    void FUN_140fa9cb0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IExplosionFactory::FUN_140fa9cb0()
{
    this->IExplosionFactory::IExplosionFactory();
}
}   // namespace f4m_140fa9cb0

// @f4 0x140fa9cd0
namespace f4m_140fa9cd0 {
extern uint8_t DAT_145ad6c90;
extern uint64_t DAT_145ad6d00;
extern uint64_t DAT_145ad6d08;

uint64_t FUN_140fa9cd0(uint8_t index)
{
    if (DAT_145ad6c90 == 0)
    {
        DAT_145ad6c90 = 1;
        DAT_145ad6d00 = 0;
        DAT_145ad6d08 = 0;
    }
    if (index < 2)
        return (&DAT_145ad6d00)[index];
    return 0;
}
}   // namespace f4m_140fa9cd0

// @f4 0x140fa9d10
namespace f4m_140fa9d10 {
extern uint8_t DAT_145ad6c90;
extern uint64_t DAT_145ad6d00;
extern uint64_t DAT_145ad6d08;

void FUN_140fa9d10(uint8_t index, uint64_t value)
{
    if (DAT_145ad6c90 == 0)
    {
        DAT_145ad6c90 = 1;
        DAT_145ad6d00 = 0;
        DAT_145ad6d08 = 0;
    }

    if (index < 2)
    {
        uint64_t* slots = &DAT_145ad6d00;
        slots[index] = value;
    }
}
}   // namespace f4m_140fa9d10

// @f4 0x140fa9d50
namespace f4m_140fa9d50 {
extern bool DAT_145ad6c90;
extern void* DAT_145ad6d00[2];

void FUN_140fa9d50(uint8_t index)
{
    if (!DAT_145ad6c90)
    {
        DAT_145ad6c90 = true;
        memset(DAT_145ad6d00, 0, sizeof(DAT_145ad6d00));
    }
    if (index < 2)
        DAT_145ad6d00[index] = 0;
}
}   // namespace f4m_140fa9d50
