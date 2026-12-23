// src/f4staging/f4blk_1424a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"

// @f4 0x1424a8610
namespace f4m_1424a8610 {
uint64_t FUN_141b503d0(uint64_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1424a60d0[];

uint32_t FUN_1424a8610(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x68);
    if (value2 != 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3);
        *reinterpret_cast<uint8_t*>(value1 + 0x6d) = static_cast<uint8_t>(value4 == 0);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6);
        const uint64_t callResult1 = FUN_141b503d0(value8, reinterpret_cast<uintptr_t>(DAT_1424a60d0), value7, 0);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint32_t*>(value10) = (*reinterpret_cast<const uint32_t*>(value10) + 1);
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1 + 0x69);
    if (value3 == 0) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    *reinterpret_cast<uint8_t*>(value1 + 0x6d) = static_cast<uint8_t>(value5 == 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
    const uint64_t callResult1 = FUN_141b503d0(value9, reinterpret_cast<uintptr_t>(DAT_1424a60d0), value8, 0);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value11) = (*reinterpret_cast<const uint32_t*>(value11) + 1);
    return 1;
}
}   // namespace f4m_1424a8610

// @f4 0x1424a8670
namespace f4m_1424a8670 {
int64_t FUN_141b158f0();
int FUN_142936bcc(void (*func)());

// A countdown measured in performance-counter ticks.
struct TickTimer {
    void* unk00;
    int64_t start;
    int64_t duration;
    bool unk18;
    bool unk19;

    bool IsExpired() const { return duration != 0 && FUN_141b158f0() - start > duration; }
};

// The shared timer, the guard bit that records its construction, and its exit-time cleanup.
extern TickTimer DAT_1458cd0a8;
extern uint32_t DAT_1458cd0c8;
void FUN_142b51850();

// Returns the shared timer, constructing it and registering its cleanup on first use.
inline TickTimer& GetTimer()
{
    if (!(DAT_1458cd0c8 & 1)) {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0a8.start = 0;
        DAT_1458cd0a8.duration = 0;
        DAT_1458cd0a8.unk19 = false;
        DAT_1458cd0a8.unk00 = 0;
        FUN_142936bcc(FUN_142b51850);
    }
    return DAT_1458cd0a8;
}

// The object whose pending work is flushed before the timer is read.
struct TimedOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    bool unk68;
    bool unk69;
};

void FUN_1424a60d0(TimedOwner* owner);

// Flushes the owner's pending work, then returns nonzero while the shared timer has not run out.
int FUN_1424a8670(void*, void*, TimedOwner** ownerRef)
{
    TimedOwner* owner = *ownerRef;
    if (owner->unk68 || owner->unk69) {
        FUN_1424a60d0(owner);
    }
    return !GetTimer().IsExpired();
}
}   // namespace f4m_1424a8670

// @f4 0x1424a8740
namespace f4m_1424a8740 {
uint64_t FUN_1424aab70(uint64_t, uint64_t);

uint32_t FUN_1424a8740(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x68);
    if (value2 != 0) {
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1 + 0x69);
    if (value3 != 0) {
        return 1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x6c);
    if (value4 == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_1424aab70(value5, arg3);
    return 1;
}
}   // namespace f4m_1424a8740

