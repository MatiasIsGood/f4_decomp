// src/f4staging/f4blk_141080000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14108f140
namespace f4m_14108f140 {
class Actor;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class CombatController;
class TESForm;
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion() const;
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  template <class T> void Read(T &value) {
    LoadDataEndian(&value, sizeof(value), sizeof(value));
  }
  void Read(NiPoint3 &value) {
    LoadDataEndian(&value, sizeof(value), sizeof(float));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  void LoadGame(BGSLoadGameBuffer *);
};
class AITimeStamp {
public:
  float time;
  void LoadGame(BGSLoadGameBuffer *);
};
class AITimer {
public:
  float start, interval;
  void LoadGame(BGSLoadGameBuffer *);
};
class CombatUnreachableTarget {
public:
  ActorHandle hTarget;
  BGSWorldLocation TargetLocation;
  float fDistance;
  AITimeStamp fTimeStamp;
};
class UnreachableLocation {
public:
  BGSWorldLocation Location;
  AITimeStamp fTimeStamp;
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void DeleteThis();
  volatile long refCount;
};
template <class T> class NiPointer {
public:
  T *object;
  ~NiPointer() {
    T *old = object;
    if (old) {
      unsigned count = _InterlockedDecrement(&old->refCount);
      if (!count)
        old->DeleteThis();
    }
  }
  void operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->refCount);
        if (!count)
          old->DeleteThis();
      }
    }
  }
};
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
  void RemoveAt(unsigned index) {
    unsigned tail = size - index - 1;
    unsigned moved = tail < 1 ? tail : 1;
    (*this)[index].~T();
    MoveItems(this->data, index, size - moved, moved, sizeof(T));
    --size;
  }
};
class CombatThreatMap {
public:
  CombatThreat *GetThreat(unsigned);
};
extern CombatThreatMap *DAT_1458d3478;
extern bool FUN_14001de60(BGSLoadGameBuffer *, ActorHandle &);
extern bool FUN_141091b90(void *, unsigned);
extern bool FUN_141091c30(void *, unsigned);
extern bool FUN_141091a60(void *, unsigned);
enum ACTOR_LOS_LOCATION : int;
class CombatState {
public:
  BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>
      UnreachableTargetArray;
  CombatController *pCombatController;
  bool bTargetDetected;
  bool bTargetLost;
  bool bTargetKnown;
  bool bTargetSuspected;
  bool bTargetInvestigated;
  bool bTargetConfirmed;
  bool bTargetLOS;
  bool bTarget360LOS;
  bool bTargetObstructed;
  ACTOR_LOS_LOCATION eTargetLOSLocation;
  NiPoint3 TargetLastSeenLocation;
  NiPoint3 TargetLastVisibleLocation;
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp fTargetLastDetectedTimeStamp;
  AITimeStamp fTargetLastObstructedTimeStamp;
  float fTargetVisibility;
  AITimeStamp fLastAttackTimeStamp;
  AITimeStamp fLastAttackedTimeStamp;
  AITimeStamp fLastDamagedTimeStamp;
  AITimeStamp fLastIncapacitatedTimeStamp;
  AITimeStamp fPathStartedTimeStamp;
  bool bInitializing;
  bool bFleeing;
  unsigned char cStartingConfidence;
  unsigned char cCurrentConfidence;
  float fThreatRatio;
  float fConfidenceModifier;
  float fContinuousDamageTaken;
  float fThreatScore;
  BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator>
      AnticipatedThreatArray;
  BSTArray<UnreachableLocation, BSTArrayHeapAllocator> UnreachableLocations;
  AITimer ThreatRatioUpdateTimer;
  AITimer ThreatUpdateTimer;
  void LoadGame(BGSLoadFormBuffer *);
};
// src: PC_PDB_2019 0x14108f140
void CombatState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  apLoadGameBuffer->Read(bTargetDetected);
  apLoadGameBuffer->Read(bTargetLost);
  apLoadGameBuffer->Read(bTargetKnown);
  apLoadGameBuffer->Read(bTargetSuspected);
  if (apLoadGameBuffer->GetVersion() >= 20)
    apLoadGameBuffer->Read(bTargetInvestigated);
  apLoadGameBuffer->Read(bTargetConfirmed);
  apLoadGameBuffer->Read(bTargetLOS);
  apLoadGameBuffer->Read(bTarget360LOS);
  apLoadGameBuffer->Read(bTargetObstructed);
  apLoadGameBuffer->Read(eTargetLOSLocation);
  apLoadGameBuffer->Read(TargetLastSeenLocation);
  apLoadGameBuffer->Read(TargetLastVisibleLocation);
  apLoadGameBuffer->Read(fTargetVisibility);
  apLoadGameBuffer->Read(fThreatScore);
  apLoadGameBuffer->Read(cStartingConfidence);
  apLoadGameBuffer->Read(cCurrentConfidence);
  apLoadGameBuffer->Read(fConfidenceModifier);
  apLoadGameBuffer->Read(fThreatRatio);
  apLoadGameBuffer->Read(bFleeing);
  apLoadGameBuffer->Read(fContinuousDamageTaken);
  fTargetLastSeenTimeStamp.LoadGame(apLoadGameBuffer);
  fTargetLastDetectedTimeStamp.LoadGame(apLoadGameBuffer);
  fTargetLastObstructedTimeStamp.LoadGame(apLoadGameBuffer);
  fLastAttackTimeStamp.LoadGame(apLoadGameBuffer);
  fLastAttackedTimeStamp.LoadGame(apLoadGameBuffer);
  fLastDamagedTimeStamp.LoadGame(apLoadGameBuffer);
  fLastIncapacitatedTimeStamp.LoadGame(apLoadGameBuffer);
  fPathStartedTimeStamp.LoadGame(apLoadGameBuffer);
  unsigned targets = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_141091b90(&UnreachableTargetArray, targets);
  for (unsigned i = 0; i < targets; ++i) {
    CombatUnreachableTarget &target = UnreachableTargetArray[i];
    FUN_14001de60(apLoadGameBuffer, target.hTarget);
    if (apLoadGameBuffer->GetVersion() >= 8)
      target.TargetLocation.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->Read(target.fDistance);
    if (apLoadGameBuffer->GetVersion() >= 8)
      target.fTimeStamp.LoadGame(apLoadGameBuffer);
  }
  unsigned locations = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_141091c30(&UnreachableLocations, locations);
  for (unsigned i = 0; i < locations; ++i) {
    UnreachableLocation &entry = UnreachableLocations[i];
    entry.Location.LoadGame(apLoadGameBuffer);
    entry.fTimeStamp.LoadGame(apLoadGameBuffer);
  }
  unsigned threats = apLoadGameBuffer->LoadVariableSizedValue();
  FUN_141091a60(&AnticipatedThreatArray, threats);
  for (unsigned i = 0; i < threats; ++i) {
    NiPointer<CombatThreat> &threat = AnticipatedThreatArray[i];
    unsigned ithreatID = 0;
    apLoadGameBuffer->LoadFormID(ithreatID);
    threat = DAT_1458d3478->GetThreat(ithreatID);
  }
  for (unsigned i = 0, count = AnticipatedThreatArray.size; i < count; ++i) {
    if (!AnticipatedThreatArray[i].object) {
      AnticipatedThreatArray.RemoveAt(i);
      --i;
      --count;
    }
  }
  apLoadGameBuffer->Read(bInitializing);
  ThreatRatioUpdateTimer.LoadGame(apLoadGameBuffer);
  ThreatUpdateTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_14108f140

