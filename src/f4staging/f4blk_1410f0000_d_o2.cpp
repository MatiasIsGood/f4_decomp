// src/f4staging/f4blk_1410f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1410fd040
namespace f4m_1410fd040 {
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
void FUN_1410fd040(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_1410fd040

// @f4 0x1410fd250
namespace f4m_1410fd250 {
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
void FUN_1410fd250(HandleList &list, const ProximityVisitor<0x40> &visit,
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
}   // namespace f4m_1410fd250

// @f4 0x1410fd660
namespace f4m_1410fd660 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1410fd660;

struct Flags_FUN_1410fd660
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1410fd660
{
	void* slots[21];
	void (*Setup)(Made_FUN_1410fd660* self, Flags_FUN_1410fd660 flags); // 0xA8
};

struct Made_FUN_1410fd660
{
	MadeVtbl_FUN_1410fd660* vtbl;
};

struct Counted_FUN_1410fd660
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1410fd660
{
	uint8_t pad00[0x40];
	Counted_FUN_1410fd660* counted; // 0x40
};

struct Source_FUN_1410fd660
{
	uint8_t pad00[0x328];
	Holder_FUN_1410fd660* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1410fd660* source, Flags_FUN_1410fd660 flags);
bool FUN_1411f96f0(Source_FUN_1410fd660* source, Flags_FUN_1410fd660 flags);
bool FUN_1403f4d70(Source_FUN_1410fd660* source);
Made_FUN_1410fd660* FUN_1410feda0(void* memory, Source_FUN_1410fd660* source, void* target, void* extra, Flags_FUN_1410fd660 flags);
Made_FUN_1410fd660* FUN_1410ff080(void* memory, Source_FUN_1410fd660* source, void* target, void* extra, Flags_FUN_1410fd660 flags);
Made_FUN_1410fd660* FUN_1410fef10(void* memory, Source_FUN_1410fd660* source, void* target, void* extra, Flags_FUN_1410fd660 flags);
Made_FUN_1410fd660* FUN_1410ff1f0(void* memory, Source_FUN_1410fd660* source, void* target, void* extra, Flags_FUN_1410fd660 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1410fd660* FUN_1410fd660(Source_FUN_1410fd660* source, void* target, void* extra, Flags_FUN_1410fd660 flags)
{
	Made_FUN_1410fd660* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x160);
			made = memory ? FUN_1410feda0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_1410ff080(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x128);
			made = memory ? FUN_1410fef10(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_1410ff1f0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1410fd660

// @f4 0x1410fd840
namespace f4m_1410fd840 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1410fd840;

struct Flags_FUN_1410fd840
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1410fd840
{
	void* slots[21];
	void (*Setup)(Made_FUN_1410fd840* self, Flags_FUN_1410fd840 flags); // 0xA8
};

struct Made_FUN_1410fd840
{
	MadeVtbl_FUN_1410fd840* vtbl;
};

struct Counted_FUN_1410fd840
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1410fd840
{
	uint8_t pad00[0x40];
	Counted_FUN_1410fd840* counted; // 0x40
};

struct Source_FUN_1410fd840
{
	uint8_t pad00[0x328];
	Holder_FUN_1410fd840* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1410fd840* source, Flags_FUN_1410fd840 flags);
bool FUN_1411f96f0(Source_FUN_1410fd840* source, Flags_FUN_1410fd840 flags);
bool FUN_1403f4d70(Source_FUN_1410fd840* source);
Made_FUN_1410fd840* FUN_1410fee70(void* memory, Source_FUN_1410fd840* source, void* target, void* extra, Flags_FUN_1410fd840 flags);
Made_FUN_1410fd840* FUN_1410ff150(void* memory, Source_FUN_1410fd840* source, void* target, void* extra, Flags_FUN_1410fd840 flags);
Made_FUN_1410fd840* FUN_1410fefe0(void* memory, Source_FUN_1410fd840* source, void* target, void* extra, Flags_FUN_1410fd840 flags);
Made_FUN_1410fd840* FUN_1410ff2a0(void* memory, Source_FUN_1410fd840* source, void* target, void* extra, Flags_FUN_1410fd840 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1410fd840* FUN_1410fd840(Source_FUN_1410fd840* source, void* target, void* extra, Flags_FUN_1410fd840 flags)
{
	Made_FUN_1410fd840* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_1410fee70(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_1410ff150(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_1410fefe0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? FUN_1410ff2a0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1410fd840

// @f4 0x1410fda20
namespace f4m_1410fda20 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d69f78;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool clear);
void FUN_1410cb900(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* FUN_1410fda20(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d69f78;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410fda20

// @f4 0x1410fdab0
namespace f4m_1410fdab0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextCloseMovement;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Create();
}   // namespace f4m_1410fdab0

// @f4 0x1410fdb30
namespace f4m_1410fdb30 {
// src: PC_PDB_2019 0x1410fdb30 (declaration types; members are read and written at byte offsets)

uint64_t FUN_1410fd660(uint8_t*, uint8_t*, uint8_t*, uint64_t);

uint8_t* FUN_1410fdb30(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint64_t a4)
{
    uint64_t l58[10];
    uint64_t v0;
    float t0;
    float t1;
    uint64_t t2;
    float t3;
    uint16_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    int32_t r8;
    uint64_t t9;
    int32_t r10;
    t0 = *(float*)(a1 + 0x18);
    t1 = *(float*)(a1 + 0x1c);
    *(uint64_t*)((uint8_t*)l58 + 0x8) = *(uint64_t*)(a1);
    t2 = *(uint64_t*)(a1 + 0x8);
    *(float*)((uint8_t*)l58 + 0x20) = t0;
    t3 = *(float*)(a1 + 0x20);
    *(float*)((uint8_t*)l58 + 0x24) = t1;
    *(uint64_t*)((uint8_t*)l58 + 0x10) = t2;
    t4 = *(uint16_t*)(a1 + 0x10);
    *(uint64_t*)((uint8_t*)l58) = (uint64_t)0;
    *(float*)((uint8_t*)l58 + 0x28) = t3;
    *(uint16_t*)((uint8_t*)l58 + 0x18) = (uint16_t)t4;
    t5 = *(uint64_t*)(a1 + 0x28);
    if ((t5 != (uint64_t)0)) {
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8));
        v0 = t5;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)((uint8_t*)l58 + 0x30) = v0;
    *(uint64_t*)((uint8_t*)l58 + 0x38) = *(uint64_t*)(a2);
    *(uint64_t*)((uint8_t*)l58 + 0x40) = *(uint64_t*)(a2 + 0x8);
    *(uint64_t*)((uint8_t*)l58 + 0x48) = *(uint64_t*)(a2 + 0x10);
    r6 = FUN_1410fd660(a0, ((uint8_t*)l58), a3, a4);
    t7 = *(uint64_t*)((uint8_t*)l58 + 0x30);
    if ((t7 != (uint64_t)0)) {
        r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
        if ((r8 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l58 + 0x30)) + 0x8))(*(uint64_t*)((uint8_t*)l58 + 0x30));
        }
    }
    t9 = *(uint64_t*)((uint8_t*)l58);
    if ((t9 != (uint64_t)0)) {
        r10 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
        if ((r10 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l58))))(*(uint64_t*)((uint8_t*)l58), 1);
        }
    }
    return (uint8_t*)r6;
}
}   // namespace f4m_1410fdb30

// @f4 0x1410fdc10
namespace f4m_1410fdc10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Flags_141140e80 {
    int64_t val;
};

struct RefObj_141140e80 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_141140e80 {
    RefObj_141140e80* ptr;
    SmartPtr_141140e80() : ptr(0) {}
    ~SmartPtr_141140e80() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_141140e80 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_141140e80 {
    RefObj2_141140e80* ptr;
    SmartPtr2_141140e80(const SmartPtr2_141140e80& o) {
        RefObj2_141140e80* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_141140e80() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStd_141140e80 {
    uint64_t u00;
    uint64_t u08;
    uint32_t f0;
    uint8_t f4;
    SearchStd_141140e80() : u00(0), u08(0), f0(0x10000), f4(0) {}
};

struct DestNone_141140e80 {
    DestNone_141140e80() {}
};

struct Goal_141140e80 {
    uint64_t u00;
    float f08, f0c, f10, f14;
    Goal_141140e80(const Goal_141140e80& o) : u00(o.u00), f08(o.f08), f0c(o.f0c), f10(o.f10), f14(o.f14) {}
};
struct Req_141140e80 {
    SmartPtr_141140e80 sp;
    Goal_141140e80 goal;
    SearchStd_141140e80 search;
    Req_141140e80(const Goal_141140e80& g, const SearchStd_141140e80& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_1410fd840(void* actor, const Req_141140e80& req, const DestNone_141140e80& dest, Flags_141140e80 flags);
// src: PC_PDB_2019 0x141140e80
void* FUN_1410fdc10(void* actor, const Goal_141140e80& goal, Flags_141140e80 flags) {
    Req_141140e80 req(goal, SearchStd_141140e80());
    return FUN_1410fd840(actor, req, DestNone_141140e80(), flags);
}
}   // namespace f4m_1410fdc10

// @f4 0x1410fdcb0
namespace f4m_1410fdcb0 {
struct RequestOwner;
struct Request;
struct Resource;

struct ResourceDispatch
{
    void (*Destroy)(Resource* resource, uint32_t deleteFlags);
};

struct Resource
{
    const ResourceDispatch* dispatch;
    long referenceCount;
};

struct Geometry
{
    const void* shape;
    float offsetX;
    float offsetY;
    float offsetZ;
    float scale;

    Geometry(const Geometry& source)
        : shape(source.shape), offsetX(source.offsetX), offsetY(source.offsetY),
          offsetZ(source.offsetZ), scale(source.scale)
    {
    }
};

struct RequestSources
{
    const void* primary;
    const void* secondary;
    const void* filter;
};

struct RequestInput
{
    Resource* resource;
    Geometry geometry;
    RequestSources sources;

    RequestInput(const Geometry& shape, const RequestSources& inputSources)
        : resource(0), geometry(shape), sources(inputSources)
    {
    }

    void Release()
    {
        if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
            resource->dispatch->Destroy(resource, 1);
    }
};

Request* FUN_1410fd840(RequestOwner* owner, RequestInput* input, uint64_t* scratch, void* options);

Request* FUN_1410fdcb0(RequestOwner* owner, const Geometry& geometry, const RequestSources& sources, void* options)
{
    RequestInput input(geometry, sources);
    uint64_t scratch;
    Request* request = FUN_1410fd840(owner, &input, &scratch, options);
    input.Release();
    return request;
}
}   // namespace f4m_1410fdcb0

// @f4 0x1410fdd50
namespace f4m_1410fdd50 {
class Actor;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

template <typename T>
class CombatFlagsT;

template <>
class CombatFlagsT<__int64>
{
public:
    __int64 Flags;
};

class CombatPathUtilities
{
public:
    template <typename TGoalPolicy, typename TSearchPolicy, typename TDestination>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoalPolicy& arGoalPolicy,
                                         const TSearchPolicy& arSearchPolicy,
                                         const TDestination& arDestination,
                                         CombatFlagsT<__int64> aParameters);
};

class NiRefObject_1410fdd50
{
public:
    virtual void DeleteThis(uint32_t free);

    volatile long refCount;
};

struct CombatPathingGoalPolicyRetreatData_1410fdd50
{
    uint64_t q00;
    float f08;
    float f0c;
    float f10;
    float f14;
};

struct CombatPathingSearchPolicyStandardData_1410fdd50
{
    uint64_t q00;
    uint64_t q08;
    uint64_t q10;
};

struct CombatPathRequestGeneric_1410fdd50
{
    CombatPathRequestGeneric_1410fdd50(const CombatPathingGoalPolicyRetreatData_1410fdd50& goal,
                                       const CombatPathingSearchPolicyStandardData_1410fdd50& search)
        : result(NULL)
    {
        goalData.q00 = goal.q00;
        goalData.f08 = goal.f08;
        goalData.f0c = goal.f0c;
        goalData.f10 = goal.f10;
        goalData.f14 = goal.f14;
        searchData.q00 = search.q00;
        searchData.q08 = search.q08;
        searchData.q10 = search.q10;
    }

    ~CombatPathRequestGeneric_1410fdd50()
    {
        if (result && _InterlockedDecrement(&result->refCount) == 0)
            result->DeleteThis(1);
    }

    NiRefObject_1410fdd50* result;
    CombatPathingGoalPolicyRetreatData_1410fdd50 goalData;
    CombatPathingSearchPolicyStandardData_1410fdd50 searchData;
};

CombatPath* FUN_1410fd840(Actor* owner, const CombatPathRequestGeneric_1410fdd50& request,
                          const CombatPathDestinationNone& destination, CombatFlagsT<__int64> parameters) throw();

// src: PC_PDB_2019 0x1410fdd50
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(
    Actor* apActor, const CombatPathingGoalPolicyRetreat& arGoalPolicy,
    const CombatPathingSearchPolicyStandard& arSearchPolicy,
    const CombatPathDestinationNone& arDestination,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric_1410fdd50 request(
        *reinterpret_cast<const CombatPathingGoalPolicyRetreatData_1410fdd50*>(&arGoalPolicy),
        *reinterpret_cast<const CombatPathingSearchPolicyStandardData_1410fdd50*>(&arSearchPolicy));
    return FUN_1410fd840(apActor, request, arDestination, aParameters);
}
}   // namespace f4m_1410fdd50

// @f4 0x1410fddf0
namespace f4m_1410fddf0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class ConditionalChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector> >::Create();
}   // namespace f4m_1410fddf0

// @f4 0x1410fde60
namespace f4m_1410fde60 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCircleDistant;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>::Create();
}   // namespace f4m_1410fde60

// @f4 0x1410fded0
namespace f4m_1410fded0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFallbackToRanged;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>::Create();
}   // namespace f4m_1410fded0

// @f4 0x1410fdf40
namespace f4m_1410fdf40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char DAT_142d69eb8;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* FUN_1410fdf40(const uint32_t* value)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d69eb8;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace f4m_1410fdf40

// @f4 0x1410fdfd0
namespace f4m_1410fdfd0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void FUN_1410fdfd0(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_1410fdfd0
