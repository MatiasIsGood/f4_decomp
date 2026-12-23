// src/f4staging/f4blk_140120000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14012a230
namespace f4m_14012a230 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14012a230Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14012a230Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14012a230;
class Unknown14012a230;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14012a230 {
public:
    virtual ~UnknownSink14012a230();
    virtual int ProcessEvent(const UnknownEvent14012a230* event, Unknown14012a230* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14012a230 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14012a230*> sinks;
    BSTArray<UnknownSink14012a230*> pendingRegisters;
    BSTArray<UnknownSink14012a230*> pendingUnregisters;
    int8_t notifying;

    void FUN_14012a230(const UnknownEvent14012a230* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14012a230::FUN_14012a230(const UnknownEvent14012a230* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14012a230

// @f4 0x14012a530
namespace f4m_14012a530 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14012a530Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14012a530Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14012a530;
class Unknown14012a530;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14012a530 {
public:
    virtual ~UnknownSink14012a530();
    virtual int ProcessEvent(const UnknownEvent14012a530* event, Unknown14012a530* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14012a530 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14012a530*> sinks;
    BSTArray<UnknownSink14012a530*> pendingRegisters;
    BSTArray<UnknownSink14012a530*> pendingUnregisters;
    int8_t notifying;

    void FUN_14012a530(const UnknownEvent14012a530* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14012a530::FUN_14012a530(const UnknownEvent14012a530* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14012a530

// @f4 0x14012a8b0
namespace f4m_14012a8b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_14012a8b0(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_14012a8b0

// @f4 0x14012a950
namespace f4m_14012a950 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

class BSFixedString;

namespace BSResource
{
class Stream;

namespace Archive2
{
struct ClearRegistryEvent
{
};
}
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pObject;
};

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class T, class Storage>
struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    static void NoOpFunctor(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue);

    void clear() { this->KillTable(NoOpFunctor, false); }
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;
typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> >,
    8> > RegisteredPluginArchiveMap;

extern RegisteredPluginArchiveMap DAT_1436d5358;              // the registered plugin archives
extern BSNonReentrantSpinLock DAT_1458d30a4;   // RegisteredPluginArchiveLock

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& aEvent, BSTEventSource<Event>* apSource) = 0;
};

namespace
{
class ArchiveClearRegistrationListener : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&,
        BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*);
};

// src: PC_PDB_2019 0x14012a950
BSEventNotifyControl ArchiveClearRegistrationListener::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&,
    BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*)
{
    DAT_1458d30a4.Lock();
    DAT_1436d5358.clear();
    DAT_1458d30a4.Unlock();
    return BSEventNotifyControl_Continue;
}
}
}   // namespace f4m_14012a950

// @f4 0x14012aa10
namespace f4m_14012aa10 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14012aa10 {
    uint8_t unknown0[88];
    int value;
};

// Reads the value through argument 1.
int FUN_14012aa10(Owner_14012aa10* p) { return p->value; }
}   // namespace f4m_14012aa10

// @f4 0x14012aa20
namespace f4m_14012aa20 {
// src: RTTI
class BGSStoryManagerTreeForm {
public:
    virtual int FUN_14012aa20();
};

// Base implementation of the tree-form query: reports zero.
int BGSStoryManagerTreeForm::FUN_14012aa20() { return 0; }
}   // namespace f4m_14012aa20

// @f4 0x14012aa30
namespace f4m_14012aa30 {
class BGSStoryManagerNodeBase {
public:
    const void* FUN_14012aa30() const;
};

const void* BGSStoryManagerNodeBase::FUN_14012aa30() const
{
    return reinterpret_cast<const unsigned char*>(this) + 0x40;
}
}   // namespace f4m_14012aa30

// @f4 0x14012aa40
namespace f4m_14012aa40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14012ab20(void*);

void FUN_14012aa40(Object* apArg1)
{
    FUN_14012ab20(&apArg1->m8);
}
}   // namespace f4m_14012aa40

// @f4 0x14012aa50
namespace f4m_14012aa50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14012aba0(void*);

void FUN_14012aa50(Object* apArg1)
{
    FUN_14012aba0(&apArg1->m8);
}
}   // namespace f4m_14012aa50

