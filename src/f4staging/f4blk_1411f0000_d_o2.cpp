// src/f4staging/f4blk_1411f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x1411fd1a0
namespace f4m_1411fd1a0 {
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
void FUN_1411fd1a0(HandleList &list, const ProximityVisitor<0x40> &visit,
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
}   // namespace f4m_1411fd1a0

// @f4 0x1411fd3b0
namespace f4m_1411fd3b0 {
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
void FUN_1411fd3b0(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_1411fd3b0

// @f4 0x1411fd5c0
namespace f4m_1411fd5c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

template<class A, class B, class C>
struct BSTTuple3 {
    A first;
    B second;
    C third;
};
typedef BSTTuple3<unsigned, float, NiPoint3> PathTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd5c0
void BSTArray<PathTuple, BSTArrayHeapAllocator>::ConstructItems<const PathTuple&>(
    unsigned aiStartIndex, unsigned aiCount, const PathTuple& aP0)
{
    PathTuple* next = static_cast<PathTuple*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PathTuple(aP0);
}
}   // namespace f4m_1411fd5c0

// @f4 0x1411fd700
namespace f4m_1411fd700 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTTuple<RefHandle, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd700
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1411fd700

// @f4 0x1411fd7c0
namespace f4m_1411fd7c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class TESForm;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<BGSWorldLocation, float> LocationTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd7c0
void BSTArray<LocationTuple, BSTArrayHeapAllocator>::ConstructItems<const LocationTuple&>(
    unsigned aiStartIndex, unsigned aiCount, const LocationTuple& aP0)
{
    LocationTuple* next = static_cast<LocationTuple*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) LocationTuple(aP0);
}
}   // namespace f4m_1411fd7c0

// @f4 0x1411fd900
namespace f4m_1411fd900 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411fd900
void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::ConstructItems<const BSTTuple<NiPoint3, float>&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BSTTuple<NiPoint3, float>& aP0)
{
    typedef BSTTuple<NiPoint3, float> Item;
    Item* next = static_cast<Item*>(pData) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace f4m_1411fd900

// @f4 0x1411fda10
namespace f4m_1411fda10 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

template<class A, class B, class C>
struct BSTTuple3 {
    A first;
    B second;
    C third;
    BSTTuple3(const A& a, const B& b, const C& c) : first(a), second(b), third(c) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};

template<class T, class Allocator>
template<class A, class B, class C>
// src: PC_PDB_2019 0x1411fda10
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1, aP2);
}

template void BSTArray<BSTTuple3<unsigned, float, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems(
    unsigned, unsigned, unsigned, float, NiPoint3);
}   // namespace f4m_1411fda10

// @f4 0x1411fdb30
namespace f4m_1411fdb30 {
class BSNavmeshInfo;
class BSPathingCell;

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& rhs) throw();
    ~BSPathingLocation() throw();

    NiPoint3 Location;                 // 0x00
    const BSNavmeshInfo* pNavMesh;     // 0x10
    const void* pNavMeshes;            // 0x18
    BSPathingCell* spCell;             // 0x20
    unsigned short usTriangle;         // 0x28
    unsigned char uiFlags;             // 0x2a
    unsigned char uiClientData;        // 0x2b
};

class BSPathingStart : public BSPathingLocation
{
public:
    BSPathingStart(const BSPathingLocation& rLocation) : BSPathingLocation(rLocation)
    {
        uiClientData &= ~3;
    }

    // Path cost to this start; starts out unreached (FLT_MAX).
    struct Cost
    {
        Cost() : fValue(3.402823466e+38f) {}
        float fValue;
    };
    Cost kCost;                        // 0x30
};

class BSScrapArrayAllocator
{
public:
    void* pAllocator;                  // 0x00
    void* pBuffer;                     // 0x08
    uint32_t uiBufferSize;             // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, U aP0);
};

// src: PC_PDB_2019 0x1411fdb30
template <>
template <>
void BSTArray<BSPathingStart, BSScrapArrayAllocator>::ConstructItems<BSPathingLocation>(unsigned int aiStartIndex, unsigned int aiCount, BSPathingLocation aP0)
{
    BSPathingStart* pItem = (BSPathingStart*)pBuffer + aiStartIndex;
    if (aiCount)
    {
        uint64_t i = aiCount;
        do
        {
            new (pItem) BSPathingStart(aP0);
            ++pItem;
        } while (--i);
    }
}
}   // namespace f4m_1411fdb30

