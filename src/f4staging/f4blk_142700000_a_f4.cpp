// src/f4staging/f4blk_142700000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <windows.h>
#include <new>

// @f4 0x14270a430
namespace f4m_14270a430 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019
namespace BSCRC32 {
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

// The per-thread value kept in the table; its fields are not identified yet.
struct Unknown14270a430Value {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Unknown14270a430Entry {
    uint32_t key;
    Unknown14270a430Value value;
    Unknown14270a430Entry* next;
};

// A hash table keyed by thread id.
class Unknown14270a430Table {
public:
    Unknown14270a430Entry* Find(uint32_t key, uint32_t hash) const
    {
        if (!entries) {
            return 0;
        }
        Unknown14270a430Entry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        Unknown14270a430Entry* found = 0;
        do {
            if (entry->key == key) {
                found = entry;
            } else {
                entry = entry->next;
            }
        } while (!found && entry && entry != sentinel);
        return found;
    }

    bool GetAt(uint32_t key, Unknown14270a430Value& value) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Unknown14270a430Entry* entry = Find(key, hash);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown14270a430Entry* sentinel;
    uint64_t unk20;
    Unknown14270a430Entry* entries;
};

// Holds a spin lock for the scope.
class ScopedLock_14270a430 {
public:
    explicit ScopedLock_14270a430(BSSpinLock* lock) : lock(lock) { lock->Lock(); }
    ~ScopedLock_14270a430()
    {
        if (lock) {
            lock->Unlock();
        }
    }

private:
    BSSpinLock* lock;
};

class Unknown14270a430 {
public:
    uint32_t FUN_14270a430();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSSpinLock lock;                // 68
    Unknown14270a430Table table;    // 70
};

// Returns the third field of the calling thread's entry, or 0 if it has none.
uint32_t Unknown14270a430::FUN_14270a430()
{
    ScopedLock_14270a430 guard(&lock);
    Unknown14270a430Value value;
    value.unk08 = 0;
    table.GetAt(GetCurrentThreadId(), value);
    return value.unk08;
}
}   // namespace f4m_14270a430

// @f4 0x14270a780
namespace f4m_14270a780 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template<class E> class BSTEventSink;
template<class E> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<E>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

template<class K, class V> struct BSTScatterTableDefaultKVStorage {
    K key;
    V value;
};
template<class K, class V, template<class,class> class Storage>
struct BSTScatterTableEntry : Storage<K,V> {
    BSTScatterTableEntry* pNext;
};
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class Entry> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class,class> class Storage, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K,V,Storage> Entry;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
};

template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
    static void NoOpFunctor(const typename Traits::Key&, const typename Traits::Value&);
    // Field names are guesses from how the table code uses them.
    unsigned uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
public:
    typename Traits::Entry* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace BSScript {
struct LogEvent;
class ErrorLogger : public BSTEventSource<LogEvent> {
public:
    virtual ~ErrorLogger();
    virtual void UnknownVirtual08() = 0;
    virtual void UnknownVirtual10();    // real name unknown; the game's copy is an empty function
    void Reset();

private:
    struct PerThreadErrorCounts {
        // Names inferred from the thread-count accessors.
        unsigned uiFatalCount, uiErrorCount, uiWarningCount;
    };
    const BSFixedString sLogName;
    BSSpinLock DataLock;
    BSTHashMap<unsigned,PerThreadErrorCounts,BSTDefaultScatterTable> ThreadErrors;
};

} // namespace BSScript

// src: PC_PDB_2019 0x14270a780
void BSScript::ErrorLogger::Reset()
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTHashMap<unsigned,PerThreadErrorCounts,BSTDefaultScatterTable>& table = ThreadErrors;
    auto* entry = table.pTable;
    if (entry) {
        for (unsigned remaining = table.uiSize; remaining--; ++entry) {
            if (entry->pNext) {
                table.NoOpFunctor(entry->key, entry->value);
                entry->pNext = 0;
            }
        }
        void* memory = table.pTable;
        MemoryManager::GetSingleton().Deallocate(memory, false);
        table.uiSize = 0;
        table.pTable = 0;
    } else {
        table.uiSize = 0;
    }
    table.uiFree = table.uiLastFree = 0;
    UnknownVirtual10();
}
}   // namespace f4m_14270a780

// @f4 0x14270a8f0
namespace f4m_14270a8f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* pData;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};


// @f4-second-body 0x14270bc10
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }
        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);
        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
struct BSTDefaultScatterTable {};

template <class E>
class BSTEventSource {
public:
    void Notify(const E& arEvent);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

namespace BSScript {
class ICachedErrorMessage {
public:
    virtual ~ICachedErrorMessage();
};

struct LogEvent;

class ErrorLogger : public BSTEventSource<LogEvent> {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2, kFatal = 3 };

    struct PerThreadErrorCounts {
        PerThreadErrorCounts() : uiFatalCount(0), uiErrorCount(0), uiWarningCount(0) {}
        unsigned int uiFatalCount;
        unsigned int uiErrorCount;
        unsigned int uiWarningCount;
    };

