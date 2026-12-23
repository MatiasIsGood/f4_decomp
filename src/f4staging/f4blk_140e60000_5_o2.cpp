// src/f4staging/f4blk_140e60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140e65060
namespace f4m_140e65060 {
struct ActorKnowledge;

struct HandleEntry
{
    uint32_t uiIndex : 21;
    uint32_t uiAge : 5;
    uint32_t bInUse : 1;
    uint32_t pad04;
    struct HandleObject { uint64_t unk00; uint32_t uiHandleInfo; }* pObject;
};

extern HandleEntry DAT_1438cd030[];
extern float DAT_145ac7a08;
extern float DAT_143719c68;

struct DetectionTarget
{
    virtual void DeleteThis0();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&iRefCount) == 0) DeleteThis(); }

    volatile long iRefCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t uiLastSeenTime;
};

struct ActorHandle
{
    uint32_t uiIndex : 21;
    uint32_t uiAge : 5;
};

struct ActorKnowledge
{
    void ClearDetectionState();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    ActorHandle hTarget;
    uint64_t unk18;
    uint64_t unk20;
    DetectionTarget* pDetection;
};

struct KnowledgePair
{
    uint64_t key;
    ActorKnowledge* pKnowledge;
};

inline bool IsHandleValid(const ActorHandle& arHandle)
{
    uint32_t index = arHandle.uiIndex;
    HandleEntry& entry = DAT_1438cd030[index];
    if (entry.bInUse && entry.uiAge == arHandle.uiAge)
        return (entry.pObject->uiHandleInfo >> 11) == index;
    return false;
}

inline float AsFloat(uint32_t bits)
{
    union { uint32_t u; float f; } value;
    value.u = bits;
    return value.f;
}

enum ForEachResult
{
    kContinue = 1
};

