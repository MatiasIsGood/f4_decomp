// src/f4staging/f4blk_142500000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x142500330
namespace f4m_142500330 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class MovementInterfaceID;
extern MovementInterfaceID DAT_1465948e0;

class IMovementPathingState {
public:
    virtual ~IMovementPathingState();
    virtual bool IsPathComplete() const;
    virtual bool IsPathFailed() const;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementPathingState* QueryInterface(const MovementInterfaceID& arID);
};

struct MovementPathManagerUpdateData {
    enum UPDATE_TYPE { UPDATE_NORMAL = 0 };

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

class MovementPathManagerArbiter {
public:
    enum PATH_MANAGER_STATE {
        STATE_IDLE = 0,
        STATE_BUILDING = 1,
        STATE_PROCESSING = 2
    };

private:
    void Update(const MovementPathManagerUpdateData& arUpdateData);
    void UpdateBuildingPath(const MovementPathManagerUpdateData& arUpdateData);
    void UpdateProcessingPath(const MovementPathManagerUpdateData& arUpdateData);
    void CompletePath();
    void ClearPath(bool abNotify);

public:
    uint8_t unk00[0x28];
    uint8_t pAgentsA[0x18];                                     // 0x28
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x40
    PATH_MANAGER_STATE eState;                                  // 0x48
    void* spRequest;                                            // 0x50
    void* spPath;                                               // 0x58
    void* spMessageQueue;                                       // 0x60
    BSReadWriteLock Lock;                                       // 0x68
    uint32_t MyID;                                              // 0x70
    void* pDataTracker;                                         // 0x78
};

// src: PC_PDB_2019 0x142500330
void MovementPathManagerArbiter::Update(const MovementPathManagerUpdateData& arUpdateData)
{
    BSAutoWriteLock lock(&Lock);
    if (eState == STATE_BUILDING)
        UpdateBuildingPath(arUpdateData);
    if (eState == STATE_PROCESSING) {
        if (pRegisterInterface) {
            IMovementPathingState* pathingState = pRegisterInterface->QueryInterface(DAT_1465948e0);
            if (pathingState) {
                if (pathingState->IsPathComplete())
                    CompletePath();
                else if (pathingState->IsPathFailed())
                    ClearPath(true);
            }
        }
        if (eState == STATE_PROCESSING)
            UpdateProcessingPath(arUpdateData);
    }
}
}   // namespace f4m_142500330

// @f4 0x142500700
namespace f4m_142500700 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
public:
    static __forceinline MemoryManager* GetSingleton();
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
    void Deallocate(void* apMem, bool abAlignmentRequired);
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_1465946a0[];

__forceinline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager*)DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount {
    template<class T> static void Acquire(T* p) { _InterlockedIncrement(&p->uiRefCount); }
    template<class T> static void Release(T* p)
    {
        if (_InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template<class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) { if (apObject) RefCount::Acquire(apObject); pObject = apObject; }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject) { if (aRhs.pObject) RefCount::Acquire(aRhs.pObject); }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefCount::Release(p);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
    T* pObject;
};

class BSPathingRequest;

class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    long uiRefCount;
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    long uiRefCount;
};

class MovementMessagePathEvent : public MovementMessage {
protected:
    MovementMessagePathEvent(const BSTSmartPointer<BSPathingRequest>& aspRequest);
public:
    virtual ~MovementMessagePathEvent();
    BSTSmartPointer<BSPathingRequest> spRequest;
};

class MovementMessageNewPath : public MovementMessagePathEvent {
public:
    MovementMessageNewPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath)
        : MovementMessagePathEvent(aspRequest), spPath(aspPath) {}
    virtual ~MovementMessageNewPath() {}
    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton()->Allocate(aSize, 0, false); }
    static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    BSTSmartPointer<BSPathingSolution> spPath;
};

class MovementMessageUpdateRequestImmediate : public MovementMessageNewPath {
public:
    MovementMessageUpdateRequestImmediate(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath)
        : MovementMessageNewPath(aspRequest, aspPath) {}
    virtual ~MovementMessageUpdateRequestImmediate() {}
};

class IMovementMessageInterface {
public:
    virtual ~IMovementMessageInterface();
    virtual void Unk08();
    virtual void PostMessage(const BSTSmartPointer<MovementMessage>& aspMessage);
    virtual void SendMessageImmediate(MovementMessage& aMessage);
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementMessageInterface* GetInterface(const char* apName);
};

class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
    virtual void Unk08();
    virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath);
};

class IMovementPathManagerDataTracker {
public:
    virtual ~IMovementPathManagerDataTracker();
    virtual void Unk08();
    virtual void Unk10();
    virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath);
};

template<class T>
struct BSTArray {
    T* pBuffer;
    unsigned int uiCapacity;
    unsigned int pad;
    unsigned int uiSize;
};

class MovementPathManagerArbiter {
public:
    void SetCurrentPath(const BSTSmartPointer<BSPathingSolution>& aspNewPath);

