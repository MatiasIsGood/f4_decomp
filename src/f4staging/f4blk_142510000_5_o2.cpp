// src/f4staging/f4blk_142510000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>

// @f4 0x142515090
namespace f4m_142515090 {
extern void* DAT_146593d78;  // the current instance
extern char DAT_1438a6670;   // the default settings

void FUN_141b10fd0(void* array);  // the array base's constructor
void FUN_141b10d00(void* array);  // the array base's constructor

// Registers the object as the current instance and initialises it: two arrays, the settings pointer and cleared
// counters; returns the object.
char* FUN_142515090(char* object)
{
    DAT_146593d78 = object;
    FUN_141b10fd0(object);
    FUN_141b10d00(object + 0x10);
    *reinterpret_cast<uint32_t*>(object + 0x24) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x28) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x2C) = 0;
    *reinterpret_cast<char**>(object + 0x30) = &DAT_1438a6670;
    *reinterpret_cast<void**>(object + 0x40) = 0;
    return object;
}
}   // namespace f4m_142515090

// @f4 0x1425150e0
namespace f4m_1425150e0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct Member20
{
    void FUN_142516ec0();
};

struct Manager;
extern Manager* DAT_146593d78;

// Singleton teardown: clears its contents, destroys the members in reverse order, then drops the instance pointer.
struct Manager
{
    ItemArray items;
    uint64_t unk18;
    Member20 unk20;

    void FUN_142515570();
    void FUN_1425150e0();
};

void Manager::FUN_1425150e0()
{
    FUN_142515570();
    unk20.FUN_142516ec0();
    items.Destroy();
    DAT_146593d78 = 0;
}
}   // namespace f4m_1425150e0

// @f4 0x142515570
namespace f4m_142515570 {
namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: PC_PDB_2019 (BSContainer::ArrayElementDeleter<T>)
template <class T>
struct ArrayElementDeleter
{
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor);

    // Frees the storage; the items are plain pointers.
    void ClearAndFree()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSNavmeshInfo;
struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    __forceinline void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage> NavmeshInfoIndexEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>,
                                                    BSTScatterTableHeapAllocator<NavmeshInfoIndexEntry>, 8> >
    NavmeshInfoIndexMap;

typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoPath;

// src: PC_PDB_2019 (BSPrecomputedNavmeshInfoPathMap)
class BSPrecomputedNavmeshInfoPathMap
{
public:
    void ClearPrecomputedPaths();

    BSTArray<NavmeshInfoPath*, BSTArrayHeapAllocator> AllPaths;   // 00
    NavmeshInfoIndexMap InfoToIndexMap;                          // 18
};

// src: PC_PDB_2019 0x142515570
void BSPrecomputedNavmeshInfoPathMap::ClearPrecomputedPaths()
{
    BSContainer::ArrayElementDeleter<NavmeshInfoPath> deleter;
    AllPaths.ForEach(deleter);
    AllPaths.ClearAndFree();
    InfoToIndexMap.Clear();
}
}   // namespace f4m_142515570

// @f4 0x142515600
namespace f4m_142515600 {
class BSNavmeshInfo;
typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> BSNavmeshInfoPath;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);   // 0x141b10830
}

// One slot of the navmesh index map (BSTScatterTable entry).  (reasoned layout)
struct NavmeshIndexEntry {
    const BSNavmeshInfo* pKey;            // 0x00
    unsigned int uiIndex;                 // 0x08
    NavmeshIndexEntry* pNext;             // 0x10 (null: the slot is empty)
};

