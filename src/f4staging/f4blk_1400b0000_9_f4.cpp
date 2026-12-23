// src/f4staging/f4blk_1400b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include <new>

// @f4 0x1400b9110
namespace f4m_1400b9110 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraUsedMarkers : BSExtraData { Arr arr; ExtraUsedMarkers(); virtual ~ExtraUsedMarkers(); };
ExtraUsedMarkers::ExtraUsedMarkers() : BSExtraData(0x12) {}
}   // namespace f4m_1400b9110

// @f4 0x1400b91c0
namespace f4m_1400b91c0 {
// Marks or clears an actor's use of one furniture marker of the owning reference.

extern __declspec(thread) uint32_t DAT_146a8c9c0; // current allocation context of this thread

// src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    // Handles are returned through a hidden pointer, as in the game's calls.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (symbol map)
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR {
};

// src: PC_PDB_2019 (class name)
struct MarkerUsedData {
    BSPointerHandle<Actor> hActor;  // src: reasoned name
    uint32_t uiMarkerIndex;         // src: reasoned name
    float fTimeStamp;               // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t move = tail < count ? tail : count;
        MoveItems(this->data, index, size - move, move, sizeof(T));
        size -= count;
    }

    template <class A1, class A2, class A3>
    uint32_t Add(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            ConstructItems(index, 1, a1, a2, a3);
        }
        return index;
    }

private:
    template <class A1, class A2, class A3>
    void ConstructItems(uint32_t index, uint32_t count, A1 a1, A2 a2, A3 a3);
};

// Sets the thread's allocation context for the lifetime of the scope.
struct MemoryContextScope {
    MemoryContextScope(uint32_t uiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = uiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint32_t unk10;
};

// src: PC_PDB_2019 (class name)
class ExtraUsedMarkers : public BSExtraData {
public:
    void SetMarkerUsed(unsigned int auiMarkerIndex, Actor& arActor, bool abVal);

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;
};

// src: PC_PDB_2019 0x1400b91c0
void ExtraUsedMarkers::SetMarkerUsed(unsigned int auiMarkerIndex, Actor& arActor, bool abVal)
{
    MemoryContextScope scope(0x5e);

    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < UsedMarkerArray.size; ++i) {
        MarkerUsedData& data = UsedMarkerArray[i];
        if (auiMarkerIndex == data.uiMarkerIndex && arActor.GetHandle().handle.handle == data.hActor.handle.handle) {
            if (!abVal) {
                UsedMarkerArray.RemoveFast(i);
            }
            bFound = true;
        }
    }

    if (!bFound && abVal) {
        UsedMarkerArray.Add(auiMarkerIndex, &arActor, 0.0f);
    }
}
}   // namespace f4m_1400b91c0

// @f4 0x1400b93b0
namespace f4m_1400b93b0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraReservedMarkers : BSExtraData { Arr arr; ExtraReservedMarkers(); virtual ~ExtraReservedMarkers(); };
ExtraReservedMarkers::ExtraReservedMarkers() : BSExtraData(0x7e) {}
}   // namespace f4m_1400b93b0

// @f4 0x1400b9450
namespace f4m_1400b9450 {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const Handle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// The empty handle (placeholder name: not in the symbols; its type as the untyped base is reasoned from the copy
// the conditional makes of the returned handle).
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;
// The current game time in hours, and the two reservation lengths (placeholder names).
extern float DAT_145ac7a08;
extern float DAT_142c5443c;
extern float DAT_14371bc18;

// Files the allocations made while it lives under one memory context (reasoned name: the type is not in the symbols).
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// The engine's array template, cut down to what this function uses (iterator and begin/end are reasoned names).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T* ptr;
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size); }

    // BSTArray::Add<unsigned int, Actor*, float> (symbols): grows the array by one and builds the item in place.
    template <class A1, class A2, class A3>
    uint32_t Add(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(a1, a2, a3);
        return uiIndex;
    }
};

// One reserved marker: who holds it and until when.  src: PC_PDB_2019 (names of the type and constructor)
struct MarkerUsedData {
    MarkerUsedData(unsigned int auiMarkerIndex, Actor* apActor, float afTime)
        : hActor(apActor ? apActor->GetActorHandle() : DAT_1438cce04), uiMarkerIndex(auiMarkerIndex), fReservedUntil(-FLT_MAX)
    {
        fReservedUntil = DAT_145ac7a08 + afTime;
    }
    // Gives the marker to a new holder (reasoned name).
    void Set(Actor* apActor, float afTime)
    {
        hActor = apActor ? apActor->GetActorHandle() : DAT_1438cce04;
        fReservedUntil = DAT_145ac7a08 + afTime;
    }

    BSPointerHandle<Actor> hActor;      // 0x0 (field names are guesses)
    unsigned int uiMarkerIndex;         // 0x4
    float fReservedUntil;               // 0x8
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;                 // 0x08
    uint8_t ucType;                     // 0x10 (guess)
};

class ExtraReservedMarkers : public BSExtraData {
public:
    void SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abVal);

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> ReservedMarkerArray;   // 0x18
};

// src: PC_PDB_2019 0x1400b9450
void ExtraReservedMarkers::SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abVal)
{
    MemoryContextScope kContext(94);
    // abVal picks the longer or the shorter reservation (the meaning of the two lengths is a guess).
    float fTime = abVal ? DAT_142c5443c : DAT_14371bc18;
    bool bFound = false;
    for (MarkerUsedData& kData : ReservedMarkerArray) {
        if (auiMarkerIndex == kData.uiMarkerIndex) {
            kData.Set(apActor, fTime);
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        BSTArray<MarkerUsedData, BSTArrayHeapAllocator>& kArray = ReservedMarkerArray;
        kArray.Add(auiMarkerIndex, apActor, fTime);
    }
}
}   // namespace f4m_1400b9450

// @f4 0x1400b9930
namespace f4m_1400b9930 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool zeroed);

struct ListEntry {
    void* key;
    bool flag;
};

struct ListNode {
    ListEntry* item;
    ListNode* next;

    ListNode(ListEntry* first)
    {
        item = first;
        next = 0;
    }
};

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

struct EntryOwner {
    char pad_00[0x18];
    ListNode* entries;
};

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

static void* AllocateNode()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, 16, 0, false);
}

void FUN_1400b9930(EntryOwner* owner, void* key, bool flag)
{
    AllocationTagScope scope(0x5e);

    ListEntry* entry = 0;
    for (ListNode* node = owner->entries; node; node = node->next) {
        entry = node->item;
        if (!entry)
            break;
        if (entry->key == key)
            goto done;
    }

    entry = static_cast<ListEntry*>(AllocateNode());
    ListNode* head = owner->entries;
    if (entry) {
        if (head->item) {
            void* memory = AllocateNode();
            ListNode* node = memory ? new (memory) ListNode(head->item) : 0;
            node->next = head->next;
            head->next = node;
            head->item = entry;
        } else {
            head->item = entry;
        }
    }
done:
    entry->key = key;
    entry->flag = flag;
}






}   // namespace f4m_1400b9930
