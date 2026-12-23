// src/f4staging/f4blk_140630000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140630040
namespace f4m_140630040 {
// One zone in the listener's list.  src: PC_PDB_2019 0x140630040
class ZoneEntry {
public:
    virtual ~ZoneEntry();

    uint8_t m_pad008[8];
    ZoneEntry* m_pNext;    // +0x10
    uint8_t m_pad018[8];
    void* m_pTargets;      // +0x20
};

// Tracks the zones a reference is inside.  src: PC_PDB_2019 0x140630040
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();

    ZoneEntry* pZones;     // +0x08

protected:
    // Unlinks one zone and releases it.  src: PC_PDB_2019 0x140630040
    void RemoveZoneEntry(ZoneEntry* apZone);
};

// Unlinks the zone from the singly linked list and deletes it.
void BGSZoneTargetListener::RemoveZoneEntry(ZoneEntry* apZone)
{
    if (!apZone)
        return;

    ZoneEntry* pHead = pZones;
    if (apZone == pHead)
    {
        pHead = apZone->m_pNext;
    }
    else
    {
        ZoneEntry* pNode = pHead;
        ZoneEntry* pNext = 0;
        while (pNode && apZone != (pNext = pNode->m_pNext))
            pNode = pNext;

        if (pNode)
            pNode->m_pNext = pNext->m_pNext;
    }

    pZones = pHead;
    delete apZone;
}
}   // namespace f4m_140630040

// @f4 0x1406300a0
namespace f4m_1406300a0 {
struct Node_1406300a0 {
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    Node_1406300a0* next;
    uint64_t unk18;
    void* unk20;
};

struct List_1406300a0 {
    uint64_t field00;
    Node_1406300a0* head;
};

void FUN_140630970(Node_1406300a0* node, uint32_t* value);

void FUN_1406300a0(List_1406300a0* list, Node_1406300a0* node, uint32_t* value)
{
    uint32_t v = *value;
    if (v == 0)
        return;

    if (node->unk20 != 0)
    {
        uint32_t local = v;
        FUN_140630970(node, &local);
    }

    if (node->unk20 != 0)
        return;

    Node_1406300a0* head = list->head;
    Node_1406300a0* replacement;

    if (node == head)
    {
        replacement = node->next;
    }
    else
    {
        replacement = head;
        Node_1406300a0* current = head;
        while (current)
        {
            Node_1406300a0* next = current->next;
            if (node == next)
            {
                current->next = next->next;
                break;
            }
            current = next;
        }
    }

    list->head = replacement;
    node->unk00(1);
}
}   // namespace f4m_1406300a0

// @f4 0x140630140
namespace f4m_140630140 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140630140(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140630140

// @f4 0x1406301c0
namespace f4m_1406301c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1406301c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406301c0

// @f4 0x140630250
namespace f4m_140630250 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140630250(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140630250

// @f4 0x1406302a0
namespace f4m_1406302a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406302a0(ManagedObject* const& object)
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
}   // namespace f4m_1406302a0

// @f4 0x140630320
namespace f4m_140630320 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140630320(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140630320

// @f4 0x140630340
namespace f4m_140630340 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140630340(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140630340

// @f4 0x140630390
namespace f4m_140630390 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_141b158f0();

Object* FUN_140630390(Object* apThis)
{
	unsigned __int64 r0 = FUN_141b158f0();
	apThis->u0 = r0;
	return apThis;
}
}   // namespace f4m_140630390

// @f4 0x1406303b0
namespace f4m_1406303b0 {
extern __m128 DAT_143828470;

uint64_t FUN_141b158f0();   // BSPrecisionTimer::GetTimer

class TESObjectREFR;

struct hknpBodyId
{
	uint32_t value;
};

template <unsigned long N, unsigned long M>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : handle(other.handle) {}
	uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId k, T v) throw() : pad08(0), pad10(0), key(k.value), value(v) {}
	virtual ~bhkTTNode() throw();

	uint32_t pad08;
	void* pad10;
	uint32_t key;
	T value;
};

struct Box_1406303b0
{
	Box_1406303b0() { a = DAT_143828470; b = DAT_143828470; }
	__m128 a;
	__m128 b;
};

// src: RTTI (class name)
class TargetEntry : public bhkTTNode<REFRHandle>
{
public:
	TargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahRef), size(0) {}
	virtual ~TargetEntry() throw();

	Box_1406303b0 box;
	uint32_t size;
};