// @f4 0x1424a8770
namespace f4m_1424a8770 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1424a8770: hash a 64-bit value with the supplied seed.
uint32_t FUN_1424a8770(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1424a8770

// @f4 0x1424a8790
namespace f4m_1424a8790 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1424a8790(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1424a8790

// @f4 0x1424a87d0
namespace f4m_1424a87d0 {
// Releases the entry's value object.  src: reasoned (call on removal)
extern void FUN_1424abb20(void* value);

struct ScatterTableEntry1424a87d0
{
    uint64_t key;
    void* value;
    ScatterTableEntry1424a87d0* next;
};

struct ScatterTable1424a87d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1424a87d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1424a87d0(ScatterTable1424a87d0* table, ScatterTableEntry1424a87d0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1424a87d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1424a87d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1424a87d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_1424abb20(entry->value);
                    } else {
                        entry->next = 0;
                        FUN_1424abb20(entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1424a87d0

// @f4 0x1424a8990
namespace f4m_1424a8990 {
struct FormatResource;
struct FormatName;

struct FormatStyle;
FormatStyle* FUN_1424cac90(FormatStyle* destination, const FormatStyle& source) throw();

struct FormatStyle
{
    __forceinline FormatStyle(const FormatStyle& source) throw()
    {
        FUN_1424cac90(this, source);
    }

    uint32_t color;
    float size;
    float spacing;
    const FormatName* name;
    const FormatName* alternateName;
    FormatResource* resource;
    uint16_t attributes;
    uint8_t alignment;
    uint8_t styleFlags;
    FormatResource* overrideResource;
    uint32_t overrideColor;
    float overrideSize;
    uint32_t overrideFlags;
};

struct StyleArray
{
    void* heap;
    FormatStyle* entries;
};


void FUN_1424a8990(StyleArray* array, uint32_t start, uint32_t count, const FormatStyle& source)
{
    FormatStyle* destination = array->entries + start;
    if (count != 0)
    {
        size_t remaining = count;
        do
        {
            new (destination) FormatStyle(source);
            ++destination;
        }
        while (--remaining != 0);
    }
}
}   // namespace f4m_1424a8990

// @f4 0x1424a8a30
namespace f4m_1424a8a30 {
// Reference counter of the engine's intrusive smart pointers.  // src: PC_PDB_2019
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

// The message a path node carries an action for.  // src: PC_PDB_2019
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// Intrusive smart pointer: assigning releases the old target and takes a reference on the new one.  // src: CommonLibF4
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (arRHS.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;  // 0x00
};

// Copies a location's position, cell and triangle.  // BSPathingLocation::operator= at 0x1424891f0
extern "C" void FUN_1424891f0(BSPathingLocation* pDest, const BSPathingLocation* pSource);

// Copy a vector field by field.  // src: reasoned
inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

// One waypoint of a built path: where it is and how it is left.  // src: PC_PDB_2019
class BSPathingNode
{
public:
    BSPathingLocation Location;                                                          // 0x00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;   // 0x30
    NiPoint3 Tangent;                                                                    // 0x38
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// Copies every node into the destination array, growing it only when its buffer is too small.
// src: PC_PDB_2019 0x1424a8a30
template <>
template <>
bool BSTArray<BSPathingNode, BSTArrayHeapAllocator>::CopyTo<BSPathingNode, BSScrapArrayAllocator>(BSTArray<BSPathingNode, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BSPathingNode& rItem : *this)
        {
            BSPathingNode& rDest = arDestArray[uiIndex++];
            FUN_1424891f0(&rDest.Location, &rItem.Location);
            rDest.spActionAtNode = rItem.spActionAtNode;
            AssignPoint(rDest.Tangent, rItem.Tangent);
        }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BSPathingNode& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                {
                    BSPathingNode& rDest = arDestArray[uiIndex++];
                    FUN_1424891f0(&rDest.Location, &rItem.Location);
                    rDest.spActionAtNode = rItem.spActionAtNode;
                    AssignPoint(rDest.Tangent, rItem.Tangent);
                }
                else
                {
                    arDestArray.Add(rItem);
                }
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1424a8a30

// @f4 0x1424a8c40
namespace f4m_1424a8c40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A request for a path.  src: modding community (Buffout 4 PDB, name)
class BSPathingRequest;

// The work of one pathing task.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x68,
// +0x69 and +0x6c)
class PathingTaskData {
public:
    uint8_t pad00[0x68];
    bool flag68;
    bool flag69;
    uint8_t pad6a[2];
    bool flag6c;
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }

    T* object;
};

namespace {
// The server that runs pathing tasks.  src: modding community (Buffout 4 PDB, name)
class PathManagerServer {
public:
    // `anonymous_namespace'::PathManagerServer::AttachTask  // src: modding community (Buffout 4 PDB)
    void FUN_1424aab70(BSTSmartPointer<PathingTaskData>& task);
};
}

// A hash table: pathing requests to their tasks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TaskTable {
public:
    struct Entry {
        BSPathingRequest* key;
        BSTSmartPointer<PathingTaskData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0e022c9fd02e0c8f945772d4ffe4a671_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1424a8c40(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0e022c9fd02e0c8f945772d4ffe4a671_: attaches each task whose flags allow it (its type has no name in C++).
struct AttachReadyTasks {
    BSContainer::ForEachResult operator()(BSPathingRequest*& request, BSTSmartPointer<PathingTaskData>& task)
    {
        if (!task->flag68 && !task->flag69 && task->flag6c) {
            server->FUN_1424aab70(task);
        }
        return BSContainer::kContinue;
    }

    PathManagerServer* server;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TaskTable::FUN_1424a8c40<AttachReadyTasks>(AttachReadyTasks& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1424a8c40

// @f4 0x1424a8cf0
namespace f4m_1424a8cf0 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSPathingRequest;

struct PathingTaskData {
    unsigned char pad[0x68];
    unsigned char flag68;
    unsigned char flag69;
};

extern "C" {
extern int64_t DAT_1458cd0b0;
extern int64_t DAT_1458cd0b8;
extern unsigned char DAT_1458cd0c1;
extern int64_t DAT_1458cd0a8;
extern unsigned int DAT_1458cd0c8;
extern unsigned char DAT_142b51850;
extern void FUN_1424a60d0(PathingTaskData* aTask);
extern int64_t FUN_141b158f0(void);
extern void FUN_142936bcc(void* aFunction);
}

struct PathingFunctor {
    BSContainer::ForEachResult operator()(BSPathingRequest* const&, PathingTaskData* const& aValue) const;
};

BSContainer::ForEachResult PathingFunctor::operator()(BSPathingRequest* const&, PathingTaskData* const& aValue) const
{
    PathingTaskData* object = aValue;
    if (object->flag68 != 0 || object->flag69 != 0)
        FUN_1424a60d0(object);

    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0b0 = 0;
        DAT_1458cd0b8 = 0;
        DAT_1458cd0c1 = 0;
        DAT_1458cd0a8 = 0;
        FUN_142936bcc(&DAT_142b51850);
    }

    unsigned int e = DAT_1458cd0b8 != 0 && (FUN_141b158f0() - DAT_1458cd0b0) > DAT_1458cd0b8;
    return *(unsigned char const*)&e ? BSContainer::kStop : BSContainer::kContinue;
}

struct Entry {
    BSPathingRequest* key;
    PathingTaskData* value;
    Entry* next;
};

struct Table {
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    Entry* pTable;
};

// src: PC_PDB_2019 0x1424a8cf0
void FUN_1424a8cf0(Table const* self, PathingFunctor const& aFunctor)
{
    Entry* p = 0;
    Entry* end1 = 0;
    if (self->pTable) {
        end1 = self->pTable + self->uiSize;
        p = self->pTable;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    Entry* end2 = self->pTable ? self->pTable + self->uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->next == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_1424a8cf0

// @f4 0x1424a8e10
namespace f4m_1424a8e10 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

// A request for a path.  src: modding community (Buffout 4 PDB, name)
class BSPathingRequest;

// The work of one pathing task.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x68,
// +0x69 and +0x6d)
class PathingTaskData {
public:
    // PathingTaskData::ProcessPhysicsPathingTask  // src: modding community (Buffout 4 PDB)
    static void FUN_1424a60d0(void* task);

    uint8_t pad00[0x68];
    bool flag68;
    bool flag69;
    uint8_t pad6a[3];
    bool flag6d;
};

namespace BSJobs {
// A list of jobs for the job threads.  src: modding community (Buffout 4 PDB, name)
class JobList {
public:
    // BSJobs::JobList::AddJob  // src: modding community (Buffout 4 PDB)
    void FUN_141b503d0(void (*job)(void*), void* data, const char* name);
};
}

// A hash table: pathing requests to their tasks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TaskTable {
public:
    struct Entry {
        BSPathingRequest* key;
        BSTSmartPointer<PathingTaskData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_86052b62d1e7bb4edac03888b0675c35_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1424a8e10(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_86052b62d1e7bb4edac03888b0675c35_: adds a physics job for each task whose flags ask for one (its type has no name in C++).
struct AddPhysicsJobs {
    BSContainer::ForEachResult operator()(BSPathingRequest*& request, BSTSmartPointer<PathingTaskData>& task)
    {
        if (task->flag68 || task->flag69) {
            task->flag6d = count == 0;
            jobs->FUN_141b503d0(PathingTaskData::FUN_1424a60d0, task, 0);
            ++count;
        }
        return BSContainer::kContinue;
    }

    uint32_t& count;
    BSJobs::JobList*& jobs;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TaskTable::FUN_1424a8e10<AddPhysicsJobs>(AddPhysicsJobs& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1424a8e10

// @f4 0x1424a8ee0
namespace f4m_1424a8ee0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1424a8ee0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1424a8ee0(HashTableHeader_1424a8ee0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1424a8ee0

// @f4 0x1424a8f50
namespace f4m_1424a8f50 {
struct ScatterValue1424a8f50 {
    void* object;
};

void FUN_1424a9e80(ScatterValue1424a8f50& out, const ScatterValue1424a8f50* value);

struct ScatterEntry1424a8f50 {
    uint64_t key;
    ScatterValue1424a8f50 value;
    ScatterEntry1424a8f50* next;
};

struct ScatterTable1424a8f50 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry1424a8f50* sentinel;

    bool GetImpl(ScatterEntry1424a8f50* entries, uint32_t hash, const uint64_t& key, ScatterValue1424a8f50& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable1424a8f50::GetImpl(ScatterEntry1424a8f50* entries, uint32_t hash, const uint64_t& key,
                                    ScatterValue1424a8f50& out)
{
    ScatterEntry1424a8f50* result = 0;
    if (entries) {
        ScatterEntry1424a8f50* e = &entries[hash & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        FUN_1424a9e80(out, &result->value);
    return found;
}
}   // namespace f4m_1424a8f50

// @f4 0x1424a8fc0
namespace f4m_1424a8fc0 {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// releases its stored value, then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

void FUN_1424abb20(void* object);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b0f450(void*, int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct MapEntry_1424a8fc0 {
    void* key;                 // 0x00
    void* value;               // 0x08
    MapEntry_1424a8fc0* next;  // 0x10
};

struct HashMap_1424a8fc0 {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    MapEntry_1424a8fc0* buckets;   // 0x20
};

typedef void (*EntryCallback_1424a8fc0)(MapEntry_1424a8fc0* entry, void** value);

int FUN_1424a8fc0(HashMap_1424a8fc0* map, EntryCallback_1424a8fc0 callback, bool freeBuckets)
{
    MapEntry_1424a8fc0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    FUN_1424abb20(entry->value);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            MapEntry_1424a8fc0* released = map->buckets;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, released, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
    return map->count;
}
}   // namespace f4m_1424a8fc0