// @f4 0x14108f6f0
namespace f4m_14108f6f0 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual uint32_t unknown010();
};

bool FUN_14108f6f0(void* context, Interface* object, uint32_t expected)
{
    return object->unknown010() == expected;
}
}   // namespace f4m_14108f6f0

// @f4 0x14108f720
namespace f4m_14108f720 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual uint32_t unknown010();
};

bool FUN_14108f720(Interface* object, uint32_t value)
{
    return object->unknown010() == value;
}
}   // namespace f4m_14108f720

// @f4 0x14108f760
namespace f4m_14108f760 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14108f760(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14108f760

// @f4 0x14108f7e0
namespace f4m_14108f7e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14108f7e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14108f7e0

// @f4 0x14108f870
namespace f4m_14108f870 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14108f870(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14108f870

// @f4 0x14108f890
namespace f4m_14108f890 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14108f890(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14108f890

// @f4 0x14108f8e0
namespace f4m_14108f8e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14108f8e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14108f8e0

// @f4 0x14108f930
namespace f4m_14108f930 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14108f930(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14108f930

// @f4 0x14108f990
namespace f4m_14108f990 {
// src: PC_PDB_2019 0x14108f990
// Game/AI/Combat/CombatState.cpp

class Actor;
class TESForm;

extern const float DAT_145ac7a08;

struct NiPoint3
{
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

class BGSWorldLocation
{
public:
    BGSWorldLocation(const BGSWorldLocation& aSrc) : Point(aSrc.Point), pSpace(aSrc.pSpace) {}

    NiPoint3 Point;     // 0x00
    TESForm* pSpace;    // 0x10
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aSrc) : uiValue(aSrc.uiValue) {}

    unsigned int uiValue;  // 0x00
};

template <class T, class Storage>
class BSPointerHandle : public Storage
{
public:
    BSPointerHandle(const BSPointerHandle& aSrc) : Storage(aSrc) {}
};

class CombatUnreachableTarget
{
public:
    CombatUnreachableTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aTarget,
                            BGSWorldLocation aLocation,
                            float aTime)
        : hTarget(aTarget), Location(aLocation), fTime(aTime), fTimeout(DAT_145ac7a08)
    {
    }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x00
    BGSWorldLocation Location;                                       // 0x08
    float fTime;                                                     // 0x20
    float fTimeout;                                                  // 0x24
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1, class P2>
    void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1, P2 aP2)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1, aP2);
        return uiIndex;
    }
};

typedef BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> CombatUnreachableTargetArray;

template unsigned int CombatUnreachableTargetArray::Add<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BGSWorldLocation, float>(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aP0, BGSWorldLocation aP1, float aP2);
}   // namespace f4m_14108f990

