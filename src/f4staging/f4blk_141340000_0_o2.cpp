// src/f4staging/f4blk_141340000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include <memory>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141340000
namespace f4m_141340000 {
// src: PC_PDB_2019 buffer type and reasoned field names.
namespace BSStorageDefs {
enum SeekMode : int;

enum ErrorCode {
    kSuccess = 0,
    kNotEnoughSpace = 1
};

class StreamBuffer {
public:
    uint64_t uiCapacity;
    unsigned char* pBuffer;
    unsigned char* pCurrentPos;

    uint64_t GetFreeSpace() const { return static_cast<uint64_t>(pBuffer - pCurrentPos) + uiCapacity; }
    uint64_t GetUsed() const { return static_cast<uint64_t>(pCurrentPos - pBuffer); }
};
}

// src: PC_PDB_2019 storage base.
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 storage layout and buffer method names.
class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aOffset, BSStorageDefs::SeekMode aSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t aNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const unsigned char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrentPos) = aValue;
                pBuffer->pCurrentPos += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eError;
    }

protected:
    // Write pending bytes without buffering them again.
    BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetUsed() != 0) {
            UseStreamBuffer = false;
            eError = Write(upStreamBuffer->GetUsed(), upStreamBuffer->pBuffer);
            UseStreamBuffer = true;
            upStreamBuffer->pCurrentPos = upStreamBuffer->pBuffer;
        }
        return eError;
    }

    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiSize);

public:
    // Q14: Expand buffer preparation for writes of callback keys.
    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteInPlace(T aValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBufferInPlace(sizeof(T));
            if (eError == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrentPos) = aValue;
                pBuffer->pCurrentPos += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eError;
    }

    __forceinline BSStorageDefs::ErrorCode PrepareStreamBufferInPlace(uint64_t auiSize)
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetFreeSpace() < auiSize) {
            eError = FlushStreamBuffer();
            if (eError == BSStorageDefs::kSuccess && upStreamBuffer->GetFreeSpace() < auiSize)
                eError = BSStorageDefs::kNotEnoughSpace;
        }
        return eError;
    }

public:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: Reasoned traversal results for the scatter table.
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript {
class IVirtualMachine;
}

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 virtual machine smart-pointer layout.
template <>
class BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> {
    BSScript::IVirtualMachine* pPtr;
};

// src: PC_PDB_2019 scatter table type names and reasoned member names.
struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;

    uint32_t size() const { return uiSize - uiFree; }

    // src: Reasoned name for occupied slots and the end position.
    static bool IsValidEntry(const Entry* apEntry, const Entry* apLast) { return apEntry >= apLast || !apEntry->IsEmpty(); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        Entry* pEntry;
        Entry* pLast;
        GetBegin(pEntry, pLast);
        const Entry* pEnd = pEntries ? pEntries + uiSize : nullptr;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pEntry != pEnd && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pEntry->first, pEntry->second);
            do {
                ++pEntry;
            } while (pEntry < pLast && pEntry->IsEmpty());
        }
    }

private:
    void GetBegin(Entry*& entry, Entry*& limit) const
    {
        entry = nullptr;
        limit = nullptr;
        if (pEntries) {
            entry = pEntries;
            limit = pEntries + uiSize;
            while (!IsValidEntry(entry, limit))
                ++entry;
        }
    }

    uint64_t tableState;
    uint32_t tableFlags;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t allocatorState;
    Entry* pEntries;
};

struct BSPathEvent;

// src: RTTI singleton base and storage policy.
struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class StoragePolicy>
struct BSTSingletonSDM {
    StoragePolicy storagePolicy;
};

