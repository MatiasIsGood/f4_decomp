// src/f4staging/f4blk_140f20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Actor.h"

// @f4 0x140f29510
namespace f4m_140f29510 {
class BGSLoadGameBuffer {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BSPathingStreamRead {
public:
  void Read(unsigned &value) { DoRead(value); }
  void Read(bool &value) { DoRead(value); }
  void Read(float &value) { DoRead(value); }
  void Read(NiPoint3 &value) {
    Read(value.x);
    Read(value.y);
    Read(value.z);
  }
  virtual bool DoRead(bool &);
  virtual bool DoRead(char &);
  virtual bool DoRead(unsigned char &);
  virtual bool DoRead(short &);
  virtual bool DoRead(unsigned short &);
  virtual bool DoRead(int &);
  virtual bool DoRead(unsigned &);
  virtual bool DoRead(__int64 &);
  virtual bool DoRead(unsigned __int64 &);
  virtual bool DoRead(float &);
  virtual bool DoRead(BSFixedString &);
  virtual ~BSPathingStreamRead();
};
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *);
  virtual ~PathingStreamLoadGame();
  virtual unsigned GetDynamicDataVersionNumber() const;
  BGSLoadGameBuffer *apLoadGameBuffer;
};
class MovementMessage {
public:
  virtual ~MovementMessage();
  virtual unsigned GetMessageType() const;
  virtual unsigned GetClassType() const;
  virtual void Write(class BSPathingStreamWrite &) const;
  virtual void Read(BSPathingStreamRead &);
  volatile long uiRefCount;
};
class MovementMessagePlayIdle : public MovementMessage {
public:
  MovementMessagePlayIdle();
  char idleData[0xb8 - 0x10];
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPointer;
  void Set(T *next) {
    T *old = pPointer;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      pPointer = next;
      if (old && !_InterlockedDecrement(&old->uiRefCount))
        delete old;
    }
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool SetSize(unsigned count);
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void Read(BSPathingStreamRead &);
};
struct OptWarpToMessage {
  BSPathingLocation Location;
  NiPoint3 Angle;
  unsigned uiMessageCount;
  void Read(BSPathingStreamRead &stream) {
    Location.Read(stream);
    stream.Read(Angle);
    stream.Read(uiMessageCount);
  }
};
struct IMovementInterface {
  virtual ~IMovementInterface();
};
class IMovementMotionDrivenControl : public IMovementInterface {
public:
  virtual ~IMovementMotionDrivenControl();
  virtual void SetAnimationDriven();
  virtual void SetMotionDriven();
};
class Actor;
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual bool RegisterInterface(const BSFixedString &,
                                 struct IMovementInterface &);
  virtual IMovementInterface *GetInterface(const BSFixedString &);
  virtual const IMovementInterface *GetInterface(const BSFixedString &) const;
  char controllerData[0x150 - 8];
  BSSpinLock MessageLock;
  BSTArray<BSTSmartPointer<MovementMessage>> spMessagesA;
  BSTArray<OptWarpToMessage> WarpToMessagesA;
  BSTSmartPointer<MovementMessagePlayIdle> spIdleMessage;
  Actor *pActor;
  enum MOVEMENT_TYPE { MOTION_DRIVEN = 1 };
  MOVEMENT_TYPE eMovementType;
  unsigned eQueuedChange;
  bool bFlying, bControlsDriven, bDirectControl, bPlannerDirectControl,
      bSetLoaded, bFullSetLoaded, bStaticPath;
  void LoadGame(BGSLoadFormBuffer &arStream);

