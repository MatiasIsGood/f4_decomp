// src/f4staging/f4blk_1409b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x1409bf5f0
namespace f4m_1409bf5f0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            DeleteThis();
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& aPtr)
    {
        if (m_pObject != aPtr.m_pObject)
        {
            T* pOld = m_pObject;
            if (aPtr.m_pObject)
                aPtr.m_pObject->IncRefCount();
            m_pObject = aPtr.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// Hierarchy shortened: only the reference count matters here.
class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class BSGeometry : public NiAVObject {};
class BSFaceGenAnimationData : public NiRefObject {};

class NiPoint2
{
public:
    float x, y;
};

class NiPoint3
{
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

template <class T>
void BSSwap(T& to, T& from)
{
    T saved = from;
    from = to;
    to = saved;
}


extern unsigned int DAT_145a5d3b0[];
extern float DAT_145a5d430[];
extern unsigned short DAT_145a5d4a8[];
extern float DAT_145a5d4f0[];
extern NiPointer<NiAVObject> DAT_145a5d570[];
extern NiPointer<BSGeometry> DAT_145a5d660[];
extern NiPointer<NiNode> DAT_145a5d750[];
extern NiPoint2 DAT_145a5d840[];
extern NiPoint3 DAT_145a5d930[];
extern NiPointer<BSFaceGenAnimationData> DAT_145a5daa0[];
extern NiPointer<NiAVObject> DAT_145a5db90[];

namespace
{
// src: PC_PDB_2019 0x1409bf5f0
void SwapEyeTrackingEntry(unsigned int auiFrom, unsigned int auiTo)
{
    if (auiFrom == auiTo)
        return;

    BSSwap(DAT_145a5d3b0[auiTo], DAT_145a5d3b0[auiFrom]);
    BSSwap(DAT_145a5d660[auiTo], DAT_145a5d660[auiFrom]);
    BSSwap(DAT_145a5d750[auiTo], DAT_145a5d750[auiFrom]);
    BSSwap(DAT_145a5d570[auiTo], DAT_145a5d570[auiFrom]);
    BSSwap(DAT_145a5d4a8[auiTo], DAT_145a5d4a8[auiFrom]);
    BSSwap(DAT_145a5d430[auiTo], DAT_145a5d430[auiFrom]);
    BSSwap(DAT_145a5d840[auiTo], DAT_145a5d840[auiFrom]);
    BSSwap(DAT_145a5d930[auiTo], DAT_145a5d930[auiFrom]);
    BSSwap(DAT_145a5d4f0[auiTo], DAT_145a5d4f0[auiFrom]);
    BSSwap(DAT_145a5daa0[auiTo], DAT_145a5daa0[auiFrom]);
    BSSwap(DAT_145a5db90[auiTo], DAT_145a5db90[auiFrom]);
}
}
}   // namespace f4m_1409bf5f0

// @f4 0x1409bf7d0
namespace f4m_1409bf7d0 {
// Clears one eye-tracking record: releases its five owned objects, resets its
// three counters and restores its look direction to the shared default.

extern unsigned char DAT_140000000[];
extern unsigned char DAT_145c08da0[];
extern float DAT_145c08da8;

// Private stand-ins until the shared headers declare these types.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Point3
{
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    float x, y, z;
};

// src: PC_PDB_2019 0x1409bf7d0
void ZeroEyeTrackingEntry(unsigned int auiIndex)
{
    NiRefObject** owned0 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5d660);
    uint32_t* counter0 = reinterpret_cast<uint32_t*>(DAT_140000000 + 0x5a5d3b0);
    NiRefObject** owned1 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5d750);
    NiRefObject** owned2 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5d570);
    NiRefObject** owned3 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5daa0);
    uint32_t* counter1 = reinterpret_cast<uint32_t*>(DAT_140000000 + 0x5a5d430);
    uint32_t* counter2 = reinterpret_cast<uint32_t*>(DAT_140000000 + 0x5a5d4f0);
    NiRefObject** owned4 = reinterpret_cast<NiRefObject**>(DAT_140000000 + 0x5a5db90);
    Point3* direction = reinterpret_cast<Point3*>(DAT_140000000 + 0x5a5d930);

    NiRefObject* previous = owned0[auiIndex];
    counter0[auiIndex] = 0xFFFFFFFFu;
    if (previous)
    {
        owned0[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned1[auiIndex];
    if (previous)
    {
        owned1[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned2[auiIndex];
    if (previous)
    {
        owned2[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned3[auiIndex];
    counter1[auiIndex] = 0u;
    counter2[auiIndex] = 0u;
    if (previous)
    {
        owned3[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned4[auiIndex];
    if (previous)
    {
        owned4[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    Point3 look = *reinterpret_cast<const Point3*>(DAT_145c08da0);
    Point3* target = &direction[auiIndex];
    target->x = look.x;
    float lookZ = DAT_145c08da8;
    target->y = look.y;
    target->z = lookZ;
}
}   // namespace f4m_1409bf7d0

// @f4 0x1409bf900
namespace f4m_1409bf900 {
extern void* DAT_145a5daa0[];

void FUN_1406689a0(void* obj, float value);

// Applies each value in the input array to the corresponding object in the
// global table, skipping table slots that are empty.
void FUN_1409bf900(float* values, uint32_t count)
{
    void** table = DAT_145a5daa0;
    for (uint32_t i = 0; i < count; ++i) {
        void* obj = table[i];
        if (obj)
            FUN_1406689a0(obj, values[i]);
    }
}
}   // namespace f4m_1409bf900

// @f4 0x1409bf960
namespace f4m_1409bf960 {
extern int DAT_145a5d3a0;
extern int DAT_145a5d3a4;
extern char DAT_145a5d3b0[0x78];
extern float DAT_145a5d430[0x1e];

extern SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
extern SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;

extern char FUN_1409bdfd0;
extern char FUN_1409be030;
extern char FUN_1409be090;
extern char DAT_1409be130;
extern char DAT_1409be180;
extern char DAT_1409be1d0;
extern char DAT_1409be220;
extern char DAT_1409be270;
extern char DAT_1409be2c0;

extern void FUN_141c91bd0(Setting*, void*);

void fn_1409bf960() {
    if (DAT_145a5d3a0 == 0) {
        memset(DAT_145a5d3b0, 0xff, 0x78);
        DAT_145a5d3a0 = 0;
        DAT_145a5d3a4 = 0;
        for (int i = 0; i < 0x1e; ++i) {
            DAT_145a5d430[i] = -1.0f;
        }
        FUN_141c91bd0(&fEyeUpMaximumAngleDegrees, &FUN_1409bdfd0);
        FUN_141c91bd0(&fEyeDownMaximumAngleDegrees, &FUN_1409be030);
        FUN_141c91bd0(&fEyeLeftRightMaximumAngleDegrees, &FUN_1409be090);
        FUN_141c91bd0(&fEyeMinTimeOnTargetBeforeSaccade, &DAT_1409be130);
        FUN_141c91bd0(&fEyeMaxTimeOnTargetBeforeSaccade, &DAT_1409be180);
        FUN_141c91bd0(&fEyeMinTimeOnSaccadeBeforeTransition, &DAT_1409be1d0);
        FUN_141c91bd0(&fEyeMaxTimeOnSaccadeBeforeTransition, &DAT_1409be220);
        FUN_141c91bd0(&fEyeLeftRightMaximumSaccadeCoordOffset, &DAT_1409be270);
        FUN_141c91bd0(&fEyeUpMaximumSaccadeCoordOffset, &DAT_1409be2c0);
        FUN_141c91bd0(&fEyeDownMaximumSaccadeCoordOffset, &DAT_1409be2c0);
    }
}
}   // namespace f4m_1409bf960

// @f4 0x1409bfa90
namespace f4m_1409bfa90 {
struct RefObject_1409bfa90
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    uint32_t refCount;                     
};

struct GlobalData_1409bfa90
{
    uint8_t unk0000[0x5a5d3b0];            
    uint32_t state[0x20];                  
    uint32_t unk430[0x30];                 
    uint32_t unk4f0[0x20];                 
    RefObject_1409bfa90* unk570[0x1e];     
    RefObject_1409bfa90* unk660[0x1e];     
    RefObject_1409bfa90* unk750[0x3c];     
    struct Point3 {
        float x, y, z;
        Point3() {}
        Point3(const Point3& o) : x(o.x), y(o.y), z(o.z) {}
        Point3& operator=(const Point3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    } unk930[0x1e];
    uint8_t unk968[8];                    
    RefObject_1409bfa90* unkaa0[0x1e];     
    RefObject_1409bfa90* unkb90[0x1e];     
};

extern GlobalData_1409bfa90 DAT_140000000;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3a4;
extern GlobalData_1409bfa90::Point3 DAT_145c08da0;

static inline void ReleaseRef_1409bfa90(RefObject_1409bfa90* object)
{
    uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount));
    if (newRefCount == 0)
        object->unk08();
}

// src: PC_PDB_2019 0x1409bfa90
struct EyeTrackingService { static void KillSDM(); };

void EyeTrackingService::KillSDM()
{
    uintptr_t zero = 0;
    uint32_t i = static_cast<uint32_t>(zero);

    if (DAT_145a5d3a0 > static_cast<uint32_t>(zero))
    {
        do
        {
            uint32_t index = i;

            RefObject_1409bfa90* old = (&DAT_140000000)->unk660[index];
            (&DAT_140000000)->state[index] = 0xffffffff;
            if (old)
            {
                (&DAT_140000000)->unk660[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unk750[index];
            if (old)
            {
                (&DAT_140000000)->unk750[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unk570[index];
            if (old)
            {
                (&DAT_140000000)->unk570[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unkaa0[index];
            (&DAT_140000000)->unk430[index] = static_cast<uint32_t>(zero);
            (&DAT_140000000)->unk4f0[index] = static_cast<uint32_t>(zero);
            if (old)
            {
                (&DAT_140000000)->unkaa0[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            old = (&DAT_140000000)->unkb90[index];
            if (old)
            {
                (&DAT_140000000)->unkb90[index] = reinterpret_cast<RefObject_1409bfa90*>(zero);
                ReleaseRef_1409bfa90(old);
            }

            (&DAT_140000000)->unk930[index] = DAT_145c08da0;

            ++i;
        } while (i < DAT_145a5d3a0);
    }

    DAT_145a5d3a0 = static_cast<uint32_t>(zero);
    DAT_145a5d3a4 = static_cast<uint32_t>(zero);
}
}   // namespace f4m_1409bfa90

// @f4 0x1409bfbf0
namespace f4m_1409bfbf0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

extern BSSpinLock DAT_145a5d568;
extern unsigned DAT_145a5d3a0;
extern NiPointer<NiAVObject> DAT_145a5d570[];

namespace EyeTrackingService {
// src: PC_PDB_2019 0x1409bfbf0
void ChangePlayersEye(const NiPointer<NiAVObject>& aspFrom, const NiPointer<NiAVObject>& aspTo)
{
    DAT_145a5d568.Lock();
    if (aspFrom.m_pObject && aspTo.m_pObject) {
        for (unsigned i = 0; i < DAT_145a5d3a0; i++) {
            NiAVObject* old = DAT_145a5d570[i].m_pObject;
            if (old == aspFrom.m_pObject && old != aspTo.m_pObject) {
                NiAVObject* n = aspTo.m_pObject;
                if (n) _InterlockedIncrement(&n->refCount);
                DAT_145a5d570[i].m_pObject = n;
                if (old && AtomicDecrement(&old->refCount) == 0) old->DeleteThis();
            }
        }
    }
    DAT_145a5d568.Unlock();
}
}
}   // namespace f4m_1409bfbf0

// @f4 0x1409bfcd0
namespace f4m_1409bfcd0 {
extern "C" void FUN_1400244d0(void* self, uint32_t a);
extern "C" uint32_t DAT_145a5d3a0;
extern "C" uint32_t DAT_145a5d3b0;
extern "C" uint8_t DAT_145a5d660;
extern "C" volatile long DAT_145a5d568;
extern "C" volatile long DAT_145a5d56c;

struct RefCounted_1409bfcd0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1409bfcd0(uint32_t id, void** value)
{
    FUN_1400244d0(const_cast<long*>(&DAT_145a5d568), 0);
    uint32_t count = DAT_145a5d3a0;
    uint32_t idx = 0;
    if (count != 0) {
        uint32_t* table = &DAT_145a5d3b0;
        do {
            if (*table == id) {
                uint8_t* base = &DAT_145a5d660;
                void** slot = reinterpret_cast<void**>(base + static_cast<uint64_t>(idx) * 8);
                void* newPtr = *value;
                void* oldPtr = *slot;
                if (oldPtr != newPtr) {
                    if (newPtr != nullptr) {
                        _InterlockedIncrement(&reinterpret_cast<RefCounted_1409bfcd0*>(newPtr)->refCount);
                    }
                    *slot = newPtr;
                    if (oldPtr != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1409bfcd0*>(oldPtr)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(oldPtr);
                            reinterpret_cast<void(*)(void*)>(vtbl[1])(oldPtr);
                        }
                    }
                }
                break;
            }
            ++idx;
            ++table;
        } while (idx < count);
    }
    long cur = DAT_145a5d56c;
    if (cur - 1 == 0) {
        DAT_145a5d568 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a5d56c, 0, cur);
    } else {
        _InterlockedDecrement(&DAT_145a5d56c);
    }
}
}   // namespace f4m_1409bfcd0

// @f4 0x1409bfdb0
namespace f4m_1409bfdb0 {
struct EyeNode {
  virtual ~EyeNode();
  virtual void DeleteThis();
  long references;
  long release() {
    long left = _InterlockedDecrement(&references);
    if (!left)
      DeleteThis();
    return left;
  }
};
struct EyeNodePtr {
  EyeNode *node;
  EyeNodePtr &operator=(const EyeNodePtr &source) {
    EyeNode *incoming = source.node;
    EyeNode *previous = node;
    if (previous != incoming) {
      if (incoming)
        _InterlockedIncrement(&incoming->references);
      node = incoming;
      if (previous)
        previous->release();
    }
    return *this;
  }
};

struct EyePoint {
  float x, y, z;
  EyePoint &operator=(const EyePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const EyePoint DAT_145c08da0;
extern EyePoint DAT_145a5d930[30];
extern EyeNodePtr DAT_145a5d660[30], DAT_145a5d750[30], DAT_145a5d570[30],
    DAT_145a5daa0[30];
extern unsigned DAT_145a5d3a0, DAT_145a5d3a4, DAT_145a5d3a8;
extern unsigned DAT_145a5d3b0[30], DAT_145a5d4f0[30];
extern unsigned short DAT_145a5d4a8[30];
extern float DAT_145a5d430[30];
extern BSSpinLock DAT_145a5d568;
extern void FUN_1400244d0(BSSpinLock *, unsigned);
extern void FUN_1409bf5f0(unsigned, unsigned);
struct EyeTrackingLock {
  BSSpinLock &lock;
  EyeTrackingLock(BSSpinLock &mutex) : lock(mutex) { FUN_1400244d0(&lock, 0); }
  void release() {
    long previous = lock.lockCount;
    long *count = (long*)&lock.lockCount;
    if (previous - 1 == 0) {
      lock.owningThread = 0;
      _mm_mfence();
      _InterlockedCompareExchange(count, 0, previous);
    } else
      _InterlockedDecrement(count);
  }
};
unsigned FUN_1409bfdb0(const EyeNodePtr &left, const EyeNodePtr &right,
                       const EyeNodePtr &focus, const EyeNodePtr &root) {
  EyeTrackingLock guard(DAT_145a5d568);
  unsigned id = ~0u;
  if (left.node && right.node && DAT_145a5d3a0 < 30) {
    DAT_145a5d660[DAT_145a5d3a0] = left;
    DAT_145a5d750[DAT_145a5d3a0] = right;
    DAT_145a5d570[DAT_145a5d3a0] = focus;
    id = DAT_145a5d3a8++;
    DAT_145a5d3b0[DAT_145a5d3a0] = id;
    DAT_145a5d430[DAT_145a5d3a0] = -1.0f;
    DAT_145a5d4f0[DAT_145a5d3a0] = 0;
    DAT_145a5d4a8[DAT_145a5d3a0] = 16;
    DAT_145a5daa0[DAT_145a5d3a0] = root;
    DAT_145a5d930[DAT_145a5d3a0] = DAT_145c08da0;
    if (focus.node) {
      if (DAT_145a5d3a4 != DAT_145a5d3a0)
        FUN_1409bf5f0(DAT_145a5d3a4, DAT_145a5d3a0);
      ++DAT_145a5d3a4;
    }
    ++DAT_145a5d3a0;
  }
  guard.release();
  return id;
}
}   // namespace f4m_1409bfdb0

// @f4 0x1409bfff0
namespace f4m_1409bfff0 {
// src: PC_PDB_2019 0x1409bfff0

struct NiAVObject {
    virtual void V0();
    virtual void V1();
    uint32_t refCount;
};

struct NiPointerAV {
    NiAVObject* ptr;

    NiPointerAV& operator=(NiAVObject* rhs) {
        if (ptr != rhs) {
            NiAVObject* old = ptr;
            if (rhs) {
                _InterlockedIncrement(reinterpret_cast<long*>(&rhs->refCount));
            }
            ptr = rhs;
            if (old && _InterlockedDecrement(reinterpret_cast<long*>(&old->refCount)) == 0) {
                old->V1();
            }
        }
        return *this;
    }
};

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3& operator=(const Vec3& o) {
        float vx = o.x;
        float vy = o.y;
        float vz = o.z;
        x = vx;
        y = vy;
        z = vz;
        return *this;
    }
};

extern "C" {
extern BSSpinLock DAT_145a5d568;
extern uint32_t DAT_145a5d3a0;
extern uint32_t DAT_145a5d3a4;
extern uint32_t DAT_145a5d3b0[];
extern float DAT_145a5d430[];
extern uint16_t DAT_145a5d4a8[];
extern NiPointerAV DAT_145a5d570[];
extern Vec3 DAT_145a5d930[];
extern NiPointerAV DAT_145a5db90[];
extern Vec3 DAT_145c08da0;

void FUN_1409bf5f0(uint32_t, uint32_t);
}

namespace EyeTrackingService {
void ChangeEyeTarget(uint32_t auiHandle, const NiPointerAV& aspTarget) {
    DAT_145a5d568.Lock();
    for (uint32_t i = 0; i < DAT_145a5d3a0; ++i) {
        if (DAT_145a5d3b0[i] == auiHandle) {
            NiAVObject* cur = DAT_145a5d570[i].ptr;
            DAT_145a5d4a8[i] = 16;
            DAT_145a5d430[i] = -1.0f;
            NiAVObject* target = aspTarget.ptr;
            if (target) {
                if (cur) {
                    DAT_145a5d570[i] = target;
                } else {
                    _InterlockedIncrement(reinterpret_cast<long*>(&target->refCount));
                    DAT_145a5d570[i].ptr = target;
                    FUN_1409bf5f0(i, DAT_145a5d3a4);
                    DAT_145a5d3a4++;
                }
            } else if (cur) {
                DAT_145a5d570[i].ptr = nullptr;
                long count79 = _InterlockedDecrement(reinterpret_cast<long*>(&cur->refCount));
                if (count79 == 0) {
                    cur->V1();
                }
                NiAVObject* other = DAT_145a5db90[i].ptr;
                if (other) {
                    DAT_145a5db90[i].ptr = nullptr;
                    if (_InterlockedDecrement(reinterpret_cast<long*>(&other->refCount)) == 0) {
                        other->V1();
                    }
                }
                DAT_145a5d930[i] = DAT_145c08da0;
                FUN_1409bf5f0(i, DAT_145a5d3a4 - 1);
                DAT_145a5d3a4--;
            }
            i = DAT_145a5d3a0;
        }
    }
    DAT_145a5d568.Unlock();
}
}
}   // namespace f4m_1409bfff0
