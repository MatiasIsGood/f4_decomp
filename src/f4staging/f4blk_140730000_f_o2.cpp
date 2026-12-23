// src/f4staging/f4blk_140730000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x14073f0e0
namespace f4m_14073f0e0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_1424acdf0(unsigned __int64);
void FUN_14073f110(unsigned __int64);

void FUN_14073f0e0(Object* apThis)
{
	unsigned __int64 r0 = FUN_1424acdf0(apThis->u0 + 0x28);
	FUN_14073f110(r0);
}
}   // namespace f4m_14073f0e0

// @f4 0x14073f110
namespace f4m_14073f110 {
class NavMeshInfo;
class BSNavmeshInfo;
class TESFile;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

// src: RTTI and partial virtual interface inferred from form operations.
class TESForm {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(TESForm*);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool, void*);
    virtual bool AddChange(int);
    virtual void RemoveChange(int);
    virtual bool CheckSaveGame(void*);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual void GetRevertBuffer() const;
    virtual void GetGameType() const;
    virtual void GetFormType() const;
    virtual void GetFormDetailedString(char*, uint32_t) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable() const;
    virtual bool IsHeadingMarker() const;
    virtual bool GetDangerous() const;
    virtual bool GetObstacle() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetKnown(bool);
    virtual void SetRandomAnim(bool);
    virtual void SetPlayable(bool);
    virtual void SetDangerous(bool);
    virtual void SetObstacle(bool);
    virtual void SetOnLocalMap(bool);
    virtual void SetDelete(bool);
    virtual bool GetAltered() const;
    virtual bool GetDeleted() const;
    virtual void UnidentifiedFormOperation();
    virtual void SetAltered(bool);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t editorFormFlags;
};

// src: class layout in the symbols of the development build.
class TESChildCell {
public:
    virtual void* GetParentCell() const;
};

// src: reasoned from the element stride and destination mesh ID.
struct BSNavmeshExtraEdgeInfo {
    uint16_t triangleIndex;
    uint16_t edgeIndex;
    uint32_t meshID;
    uint16_t targetTriangleIndex;
    uint16_t flags;
};

// src: RTTI and the extra edge array accessed by portal maintenance.
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    volatile long refCount;
    BSTArrayHeapAllocator vertices;
    BSTArrayBase vertexCount;
    BSTArrayHeapAllocator triangles;
    BSTArrayBase triangleCount;
    BSTArrayHeapAllocator extraEdgeInfo;
    BSTArrayBase extraEdgeInfoCount;

    void DeleteExtraEdgeInfo(uint16_t index);
};

// src: PC_PDB_2019 0x14073f110
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    static void FixPortalsFromNavMeshDeletion(NavMeshInfo* apNavmeshInfo);
};

// src: development symbols and the two kinds of adjacency storage.
class BSNavmeshInfo {
public:
    uint32_t meshID;
    uint32_t flags;
    uint32_t parentID;
    uint32_t cellID;
    uint32_t location;
    uint32_t pathingFlags;
    uint32_t* staticAdjacentMeshes;
    BSTArrayHeapAllocator dynamicAdjacentMeshes;
    BSTArrayBase dynamicAdjacentMeshCount;
    uint32_t precomputedPathFlags;
    uint16_t islandCount;
    uint16_t staticAdjacentMeshCount;
    BSNavmesh* navmesh;

    uint16_t GetAdjacentMeshCount() const
    {
        return static_cast<uint16_t>(staticAdjacentMeshCount + dynamicAdjacentMeshCount.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t index) const
    {
        uint32_t meshID = 0;
        if (index < staticAdjacentMeshCount) {
            if (staticAdjacentMeshes)
                meshID = staticAdjacentMeshes[index];
        } else {
            index -= staticAdjacentMeshCount;
            if (index < dynamicAdjacentMeshCount.size)
                meshID = static_cast<uint32_t*>(dynamicAdjacentMeshes.data)[index];
        }
        return meshID;
    }

    void RemoveAdjacentMeshByIndex(uint16_t index);
};

// src: PC_PDB_2019 0x14073f110
class NavMeshInfo : public BSNavmeshInfo {};

void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

// src: the connected info array uses the shared heap allocator and count.
class ConnectedNavmeshInfos : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Initialize()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }

    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    BSNavmeshInfo* operator[](uint32_t index) const
    {
        return static_cast<BSNavmeshInfo**>(data)[index];
    }
};

// src: RTTI and the map's virtual lookup and collection operations.
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(uint32_t meshID);
    virtual BSNavmeshInfo* GetNavMeshInfo(uint32_t meshID);
    virtual void GetAllNavMeshInfo(ConnectedNavmeshInfos* infos);
};