// src: RTTI (class name)
class TrapTargetEntry : public TargetEntry
{
public:
	TrapTargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw();
	virtual ~TrapTargetEntry() throw();

	uint64_t kTrapEventTimer;
};

// src: PC_PDB_2019 0x1406303b0
TrapTargetEntry::TrapTargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw()
	: TargetEntry(ahRef, aBodyId), kTrapEventTimer(FUN_141b158f0())
{
	kTrapEventTimer = FUN_141b158f0();
}
}   // namespace f4m_1406303b0

// @f4 0x140630450
namespace f4m_140630450 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140630450(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140630450

// @f4 0x1406304a0
namespace f4m_1406304a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1406304a0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1406304a0

// @f4 0x1406304f0
namespace f4m_1406304f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cbe2a0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406304f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cbe2a0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406304f0

// @f4 0x140630540
namespace f4m_140630540 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct ZoneTarget;

struct ZoneTargetLink
{
    virtual ~ZoneTargetLink();

    ZoneTarget* target;
    ZoneTargetLink* next;
};

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener()
    {
        ZoneTargetLink* link = targets;
        while (link)
        {
            ZoneTargetLink* next = link->next;
            delete link;
            link = next;
        }
        targets = 0;
    }

    BGSZoneTargetListener* FUN_140630540(uint32_t deleteFlags);

private:
    ZoneTargetLink* targets;
};

BGSZoneTargetListener* BGSZoneTargetListener::FUN_140630540(uint32_t deleteFlags)
{
    this->BGSZoneTargetListener::~BGSZoneTargetListener();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140630540

// @f4 0x1406305e0
namespace f4m_1406305e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbe2a0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);

void* FUN_1406305e0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142cbe2a0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1406305e0

// @f4 0x140630630
namespace f4m_140630630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbe2a0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);

void* FUN_140630630(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142cbe2a0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140630630

// @f4 0x140630680
namespace f4m_140630680 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbe2a0[];
extern unsigned char DAT_142cbe2d0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140630680(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cbe2d0;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m10;
            cur->vf0(1);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
    apArg1->m0 = DAT_142cbe2a0;
    apArg1->m20 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140630680

// @f4 0x140630720
namespace f4m_140630720 {
class MemoryManager
{
public:
	void* Allocate(size_t size, uint32_t alignment, bool aligned);
	static MemoryManager& GetSingleton();
protected:
	static void UpdateInitState(char* manager, uint32_t* state);
};

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return *(MemoryManager*)&DAT_1438cc980;
}
extern __m128 DAT_143828470;

class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) throw() : iBits(rhs.iBits) {}
	uint32_t iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& rhs) throw() : H(rhs) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

struct hknpBodyIdBaseDiscriminant;
template <class T, T INVALID, class D>
struct hkHandle
{
	T m_value;
};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hkVector4f
{
	hkVector4f() throw() : m_quad(DAT_143828470) {}
	__m128 m_quad;
};

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId aBodyId, const T& aData) throw() : uiFlags(0), pNext(0), BodyId(aBodyId), Data(aData) {}
	virtual ~bhkTTNode() throw();

	uint32_t uiFlags;
	void* pNext;
	hknpBodyId BodyId;
	T Data;
};

// src: PC_PDB_2019 0x140630720 (layout)
class TargetEntry : public bhkTTNode<REFRHandle>
{
public:
	TargetEntry(REFRHandle ahZone, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahZone), eMaterialAtHit(0) {}
	virtual ~TargetEntry() throw();

	hkVector4f PositionAtHit;
	hkVector4f VelocityAtHit;
	unsigned int eMaterialAtHit;
};

