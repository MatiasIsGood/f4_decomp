// src/f4staging/f4blk_1410a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <type_traits>

// @f4 0x1410a1030
namespace f4m_1410a1030 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1410a2080(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1410a1030();
};

void BSTScatterTable::FUN_1410a1030() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1410a2080(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1410a1030

// @f4 0x1410a1160
namespace f4m_1410a1160 {
void FUN_1410a1160(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x18);
        base->size -= count;
    }
}
}   // namespace f4m_1410a1160

// @f4 0x1410a11d0
namespace f4m_1410a11d0 {
void FUN_1410a11d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1410a11d0

// @f4 0x1410a1230
namespace f4m_1410a1230 {
struct UnkMap_1410a1230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1410a1230
{
    uint64_t unk00;
    UnkMap_1410a1230 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1410973c0(UnkMap_1410a1230* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1410a1230(UnkOwner_1410a1230* a_this, const uint32_t* a_key)
{
    UnkMap_1410a1230* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1410973c0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1410a1230

// @f4 0x1410a1280
namespace f4m_1410a1280 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1410973c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1410a1280(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1410973c0(table, entries, count, key, &removed);
}
}   // namespace f4m_1410a1280

// @f4 0x1410a12a0
namespace f4m_1410a12a0 {
struct UnkMap_1410a12a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1410973c0(UnkMap_1410a12a0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1410a12a0(UnkMap_1410a12a0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1410973c0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1410a12a0

// @f4 0x1410a12f0
namespace f4m_1410a12f0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_1410a12f0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_1410a12f0

// @f4 0x1410a1350
namespace f4m_1410a1350 {
// src: reasoned name. Saves a combat pathing request member: the request goes through a PathingStreamSaveGame
// (vtable names from RTTI), then the follow-up data at +0x30 and the controller at +0x38 save themselves.

struct BGSSaveFormBuffer;

struct BSPathingRequest
{
    virtual void DeleteThis(unsigned int flags);
    volatile long refCount;
};

struct RequestPtr
{
    RequestPtr(BSPathingRequest* p) throw() : ptr(p) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
    ~RequestPtr() throw()
    {
        BSPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    BSPathingRequest* ptr;
};

struct __declspec(novtable) BSPathingStreamWrite
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void WriteRequest(const RequestPtr& request);
    void Write(const RequestPtr& request) throw() { WriteRequest(request); }
};

struct PathingStreamSaveGame;
PathingStreamSaveGame* FUN_140f3fe10(PathingStreamSaveGame* stream, BGSSaveFormBuffer* buffer) throw();
void FUN_140f3fe30(PathingStreamSaveGame* stream) throw();

struct __declspec(novtable) PathingStreamSaveGame : BSPathingStreamWrite
{
    PathingStreamSaveGame(BGSSaveFormBuffer* buffer) throw() { FUN_140f3fe10(this, buffer); }
    ~PathingStreamSaveGame() throw() { FUN_140f3fe30(this); }
    BGSSaveFormBuffer* buffer;
};

struct PathFollowData;
void FUN_14108bbf0(BGSSaveFormBuffer* buffer, PathFollowData* data);
struct PathController
{
    char unk00;
};
void FUN_1411ece80(PathController* controller, BGSSaveFormBuffer* buffer);

struct CombatPathRequestState
{
    void SaveGame(BGSSaveFormBuffer* buffer);

    BSPathingRequest* request;
    char unk08[0x30 - 0x08];
    PathFollowData* followData;
    PathController controller;
};

void CombatPathRequestState::SaveGame(BGSSaveFormBuffer* buffer)
{
    {
        PathingStreamSaveGame stream(buffer);
        stream.Write(RequestPtr(request));
    }
    FUN_14108bbf0(buffer, followData);
    FUN_1411ece80(&controller, buffer);
}
}   // namespace f4m_1410a1350

// @f4 0x1410a13e0
namespace f4m_1410a13e0 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_1410a1350(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1410a13e0(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_1410a1350(self + 272, arg);
    FUN_1411de330(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1410a13e0

// @f4 0x1410a14c0
namespace f4m_1410a14c0 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1410a1350(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1410a14c0(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1410a1350(self + 216, arg);
    FUN_1411de330(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1410a14c0

// @f4 0x1410a15a0
namespace f4m_1410a15a0 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_1410a1350(void* p, void* arg);
void FUN_1411de330(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1410a15a0(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_1410a1350(self + 184, arg);
    FUN_1411de330(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1410a15a0

// @f4 0x1410a1670
namespace f4m_1410a1670 {
struct SaveBuffer;
struct PathRegistry;
struct MemoryManager;
struct CombatPath;
struct TargetLocationRequest;
struct PathDestination;

struct SavedPath
{
    long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_14249c4f0(SavedPath* path);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct SavedPathPtr
{
    SavedPath* path;

    void Release()
    {
        SavedPath* retained = path;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        {
            FUN_14249c4f0(retained);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, retained, false);
        }
    }

};

struct PathSaveStream
{
    typedef void (*WritePath)(PathSaveStream*, SavedPathPtr*);
    static const size_t writeSavedPathSlot = 13;
    const WritePath* dispatch;
    SaveBuffer* buffer;
};

extern PathRegistry* DAT_145a5c770;

void FUN_1411dad90(CombatPath* path, SaveBuffer* buffer);
void FUN_1410a1350(TargetLocationRequest* request, SaveBuffer* buffer);
void FUN_1411de330(PathDestination* destination, SaveBuffer* buffer);
void FUN_140f3fe10(PathSaveStream* stream, SaveBuffer* buffer);
void FUN_140f3fe30(PathSaveStream* stream);
void FUN_1411decc0(PathRegistry* registry, CombatPath* path, SavedPathPtr* result);

struct CombatPath
{
    const void* dispatch;
    uint32_t references;
    uint32_t flags;
    uint32_t pathID;
    uint32_t status;
    std::aligned_storage<0x28, 8>::type basePathState;
    std::aligned_storage<0x40, 8>::type destinationState;
    uint64_t requestState;

    void FUN_1410a1670(SaveBuffer* buffer);
};

void CombatPath::FUN_1410a1670(SaveBuffer* buffer)
{
    FUN_1411dad90(this, buffer);
    FUN_1410a1350(reinterpret_cast<TargetLocationRequest*>(&requestState), buffer);
    FUN_1411de330(reinterpret_cast<PathDestination*>(&destinationState), buffer);

    if (status == 8)
    {
        PathSaveStream stream;
        FUN_140f3fe10(&stream, buffer);
        SavedPathPtr saved = { 0 };
        FUN_1411decc0(DAT_145a5c770, this, &saved);
        stream.dispatch[PathSaveStream::writeSavedPathSlot](&stream, &saved);
        saved.Release();
        FUN_140f3fe30(&stream);
    }
}
}   // namespace f4m_1410a1670

// @f4 0x1410a1740
namespace f4m_1410a1740 {
struct Object;

struct Member198_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	Member198_Object k198;
};

void FUN_1411ee360();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_1411ece80(void*, unsigned __int64);

void FUN_1410a1740(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411ee360();
	FUN_14108bbf0(auiArg1, apThis->u190);
	FUN_1411ece80(&apThis->k198, auiArg1);
}
}   // namespace f4m_1410a1740

// @f4 0x1410a1780
namespace f4m_1410a1780 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct Triangle {
  void *mesh;
  unsigned short index;
  Triangle(const Triangle &rhs) : mesh(rhs.mesh), index(rhs.index) {}
  bool operator==(const Triangle &rhs) const {
    return mesh == rhs.mesh && index == rhs.index;
  }
};
class CombatNavmeshSearchNode {
public:
  Triangle triangle;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
};
struct BSFastNavmeshEdgeHandle {
  Triangle triangle;
  unsigned edge;
};
template <class T> struct SearchArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  T &back() const { return (*this)[size - 1]; }
  void Clear() {
    if (data)
      size = 0;
  }
};
struct CombatTargetLocationData {
  char locationData[20];
  NiPoint3 position;
};
struct CombatTargetLocationSearch {
  char objectAndKeys[48];
  SearchArray<CombatTargetLocationData> GoalLocationArray;
  char targetState[36];
  unsigned uiGoalLocationIndex;
};
class CombatNavmeshSearch;
class CombatPathingRequest;
struct RequestOperations {
  void *beforeStart[9];
  bool (*StartSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
  bool (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
};
extern unsigned char DAT_145a5cfb4;
struct ShapeHeader {
  unsigned short id;
  unsigned char shape, flags;
  ShapeHeader() : id(0), shape(DAT_145a5cfb4), flags(0) {}
};
struct SearchSphere : ShapeHeader {
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &pos, float r) : center(pos), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct Collection;
extern int FUN_141097ef0(const Collection *, const ShapeVisitor &);
struct Collection {
  bool Check(const SearchSphere &s) const {
    ShapeVisitor visitor = {s};
    return FUN_141097ef0(this, visitor) == 1;
  }
};
struct CombatPathingSearchArea {
  char refData[16];
  Collection shapes;
  bool Check(const NiPoint3 &pos, float radius) const {
    return shapes.Check(SearchSphere(pos, radius));
  }
};
extern bool FUN_1411edd60(const CombatPathingRequest *, const NiPoint3 &,
                          float);
class CombatPathingRequest {
public:
  RequestOperations *methods;
  char pathingData[178];
  unsigned char searchFlags;
  char searchParameters[5];
  float actorRadius;
  char combatParameters[148];
  CombatPathingSearchArea *spSearchArea;
};
struct CombatPathBuilder {
  virtual ~CombatPathBuilder();
  virtual void Start();
  virtual void Update();
  virtual float GetGoalRadius() const;
};
class CombatNavmeshSearch {
public:
  enum STATE { Searching, Success, Failed };
  virtual STATE Search() = 0;
  char heapAndQueue[0x110];
  void *pLastSearchedNode;
  char timingAndConnections[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  void *pAlternateGoalNode;
  STATE eState;

protected:
  void SetupSearch();
  bool InProgress() const { return pLastSearchedNode != 0; }
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
  char goalPolicy[24];
  NiPoint3 position;
  CombatTargetLocationSearch *spTargetLocationSearch;
  NiPoint3 GetGoalLocation() const {
    if (spTargetLocationSearch)
      return spTargetLocationSearch
          ->GoalLocationArray[spTargetLocationSearch->uiGoalLocationIndex]
          .position;
    return position;
  }
};
class CombatPathingSearchPolicyStandard {
  char policy[24];
};
template <class T> class CombatPathingSearchPolicyTunnel : public T {
  char tunnel[8];
};
template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch,
                             public Goal,
                             public Policy {
public:
  STATE Search();
};
extern bool FUN_14085aeb0(CombatNavmeshSearch *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &, bool);
extern void FUN_140859f80(CombatNavmeshSearch *, const void *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &);
extern unsigned FUN_140868d40(SearchArray<CombatNavmeshSearchNode> *,
                              const CombatNavmeshSearchNode &);

// src: PC_PDB_2019 0x1410a1780
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                     CombatPathingSearchPolicyTunnel<
                         CombatPathingSearchPolicyStandard>>::Search() {
  if (eState != Failed) {
    STATE result = Failed;
    SetupSearch();
    bool started = InProgress();
    if (!started)
      started = spRequest->methods->StartSearch(spRequest, this);
    if (started) {
      if (FUN_14085aeb0(this, NodeArray, LinkArray,
                        (spRequest->searchFlags & 1) != 0))
        result = Success;
      else
        result = !InProgress() ? Failed : Searching;
      if (result == Failed && pAlternateGoalNode) {
        FUN_140859f80(this, pAlternateGoalNode, NodeArray, LinkArray);
        result = Success;
      }
      if (result == Success && NodeArray.size) {
        if (NodeArray.size == 2 && Triangle(NodeArray[0].triangle) ==
                                       Triangle(NodeArray.back().triangle))
          LinkArray.Clear();
        NiPoint3 goalLocation = GetGoalLocation();
        if (NodeArray.size == 1)
          FUN_140868d40(&NodeArray, NodeArray[0]);
        CombatPathingRequest *request = spRequest;
        float radius = pBuilder->GetGoalRadius();
        if ((!request->spSearchArea ||
             request->spSearchArea->Check(goalLocation,
                                          request->actorRadius)) &&
            !FUN_1411edd60(request, goalLocation, radius))
          NodeArray[NodeArray.size - 1].position = goalLocation;
        else
          result = Failed;
      }
    }
    eState = result;
  }
  if (eState != Searching && !spRequest->methods->FinishSearch(spRequest, this))
    eState = Failed;
  return eState;
}
}   // namespace f4m_1410a1780

// @f4 0x1410a1a70
namespace f4m_1410a1a70 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct Triangle {
  void *mesh;
  unsigned short index;
  Triangle(const Triangle &rhs) : mesh(rhs.mesh), index(rhs.index) {}
  bool operator==(const Triangle &rhs) const {
    return mesh == rhs.mesh && index == rhs.index;
  }
};
class CombatNavmeshSearchNode {
public:
  Triangle triangle;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
};
struct BSFastNavmeshEdgeHandle {
  Triangle triangle;
  unsigned edge;
};
template <class T> struct SearchArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  T &back() const { return (*this)[size - 1]; }
  void Clear() {
    if (data)
      size = 0;
  }
};
struct CombatTargetLocationData {
  char locationData[20];
  NiPoint3 position;
};
struct CombatTargetLocationSearch {
  char objectAndKeys[48];
  SearchArray<CombatTargetLocationData> GoalLocationArray;
  char targetState[36];
  unsigned uiGoalLocationIndex;
};
class CombatNavmeshSearch;
class CombatPathingRequest;
struct RequestOperations {
  void *beforeStart[9];
  bool (*StartSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
  bool (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
};
extern unsigned char DAT_145a5cfb4;
struct ShapeHeader {
  unsigned short id;
  unsigned char shape, flags;
  ShapeHeader() : id(0), shape(DAT_145a5cfb4), flags(0) {}
};
struct SearchSphere : ShapeHeader {
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &pos, float r) : center(pos), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct Collection;
extern int FUN_141097ef0(const Collection *, const ShapeVisitor &);
struct Collection {
  bool Check(const SearchSphere &s) const {
    ShapeVisitor visitor = {s};
    return FUN_141097ef0(this, visitor) == 1;
  }
};
struct CombatPathingSearchArea {
  char refData[16];
  Collection shapes;
  bool Check(const NiPoint3 &pos, float radius) const {
    return shapes.Check(SearchSphere(pos, radius));
  }
};
extern bool FUN_1411edd60(const CombatPathingRequest *, const NiPoint3 &,
                          float);
class CombatPathingRequest {
public:
  RequestOperations *methods;
  char pathingData[178];
  unsigned char searchFlags;
  char searchParameters[5];
  float actorRadius;
  char combatParameters[148];
  CombatPathingSearchArea *spSearchArea;
};
struct CombatPathBuilder {
  virtual ~CombatPathBuilder();
  virtual void Start();
  virtual void Update();
  virtual float GetGoalRadius() const;
};
class CombatNavmeshSearch {
public:
  enum STATE { Searching, Success, Failed };
  virtual STATE Search() = 0;
  char heapAndQueue[0x110];
  void *pLastSearchedNode;
  char timingAndConnections[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  void *pAlternateGoalNode;
  STATE eState;

protected:
  void SetupSearch();
  bool InProgress() const { return pLastSearchedNode != 0; }
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
  char goalPolicy[24];
  NiPoint3 position;
  CombatTargetLocationSearch *spTargetLocationSearch;
  NiPoint3 GetGoalLocation() const {
    if (spTargetLocationSearch)
      return spTargetLocationSearch
          ->GoalLocationArray[spTargetLocationSearch->uiGoalLocationIndex]
          .position;
    return position;
  }
};
class CombatPathingSearchPolicyStandard {
  char policy[24];
};
template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch,
                             public Goal,
                             public Policy {
public:
  STATE Search();
};
extern bool FUN_14085aeb0(CombatNavmeshSearch *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &, bool);
extern void FUN_140859f80(CombatNavmeshSearch *, const void *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &);
extern unsigned FUN_140868d40(SearchArray<CombatNavmeshSearchNode> *,
                              const CombatNavmeshSearchNode &);

// src: PC_PDB_2019 0x1410a1a70
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                     CombatPathingSearchPolicyStandard>::Search() {
  if (eState != Failed) {
    STATE result = Failed;
    SetupSearch();
    bool started = InProgress();
    if (!started)
      started = spRequest->methods->StartSearch(spRequest, this);
    if (started) {
      if (FUN_14085aeb0(this, NodeArray, LinkArray,
                        (spRequest->searchFlags & 1) != 0))
        result = Success;
      else
        result = !InProgress() ? Failed : Searching;
      if (result == Failed && pAlternateGoalNode) {
        FUN_140859f80(this, pAlternateGoalNode, NodeArray, LinkArray);
        result = Success;
      }
      if (result == Success && NodeArray.size) {
        if (NodeArray.size == 2 && Triangle(NodeArray[0].triangle) ==
                                       Triangle(NodeArray.back().triangle))
          LinkArray.Clear();
        NiPoint3 goalLocation = GetGoalLocation();
        if (NodeArray.size == 1)
          FUN_140868d40(&NodeArray, NodeArray[0]);
        CombatPathingRequest *request = spRequest;
        float radius = pBuilder->GetGoalRadius();
        if ((!request->spSearchArea ||
             request->spSearchArea->Check(goalLocation,
                                          request->actorRadius)) &&
            !FUN_1411edd60(request, goalLocation, radius))
          NodeArray[NodeArray.size - 1].position = goalLocation;
        else
          result = Failed;
      }
    }
    eState = result;
  }
  if (eState != Searching && !spRequest->methods->FinishSearch(spRequest, this))
    eState = Failed;
  return eState;
}
}   // namespace f4m_1410a1a70

// @f4 0x1410a1fb0
namespace f4m_1410a1fb0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1410a1fb0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1410a1fb0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1410a1fb0

// @f4 0x1410a1ff0
namespace f4m_1410a1ff0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1410a1ff0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1410a1ff0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1410a1ff0
