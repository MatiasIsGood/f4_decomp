// src/f4staging/f4blk_140860000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14086ac60
namespace f4m_14086ac60 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy() throw();
  volatile long count;
  __forceinline void DestroyReference() throw() { destroy(); }
  __forceinline void release() throw() {
    unsigned refs = _InterlockedDecrement(&count);
    if (!(refs & 0x3ff))
      DestroyReference();
  }
};
struct CombatState {
  char state[0x48];
  unsigned flags;
};
struct CombatController {
  char controller[0x58];
  CombatState *current;
};
struct Actor {
  char objectData[0x20];
  HandleBase handle;
  char referenceAndActorState[0x328 - 0x30];
  CombatController *pCombatController;
};

struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
extern bool FUN_140023740(unsigned &, Actor *&) throw();
struct ActorRef {
  Actor *held;
  Actor *actor;
  __forceinline void clear() throw() {
    actor = 0;
    if (held) {
      Actor *old = held;
      held = 0;
      old->handle.release();
    }
  }
  __forceinline ActorRef(ActorHandle h) : held(0) {
    FUN_140023740(h.value, held);
    actor = held;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  ActorRef spActor, spPartner;
  bool Lock() throw();
  __forceinline AcquirePartnerLock(ActorHandle attacker,
                                   ActorHandle partner) throw()
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  void Restore() {
    partnerLock->Unlock();
    actorLock->Lock();
    actorLock = 0;
    partnerLock = 0;
  }
  ~AcquirePartnerLock() throw();
};

class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  long refCount;
  unsigned flags;
  ActorHandle hActor;
  enum STATE { RUNNING = 2, FAILED = 6, STOPPING = 7, STOPPED = 8 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
};
class CombatMovementRequest {
public:
  char header[16];
  int flags;
};
extern bool FUN_1409b4050(Actor &, CombatMovementRequest *);
extern unsigned DAT_145a5c828;
template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList {
    ActorHandle *data;
    unsigned capacity, allocatorState, count;
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.count ? PartnerArray.data[0] : DAT_1438cce04;
  }

protected:
  bool StartQueuedPath();
  void ClearCurrentPartner();
  void BeginPath();
};
template <>
// src: PC_PDB_2019 0x14086ac60
void CombatSharedPathT<CombatPath>::BeginPath() {
  if (!spMovementRequest && eInternalState != RUNNING && testFlag(2)) {
    SetState(FAILED);
    eInternalState = FAILED;
    return;
  }
  if (eState == STOPPING) {
    SetState(STOPPED);
    eInternalState = STOPPED;
    return;
  }
  if (spMovementRequest && eInternalState != RUNNING) {
    SetState(RUNNING);
    eInternalState = STOPPED;
    AcquirePartnerLock partnerLock(hActor, partner());
    bool valid = partnerLock.spActor.actor && partnerLock.spPartner.actor &&
                 partnerLock.spActor.actor->pCombatController &&
                 partnerLock.spPartner.actor->pCombatController;
    if (valid) {
      partnerLock.Lock();
      Actor *actor = partnerLock.spActor.actor;
      if (actor && partnerLock.spPartner.actor &&
          FUN_1409b4050(*partnerLock.spPartner.actor, spMovementRequest)) {
        if (partnerLock.actorLock && partnerLock.partnerLock) {
          partnerLock.Restore();
          actor = partnerLock.spActor.actor;
        }
        actor->pCombatController->current->flags |= DAT_145a5c828;
        CombatPath *old = spPartnerFollowPath;
        if (old) {
          spPartnerFollowPath = 0;
          if (!_InterlockedDecrement(&old->refCount))
            old->DeleteThis();
        }
        if (((spMovementRequest->flags >> 29) & 7) == 4 && !StartQueuedPath())
          ClearCurrentPartner();
      } else
        ClearCurrentPartner();
    } else {
      partnerLock.spPartner.clear();
      partnerLock.spActor.clear();
      ClearCurrentPartner();
    }
  } else if (!StartQueuedPath() && eState != FAILED)
    Repath();
}
}   // namespace f4m_14086ac60

// @f4 0x14086af10
namespace f4m_14086af10 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_14086af10 {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared_14086af10.
struct SharedRef_14086af10 {
    SharedRef_14086af10(Shared_14086af10* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_14086af10()
    {
        if (object)
            object->DecRef();
    }

    Shared_14086af10* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_14086af10 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_14086af10* FUN_14249c410(void* memory);         // constructs the request in memory
void FUN_14249c4f0(Request_14086af10* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_14086af10 {
    RequestRef_14086af10(Request_14086af10* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_14086af10()
    {
        Request_14086af10* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_14086af10* request;
};

// The object whose first field the request is made for.
struct Source_14086af10 {
    Shared_14086af10* target;       // 0x00
};

struct Queue_14086af10;
struct Handler_14086af10;

extern Queue_14086af10* DAT_1458ceb18;
extern Handler_14086af10* DAT_145a5c770;

bool FUN_14248c870(Queue_14086af10* queue, const SharedRef_14086af10& target, const RequestRef_14086af10& request);
bool FUN_1411debe0(Handler_14086af10* handler, void* argument, const SharedRef_14086af10& target,
                   const RequestRef_14086af10& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool FUN_14086af10(Source_14086af10* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_14086af10 request(memory ? FUN_14249c410(memory) : 0);
    bool queued = FUN_14248c870(DAT_1458ceb18, source->target, request);
    return queued ? FUN_1411debe0(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_14086af10