// @f4 0x14012aa60
namespace f4m_14012aa60 {
struct BSTScatterTableEntry12aa60 {
    unsigned int key;
    bool value;
    BSTScatterTableEntry12aa60* next;
};

struct BSTScatterTableKernel12aa60 {
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry12aa60* pTerminator;

    bool QContainsKey(BSTScatterTableEntry12aa60 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x14012aa60
bool BSTScatterTableKernel12aa60::QContainsKey(BSTScatterTableEntry12aa60 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry12aa60 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry12aa60 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_14012aa60

// @f4 0x14012aab0
namespace f4m_14012aab0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14012aab0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14012aab0(HashTableHeader_14012aab0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_14012aab0

// @f4 0x14012ab20
namespace f4m_14012ab20 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_14012ab20 { uint32_t key; Entry_14012ab20* next; };

struct Table_14012ab20 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14012ab20* sentinel;
    uint8_t pad18[0x8];
    Entry_14012ab20* entries;

    __forceinline Entry_14012ab20* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_14012ab20* result = 0;
        if (entries) {
            Entry_14012ab20* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_14012ab20(Table_14012ab20* table, const uint32_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14012ab20

// @f4 0x14012aba0
namespace f4m_14012aba0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_14012aba0
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_14012aba0* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_14012aba0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14012aba0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14012aba0* m_entries;     // 20

	bool FUN_14012aba0(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_14012aba0::FUN_14012aba0(const unsigned __int64& a_key) const
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	ScatterEntry_14012aba0* found = 0;
	if (m_entries)
	{
		ScatterEntry_14012aba0* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_14012aba0

// @f4 0x14012ad40
namespace f4m_14012ad40 {
struct LS { volatile long v; };
extern LS DAT_1458d31f0;
extern "C" {
    extern int DAT_1458d3280;
    extern char DAT_1458d3200;
    extern char DAT_142b56dc0;
    void FUN_1401b8850(void*);
    void FUN_142936bcc(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* FUN_14012ad40();
};

void* Factory::FUN_14012ad40()
{
    long state = DAT_1458d31f0.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_1458d31f0.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_1458d31f0.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_1458d3280;
    void* obj = &DAT_1458d3200;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_1458d3280 = flags;
        FUN_1401b8850(obj);
        FUN_142936bcc(&DAT_142b56dc0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1458d31f0.v = 2;
    }
    return obj;
}
}   // namespace f4m_14012ad40

// @f4 0x14012adf0
namespace f4m_14012adf0 {
// The navmesh obstacle cover manager singleton; only its address and constructor matter here.
// src: PDB 1.10.155 NavMeshObstacleCoverManager
struct NavMeshObstacleCoverManager {
    unsigned char storage[0x10];
};

extern "C" {
    // src: PDB 1.10.155 NavMeshObstacleCoverManager::NavMeshObstacleCoverManager
    void __fastcall FUN_1402868e0(NavMeshObstacleCoverManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl FUN_142936bcc(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl FUN_142b56dd0();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long DAT_1458d3284;                 // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int DAT_1458d32e0;                           // local static guard
extern "C" NavMeshObstacleCoverManager DAT_1458d3290;    // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<NavMeshObstacleCoverManager>::QInstance
extern "C" NavMeshObstacleCoverManager* FUN_14012adf0()
{
    long state = DAT_1458d3284;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_1458d3284, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = DAT_1458d3284;
            } while (state == 1);
        }
    }

    int guard = DAT_1458d32e0;
    if ((guard & 1) == 0)
    {
        DAT_1458d32e0 = guard | 1;
        FUN_1402868e0(&DAT_1458d3290);
        FUN_142936bcc(FUN_142b56dd0);
    }

    NavMeshObstacleCoverManager* instance = &DAT_1458d3290;
    if (state == 0)
    {
        _mm_mfence();
        DAT_1458d3284 = 2;
    }
    return instance;
}
}   // namespace f4m_14012adf0
