// src/f4staging/f4blk_140390000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x140391390
namespace f4m_140391390 {
enum IO_TASK_PRIORITY : int;
enum BS_TASK_STATE : int;

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY priority, bool pausable);
    virtual ~IOTask();
    virtual void Run();
    virtual void GenerateKey();

private:
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class TESFile
{
public:
    bool GetMaster() const;
};

class TESForm
{
public:
    unsigned int GetFormID() const { return formID; }
    TESFile* GetFile(int index = -1);

private:
    char precedingFormID[0x14];
    unsigned int formID;
};

class TESObjectCELL : public TESForm {};

class TESWorldSpace : public TESForm
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
};

class ExteriorCellLoader;
class QueuedFile;

template <class T> class NiPointer
{
public:
    NiPointer() : ptr(0) {}

private:
    T* ptr;
};

namespace BSResource {
enum ErrorCode : int;
}

namespace BGSCombinedCellGeometryDB {
BSResource::ErrorCode RequestPreload(unsigned int formID, int x, int y, TESWorldSpace* worldSpace,
                                     NiPointer<QueuedFile>& request, IO_TASK_PRIORITY priority);
}

struct CELL_LOAD_DATA
{
    CELL_LOAD_DATA(TESWorldSpace* worldSpace, int x, int y, bool deferReferences, bool loadImmediately)
        : worldSpace(worldSpace), cell(0), x(x), y(y), state(0), deferReferences(deferReferences),
          interior(false), loadImmediately(loadImmediately)
    {}

    TESWorldSpace* worldSpace;
    TESObjectCELL* cell;
    int x;
    int y;
    long state;
    bool deferReferences;
    bool interior;
    bool loadImmediately;
};

class CellLoaderTask : public IOTask
{
public:
    CellLoaderTask(ExteriorCellLoader* loader, int x, int y, TESWorldSpace* worldSpace,
                   bool deferReferences, IO_TASK_PRIORITY priority, bool loadImmediately);
    ~CellLoaderTask() override;
    void Run() override;
    void GenerateKey() override;

private:
    CELL_LOAD_DATA loadData;
    ExteriorCellLoader* loader;
    NiPointer<QueuedFile> preloadRequest;
};

// src: PC_PDB_2019 0x140391390
CellLoaderTask::CellLoaderTask(ExteriorCellLoader* loader, int x, int y, TESWorldSpace* worldSpace,
                               bool deferReferences, IO_TASK_PRIORITY priority, bool loadImmediately)
    : IOTask(priority, true),
      loadData(worldSpace, x, y, deferReferences, loadImmediately),
      loader(loader),
      preloadRequest()
{
    const unsigned int key = (static_cast<unsigned int>(x) << 16) | static_cast<uint16_t>(y);
    TESObjectCELL* cell = worldSpace->GetCellFromKey(key);
    if (!cell || !cell->GetFile() || cell->GetFile()->GetMaster()) {
        BGSCombinedCellGeometryDB::RequestPreload(worldSpace->GetFormID(), x, y, worldSpace,
                                                  preloadRequest, priority);
    }
}
}   // namespace f4m_140391390

// @f4 0x140391c10
namespace f4m_140391c10 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned int auiData, unsigned int auiSeed);
}  // namespace BSCRC32

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    int32_t iLock;
};

// Holds a read lock on a BSReadWriteLock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class CellLoaderTask;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct QueuedCellEntry {
    unsigned int key;
    NiPointer<CellLoaderTask> value;
    QueuedCellEntry* pNext;
};