    char base[40];
    BSTArray<IMovementPathManagerAgent*> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned int eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    void* spMessageQueue;
    void* Lock;
    unsigned int MyID;
    IMovementPathManagerDataTracker* pDataTracker;
};

// src: PC_PDB_2019 0x142500700
void MovementPathManagerArbiter::SetCurrentPath(const BSTSmartPointer<BSPathingSolution>& aspNewPath)
{
    spPath = aspNewPath;
    pDataTracker->SetCurrentPath(spRequest, aspNewPath);
    eState = 2;
    const unsigned int uiCount = pAgentsA.uiSize;
    for (unsigned int i = 0; i < uiCount; ++i)
        pAgentsA.pBuffer[i]->SetCurrentPath(spRequest, spPath);
    if (pRegisterInterface) {
        IMovementMessageInterface* pInterface = pRegisterInterface->GetInterface(DAT_1465946a0);
        if (pInterface) {
            {
                MovementMessageUpdateRequestImmediate message(spRequest, spPath);
                pInterface->SendMessageImmediate(message);
            }
            BSTSmartPointer<MovementMessage> spMessage(new MovementMessageNewPath(spRequest, spPath));
            pInterface->PostMessage(spMessage);
        }
    }
}
}   // namespace f4m_142500700

// @f4 0x142500bb0
namespace f4m_142500bb0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* memory, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { object->IncRef(); }
    template <class T> static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer(T* value)
    {
        if (value)
            Policy::Acquire(value);
        pointer = value;
    }
    ~BSTSmartPointer()
    {
        T* old = pointer;
        if (old)
            Policy::Release(old);
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<T*>(data)[index]; }
};

class BSPathingRequest {
public:
    bool IgnoresAgentResults() const { return ((pathingFlags >> 11) & 1) != 0; }

private:
    char requestFields[0xd8];
    uint32_t pathingFlags;
};

class BSPathingSolution;
class BSFixedString;
struct MovementPathManagerUpdateData;
struct MovementPathManagerAgentReturnData;

struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual const BSFixedString& GetAgentType() const = 0;
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>& request,
                            const BSTSmartPointer<BSPathingSolution>& solution) = 0;
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData& update,
                                   MovementPathManagerAgentReturnData& result) = 0;
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& request);
    virtual void PathComplete(const BSTSmartPointer<BSPathingRequest>& request);
};

class MovementMessage {
public:
    virtual ~MovementMessage();

