// src/f4staging/f4blk_141370000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x141376150
namespace f4m_141376150 {
// Event sink bases of the menu, in layout order.
class MenuBase
{
public:
    virtual ~MenuBase();
    void* unk08;
    void* unk10;
};

class SinkA
{
public:
    virtual void HandleA();
    void* unk08;
};

class SinkB
{
public:
    virtual void HandleB();
    void* unk08;
    void* unk10;
};

class SinkC
{
public:
    virtual void HandleC();
};

class SinkD
{
public:
    virtual void HandleD();
};

// Menu listening to several event sources (sinks at 0x18, 0x28, 0x40 and 0x48).
class ListeningMenu : public MenuBase, public SinkA, public SinkB, public SinkC, public SinkD
{
};

extern void* DAT_145add3b8;
extern void* DAT_145adcbb0;
extern void* DAT_145adcc80;
extern void* DAT_145adcde0;
extern void* DAT_145adcf00;
extern void* DAT_145add090;
extern void* DAT_145add3c8;
extern void* DAT_145add3d0;
extern void* DAT_1458d0780;

void FUN_141457e30(void* source);
void FUN_1412ea640(void* source);
void FUN_141307810(void* source);
void FUN_141326af0(void* source);
void FUN_141336810(void* source);
void FUN_141353c90(void* source);
void FUN_141474a10(void* source);
void FUN_14147f970(void* source);
void FUN_140435d30(SinkB* sink);
void FUN_1404371a0(SinkC* sink);
void FUN_140437ec0(SinkD* sink);
void FUN_141b209d0(void* source, SinkA* sink);

// Calls the eight data sources, then registers the menu's event sinks.
void FUN_141376150(ListeningMenu* menu)
{
    FUN_141457e30(DAT_145add3b8);
    FUN_1412ea640(DAT_145adcbb0);
    FUN_141307810(DAT_145adcc80);
    FUN_141326af0(DAT_145adcde0);
    FUN_141336810(DAT_145adcf00);
    FUN_141353c90(DAT_145add090);
    FUN_141474a10(DAT_145add3c8);
    FUN_14147f970(DAT_145add3d0);
    FUN_140435d30(menu);
    FUN_1404371a0(menu);
    FUN_140437ec0(menu);
    FUN_141b209d0(DAT_1458d0780, menu);
}
}   // namespace f4m_141376150

// @f4 0x141376220
namespace f4m_141376220 {
struct Registry_141376220;
struct Part28_141376220;
struct Part40_141376220;
struct Part48_141376220;
struct Part18_141376220;

// The object being torn down; its parts sit at fixed offsets.
struct Object_141376220 {
    uint8_t unk00[0x18];
    uint8_t part18[0x10];       // 0x18
    uint8_t part28[0x18];       // 0x28
    uint8_t part40[0x8];        // 0x40
    uint8_t part48[0x8];        // 0x48
};

extern void* DAT_145add3b8;
extern void* DAT_145adcbb0;
extern void* DAT_145adcc80;
extern void* DAT_145adcde0;
extern void* DAT_145adcf00;
extern void* DAT_145add090;
extern void* DAT_145add3c8;
extern void* DAT_145add3d0;
extern void* DAT_1458d0780;

void FUN_1414582f0(void* target);
void FUN_1412ea690(void* target);
void FUN_1413078b0(void* target);
void FUN_141326b50(void* target);
void FUN_141336890(void* target);
void FUN_141353cd0(void* target);
void FUN_141474a20(void* target);
void FUN_14147f9b0(void* target);
void FUN_140435d60(void* part);
void FUN_1404371d0(void* part);
void FUN_140437ef0(void* part);
void FUN_141b20a20(void* registry, void* part);

void FUN_141376220(Object_141376220* object)
{
    FUN_1414582f0(DAT_145add3b8);
    FUN_1412ea690(DAT_145adcbb0);
    FUN_1413078b0(DAT_145adcc80);
    FUN_141326b50(DAT_145adcde0);
    FUN_141336890(DAT_145adcf00);
    FUN_141353cd0(DAT_145add090);
    FUN_141474a20(DAT_145add3c8);
    FUN_14147f9b0(DAT_145add3d0);
    FUN_140435d60(object ? object->part28 : 0);
    FUN_1404371d0(object ? object->part40 : 0);
    FUN_140437ef0(object ? object->part48 : 0);
    FUN_141b20a20(DAT_1458d0780, object ? object->part18 : 0);
}
}   // namespace f4m_141376220

