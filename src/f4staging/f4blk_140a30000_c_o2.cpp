// src/f4staging/f4blk_140a30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140a3c150
namespace f4m_140a3c150 {
// addr: 0x140a3c150
// src: PC_PDB_2019 0x140a3c150
// src: public symbol name, PC_PDB_2019 0x140a3c150

// BSContainer::ForEachResult
enum ForEachResult_140a3c150 {
    kStop_140a3c150 = 0,
    kContinue_140a3c150 = 1
};

// TESQuest
class TESQuest_140a3c150 {
public:
    // GetActive
    bool FUN_1405d6aa0() const;
};

// quest target record: flags and a list of target references
struct TESQuestTarget_140a3c150 {
    uint8_t flags;
    char reserved0[0x1F];
    BSTArrayHeapAllocator targets;
    uint32_t uiTargetCount;
    char reserved1[4];

    void** begin() const { return uiTargetCount == 0 ? nullptr : reinterpret_cast<void**>(targets.data); }
    void** end() const { return uiTargetCount == 0 ? nullptr : reinterpret_cast<void**>(targets.data) + uiTargetCount; }
};

// array of quest targets
struct QuestTargetArray_140a3c150 {
    BSTArrayHeapAllocator allocator;
    uint32_t uiCount;
    char reserved0[4];
    uint64_t uiNextRepath;

    TESQuestTarget_140a3c150** begin() const { return uiCount == 0 ? nullptr : reinterpret_cast<TESQuestTarget_140a3c150**>(allocator.data); }
    TESQuestTarget_140a3c150** end() const { return uiCount == 0 ? nullptr : reinterpret_cast<TESQuestTarget_140a3c150**>(allocator.data) + uiCount; }
};

// forward iterator over a pointer array
template <class T>
struct ArrayIterator_140a3c150 {
    T* p;
    ArrayIterator_140a3c150(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    ArrayIterator_140a3c150& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator_140a3c150& r) const { return p != r.p; }
};

// captured state handed to the per-target visitor
struct CompassTargetVisitor_140a3c150 {
    CompassTargetVisitor_140a3c150(bool& arHostile, void* apFunctor) : pHostile(&arHostile), pFunctor(apFunctor) {}
    bool* pHostile;
    void* pFunctor;
};

extern bool DAT_143782598;
// per-target visitor body
extern ForEachResult_140a3c150 FUN_140a3ca50(CompassTargetVisitor_140a3c150* pVisitor, void* pTargetRef);

template <class F>
inline void ForEachRef_140a3c150(TESQuestTarget_140a3c150* apTarget, const F& afFunctor)
{
    for (ArrayIterator_140a3c150<void*> ref = apTarget->begin(), refEnd = apTarget->end(); ref != refEnd; ++ref) {
        if (FUN_140a3ca50(const_cast<F*>(&afFunctor), *ref) != kContinue_140a3c150)
            break;
    }
}

// CalculateCompassMarkersFunctor
class CalculateCompassMarkersFunctor_140a3c150 {
public:
    // operator()
    ForEachResult_140a3c150 FUN_140a3c150(TESQuest_140a3c150* const& arQuest, QuestTargetArray_140a3c150* apTargetList);
private:
    char reserved0[0x30];
    uint32_t uiActiveMarkerCount;
    char reserved1[0x24];
};

ForEachResult_140a3c150 CalculateCompassMarkersFunctor_140a3c150::FUN_140a3c150(TESQuest_140a3c150* const& arQuest, QuestTargetArray_140a3c150* apTargetList)
{
    for (ArrayIterator_140a3c150<TESQuestTarget_140a3c150*> it = apTargetList->begin(), last = apTargetList->end(); it != last; ++it) {
        if (!DAT_143782598 || uiActiveMarkerCount >= 0x10)
            break;
        if (arQuest->FUN_1405d6aa0()) {
            TESQuestTarget_140a3c150* pTarget = *it;
            bool hostile = (pTarget->flags & 2) > 0;
            ForEachRef_140a3c150(pTarget, CompassTargetVisitor_140a3c150(hostile, this));
        }
    }
    return kContinue_140a3c150;
}
}   // namespace f4m_140a3c150