    unsigned int IncRef() { return _InterlockedIncrement(&refCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

class MovementMessagePathEvent : public MovementMessage {
private:
    BSTSmartPointer<BSPathingRequest> request;
};

class MovementMessagePathComplete : public MovementMessagePathEvent {
public:
    MovementMessagePathComplete(const BSTSmartPointer<BSPathingRequest>& request,
                                const BSTSmartPointer<BSPathingSolution>& solution);
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

private:
    BSTSmartPointer<BSPathingSolution> solution;
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementMessageInterface : public IMovementInterface {
public:
    virtual void DispatchMessage(const BSTSmartPointer<MovementMessage>& message) = 0;
    virtual void QueueMessage(const BSTSmartPointer<MovementMessage>& message) = 0;
};

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString& type, IMovementInterface* value);
    virtual IMovementInterface* GetInterface(const BSFixedString& type);
    virtual const IMovementInterface* GetInterface(const BSFixedString& type) const;
};

extern "C" const BSFixedString DAT_1465946a0;

class MovementPathManagerArbiter {
    void CompletePath();
    void SetStaticPathState(bool enabled);

    enum PathState { kPathComplete = 3 };
    char interfaces[0x28];
    BSTArray<IMovementPathManagerAgent*> agents;
    MovementControllerAI* controller;
    PathState pathState;
    BSTSmartPointer<BSPathingRequest> currentRequest;
    BSTSmartPointer<BSPathingSolution> currentSolution;
};

// src: PC_PDB_2019 0x142500bb0
void MovementPathManagerArbiter::CompletePath()
{
    pathState = kPathComplete;
    for (unsigned int i = 0; i < agents.size; ++i)
        agents[i]->PathComplete(currentRequest);

    if (controller) {
        IMovementMessageInterface* messages = static_cast<IMovementMessageInterface*>(controller->GetInterface(DAT_1465946a0));
        if (messages) {
            BSTSmartPointer<MovementMessage> message = new MovementMessagePathComplete(currentRequest, currentSolution);
            messages->QueueMessage(message);
        }
    }

    if (currentRequest->IgnoresAgentResults())
        SetStaticPathState(false);
}
}   // namespace f4m_142500bb0

// @f4 0x142500ce0
namespace f4m_142500ce0 {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(T *p) {
    if (p)
      p->IncRef();
    pObject = p;
  }
  BSTSmartPointer(const BSTSmartPointer &r) : pObject(r.pObject) {
    if (pObject)
      pObject->IncRef();
  }
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p)
      p->DecRef();
  }
  BSTSmartPointer &operator=(T *apObject) {
    T *pOld = pObject;
    if (apObject != pOld) {
      if (apObject)
        apObject->IncRef();
      pObject = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  T *operator->() const { return pObject; }

  T *pObject;
};

extern void FUN_14000da30(class BSActorPathingMessageQueue *, unsigned) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();

class BSActorPathingMessageQueue {
public:
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void IncRef() { _InterlockedIncrement(&refs); }
  void DecRef() {
    if (_InterlockedDecrement(&refs) == 0)
      FUN_14000da30(this, 1);
  }
  struct Messages {
    unsigned capacity;
    __declspec(align(8)) char localMessages[24];
    BSTArrayBase count;
    Messages() : capacity(0x80000000) { FUN_141b10d00(&count); }
  };
  struct QueueLock : BSSpinLock {
    QueueLock() {
      owningThread = 0;
      lockCount = 0;
    }
  };
  BSActorPathingMessageQueue() : refs(0), MessagesALock() {}

  long refs;
  Messages MessagesA;
  QueueLock MessagesALock;
};

class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *);
class BSPathingSolution {
public:
  long uiRefCount;
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  void DecRef() {
    if (_InterlockedDecrement(&uiRefCount) == 0) {
      FUN_14249c4f0(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
class BSPathingRequest {
public:
  char pathParameters[192];
  struct {
    char sizeAndLock[24];
    unsigned uiData;
    bool TestBit(unsigned bit) const { return (uiData >> bit) & 1; }
  } ActorAttributes;
};
class MovementMessage {
public:
  virtual ~MovementMessage();
  long uiRefCount;
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  void DecRef() {
    if (!_InterlockedDecrement(&uiRefCount))
      delete this;
  }
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class MovementMessagePathFailed : public MovementMessage {
public:
  MovementMessagePathFailed(const BSTSmartPointer<BSPathingRequest> &,
                            const BSTSmartPointer<BSPathingSolution> &);
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
};
class MovementMessagePathCleared : public MovementMessage {
public:
  MovementMessagePathCleared(const BSTSmartPointer<BSPathingRequest> &,
                             const BSTSmartPointer<BSPathingSolution> &);
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
};
class IMovementMessageInterface {
public:
  virtual ~IMovementMessageInterface();
  virtual void Unk08();
  virtual void PostMessage(const BSTSmartPointer<MovementMessage> &aspMessage);
  virtual void SendMessageImmediate(MovementMessage &aMessage);
};

class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void Unk08();
  virtual void Unk10();
  virtual IMovementMessageInterface *GetInterface(const char *apName);
};

class IMovementPathManagerAgent {
public:
  virtual ~IMovementPathManagerAgent();
  virtual void Unk08();
  virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                              const BSTSmartPointer<BSPathingSolution> &aspPath);
  virtual void UpdatePath();
  virtual void PathManagerUpdate();
  virtual void AddRestrictionsForRepath();
  virtual void ClearPath();
};

class IMovementPathManagerDataTracker {
public:
  virtual ~IMovementPathManagerDataTracker();
  virtual void Unk08();
  virtual void Unk10();
  virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                              const BSTSmartPointer<BSPathingSolution> &aspPath);
};

extern char DAT_1465946a0[];
class BSReadWriteLock {
public:
  unsigned lockState[2];
  void LockForWrite();
  void UnlockWrite();
};
template <class T> struct WriteLockPolicy {
  static void Lock(T &l) { l.LockForWrite(); }
  static void Unlock(T &l) { l.UnlockWrite(); }
};
template <class T> class AgentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return static_cast<T *>(data); }
  T &operator[](unsigned i) { return begin()[i]; }
};
class MovementPathManagerArbiter {
public:
  char interfaces[40];
  AgentArray<IMovementPathManagerAgent *> pAgentsA;
  IMovementControllerRegisterInterface *pRegisterInterface;
  unsigned eState;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
  BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
  BSReadWriteLock Lock;
  unsigned MyID;
  IMovementPathManagerDataTracker *pDataTracker;

private:
  void SetStaticPathState(bool);
  void ClearPath(bool);
};
// src: PC_PDB_2019 0x142500ce0
void MovementPathManagerArbiter::ClearPath(bool abSendFailureMessage) {
  BSAutoLock<BSReadWriteLock, WriteLockPolicy> guard(Lock);
  if (eState) {
    for (unsigned i = 0; i < pAgentsA.size; ++i)
      pAgentsA[i]->ClearPath();
    BSTSmartPointer<BSPathingSolution> spprevPath(spPath);
    spPath = 0;
    if (eState == 1)
      spMessageQueue = new BSActorPathingMessageQueue();
    eState = 0;
    if (pRegisterInterface) {
      IMovementMessageInterface *receiver = pRegisterInterface->GetInterface(DAT_1465946a0);
      if (receiver && spRequest.pObject) {
        if (abSendFailureMessage)
          receiver->PostMessage(new MovementMessagePathFailed(spRequest, spprevPath));
        else
          receiver->PostMessage(new MovementMessagePathCleared(spRequest, spprevPath));
      }
    }
    pDataTracker->SetCurrentPath(spRequest, spPath);
    if (spRequest.pObject && spRequest->ActorAttributes.TestBit(11))
      SetStaticPathState(false);
  }
}
}   // namespace f4m_142500ce0