    virtual ~ErrorLogger();
    virtual void PostErrorImpl(const ICachedErrorMessage& aErrorFunctor, Severity aeSeverity) = 0;

private:
    void PostCachedError(const ICachedErrorMessage& aErrorFunctor, Severity aeSeverity);

public:
    const BSFixedString sLogName;
    BSSpinLock DataLock;
    BSTHashMap<unsigned int, PerThreadErrorCounts, BSTDefaultScatterTable> ThreadErrors;
};

struct LogEvent {
    LogEvent(const ICachedErrorMessage& a, ErrorLogger::Severity e, const BSFixedString& s)
        : pError(&a), eSeverity(e), sLogName(s) {}
    const ICachedErrorMessage* pError;
    ErrorLogger::Severity eSeverity;
    BSFixedString sLogName;
};

// src: PC_PDB_2019 0x14270a8f0
void ErrorLogger::PostCachedError(const ICachedErrorMessage& aErrorFunctor, Severity aeSeverity)
{
    AutoMemContext kContext(0x12);
    if (aeSeverity >= kWarning && aeSeverity <= kFatal) {
        BSAutoLock<BSSpinLock> kLock(DataLock);
        PerThreadErrorCounts errorCounts;
        unsigned int threadID = GetCurrentThreadId();
        ThreadErrors.GetAt(threadID, errorCounts);
        switch (aeSeverity) {
        case kWarning:
            ++errorCounts.uiWarningCount;
            break;
        case kError:
            ++errorCounts.uiErrorCount;
            break;
        case kFatal:
            ++errorCounts.uiFatalCount;
            break;
        }
        ThreadErrors.SetAt(threadID, errorCounts);
    }
    PostErrorImpl(aErrorFunctor, aeSeverity);
    Notify(LogEvent(aErrorFunctor, aeSeverity, sLogName));
}
}
}   // namespace f4m_14270a8f0

// @f4 0x14270ac20
namespace f4m_14270ac20 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
  __forceinline void append(const T &line) {
    if (!tail || write == tail->entries + N) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(this->Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *tailLink = page;
        tailLink = &page->next;
        tail = page;
      } else
        tail = 0;
      write = reinterpret_cast<T *>(tail);
      read = read ? read : write;
    }
    ++count;
    T *slot = write++;
    if (slot)
      new (slot) T(line);
  }
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StackTrace;

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const BSFixedString DAT_14671e728;
extern const BSFixedString DAT_14671e730;
extern const BSFixedString DAT_14671e738;
extern const BSFixedString DAT_14671e740;
extern const BSFixedString DAT_14671e748;
extern const BSFixedString DAT_14671e750;
extern size_t DAT_1438bd960;
extern size_t DAT_1438bd968;
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern void FUN_142704120(void *self, void *arkStackTrace);

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace BSScript {
class Stack;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal, kCritical };
}

// src: PC_PDB_2019 0x14270ac20
void FormatError(Stack *apStack, const char *asText,
                 ErrorLogger::Severity aeSeverity, char *apOut,
                 unsigned auiStringSize) {
  if (!apOut)
    return;
  MemoryContext context;
  BSFixedString sseverity;
  switch (aeSeverity) {
  case ErrorLogger::kInfo:
    sseverity = DAT_14671e730;
    break;
  case ErrorLogger::kWarning:
    sseverity = DAT_14671e740;
    break;
  case ErrorLogger::kError:
    sseverity = DAT_14671e738;
    break;
  case ErrorLogger::kFatal:
    sseverity = DAT_14671e748;
    break;
  case ErrorLogger::kCritical:
    sseverity = DAT_14671e750;
    break;
  }
  size_t used = strlen(sseverity.QString()) + DAT_1438bd968 + DAT_1438bd960;
  if (auiStringSize >= used) {
    char struncatedText[0x400];
    size_t room = auiStringSize - used;
    if (strlen(asText) >= room) {
      size_t n = room < 0x3ff ? room : 0x3ff;
      strncpy_s(struncatedText, n + 1, asText, n);
      struncatedText[n] = 0;
      FormatTextBuffer(apOut, auiStringSize, "%s: %s\nstack:", sseverity.QString(),
                       struncatedText);
    } else {
      FormatTextBuffer(apOut, auiStringSize, "%s: %s\nstack:", sseverity.QString(),
                       asText);
    }
    StackTrace kstackTrace;
    if (!apStack)
      kstackTrace.append(DAT_14671e728);
    else
      FUN_142704120(apStack, &kstackTrace);
    size_t length = strlen(apOut);
    size_t limit = auiStringSize - DAT_1438bd960;
    bool full = length >= limit;
    StackTrace::iterator it = kstackTrace.begin();
    StackTrace::iterator end = kstackTrace.end();
    for (; it != end; ++it) {
      length += 2;
      full = length >= limit;
      if (full)
        break;
      strcat_s(apOut, auiStringSize, "\n\t");
      length += strlen((*it).QString());
      full = length >= limit;
      if (!full)
        strcat_s(apOut, auiStringSize, (*it).QString());
    }
    if (full && strlen(apOut) < limit)
      strcat_s(apOut, auiStringSize, "\n\t<truncated stack>");
  } else if (auiStringSize) {
    apOut[0] = 0;
  }
}
} // namespace BSScript
}   // namespace f4m_14270ac20
