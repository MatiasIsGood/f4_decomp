// src/f4staging/f4blk_1411c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411c6070
namespace f4m_1411c6070 {
struct BlockBuffer;

struct BlockRef {
    BlockBuffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(BlockBuffer* buffer, uint32_t size);

struct RangeEntry {
    RangeEntry() {
        minimum = -3.402823466e+38F;
        unk00 = 0;
        unk08 = 0;
        unk10 = 0;
        unk18 = 0;
        maximum = -3.402823466e+38F;
        unk20 = 0;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float minimum;
    float maximum;
    float value;
    uint32_t unk34;
};

struct FloatSource {
    float (*function)(void* argument);
    void* argument;
};

struct BlockBuffer {
    BlockRef FUN_1411c6070(const FloatSource* source);

    char* data;
    uint32_t capacity;
    uint32_t used;
};

// Appends a range entry initialised from source and returns a reference to it.
BlockRef BlockBuffer::FUN_1411c6070(const FloatSource* source) {
    uint32_t newUsed = used + sizeof(RangeEntry);
    FUN_14086c050(this, newUsed);
    BlockRef ref;
    uint32_t offset = used;
    used = newUsed;
    ref.buffer = this;
    ref.offset = offset;
    void* slot = data + offset;
    if (slot) {
        float initial = source->function(source->argument);
        RangeEntry* entry = new (slot) RangeEntry();
        entry->value = initial;
    }
    return ref;
}
}   // namespace f4m_1411c6070

// @f4 0x1411c6100
namespace f4m_1411c6100 {
void FUN_14086c050(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* FUN_1411c6100(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    FUN_14086c050(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_1411c6100

// @f4 0x1411c6150
namespace f4m_1411c6150 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A behavior that runs its children again and again.  src: RTTI (name); layout src: reasoned
class CombatBehaviorLoop {
public:
    CombatBehaviorLoop() : current(0) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t current;
};

// Makes room for a CombatBehaviorLoop on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoop>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorLoop) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorLoop;
    return object;
}
}   // namespace f4m_1411c6150

// @f4 0x1411c61a0
namespace f4m_1411c61a0 {
// One 0x20-byte slot of the byte arena.  src: reasoned name
struct Element {
    char flag0;         // +0x00
    char flag1;         // +0x01
    char pad02[6];
    void* field08;      // +0x08
    void* field10;      // +0x10
    float value18;      // +0x18
    float limit1c;      // +0x1c
};

// A growable byte arena; used is a byte offset into data.  src: reasoned name
struct ByteArray {
    void* data;         // +0x00
    uint32_t capacity;  // +0x08
    uint32_t used;      // +0x0c
};

// A cursor into the arena: the array and the slot's byte offset.  src: reasoned name
struct Iterator {
    ByteArray* array;   // +0x00
    uint32_t offset;    // +0x08
    char pad0c[4];
};

extern "C" void FUN_14086c050(ByteArray* self, uint32_t size);
extern "C" void FUN_1411c9aa0(void* member);
extern "C" float DAT_145ac7a08;

// Appends one zeroed element to the arena and returns a cursor to it.
// src: reasoned name
Iterator& FUN_1411c61a0(ByteArray* self, Iterator* out)
{
    uint32_t offset = self->used;
    uint32_t newUsed = offset + 0x20;

    FUN_14086c050(self, newUsed);

    uint32_t old = self->used;
    self->used = newUsed;
    out->array = self;
    out->offset = old;

    Element* element = (Element*)((char*)self->data + old);
    if (element != NULL) {
        FUN_1411c9aa0(&element->flag1);
        element->field08 = NULL;
        element->field10 = NULL;
        element->value18 = DAT_145ac7a08;
        element->limit1c = -3.402823466e38f;
    }

    return *out;
}
}   // namespace f4m_1411c61a0

// @f4 0x1411c6210
namespace f4m_1411c6210 {
// Appends a 32-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset) to
// the new record and initialises it from the getter's current value (the getter's function applied to its object):
// part at +1 set up by FUN_1411c9aa0, no pointers, the value at +0x1c and the default from DAT_145ac7a08 at +0x18.
// Real names unknown.

extern const float DAT_145ac7a08;

struct Getter1411c6210
{
    float operator()() const { return function(object); }

    float (*function)(void* object);   // 00
    void* object;                      // 08
};

struct Flags1411c6210
{
    void FUN_1411c9aa0();
};

struct Record1411c6210
{
    void Init(const Getter1411c6210& getter)
    {
        float current = getter();
        flags.FUN_1411c9aa0();
        first = 0;
        second = 0;
        weight = DAT_145ac7a08;
        value = current;
    }

    uint8_t unk00;          // 00
    Flags1411c6210 flags;   // 01
    char unk02[0x08 - 0x02];
    void* first;            // 08
    void* second;           // 10
    float weight;           // 18
    float value;            // 1c
};

struct ByteBuffer1411c6210;

struct RecordRef1411c6210
{
    ByteBuffer1411c6210* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer1411c6210
{
    RecordRef1411c6210 Append(const Getter1411c6210& getter);
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef1411c6210 ByteBuffer1411c6210::Append(const Getter1411c6210& getter)
{
    uint32_t newSize = size + sizeof(Record1411c6210);
    FUN_14086c050(newSize);
    uint32_t offset = size;
    size = newSize;
    RecordRef1411c6210 ref;
    ref.buffer = this;
    ref.offset = offset;
    Record1411c6210* record = (Record1411c6210*)(data + offset);
    if (record)
        record->Init(getter);
    return ref;
}
}   // namespace f4m_1411c6210

// @f4 0x1411c6310
namespace f4m_1411c6310 {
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
void FUN_1411c6310(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_1411c6310

// @f4 0x1411c6520
namespace f4m_1411c6520 {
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
void FUN_1411c6520(HandleList &list, const ProximityVisitor<0x40> &visit,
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
}   // namespace f4m_1411c6520

// @f4 0x1411c6930
namespace f4m_1411c6930 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411c6930;

struct Flags_FUN_1411c6930
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411c6930
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411c6930* self, Flags_FUN_1411c6930 flags); // 0xA8
};

struct Made_FUN_1411c6930
{
	MadeVtbl_FUN_1411c6930* vtbl;
};

struct Counted_FUN_1411c6930
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411c6930
{
	uint8_t pad00[0x40];
	Counted_FUN_1411c6930* counted; // 0x40
};

struct Source_FUN_1411c6930
{
	uint8_t pad00[0x328];
	Holder_FUN_1411c6930* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411c6930* source, Flags_FUN_1411c6930 flags);
bool FUN_1411f96f0(Source_FUN_1411c6930* source, Flags_FUN_1411c6930 flags);
bool FUN_1403f4d70(Source_FUN_1411c6930* source);
Made_FUN_1411c6930* FUN_1411ca6f0(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);
Made_FUN_1411c6930* FUN_1411ca8f0(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);
Made_FUN_1411c6930* FUN_1411ca7f0(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);
Made_FUN_1411c6930* FUN_1411ca9f0(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411c6930* FUN_1411c6930(Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags)
{
	Made_FUN_1411c6930* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_1411ca6f0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_1411ca8f0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? FUN_1411ca7f0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? FUN_1411ca9f0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411c6930

// @f4 0x1411c6b10
namespace f4m_1411c6b10 {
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
class CombatBehaviorContextCover
{
};
struct OpLessThan;

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Left, class Right, class Op>
class CombatBehaviorBinaryExpression
{
public:
    Left left;
    Right right;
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

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan> > CoverExpression_1411c6b10;

// Creates the conditional node for a cover-context "member function < value" expression.
CombatBehaviorTreeConditionalNode<CoverExpression_1411c6b10>* FUN_1411c6b10(const CoverExpression_1411c6b10& expression, bool negate)
{
    return new CombatBehaviorTreeConditionalNode<CoverExpression_1411c6b10>(expression, negate);
}
}   // namespace f4m_1411c6b10

// @f4 0x1411c6bb0
namespace f4m_1411c6bb0 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d79378;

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
TreeNode* FUN_1411c6bb0(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d79378;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c6bb0

// @f4 0x1411c6c40
namespace f4m_1411c6c40 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d79258;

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
TreeNode* FUN_1411c6c40(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d79258;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c6c40

// @f4 0x1411c6cd0
namespace f4m_1411c6cd0 {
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
class CombatBehaviorContextCover;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::Create();
}   // namespace f4m_1411c6cd0

// @f4 0x1411c6e40
namespace f4m_1411c6e40 {
struct CombatPath;
struct CombatPathBuilder;
struct CombatTarget;
struct FlankCoverRequest;
struct PathingSearchPolicy;
struct CombatPathDestinationNone {};

CombatPath* FUN_1411c6e60(CombatPathBuilder* builder, const CombatTarget& target,
                          const FlankCoverRequest& request, const CombatPathDestinationNone& destination,
                          const PathingSearchPolicy& policy);

CombatPath* FUN_1411c6e40(CombatPathBuilder* builder, const CombatTarget& target,
                       const FlankCoverRequest& request, const PathingSearchPolicy& policy)
{
    CombatPathDestinationNone destination;
    return FUN_1411c6e60(builder, target, request, destination, policy);
}
}   // namespace f4m_1411c6e40

// @f4 0x1411c6e60
namespace f4m_1411c6e60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    float m10; // +0x10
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
    float m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};


void* FUN_1411c6930(float, void*, void*, void*);

void* FUN_1411c6e60(void* apArg1, Object* apArg2, Object3* apArg3, void* apArg4, void* apArg5)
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
    float value4 = apArg2->m10;
    tmp.m10 = (Object4*)value3;
    void* value5 = apArg3->m0;
    tmp.m18 = value4;
    tmp.m20 = value5;
    tmp.m28 = apArg3->m8;
    tmp.m30 = apArg3->m10;
    void* result = FUN_1411c6930(value4, &tmp, apArg4, apArg5);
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
}   // namespace f4m_1411c6e60

// @f4 0x1411c6f20
namespace f4m_1411c6f20 {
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
class RandomChoiceChildSelector;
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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Create();
}   // namespace f4m_1411c6f20

// @f4 0x1411c6f90
namespace f4m_1411c6f90 {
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
class RandomChanceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorFallbackSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Create();
}   // namespace f4m_1411c6f90