private:
  void ForceCurrentMovementType(MOVEMENT_TYPE);
};
struct LoadAgent {
  MovementControllerNPC *pController;
};
struct LoadArbiter {
  MovementControllerNPC *pController;
};
template <class T, template <class> class Policy, unsigned N>
class BSTPathingFactoryManager {
public:
  static bool Read(BSPathingStreamRead &, BSTSmartPointer<T, Policy> &);
};
extern void FUN_140f2c250(LoadArbiter &, BSPathingStreamRead &);
extern void FUN_140f2c080(LoadAgent &, BSPathingStreamRead &);
extern BSFixedString DAT_146594698;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned value) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x140f29510
void MovementControllerNPC::LoadGame(BGSLoadFormBuffer &arStream) {
  MemoryContext context(76);
  PathingStreamLoadGame loadStream(&arStream);
  unsigned messageCount;
  loadStream.Read(messageCount);
  spMessagesA.SetSize(messageCount);
  for (unsigned i = 0; i < messageCount; ++i)
    BSTPathingFactoryManager<MovementMessage, BSTSmartPointerIntrusiveRefCount,
                             64>::Read(loadStream, spMessagesA[i]);

  unsigned warpCount;
  loadStream.Read(warpCount);
  WarpToMessagesA.SetSize(warpCount);
  for (unsigned i = 0; i < warpCount; ++i)
    WarpToMessagesA[i].Read(loadStream);
  unsigned temp;
  loadStream.Read(temp);
  eMovementType = static_cast<MOVEMENT_TYPE>(temp);
  loadStream.Read(bFlying);
  loadStream.Read(bControlsDriven);
  loadStream.Read(bDirectControl);
  loadStream.Read(bPlannerDirectControl);
  loadStream.Read(bSetLoaded);
  loadStream.Read(bFullSetLoaded);
  loadStream.Read(bStaticPath);
  ForceCurrentMovementType(eMovementType);
  LoadArbiter loadArbiters = {this};
  FUN_140f2c250(loadArbiters, loadStream);
  LoadAgent loadAgents = {this};
  FUN_140f2c080(loadAgents, loadStream);
  bool bshouldLoad = true;
  loadStream.Read(bshouldLoad);
  if (bshouldLoad) {
    spIdleMessage.Set(0);
    bool breadIdleMessage = false;
    loadStream.Read(breadIdleMessage);
    if (breadIdleMessage) {
      spIdleMessage.Set(new MovementMessagePlayIdle());
      spIdleMessage.pPointer->Read(loadStream);
    }
  }
  if (eMovementType == MOTION_DRIVEN) {
    IMovementMotionDrivenControl *control =
        static_cast<IMovementMotionDrivenControl *>(
            GetInterface(DAT_146594698));
    if (control)
      control->SetMotionDriven();
  }
  if (loadStream.GetDynamicDataVersionNumber() >= 2 &&
      loadStream.GetDynamicDataVersionNumber() < 4) {
    bool temp = false;
    loadStream.Read(temp);
  }
}
}   // namespace f4m_140f29510