namespace GameScript {
namespace Internal {
// src: PC_PDB_2019 0x14133fc10 and the callback layout.
class LatentPathingCallback {
public:
    bool Save(BSStorage& arkStorage) const;

private:
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};
}

// src: PC_PDB_2019 manager layout.
class PathingCallbackMgr
    : public BSTSingletonSDM<PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSPathEvent> {
public:
    bool SaveGame(BSStorage& arkStorage) const;

private:
    mutable BSSpinLock kLatentCallsLock;
    BSTHashMap<unsigned int, Internal::LatentPathingCallback> LatentCalls;
};

static_assert(sizeof(PathingCallbackMgr) == 72, "Pathing callback manager layout");

// src: Reasoned name for the callback serialization visitor.
struct SaveCallFunctor {
    __forceinline BSContainer::ForEachResult operator()(const unsigned int& auiID, const Internal::LatentPathingCallback& arCallback)
    {
        bResult = bResult && rkStorage.WriteInPlace(auiID) == BSStorageDefs::kSuccess && arCallback.Save(rkStorage);
        return bResult ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool bResult;
    BSStorage& rkStorage;
};

// src: PC_PDB_2019 0x141340000
bool PathingCallbackMgr::SaveGame(BSStorage& arkStorage) const
{
    // src: Reasoned name for the lock held during serialization.
    struct SaveLock {
        explicit SaveLock(BSSpinLock& lock) : heldLock(&lock) { lock.Lock(); }

        void Release()
        {
            if (heldLock)
                heldLock->Unlock();
        }

        BSSpinLock* heldLock;
    };
    SaveLock lock(kLatentCallsLock);
    bool bResult = arkStorage.Write(LatentCalls.size()) == BSStorageDefs::kSuccess;
    if (bResult) {
        SaveCallFunctor kFunctor = { true, arkStorage };
        LatentCalls.ForEach(kFunctor);
        bResult = kFunctor.bResult;
    }
    lock.Release();
    return bResult;
}
}
}   // namespace f4m_141340000

