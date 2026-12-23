// src/f4staging/f4blk_141330000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include "BSFixedString.h"

// @f4 0x1413370d0
namespace f4m_1413370d0 {
extern unsigned DAT_1467347b4;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;  // thread-local load marker

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

extern void FUN_14133c7c0(void* apObject, const void* pEmptyString, void* pMenuOpenCloseEvents);
extern void FUN_141b41d40(void* dst, const void* src);
extern __int64 FUN_142936bcc(void (*destructor)(void*));
extern void FUN_142b57d10(void* p);

extern unsigned DAT_1458d4178;
extern unsigned char DAT_1458d4170[];
extern const unsigned char DAT_142c4bb83[];

// src: PDB 1.10.155
struct MenuEventHandler
{
    char pad0[0x28];
    BSSpinLock MenuOpenCloseLock;    // 0x28
    void* MenuOpenCloseEvents;       // 0x30
};

// src: PDB 1.10.155
struct BSTSmartPointer
{
    void* pPtr;
};

// Saves the thread-local load marker on entry.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
};

// Holds the spin lock pointer.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MenuEventHandler* apHandler) : lock(&apHandler->MenuOpenCloseLock) {}
};

// GameScript::MenuEventHandler::UnregisterForAllMenuOpenCloseEvents  // src: PDB 1.10.155
void FUN_1413370d0(MenuEventHandler* apHandler, BSTSmartPointer* apObject)
{
    if (apObject->pPtr != nullptr)
    {
        GuardHolder guard;
        LockHolder holder(apHandler);

        FUN_1400244d0(holder.lock, nullptr);

        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1u;
            FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }

        FUN_14133c7c0(apObject, DAT_1458d4170, &apHandler->MenuOpenCloseEvents);

        if (holder.lock != nullptr)
        {
            holder.lock->Unlock();
        }

        DAT_146a8c9c0 = guard.saved;
    }
}
}   // namespace f4m_1413370d0

// @f4 0x141337270
namespace f4m_141337270 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    int Find(const T& item) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (static_cast<T*>(data)[i] == item)
                index = i;
        }
        return index;
    }
};

void FUN_14133e9e0(BSTArray<void*>* array, uint32_t index, uint32_t count) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedThreadContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct ListenerRegistry {
    char pad[0x60];
    BSSpinLock lock;
    BSTArray<void*> listeners;
};

// src: reasoned name (removes an entry from a lock-guarded pointer array)
void RemoveRegisteredListener(ListenerRegistry* registry, void** item)
{
    if (*item) {
        ScopedThreadContext context(0x12);
        BSAutoLock guard(&registry->lock);
        int index = registry->listeners.Find(*item);
        if (index != -1)
            FUN_14133e9e0(&registry->listeners, index, 1);
    }
}
}   // namespace f4m_141337270

// @f4 0x141337360
namespace f4m_141337360 {
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, int unk) throw();
void FUN_14133a210(void* a, void* c, void* const& b) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct A {
    uint8_t pad0[0x80];
    BSSpinLock lock;
};

struct B {
    void* ptr;
};

void FUN_141337360(A* a, B* b, void* c)
{
    if (b->ptr != 0)
    {
        ContextGuard guard(0x12);
        AutoLock lock(&a->lock);
        FUN_14133a210((uint8_t*)a + 0x88, c, b);
    }
}
}   // namespace f4m_141337360

// @f4 0x1413374e0
namespace f4m_1413374e0 {
// src: PC_PDB_2019 0x1413374e0
// GameScript::MenuEventHandler::UnregisterForAllTutorialEvents (Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp):
// drops every tutorial-event registration of a script object, under the tutorial lock and the script memory context.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString();

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

class MenuOpenCloseEvent;
class LooksMenuEvent;
class TutorialEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSingletonSDM : public BSTSDMTraits<T>, public Buffer<T>
{
};

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList;
    }

    // BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList>> (scatter table).
    struct EventRegistrationMap
    {
        uint64_t uiHashPad;
        uint32_t uiPad08;
        uint32_t uiCapacity;
        uint32_t uiFree;
        uint32_t uiGood;
        void* pSentinel;
        uint64_t uiAllocatorPad;
        void* pEntries;
    };

    class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>,
                             public BSTEventSink<LooksMenuEvent>,
                             public BSTEventSink<TutorialEvent>,
                             public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        BSSpinLock MenuOpenCloseLock;
        EventRegistrationMap MenuOpenCloseEvents;
        BSSpinLock LooksMenuEventLock;
        BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;
        BSSpinLock TutorialEventLock;
        EventRegistrationMap TutorialEvents;
    };
}

// The function-local `static BSFixedString empty("")` of UnregisterForAllTutorialEvents, its init guard and its
// atexit destructor thunk (spelled out so they bind to the game's data).
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();

// GameScript::`anonymous namespace'::UnregisterForAllEvents<GameScript::Internal::EventRegistrationObjectList>
void FUN_14133c7c0(const BSTSmartPointer<BSScript::Object>& apObject, const BSFixedString& aEventName,
                   GameScript::EventRegistrationMap& arEvents) throw();

