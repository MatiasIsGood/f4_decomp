// src/f4staging/f4blk_140fc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include <memory>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140fc6250
namespace f4m_140fc6250 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140fc6250(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140fc6250

// @f4 0x140fc6280
namespace f4m_140fc6280 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140fc6280(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140fc6280

// @f4 0x140fc6440
namespace f4m_140fc6440 {
// src: reasoned (a save stream with a 32-bit writer in slot 48)
class Stream_140fc6440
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
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void WriteUInt32(uint32_t value); // slot 48
};

void FUN_141d80640(Stream_140fc6440* stream, uint16_t* version); // reads the stream's version

// src: reasoned
struct Record_140fc6440
{
    int32_t FUN_140fc6440(Stream_140fc6440* stream);

    uint32_t id; // 0x00
};

// Writes the id in the high half and the stream version in the low half.
int32_t Record_140fc6440::FUN_140fc6440(Stream_140fc6440* stream)
{
    uint32_t value;
    FUN_141d80640(stream, reinterpret_cast<uint16_t*>(&value));
    value = (uint16_t)value | (id << 16);
    stream->WriteUInt32(value);
    return 0;
}
}   // namespace f4m_140fc6440

// @f4 0x140fc64a0
namespace f4m_140fc64a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc64a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc64a0

// @f4 0x140fc6520
namespace f4m_140fc6520 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc6520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc6520

// @f4 0x140fc65b0
namespace f4m_140fc65b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fc65b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fc65b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fc65b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140fc65b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fc65b0(void* context, Entry140fc65b0** item)
{
    EntryManager140fc65b0* manager = DAT_1438ccfd0;
    Entry140fc65b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fc65b0

// @f4 0x140fc6600
namespace f4m_140fc6600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc6600(ManagedObject* const& object)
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
}   // namespace f4m_140fc6600

// @f4 0x140fc6680
namespace f4m_140fc6680 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fc6680(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fc6680

// @f4 0x140fc66a0
namespace f4m_140fc66a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fc66a0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fc66a0

// @f4 0x140fc6750
namespace f4m_140fc6750 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140fc6750(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fc6750

// @f4 0x140fc6790
namespace f4m_140fc6790 {
void FUN_1400115b0(void* apArg1);

int FUN_140fc6790(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140fc6790

// @f4 0x140fc67d0
namespace f4m_140fc67d0 {
struct Form_140fc67d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fc67d0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140fc67d0** form);

struct Functor_140fc67d0
{
    const uint8_t* formType;
    Collector_140fc67d0** collector;

    uint32_t operator()(Form_140fc67d0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140fc67d0(Functor_140fc67d0* self, Form_140fc67d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fc67d0

// @f4 0x140fc6800
namespace f4m_140fc6800 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt20Stride60FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 24 + 8] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fc6800

// @f4 0x140fc6a20
namespace f4m_140fc6a20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_140fc6440(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140fc6a20(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140fc6440(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140fc6a20(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fc6a20

// @f4 0x140fc6b88
namespace f4m_140fc6b88 {
struct MissileProjectilePrimaryBase_140fc6b88 {
    virtual ~MissileProjectilePrimaryBase_140fc6b88();
    char pad[0x18];
};

struct MissileProjectileSecondaryBase_140fc6b88 {
    virtual ~MissileProjectileSecondaryBase_140fc6b88();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6b88, public MissileProjectileSecondaryBase_140fc6b88 {
public:
    // src: RTTI 0x140fc6b88
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6b88() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6b88<MissileProjectile>();
}   // namespace f4m_140fc6b88

// @f4 0x140fc6b94
namespace f4m_140fc6b94 {
struct BSActiveGraphIfInactiveEvent;

// src: RTTI MissileProjectile, reference layout before the active graph event sink
class ProjectileReferencePrefix : public TESForm
{
public:
    BSHandleRefObject handle;
};

// src: RTTI MissileProjectile, active graph event sink destructor
class MissileProjectile : public ProjectileReferencePrefix, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    virtual ~MissileProjectile();
};

MissileProjectile::~MissileProjectile()
{
}
}   // namespace f4m_140fc6b94

// @f4 0x140fc6ba0
namespace f4m_140fc6ba0 {
struct MissileProjectilePrimaryBase_140fc6ba0 {
    virtual ~MissileProjectilePrimaryBase_140fc6ba0();
    char pad[0x30];
};

struct MissileProjectileSecondaryBase_140fc6ba0 {
    virtual ~MissileProjectileSecondaryBase_140fc6ba0();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6ba0, public MissileProjectileSecondaryBase_140fc6ba0 {
public:
    // src: RTTI 0x140fc6ba0
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6ba0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6ba0<MissileProjectile>();
}   // namespace f4m_140fc6ba0

// @f4 0x140fc6bac
namespace f4m_140fc6bac {
struct MissileProjectilePrimaryBase_140fc6bac {
    virtual ~MissileProjectilePrimaryBase_140fc6bac();
    char pad[0x38];
};

struct MissileProjectileSecondaryBase_140fc6bac {
    virtual ~MissileProjectileSecondaryBase_140fc6bac();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6bac, public MissileProjectileSecondaryBase_140fc6bac {
public:
    // src: RTTI 0x140fc6bac
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6bac() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6bac<MissileProjectile>();
}   // namespace f4m_140fc6bac

// @f4 0x140fc6bb8
namespace f4m_140fc6bb8 {
// src: TESObjectREFR base order. Model the subobjects preceding the graph holder.
struct ProjectileReferencePrefix : TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
};

// src: RTTI MissileProjectile, IAnimationGraphManagerHolder destructor override
class MissileProjectile : public ProjectileReferencePrefix, public IAnimationGraphManagerHolder
{
public:
    virtual ~MissileProjectile();
};

// Q14: Instantiate construction so the secondary destructor thunk is emitted.
template class std::allocator<MissileProjectile>;
}   // namespace f4m_140fc6bb8

// @f4 0x140fc6bc4
namespace f4m_140fc6bc4 {
struct MissileProjectilePrimaryBase_140fc6bc4 {
    virtual ~MissileProjectilePrimaryBase_140fc6bc4();
    char pad[0x48];
};

struct MissileProjectileSecondaryBase_140fc6bc4 {
    virtual ~MissileProjectileSecondaryBase_140fc6bc4();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6bc4, public MissileProjectileSecondaryBase_140fc6bc4 {
public:
    // src: RTTI 0x140fc6bc4
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6bc4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6bc4<MissileProjectile>();
}   // namespace f4m_140fc6bc4

// @f4 0x140fc6bd0
namespace f4m_140fc6bd0 {
struct MissileProjectilePrimaryBase_140fc6bd0 {
    virtual ~MissileProjectilePrimaryBase_140fc6bd0();
    char pad[0x50];
};

struct MissileProjectileSecondaryBase_140fc6bd0 {
    virtual ~MissileProjectileSecondaryBase_140fc6bd0();
};

class MissileProjectile : public MissileProjectilePrimaryBase_140fc6bd0, public MissileProjectileSecondaryBase_140fc6bd0 {
public:
    // src: RTTI 0x140fc6bd0
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable_140fc6bd0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fc6bd0<MissileProjectile>();
}   // namespace f4m_140fc6bd0

// @f4 0x140fc6be0
namespace f4m_140fc6be0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MissileProjectile;

void FUN_140fc33a0(MissileProjectile* object);  // MissileProjectile's destructor

// src: RTTI (slot 0 of MissileProjectile's vtable, .?AVMissileProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MissileProjectile* object, unsigned int flags)
{
    FUN_140fc33a0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fc6be0

// @f4 0x140fc6da0
namespace f4m_140fc6da0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc6da0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc6da0

// @f4 0x140fc6df0
namespace f4m_140fc6df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc6df0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fc6df0

// @f4 0x140fc6e40
namespace f4m_140fc6e40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiAVObject : public NiRefObject {};
class NiLight : public NiAVObject {};

template <class T> class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    void Clear() throw()
    {
        T* p = m_pObject;
        if (p)
        {
            m_pObject = 0;
            if (AtomicDecrement(&p->refCount) == 0)
                p->DeleteThis();
        }
    }
    T* m_pObject;
};

class BGSProjectile;
class TESObjectWEAP;

struct ObjectRefHandle
{
    ObjectRefHandle() throw() : id(0) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) throw() { id = other.id; return *this; }
    uint32_t id;
};

extern const ObjectRefHandle DAT_1438cce04;      // the null handle

class MuzzleFlash
{
public:
    MuzzleFlash();

    bool bEnabled;                      // 0x00
    bool bMPSEnabled;                   // 0x01
    bool bUpdateLight;                  // 0x02
    float fEnableTimer;                 // 0x04
    float fDurationTimer;               // 0x08
    NiPointer<NiAVObject> spAVObject;   // 0x10
    NiPointer<NiAVObject> spFireNode;   // 0x18
    NiPointer<NiLight> spLight;         // 0x20
    BGSProjectile* pProjectile;         // 0x28
    TESObjectWEAP* pWeaponSource;       // 0x30
    ObjectRefHandle hParentReference;   // 0x38
};

// src: PC_PDB_2019 0x140fc6e40
MuzzleFlash::MuzzleFlash()
{
    spAVObject.Clear();
    spLight.Clear();
    pProjectile = 0;
    hParentReference = DAT_1438cce04;
    bEnabled = false;
    bUpdateLight = false;
    fEnableTimer = -3.402823466e+38f;
    fDurationTimer = 0.0f;
    spFireNode.Clear();
    bMPSEnabled = false;
    pWeaponSource = 0;
}
}   // namespace f4m_140fc6e40