// The navmesh-to-index map (a BSTHashMap<const BSNavmeshInfo*, unsigned int>).  (reasoned layout)
struct NavmeshIndexMap {
    unsigned int uiPad00;
    unsigned int uiCapacity;              // 0x04
    unsigned int uiFree;                  // 0x08
    unsigned int uiPad0C;
    NavmeshIndexEntry* pSentinel;         // 0x10
    unsigned __int64 uiPad18;
    NavmeshIndexEntry* pEntries;          // 0x20

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Q14: the caller's hash variable is passed in, so both lookups share one stack slot as in the original
    bool Get(const BSNavmeshInfo* apKey, unsigned int& aruiIndex, unsigned int& aruiHash) const
    {
        BSCRC32::GenerateCRC(aruiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const NavmeshIndexEntry* pFound = 0;
        if (pEntries) {
            const NavmeshIndexEntry* pEntry = &pEntries[aruiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->pKey == apKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            aruiIndex = pFound->uiIndex;
        return bFound;
    }
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSPrecomputedNavmeshInfoPathMap {
public:
    const BSNavmeshInfoPath* GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const;

    const BSNavmeshInfoPath** ppPaths;    // 0x00: row-major, one per (start, goal) pair
    unsigned __int64 uiPad08;
    unsigned int uiPathCount;             // 0x10
    unsigned int uiPad14;
    unsigned __int64 uiPad18;
    NavmeshIndexMap kIndexMap;            // 0x20
};

// The precomputed path from one navmesh to another, if there is one.  src: PC_PDB_2019 0x142515600
const BSNavmeshInfoPath* BSPrecomputedNavmeshInfoPathMap::GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const
{
    unsigned int uiStart = 0, uiGoal = 0;
    unsigned int uiHash;
    const BSNavmeshInfoPath* pPath = 0;
    if (kIndexMap.Get(apStart, uiStart, uiHash) && kIndexMap.Get(apGoal, uiGoal, uiHash)) {
        unsigned int uiPath = kIndexMap.QSize() * uiStart + uiGoal;
        if (uiPath < uiPathCount)
            pPath = ppPaths[uiPath];
    }
    return pPath;
}
}   // namespace f4m_142515600

// @f4 0x142515750
namespace f4m_142515750 {
struct ReferenceCollectionStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned __int64 metadata;
};

struct ReferenceCollectionWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WriteCount(unsigned int count);
};

extern void FUN_142518270(ReferenceCollectionWriter* writer, void* entry);
extern void FUN_142518420(ReferenceCollectionWriter* writer, unsigned __int64* metadata);

// src: reasoned name; serializes the collection count, reference entries and metadata.
void SerializeReferenceCollection(ReferenceCollectionStorage* collection,
                                  ReferenceCollectionWriter* writer)
{
    unsigned int count = collection->base.size;
    writer->WriteCount(count);
    if (count) {
        unsigned __int64 offset = 0;
        unsigned __int64 remaining = count;
        do {
            FUN_142518270(writer, static_cast<char*>(collection->allocator.data) + offset);
            offset += 8;
        } while (--remaining);
    }
    FUN_142518420(writer, &collection->metadata);
}
}   // namespace f4m_142515750

// @f4 0x1425157c0
namespace f4m_1425157c0 {
// BSPrecomputedNavmeshInfoPathMap::Read  // src: PDB 1.10.155

class BSNavmeshInfo;

// Stream used to deserialize pathing data.  src: PDB 1.10.155
struct BSPathingStreamRead;
struct BSPathingStreamReadVtbl {
    bool (__fastcall *DoRead)(BSPathingStreamRead*, void*);
    bool (__fastcall *DoRead_2)(BSPathingStreamRead*, float*);
    bool (__fastcall *DoRead_3)(BSPathingStreamRead*, unsigned __int64*);
    bool (__fastcall *DoRead_4)(BSPathingStreamRead*, __int64*);
    bool (__fastcall *DoRead_5)(BSPathingStreamRead*, unsigned int*);
};
struct BSPathingStreamRead {
    BSPathingStreamReadVtbl* vtable;
};

// BSContainer::ArrayElementDeleter<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>>
// deletes every element it is handed; the object itself is empty.  src: PDB 1.10.155
struct ArrayElementDeleter;

// BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>: the paths of one info.  src: PDB 1.10.155
struct NavmeshInfoPathArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTArray<BSTArray<BSNavmeshInfo const*>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct NavmeshInfoPathList : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>: the info to path index
// map that follows the path list.  Only its address is needed here.  src: PDB 1.10.155
struct NavmeshInfoIndexMap {
    unsigned char abStorage[0x30];
};

// BSPrecomputedNavmeshInfoPathMap  src: PDB 1.10.155
struct BSPrecomputedNavmeshInfoPathMap {
    NavmeshInfoPathList AllPaths;        // 0x00
    NavmeshInfoIndexMap InfoToIndexMap;  // 0x18
};

// BSTArrayHeapAllocator::Deallocate  src: PDB 1.10.155
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* apAllocator);
// BSTArray<T, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<T>>  src: PDB 1.10.155
extern "C" void FUN_142516560(NavmeshInfoPathList* apArray, ArrayElementDeleter* apDeleter);
// BSTArray<T, BSTArrayHeapAllocator>::SetSize  src: PDB 1.10.155
extern "C" void FUN_142518120(NavmeshInfoPathList* apArray, unsigned int auiSize);
// BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>::Read  src: PDB 1.10.155
extern "C" void FUN_142517900(BSPathingStreamRead* apStream, NavmeshInfoPathArray** apPath);
// BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>>::Read  src: PDB 1.10.155
extern "C" bool FUN_142517b30(BSPathingStreamRead* apStream, NavmeshInfoIndexMap* apMap);

bool FUN_1425157c0(BSPrecomputedNavmeshInfoPathMap* self, BSPathingStreamRead* arStream)
{
    {
        unsigned int uiCount;

        FUN_142516560(&self->AllPaths, (ArrayElementDeleter*)&uiCount);

        unsigned int uiIndex = 0;
        if (self->AllPaths.data != nullptr) {
            FUN_141b111f0(&self->AllPaths);
            self->AllPaths.size = 0;
        }

        arStream->vtable->DoRead_5(arStream, &uiCount);
        FUN_142518120(&self->AllPaths, uiCount);

        for (uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
            FUN_142517900(arStream, (NavmeshInfoPathArray**)self->AllPaths.data + uiIndex);
        }
    }

    return FUN_142517b30(arStream, &self->InfoToIndexMap);
}
}   // namespace f4m_1425157c0

