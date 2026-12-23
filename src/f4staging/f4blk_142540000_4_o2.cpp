// src/f4staging/f4blk_142540000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x142544000
namespace f4m_142544000 {
class MovementAgentActorAvoider;

void FUN_142544000(MovementAgentActorAvoider*)
{
}
}   // namespace f4m_142544000

// @f4 0x142544010
namespace f4m_142544010 {
struct RenderResource
{
    virtual ~RenderResource();
    long references;
};

struct ResourcePtr
{
    RenderResource* resource;

    void Assign(RenderResource* replacement)
    {
        RenderResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                delete previous;
        }
    }
};

struct ResourceBinding
{
    uint64_t bindingState[4];
    ResourcePtr current;
};

void FUN_1424c2730(RenderResource* resource, uint32_t state);

void FUN_142544010(ResourceBinding* binding, const ResourcePtr& source)
{
    binding->current.Assign(source.resource);
    FUN_1424c2730(binding->current.resource, 2);
}
}   // namespace f4m_142544010

// @f4 0x142544060
namespace f4m_142544060 {
class BSPathingRequest;

class MovementActorAvoidanceParameters {
public:
  char pad0[0x18];
  unsigned Flags;
};
class MovementAvoidancePriority {
public:
  int iPriority;
  unsigned uiFlags;
};

extern MovementActorAvoidanceParameters &FUN_1424c28a0(BSPathingRequest *self) throw();
extern bool FUN_1425626d0(const MovementActorAvoidanceParameters *self, unsigned int aiThisActorID,
                          const MovementAvoidancePriority &arThisActorPriority, unsigned int aiOtherActorID,
                          const MovementAvoidancePriority &arOtherActorPriority) throw();

extern bool DAT_1438aa330;
extern float DAT_1438aa3f0;
extern char DAT_1465948e0[];
extern char DAT_146594c48[];

struct AvoidActorInfo {
  NiPoint3 CurrentLocation, AvoidNodeLocation, MovementDirection;
  MovementAvoidancePriority Priority;
  unsigned iActorID;
  float fActorRadius, fTimeSinceLastCheck, fMovementSpeed;
  bool bTriggerRepath;
};

class IMovementPathManager {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void GetDistanceToStoppingPoint(float &arDistance) const;
};
class IMovementQuerySpeed {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual float GetSpeed() const;
};
class IMovementControllerRegisterInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void *QueryInterface(const void *apID) const;
};

class IMovementState {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual float GetWidth() const;
  virtual float GetLength() const;
  virtual float GetHeight() const;
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual bool IsMoving() const;
};

struct MovementPathManagerUpdateData {
  float fTimeDelta;
};
struct MovementPathManagerAgentReturnData {
  int eResult;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pAgentName;
  IMovementState *pMovementState;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent {
public:
  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                 MovementPathManagerAgentReturnData &arReturnData) = 0;
};
class IMovementQueryActorAvoidance { public: virtual ~IMovementQueryActorAvoidance(); };

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent, public IMovementQueryActorAvoidance {
public:
  enum STATE { STATE_NONE };
  unsigned MyID;
  IMovementControllerRegisterInterface *pRegisterInterface;
  BSPathingRequest *spRequest;
  struct {
    AvoidActorInfo *data;
    unsigned capacity;
    unsigned pad;
    unsigned size;
  } AvoidActorsA;
  MovementAvoidancePriority Priority;
  STATE eState;

  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                 MovementPathManagerAgentReturnData &arReturnData);
private:
  void UpdateAvoidActors(float afTimeDelta);
};

// src: PC_PDB_2019 0x142544060
void MovementAgentActorAvoider::PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                                  MovementPathManagerAgentReturnData &arReturnData) {
  arReturnData.eResult = 0;
  if (DAT_1438aa330 && eState == STATE_NONE) {
    if (spRequest && (FUN_1424c28a0(spRequest).Flags & 3) == 1)
      return;
    UpdateAvoidActors(arUpdateData.fTimeDelta);
    IMovementPathManager *pPathManager =
        pRegisterInterface ? static_cast<IMovementPathManager *>(pRegisterInterface->QueryInterface(DAT_1465948e0)) : 0;
    float fdistanceToStopingPoint = 0.0f;
    if (pPathManager)
      pPathManager->GetDistanceToStoppingPoint(fdistanceToStopingPoint);
    if (fdistanceToStopingPoint > pMovementState->GetLength() * 0.5f) {
      for (unsigned i = 0; i < AvoidActorsA.size && arReturnData.eResult == 0; ++i) {
        AvoidActorInfo &rinfo = AvoidActorsA.data[i];
        if (FUN_1425626d0(&FUN_1424c28a0(spRequest), MyID, Priority, rinfo.iActorID, rinfo.Priority)) {
          if (rinfo.bTriggerRepath) {
            arReturnData.eResult = 3;
          } else if (pMovementState->IsMoving() && pRegisterInterface) {
            IMovementQuerySpeed *pSpeed =
                static_cast<IMovementQuerySpeed *>(pRegisterInterface->QueryInterface(DAT_146594c48));
            if (pSpeed) {
              float fMinSpeed = DAT_1438aa3f0;
              if (pSpeed->GetSpeed() > fMinSpeed)
                arReturnData.eResult = 4;
            }
          }
        }
      }
    }
  }
}
}   // namespace f4m_142544060