void GameScript::MenuEventHandler::UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object>& apObject) throw()
{
    if (apObject)
    {
        MemoryContextScope context(0x12);
        BSAutoLock<BSSpinLock> locker(TutorialEventLock);
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        FUN_14133c7c0(apObject, DAT_1458d4170, TutorialEvents);
    }
}
}   // namespace f4m_1413374e0

// @f4 0x1413375d0
namespace f4m_1413375d0 {
extern void* DAT_1458d0898;

uint8_t FUN_142043e20(void*);

bool FUN_1413375d0()
{
    if (DAT_1458d0898 != 0) {
        if (FUN_142043e20(DAT_1458d0898) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413375d0

// @f4 0x1413377a0
namespace f4m_1413377a0 {
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, int unk) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t expected = lock->lockCount;
            uint32_t desired = expected - 1;
            if (desired == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, desired, expected);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct TutorialEvent {
    uint64_t unk0;
    void* msg;
};

struct DispatchFunctor {
    void* handler;
    const TutorialEvent* arEvent;
    void** passocMessage;
};

void FUN_14133b750(void* listeners, const TutorialEvent& arEvent, DispatchFunctor& dispatchFunctor) throw();

uint32_t FUN_1413377a0(uint8_t* self, const TutorialEvent& arEvent, void* __formal)
{
    ContextGuard guard(0x12);
    void* passocMessage = arEvent.msg;
    DispatchFunctor dispatchFunctor;
    dispatchFunctor.handler = self - 0x10;
    dispatchFunctor.arEvent = &arEvent;
    dispatchFunctor.passocMessage = &passocMessage;
    AutoLock lock((BSSpinLock*)(self + 0x70));
    FUN_14133b750(self + 0x78, arEvent, dispatchFunctor);
    return 0;
}
}   // namespace f4m_1413377a0

// @f4 0x141337ae0
namespace f4m_141337ae0 {
struct TableEntry_141337ae0;

// A hash table keyed by 64-bit values.
struct Table_141337ae0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_141337ae0* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_141337ae0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_141337ae0 table;           // 0x10
};

// Hashes a 64-bit key.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool FUN_1412f4d80(Table_141337ae0* table, TableEntry_141337ae0* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool FUN_141337ae0(TableOwner_141337ae0* owner, const uint64_t* key)
{
    Table_141337ae0* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_1412f4d80(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_141337ae0

// @f4 0x141337b30
namespace f4m_141337b30 {
class BSFixedString;
namespace BSScript {
class IVirtualMachine;
class Object;
}

class BSIntrusiveRefCounted {
    uint32_t refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultHashPolicy;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
    T* ptr;
};

// src: reasoned names for the hash table's slot metadata and storage.
template <class T, class HashPolicy>
struct BSTSet {
    struct Entry {
        T value;
        Entry* next;
    };

    class const_iterator {
    public:
        const_iterator(const BSTSet& table, bool atEnd)
            : current(nullptr), limit(nullptr)
        {
            const Entry* entries = table.allocator.entries;
            if (entries) {
                limit = entries + table.capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = entries;
                    while (CanSkipEntry())
                        ++current;
                }
            }
        }

        const T& operator*() const { return current->value; }
        bool operator!=(const const_iterator& rhs) const { return current != rhs.current; }

        const_iterator& operator++()
        {
            do {
                ++current;
            } while (CanSkipEntry());
            return *this;
        }

    private:
        bool CanSkipEntry() const { return current < limit ? current->next == nullptr : false; }

        const Entry* current;
        const Entry* limit;
    };

    const_iterator begin() const { return const_iterator(*this, false); }
    const_iterator end() const { return const_iterator(*this, true); }

    uint64_t hashState;
    uint32_t tableSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;

    struct {
        uint64_t allocatorState;
        Entry* entries;
    } allocator;
};

namespace GameScript {
namespace Internal {

class EventRegistrationObjectList : public BSIntrusiveRefCounted {
public:
    void HandleEvent(BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening);

private:
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
           BSTScatterTableDefaultHashPolicy> RegistrationSet;
};

}
}

namespace {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> RegisteredObject;
typedef BSTSet<RegisteredObject, BSTScatterTableDefaultHashPolicy> RegistrationTable;

// src: reasoned names for the event dispatch captures and visitation results.
struct MenuEventDispatch {
    BSScript::IVirtualMachine& vm;
    const BSFixedString& menuName;
    bool& opening;
};

enum VisitResult { Stop, Continue };
const uint32_t MenuEventMemoryContext = 18;

// src: reasoned name for the scoped thread allocation context override.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

}

extern "C" VisitResult FUN_141337fb0(const MenuEventDispatch* dispatch, const RegisteredObject& object);

// src: PC_PDB_2019 0x141337b30
void GameScript::Internal::EventRegistrationObjectList::HandleEvent(
    BSScript::IVirtualMachine& aVM, const BSFixedString& arMenuName, bool abOpening)
{
    ScopedMemoryContext memoryContext(MenuEventMemoryContext);
    const MenuEventDispatch dispatch = {aVM, arMenuName, abOpening};

    RegistrationTable::const_iterator current = RegistrationSet.begin();
    const RegistrationTable::const_iterator end = RegistrationSet.end();
    VisitResult result = Continue;
    for (; current != end && result == Continue; ++current)
        result = FUN_141337fb0(&dispatch, *current);
}
}   // namespace f4m_141337b30

// @f4 0x141337da0
namespace f4m_141337da0 {
// src: reasoned (buffered write cursor used by BSStorage)
struct BSStorageBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor; // 0x10
};

// src: reasoned (BSStorage stream with optional write buffer and virtual Write at slot 5)
class BSStorageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Write(uint32_t numBytes, const void* data); // slot 5

    uint64_t unk08;
    BSStorageBuffer* buffer; // 0x10
    bool useBuffer;          // 0x18
};

int32_t FUN_140466520(BSStorageStream* stream, uint32_t numBytes);

// Writes a 32-bit value to the stream, using the direct buffer when enabled.
inline int32_t WriteUInt32(BSStorageStream* stream, const uint32_t& value)
{
    int32_t error;
    if (stream->useBuffer && stream->buffer)
    {
        error = FUN_140466520(stream, 4);
        if (error == 0)
        {
            BSStorageBuffer* buf = stream->buffer;
            memcpy(buf->cursor, &value, 4);
            buf->cursor += 4;
        }
    }
    else
    {
        error = stream->Write(4, &value);
    }
    return error;
}

// src: reasoned (serialization context passed to the entry writer)
struct ScriptEventSaveContext
{
    BSStorageStream* stream;
    void* owner;
};

// src: reasoned (counted entry range stored at +0x10)
struct ScriptEventEntryList
{
    uint32_t unk00;
    uint32_t end;   // 0x04
    uint32_t begin; // 0x08
};

void FUN_14133b160(ScriptEventEntryList* list, ScriptEventSaveContext** context);

// src: reasoned (GameScript event list owner that serializes its entry count and items)
struct ScriptEventListOwner
{
    bool SaveEventList(void* owner, void*, BSStorageStream* stream); // src: reasoned

    uint64_t unk00;
    uint64_t unk08;
    ScriptEventEntryList list; // 0x10
};

// src: reasoned (writes the entry count to the stream and serializes each entry on success)
bool ScriptEventListOwner::SaveEventList(void* owner, void*, BSStorageStream* stream)
{
    ScriptEventSaveContext context;
    context.stream = stream;
    context.owner = owner;
    ScriptEventEntryList* entries = &list;
    uint32_t count = entries->end - entries->begin;
    bool ok = WriteUInt32(stream, count) == 0;
    if (ok)
    {
        ScriptEventSaveContext* contextPtr = &context;
        FUN_14133b160(entries, &contextPtr);
    }
    return ok;
}
}   // namespace f4m_141337da0

// @f4 0x141337e50
namespace f4m_141337e50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141337e50
{
    explicit ScopedMemoryContext_141337e50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141337e50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Args_141337e50
{
    void* second;
    void* first;
};

struct Owner_141337e50
{
    uint8_t pad00[8];
    uint8_t sub[1];             // 0x08

    void FUN_141337e50(void* a, void* unused, void* b, void* c);
};

void FUN_14133bea0(void* sub, Args_141337e50* args, void* b, void* c) throw();

void Owner_141337e50::FUN_141337e50(void* a, void* unused, void* b, void* c)
{
    ScopedMemoryContext_141337e50 context(0x12);
    Args_141337e50 args;
    args.second = b;
    args.first = a;
    FUN_14133bea0(sub, &args, b, c);
}
}   // namespace f4m_141337e50

// @f4 0x141337ec0
namespace f4m_141337ec0 {
struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


template <class Key, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<Key, HashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    class Object;
    class ErrorLogger;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            // The DumpEventInformationToLog lambda's captures; its call operator is out of line (a lambda type cannot be named here).
            struct DumpObjectFunctor
            {
                BSContainer::ForEachResult FUN_141338750(const BSTSmartPointer<BSScript::Object>& arspObject) const;
                BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& arspObject) const { return FUN_141338750(arspObject); }
                const char* pLinePrefix;
                const char* pEventMessage;
                const char* pEventData;
                unsigned __int64 uiObject;
                const BSFixedString& rScriptName;
                BSScript::ErrorLogger& rLogger;
            };

            void DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData, unsigned __int64 aObject,
                                           const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

            BSTSet<BSTSmartPointer<BSScript::Object>, BSTScatterTableDefaultHashPolicy> RegistrationSet;
        };

        // src: PC_PDB_2019 0x141337ec0
        void EventRegistrationObjectList::DumpEventInformationToLog(const char* apLinePrefix, const char* apEventMessage, const char* apEventData,
                                                                    unsigned __int64 aObject, const BSFixedString& aScriptName,
                                                                    BSScript::ErrorLogger& arLogger) const
        {
            DumpObjectFunctor kFunctor = {apLinePrefix, apEventMessage, apEventData, aObject, aScriptName, arLogger};
            RegistrationSet.ForEach(kFunctor);
        }
    }
}
}   // namespace f4m_141337ec0