// @f4 0x14108fa50
namespace f4m_14108fa50 {
// The element appended to the array.  src: reasoned name
struct Element
{
    float m_fX;          // 0x00
    float m_fY;          // 0x04
    float m_fZ;          // 0x08
    uint32_t m_uiUnk0C;  // 0x0c
    void* m_pData;       // 0x10
    float m_fW;          // 0x18
    uint32_t m_uiUnk1C;  // 0x1c
};

// The source data copied into the new element.  src: reasoned name
struct Source
{
    float m_fX;          // 0x00
    float m_fY;          // 0x04
    float m_fZ;          // 0x08
    uint32_t m_uiUnk0C;  // 0x0c
    void* volatile m_pData; // 0x10
};

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor
{
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// The heap-backed array of elements.  src: reasoned name
struct ElementArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern "C" char DAT_142c4a948[];

// Appends an element built from the source and the weight.  src: reasoned name
uint32_t FUN_14108fa50(ElementArray* self, const Source* pSource, float fW)
{
    uint32_t capacity = self->allocator.capacity;

    StackFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &self->allocator;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(Element));

    if (index != (uint32_t)-1)
    {
        float fX = pSource->m_fX;
        float fY = pSource->m_fY;
        float fZ = pSource->m_fZ;
        Element* pElement = (Element*)((char*)self->allocator.data + (uint64_t)index * sizeof(Element));
        void* pData = pSource->m_pData;
        if (pElement != NULL)
        {
            pElement->m_pData = pData;
            pElement->m_fX = fX;
            pElement->m_fY = fY;
            pElement->m_fZ = fZ;
            pElement->m_fW = fW;
        }
    }
    return index;
}
}   // namespace f4m_14108fa50

// @f4 0x14108fb20
namespace f4m_14108fb20 {
// src: PC_PDB_2019 0x14108fb20
// BSTArray<CombatUnreachableTarget,BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BGSWorldLocation,float>
// (Game/AI/Combat/CombatState.cpp)

extern float DAT_145ac7a08;

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESForm;
class Actor;

struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
    BGSWorldLocation() {}
    BGSWorldLocation(const BGSWorldLocation& o) : Point(o.Point), pSpace(o.pSpace) {}
};

template <unsigned N, unsigned M>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Base(o) {}
};

class AITimeStamp {
public:
    float fTimeStamp;
    AITimeStamp() : fTimeStamp(DAT_145ac7a08) {}
};

class CombatUnreachableTarget {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSWorldLocation TargetLocation;
    float fDistance;
    AITimeStamp fTimeStamp;

