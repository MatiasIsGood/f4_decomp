// src/f4staging/f4blk_1412f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1412fa0c0
namespace f4m_1412fa0c0 {
extern char FUN_1413033a0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1412f9a60(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_1412fa0c0(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_1412f9a60(&shared->payload, &FUN_1413033a0, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412fa0c0

// @f4 0x1412facc0
namespace f4m_1412facc0 {
class BSStorage;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed) throw();
}

struct BSTSmartPointerIntrusiveRefCount;


template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    // no destructor of its own: the loader drops the reference it took, through the pointer it allocated
    T* pPtr;
};

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}
}  // namespace GameScript

typedef BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) :
        kKey(arKey), kValue(arValue), pNext(apNext)
    {
    }

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t DAT_14380b50c;

void FUN_1413033a0(void* apEntry, void* apValue) throw();
void FUN_141303d70(void* apTable) throw();
void FUN_1412f9a60(void* apTable, void (*apFunctor)(void*, void*), bool abFree) throw();
void FUN_1413051a0(void* apTable, uint32_t auiCount) throw();
bool FUN_1412fc6f0(void* apTable, void* apEntries, uint32_t auiHash, const unsigned __int64& arKey, const ListPtr& arValue,
    void* apPreviousValueFunctor) throw();

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() :
        uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b50c))
    {
    }

    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!FUN_1412fc6f0(this, pEntries, auiHash, arKey, arValue, &functor))
            FUN_141303d70(this);
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

    void Clear(void (*apFunctor)(void*, void*), bool abFree) { FUN_1412f9a60(this, apFunctor, abFree); }

protected:
    void ReserveImpl(uint32_t auiCount) { FUN_1413051a0(this, auiCount); }
};

// Q14: stand-in for BSTHashMap, with only the calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}  // namespace BSScript

extern __declspec(thread) int32_t DAT_146a8c9c0;   // per-thread marker at .tls + 0x9c0

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// Q14: stand-in for the set the registration list holds: one table behind eight bytes of state
template <class Traits>
class RegistrationSetTable {
public:
    typedef typename Traits::entry_type entry_type;
    typedef BSTScatterTableBase<Traits> table_type;

    RegistrationSetTable() : kTable() {}
    ~RegistrationSetTable() { kTable.Clear(FUN_1413033a0, true); }

    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    table_type kTable;
};

// Q14: stand-in for the key-loading closure the set loader is given
struct SetLoadFunctor {
    SetLoadFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

namespace GameScript {
namespace Internal {

typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage> >, 8>
    set_traits;

typedef RegistrationSetTable<set_traits> RegistrationSet;

// Q14: noalias on this out-of-line callee is shaping: the game's compiler knew it keeps no address of entryValid,
// so the store of that flag stays where the game has it, right before the key reader's call.
__declspec(noalias) bool __declspec(nothrow) FUN_1412faf70(RegistrationSet& arSet, const SetLoadFunctor& arKeyFunctor,
    const BSStorage& arStorage, bool& arDataValid);

class RadiationDamageRegistrationList {
public:
    RadiationDamageRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
        const BSScript::IHandleReaderWriter& arHandleReaderWriter, const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return FUN_1412faf70(RegistrationSet, SetLoadFunctor(arStorage, arSaveLoadInterface), arStorage, arDataValid);
    }