class QueuedCellHashMap {
public:
    __forceinline QueuedCellEntry* Find(unsigned int aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        QueuedCellEntry* pFound = nullptr;
        if (pTable) {
            QueuedCellEntry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    QueuedCellEntry* pSentinel;
    void* pUnknown20;
    QueuedCellEntry* pTable;
};

class TESObjectCELL {
public:
    void* pUnknown00;
    void* pUnknown08;
    unsigned int uiUnknown10;
    unsigned int uiFormID;
};

class ExteriorCellLoader {
public:
    bool CellIsQueued(TESObjectCELL* apInterior) const;

    mutable BSReadWriteLock MapLock;
    QueuedCellHashMap QueuedCellMap;
};

// src: PC_PDB_2019 0x140391c10
bool ExteriorCellLoader::CellIsQueued(TESObjectCELL* apInterior) const {
    if (apInterior) {
        BSAutoReadLock kLock(&MapLock);
        return QueuedCellMap.Find(apInterior->uiFormID) != nullptr;
    }
    return false;
}
}   // namespace f4m_140391c10

// @f4 0x140391cc0
namespace f4m_140391cc0 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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

class CellLoaderTask {
public:
    virtual ~CellLoaderTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&iRefCount);
        if (!count)
            delete this;
        return count;
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long iRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        T* object = m_pObject;
        T* target = other.m_pObject;
        if (object != target) {
            if (target)
                target->IncRefCount();
            m_pObject = target;
            if (object)
                object->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pOther)
    {
        T* object = m_pObject;
        if (object != pOther) {
            if (pOther)
                pOther->IncRefCount();
            m_pObject = pOther;
            if (object)
                object->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class ExteriorCellLoader {
public:
    void GetQueuedCell(short aiCellX, short aiCellY, NiPointer<CellLoaderTask>& aspTask) const;

    mutable BSReadWriteLock MapLock;
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap;
};

// src: PC_PDB_2019 0x140391cc0
void ExteriorCellLoader::GetQueuedCell(short aiCellX, short aiCellY, NiPointer<CellLoaderTask>& aspTask) const
{
    unsigned int ikey = (aiCellX << 16) | static_cast<unsigned short>(aiCellY);
    aspTask = 0;
    BSAutoReadLock lock(MapLock);
    QueuedCellMap.GetAt(ikey, aspTask);
}
}   // namespace f4m_140391cc0

// @f4 0x140391db0
namespace f4m_140391db0 {
class ExteriorCellLoader;
class TESObjectCELL;
class TESWorldSpace;
class QueuedFile;
class TESFileArray;
struct GridCell { TESObjectCELL *pCell; };

enum IO_TASK_PRIORITY : int {};
enum BS_TASK_STATE : int {};
enum MEM_CONTEXT : int {};

// src: PC_PDB_2019 TESFileContainer
class TESFileContainer { public: const TESFileArray *pArray; };
// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
// src: PC_PDB_2019 TESForm
class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {};

class TESWorldSpace
{
public:
    TESObjectCELL *GetCellFromKey(unsigned int) const;
    void PrefetchCellData(int, int, unsigned int);
};
class TES
{
    friend class ExteriorCellLoader;
protected:
    bool IsBuffered(TESObjectCELL *);
    void AddToPreloadedExtCellBuffer(TESObjectCELL &);
    void AddToBuffer(TESObjectCELL *);
public:
    GridCell *GetGridCellForCell(TESObjectCELL *);
};
extern TES *DAT_145aa4288;

// src: PC_PDB_2019 IOTask
class IOTask
{
public:
    virtual ~IOTask();
    unsigned __int64 iKey;
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(const_cast<int *>(&iRefCount))); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long *>(const_cast<int *>(&iRefCount))) == 0)
            delete this;
    }
};
// src: PC_PDB_2019 NiPointer<CellLoaderTask>
template<class T> class NiPointer
{
public:
    NiPointer(T *object = 0) : m_pObject(object)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer &other) : m_pObject(other.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer &operator=(const NiPointer &other)
    {
        T *next = other.m_pObject;
        T *previous = m_pObject;
        if (previous != next)
        {
            if (next) next->IncRefCount();
            m_pObject = next;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        T *object = m_pObject;
        if (object && _InterlockedDecrement(reinterpret_cast<long *>(const_cast<int *>(&object->iRefCount))) == 0)
            delete object;
    }
    operator T *() const { return m_pObject; }
    T *m_pObject;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
class MemoryManager
{
public:
    void *Allocate(size_t, unsigned int, bool);
    void Deallocate(void *, bool);
    static MemoryManager &GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char *, unsigned int *);
};
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
// src: PC_PDB_2019 AutoMemContext
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT context) : iOldMemContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};
// src: PC_PDB_2019 CELL_LOAD_DATA
struct CELL_LOAD_DATA
{
    TESWorldSpace *pWorld;
    TESObjectCELL *pCell;
    int iX, iY;
    unsigned int uiState;
    bool bFull3D, bInterior, bPreload;
};
// src: PC_PDB_2019 CellLoaderTask
class CellLoaderTask : public IOTask
{
public:
    CellLoaderTask(ExteriorCellLoader *, int, int, TESWorldSpace *, bool, IO_TASK_PRIORITY, bool);
    CellLoaderTask(ExteriorCellLoader *, TESObjectCELL *, bool, IO_TASK_PRIORITY);
    virtual ~CellLoaderTask();
    static void *operator new(size_t bytes) { return MemoryManager::GetSingleton().Allocate(bytes, 0, false); }
    static void operator delete(void *memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader *pLoader;
    NiPointer<QueuedFile> spAuxLoadTask;
};
class IOManager { public: bool AddTask(IOTask *); };
extern IOManager *DAT_145fff088;

// src: PC_PDB_2019 BSReadWriteLock
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
template<class T> struct BSAutoLockReadLockPolicy
{
    static void Lock(T &lock) { lock.LockForRead(); }
    static void Unlock(T &lock) { lock.UnlockRead(); }
};
template<class T> struct BSAutoLockWriteLockPolicy
{
    static void Lock(T &lock) { lock.LockForWrite(); }
    static void Unlock(T &lock) { lock.UnlockWrite(); }
};
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned int, unsigned int); }