// src: RTTI for the two bases.
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {};

// src: development symbols for the map and form lookups.
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

class Pathing {
public:
    TESForm* GetFormByNumericID(uint32_t meshID) const;
};

extern TES* DAT_145aa4288;
extern Pathing* DAT_1458cd038;
extern BSNavmeshInfoMap* DAT_145a05f90;

// src: intrusive ownership inferred from the reference count operations.
template <class T>
class NavmeshPtr {
public:
    explicit NavmeshPtr(BSNavmesh* base) : pointer(nullptr)
    {
        if (base) {
            T* ptr = static_cast<T*>(base);
            if (ptr) {
                _InterlockedIncrement(&ptr->refCount);
                pointer = ptr;
            }
        }
    }

    void Release()
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }

    NavmeshPtr& operator=(T* ptr)
    {
        if (ptr != pointer) {
            T* previous = pointer;
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            pointer = ptr;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x14073f110
void NavMesh::FixPortalsFromNavMeshDeletion(NavMeshInfo* apNavmeshInfo)
{
    if (!apNavmeshInfo)
        return;

    ConnectedNavmeshInfos connectedInfosA;
    connectedInfosA.Initialize();
    DAT_145aa4288->GetNavMeshInfoMap()->GetAllNavMeshInfo(&connectedInfosA);

    for (uint32_t infoIndex = 0; infoIndex < connectedInfosA.size; ++infoIndex) {
        BSNavmeshInfo* adjacentInfo = connectedInfosA[infoIndex];
        uint16_t adjacentIndex = 0;
        while (adjacentIndex < adjacentInfo->GetAdjacentMeshCount()) {
            BSNavmeshInfoMap* infoMap = DAT_145a05f90;
            uint32_t adjacentID = adjacentInfo->GetAdjacentMeshID(adjacentIndex);
            if (infoMap->GetNavMeshInfo(adjacentID) == apNavmeshInfo) {
                NavmeshPtr<NavMesh> adjacentMesh(adjacentInfo->navmesh);
                if (!adjacentInfo->navmesh) {
                    TESForm* form = DAT_1458cd038->GetFormByNumericID(adjacentInfo->meshID);
                    if (form)
                        adjacentMesh = dynamic_cast<NavMesh*>(form);
                }

                if (adjacentMesh.get()) {
                    adjacentMesh->SetAltered(true);
                    for (uint16_t edgeIndex = 0; edgeIndex < adjacentMesh->extraEdgeInfoCount.size; ++edgeIndex) {
                        if (static_cast<BSNavmeshExtraEdgeInfo*>(adjacentMesh->extraEdgeInfo.data)[edgeIndex].meshID ==
                            apNavmeshInfo->meshID) {
                            adjacentMesh->DeleteExtraEdgeInfo(edgeIndex);
                            --edgeIndex;
                        }
                    }
                }

                adjacentInfo->RemoveAdjacentMeshByIndex(adjacentIndex);
                adjacentMesh.Release();
            } else {
                ++adjacentIndex;
            }
        }
    }
    connectedInfosA.Destroy();
}
}   // namespace f4m_14073f110

// @f4 0x14073f3a0
namespace f4m_14073f3a0 {
struct Object;

struct Member208_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x208];
	Member208_Object k208;
};

extern unsigned __int64 DAT_1458cd038;
void FUN_14076c130(unsigned __int64, unsigned __int64, void*);

void FUN_14073f3a0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14076c130(DAT_1458cd038, auiArg1, &apThis->k208);
}
}   // namespace f4m_14073f3a0

// @f4 0x14073f3c0
namespace f4m_14073f3c0 {
struct Handle_14073f3c0
{
    virtual void Release(int flags) {}
    long refCount;
};

struct RefObject_14073f3c0
{
    virtual void Release(int flags) {}
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct SourceObject_14073f3c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Handle_14073f3c0 handle;
};

bool FUN_1424af100(Handle_14073f3c0* source, void* arg2, void* arg3, Handle_14073f3c0** out, void* arg5, void* arg6);

static inline RefObject_14073f3c0* objectFromHandle_14073f3c0(Handle_14073f3c0* handle)
{
    return reinterpret_cast<RefObject_14073f3c0*>(reinterpret_cast<char*>(handle) - 0x28);
}

bool FUN_14073f3c0(SourceObject_14073f3c0* source, void* arg2, void* arg3, RefObject_14073f3c0** dest, void* arg5, void* arg6)
{
    Handle_14073f3c0* handle = 0;
    bool found = FUN_1424af100(&source->handle, arg2, arg3, &handle, arg5, arg6);

    RefObject_14073f3c0* newObject = 0;
    if (handle)
        newObject = objectFromHandle_14073f3c0(handle);

    RefObject_14073f3c0* oldObject = *dest;
    if (newObject != oldObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);

        *dest = newObject;

        if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->Release(1);
    }