// @f4 0x140f298f0
namespace f4m_140f298f0 {
class MovementMessage {
public:
  virtual ~MovementMessage();
  long refCount;
};
struct MessagePtr {
  MovementMessage *ptr;
  MessagePtr(const MessagePtr &m) {
    if (m.ptr) {
      MovementMessage *p = m.ptr;
      _InterlockedIncrement(&p->refCount);
      ptr = p;
    } else
      ptr = 0;
  }
  ~MessagePtr() {
    MovementMessage *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BSPathingLocation {
  char pathData[0x30];

public:
  ~BSPathingLocation();
};
struct OptWarpToMessage {
  BSPathingLocation location;
  NiPoint3 rotation;
  unsigned index;
};
class MovementMessageWarpToLocation : public MovementMessage {
public:
  char warpData[0x50 - sizeof(MovementMessage)];
  MovementMessageWarpToLocation(const BSPathingLocation &, const NiPoint3 &);
  virtual ~MovementMessageWarpToLocation();
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
template <class T, class A> struct MessageArray : A, BSTArrayBase {
  void clear() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      size = 0;
    }
  }
};
template <class T>
struct ScrapMessages : MessageArray<T, BSScrapArrayAllocator> {
  ScrapMessages() { FUN_141b10d00(this); }
  ~ScrapMessages() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (this->size) {
        size_t n = this->size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      this->Deallocate();
      this->size = 0;
    }
    FUN_141b10fc0(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
extern bool FUN_140f2bcb0(void *, void *);
extern bool FUN_140f2bb30(void *, void *);
extern int FUN_140db8920(const Actor *);
extern int FUN_140db2460(Actor *, const MovementMessage &);
extern int FUN_140d8c710(const Actor *);
class MovementControllerNPC {
public:
  char movementState[0x150];
  BSSpinLock MessageLock;
  MessageArray<MessagePtr, BSTArrayHeapAllocator> spMessagesA;
  MessageArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
  MovementMessage *spIdleMessage;
  Actor *pActor;
  int dispatch(const MovementMessage &message, int level) {
    int result = FUN_140db2460(pActor, message);
    if (FUN_140d8c710(pActor) != level ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 11) & 1) ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 5) & 1))
      result = 0;
    return result;
  }
  void ProcessMessages();
};
// src: PC_PDB_2019 0x140f298f0
void MovementControllerNPC::ProcessMessages() {
  ScrapMessages<MessagePtr> messages;
  ScrapMessages<OptWarpToMessage> warpToMessages;
  {
    BSAutoLock<BSSpinLock> guard(MessageLock);
    FUN_140f2bcb0(&spMessagesA, &messages);
    spMessagesA.clear();
    FUN_140f2bb30(&WarpToMessagesA, &warpToMessages);
    WarpToMessagesA.clear();
  }
  if (pActor) {
    int level = FUN_140db8920(pActor);
    int result = 1;
    unsigned warp = 0;
    for (unsigned i = 0; i < messages.size && result == 1; ++i) {
      for (; warp < warpToMessages.size && warpToMessages[warp].index <= i &&
             result == 1;
           ++warp) {
        OptWarpToMessage &item = warpToMessages[warp];
        result = dispatch(
            MovementMessageWarpToLocation(item.location, item.rotation), level);
      }
      if (result == 1) {
        MessagePtr message = messages[i];
        if (message.ptr)
          result = dispatch(*message.ptr, level);
      }
    }
    for (; warp < warpToMessages.size && result == 1; ++warp) {
      OptWarpToMessage &item = warpToMessages[warp];
      result = dispatch(
          MovementMessageWarpToLocation(item.location, item.rotation), level);
    }
  }
}
}   // namespace f4m_140f298f0

// @f4 0x140f29c90
namespace f4m_140f29c90 {
// src: PC_PDB_2019 0x140f29c90

namespace BSCRC32 {
enum ForceCaseMode { FCM_NONE = 0 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, unsigned int auiStart);
}

// MovementMessageNewPath::GetClassType's lazily computed type CRC (bss, runtime-initialized).
extern unsigned int DAT_145ac67f8;

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual unsigned int GetMessageType() const;  // forwards to GetType
    virtual unsigned int GetType() const = 0;

    volatile long iRefCount;
};

class MovementMessageNewPath : public MovementMessage {
public:
    static unsigned int GetClassType() {
        if (DAT_145ac67f8 == 0) {
            BSCRC32::GenerateCRC(DAT_145ac67f8, "MovementMessageNewPath", BSCRC32::FCM_NONE, 0);
        }
        return DAT_145ac67f8;
    }
};

template <class T>
struct BSTSmartPointer {
    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class MovementControllerNPC {
public:
    bool HasNewPathMessage() const;

    // MovementControllerAI and the six interface bases (0x000-0x150) are not modelled.
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    mutable BSSpinLock MessageLock;
    BSTArray<BSTSmartPointer<MovementMessage>, BSTArrayHeapAllocator> spMessagesA;
};

bool MovementControllerNPC::HasNewPathMessage() const
{
    BSAutoLock<BSSpinLock> lock(MessageLock);
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < spMessagesA.size; ++i) {
        MovementMessage* pMessage = spMessagesA[i].pObject;
        bFound = pMessage && pMessage->GetType() == MovementMessageNewPath::GetClassType();
    }
    return bFound;
}
}   // namespace f4m_140f29c90