// @f4 0x140a3c910
namespace f4m_140a3c910 {
struct Page_140a3c910
{
    char data[0xa80];
    Page_140a3c910* next;
};

struct Arena_140a3c910
{
    Page_140a3c910* head;
    Page_140a3c910** tailLink;
    Page_140a3c910* tail;
    Page_140a3c910* freePages;
    char* first;
    char* cursor;
    unsigned int count;

    void ReleaseHeadPage()
    {
        Page_140a3c910* next = head->next;
        if (head == tail)
        {
            first = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        }
        else
        {
            cursor = next->data;
        }
        head->next = freePages;
        freePages = head;
        head = next;
    }

    void PopFront()
    {
        cursor += 0x38;
        if (cursor >= reinterpret_cast<char*>(&head->next))
        {
            ReleaseHeadPage();
        }
        --count;
    }

};

// src: PC_PDB_2019 CalculateCompassMarkersFunctor
class CalculateCompassMarkersFunctor
{
public:
    Arena_140a3c910 HUDMarkerDataA;

    void ClearParamList();
};

// src: PC_PDB_2019 0x140a3c910
void CalculateCompassMarkersFunctor::ClearParamList()
{
    while (HUDMarkerDataA.count)
    {
        HUDMarkerDataA.PopFront();
    }
    while (HUDMarkerDataA.head)
    {
        HUDMarkerDataA.ReleaseHeadPage();
    }
    HUDMarkerDataA.tailLink = &HUDMarkerDataA.head;
    HUDMarkerDataA.tail = 0;
    HUDMarkerDataA.first = 0;
    HUDMarkerDataA.cursor = 0;
}
}   // namespace f4m_140a3c910

// @f4 0x140a3c9d0
namespace f4m_140a3c9d0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t FUN_140a3c9d0(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::FUN_140a3c9d0(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a3c9d0

// @f4 0x140a3ca00
namespace f4m_140a3ca00 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t FUN_140a3ca00(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140a3ca00

// @f4 0x140a3cd00
namespace f4m_140a3cd00 {
// A form.
class TESForm {
public:
    virtual void Unk00() throw();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle(const ObjectRefHandle& other) throw() : value(other.value) {}

    uint32_t value;
};

void FUN_140023740(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    FUN_140023740(&handle, &reference);
    return reference;
}

// Keeps the count taken on a resolved reference and gives it back at the end.
struct ResolvedReference {
    ResolvedReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ResolvedReference() throw()
    {
        if (reference) {
            reference->DecRef();
        }
    }

    TESObjectREFR* reference;
};

bool FUN_140ca5660(TESObjectREFR* reference) throw();

// What the visited references are handed to.
struct Receiver {
    void FUN_140a3c050(ObjectRefHandle handle, uint32_t kind, bool special, bool notify) throw();
};

// Hands up to sixteen references to a receiver, one per call.
struct CollectFunctor {
    uint32_t FUN_140a3cd00(const ObjectRefHandle& handle) throw();

    uint32_t* count;
    Receiver* receiver;
};

// Hands the reference behind the handle to the receiver while fewer than sixteen were collected; returns whether
// there is still room.
uint32_t CollectFunctor::FUN_140a3cd00(const ObjectRefHandle& handle) throw()
{
    ResolvedReference resolved(Resolve(handle));
    TESObjectREFR* reference = resolved.reference;
    if (reference && *count < 0x10) {
        bool special = FUN_140ca5660(reference);
        receiver->FUN_140a3c050(handle, special ? 10 : 4, special, true);
    }
    return *count < 0x10;
}
}   // namespace f4m_140a3cd00

// @f4 0x140a3cdd0
namespace f4m_140a3cdd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a3cdd0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3cdd0

// @f4 0x140a3ce50
namespace f4m_140a3ce50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a3ce50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3ce50

// @f4 0x140a3cee0
namespace f4m_140a3cee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a3cee0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a3cee0

// @f4 0x140a3cf00
namespace f4m_140a3cf00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a3cf00(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a3cf00

// @f4 0x140a3cf50
namespace f4m_140a3cf50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a3cf50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a3cf50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a3cf50* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a3cf50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a3cf50(void* context, Entry140a3cf50** item)
{
    EntryManager140a3cf50* manager = DAT_1438ccfd0;
    Entry140a3cf50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a3cf50

// @f4 0x140a3cfa0
namespace f4m_140a3cfa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a3cfa0(ManagedObject* const& object)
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
}   // namespace f4m_140a3cfa0
