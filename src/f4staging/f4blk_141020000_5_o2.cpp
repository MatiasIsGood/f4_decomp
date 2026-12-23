// src/f4staging/f4blk_141020000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141025280
namespace f4m_141025280 {
class NiPoint3 {
public:
    float x, y, z;

    float SqrLength() const { return x * x + y * y + z * z; }

    NiPoint3() {}
    NiPoint3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
};

struct SlabSegment {
    NiPoint3 origin;
    NiPoint3 direction;
    float lengthSquared;

    SlabSegment(const NiPoint3& start, const NiPoint3& end)
        : origin(start)
    {
        direction.x = end.x - origin.x;
        direction.y = end.y - origin.y;
        direction.z = end.z - origin.z;
        lengthSquared = direction.SqrLength();
    }
};

struct OrientedSlabBox {
    unsigned char header[0x10];
    float axes[3][4];
    NiPoint3 center;
    NiPoint3 halfExtents;
};

bool ClipSegmentToOrientedBox(const SlabSegment&, const OrientedSlabBox&, float& enter, float& exit);

class CombatCluster {
public:
    bool CheckStraightLine(const NiPoint3& start, NiPoint3& end) const;

private:
    unsigned char clusterData[0x30];
    OrientedSlabBox bounds;
};

// src: PC_PDB_2019 0x141025280
bool CombatCluster::CheckStraightLine(const NiPoint3& start, NiPoint3& end) const
{
    struct ClipFractions {
        float entry;
        float exit;
    };
    ClipFractions fractions = {};
    const SlabSegment segment(start, end);
    if (ClipSegmentToOrientedBox(segment, bounds, fractions.entry, fractions.exit) && !(fractions.entry > 0.0f)) {
        const float fraction = fractions.exit;
        const NiPoint3& direction = segment.direction;
        end = direction * fraction + start;
        return false;
    }
    return true;
}
}   // namespace f4m_141025280

// @f4 0x141025450
namespace f4m_141025450 {
// FUN_141025450: reads a global word.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned short DAT_145ad76d4;
unsigned short FUN_141025450(void* self) { return DAT_145ad76d4; }
}   // namespace f4m_141025450

// @f4 0x141025580
namespace f4m_141025580 {
class CombatClusterLoadBuffer;
uint32_t FUN_140d06dc0(CombatClusterLoadBuffer* buffer);                                                 // reads a packed count
void FUN_14001de60(CombatClusterLoadBuffer* buffer, uint32_t* formID);                                   // reads a form ID
void FUN_1408c9d80(CombatClusterLoadBuffer* buffer, void* value);                                        // reads an area's shape
void FUN_140d06e20(CombatClusterLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);    // reads raw bytes

// src: the array layout used by FUN_1400265b0 (data, capacity, size)
struct CombatClusterHandleArray {
    uint32_t* data;       // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};
bool FUN_1400265b0(CombatClusterHandleArray* array, uint32_t count);  // sets the array's size

// src: RTTI (.?AVCombatCluster@@); fields from this function
struct CombatClusterLoadView {
    uint8_t unk00[0x10];
    CombatClusterHandleArray unk10;   // 10
    uint8_t unk28[0x8];
    uint8_t unk30[0x60];              // 30 (an area shape)
    uint32_t unk90;                   // 90
};

void FUN_14108b4c0(CombatClusterLoadView* cluster, CombatClusterLoadBuffer* buffer);  // the base class's load

// src: RTTI (slot 4 of CombatCluster's vtable); the function's name is not known. Loads the base, the form ID array
// at +0x10 (count, then one form ID per element), the area shape at +0x30 and the 4-byte field at +0x90.
void FUN_141025580(CombatClusterLoadView* cluster, CombatClusterLoadBuffer* buffer)
{
    FUN_14108b4c0(cluster, buffer);
    uint32_t count = FUN_140d06dc0(buffer);
    FUN_1400265b0(&cluster->unk10, count);
    for (uint32_t i = 0; i < count; ++i) {
        FUN_14001de60(buffer, &cluster->unk10.data[i]);
    }
    FUN_1408c9d80(buffer, cluster->unk30);
    FUN_140d06e20(buffer, &cluster->unk90, 4, 4);
}
}   // namespace f4m_141025580

// @f4 0x141025620
namespace f4m_141025620 {
extern uint32_t DAT_145ad7724;
extern const char DAT_142d5bbc8[];
extern uint32_t DAT_145ad7720;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_141025620()
{
    if ((DAT_145ad7724 & 1) == 0) {
        DAT_145ad7724 |= 1;
        DAT_145ad7720 = FUN_14108a550(DAT_142d5bbc8);
    }
    return DAT_145ad7720;
}
}   // namespace f4m_141025620

// @f4 0x141025660
namespace f4m_141025660 {
struct Heap;
extern Heap DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(Heap *, int *);
extern void *FUN_141b0efd0(Heap *, size_t, unsigned, bool);
static inline void *allocate(size_t size) {
  if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980,size,0,false);
}
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct GroupArray {
  BSTArrayHeapAllocator storage; BSTArrayBase length;
  GroupArray() { FUN_141b10fd0(&storage); FUN_141b10d00(&length); }
};
struct CombatGroup;
extern long DAT_145c08e70;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&DAT_145c08e70); }
};
struct CombatGroupDetectionListener : NiRefObject {
  virtual ~CombatGroupDetectionListener();
  CombatGroup *group;
  CombatGroupDetectionListener(CombatGroup *owner) : group(owner) {}
};
struct Blackboard { char state[0x50]; };
extern Blackboard *FUN_141001430(Blackboard *);

