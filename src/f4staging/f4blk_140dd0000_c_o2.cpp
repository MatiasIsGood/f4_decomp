// src/f4staging/f4blk_140dd0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140ddc1f0
namespace f4m_140ddc1f0 {
// src: PC_PDB_2019 0x140ddc1f0

class Actor;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;

class CombatQueuedEvent {
public:
    uint8_t pad00[8];
};

template <int Bits, int Generation>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class CombatEventT {
};

class CombatAnimationEvent : public CombatEventT<CombatAnimationEvent> {
public:
    Actor& rActor;
    BSFixedString Event;
    BSFixedString Payload;
};

template <class T>
class CombatQueuedEventT : public CombatQueuedEvent {
public:
    __declspec(nothrow) CombatQueuedEventT(const T& event);
};

class CombatController;

class MemoryManager {
public:
    void* Allocate(uint64_t size, unsigned int alignment, bool clear);
protected:
    friend class CombatController;
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class TaskQueueInterface {
public:
    void QueueCombatEvent(ActorHandle hAttacker, CombatQueuedEvent* pEvent);
};

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId(void);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern uint32_t DAT_145a5cad8;
extern TaskQueueInterface* DAT_145ac64f0;

class CombatEventSource {
protected:
    template <class T>
    bool NotifyInternal(T& event);

    uint8_t pad0[0x30];
    BSSpinLock eventLock;
    uint32_t eventFlags;
    uint8_t pad1[4];
};

class CombatController : public CombatEventSource {
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;

    template <class T>
    void QueueNotify(const T& arEvent);
};

template <>
void CombatController::QueueNotify<CombatAnimationEvent>(const CombatAnimationEvent& arEvent)
{
    uint32_t one = 1;
    uint32_t mask = one << DAT_145a5cad8;

    if ((eventFlags & mask) > 0) {
        uint32_t threadId = GetCurrentThreadId();
        if (eventLock.owningThread == threadId) {
            _InterlockedIncrement((long *)&eventLock.lockCount);
        } else {
            bool acquired = (_InterlockedCompareExchange((long *)&eventLock.lockCount, (long)one, 0) == 0);
            if (acquired) {
                eventLock.owningThread = threadId;
                _mm_mfence();
            } else {
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                void *storage = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0x20, 0, false);
                CombatQueuedEvent* pEvent = static_cast<CombatQueuedEvent*>(storage);
                if (storage != 0)
                    pEvent = static_cast<CombatQueuedEvent*>(
                        new (storage) CombatQueuedEventT<CombatAnimationEvent>(arEvent));
                else
                    pEvent = 0;
                DAT_145ac64f0->QueueCombatEvent(hAttacker, pEvent);
                return;
            }
        }
        NotifyInternal(arEvent);
        eventLock.Unlock();
    }
}
}   // namespace f4m_140ddc1f0

// @f4 0x140ddc310
namespace f4m_140ddc310 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d411a8[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddea40(void*, Object*);
void* FUN_140df1a70(Object5*);
class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

extern unsigned int DAT_145ac67f4;
extern unsigned int DAT_145ac67f0;
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddc310(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddea40(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d411a8;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (!(DAT_145ac67f4 & 1))
              {
                  DAT_145ac67f4 |= 1;
                  DAT_145ac67f0 = CombatObjectBase::GenerateClassType("CombatPathMovementMessage");
              }
              int result2 = DAT_145ac67f0;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddc310

// @f4 0x140ddc470
namespace f4m_140ddc470 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41088[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddeb90(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_142534e90();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddc470(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddeb90(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41088;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_142534e90();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddc470

// @f4 0x140ddc5a0
namespace f4m_140ddc5a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d410d0[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddecb0(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_140f3b1f0();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddc5a0(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddecb0(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d410d0;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_140f3b1f0();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddc5a0

// @f4 0x140ddc6d0
namespace f4m_140ddc6d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41178[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddedd0(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_142534d30();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddc6d0(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddedd0(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41178;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_142534d30();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddc6d0

// @f4 0x140ddc800
namespace f4m_140ddc800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d410a0[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddeef0(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_1425368e0();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddc800(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddeef0(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d410a0;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_1425368e0();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddc800

// @f4 0x140ddc930
namespace f4m_140ddc930 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41130[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf010(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_1424f5fc0();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddc930(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf010(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41130;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_1424f5fc0();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddc930

// @f4 0x140ddca60
namespace f4m_140ddca60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41160[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf130(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_142538b10();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddca60(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf130(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41160;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_142538b10();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddca60

// @f4 0x140ddcb90
namespace f4m_140ddcb90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d410e8[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf250(void*, Object*);
void* FUN_140df1a70(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int DAT_145ac67f8;
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddcb90(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf250(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d410e8;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (DAT_145ac67f8 == 0)
                  BSCRC32::GenerateCRC(DAT_145ac67f8, "MovementMessageNewPath", BSCRC32::kForceCaseNone, 0);
              int result2 = DAT_145ac67f8;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddcb90

// @f4 0x140ddcce0
namespace f4m_140ddcce0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41100[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf390(void*, Object*);
void* FUN_140df1a70(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int DAT_145ac6800;
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddcce0(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf390(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41100;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (DAT_145ac6800 == 0)
                  BSCRC32::GenerateCRC(DAT_145ac6800, "MovementMessagePathComplete", BSCRC32::kForceCaseNone, 0);
              int result2 = DAT_145ac6800;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddcce0

// @f4 0x140ddce30
namespace f4m_140ddce30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d41118[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf4d0(void*, Object*);
void* FUN_140df1a70(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int DAT_145ac6804;
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddce30(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf4d0(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d41118;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (DAT_145ac6804 == 0)
                  BSCRC32::GenerateCRC(DAT_145ac6804, "MovementMessagePathFailed", BSCRC32::kForceCaseNone, 0);
              int result2 = DAT_145ac6804;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddce30

// @f4 0x140ddcf80
namespace f4m_140ddcf80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char DAT_142d410b8[];
__declspec(noalias) char FUN_140ddd680(Object5*, void*, int, void*, void*, void*);
void* FUN_140ddf610(void*, Object*);
void* FUN_140df1a70(Object5*);
int FUN_142537fb0();
extern "C" void* FUN_141b107a0(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = FUN_140ddd680(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;
    
    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char FUN_140ddcf80(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          FUN_140ddf610(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = DAT_142d410b8;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = FUN_142537fb0();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              FUN_141b107a0(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = FUN_140ddd680(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    FUN_140df1a70(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace f4m_140ddcf80
