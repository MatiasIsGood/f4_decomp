// src/f4staging/f4blk_142700000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14270a000
namespace f4m_14270a000 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14270a000(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14270a000

// @f4 0x14270a050
namespace f4m_14270a050 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14270a050(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14270a050

// @f4 0x14270a0a0
namespace f4m_14270a0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14270a0a0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14270a0a0

// @f4 0x14270a120
namespace f4m_14270a120 {
struct DispatchObject14270a120 { const void* dispatch; };
extern const char DAT_14307b6f0[];

DispatchObject14270a120* FUN_14270a120(DispatchObject14270a120* self)
{
    self->dispatch = DAT_14307b6f0;
    return self;
}
}   // namespace f4m_14270a120

// @f4 0x14270a140
namespace f4m_14270a140 {
extern char DAT_14307b6f0;

void FUN_14270a140(void *object) {
  *reinterpret_cast<char **>(object) = &DAT_14307b6f0;
}
}   // namespace f4m_14270a140

// @f4 0x14270a160
namespace f4m_14270a160 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);

    const char* data;
};

// The end mark of a hash map's chains.  src: reasoned (.data)
extern uint32_t DAT_1438bd980;

// A hash map with open chains in one block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(&DAT_1438bd980), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

namespace BSScript {
// A script log line.  src: modding community (Buffout 4 PDB, name)
struct LogEvent;

// Writes script errors to a log and tells listeners about them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ErrorLogger : public BSTEventSource<LogEvent> {
public:
    ErrorLogger(const char* logName);
    virtual ~ErrorLogger();

    BSFixedString logName;
    BSReadWriteLock dataLock;
    BSTHashMap errorCounts;
};

// src: modding community (Buffout 4 PDB)
ErrorLogger::ErrorLogger(const char* logName) : logName(logName)
{
}
}
}   // namespace f4m_14270a160

// @f4 0x14270a220
namespace f4m_14270a220 {
uint64_t FUN_14270c220(uint64_t);
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_14270c150(uint64_t);

extern unsigned char DAT_14307b708[];

uint64_t FUN_14270a220(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x78) - 0x78) = reinterpret_cast<uintptr_t>(DAT_14307b708);
    FUN_14270c220((arg1 + 0x78));
    FUN_141b41e60(arg1 + 0x60);
    return FUN_14270c150(arg1 + 0x8);
}
}   // namespace f4m_14270a220

// @f4 0x14270a260
namespace f4m_14270a260 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& out, uint32_t data, uint32_t seed) throw();
}

struct PerThreadErrorCounts
{
    uint32_t fatalCount;
    volatile uint32_t m4;
    volatile uint32_t m8;
};

struct Entry
{
    uint32_t key;
    PerThreadErrorCounts value;
    Entry* next;
};

struct AutoLock
{
    explicit AutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~AutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }
    BSSpinLock* lock;
};

struct HashTable
{
    char pad00[0x0c];
    uint32_t capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    bool Find(uint32_t key, PerThreadErrorCounts& out) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry* tbl = entries;
        Entry* found = 0;
        if (tbl)
        {
            Entry* e = tbl + (uint64_t)((capacity - 1) & hash);
            if (e && e->next)
            {
                do
                {
                    if (e->key == key)
                        break;
                    e = e->next;
                    if (e && e == sentinel)
                        e = 0;
                } while (e);
                found = e;
            }
        }
        if (found)
        {
            out = found->value;
            return true;
        }
        return false;
    }
};

struct ErrorLogger
{
    char pad00[0x68];
    BSSpinLock DataLock;
    HashTable ThreadErrors;

    unsigned int FUN_14270a260() const;
};

unsigned int ErrorLogger::FUN_14270a260() const
{
    AutoLock lock((BSSpinLock*)&DataLock);
    PerThreadErrorCounts errorCounts;
    errorCounts.fatalCount = 0;
    uint32_t threadId = GetCurrentThreadId();
    ThreadErrors.Find(threadId, errorCounts);
    return errorCounts.fatalCount;
}
}   // namespace f4m_14270a260

