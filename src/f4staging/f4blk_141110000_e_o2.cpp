// src/f4staging/f4blk_141110000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14111e0b0
namespace f4m_14111e0b0 {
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
void FUN_14111e0b0(HandleList &list, const ProximityVisitor &visit,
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
}   // namespace f4m_14111e0b0

// @f4 0x14111e5c0
namespace f4m_14111e5c0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_14111e5c0;

struct Flags_FUN_14111e5c0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_14111e5c0
{
	void* slots[21];
	void (*Setup)(Made_FUN_14111e5c0* self, Flags_FUN_14111e5c0 flags); // 0xA8
};

struct Made_FUN_14111e5c0
{
	MadeVtbl_FUN_14111e5c0* vtbl;
};

struct Counted_FUN_14111e5c0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14111e5c0
{
	uint8_t pad00[0x40];
	Counted_FUN_14111e5c0* counted; // 0x40
};

struct Source_FUN_14111e5c0
{
	uint8_t pad00[0x328];
	Holder_FUN_14111e5c0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_14111e5c0* source, Flags_FUN_14111e5c0 flags);
bool FUN_1411f96f0(Source_FUN_14111e5c0* source, Flags_FUN_14111e5c0 flags);
bool FUN_1403f4d70(Source_FUN_14111e5c0* source);
Made_FUN_14111e5c0* FUN_141122890(void* memory, Source_FUN_14111e5c0* source, void* target, void* extra, Flags_FUN_14111e5c0 flags);
Made_FUN_14111e5c0* FUN_141123310(void* memory, Source_FUN_14111e5c0* source, void* target, void* extra, Flags_FUN_14111e5c0 flags);
Made_FUN_14111e5c0* FUN_141122dd0(void* memory, Source_FUN_14111e5c0* source, void* target, void* extra, Flags_FUN_14111e5c0 flags);
Made_FUN_14111e5c0* FUN_141123840(void* memory, Source_FUN_14111e5c0* source, void* target, void* extra, Flags_FUN_14111e5c0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_14111e5c0* FUN_14111e5c0(Source_FUN_14111e5c0* source, void* target, void* extra, Flags_FUN_14111e5c0 flags)
{
	Made_FUN_14111e5c0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x1A0);
			made = memory ? FUN_141122890(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x148);
			made = memory ? FUN_141123310(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x168);
			made = memory ? FUN_141122dd0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x110);
			made = memory ? FUN_141123840(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14111e5c0

// @f4 0x14111e7a0
namespace f4m_14111e7a0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_14111e7a0;

struct Flags_FUN_14111e7a0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_14111e7a0
{
	void* slots[21];
	void (*Setup)(Made_FUN_14111e7a0* self, Flags_FUN_14111e7a0 flags); // 0xA8
};

struct Made_FUN_14111e7a0
{
	MadeVtbl_FUN_14111e7a0* vtbl;
};

struct Counted_FUN_14111e7a0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14111e7a0
{
	uint8_t pad00[0x40];
	Counted_FUN_14111e7a0* counted; // 0x40
};

struct Source_FUN_14111e7a0
{
	uint8_t pad00[0x328];
	Holder_FUN_14111e7a0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_14111e7a0* source, Flags_FUN_14111e7a0 flags);
bool FUN_1411f96f0(Source_FUN_14111e7a0* source, Flags_FUN_14111e7a0 flags);
bool FUN_1403f4d70(Source_FUN_14111e7a0* source);
Made_FUN_14111e7a0* FUN_141122a60(void* memory, Source_FUN_14111e7a0* source, void* target, void* extra, Flags_FUN_14111e7a0 flags);
Made_FUN_14111e7a0* FUN_1411234e0(void* memory, Source_FUN_14111e7a0* source, void* target, void* extra, Flags_FUN_14111e7a0 flags);
Made_FUN_14111e7a0* FUN_141122fa0(void* memory, Source_FUN_14111e7a0* source, void* target, void* extra, Flags_FUN_14111e7a0 flags);
Made_FUN_14111e7a0* FUN_141123a00(void* memory, Source_FUN_14111e7a0* source, void* target, void* extra, Flags_FUN_14111e7a0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_14111e7a0* FUN_14111e7a0(Source_FUN_14111e7a0* source, void* target, void* extra, Flags_FUN_14111e7a0 flags)
{
	Made_FUN_14111e7a0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x1A8);
			made = memory ? FUN_141122a60(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? FUN_1411234e0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x170);
			made = memory ? FUN_141122fa0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? FUN_141123a00(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14111e7a0

// @f4 0x14111e980
namespace f4m_14111e980 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_14111e980;

struct Flags_FUN_14111e980
{
	uint64_t bits;
};

struct MadeVtbl_FUN_14111e980
{
	void* slots[21];
	void (*Setup)(Made_FUN_14111e980* self, Flags_FUN_14111e980 flags); // 0xA8
};

struct Made_FUN_14111e980
{
	MadeVtbl_FUN_14111e980* vtbl;
};

struct Counted_FUN_14111e980
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14111e980
{
	uint8_t pad00[0x40];
	Counted_FUN_14111e980* counted; // 0x40
};

struct Source_FUN_14111e980
{
	uint8_t pad00[0x328];
	Holder_FUN_14111e980* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_14111e980* source, Flags_FUN_14111e980 flags);
bool FUN_1411f96f0(Source_FUN_14111e980* source, Flags_FUN_14111e980 flags);
bool FUN_1403f4d70(Source_FUN_14111e980* source);
Made_FUN_14111e980* FUN_141122c40(void* memory, Source_FUN_14111e980* source, void* target, void* extra, Flags_FUN_14111e980 flags);
Made_FUN_14111e980* FUN_1411236b0(void* memory, Source_FUN_14111e980* source, void* target, void* extra, Flags_FUN_14111e980 flags);
Made_FUN_14111e980* FUN_141123180(void* memory, Source_FUN_14111e980* source, void* target, void* extra, Flags_FUN_14111e980 flags);
Made_FUN_14111e980* FUN_141123bd0(void* memory, Source_FUN_14111e980* source, void* target, void* extra, Flags_FUN_14111e980 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_14111e980* FUN_14111e980(Source_FUN_14111e980* source, void* target, void* extra, Flags_FUN_14111e980 flags)
{
	Made_FUN_14111e980* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x138);
			made = memory ? FUN_141122c40(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE0);
			made = memory ? FUN_1411236b0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? FUN_141123180(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? FUN_141123bd0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14111e980

// @f4 0x14111eb60
namespace f4m_14111eb60 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6d9e8;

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
TreeNode* FUN_14111eb60(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d6d9e8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_14111eb60

// @f4 0x14111ebf0
namespace f4m_14111ebf0 {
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
class CombatBehaviorContextFlankingMovement;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::Create();
}   // namespace f4m_14111ebf0

// @f4 0x14111eee0
namespace f4m_14111eee0 {
struct Flags_14111eee0 {
    int64_t val;
};

struct RefObj_14111eee0 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14111eee0 {
    RefObj_14111eee0* ptr;
    SmartPtr_14111eee0() : ptr(0) {}
    ~SmartPtr_14111eee0() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_14111eee0 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14111eee0 {
    RefObj2_14111eee0* ptr;
    SmartPtr2_14111eee0(const SmartPtr2_14111eee0& o) : ptr(o.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr2_14111eee0() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14111eee0 {
    RefObj2_14111eee0* ptr;
    RawSmartPtr2_14111eee0() {}
    ~RawSmartPtr2_14111eee0() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14111eee0 {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags_14111eee0() : f0(0x10000), f4(0) {}
};

struct SearchStd_14111eee0 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14111eee0 flags;
    SearchStd_14111eee0() : u00(0), u08(0), flags() {}
    SearchStd_14111eee0(const SearchStd_14111eee0& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14111eee0 {
};

struct Vec3_14111eee0 {
    float x, y, z;
    Vec3_14111eee0(const Vec3_14111eee0& o) : x(o.x), y(o.y), z(o.z) {}
};
struct Goal_14111eee0 {
    uint64_t u00;
    Vec3_14111eee0 v08;
    float f14;
    Vec3_14111eee0 v18;
    Goal_14111eee0(const Goal_14111eee0& o) : u00(o.u00), v08(o.v08), f14(o.f14), v18(o.v18) {}
};
struct Req_14111eee0 {
    SmartPtr_14111eee0 sp;
    Goal_14111eee0 goal;
    SearchStd_14111eee0 search;
    Req_14111eee0(const Goal_14111eee0& g, const SearchStd_14111eee0& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_14111e980(void* actor, const Req_14111eee0& req, const void* dest, Flags_14111eee0 flags);
// src: PC_PDB_2019 0x14111eee0
void* FUN_14111eee0(void* actor, const Goal_14111eee0& goal, const SearchStd_14111eee0& search, const void* dest, Flags_14111eee0 flags) {
    Req_14111eee0 req(goal, search);
    return FUN_14111e980(actor, req, dest, flags);
}
}   // namespace f4m_14111eee0

// @f4 0x14111efa0
namespace f4m_14111efa0 {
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

class CombatBehaviorChase;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChase>::Create();
}   // namespace f4m_14111efa0