    uint32_t uiRefCount;
    RegistrationSet RegistrationSet;
};
}  // namespace Internal
}  // namespace GameScript

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412facc0
bool FUN_1412facc0(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    const BSStorage& aStorage, bool& arDataValid)
{
    unsigned __int64 key;
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::RadiationDamageRegistrationList* pnewValue =
                new GameScript::Internal::RadiationDamageRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->RegistrationSet.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
            // the map holds its own reference to the new list; drop the one taken for loading
            if (pnewValue && _InterlockedDecrement(reinterpret_cast<long*>(&pnewValue->uiRefCount)) == 0)
                delete pnewValue;
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_1412facc0

// @f4 0x1412faf70
namespace f4m_1412faf70 {
// src: PC_PDB_2019 0x1426ed160, 0x1426ed210, and 0x1426ebfa0
namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
};
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* buffer, unsigned int* initFence);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, intrusive pointer type used for script objects
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}

    void AcquireFrom(const BSTSmartPointer& other)
    {
        object = other.object;
        if (other.object)
            other.object->IncRef();
    }

    void Release()
    {
        T* released = object;
        if (released && released->DecRef() == 0) {
            released->~T();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(released, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019, set key type
typedef BSTSmartPointer<BSScript::Object> ScriptObjectPtr;

// src: reasoned name, entry links implement coalesced hashing
struct ScriptObjectEntry {
    ScriptObjectPtr key;
    ScriptObjectEntry* next;

    void Construct(const ScriptObjectPtr& object, ScriptObjectEntry* successor)
    {
        key.AcquireFrom(object);
        next = successor;
    }
};

// src: reasoned layout, counts and entry links used by insertion
struct ScriptObjectTable {
    unsigned int sizeLimit;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScriptObjectEntry* chainEnd;
    void* allocator;
    ScriptObjectEntry* entries;

    void Insert(const ScriptObjectPtr& key);
};

void FUN_141303820(ScriptObjectTable* table);

// Q14: The table insertion is inlined at the load site.
__forceinline void ScriptObjectTable::Insert(const ScriptObjectPtr& key)
{
    unsigned int keyHash;
    BSCRC32::GenerateCRC(keyHash, reinterpret_cast<uint64_t>(key.get()), 0);
    const unsigned int hash = keyHash;
    for (;;) {
        ScriptObjectEntry* tableEntries = entries;
        if (tableEntries) {
            const unsigned int mask = capacity - 1;
            ScriptObjectEntry* bucket = tableEntries + (static_cast<uint64_t>(hash) & mask);
            if (!bucket->next) {
                bucket->Construct(key, chainEnd);
                --freeCount;
                return;
            }

            ScriptObjectEntry* current = bucket;
            do {
                if (current->key.get() == key.get())
                    return;
                current = current->next;
            } while (current != chainEnd);

            const unsigned int available = freeCount;
            ScriptObjectEntry* freeEntry = nullptr;
            if (available != 0) {
                do {
                    freeIndex = (freeIndex - 1) & mask;
                    ScriptObjectEntry* candidate = tableEntries + freeIndex;
                    if (!candidate->next)
                        freeEntry = candidate;
                } while (!freeEntry);
                freeCount = available - 1;

                unsigned int occupantHash;
                BSCRC32::GenerateCRC(occupantHash, reinterpret_cast<uint64_t>(bucket->key.get()), 0);
                ScriptObjectEntry* home = tableEntries + ((capacity - 1) & static_cast<uint64_t>(occupantHash));
                if (bucket == home) {
                    freeEntry->Construct(key, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                    home->next = freeEntry;
                    bucket->Construct(key, chainEnd);
                }
                return;
            }
        }
        FUN_141303820(this);
    }
}

// src: PC_PDB_2019, BSTSet layout with an embedded table
class ScriptObjectSet {
    virtual ~ScriptObjectSet();

public:
    ScriptObjectTable table;
};

// src: PC_PDB_2019, BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual unsigned int Seek(int64_t offset, unsigned int mode) const;
    virtual unsigned int Read(uint64_t size, unsigned char* buffer) const;

    template <class T>
    T ReadValue(unsigned int& status) const
    {
        T value;
        status = Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
        return status == 0 ? value : T();
    }
};

// src: reasoned name, captured function object for loading one object key
class ScriptObjectKeyLoader {
public:
    bool FUN_1412f03b0(ScriptObjectPtr& key, bool& keyValid) const;

    bool ReadKey(ScriptObjectPtr& key, bool& loaded) const
    {
        bool keyValid = true;
        loaded = FUN_1412f03b0(key, keyValid);
        return keyValid;
    }
};

// src: PC_PDB_2019 0x1412faf70, GameScript::LoadSet for script object keys
bool FUN_1412faf70(ScriptObjectSet& aSetToLoad, const ScriptObjectKeyLoader& aLoadKeyFunctor,
                   const BSStorage& aStorage, bool& arDataValid)
{
    unsigned int status;
    const unsigned int count = aStorage.ReadValue<unsigned int>(status);
    ScriptObjectPtr key;
    bool success = status == 0;
    unsigned long index = 0;
    while (success) {
        if (index >= count)
            break;
        const bool keyValid = aLoadKeyFunctor.ReadKey(key, success);
        if (success && keyValid)
            aSetToLoad.table.Insert(key);
        arDataValid = arDataValid && keyValid;
        index++;
    }
    key.Release();
    return success;
}
}   // namespace f4m_1412faf70