// src: PC_PDB_2019 BSTScatterTableDefaultKVStorage<unsigned int,NiPointer<CellLoaderTask>>
template<class K, class V> struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const K &key, const V &value) : Key(key), Value(value) {}
    K Key;
    V Value;
};
template<class K, class V, template<class,class> class Storage>
struct BSTScatterTableEntry : public Storage<K,V>
{
    BSTScatterTableEntry(const K &key, const V &value, BSTScatterTableEntry *next)
        : Storage<K,V>(key,value), pNext(next) {}
    BSTScatterTableEntry *pNext;
};
template<class K> struct BSTScatterTableDefaultHashPolicy { static unsigned int Hash(const K &key) { unsigned int result; BSCRC32::GenerateCRC(result, key, 0); return result; } };
template<class Entry> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class,class> class Storage, class Hash, class Allocator, int Initial>
struct BSTScatterTableTraits
{
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K,V,Storage> Entry;
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
};
template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicy
{
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    struct NoOpPreviousValueFunctor { void operator()(const Value &) const {} };
    Entry *GetNewEntry(Entry *);
    template<class Handler> bool SetAt(Entry *, unsigned int, const Key &, const Value &, Handler &);
    unsigned int uiSize, uiFree, uiLastFree;
    Entry *pTerminator;
};
template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    void SetAtValue(const Key &key, const Value &value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
    template<class Handler> bool TrySetAt(unsigned int hash, const Key &key, const Value &value, Handler &previous)
    {
        return Kernel::SetAt(pTable, hash, key, value, previous);
    }
    bool QContainsKey(const Key &key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry *found = 0;
        if (pTable)
        {
            Entry *entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->Key == key) { found = entry; break; }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found != 0;
    }
    Entry *pTable;
private:
    template<class> friend class BSTHashMapBase;
    friend class ExteriorCellLoader;
    void Rehash();
};
template<class K, class V, template<class,class> class Storage, template<class> class Hash,
    template<class> class Allocator, int Initial>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Initial> > {};
template<class K, class V> struct BSTDefaultScatterTable : public BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8> {};
template<class K, class V, class Table> struct BSTHashMapTraits {};
template<class Traits> class BSTHashMapBase;
template<class K, class V, class Table>
class BSTHashMapBase<BSTHashMapTraits<K,V,Table> > : public BSTHashMapTraits<K,V,Table>, public Table
{
public:
    void SetAt(const K &key, const V &value)
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<K>::Hash(key);
        typename Table::Kernel::NoOpPreviousValueFunctor previous;
        while (!Table::Kernel::SetAt(this->pTable, hash, key, value, previous))
            this->Rehash();
    }
};
template<class K, class V, template<class,class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > {};

// src: PC_PDB_2019 ExteriorCellLoader
class ExteriorCellLoader
{
public:
    void QueueCellLoad(TESObjectCELL *, TESWorldSpace *, short, short, bool, IO_TASK_PRIORITY, bool);
    bool CellIsQueued(TESObjectCELL *) const;
    BSReadWriteLock MapLock;
    BSTHashMap<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable> QueuedCellMap;
};
static_assert(sizeof(IOTask) == 64, "base task");
static_assert(offsetof(IOTask,iRefCount) == 48, "reference count");
static_assert(sizeof(CELL_LOAD_DATA) == 32, "cell request");
static_assert(sizeof(CellLoaderTask) == 112, "cell task");
static_assert(offsetof(CellLoaderTask,CellData) == 64, "cell task request");
static_assert(sizeof(BSReadWriteLock) == 8, "map lock");
static_assert(sizeof(ExteriorCellLoader) == 56, "cell loader");
static_assert(offsetof(ExteriorCellLoader,QueuedCellMap) == 8, "queued map");
static_assert(offsetof(TESForm,iFormID) == 20, "form ID");

typedef BSTScatterTableEntry<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage> CellEntry;
typedef BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<CellEntry>,8> CellTableTraits;
typedef BSTScatterTableKernel<CellTableTraits> CellTableKernel;

