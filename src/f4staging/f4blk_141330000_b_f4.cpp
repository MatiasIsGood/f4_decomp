// src/f4staging/f4blk_141330000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x14133b490
namespace f4m_14133b490 {
struct RegistrationSet {
    uint32_t setState;
    uint32_t setCapacity;
    uint32_t setFree;
    uint32_t setPad;
    uint64_t setSentinel;
    uint64_t setPad2;
    void* setEntries;

    bool IsEmpty() const { return setCapacity - setFree == 0; }
};

struct RegList {
    uint32_t refCount;
    uint32_t pad04;
    uint64_t pad08;
    RegistrationSet objects;
};

struct MapEntry {
    uint64_t key;
    RegList* value;
    MapEntry* next;
};

struct RegMap {
    uint32_t state;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0c;
    MapEntry* sentinel;
    uint64_t pad18;
    MapEntry* entries;
};


struct Owner {
    uint64_t pad;
    RegMap map;
};

struct AlwaysMatchFunctor {};

struct Lambda {
    const uint64_t* pKey;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& hash, uint64_t key, uint32_t seed);
}
bool FUN_1412f4d80(void* set, void* entries, uint32_t hash, const uint64_t* key, AlwaysMatchFunctor& match);
bool FUN_14133a600(void* map, void* entries, uint32_t hash, const uint64_t* key, const AlwaysMatchFunctor& match);
void FUN_1412f9a60(void* set, void (*handler)(), bool flag);
void FUN_1413033a0();

struct ListRef {
    RegList* ptr;
    ListRef() : ptr(0) {}
    static void Release(RegList* ptr) {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            FUN_1412f9a60(&ptr->objects, FUN_1413033a0, true);
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
    ~ListRef() { Release(ptr); }
    void Assign(RegList* value) {
        if (ptr != value) {
            Release(ptr);
            ptr = value;
            if (value)
                _InterlockedIncrement(reinterpret_cast<long*>(&value->refCount));
        }
    }
};

static inline bool GetFromMap(RegMap* map, const uint64_t* arKey, ListRef& out, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, *arKey, 0);
    MapEntry* found = 0;
    if (map->entries) {
        MapEntry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *arKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool result = (found != 0);
    if (result) {
        out.Assign(found->value);
    }
    return result;
}

static inline void RemoveObject(RegistrationSet& objects, const uint64_t& key, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    FUN_1412f4d80(&objects, objects.setEntries, hash, &key, match);
}

// GameScript::GetFromMapCallAndClear, specialized for the menu event handler lambda.
// src: PC_PDB_2019 0x14133b490
void FUN_14133b490(Owner* owner, const uint64_t* arKeyToFind, const Lambda* aFunctor)
{
    RegMap* map = &owner->map;
    ListRef list;
    uint32_t h[3];
    if (GetFromMap(map, arKeyToFind, list, h[0])) {
        bool empty = (list.ptr == 0);
        if (!empty) {
            RemoveObject(list.ptr->objects, *aFunctor->pKey, h[1]);
            empty = list.ptr->objects.IsEmpty();
        }
        if (empty) {
            BSCRC32::GenerateCRC(h[2], *arKeyToFind, 0);
            AlwaysMatchFunctor match;
            FUN_14133a600(map, map->entries, h[2], arKeyToFind, match);
        }
    }
}
}   // namespace f4m_14133b490

// @f4 0x14133b8a0
namespace f4m_14133b8a0 {
// twin propagate: copied from matched 0x14133b490 (byte-identical normalised body), references renamed positionally

struct RegistrationSet {
    uint32_t setState;
    uint32_t setCapacity;
    uint32_t setFree;
    uint32_t setPad;
    uint64_t setSentinel;
    uint64_t setPad2;
    void* setEntries;

    bool IsEmpty() const { return setCapacity - setFree == 0; }
};

struct RegList {
    uint32_t refCount;
    uint32_t pad04;
    uint64_t pad08;
    RegistrationSet objects;
};

struct MapEntry {
    uint64_t key;
    RegList* value;
    MapEntry* next;
};

struct RegMap {
    uint32_t state;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0c;
    MapEntry* sentinel;
    uint64_t pad18;
    MapEntry* entries;
};


struct Owner {
    uint64_t pad;
    RegMap map;
};

struct AlwaysMatchFunctor {};

struct Lambda {
    const uint64_t* pKey;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& hash, uint64_t key, uint32_t seed);
}
bool FUN_1412f4d80(void* set, void* entries, uint32_t hash, const uint64_t* key, AlwaysMatchFunctor& match);
bool FUN_14133a600(void* map, void* entries, uint32_t hash, const uint64_t* key, const AlwaysMatchFunctor& match);
void FUN_1412f9a60(void* set, void (*handler)(), bool flag);
void FUN_1413033a0();