class BGSZoneTargetListener
{
public:
	virtual void v0();
	virtual void v1();
	virtual TargetEntry* CreateTargetEntry(REFRHandle ahZone, hknpBodyId aBodyId);
	void* pZones;
};

// src: PC_PDB_2019 0x140630720
TargetEntry* BGSZoneTargetListener::CreateTargetEntry(REFRHandle ahZone, hknpBodyId aBodyId)
{
	void* memory = MemoryManager::GetSingleton().Allocate(0x50, 0x10, true);
	return memory ? new (memory) TargetEntry(ahZone, aBodyId) : 0;
}
}   // namespace f4m_140630720

// @f4 0x1406307c0
namespace f4m_1406307c0 {
extern char DAT_1438cc980;   // cbuffer
extern int DAT_1438cce00;    // uiinitFence

void FUN_141b0f450(void* manager, int* state);   // MemoryManager::UpdateInitState

class TESObjectREFR;
class TargetEntry;

struct hknpBodyId
{
	uint32_t value;
};

template <unsigned long N, unsigned long M>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : handle(other.handle) {}
	uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId k, T v) throw() : pad08(0), pad10(0), key(k.value), value(v) {}
	virtual ~bhkTTNode() throw();

	uint32_t pad08;
	void* pad10;
	uint32_t key;
	T value;
};

// src: RTTI (class name)
class ZoneEntry : public bhkTTNode<REFRHandle>
{
public:
	ZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahZone), pTargets(0) {}
	virtual ~ZoneEntry() throw();

	TargetEntry* pTargets;      // 0x20
};

// src: RTTI (class name)
class BGSZoneTargetListener
{
public:
	virtual void v0();
	virtual ZoneEntry* CreateZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId);

	ZoneEntry* pZones;          // 0x08
};

// src: PC_PDB_2019 0x1406307c0
ZoneEntry* BGSZoneTargetListener::CreateZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
	return memory ? new (memory) ZoneEntry(ahZone, aBodyId) : 0;
}
}   // namespace f4m_1406307c0

// @f4 0x140630850
namespace f4m_140630850 {
// src: RTTI .?AVTargetEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TargetEntry {
public:
    virtual void FUN_140630a10();  // vtable slot 1
    virtual void FUN_140630850();  // vtable slot 2
};

// Does nothing in this class.
void TargetEntry::FUN_140630850()
{
}
}   // namespace f4m_140630850

// @f4 0x140630860
namespace f4m_140630860 {
struct BSTreeNode_140630860 {
    uint64_t unk00;
    uint64_t unk08;
    BSTreeNode_140630860* left;
    uint32_t key;
    uint32_t unk1c;
};

BSTreeNode_140630860* FUN_140630860(BSTreeNode_140630860* node, int key) {
    while (node != 0 && node->key != key)
        node = node->left;
    return node;
}
}   // namespace f4m_140630860

// @f4 0x140630880
namespace f4m_140630880 {
struct TargetHandle_140630880
{
    uint32_t handle;
};

struct TargetEntry_140630880
{
    uint64_t unk00, unk08;
    TargetEntry_140630880* next;
    uint32_t unk18;
    uint32_t handle;
};

TargetEntry_140630880* FUN_140630880(TargetEntry_140630880* entry, TargetHandle_140630880* ahTarget)
{
    TargetHandle_140630880 target = *ahTarget;
    TargetEntry_140630880* result = entry;
    while (result != 0 && result->handle != target.handle)
        result = result->next;
    return result;
}
}   // namespace f4m_140630880

// @f4 0x1406308a0
namespace f4m_1406308a0 {
struct Key
{
    unsigned int value;
};

struct Entry
{
    unsigned char data[0x10];
    Entry* next;
    unsigned int flags;
    Key key;
};

struct EntryList
{
    unsigned char data[0x20];
    Entry* first;
};

extern "C" Entry* FUN_1406308a0(const EntryList* list, const Key& key)
{
    const Key target = key;
    Entry* entry = list->first;
    while (entry && entry->key.value != target.value)
        entry = entry->next;
    return entry;
}
}   // namespace f4m_1406308a0