// @f4 0x142515e90
namespace f4m_142515e90 {
class BSNavmeshInfo;
class Door {
public:
    virtual ~Door();
    long refs;
};
struct DoorPtr {
    Door* ptr;
    DoorPtr() : ptr(0) {}
    DoorPtr(const DoorPtr& other) : ptr(other.ptr) {
        if (other.ptr) _InterlockedIncrement(&other.ptr->refs);
    }
    ~DoorPtr() throw() { Door* door = ptr; if (door && !_InterlockedDecrement(&door->refs)) delete door; }
};
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    unsigned capacity;
};
extern void FUN_141b114b0(BSScrapArrayAllocator*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern const void *DAT_142c49db8[], *DAT_142c496c8[];
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern unsigned FUN_141b10d80(BSTArrayBase*, ScrapFunctor&, unsigned, unsigned) throw();
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
    const T& operator[](unsigned i) const { return Data()[i]; }
    __forceinline unsigned Grow() {
        unsigned cap = this->capacity;
        ScrapFunctor f = {DAT_142c49db8, this};
        unsigned i = FUN_141b10d80(this, f, cap, sizeof(T));
        f.vtable = DAT_142c496c8;
        return i;
    }
    __forceinline void Add(const T& value) {
        unsigned i = Grow();
        if (i != ~0u) new (Data() + i) T(value);
    }
    __forceinline void Add() {
        unsigned i = Grow();
        new (Data() + i) T();
    }
    __forceinline ~BSTArray() throw() {
        T* p = Data();
        if (p) {
            for (unsigned i = 0, n = size; i < n; ++i, ++p) p->~T();
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};
struct BSScrapNavmeshInfoPath {
    BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator> meshes;
    BSTArray<DoorPtr, BSScrapArrayAllocator> doors;
    BSScrapNavmeshInfoPath() throw();
};
extern bool FUN_1425158c0(const BSScrapNavmeshInfoPath&, BSScrapNavmeshInfoPath&) throw();
namespace BSPrecomputedNavmeshInfoPathUtils {
// src: PC_PDB_2019 0x142515e90
bool MergePaths(const BSScrapNavmeshInfoPath& arPathToStart,
                const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arPrecomputedPath,
                const BSScrapNavmeshInfoPath& arPathToGoal,
                BSScrapNavmeshInfoPath& arOutPath) {
    BSScrapNavmeshInfoPath pathFromGoal;
    bool success = FUN_1425158c0(arPathToGoal, pathFromGoal);
    if (success) {
        unsigned startEnd = arPathToStart.meshes.size;
        unsigned middleBegin = 0, middleEnd = arPrecomputedPath.size;
        unsigned goalBegin = 0, goalEnd = pathFromGoal.meshes.size;
        while (middleBegin < middleEnd && startEnd && arPrecomputedPath[middleBegin] == arPathToStart.meshes[startEnd - 1]) {
            ++middleBegin;
            --startEnd;
        }
        --middleBegin;
        while (middleEnd > middleBegin && goalBegin < goalEnd && arPrecomputedPath[middleEnd - 1] == pathFromGoal.meshes[goalBegin]) {
            ++goalBegin;
            --middleEnd;
        }
        --goalBegin;
        for (unsigned i = 0; i < startEnd; ++i) {
            arOutPath.meshes.Add(arPathToStart.meshes[i]);
            arOutPath.doors.Add(arPathToStart.doors[i]);
        }
        for (unsigned i = middleBegin; i < middleEnd; ++i) {
            arOutPath.meshes.Add(arPrecomputedPath[i]);
            arOutPath.doors.Add();
        }
        for (unsigned i = goalBegin; i < goalEnd - 1; ++i) {
            arOutPath.meshes.Add(pathFromGoal.meshes[i]);
            arOutPath.doors.Add(pathFromGoal.doors[i]);
        }
        arOutPath.meshes.Add(pathFromGoal.meshes[goalEnd - 1]);
    }
    return success;
}
}
}   // namespace f4m_142515e90
