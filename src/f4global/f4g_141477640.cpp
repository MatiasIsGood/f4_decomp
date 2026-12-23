#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual unsigned Seek(unsigned __int64 auiOffset, unsigned aeSeekOrigin) const;
    virtual unsigned Read(unsigned __int64 auiBytes, void* apBuffer) const;

    template<class T>
    unsigned Read(T& value) const
    {
        // The stream uses eight-byte aligned buffers even for four-byte counts.
        typedef __declspec(align(8)) T StorageValue;
        StorageValue stored;
        unsigned result = Read(sizeof(T), &stored);
        if (!result)
            value = stored;
        return result;
    }
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& aRhs);
    BSFixedStringCS& operator<<(const char* apString);
    static const BSFixedStringCS& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
extern void DAT_142b543f0();
extern const char DAT_142c4bb83[];

__forceinline const BSFixedStringCS& BSFixedStringCS::QEmptyString()
{
    if (!(DAT_1458d0688 & 1)) {
        DAT_1458d0688 |= 1;
        new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
        atexit(DAT_142b543f0);
    }
    return DAT_1458d0680;
}

template<class T, template<class> class Policy> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, class U> struct BSTTuple;

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

namespace GameScript {
namespace Internal {
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;

// The reference count starts at zero before the array bases are constructed.
struct StatsEventReference : BSIntrusiveRefCounted {
    StatsEventReference() { uiRefCount = 0; }
};
class StatsEventList : public StatsEventReference {
public:
    // Allocation may return null, in which case construction is skipped.
    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
              const BSScript::IHandleReaderWriter& aHandleReaderWriter,
              const BSStorage& aStorage, bool& arDataValid);

    BSTArray<BSTTuple<ScriptObjectPtr, int>, BSTArrayHeapAllocator> Objects;
};
}
}

extern void FUN_1414797b0(GameScript::Internal::StatsEventList* apPtr);

using GameScript::Internal::StatsEventList;
class StatsEventListPtr {
public:
    explicit StatsEventListPtr(StatsEventList* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }

    StatsEventList* pPtr;
};

struct NoOpPreviousValueFunctor {};

struct StatsEventTable {
    unsigned tableFlags;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    void* sentinel;
    void* allocator;
    void* entries;
};

struct StatsEventMap {
    void* vtable;
    StatsEventTable table;
};

extern void FUN_141479c30(StatsEventTable* self, unsigned auiSize);
extern bool FUN_141477ca0(StatsEventTable* self, void* apTable, unsigned auiHashValue,
                          const BSFixedString& aKey, const StatsEventListPtr& aValue,
                          NoOpPreviousValueFunctor& arPreviousValueHandler);
extern void FUN_1414796a0(StatsEventTable* self);
extern void FUN_141b10830(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);

static __forceinline unsigned HashKey(const BSFixedString& aKey)
{
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
    return hash;
}

static __forceinline void SetAt(StatsEventTable& arTable, const BSFixedString& aKey, const StatsEventListPtr& aValue)
{
    NoOpPreviousValueFunctor previous;
    unsigned hash = HashKey(aKey);
    while (!FUN_141477ca0(&arTable, arTable.entries, hash, aKey, aValue, previous))
        FUN_1414796a0(&arTable);
}

static __forceinline unsigned LoadString(const BSStorage& aStorage, BSFixedString& arString)
{
    BSFixedStringCS string;
    unsigned length = 0;
    unsigned error = aStorage.Read(length);
    if (error == 0) {
        if (length) {
            MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
            char* text = static_cast<char*>(buffer.pPtr);
            error = aStorage.Read(length, text);
            text[length] = 0;
            string << text;
        } else {
            string = BSFixedStringCS::QEmptyString();
        }
    }
    arString = BSFixedString(string);
    return error;
}

struct LoadKeyClosure {
    const BSStorage& storage;
    __forceinline bool operator()(BSFixedString& key) const { return LoadString(storage, key) == 0; }
};

namespace GameScript {
// The key reader is a closure. Its only capture supplies the storage for both reads.
// src: PC_PDB_2019 0x141477640
bool LoadMap(StatsEventMap& aMapToLoad, const LoadKeyClosure& aLoadKeyFunctor,
             const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
             const BSScript::IHandleReaderWriter& aHandleReaderWriter,
             const BSStorage& aStorage, bool& arDataValid)
{
    unsigned count = 0;
    bool result = aStorage.Read(count) == 0;
    FUN_141479c30(&aMapToLoad.table, count);
    BSFixedString key;
    for (unsigned i = 0; result && i < count; ++i) {
        bool entryValid = true;
        bool validAfterLoad = entryValid;
        result = aLoadKeyFunctor(key);
        if (result) {
            StatsEventList* list = new StatsEventList;
            StatsEventListPtr spnewValue(list);
            result = list->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, validAfterLoad);
            entryValid = validAfterLoad;
            if (result && entryValid && list->Objects.size != 0)
                SetAt(aMapToLoad.table, key, spnewValue);
            // Release the local reference whether or not the table kept a copy.
            FUN_1414797b0(list);
        }
        arDataValid = arDataValid && entryValid;
    }
    return result;
}
}