struct ListRef {
    RegList* ptr;
    ListRef() : ptr(0) {}
    static void Release(RegList* ptr) {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            FUN_1412f9a60(&ptr->objects, FUN_1413033a0, true);
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
    ~ListRef() { Release(ptr); }
    void Assign(RegList* value) {
        if (ptr != value) {
            Release(ptr);
            ptr = value;
            if (value)
                _InterlockedIncrement(reinterpret_cast<long*>(&value->refCount));
        }
    }
};

static inline bool GetFromMap(RegMap* map, const uint64_t* arKey, ListRef& out, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, *arKey, 0);
    MapEntry* found = 0;
    if (map->entries) {
        MapEntry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *arKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool result = (found != 0);
    if (result) {
        out.Assign(found->value);
    }
    return result;
}

static inline void RemoveObject(RegistrationSet& objects, const uint64_t& key, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    FUN_1412f4d80(&objects, objects.setEntries, hash, &key, match);
}

// GameScript::GetFromMapCallAndClear, specialized for the menu event handler lambda.
// src: PC_PDB_2019 0x14133b490
void FUN_14133b8a0(Owner* owner, const uint64_t* arKeyToFind, const Lambda* aFunctor)
{
    RegMap* map = &owner->map;
    ListRef list;
    uint32_t h[3];
    if (GetFromMap(map, arKeyToFind, list, h[0])) {
        bool empty = (list.ptr == 0);
        if (!empty) {
            RemoveObject(list.ptr->objects, *aFunctor->pKey, h[1]);
            empty = list.ptr->objects.IsEmpty();
        }
        if (empty) {
            BSCRC32::GenerateCRC(h[2], *arKeyToFind, 0);
            AlwaysMatchFunctor match;
            FUN_14133a600(map, map->entries, h[2], arKeyToFind, match);
        }
    }
}
}   // namespace f4m_14133b8a0

// @f4 0x14133bb40
namespace f4m_14133bb40 {
void** AssignStringHandle(void** appHandle, const char* apString);

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pData, apString);
        return *this;
    }

    void* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSFixedString(const BSFixedStringCS& arOther);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    BSFixedString& operator=(BSFixedString&& arOther);

    void* pData;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
void FUN_142b543f0();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedStringCS& EmptyStringCS()
{
    if (!(DAT_1458d0688 & 1)) {
        DAT_1458d0688 |= 1;
        new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
        atexit(FUN_142b543f0);
    }
    return DAT_1458d0680;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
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
        // Q14: align(8) is shaping: the game keeps each of these 2- and 4-byte temporaries in its own 8-byte stack unit
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength = 0;
        BSStorageDefs::ErrorCode eError;
        if (abShortLength) {
            uint16_t usLength = 0;
            eError = Read(usLength);
            uiLength = usLength;
        } else {
            eError = Read(uiLength);
        }
        if (eError == BSStorageDefs::kErrorNone) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pBuffer = static_cast<char*>(buffer.pPtr);
                eError = Read(uiLength, pBuffer);
                pBuffer[uiLength] = 0;
                arString = pBuffer;
            } else {
                arString = EmptyStringCS();
            }
        }
        return eError;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool abShortLength) const
    {
        BSFixedStringCS string;
        BSStorageDefs::ErrorCode eError = ReadString(string, abShortLength);
        arString = BSFixedString(string);
        return eError;
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// @f4-second-body 0x14133d640
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    T* pOld = pPtr;
    if (arOther.pPtr != pOld) {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
        pPtr = arOther.pPtr;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

struct BSTScatterTableDefaultKVStorage;
struct BSTSetKeyValuePolicy;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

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

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&DAT_14380b50c)) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue);

    uint32_t QSize() const { return uiSize - uiFree; }
    bool QEmpty() const { return QSize() == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// @f4-second-body 0x14133de00
template <class Traits>
void BSTScatterTableKernel<Traits>::ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue)
{
    new (apEntry) entry_type(arKey, arValue, apNext);
}

// @f4-second-body 0x14133c5b0
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (!pNew)
        return false;
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pData), 0);
    entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
    if (pEntry == pHome) {
        ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
        pEntry->pNext = pNew;
    } else {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
        pHome->pNext = pNew;
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
    }
    return true;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    __forceinline void SetAt(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }

    template <class Function>
    void Clear(Function& arFunction)
    {
        KillTable(arFunction, true);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
    template <class Function>
    void KillTable(Function& arFunction, bool abFree);
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableBase<BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> >, 8> >
    ObjectSetTable;

void FUN_1413033a0(const ObjectPtr& arLeft, const ObjectPtr& arRight);

// Q14: stand-in for BSTSet<BSTSmartPointer<BSScript::Object>>
class ObjectSet {
public:
    ~ObjectSet() { kTable.Clear(FUN_1413033a0); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    ObjectSetTable kTable;
};

// Q14: stand-in for the functor LoadSet is given here
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

bool FUN_14133bea0(ObjectSet& arSet, const LoadObjectFunctor& arLoadFunctor, const BSStorage& arStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class EventRegistrationObjectList {
public:
    EventRegistrationObjectList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return FUN_14133bea0(kObjects, LoadObjectFunctor(arStorage, arSaveLoadInterface), arStorage, arDataValid);
    }

    uint32_t uiRefCount;
    ObjectSet kObjects;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount> ListPtr;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, ListPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, ListPtr, BSTScatterTableDefaultKVStorage> >, 8> >
    ListMapTable;

// Q14: stand-in for BSTHashMap<BSFixedString, BSTSmartPointer<EventRegistrationObjectList>>
class ListMap {
public:
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }
    void SetAt(const BSFixedString& arKey, const ListPtr& arValue)
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        kTable.SetAt(uiHash, arKey, arValue);
    }

    void* unk00;
    ListMapTable kTable;
};

// Q14: stand-in for the key-loading functor
struct LoadKeyFunctor {
    bool operator()(BSFixedString& arKey) const { return rStorage.ReadString(arKey, true) == BSStorageDefs::kErrorNone; }

    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x14133bb40
bool FUN_14133bb40(ListMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    BSFixedString key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::EventRegistrationObjectList* pnewValue = new GameScript::Internal::EventRegistrationObjectList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kObjects.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace f4m_14133bb40