// @f4 0x1413762f0
namespace f4m_1413762f0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
namespace GameScript {
class DelayFunctor {
public:
  virtual ~DelayFunctor();
  volatile long refCount;
};
class CombatEventHandler {
public:
  void DropAllRunningData();
};
class CustomEventHandler {
public:
  void DropAllRunningData();
};
class DistanceEventHandler {
public:
  void DropAllRunningData();
};
class InventoryEventHandler {
public:
  void DropAllRunningData();
};
class LOSEventHandler {
public:
  void DropAllRunningData();
};
class MenuEventHandler {
public:
  void DropAllRunningData();
};
class SleepEventHandler {
public:
  void DropAllRunningData();
};
class TeleportEventHandler {
public:
  void DropAllRunningData();
};
class TimerEventHandler {
public:
  void DropAllRunningData();
};
class TrackedStatsEventHandler {
public:
  void DropAllRunningData();
};
class WaitEventHandler {
public:
  void DropAllRunningData();
};
class AnimCallbackMgr {
public:
  void DropAllRunningData();
};
class PathingCallbackMgr {
public:
  void DropAllRunningData();
};
class QuestCallbackMgr {
public:
  void DropAllRunningData();
};
class SoundCallbackMgr {
public:
  void DropAllRunningData();
};
class ObjectBindPolicy {
public:
  void DropAllRunningData();
};
class Profiler {
public:
  void DropAllRunningData();
};
class HandlePolicy {
public:
  void DropAllPersistenceData();
};
} // namespace GameScript
struct FunctorPointer {
  GameScript::DelayFunctor *ptr;
  FunctorPointer() : ptr(0) {}
  ~FunctorPointer() {
    GameScript::DelayFunctor *functor = ptr;
    if (functor && !_InterlockedDecrement(&functor->refCount))
      delete functor;
  }
};
struct FunctorQueue {
  virtual ~FunctorQueue();
  virtual bool Push(const FunctorPointer &);
  virtual bool TryPush(const FunctorPointer &);
  virtual bool TryPop(FunctorPointer &);
};
namespace BSScript {
class ErrorLogger {
public:
  virtual ~ErrorLogger();
};
class IVMSaveLoadInterface {
public:
  void DropAllRunningData() {
    struct Methods {
      void *saveLoad[7];
      void (*DropAllRunningData)(IVMSaveLoadInterface *);
    };
    (*reinterpret_cast<Methods **>(this))->DropAllRunningData(this);
  }
};
} // namespace BSScript
extern void FUN_141b41e60(BSFixedString *);
struct UserLogMap {
  struct Entry {
    BSFixedString key;
    BSScript::ErrorLogger *logger;
    Entry *next;
  };
  char policy[12];
  unsigned capacity, freeCount, freeOffset;
  char allocator[16];
  Entry *entries;
  __forceinline void Clear() {
    Entry *entry = entries;
    if (entry) {
      for (unsigned remaining = capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          delete entry->logger;
          entry->next = 0;
          FUN_141b41e60(&entry->key);
        }
      }
    } else
      capacity = 0;
    freeCount = capacity;
    freeOffset = capacity;
  }
};
class GameVM {
  char interfaces[0xb8];
  BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
  char scriptServices[0x120];
  GameScript::HandlePolicy kHandlePolicy;
  char handles[0xa7];
  GameScript::ObjectBindPolicy kObjectBindPolicy;
  char bindingsAndFragments[0x267];
  GameScript::Profiler kProfiler;
  char vmStateAndFunctorPools[0x822f];
  BSSpinLock kRenderSafeQueueLock;
  FunctorQueue *pRenderSafeQueueToReadFrom, *pRenderSafeQueueToWriteTo;
  BSSpinLock kPostRenderQueueLock;
  FunctorQueue *pPostRenderQueueToReadFrom, *pPostRenderQueueToWriteTo;
  BSSpinLock kUserLogLock;
  UserLogMap kUserLogs;
  void DropAllRunningData() throw();
};
extern GameScript::CombatEventHandler *DAT_145adcbb0;
extern GameScript::CustomEventHandler *DAT_145adccc0;
extern GameScript::DistanceEventHandler *DAT_1459da220;
extern GameScript::InventoryEventHandler *DAT_145adcde0;
extern GameScript::LOSEventHandler *DAT_1459da228;
extern GameScript::MenuEventHandler *DAT_145adcf00;
extern GameScript::SleepEventHandler *DAT_145add090;
extern GameScript::TeleportEventHandler *DAT_145add3c0;
extern GameScript::TimerEventHandler *DAT_1459da230;
extern GameScript::TrackedStatsEventHandler *DAT_145add3c8;
extern GameScript::WaitEventHandler *DAT_145add3d0;
extern GameScript::AnimCallbackMgr *DAT_145adc8f8;
extern GameScript::PathingCallbackMgr *DAT_145adcf30;
extern GameScript::QuestCallbackMgr *DAT_145adcff0;
extern GameScript::SoundCallbackMgr *DAT_145add0c8;
extern void FUN_141353d10(GameScript::SleepEventHandler *);
extern void FUN_14146c110(GameScript::TeleportEventHandler *);
extern void FUN_14147f9f0(GameScript::WaitEventHandler *);
extern void FUN_1413e7080();