struct KnowledgeUpdater
{
    ForEachResult FUN_140e65060(KnowledgePair& arPair, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x140e65060
ForEachResult KnowledgeUpdater::FUN_140e65060(KnowledgePair& arPair, bool& arbRemove) const
{
    ActorKnowledge* knowledge = arPair.pKnowledge;
    if (IsHandleValid(knowledge->hTarget))
    {
        DetectionTarget* detection = knowledge->pDetection;
        if (detection)
        {
            detection->IncRefCount();
            if (DAT_145ac7a08 - AsFloat(detection->uiLastSeenTime) > DAT_143719c68)
                knowledge->ClearDetectionState();
            detection->DecRefCount();
        }
    }
    else
    {
        arbRemove = true;
    }
    return kContinue;
}
}   // namespace f4m_140e65060

// @f4 0x140e65260
namespace f4m_140e65260 {
extern "C" void FUN_140d7ec20(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void FUN_140e6ee50(void* a, void* b, void* c, uint32_t d);

struct Cls_140e65260 {
    void** unk00;
    uint8_t* unk08;
};

struct Cls_140e65260_b {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint8_t unk1c[0x4];
    void* unk20;
};

extern "C" int FUN_140e65260(Cls_140e65260* self, Cls_140e65260_b* arg)
{
    uint8_t* p = self->unk08;
    uint32_t r8d = arg->unk18;
    void* rcx = *self->unk00;
    uint32_t r9d = *p;
    void* rdx = arg->unk00;
    FUN_140d7ec20(rcx, rdx, r8d, r9d);
    void* rdx2 = *self->unk00;
    uint32_t r9d2 = arg->unk18;
    void* rcx2 = arg->unk20;
    FUN_140e6ee50(rcx2, rdx2, arg, r9d2);
    return 1;
}
}   // namespace f4m_140e65260

// @f4 0x140e65300
namespace f4m_140e65300 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140e65300(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e65300

// @f4 0x140e65380
namespace f4m_140e65380 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e65380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e65380

// @f4 0x140e65400
namespace f4m_140e65400 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e65400(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e65400

// @f4 0x140e654b0
namespace f4m_140e654b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e654b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e654b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e654b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140e654b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e654b0(void* context, Entry140e654b0** item)
{
    EntryManager140e654b0* manager = DAT_1438ccfd0;
    Entry140e654b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e654b0

// @f4 0x140e65500
namespace f4m_140e65500 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e65500(ManagedObject* const& object)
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
}   // namespace f4m_140e65500

// @f4 0x140e65580
namespace f4m_140e65580 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e65580(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e65580

// @f4 0x140e655a0
namespace f4m_140e655a0 {
extern unsigned __int64 DAT_1438ccfd8;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force  // src: PDB 1.10.155
extern void FUN_140004050(unsigned __int64 entryDb, void* handle);

// <lambda_25962b3284c480669cab280b33c27c06>::<helper_func_cdecl>  // src: PDB 1.10.155
char FUN_140e655a0(void* aHandle)
{
    FUN_140004050(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140e655a0

// @f4 0x140e655d0
namespace f4m_140e655d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e655d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e655d0

// @f4 0x140e65620
namespace f4m_140e65620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e65620(ManagedObject* const& object)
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
}   // namespace f4m_140e65620

// @f4 0x140e656e0
namespace f4m_140e656e0 {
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
int FUN_140e656e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e656e0

// @f4 0x140e65720
namespace f4m_140e65720 {
void FUN_1400115b0(void *object);

int FUN_140e65720(void *object) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *reinterpret_cast<void **>(first);
  FUN_1400115b0(second);
  return 1;
}
}   // namespace f4m_140e65720

// @f4 0x140e658b0
namespace f4m_140e658b0 {
uint8_t FUN_140fc91c0(char*);
uint32_t FUN_140e65170(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140e658b0(char* arg0, char* arg1)
{
    uint8_t result1 = FUN_140fc91c0(arg1);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        return FUN_140e65170(value2, arg1);
    }
    return 1;
}
}   // namespace f4m_140e658b0

// @f4 0x140e65910
namespace f4m_140e65910 {
uint64_t FUN_140d7ec20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_140e6ee50(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t FUN_140e65910(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4);
    FUN_140d7ec20(value7, value5, value2, static_cast<uint32_t>(value6));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value1);
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value9);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    FUN_140e6ee50(value12, value11, arg2, value10);
    return 1;
}
}   // namespace f4m_140e65910

// @f4 0x140e65990
namespace f4m_140e65990 {
struct Form_140e65990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e65990
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e65990** form);

struct Functor_140e65990
{
    const uint8_t* formType;
    Collector_140e65990** collector;

    uint32_t operator()(Form_140e65990** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e65990(Functor_140e65990* self, Form_140e65990** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e65990

// @f4 0x140e65a30
namespace f4m_140e65a30 {
struct Info_140e65a30 {
    char pad[0x1a];
    uint8_t kind;
};

struct Item_140e65a30 {
    Info_140e65a30* info;       // 0x00
    char pad08[0x10];
    uint32_t value;             // 0x18
    uint32_t pad1c;
    void* target;               // 0x20
};

struct Ctx_140e65a30 {
    void** first;               // 0x00
    uint8_t* flag;              // 0x08
};

void FUN_140d7ec20(void* a, Info_140e65a30* info, uint32_t value, uint32_t flag) throw();
void FUN_140e6ee50(void* target, void* a, Item_140e65a30* item, uint32_t value) throw();

struct Closure_140e65a30 {
    uint8_t* kind;              // 0x00
    Ctx_140e65a30** ctx;        // 0x08

    int FUN_140e65a30(Item_140e65a30* item);
};

int Closure_140e65a30::FUN_140e65a30(Item_140e65a30* item)
{
    if (item->info->kind == *kind) {
        Ctx_140e65a30* c = *ctx;
        FUN_140d7ec20(*c->first, item->info, item->value, *c->flag);
        FUN_140e6ee50(item->target, *c->first, item, item->value);
    }
    return 1;
}
}   // namespace f4m_140e65a30

// @f4 0x140e65ae0
namespace f4m_140e65ae0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140e65ae0(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140e65ae0

// @f4 0x140e65b20
namespace f4m_140e65b20 {
// src: PC_PDB_2019 0x140e65b20

extern "C" {
void* FUN_141b138a0(void* arena, unsigned int size);
void FUN_141b41d70(void* dest, const void* src);
}

struct BSFixedString_ {
    void* data;
};

namespace AnimationSpeedInformationTypes {
struct AnimationStateAdjustment_ {
    BSFixedString_ state;
    unsigned int adjustment;
    unsigned char flag0;
    unsigned char flag1;
};
}

struct BSTObjectArenaScrapAlloc_ {
    void* heap;
};

template <class T, class Allocator, int PageSize>
struct BSTObjectArena_ : Allocator {
    struct Page {
        T items[PageSize];
        Page* pNext;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <class T, class Allocator>
struct BSTArray_ : Allocator, BSTArrayBase {
    T const* begin() const {
        if (size == 0) return 0;
        return (T const*)((BSTArrayHeapAllocator*)this)->data;
    }
    T const* end() const {
        if (size == 0) return 0;
        T const* base = (T const*)((BSTArrayHeapAllocator*)this)->data;
        return base + size;
    }
};

typedef AnimationSpeedInformationTypes::AnimationStateAdjustment_ U;
typedef BSTObjectArena_<U, BSTObjectArenaScrapAlloc_, 16> Arena;
typedef BSTArray_<U, BSTArrayHeapAllocator> Self;

struct IterRef { U const* p; unsigned int dummy; };

bool FUN_140e65b20(Self const* self, Arena* ar)
{
    IterRef itr = { self->begin(), 0 };
    U const* endPtr = self->end();
    for (; itr.p != endPtr; ++itr.p)
    {
        unsigned char const* f = (unsigned char const*)&itr.p->flag0;
        Arena::Page* page = ar->pCurr;
        if (!page || ar->pCurrAddPos == ar->pCurr->items + 16)
        {
            Arena::Page* np = ar->pAvail;
            if (np) ar->pAvail = np->pNext;
            else np = (Arena::Page*)FUN_141b138a0(ar, sizeof(Arena::Page));
            if (np) { np->pNext = 0; *ar->ppTail = np; ar->ppTail = &np->pNext; }
            else np = 0;
            ar->pCurr = np;
            ar->pCurrAddPos = np->items;
            if (!ar->pCurrHeadPos) ar->pCurrHeadPos = np->items;
        }
        U* slot = ar->pCurrAddPos;
        ++ar->Size;
        ar->pCurrAddPos = slot + 1;
        if (slot)
        {
            FUN_141b41d70(&slot->state, &itr.p->state);
            slot->adjustment = itr.p->adjustment;
            slot->flag0 = f[0];
            slot->flag1 = f[1];
        }
    }
    return true;
}
}   // namespace f4m_140e65b20

// @f4 0x140e65d80
namespace f4m_140e65d80 {
class ActorKnowledge;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<unsigned, NiPointer<ActorKnowledge> > KnowledgeEntry;
typedef TupleUtils::FirstObjectSortingFunctor<unsigned, NiPointer<ActorKnowledge> > KnowledgeOrder;

template <>
// src: PC_PDB_2019 0x140e65d80
unsigned ArrayPartitionRecursive(BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>& arArray,
                                 const KnowledgeOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const KnowledgeEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(KnowledgeEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_140e65d80

// @f4 0x140e65e70
namespace f4m_140e65e70 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140e65d80(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140e65e70(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140e65d80(range, items, low, high);
        if (split != 0) {
            FUN_140e65e70(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140e65e70

// @f4 0x140e65f50
namespace f4m_140e65f50 {
// FUN_140e65f50: gives every item of an array of heap blocks back to the heap, then empties the array (its buffer goes
// back too when asked). The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BlockArray
{
    void FUN_140e65f50(bool release);

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    void clear(bool release)
    {
        if (allocator.data)
        {
            if (release)
                allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BlockArray::FUN_140e65f50(bool release)
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    clear(release);
}
}   // namespace f4m_140e65f50