    Handle_14073f3c0* released = handle;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->Release(1);

    return found;
}
}   // namespace f4m_14073f3c0

// @f4 0x14073f4a0
namespace f4m_14073f4a0 {
class NavMesh;

extern bool FUN_1407435a0(const void* self, void* arDestArray);  // BSTArray<BSNavmeshVertex>::CopyTo
extern bool FUN_140743280(const void* self, void* arDestArray);  // BSTArray<BSNavmeshTriangle>::CopyTo
extern bool FUN_140743100(const void* self, void* arDestArray);  // BSTArray<BSNavmeshEdgeExtraInfo>::CopyTo
extern bool FUN_140743be0(const void* self, void* arDestArray);  // BSTArray<BSNavmeshCoverEdge>::CopyTo
extern void FUN_140742d80(const void* self, void* arRhs);        // BSTHashMap<uint16_t, uint16_t>::CopyTo
extern void FUN_14250ce80(const void* self, void* apGrid);       // BSNavmeshGrid::CopyTo
extern bool FUN_140743a00(const void* self, void* arDestArray);  // BSTArray<NiPointer<BSNavmeshObstacleUndoData>>::CopyTo
extern bool FUN_140742f60(const void* self, void* arDestArray);  // BSTArray<BSNavmeshClosedDoorInfo>::CopyTo
extern bool FUN_140743700(const void* self, void* arDestArray);  // BSTArray<BSNavmeshWaypoint>::CopyTo
extern bool FUN_140743400(const void* self, void* arDestArray);  // BSTArray<BSNavmeshTriangleDoorPortal>::CopyTo
extern void FUN_140742ec0(const void* self, void* arRhs);        // BSTSet<uint32_t>::CopyTo
extern void FUN_140742e20(const void* self, void* arRhs);        // BSTHashMap<uint32_t, uint32_t>::CopyTo
extern bool FUN_1407438a0(const void* self, void* arDestArray);  // BSTArray<BSNavmesh::DisabledLink>::CopyTo


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* p = rhs.pObject;
        T* old = pObject;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            pObject = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long refCount;
};

class BSNavmeshInfo : public BSIntrusiveRefCounted {};

struct BSTArrayStorage : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

struct BSTScatterTableStorage {
    uint64_t pad00;
    uint8_t pad08[0x28];
};

struct PrecutEntry {
    uint32_t key;
    void* value;  // BSTArray<uint16_t>*
    PrecutEntry* next;
};

struct PrecutIterator {
    PrecutEntry* cur;
    PrecutEntry* limit;
};

struct PrecutMap {
    __forceinline PrecutIterator Begin() const {
        PrecutIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = entries;
            bool found = false;
            while (!found && it.cur < it.limit) {
                if (it.cur->next) found = true; else ++it.cur;
            }
        }
        return it;
    }

    __forceinline PrecutIterator End() const {
        PrecutIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = it.limit;
        }
        return it;
    }

    template <class F>
    __forceinline void ForEach(F& f) const {
        int result = 1;
        PrecutIterator it = Begin();
        PrecutIterator end = End();
        while (it.cur != end.cur && result == 1) {
            result = f(it.cur->key, it.cur->value);
            do {
                ++it.cur;
            } while (it.cur < it.limit && !it.cur->next);
        }
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* allocator;
    PrecutEntry* entries;
};

struct CopyPrecutsFunctor;
extern int FUN_1407421b0(const CopyPrecutsFunctor* self, uint32_t key, void* pArray);  // lambda in NavMesh::MakeCopy

struct CopyPrecutsFunctor {
    BSTSmartPointer<NavMesh>* pDest;
    int operator()(uint32_t key, void* pArray) const { return FUN_1407421b0(this, key, pArray); }
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    void ClearPrecuts();