// @f4 0x1411fdb90
namespace f4m_1411fdb90 {
// One element; the array stores them 0x38 bytes apart.  src: reasoned name
struct RangeElement
{
    char pad0[0x38];
};

// An array whose block is inline while the high bit of the first dword is set.
// src: reasoned name
struct RangeArray
{
    unsigned int m_uiFlags;   // +0x00
    char pad04[4];            // +0x04
    void* m_pData;            // +0x08
};

// Destroys one element.  src: reasoned name
void FUN_1424fb800(RangeElement* aElement, void* aContext, unsigned char aFlag);

// Finishes the operation on the context.  src: reasoned name
void FUN_1424891c0(void* aContext);

// Destroys a run of elements starting at the index.  src: reasoned name
void FUN_1411fdb90(RangeArray* self, unsigned int aIndex, unsigned int aCount, void* aContext, unsigned char aFlag)
{
    RangeElement* data;
    if (self->m_uiFlags & 0x80000000)
        data = (RangeElement*)((char*)self + 8);
    else
        data = (RangeElement*)self->m_pData;
    RangeElement* element = data + aIndex;

    if (aCount)
    {
        uint64_t remaining = aCount;
        do
        {
            if (element)
                FUN_1424fb800(element, aContext, aFlag);
            element = (RangeElement*)((char*)element + 0x38);
        } while (--remaining);
    }
    FUN_1424891c0(aContext);
}
}   // namespace f4m_1411fdb90

// @f4 0x1411fdd10
namespace f4m_1411fdd10 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411fdd10;

struct Flags_FUN_1411fdd10
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411fdd10
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411fdd10* self, Flags_FUN_1411fdd10 flags); // 0xA8
};

struct Made_FUN_1411fdd10
{
	MadeVtbl_FUN_1411fdd10* vtbl;
};

struct Counted_FUN_1411fdd10
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411fdd10
{
	uint8_t pad00[0x40];
	Counted_FUN_1411fdd10* counted; // 0x40
};

struct Source_FUN_1411fdd10
{
	uint8_t pad00[0x328];
	Holder_FUN_1411fdd10* holder; // 0x328
};

bool FUN_1411f9580(Source_FUN_1411fdd10* source, Flags_FUN_1411fdd10 flags);
bool FUN_1403f4d70(Source_FUN_1411fdd10* source);
Made_FUN_1411fdd10* FUN_141209470(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);
Made_FUN_1411fdd10* FUN_14120b750(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);
Made_FUN_1411fdd10* FUN_14120a5e0(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);
Made_FUN_1411fdd10* FUN_14120c850(void* memory, Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411fdd10* FUN_1411fdd10(Source_FUN_1411fdd10* source, void* target, void* extra, Flags_FUN_1411fdd10 flags)
{
	Made_FUN_1411fdd10* made;
	if (FUN_1411f9580(source, flags))
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x1A0);
			made = memory ? FUN_141209470(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x148);
			made = memory ? FUN_14120b750(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if ((bool)((flags.bits >> 15) & 1) && ((bool)((flags.bits >> 34) & 1) || (source->holder && source->holder->counted->count > 1 && FUN_1403f4d70(source))))
		{
			void* memory = HeapAllocate(0x168);
			made = memory ? FUN_14120a5e0(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x110);
			made = memory ? FUN_14120c850(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411fdd10

// @f4 0x1411fdf50
namespace f4m_1411fdf50 {
// FUN_1411fdf50: picks one of four object kinds from the owner and flags,
// allocates and constructs it, then passes the flags to its virtual setup call.

struct CreateFlags;
class CreatedObject
{
public:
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Setup(CreateFlags flags); // A8
};

struct OwnerCountHolder
{
    uint8_t pad00[0x30];
    uint32_t count;     // 30
};

struct OwnerExtra
{
    uint8_t pad00[0x40];
    OwnerCountHolder* holder; // 40
};

struct Owner
{
    uint8_t pad000[0x328];
    OwnerExtra* extra;  // 328
};

struct CreateFlags
{
    uint64_t bits;
};

extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
bool FUN_1411f9580(Owner* owner, CreateFlags flags);
bool FUN_1403f4d70(Owner* owner);
CreatedObject* FUN_141209660(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* FUN_14120b930(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* FUN_14120a7d0(void* memory, Owner* owner, void* source, CreateFlags flags);
CreatedObject* FUN_14120ca70(void* memory, Owner* owner, void* source, CreateFlags flags);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline bool UseLargeKind(Owner* owner, CreateFlags flags)
{
    if (!(bool)((flags.bits >> 15) & 1))
        return false;
    if ((bool)((flags.bits >> 34) & 1))
        return true;
    OwnerExtra* extra = owner->extra;
    return extra && extra->holder->count > 1 && FUN_1403f4d70(owner);
}

CreatedObject* FUN_1411fdf50(Owner* owner, void* source, CreateFlags flags)
{
    CreatedObject* result;
    if (FUN_1411f9580(owner, flags))
    {
        if (UseLargeKind(owner, flags))
        {
            void* memory = Allocate(0x118);
            result = memory ? FUN_141209660(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = Allocate(0xc0);
            result = memory ? FUN_14120b930(memory, owner, source, flags) : 0;
        }
    }
    else
    {
        if (UseLargeKind(owner, flags))
        {
            void* memory = Allocate(0xe0);
            result = memory ? FUN_14120a7d0(memory, owner, source, flags) : 0;
        }
        else
        {
            void* memory = Allocate(0x88);
            result = memory ? FUN_14120ca70(memory, owner, source, flags) : 0;
        }
    }
    result->Setup(flags);
    return result;
}
}   // namespace f4m_1411fdf50
