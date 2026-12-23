// src/f4staging/f4blk_140850000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140856050
namespace f4m_140856050 {
extern "C" {
    float FUN_1410b6b10(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* FUN_140856050(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = FUN_1410b6b10(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_140856050

// @f4 0x140856080
namespace f4m_140856080 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_140856080 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_140856080 {
    float value;     // 00
    uint32_t extra;  // 04
};

float FUN_1410b6a90(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_140856080* FUN_140856080(FloatResult_140856080* result, void* const* first, const DataHolder_140856080* second)
{
    float value = FUN_1410b6a90(*first, second->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_140856080

// @f4 0x1408560b0
namespace f4m_1408560b0 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_1408560b0 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_1408560b0 {
    float value;     // 00
    uint32_t extra;  // 04
};

float FUN_1410b6a90(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_1408560b0* FUN_1408560b0(FloatResult_1408560b0* result, const DataHolder_1408560b0* first, const DataHolder_1408560b0* second)
{
    float value = FUN_1410b6a90(first->data, second->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_1408560b0

// @f4 0x1408560e0
namespace f4m_1408560e0 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder_1408560e0 {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult_1408560e0 {
    float value;     // 00
    uint32_t extra;  // 04
};

float FUN_1410b6b10(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult_1408560e0* FUN_1408560e0(FloatResult_1408560e0* result, const DataHolder_1408560e0* first, void* second)
{
    float value = FUN_1410b6b10(first->data, second);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace f4m_1408560e0

// @f4 0x1408561b0
namespace f4m_1408561b0 {
extern void FUN_140856210(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b137e0(void* self, void* node);

void FUN_1408561b0(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_140856210(self, base + 0x8, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            FUN_141b137e0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_1408561b0

// @f4 0x140856210
namespace f4m_140856210 {
struct TreeEntry_140856210
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry_140856210 entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool_140856210
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void FUN_141b137e0(TreePool_140856210* pool, TreeNode* node);

void FUN_140856210(TreePool_140856210* pool, TreeNode** nodePtr, void* context, bool release)
{
	TreeNode* node = *nodePtr;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				FUN_140856210(pool, child, context, release);
				++child;
			} while (--count);
			FUN_140856210(pool, child, context, release);
		}
		if (release)
		{
			FUN_141b137e0(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*nodePtr = 0;
}
}   // namespace f4m_140856210

// @f4 0x140856300
namespace f4m_140856300 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = FUN_1410b6b10(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_140856300(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_140856300

// @f4 0x140856510
namespace f4m_140856510 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(const unsigned &handle, Actor *&reference);

template <unsigned A, unsigned B> struct BSUntypedPointerHandle {
  unsigned handle;
};
template <class T, class H> struct BSPointerHandle : H {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> HandleList;

struct HandleIterator {
  ActorHandle *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

template <>
class BSTArray<ActorHandle, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ActorHandle *entries() const { return static_cast<ActorHandle *>(data); }
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.size ? 0 : list.entries() + index;
}
enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = FUN_1410b6b10(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(const ActorHandle &entry, bool &remove) const {
    ResolvedActor owner(entry.handle);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: PC_PDB_2019 0x140856510
template <>
void HandleList::ConditionalRemove<ProximityVisitor>(
    const ProximityVisitor &visit, bool unordered) {
  HandleList &list = *this;
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.size - moved;
        list.MoveItems(list.entries(), index, source, moved,
                             sizeof(ActorHandle));
        --list.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.size == 1) {
          if (list.entries())
            list.size = 0;
        } else {
          unsigned remaining = list.size - index - 1;
          list.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(ActorHandle));
          --list.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_140856510

// @f4 0x140856880
namespace f4m_140856880 {
struct ScatterTableEntry140856880
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140856880* next;
};

struct ScatterTable140856880
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140856880* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140856880(ScatterTable140856880* table, ScatterTableEntry140856880* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140856880* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140856880* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140856880* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140856880

// @f4 0x140856990
namespace f4m_140856990 {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

typedef BSTTuple<float, BSTTuple<unsigned, bool>> MovementEntry;

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x140856990
void BSTArray<MovementEntry, BSScrapArrayAllocator>::ConstructItems<const MovementEntry&>(unsigned aiStartIndex, unsigned aiCount, const MovementEntry& aP0)
{
    MovementEntry* next = static_cast<MovementEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementEntry(aP0);
}
}   // namespace f4m_140856990

// @f4 0x140856ae0
namespace f4m_140856ae0 {
// src: PC_PDB_2019 0x140856ae0
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::ConstructItems<CombatNavmeshSearchNode const&>
// (Game/AI/Combat/CombatBehaviorChargingMovement.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle) {}
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template <class T>
struct CombatFlagsT {
    T value;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::ConstructItems<const CombatNavmeshSearchNode&>(unsigned int, unsigned int, const CombatNavmeshSearchNode&);
}   // namespace f4m_140856ae0

// @f4 0x140856cd0
namespace f4m_140856cd0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern float DAT_14371ffd0;

class CombatProblematicTargets {
public:
    class Target {
        ObjectRefHandle target;
        float time;
    public:
        Target(const ObjectRefHandle& handle) : target(handle), time(DAT_14371ffd0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140856cd0
void BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::ConstructItems<ObjectRefHandle>(
    unsigned aiStartIndex, unsigned aiCount, ObjectRefHandle aP0)
{
    CombatProblematicTargets::Target* next = static_cast<CombatProblematicTargets::Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatProblematicTargets::Target(aP0);
}
}   // namespace f4m_140856cd0

// @f4 0x140856db0
namespace f4m_140856db0 {
class ScrapHeap;
class NavMesh;

struct TriangleRef {
    NavMesh* mesh;
    unsigned short triangle;

    TriangleRef(const TriangleRef& other) : mesh(other.mesh), triangle(other.triangle) {}
};

struct PathPoint {
    float x, y, z;

    PathPoint(const PathPoint& other) : x(other.x), y(other.y), z(other.z) {}
};

struct TrianglePoint {
    TriangleRef face;
    PathPoint position;
};

struct PathLocation {
    TrianglePoint point;
    float distance;
    unsigned short index;
    unsigned char flags;
    unsigned char kind;
};

struct PathLink {
    TriangleRef face;
    unsigned index;
};

struct PathEntry {
    PathLocation location;
    PathLink link;

    PathEntry(const PathLocation& location, const PathLink& link) : location(location), link(link) {}
};

struct PathStorage {
    ScrapHeap* heap;
    PathEntry* entries;
};

void FUN_140856db0(PathStorage* storage, unsigned first, unsigned count, const PathLocation& location,
                   const PathLink& link)
{
    PathEntry* next = storage->entries + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) PathEntry(location, link);
}
}   // namespace f4m_140856db0