    CombatUnreachableTarget(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& h, const BGSWorldLocation& loc, float dist)
        : hTarget(h), TargetLocation(loc), fDistance(dist) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0, class A1, class A2>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0, A1 aP1, A2 aP2);
};

template <class T, class Allocator>
template <class A0, class A1, class A2>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0, A1 aP1, A2 aP2)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0, aP1, aP2);
        ++p;
    }
}

template void BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BGSWorldLocation, float>(unsigned int, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BGSWorldLocation, float);
}   // namespace f4m_14108fb20

// @f4 0x14108fcd0
namespace f4m_14108fcd0 {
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

class UnreachableLocation {
public:
    UnreachableLocation(const BGSWorldLocation& point, float time)
        : location(point), timestamp(time) {}
    BGSWorldLocation location;
    float timestamp;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P, class Q> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

template<> template<>
// src: PC_PDB_2019 0x14108fcd0
void BSTArray<UnreachableLocation, BSTArrayHeapAllocator>::ConstructItems<BGSWorldLocation, float>(
    unsigned aiStartIndex, unsigned aiCount, BGSWorldLocation aP0, float aP1)
{
    UnreachableLocation* next = static_cast<UnreachableLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) UnreachableLocation(aP0, aP1);
}
}   // namespace f4m_14108fcd0

// @f4 0x14108fe10
namespace f4m_14108fe10 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14108fe10Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown14108fe10Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown14108fe10Object {
public:
    virtual ~Unknown14108fe10Object();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown14108fe10Object.
class Unknown14108fe10Ptr {
public:
    Unknown14108fe10Ptr(const Unknown14108fe10Ptr& other) : object(other.object)
    {
        Unknown14108fe10Object* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown14108fe10Ptr& operator=(const Unknown14108fe10Ptr& other)
    {
        Unknown14108fe10Object* old = object;
        Unknown14108fe10Object* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    Unknown14108fe10Object* object;
};

// A position in the array.
class Unknown14108fe10Iterator {
public:
    explicit Unknown14108fe10Iterator(Unknown14108fe10Ptr* item) : item(item) {}
    Unknown14108fe10Ptr& operator*() const { return *item; }
    Unknown14108fe10Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14108fe10Iterator& other) const { return item != other.item; }

    Unknown14108fe10Ptr* item;
};

class Unknown14108fe10Array;

void FUN_141091a60(Unknown14108fe10Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown14108fe10Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14108fe10Iterator begin()
    {
        Unknown14108fe10Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown14108fe10Ptr*>(data);
        }
        return Unknown14108fe10Iterator(first);
    }
    Unknown14108fe10Iterator end()
    {
        Unknown14108fe10Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown14108fe10Ptr*>(data) + size;
        }
        return Unknown14108fe10Iterator(last);
    }

    Unknown14108fe10Ptr& operator[](uint32_t index) { return static_cast<Unknown14108fe10Ptr*>(data)[index]; }

    void Add(const Unknown14108fe10Ptr& item)
    {
        Unknown14108fe10Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14108fe10Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown14108fe10Ptr*>(data) + index) Unknown14108fe10Ptr(item);
        }
    }

};

// The scrap-heap block of a BSTArray.
class Unknown14108fe10ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of references on the scrap allocator.
class Unknown14108fe10ScrapArray : public Unknown14108fe10ScrapAllocator, public BSTArrayBase {
public:
    Unknown14108fe10Iterator begin()
    {
        Unknown14108fe10Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown14108fe10Ptr*>(data);
        }
        return Unknown14108fe10Iterator(first);
    }
    Unknown14108fe10Iterator end()
    {
        Unknown14108fe10Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown14108fe10Ptr*>(data) + size;
        }
        return Unknown14108fe10Iterator(last);
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool FUN_14108fe10(Unknown14108fe10Array& other);
};

bool Unknown14108fe10ScrapArray::FUN_14108fe10(Unknown14108fe10Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        FUN_141091a60(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown14108fe10Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &other;
            if (!FUN_141b10f40(&other, functor, other.capacity, size, sizeof(Unknown14108fe10Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown14108fe10Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown14108fe10Ptr));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown14108fe10Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_14108fe10

// @f4 0x14108fff0
namespace f4m_14108fff0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14108fff0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14108fff0
