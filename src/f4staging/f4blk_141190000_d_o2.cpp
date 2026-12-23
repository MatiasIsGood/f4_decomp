// src/f4staging/f4blk_141190000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14119d060
namespace f4m_14119d060 {
struct Elem8_14119d060 { uint64_t unk00_64; };

struct Iter_14119d060 {
    void* arr;
    uint32_t off;
    Iter_14119d060(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_14119d060 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_14119d060 FUN_14119d060();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_14119d060 Arr_14119d060::FUN_14119d060() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_14119d060 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_14119d060* p = reinterpret_cast<Elem8_14119d060*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_14119d060

// @f4 0x14119d0b0
namespace f4m_14119d0b0 {
extern "C" {
void FUN_14086c050(void* obj, uint32_t newSize);
void FUN_1411a3ac0(void* dest, uint32_t value);
}

struct TargetArray {
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct AppendHandle {
    void* array;
    uint32_t startIndex;
};

AppendHandle* FUN_14119d0b0(TargetArray* __restrict self, AppendHandle* out, uint32_t* value) {
    uint32_t newSize = self->size + 8;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    out->array = self;
    out->startIndex = oldSize;
    self->size = newSize;
    uint8_t* dest = reinterpret_cast<uint8_t*>(self->data) + oldSize;
    if (dest)
        FUN_1411a3ac0(dest, *value);
    return out;
}
}   // namespace f4m_14119d0b0

// @f4 0x14119d110
namespace f4m_14119d110 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextSearch {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct OpGreaterThan {
    template<class T, class E, class V> static bool Apply(const E& arValue1, const V& arValue2);
};
// src: PC_PDB_2019 0x14119d110
template<>
bool OpGreaterThan::Apply<bool, CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int >(const CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>& arValue1, const unsigned int& arValue2) {
    return (CurrentBehaviorContext<CombatBehaviorContextSearch>()->*arValue1.Function)() > arValue2;
}
}   // namespace f4m_14119d110

// @f4 0x14119d190
namespace f4m_14119d190 {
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
void FUN_14119d190(HandleList &list, const ProximityVisitor &visit,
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
}   // namespace f4m_14119d190

// @f4 0x14119d3a0
namespace f4m_14119d3a0 {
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
void FUN_14119d3a0(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_14119d3a0

// @f4 0x14119dbb0
namespace f4m_14119dbb0 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_14119dbb0;

struct Flags_FUN_14119dbb0
{
	uint64_t bits;
};

struct MadeVtbl_FUN_14119dbb0
{
	void* slots[21];
	void (*Setup)(Made_FUN_14119dbb0* self, Flags_FUN_14119dbb0 flags); // 0xA8
};

struct Made_FUN_14119dbb0
{
	MadeVtbl_FUN_14119dbb0* vtbl;
};

struct Counted_FUN_14119dbb0
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14119dbb0
{
	uint8_t pad00[0x40];
	Counted_FUN_14119dbb0* counted; // 0x40
};

struct Source_FUN_14119dbb0
{
	uint8_t pad00[0x328];
	Holder_FUN_14119dbb0* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_14119dbb0* source, Flags_FUN_14119dbb0 flags);
bool FUN_1411f96f0(Source_FUN_14119dbb0* source, Flags_FUN_14119dbb0 flags);
bool FUN_1403f4d70(Source_FUN_14119dbb0* source);
struct CombatPathGeneric;
struct CombatPathDestinationLocation;
CombatPathGeneric* CombatPath_InvestigateLocation_ctor(CombatPathGeneric* memory, void* source, void* target, const CombatPathDestinationLocation* destination, void* flags);
Made_FUN_14119dbb0* FUN_1411a2cd0(void* memory, Source_FUN_14119dbb0* source, void* target, void* extra, Flags_FUN_14119dbb0 flags);
Made_FUN_14119dbb0* FUN_1411a29d0(void* memory, Source_FUN_14119dbb0* source, void* target, void* extra, Flags_FUN_14119dbb0 flags);
Made_FUN_14119dbb0* FUN_1411a2fb0(void* memory, Source_FUN_14119dbb0* source, void* target, void* extra, Flags_FUN_14119dbb0 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_14119dbb0* FUN_14119dbb0(Source_FUN_14119dbb0* source, void* target, void* extra, Flags_FUN_14119dbb0 flags)
{
	Made_FUN_14119dbb0* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? (Made_FUN_14119dbb0*)CombatPath_InvestigateLocation_ctor((CombatPathGeneric*)memory, source, target, (const CombatPathDestinationLocation*)extra, (void*)flags.bits) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? FUN_1411a2cd0(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? FUN_1411a29d0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? FUN_1411a2fb0(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14119dbb0

// @f4 0x14119dd90
namespace f4m_14119dd90 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_14119dd90;

struct Flags_FUN_14119dd90
{
	uint64_t bits;
};

struct MadeVtbl_FUN_14119dd90
{
	void* slots[21];
	void (*Setup)(Made_FUN_14119dd90* self, Flags_FUN_14119dd90 flags); // 0xA8
};

struct Made_FUN_14119dd90
{
	MadeVtbl_FUN_14119dd90* vtbl;
};

struct Counted_FUN_14119dd90
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14119dd90
{
	uint8_t pad00[0x40];
	Counted_FUN_14119dd90* counted; // 0x40
};

struct Source_FUN_14119dd90
{
	uint8_t pad00[0x328];
	Holder_FUN_14119dd90* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_14119dd90* source, Flags_FUN_14119dd90 flags);
bool FUN_1411f96f0(Source_FUN_14119dd90* source, Flags_FUN_14119dd90 flags);
bool FUN_1403f4d70(Source_FUN_14119dd90* source);
Made_FUN_14119dd90* FUN_1411a2800(void* memory, Source_FUN_14119dd90* source, void* target, void* extra, Flags_FUN_14119dd90 flags);
Made_FUN_14119dd90* FUN_1411a2e00(void* memory, Source_FUN_14119dd90* source, void* target, void* extra, Flags_FUN_14119dd90 flags);
Made_FUN_14119dd90* FUN_1411a2b00(void* memory, Source_FUN_14119dd90* source, void* target, void* extra, Flags_FUN_14119dd90 flags);
Made_FUN_14119dd90* FUN_1411a3100(void* memory, Source_FUN_14119dd90* source, void* target, void* extra, Flags_FUN_14119dd90 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_14119dd90* FUN_14119dd90(Source_FUN_14119dd90* source, void* target, void* extra, Flags_FUN_14119dd90 flags)
{
	Made_FUN_14119dd90* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? FUN_1411a2800(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? FUN_1411a2e00(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? FUN_1411a2b00(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? FUN_1411a3100(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14119dd90

// @f4 0x14119df70
namespace f4m_14119df70 {
// Factory for the search-wander combat paths: picks one of four path kinds from two
// type tests, allocates it on the default
// heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// CombatPathT<..., CombatPathRequestGeneric<SearchWander, Standard>, CombatPathDestinationNone> vtables
extern char DAT_142d761c8; // CombatPath
extern char DAT_142d762c8; // CombatCoveredPath
extern char DAT_142d763c8; // CombatSharedPathT<CombatPath>
extern char DAT_142d764c8; // CombatSharedPathT<CombatCoveredPath>

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Flags_FUN_14119df70
{
	uint64_t bits;
};

struct Made_FUN_14119df70;

struct MadeVtbl_FUN_14119df70
{
	void* slots[21];
	void (*Setup)(Made_FUN_14119df70* self, Flags_FUN_14119df70 flags); // 0xA8
};

struct Made_FUN_14119df70
{
	MadeVtbl_FUN_14119df70* vtbl;
};

struct Counted_FUN_14119df70
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_14119df70
{
	uint8_t pad00[0x40];
	Counted_FUN_14119df70* counted; // 0x40
};

struct Source_FUN_14119df70
{
	uint8_t pad00[0x328];
	Holder_FUN_14119df70* holder; // 0x328
};

template <unsigned int DestOffset>
struct Path_FUN_14119df70
{
	void* vtbl;
	uint8_t pad08[DestOffset - 8];
	uint8_t request[0x10];
};

bool FUN_1411f9580(Source_FUN_14119df70* source, Flags_FUN_14119df70 flags);
bool FUN_1411f96f0(Source_FUN_14119df70* source, Flags_FUN_14119df70 flags);
void FUN_140860220(void* memory, Source_FUN_14119df70* source, Flags_FUN_14119df70 flags);
void FUN_1408ab4a0(void* memory, Source_FUN_14119df70* source, Flags_FUN_14119df70 flags);
void FUN_140860350(void* memory, Source_FUN_14119df70* source, Flags_FUN_14119df70 flags);
void FUN_1411d8e50(void* memory, Source_FUN_14119df70* source, Flags_FUN_14119df70 flags);
void FUN_1411a25b0(void* request, const void* source);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

template <unsigned int DestOffset>
static Made_FUN_14119df70* FinishPath(Path_FUN_14119df70<DestOffset>* path, const void* target, void* vtbl)
{
	FUN_1411a25b0(&path->request, target);
	path->vtbl = vtbl;
	return (Made_FUN_14119df70*)path;
}

Made_FUN_14119df70* FUN_14119df70(Source_FUN_14119df70* source, const void* target, void* unused, Flags_FUN_14119df70 flags)
{
	Made_FUN_14119df70* made;
	if (FUN_1411f9580(source, flags))
	{
		if (FUN_1411f96f0(source, flags))
		{
			Path_FUN_14119df70<0xD0>* path = (Path_FUN_14119df70<0xD0>*)HeapAllocate(0x120);
			if (path)
			{
				FUN_140860220(path, source, flags);
				made = FinishPath(path, target, &DAT_142d764c8);
			}
			else
				made = 0;
		}
		else
		{
			Path_FUN_14119df70<0x78>* path = (Path_FUN_14119df70<0x78>*)HeapAllocate(0xC8);
			if (path)
			{
				FUN_1408ab4a0(path, source, flags);
				made = FinishPath(path, target, &DAT_142d762c8);
			}
			else
				made = 0;
		}
	}
	else
	{
		if (FUN_1411f96f0(source, flags))
		{
			Path_FUN_14119df70<0x98>* path = (Path_FUN_14119df70<0x98>*)HeapAllocate(0xE8);
			if (path)
			{
				FUN_140860350(path, source, flags);
				made = FinishPath(path, target, &DAT_142d763c8);
			}
			else
				made = 0;
		}
		else
		{
			Path_FUN_14119df70<0x40>* path = (Path_FUN_14119df70<0x40>*)HeapAllocate(0x90);
			if (path)
			{
				FUN_1411d8e50(path, source, flags);
				made = FinishPath(path, target, &DAT_142d761c8);
			}
			else
				made = 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_14119df70