// @f4 0x1406308c0
namespace f4m_1406308c0 {
// Reasoned: a singly linked list of entries keyed by id.
struct FUN_1406308c0_Node
{
    uint8_t             unk00[0x10];
    FUN_1406308c0_Node* next; // 0x10
    int32_t             id;   // 0x18
};

FUN_1406308c0_Node* FUN_1406308c0(FUN_1406308c0_Node* node, int32_t id)
{
    for (; node; node = node->next)
    {
        if (node->id == id)
            break;
    }
    return node;
}
}   // namespace f4m_1406308c0

// @f4 0x1406308e0
namespace f4m_1406308e0 {
// FUN_1406308e0: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406308e0 {
    Handle_1406308e0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406308e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406308e0 FUN_1406308e0();
};

Handle_1406308e0 Object_1406308e0::FUN_1406308e0()
{
    return Handle_1406308e0(handle);
}
}   // namespace f4m_1406308e0

// @f4 0x1406308f0
namespace f4m_1406308f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1406308f0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406308f0

// @f4 0x140630900
namespace f4m_140630900 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140630900(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140630900

// @f4 0x140630910
namespace f4m_140630910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_140630910(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140630910

// @f4 0x140630920
namespace f4m_140630920 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140630920(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140630920

// @f4 0x140630930
namespace f4m_140630930 {
// A linked list node.  src: reasoned name
struct Node
{
    char pad000[0x10];
    Node* m_p10;  // 0x10
};

// Unlinks the node from the list and returns the list head.
// src: reasoned name
void* FUN_140630930(Node* a1, Node* a2)
{
    if (a1 == a2)
        return a1->m_p10;

    Node* cur = a2;
    while (cur != NULL)
    {
        Node* next = cur->m_p10;
        if (a1 == next)
        {
            cur->m_p10 = next->m_p10;
            break;
        }
        cur = next;
    }

    return a2;
}
}   // namespace f4m_140630930

// @f4 0x140630970
namespace f4m_140630970 {
struct ListNode
{
    virtual void* Destroy(uint32_t flags);

    uint64_t unk08;
    ListNode* next;
    uint32_t unk18;
    uint32_t id;
};

struct NodeOwner
{
    uint8_t unk00[0x20];
    ListNode* nodes;

    // Unlinks node from the list starting at head.
    static void Unlink(ListNode*& head, ListNode* node)
    {
        if (node == head)
        {
            head = node->next;
        }
        else
        {
            for (ListNode* previous = head; previous; previous = previous->next)
            {
                ListNode* candidate = previous->next;
                if (node == candidate)
                {
                    previous->next = candidate->next;
                    break;
                }
            }
        }
    }

    void FUN_140630970(const uint32_t& id);
};

// Removes and destroys the node with the given id.
void NodeOwner::FUN_140630970(const uint32_t& id)
{
    uint32_t key = id;
    ListNode* node = nodes;
    while (node && node->id != key)
        node = node->next;
    if (!node)
        return;
    ListNode* head = nodes;
    Unlink(head, node);
    nodes = head;
    node->Destroy(1);
}
}   // namespace f4m_140630970

// @f4 0x1406309f0
namespace f4m_1406309f0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_141b158f0();

void FUN_1406309f0(Object* apThis)
{
	unsigned __int64 r0 = FUN_141b158f0();
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
}
}   // namespace f4m_1406309f0

// @f4 0x140630a10
namespace f4m_140630a10 {
// src: RTTI .?AVTargetEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TargetEntry {
public:
    virtual void FUN_140630a10();  // vtable slot 1
    virtual void FUN_140630850();  // vtable slot 2
};

// Does nothing in this class.
void TargetEntry::FUN_140630a10()
{
}
}   // namespace f4m_140630a10

// @f4 0x140630a20
namespace f4m_140630a20 {
// src: RTTI .?AVZoneEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ZoneEntry {
public:
    virtual void FUN_140630a20();  // vtable slot 2
};

// Does nothing in this class.
void ZoneEntry::FUN_140630a20()
{
}
}   // namespace f4m_140630a20