// @f4 0x142544610
namespace f4m_142544610 {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_guard;
    char m_pad_0x30[0x8];
    int m_value;
};

void FUN_142544610(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace f4m_142544610

// @f4 0x142544630
namespace f4m_142544630 {
// A reference-counted engine object.  src: reasoned name
struct RefObject {
    void** vtbl;              // 0x00
    volatile long refCount;   // 0x08
};

// The owning object: the released reference, the array data and its size.
// src: reasoned name
struct Owner {
    unsigned char unknown000[0x20];
    RefObject* object;        // 0x20
    void* arrayData;          // 0x28
    unsigned char unknown030[8];
    uint32_t arraySize;       // 0x38
};

// Destroys the object through its first virtual.  src: reasoned name
typedef void (__fastcall* DeleteThisFn)(RefObject*, uint32_t);
struct RefVtbl {
    DeleteThisFn deleteThis;  // 0x00
};

// Drops the owned reference and empties the array bookkeeping.
// src: reasoned name
void FUN_142544630(Owner* self)
{
    RefObject* object = self->object;
    if (object != NULL) {
        self->object = NULL;
        if (_InterlockedDecrement(&object->refCount) == 0)
            ((RefVtbl*)object->vtbl)->deleteThis(object, 1);
    }

    if (self->arrayData != NULL)
        self->arraySize = 0;
}
}   // namespace f4m_142544630

// @f4 0x142544680
namespace f4m_142544680 {
struct Point {
  float x, y, z;
  float DistanceSquared(const Point &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct ActorMotion;
struct MotionQueries {
  void (*baseMethods[3])();
  void (*getPosition)(ActorMotion *, Point &);
  void (*movementMethods[7])();
  float (*getRadius)(ActorMotion *);
};
struct ActorMotion {
  MotionQueries *queries;
};
struct AvoidanceObstacle {
  Point position;
  float motion[9];
  float radius;
  float parameters[3];
};
struct AvoidanceQuery {
  void *dispatch;
  void *state[2];
  void *active;
  AvoidanceObstacle *obstacles;
  unsigned capacity;
  unsigned allocation;
  unsigned count;
};
struct MovementAgentActorAvoider {
  void *dispatch;
  void *movementState;
  ActorMotion *actor;
  void *agentState[2];
  AvoidanceQuery query;
};

bool FUN_142544680(AvoidanceQuery *query, float margin) {
  bool hit = query->active != 0;
  if (hit) {
    hit = false;
    MovementAgentActorAvoider *avoider =
        reinterpret_cast<MovementAgentActorAvoider *>(
            reinterpret_cast<char *>(query) -
            offsetof(MovementAgentActorAvoider, query));
    Point position;
    avoider->actor->queries->getPosition(avoider->actor, position);
    float radius = avoider->actor->queries->getRadius(avoider->actor);

    for (unsigned i = 0; i < query->count && !hit; ++i) {

      float reach = radius + margin + query->obstacles[i].radius;
      hit = query->obstacles[i].position.DistanceSquared(position) <
            reach * reach;
    }
  }
  return hit;
}
}   // namespace f4m_142544680

// @f4 0x142544b90
namespace f4m_142544b90 {
struct BSPathingRequest;   // src: PDB 1.10.155

// BSPathingStreamWrite vtable, the serialization entry points in slot order.  // src: PDB 1.10.155
struct BSPathingStreamWrite;
struct BSPathingStreamWriteVtbl {
    bool(__fastcall* DoWrite)(BSPathingStreamWrite*, const void*);
    bool(__fastcall* DoWrite_2)(BSPathingStreamWrite*, float);
    bool(__fastcall* DoWrite_3)(BSPathingStreamWrite*, unsigned __int64);
    bool(__fastcall* DoWrite_4)(BSPathingStreamWrite*, __int64);
    bool(__fastcall* DoWrite_5)(BSPathingStreamWrite*, unsigned int);
    bool(__fastcall* DoWrite_6)(BSPathingStreamWrite*, int);
    bool(__fastcall* DoWrite_7)(BSPathingStreamWrite*, unsigned __int16);
    bool(__fastcall* DoWrite_8)(BSPathingStreamWrite*, __int16);
    bool(__fastcall* DoWrite_9)(BSPathingStreamWrite*, unsigned __int8);
    bool(__fastcall* DoWrite_10)(BSPathingStreamWrite*, char);
    bool(__fastcall* DoWrite_11)(BSPathingStreamWrite*, bool);
    bool(__fastcall* DoWriteNumericID)(BSPathingStreamWrite*, unsigned int);
    bool(__fastcall* DoWritePathingRequest)(BSPathingStreamWrite*, const void*);
};

struct BSPathingStreamWrite {
    BSPathingStreamWriteVtbl* vtable;
};

struct AvoidActorInfo;   // src: PDB 1.10.155

// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct MovementAvoidancePriority {
    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// The members of MovementAgentActorAvoider this function touches.  // src: PDB 1.10.155
struct MovementAgentActorAvoider {
    char pad[0x40];
    BSPathingRequest* spRequest;          // +0x40 BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>
    AvoidActorInfoArray AvoidActorsA;     // +0x48
    MovementAvoidancePriority Priority;   // +0x60
    enum STATE {
        FULL_AVOIDANCE,
        ADD_AVOID_NODES_ONLY,
    };
    STATE eState;                         // +0x68
};

void FUN_142546e40(AvoidActorInfo* info, BSPathingStreamWrite* arStream);   // AvoidActorInfo::Write  // src: PDB 1.10.155
void FUN_14253a220(MovementAvoidancePriority* priority, BSPathingStreamWrite* arStream);  // MovementAvoidancePriority::Write  // src: PDB 1.10.155

// MovementAgentActorAvoider::SaveGame  // src: PDB 1.10.155
void FUN_142544b90(MovementAgentActorAvoider* thisPtr, BSPathingStreamWrite* arStream)
{
    arStream->vtable->DoWritePathingRequest(arStream, &thisPtr->spRequest);

    uint64_t count = thisPtr->AvoidActorsA.size;
    arStream->vtable->DoWrite_5(arStream, (unsigned int)count);
    if ((unsigned int)count != 0) {
        uint64_t offset = 0;
        do {
            AvoidActorInfo* info = (AvoidActorInfo*)((char*)thisPtr->AvoidActorsA.data + offset);
            FUN_142546e40(info, arStream);
            offset += 64;
            --count;
        } while (count != 0);
    }

    FUN_14253a220(&thisPtr->Priority, arStream);
    arStream->vtable->DoWrite_5(arStream, thisPtr->eState);
}
}   // namespace f4m_142544b90

// @f4 0x142544c20
namespace f4m_142544c20 {
struct Stream
{
    typedef void (*Read)(Stream* stream, void* value);
    enum ReadSlot { ReadCount = 4, ReadIdentifier = 13 };
    const Read* dispatch;
};

struct Record
{
    uint8_t fields[64];
};

struct RecordArray
{
    Record* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct RecordBounds
{
    uint32_t first;
    uint32_t last;
};

void FUN_142546d00(RecordArray* records, uint32_t count);
void FUN_142546aa0(Record* record, Stream* input);
void FUN_14253a260(RecordBounds* bounds, Stream* input);

struct RecordCollection
{
    uint8_t collectionState[0x40];
    uint64_t identifier;
    RecordArray records;
    RecordBounds bounds;
    uint32_t revision;

    void FUN_142544c20(Stream* input);
};

void RecordCollection::FUN_142544c20(Stream* input)
{
    input->dispatch[Stream::ReadIdentifier](input, &identifier);
    uint32_t count;
    input->dispatch[Stream::ReadCount](input, &count);
    FUN_142546d00(&records, count);
    for (uint32_t index = 0; index < count; ++index)
        FUN_142546aa0(&records.entries[index], input);
    FUN_14253a260(&bounds, input);
    input->dispatch[Stream::ReadCount](input, &count);
    revision = count;
}
}   // namespace f4m_142544c20