struct Point { float x,y,z; Point(const Point &p) : x(p.x), y(p.y), z(p.z) {} };
extern Point DAT_145c08da0;
extern float DAT_14371d0f0, DAT_145ac7a08;
struct CombatTimer {
  float started, duration;
  CombatTimer() : started(-FLT_MAX), duration(-FLT_MAX) {}
  void start(float interval) { started = DAT_145ac7a08; duration = interval; }
};
struct SearchLocation {
  Point point;
  void *world;
  SearchLocation() : point(DAT_145c08da0), world(0) {}
};
struct BSReadWriteLock;
extern BSReadWriteLock FUN_141b10910();
struct BSReadWriteLock {
  unsigned writerThread;
  volatile unsigned count;
  BSReadWriteLock() {}
};
struct CombatGroup {
  unsigned id, groupIndex;
  GroupArray targets, members;
  CombatGroupDetectionListener *listener;
  GroupArray allies;
  CombatTimer update, threat, dialogue, detection;
  Blackboard *blackboard;
  float nearestMember, farthestMember, nearestTarget, farthestTarget, strength, threatRatio;
  unsigned searchState;
  struct SearchState {
    void *gridMap;
  CombatTimer searchUpdate, areaUpdate;
  float searchTimestamp;
  unsigned targetHandle;
    SearchState() : searchTimestamp(-FLT_MAX) { gridMap = 0; targetHandle = 0; }
  } search;
  SearchLocation location;
  float searchRadius;
  GroupArray searchLocations, searchDoors;
  unsigned searches, fleeing, fighting;
  unsigned char musicState;
  BSReadWriteLock lock;
  CombatGroup(unsigned groupID);
};
// src: detection-listener RTTI, combat timer and group layouts.
CombatGroup::CombatGroup(unsigned groupID) : id(groupID), groupIndex(0), listener(0),
  nearestMember(-1.f), farthestMember(-1.f), nearestTarget(-1.f), farthestTarget(-1.f),
  strength(-1.f), threatRatio(-1.f), searchState(0),  
   searchRadius(0.f), searches(0), fleeing(0), fighting(0), musicState(0xff), lock(FUN_141b10910()) {
  threat.start(DAT_14371d0f0);
  update.duration = -1.f;
  Blackboard *board = static_cast<Blackboard *>(allocate(sizeof(Blackboard)));
  blackboard = board ? FUN_141001430(board) : 0;
  void *storage = allocate(sizeof(CombatGroupDetectionListener));
  CombatGroupDetectionListener *next = storage ? new (storage) CombatGroupDetectionListener(this) : 0;
  CombatGroupDetectionListener *old = listener;
  if (old != next) {
    if (next) _InterlockedIncrement(&next->references);
    listener = next;
    if (old) { unsigned remaining = _InterlockedDecrement(&old->references); if (!remaining) old->DeleteThis(); }
  }
}
}   // namespace f4m_141025660