// @f4 0x140630a30
namespace f4m_140630a30 {
struct Record_140630a30
{
    unsigned __int64 field00;
    unsigned int flags;
};

// src: reasoned - sets or clears the supplied mask in the record's flags.
void UpdateFlagMask(Record_140630a30* record, unsigned int mask, bool enabled)
{
    if (enabled)
        record->flags |= mask;
    else
        record->flags &= ~mask;
}
}   // namespace f4m_140630a30

// @f4 0x140630a40
namespace f4m_140630a40 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140630a40 {
    uint8_t unknown0[64];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_140630a40(Owner_140630a40* p, int value) { p->value = value; }
}   // namespace f4m_140630a40

// @f4 0x140630a50
namespace f4m_140630a50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_140630a50(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_140630a50

// @f4 0x140630a60
namespace f4m_140630a60 {
struct Record_140630a60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    __m128 value;
};
void FUN_140630a60(Record_140630a60* destination, const __m128* source)
{
    destination->value = *source;
}
}   // namespace f4m_140630a60

// @f4 0x140630a70
namespace f4m_140630a70 {
struct Record_140630a70
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    __m128 value;
};
void FUN_140630a70(Record_140630a70* destination, const __m128* source)
{
    destination->value = *source;
}
}   // namespace f4m_140630a70

// @f4 0x140630a80
namespace f4m_140630a80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_140630a80(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_140630a80

// @f4 0x140630a90
namespace f4m_140630a90 {
void FUN_140630a90(__m128* value)
{
    *value = _mm_setzero_ps();
}
}   // namespace f4m_140630a90

// @f4 0x140630aa0
namespace f4m_140630aa0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140630aa0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140630aa0

// @f4 0x140630ac0
namespace f4m_140630ac0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140630ac0(void **item);
};

bool HolderStub::FUN_140630ac0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140630ac0

// @f4 0x140630b00
namespace f4m_140630b00 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_140630b00(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_140630b00

// @f4 0x140630b20
namespace f4m_140630b20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140630b20(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140630b20

// @f4 0x140630b30
namespace f4m_140630b30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140630b30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140630b30

// @f4 0x140630b80
namespace f4m_140630b80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140630b80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140630b80

// @f4 0x140630bd0
namespace f4m_140630bd0 {
// src: PC_PDB_2019 0x140630bd0

class FOCollisionListener;

extern "C" FOCollisionListener* DAT_1458d0ad0;
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* p);
extern "C" void FUN_141b10d00(BSTArrayBase* p);

struct SingletonStandIn {
    char pad[8];

    SingletonStandIn(FOCollisionListener* self);
};

struct DamageStandIn {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    DamageStandIn() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

class FOCollisionListener : public SingletonStandIn {
public:
    FOCollisionListener();

    virtual void update() {}

    DamageStandIn damage;
};

FOCollisionListener::FOCollisionListener() : SingletonStandIn(this) {}

inline SingletonStandIn::SingletonStandIn(FOCollisionListener* self) {
    SingletonStandIn* base = reinterpret_cast<SingletonStandIn*>(reinterpret_cast<char*>(self) + 8);
    DAT_1458d0ad0 = static_cast<FOCollisionListener*>(base);
}
}   // namespace f4m_140630bd0

// @f4 0x140630c30
namespace f4m_140630c30 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern unsigned __int64 DAT_1458d0ad0;
extern void* DAT_142cbe458[];
unsigned __int64 FUN_140631350();
unsigned __int64 FUN_1406319d0(void*);

void FUN_140630c30(Object* apThis)
{
	apThis->pVtable = DAT_142cbe458;
	unsigned __int64 r0 = FUN_140631350();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_1406319d0(&apThis->k10);
	unsigned __int64 v1 = r1;
	DAT_1458d0ad0 = 0;
}
}   // namespace f4m_140630c30