// @f4 0x141340890
namespace f4m_141340890 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141340890(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141340890

// @f4 0x1413408e0
namespace f4m_1413408e0 {
struct PointerArray
{
    struct Storage
    {
        void** entries;
        uint32_t capacity;
    } storage;

    uint32_t count;

    int32_t FUN_1413408e0(void* const& value) const;
};

int32_t PointerArray::FUN_1413408e0(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            if (*reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(storage.entries) + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex;
}
}   // namespace f4m_1413408e0

// @f4 0x141340940
namespace f4m_141340940 {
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

namespace GameScript {
namespace Internal {
// The callback of a latent pathing call.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct LatentPathingCallback {
    uint64_t data[2];
};
}
}

// A hash table: ids to pathing callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PathingTable {
public:
    struct Entry {
        uint32_t key;
        GameScript::Internal::LatentPathingCallback value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SavePathingCallbackFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_141340940(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each pathing callback.  src: modding community (Buffout 4 PDB, name)
struct SavePathingCallbackFunctor {
    // SavePathingCallbackFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_141341380(uint32_t& key, GameScript::Internal::LatentPathingCallback& value);

    BSContainer::ForEachResult operator()(uint32_t& key, GameScript::Internal::LatentPathingCallback& value) { return FUN_141341380(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void PathingTable::FUN_141340940<GameScript::SavePathingCallbackFunctor>(GameScript::SavePathingCallbackFunctor& functor)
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
}   // namespace f4m_141340940

// @f4 0x1413409e0
namespace f4m_1413409e0 {
struct RefObject_1413409e0
{
    virtual void Release(int flags) = 0;

    long refCount;                             
};

struct Node_1413409e0
{
    uint32_t key;                              
    uint32_t unk04;                            
    uint32_t value;                            
    uint32_t unk0c;                            
    RefObject_1413409e0* object;               
    Node_1413409e0* next;                      
};

struct Table_1413409e0
{
    uint32_t unk00;                            
    uint32_t bucketMask;                       
    uint64_t unk08;                            
    Node_1413409e0* end;                       
};

struct Output_1413409e0
{
    uint32_t value;                            
    uint32_t unk04;                            
    RefObject_1413409e0* object;               
};

bool FUN_1413409e0(Table_1413409e0* table, Node_1413409e0* buckets, uint32_t hash, const uint32_t* key, Output_1413409e0* output)
{
    Node_1413409e0* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = hash & (table->bucketMask - 1);
        Node_1413409e0* node = &buckets[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr)
                    break;
            } while (node != table->end);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        output->value = found->value;
        RefObject_1413409e0* incoming = found->object;
        RefObject_1413409e0* previous = (&output->object)[0];
        if (incoming != previous)
        {
            if (incoming != nullptr)
                _InterlockedIncrement(&incoming->refCount);
            output->object = incoming;
            if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
                previous->Release(1);
        }
    }
    return result;
}
}   // namespace f4m_1413409e0

// @f4 0x141340a80
namespace f4m_141340a80 {
// Private type for FUN_141340a80 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_141340a80(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_141340a80

// @f4 0x141340ae0
namespace f4m_141340ae0 {
struct BSTEventSinkBSPathEvent;  // BSTEventSink<BSPathEvent>

// BSTArray<BSTEventSink<BSPathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSPathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSPathEventPtrArray& array, BSTEventSinkBSPathEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSPathEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141340ae0

// @f4 0x141340b40
namespace f4m_141340b40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class RefTarget_141340b40
{
public:
	virtual ~RefTarget_141340b40() throw();
	volatile long refCount;        // 0x08
};

struct Entry_141340b40
{
	void* key;                     // 0x00
	void* data;                    // 0x08
	RefTarget_141340b40* value;    // 0x10
	void* next;                    // 0x18: null when the slot is empty
};

struct Table_141340b40
{
	uint32_t pad00;
	uint32_t capacity;             // 0x04
	uint32_t freeCount;            // 0x08
	uint32_t freeIndex;            // 0x0c
	char pad10[0x10];
	Entry_141340b40* entries;      // 0x20

	void FUN_141340b40(void (*destroyKey)(Entry_141340b40*, void**), bool freeStorage);
};

void Table_141340b40::FUN_141340b40(void (*destroyKey)(Entry_141340b40*, void**), bool freeStorage)
{
	Entry_141340b40* entry = entries;
	if (entry)
	{
		uint32_t n = capacity;
		if (n)
		{
			do
			{
				--n;
				if (entry->next)
				{
					destroyKey(entry, &entry->data);
					RefTarget_141340b40* v = entry->value;
					entry->next = 0;
					if (v && _InterlockedDecrement(&v->refCount) == 0)
						delete v;
				}
				++entry;
			} while (n);
		}
		if (freeStorage)
		{
			Entry_141340b40* storage = entries;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			((MemoryManager*)&DAT_1438cc980)->Deallocate(storage, false);
			capacity = 0;
			entries = 0;
		}
	}
	else
	{
		capacity = 0;
	}
	freeCount = capacity;
	freeIndex = capacity;
}
}   // namespace f4m_141340b40

// @f4 0x141340c20
namespace f4m_141340c20 {
struct RefTarget {
    virtual ~RefTarget() = 0;
    volatile long refCount;
};
struct SmartPtr {
    RefTarget* ptr;
    __forceinline SmartPtr(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartPtr& operator=(const SmartPtr& o) {
        RefTarget* np = o.ptr;
        RefTarget* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
struct ScatterVal {
    uint32_t id;
    uint32_t pad04;
    SmartPtr cb;
    __forceinline ScatterVal(const ScatterVal& o) : id(o.id), cb(o.cb) {}
    __forceinline ScatterVal& operator=(const ScatterVal& o) {
        id = o.id;
        cb = o.cb;
        return *this;
    }
};
typedef uint32_t ScatterKey;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_1413418f0(void* table, ScatterEntry* entries);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x141340c20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = FUN_1413418f0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141340c20

// @f4 0x141340e10
namespace f4m_141340e10 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141340c20(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141341c60(Object* object);

// Retries an operation until it succeeds.
void FUN_141340e10(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141340c20(object, object->field_20, value, id, arg, extra))
        FUN_141341c60(object);
}
}   // namespace f4m_141340e10