// @f4 0x141025d50
namespace f4m_141025d50 {
extern "C" unsigned DAT_1467347b4;            // _tls_index // src: PDB 1.10.155
extern "C" __declspec(thread) int DAT_146a8c9c0; // thread-local marker // src: PDB 1.10.155
extern unsigned __int64 DAT_1459d9dc8;        // CombatManager::QInstancePtr // src: PDB 1.10.155

struct Actor;                                 // src: PDB 1.10.155

struct BSReadWriteLock                        // src: PDB 1.10.155
{
    uint32_t writerThread;
    volatile uint32_t lock;
};

// BSReadWriteLock::LockForWrite // src: PDB 1.10.155
extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

// BSReadWriteLock::UnlockWrite // src: PDB 1.10.155
extern "C" void FUN_141b10c00(BSReadWriteLock* lock);

// BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> // src: PDB 1.10.155
struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock)
    {
        FUN_141b109b0(pLock);
    }
    ~BSAutoWriteLock()
    {
        if (pLock)
            FUN_141b10c00(pLock);
    }
};

struct AITimer                                // src: PDB 1.10.155
{
    float fStartTime;
    float fTargetTime;
};

struct CombatTarget                           // src: PDB 1.10.155
{
    char pad[0xd0];
};

struct CombatTargetArray                      // BSTArray<CombatTarget,BSTArrayHeapAllocator> // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatGroup                            // src: PDB 1.10.155
{
    unsigned int uiGroupID;                   // 0x00
    unsigned int uiGroupNum;                  // 0x04
    CombatTargetArray TargetArray;            // 0x08
    char pad20[0x38];                         // 0x20
    AITimer CombatStrengthTimer;              // 0x58
    char pad60[0xc0];                         // 0x60
    BSReadWriteLock Lock;                     // 0x120
};

// Saves the thread-local marker on entry; restores on exit.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 113; }
    ~Marker() { DAT_146a8c9c0 = saved; }
};

// CombatTarget::CombatTarget // src: PDB 1.10.155
extern "C" CombatTarget* FUN_141024170(CombatTarget* target, Actor* apActor);

// CombatGroup::IsTarget // src: PDB 1.10.155
extern "C" bool FUN_141025f90(CombatGroup* group, Actor* apActor);

// CombatGroup::CheckSplitGroupForTarget // src: PDB 1.10.155
extern "C" bool FUN_1410261a0(CombatGroup* group, Actor* apActor);

// CombatGroup::IsMember // src: PDB 1.10.155
extern "C" bool FUN_1410267e0(CombatGroup* group, Actor* apActor);

// CombatGroup::AddDetectionListenerForTarget // src: PDB 1.10.155
extern "C" void FUN_141030370(CombatGroup* group, Actor* apActor);

// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Add // src: PDB 1.10.155
extern "C" void FUN_14103a530(CombatTargetArray* array, CombatTarget* target);

// CombatManager::NotifyCombatGroupAddedTarget // src: PDB 1.10.155
extern "C" void FUN_141085560(unsigned __int64 manager, CombatGroup* group, Actor* apActor);

// CombatGroup::AddTarget // src: PDB 1.10.155
bool FUN_141025d50(CombatGroup* this_, Actor* apActor)
{
    Marker marker;

    if (!apActor)
        return false;

    if (FUN_141025f90(this_, apActor))
        return true;

    if (!FUN_1410261a0(this_, apActor))
        return false;

    if (FUN_1410267e0(this_, apActor))
        return false;

    BSAutoWriteLock lock(this_->Lock);
    CombatTarget target;
    FUN_14103a530(&this_->TargetArray, FUN_141024170(&target, apActor));
    FUN_141085560(DAT_1459d9dc8, this_, apActor);
    FUN_141030370(this_, apActor);
    this_->CombatStrengthTimer.fTargetTime = -1.0f;
    return true;
}
}   // namespace f4m_141025d50

// @f4 0x141025f10
namespace f4m_141025f10 {
extern uint32_t DAT_1438cce04;

class Actor {
public:
    uint8_t pad[0x28];
    uint32_t flags;
};

class HandleManager;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    BSUntypedPointerHandle() : handle(0) {}
};

template <class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle() {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* obj);
};

struct CombatTarget {
    uint32_t targetHandle;
    uint8_t pad[0xcc];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

class CombatGroup {
private:
    void RemoveTarget(unsigned int index);

public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;

    // src: PC_PDB_2019 0x141025f10
    void RemoveTarget(Actor* apActor);
};

void CombatGroup::RemoveTarget(Actor* apActor) {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    if (apActor && (apActor->flags & 0x3FF) == 0) {
        hActor.handle.handle = DAT_1438cce04;
    } else {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > tmp =
            BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
        hActor = tmp;
    }

    uint32_t count = TargetArray.size;
    for (uint32_t i = 0; i < count; ++i) {
        if (TargetArray[i].targetHandle == hActor.handle.handle) {
            RemoveTarget(i);
            return;
        }
    }
}
}   // namespace f4m_141025f10