// @f4 0x14270a340
namespace f4m_14270a340 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_14270a340
{
    explicit BSAutoLock_14270a340(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_14270a340() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct ThreadData_14270a340
{
    ThreadData_14270a340() throw() : first(0), second(0), third(0) {}

    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Entry_14270a340
{
    uint32_t key;                       // 0x00: thread id
    ThreadData_14270a340 value;         // 0x04
    Entry_14270a340* next;              // 0x10: null when the slot is empty
};

// Finds the entry for the key in the hashed bucket chain, or null.
static Entry_14270a340* Find_14270a340(Entry_14270a340* entries, uint32_t capacity, Entry_14270a340* sentinel,
                                       uint32_t hash, uint32_t key)
{
    Entry_14270a340* result = 0;
    if (entries)
    {
        Entry_14270a340* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}

struct Owner_14270a340
{
    uint32_t FUN_14270a340();

    char pad00[0x68];
    BSSpinLock lock;                    // 0x68
    char pad70[0xc];
    uint32_t capacity;                  // 0x7c
    char pad80[8];
    Entry_14270a340* sentinel;          // 0x88
    char pad90[8];
    Entry_14270a340* entries;           // 0x98
};

// Under the lock, looks up the current thread's data and returns its second field (0 when absent).
uint32_t Owner_14270a340::FUN_14270a340()
{
    BSAutoLock_14270a340 guard(&lock);
    ThreadData_14270a340 data;
    uint32_t threadId = GetCurrentThreadId();
    uint32_t hash;
    FUN_141b107a0(&hash, threadId, 0);
    Entry_14270a340* found = Find_14270a340(entries, capacity, sentinel, hash, threadId);
    if (found)
        data = found->value;
    return data.second;
}
}   // namespace f4m_14270a340

// @f4 0x14270a510
namespace f4m_14270a510 {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiFatalCount;
            uint32_t uiErrorCount;
            uint32_t uiWarningCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalFatalCount() const;

        struct FatalCountFunctor
        {
            unsigned int uiFatalCount;
            FatalCountFunctor() : uiFatalCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiFatalCount += arEntry.value.uiFatalCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a510
    unsigned int ErrorLogger::GetGlobalFatalCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        FatalCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiFatalCount;
    }
}
}   // namespace f4m_14270a510

// @f4 0x14270a5e0
namespace f4m_14270a5e0 {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiWarningCount;
            uint32_t uiErrorCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalErrorCount() const;

        struct ErrorCountFunctor
        {
            unsigned int uiErrorCount;
            ErrorCountFunctor() : uiErrorCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiErrorCount += arEntry.value.uiErrorCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a5e0
    unsigned int ErrorLogger::GetGlobalErrorCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        ErrorCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiErrorCount;
    }
}
}   // namespace f4m_14270a5e0

// @f4 0x14270a6b0
namespace f4m_14270a6b0 {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiFatalCount;
            uint32_t uiErrorCount;
            uint32_t uiWarningCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalWarningCount() const;

        struct WarningCountFunctor
        {
            unsigned int uiWarningCount;
            WarningCountFunctor() : uiWarningCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiWarningCount += arEntry.value.uiWarningCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a6b0
    unsigned int ErrorLogger::GetGlobalWarningCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        WarningCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiWarningCount;
    }
}
}   // namespace f4m_14270a6b0

// @f4 0x14270ab20
namespace f4m_14270ab20 {
struct CachedString {
    const char* data;
};

// Values the error text is built from when the message is first read.
struct ErrorCapture {
    const void* object;
    const void* name;
    uint32_t severity;
};

// Stack copy of a cached error message: vtable, the captured values, the cached text.
struct CachedErrorMessage {
    const void* const* vtable;
    const ErrorCapture* capture;
    CachedString message;
};

extern const void* DAT_14307b798[];

void FUN_141b41ca0(CachedString* text);
void FUN_141b41e60(CachedString* text);

struct ErrorLogger {
    void FUN_14270a8f0(CachedErrorMessage* message, uint32_t severity);
    void FUN_14270ab20(const void* name, const void* object, uint32_t severity);
};

// Builds a cached error message for the object and logs it with the given severity.
void ErrorLogger::FUN_14270ab20(const void* name, const void* object, uint32_t severity) {
    ErrorCapture capture = {object, name, severity};
    CachedErrorMessage message;
    message.vtable = DAT_14307b798;
    message.capture = &capture;
    FUN_141b41ca0(&message.message);
    FUN_14270a8f0(&message, severity);
    FUN_141b41e60(&message.message);
}
}   // namespace f4m_14270ab20

// @f4 0x14270ab90
namespace f4m_14270ab90 {
// src: PC_PDB_2019 0x14270ab90

extern "C" char DAT_14307b7b0[];

class BSFixedString {
public:
    void* m_data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

namespace BSScript {
    class ICachedErrorMessage;

    class ErrorLogger {
    public:
        enum Severity : unsigned int {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

    private:
        void PostCachedError(ICachedErrorMessage const& aErrorFunctor, Severity aSeverity) throw();

        void PostCachedError(
            ICachedErrorMessage const& aErrorFunctor,
            char const* aFilename,
            unsigned int aLineNumber,
            Severity aSeverity) throw();
    };
}

struct LambdaClosure {
    char const* aFilename;
    unsigned int aLineNumber;
    BSScript::ICachedErrorMessage const* aErrorFunctor;
    BSScript::ErrorLogger::Severity aSeverity;

    LambdaClosure(
        char const* fn,
        unsigned int ln,
        BSScript::ICachedErrorMessage const& ef,
        BSScript::ErrorLogger::Severity sev) :
        aFilename(fn),
        aLineNumber(ln),
        aErrorFunctor(&ef),
        aSeverity(sev)
    {}
};

struct CachedErrorMessageWrapper {
    void const* vtable;
    LambdaClosure const* m_functor;
    BSFixedString m_msg;

    CachedErrorMessageWrapper(LambdaClosure const& c) :
        vtable(DAT_14307b7b0),
        m_functor(&c),
        m_msg()
    {}
};

// src: PC_PDB_2019 0x14270ab90
void BSScript::ErrorLogger::PostCachedError(
    ICachedErrorMessage const& aErrorFunctor,
    char const* aFilename,
    unsigned int aLineNumber,
    Severity aSeverity) throw()
{
    LambdaClosure closure(aFilename, aLineNumber, aErrorFunctor, aSeverity);
    CachedErrorMessageWrapper wrapper(closure);
    PostCachedError(*(BSScript::ICachedErrorMessage const*)&wrapper, aSeverity);
}
}   // namespace f4m_14270ab90