// src: PC_PDB_2019 0x140394290
template<class Traits> template<class Handler>
inline bool BSTScatterTableKernel<Traits>::SetAt(
    Entry *entries, unsigned int hash, const Key &key,
    const Value &value, Handler &previous)
{
    if (!entries) return false;
    Entry *bucket = &entries[hash & (uiSize - 1)];
    if (!bucket->pNext)
    {
        new (bucket) Entry(key, value, pTerminator);
        --uiFree;
        return true;
    }
    Entry *current = bucket;
    do
    {
        if (current->Key == key)
        {
            previous(current->Value);
            current->Value = value;
            return true;
        }
        current = current->pNext;
    } while (current != pTerminator);
    Entry *fresh = GetNewEntry(entries);
    if (!fresh) return false;
    const unsigned int existingHash = Traits::HashPolicy::Hash(bucket->Key);
    Entry *home = &entries[existingHash & (uiSize - 1)];
    if (home == bucket)
    {
        new (fresh) Entry(key, value, bucket->pNext);
        bucket->pNext = fresh;
    }
    else
    {
        while (home->pNext != bucket) home = home->pNext;
        memcpy_s(fresh, sizeof(Entry), bucket, sizeof(Entry));
        home->pNext = fresh;
        new (bucket) Entry(key, value, pTerminator);
    }
    return true;
}

typedef BSTScatterTableBase<CellTableTraits> CellTable;

static_assert(offsetof(CellTableKernel,uiSize) == 4, "kernel size offset");
static_assert(offsetof(CellTableKernel,uiFree) == 8, "kernel free offset");
static_assert(offsetof(CellTableKernel,uiLastFree) == 12, "kernel last-free offset");
static_assert(offsetof(CellTableKernel,pTerminator) == 16, "kernel terminator offset");
static_assert(offsetof(CellTable,pTable) == 32, "table pointer offset");
static_assert(sizeof(CellEntry) == 24, "entry size");
static_assert(offsetof(CellEntry,Key) == 0, "entry key offset");
static_assert(offsetof(CellEntry,Value) == 8, "entry value offset");
static_assert(offsetof(CellEntry,pNext) == 16, "entry next offset");

// src: PC_PDB_2019 0x140391db0
void ExteriorCellLoader::QueueCellLoad(TESObjectCELL *apInterior, TESWorldSpace *apWorld,
    short aiCellX, short aiCellY, bool abFull3D, IO_TASK_PRIORITY aePriority, bool abPreload)
{
    if (!apWorld && !apInterior) return;
    TESObjectCELL *cell = apInterior ? apInterior : apWorld->GetCellFromKey(
        (static_cast<unsigned int>(static_cast<int>(aiCellX)) << 16) | static_cast<unsigned short>(aiCellY));
    if (cell && DAT_145aa4288->IsBuffered(cell))
    {
        if (abPreload)
            DAT_145aa4288->AddToPreloadedExtCellBuffer(*cell);
        else
        {
            DAT_145aa4288->AddToBuffer(cell);
            GridCell *grid = DAT_145aa4288->GetGridCellForCell(cell);
            if (grid && !grid->pCell) grid->pCell = cell;
        }
        return;
    }
    if (apWorld)
    {
        unsigned int ikey = (static_cast<unsigned int>(static_cast<int>(aiCellX)) << 16) | static_cast<unsigned short>(aiCellY);
        bool queued;
        {
            BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy> lock(MapLock);
            queued = QueuedCellMap.QContainsKey(ikey);
        }
        if (!queued)
        {
            AutoMemContext context(static_cast<MEM_CONTEXT>(103));
            NiPointer<CellLoaderTask> sptask = new CellLoaderTask(this, aiCellX, aiCellY, apWorld, abFull3D, aePriority, abPreload);
            {
                const unsigned int key = ikey;
                BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(MapLock);
                const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(key);
                CellTableKernel::NoOpPreviousValueFunctor previous;
                while (!QueuedCellMap.TrySetAt(hash, key, sptask, previous))
                    QueuedCellMap.Rehash();
            }
            apWorld->PrefetchCellData(aiCellX, aiCellY, static_cast<unsigned int>(aePriority));
            DAT_145fff088->AddTask(sptask);
            return;
        }
    }
    if (apInterior && !CellIsQueued(apInterior))
    {
        AutoMemContext context(static_cast<MEM_CONTEXT>(103));
        NiPointer<CellLoaderTask> sptask = new CellLoaderTask(this, apInterior, abFull3D, aePriority);
        {
            BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(MapLock);
            const unsigned int key = apInterior->iFormID;
            const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(key);
            CellTableKernel::NoOpPreviousValueFunctor previous;
            while (!QueuedCellMap.TrySetAt(hash, key, sptask, previous))
                QueuedCellMap.Rehash();
        }
        DAT_145fff088->AddTask(sptask);
    }
}
}   // namespace f4m_140391db0