    uint64_t pad08;
    BSTArrayStorage vertices;          // 0x38
    BSTArrayStorage triangles;         // 0x50
    BSTArrayStorage edgeExtraInfo;     // 0x68
    BSTArrayStorage doorPortals;       // 0x80
    BSTArrayStorage closedDoors;       // 0x98
    BSTArrayStorage coverEdges;        // 0xb0
    uint8_t coverEdgeMap[0x30];        // 0xc8
    uint8_t navmeshGrid[0x30];         // 0xf8
    BSTArrayStorage obstacleUndoData;  // 0x128
    uint8_t pad140[0x20];
    PrecutMap precutMap;               // 0x160
    uint8_t triangleSet[0x30];         // 0x190
    uint8_t triangleMap[0x30];         // 0x1c0
    BSTArrayStorage disabledLinks;     // 0x1f0
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void MakeCopy(BSTSmartPointer<NavMesh>& spDestNavMesh) const;

    BSTSmartPointer<BSNavmeshInfo> spNavmeshInfo;  // 0x208
    uint64_t pad210;
    BSTArrayStorage waypoints;                     // 0x218
};

// src: PC_PDB_2019 0x14073f4a0
void NavMesh::MakeCopy(BSTSmartPointer<NavMesh>& spDestNavMesh) const
{
    spDestNavMesh->spNavmeshInfo = spNavmeshInfo;
    FUN_1407435a0(&vertices, &spDestNavMesh->vertices);
    FUN_140743280(&triangles, &spDestNavMesh->triangles);
    FUN_140743100(&edgeExtraInfo, &spDestNavMesh->edgeExtraInfo);
    FUN_140743be0(&coverEdges, &spDestNavMesh->coverEdges);
    FUN_140742d80(&coverEdgeMap, &spDestNavMesh->coverEdgeMap);
    FUN_14250ce80(&navmeshGrid, &spDestNavMesh->navmeshGrid);
    FUN_140743a00(&obstacleUndoData, &spDestNavMesh->obstacleUndoData);
    FUN_140742f60(&closedDoors, &spDestNavMesh->closedDoors);
    FUN_140743700(&waypoints, &spDestNavMesh->waypoints);
    FUN_140743400(&doorPortals, &spDestNavMesh->doorPortals);
    FUN_140742ec0(&triangleSet, &spDestNavMesh->triangleSet);
    FUN_140742e20(&triangleMap, &spDestNavMesh->triangleMap);
    FUN_1407438a0(&disabledLinks, &spDestNavMesh->disabledLinks);
    spDestNavMesh->ClearPrecuts();
    CopyPrecutsFunctor functor = { &spDestNavMesh };
    precutMap.ForEach(functor);
}
}   // namespace f4m_14073f4a0

// @f4 0x14073f6b0
namespace f4m_14073f6b0 {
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
    typedef V ValueType;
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
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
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

// @f4-second-body 0x140744980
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

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }
    E& operator*() const { return *entry; }

    unsigned short GetKey() const { return entry->first; }
    typename E::ValueType& GetItem() const { return entry->second; }

    E* entry;
    E* last;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const
    {
        return iterator(this->entries, this->size);
    }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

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
    typedef BSTScatterTableIterator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> > iterator;

    iterator begin() const { return table.begin(); }
    iterator end() const { return table.end(); }

    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshObstacleData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& other);

    T* m_pObject;
};

class NavMesh;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

typedef BSTHashMap<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ObstacleMap;

class BSNavmeshObstacleInfo {
public:
    ObstacleMap Map;
};

class NavMesh {
public:
    void MakeCopy(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const;
    void MakeCopyForObstacle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const;

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSNavmeshObstacleInfo* pObstacles;
};

// src: PC_PDB_2019 0x14073f6b0
void NavMesh::MakeCopyForObstacle(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spDestNavMesh) const
{
    MakeCopy(spDestNavMesh);
    BSNavmeshObstacleInfo* pinfo = pObstacles;
    // Q14: the copy loop works through a local reference to the destination.
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& spdest = spDestNavMesh;
    for (ObstacleMap::iterator iter = pinfo->Map.begin(), iterEnd = pinfo->Map.end(); iter != iterEnd; ++iter)
        spdest->pObstacles->Map.SetAt(iter.GetKey(), iter.GetItem());
}
}   // namespace f4m_14073f6b0

// @f4 0x14073f800
namespace f4m_14073f800 {
struct Item;

// src: reasoned name
struct Part {
    char unknown000[1];
};

struct Object {
    char unknown000[0x28];
    Part second;
    char unknown029[0xf];
    Part first;

    void FUN_14073f800(Item* item);
};

void FUN_140744120(Part* part, Item** item);
void FUN_1424b09f0(Part* part);

// Adds the item, then updates.
void Object::FUN_14073f800(Item* item)
{
    { Item* added = item; FUN_140744120(&first, &added); } FUN_1424b09f0(&second);
}
}   // namespace f4m_14073f800