// src: PC_PDB_2019 0x1413762f0
void GameVM::DropAllRunningData() throw() {
  MemoryContextScope context(0x12);
  FunctorPointer ptemp;
  {
    BSAutoLock<BSSpinLock> guard(kRenderSafeQueueLock);
    while (pRenderSafeQueueToReadFrom->TryPop(ptemp)) {
    }
    while (pRenderSafeQueueToWriteTo->TryPop(ptemp)) {
    }
  }
  {
    BSAutoLock<BSSpinLock> guard(kPostRenderQueueLock);
    while (pPostRenderQueueToReadFrom->TryPop(ptemp)) {
    }
    while (pPostRenderQueueToWriteTo->TryPop(ptemp)) {
    }
  }
  {
    BSAutoLock<BSSpinLock> guard(kUserLogLock);
    kUserLogs.Clear();
  }
  DAT_145adcbb0->DropAllRunningData();
  DAT_145adccc0->DropAllRunningData();
  DAT_1459da220->DropAllRunningData();
  DAT_145adcde0->DropAllRunningData();
  DAT_1459da228->DropAllRunningData();
  DAT_145adcf00->DropAllRunningData();
  FUN_141353d10(DAT_145add090);
  FUN_14146c110(DAT_145add3c0);
  DAT_1459da230->DropAllRunningData();
  DAT_145add3c8->DropAllRunningData();
  FUN_14147f9f0(DAT_145add3d0);
  DAT_145adc8f8->DropAllRunningData();
  DAT_145adcf30->DropAllRunningData();
  DAT_145adcff0->DropAllRunningData();
  DAT_145add0c8->DropAllRunningData();
  kObjectBindPolicy.DropAllRunningData();
  kProfiler.DropAllRunningData();
  FUN_1413e7080();
  pSaveLoadInterface->DropAllRunningData();
  kHandlePolicy.DropAllPersistenceData();
}
}   // namespace f4m_1413762f0

// @f4 0x141376ab0
namespace f4m_141376ab0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1376ab0 {
    uint8_t unk00[0x8720];
    BSSpinLock lock1;
    void* a1;
    void* a2;
    BSSpinLock lock2;
    void* b1;
    void* b2;
};

extern "C" uint8_t __fastcall FUN_1413779c0(Obj_1376ab0* self, void* arg2, void* p);

uint8_t __fastcall target_141376ab0(Obj_1376ab0* self, void* arg2) {
    bool ok1;
    {
        LockGuard guard1(&self->lock1);
        ok1 = FUN_1413779c0(self, arg2, self->a1) && FUN_1413779c0(self, arg2, self->a2);
    }
    {
        LockGuard guard2(&self->lock2);
        return ok1 && FUN_1413779c0(self, arg2, self->b1) && FUN_1413779c0(self, arg2, self->b2);
    }
}
}   // namespace f4m_141376ab0
