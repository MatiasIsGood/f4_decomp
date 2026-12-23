// src/f4staging/f4blk_141140000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x141140160
namespace f4m_141140160 {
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
void FUN_141140160(HandleList &list, const ProximityVisitor<0x40> &visit,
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
}   // namespace f4m_141140160

// @f4 0x141140570
namespace f4m_141140570 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_141140570;

struct Flags_FUN_141140570
{
	uint64_t bits;
};

struct MadeVtbl_FUN_141140570
{
	void* slots[21];
	void (*Setup)(Made_FUN_141140570* self, Flags_FUN_141140570 flags); // 0xA8
};

struct Made_FUN_141140570
{
	MadeVtbl_FUN_141140570* vtbl;
};

struct Counted_FUN_141140570
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_141140570
{
	uint8_t pad00[0x40];
	Counted_FUN_141140570* counted; // 0x40
};

struct Source_FUN_141140570
{
	uint8_t pad00[0x328];
	Holder_FUN_141140570* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_141140570* source, Flags_FUN_141140570 flags);
bool FUN_1411f96f0(Source_FUN_141140570* source, Flags_FUN_141140570 flags);
bool FUN_1403f4d70(Source_FUN_141140570* source);
Made_FUN_141140570* FUN_141143da0(void* memory, Source_FUN_141140570* source, void* target, void* extra, Flags_FUN_141140570 flags);
Made_FUN_141140570* FUN_141144140(void* memory, Source_FUN_141140570* source, void* target, void* extra, Flags_FUN_141140570 flags);
Made_FUN_141140570* FUN_141143f70(void* memory, Source_FUN_141140570* source, void* target, void* extra, Flags_FUN_141140570 flags);
Made_FUN_141140570* FUN_141144300(void* memory, Source_FUN_141140570* source, void* target, void* extra, Flags_FUN_141140570 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_141140570* FUN_141140570(Source_FUN_141140570* source, void* target, void* extra, Flags_FUN_141140570 flags)
{
	Made_FUN_141140570* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x100);
			made = memory ? FUN_141143da0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			made = memory ? FUN_141144140(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xC8);
			made = memory ? FUN_141143f70(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			made = memory ? FUN_141144300(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_141140570

// @f4 0x141140750
namespace f4m_141140750 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_141140750;

struct Flags_FUN_141140750
{
	uint64_t bits;
};

struct MadeVtbl_FUN_141140750
{
	void* slots[21];
	void (*Setup)(Made_FUN_141140750* self, Flags_FUN_141140750 flags); // 0xA8
};

struct Made_FUN_141140750
{
	MadeVtbl_FUN_141140750* vtbl;
};

struct Counted_FUN_141140750
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_141140750
{
	uint8_t pad00[0x40];
	Counted_FUN_141140750* counted; // 0x40
};

struct Source_FUN_141140750
{
	uint8_t pad00[0x328];
	Holder_FUN_141140750* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_141140750* source, Flags_FUN_141140750 flags);
bool FUN_1411f96f0(Source_FUN_141140750* source, Flags_FUN_141140750 flags);
bool FUN_1403f4d70(Source_FUN_141140750* source);
Made_FUN_141140750* FUN_141143e40(void* memory, Source_FUN_141140750* source, void* target, void* extra, Flags_FUN_141140750 flags);
Made_FUN_141140750* FUN_1411441d0(void* memory, Source_FUN_141140750* source, void* target, void* extra, Flags_FUN_141140750 flags);
Made_FUN_141140750* FUN_141144010(void* memory, Source_FUN_141140750* source, void* target, void* extra, Flags_FUN_141140750 flags);
Made_FUN_141140750* FUN_141144380(void* memory, Source_FUN_141140750* source, void* target, void* extra, Flags_FUN_141140750 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_141140750* FUN_141140750(Source_FUN_141140750* source, void* target, void* extra, Flags_FUN_141140750 flags)
{
	Made_FUN_141140750* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_141143e40(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_1411441d0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_141144010(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? FUN_141144380(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_141140750

// @f4 0x141140930
namespace f4m_141140930 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned);
extern "C" void FUN_1410cb900(void* object);

extern const void* const DAT_142d6f588[];

class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() {}

    virtual ~CombatBehaviorTreeNode() {}

    uint8_t pad08[0x20];
    void* field28;
    void* field30;
    void* field38;
    bool field40;
    uint8_t pad41[7];
};

template <class T>
class CombatBehaviorExpression
{
public:
    void* field00;
    void* field08;
    void* field10;
};

template <class Func, class Expr>
class CombatBehaviorFunc1
{
public:
    Func function;
    Expr expression;
};

class CombatBehaviorTree
{
public:
    static CombatBehaviorTreeNode* CreateConditionalNode(
        const CombatBehaviorExpression<
            CombatBehaviorFunc1<
                bool (*)(float),
                CombatBehaviorExpression<
                    CombatBehaviorFunc1<
                        float (*)(SettingT<GameSettingCollection>*),
                        SettingT<GameSettingCollection>*
                    >
                >
            >
        >& arCondition,
        bool abFail);
};

// src: PC_PDB_2019 0x141140930
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode(
    const CombatBehaviorExpression<
        CombatBehaviorFunc1<
            bool (*)(float),
            CombatBehaviorExpression<
                CombatBehaviorFunc1<
                    float (*)(SettingT<GameSettingCollection>*),
                    SettingT<GameSettingCollection>*
                >
            >
        >
    >& arCondition,
    bool abFail)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(memory);
    if (node) {
        FUN_1410cb900(node);
        *reinterpret_cast<const void**>(node) = DAT_142d6f588;
        node->field28 = arCondition.field00;
        node->field30 = arCondition.field08;
        node->field38 = arCondition.field10;
        node->field40 = abFail;
        return node;
    }
    return 0;
}
}   // namespace f4m_141140930

// @f4 0x1411409d0
namespace f4m_1411409d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

// Template names from RTTI (vtable of the conditional node).
class ActorBase1_1411409d0 { public: virtual void a0(); };
class ActorBase2_1411409d0 { public: virtual void b0(); };
class Actor : public ActorBase1_1411409d0, public ActorBase2_1411409d0
{
};

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> > ActorExpression_1411409d0;

CombatBehaviorTreeConditionalNode<ActorExpression_1411409d0>* FUN_1411409d0(const ActorExpression_1411409d0& expression, bool negate)
{
    return new CombatBehaviorTreeConditionalNode<ActorExpression_1411409d0>(expression, negate);
}
}   // namespace f4m_1411409d0

// @f4 0x141140a70
namespace f4m_141140a70 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d6f5e8;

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
TreeNode* FUN_141140a70(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d6f5e8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_141140a70

// @f4 0x141140b00
namespace f4m_141140b00 {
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
class CombatBehaviorContextFlee;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>::Create();
}   // namespace f4m_141140b00

// @f4 0x141140b70
namespace f4m_141140b70 {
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
class CombatBehaviorContextHide;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>::Create();
}   // namespace f4m_141140b70

// @f4 0x141140d20
namespace f4m_141140d20 {
struct Object2;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x8];
    volatile long m8;
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    volatile long m8;
};

struct Object5
{
    virtual void vf0(int);
    volatile long m8;
};

struct StackObj20
{
    Object5* m0;
    void* m8;
    Object4* m10;
    void* m18;
    void* m20;
    void* m28;
};

struct StackObj68
{
};

struct CombatFlagsT
{
    __int64 m0;
};

extern "C" void* FUN_141140570(void*, void*, void*, CombatFlagsT);

void* FUN_141140d20(void* apActor, Object* arGoalPolicy, Object3* arSearchPolicy, CombatFlagsT aParameters)
{
    StackObj20 request;
    StackObj68 destination;

    request.m0 = 0;
    request.m8 = arGoalPolicy->m0;

    Object4* goalPtr = (Object4 *)(arGoalPolicy->m8);
    if (goalPtr != 0)
    {
        _InterlockedIncrement(&goalPtr->m8);
    }
    request.m10 = goalPtr;

    request.m18 = arSearchPolicy->m0;
    request.m20 = arSearchPolicy->m8;
    request.m28 = arSearchPolicy->m10;

    void* result = FUN_141140570(apActor, &request, &destination, aParameters);

    if (request.m10 != 0)
    {
        if (_InterlockedDecrement(&request.m10->m8) == 0)
        {
            request.m10->vf1();
        }
    }

    if (request.m0 != 0)
    {
        if (_InterlockedDecrement(&request.m0->m8) == 0)
        {
            request.m0->vf0(1);
        }
    }

    return result;
}
}   // namespace f4m_141140d20

// @f4 0x141140dd0
namespace f4m_141140dd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct StackObj20
{
    Object5* m0; // +0x0
    void* m8; // +0x8
    Object4* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
};


void* FUN_141140570(void*, void*, void*, void*);

void* FUN_141140dd0(void* apArg1, Object* apArg2, Object3* apArg3, void* apArg4, void* apArg5)
{
    StackObj20 tmp;
    void* value = apArg2->m0;
    tmp.m0 = 0;
    tmp.m8 = value;
    void* value3 = apArg2->m8;
    if (apArg2->m8 != 0)
    {
        void* value2 = apArg2->m8;
        _InterlockedIncrement((long*)&apArg2->m8->m8);
        value3 = value2;
    }
    tmp.m10 = (Object4*)value3;
    tmp.m18 = apArg3->m0;
    tmp.m20 = apArg3->m8;
    tmp.m28 = apArg3->m10;
    void* result = FUN_141140570(apArg1, &tmp, apArg4, apArg5);
    if (tmp.m10 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m10->m8) == 0)
        {
            tmp.m10->vf1();
        }
    }
    if (tmp.m0 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m0->m8) == 0)
        {
            tmp.m0->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_141140dd0

// @f4 0x141140e80
namespace f4m_141140e80 {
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
extern "C" void* FUN_141140750(void* actor, const Req_141140e80& req, const DestNone_141140e80& dest, Flags_141140e80 flags);
// src: PC_PDB_2019 0x141140e80
void* FUN_141140e80(void* actor, const Goal_141140e80& goal, Flags_141140e80 flags) {
    Req_141140e80 req(goal, SearchStd_141140e80());
    return FUN_141140750(actor, req, DestNone_141140e80(), flags);
}
}   // namespace f4m_141140e80

// @f4 0x141140f20
namespace f4m_141140f20 {
struct RefObj_141140f20 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_141140f20 {
    RefObj_141140f20* ptr;
    SmartPtr_141140f20() : ptr(0) {}
    ~SmartPtr_141140f20() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct GoalPolicy_141140f20 {
    uint64_t u00;
    float f08;
    float f0c;
    float f10;
    float f14;

    GoalPolicy_141140f20(const GoalPolicy_141140f20& o)
        : u00(o.u00), f08(o.f08), f0c(o.f0c), f10(o.f10), f14(o.f14) {}
};

struct SearchPolicy_141140f20 {
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
};

struct Request_141140f20 {
    SmartPtr_141140f20 sp;
    GoalPolicy_141140f20 goal;
    SearchPolicy_141140f20 search;

    Request_141140f20(const GoalPolicy_141140f20& g, const SearchPolicy_141140f20& s)
        : sp(), goal(g), search(s) {}
};

struct DestNone_141140f20 {
};

extern "C" {
void* FUN_141140750(void* actor, const Request_141140f20& req, const DestNone_141140f20& dest, int64_t flags);
}

// src: PC_PDB_2019 0x141140f20
void* FUN_141140f20(void* actor, const GoalPolicy_141140f20& goal, const SearchPolicy_141140f20& search, int64_t flags) {
    Request_141140f20 req(goal, search);
    DestNone_141140f20 dest;
    return FUN_141140750(actor, req, dest, flags);
}
}   // namespace f4m_141140f20

// @f4 0x141140fc0
namespace f4m_141140fc0 {
class Actor;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;
class CombatPathRequestGeneric;

template <typename T>
class CombatFlagsT;

template <>
class CombatFlagsT<__int64>
{
public:
    __int64 value;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateGenericPath(Actor* apActor, const CombatPathingGoalPolicyFlee& arGoalPolicy,
                                         const CombatPathingSearchPolicyStandard& arSearchPolicy,
                                         const CombatPathDestinationNone& arDestination,
                                         CombatFlagsT<__int64> aParameters);
};

class NiRefObject_141140fc0
{
public:
    virtual void DeleteThis(uint32_t free);

    volatile long refCount;
};

struct CombatPathingGoalPolicyFleeData_141140fc0
{
    uint64_t q00;
    float f08;
    float f0c;
    float f10;
    float f14;
};

struct CombatPathingSearchPolicyStandardData_141140fc0
{
    uint64_t q00;
    uint64_t q08;
    uint64_t q10;
};

struct CombatPathRequestGeneric_141140fc0
{
    CombatPathRequestGeneric_141140fc0(const CombatPathingGoalPolicyFleeData_141140fc0& goal,
                                       const CombatPathingSearchPolicyStandardData_141140fc0& search)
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

    ~CombatPathRequestGeneric_141140fc0()
    {
        if (result && _InterlockedDecrement(&result->refCount) == 0)
            result->DeleteThis(1);
    }

    NiRefObject_141140fc0* result;
    CombatPathingGoalPolicyFleeData_141140fc0 goalData;
    CombatPathingSearchPolicyStandardData_141140fc0 searchData;
};

CombatPath* FUN_141140750(Actor* owner, const CombatPathRequestGeneric_141140fc0& request,
                          const CombatPathDestinationNone& destination, CombatFlagsT<__int64> parameters) throw();

// src: PC_PDB_2019 0x141140fc0
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const CombatPathingGoalPolicyFlee& arGoalPolicy,
                                                   const CombatPathingSearchPolicyStandard& arSearchPolicy,
                                                   const CombatPathDestinationNone& arDestination,
                                                   CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric_141140fc0 request(
        *reinterpret_cast<const CombatPathingGoalPolicyFleeData_141140fc0*>(&arGoalPolicy),
        *reinterpret_cast<const CombatPathingSearchPolicyStandardData_141140fc0*>(&arSearchPolicy));
    return FUN_141140750(apActor, request, arDestination, aParameters);
}
}   // namespace f4m_141140fc0
