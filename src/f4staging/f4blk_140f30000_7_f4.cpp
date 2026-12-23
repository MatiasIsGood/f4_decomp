// src/f4staging/f4blk_140f30000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f37030
namespace f4m_140f37030 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c58b88[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown140f37030Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller description: two names and two values.  src: PC_PDB_2019 0x140f37030
struct Unknown140f37030Description {
    Unknown140f37030Description(Unknown140f37030Description&& other)
        : first(other.first), second(other.second), value(other.value), extra(other.extra)
    {
    }

    BSFixedString first;
    BSFixedString second;
    uint64_t value;
    uint32_t extra;
};

// A BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >.
// src: PC_PDB_2019 0x140f37030
class Unknown140f37030Array {
public:
    Unknown140f37030Description* GetData()
    {
        Unknown140f37030Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f37030Description*>(&local);
        } else {
            pData = static_cast<Unknown140f37030Description*>(heap);
        }
        return pData;
    }

    // Adds amValue at the end; returns its index.  src: PC_PDB_2019 0x140f37030
    uint32_t FUN_140f37030(Unknown140f37030Description&& amValue);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[1024];
    };
    BSTArrayBase base;
};

uint32_t Unknown140f37030Array::FUN_140f37030(Unknown140f37030Description&& amValue)
{
    Unknown140f37030Functor functor;
    functor.vtable = DAT_142c58b88;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f37030Description));
    functor.vtable = DAT_142c496c8;
    new (GetData() + index) Unknown140f37030Description(static_cast<Unknown140f37030Description&&>(amValue));
    return index;
}
}   // namespace f4m_140f37030

// @f4 0x140f370e0
namespace f4m_140f370e0 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<16 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140f370e0
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16 >>::Add(const BSFixedString& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c52e70;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(value);
    }
    return index;
}
}   // namespace f4m_140f370e0

// @f4 0x140f37320
namespace f4m_140f37320 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d00198[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<64 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140f37320
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64 >>::Add(const BSFixedString& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142d00198;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(value);
    }
    return index;
}
}   // namespace f4m_140f37320

// @f4 0x140f37e60
namespace f4m_140f37e60 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(const NiPoint3 &v) const {
    return NiPoint3(x * v.x, y * v.y, z * v.z);
  }

  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0;
namespace Movement {
struct MaxSpeeds {
  float speeds[28];
};
} // namespace Movement
struct MovementHandlerAgentUpdateDataSmallDelta {
  struct Input {
    char movementState[0xc4];
    float deltaTime;
  } *input;
  struct Output {
    NiPoint3 direction;
    float directionWeight;
    NiPoint3 rotationSpeed;
    float rotationWeight, speed;
  } *output;
};
class IMovementState {
public:
  struct Methods {
    void *base[10];
    bool (*getMaxSpeeds)(IMovementState *, Movement::MaxSpeeds &);
  } *methods;
  void GetMaxRotationSpeed(const Movement::MaxSpeeds &, NiPoint3 &) const;
};
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *controller;
  IMovementState *state;
};
class IMovementHandlerAgent {
public:
  virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &) = 0;
};
class BSReadWriteLock {
public:
  unsigned owner, lock;
  void LockForRead();
  void UnlockRead();
};
class MovementHandlerAgent : public MovementAgent,
                             public IMovementHandlerAgent {};
class MovementHandlerAgentDirectControl : public MovementHandlerAgent {
public:
  struct StateData {
    NiPoint3 direction;
    float speed;
    NiPoint3 rotation;
    float directionTimer, speedTimer, rotationTimer;
  } State;
  void *pRegisterInterface;
  BSReadWriteLock Lock;
  NiPoint3 TargetMovementDirectionEuler;
  float fTargetMovementSpeedMult;
  NiPoint3 TargetMovementRotationSpeedMult;
  virtual void
  UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData);
};
extern void FUN_140f386d0(NiPoint3 &, const NiPoint3 &, float &, float);
extern void FUN_1424e9b50(const NiPoint3 &, NiPoint3 &);
extern float FUN_1424ea160(const NiPoint3 &, const Movement::MaxSpeeds &);

class MovementReadGuard {
public:
  BSReadWriteLock *lock;
  MovementReadGuard(BSReadWriteLock &l) : lock(&l) { l.LockForRead(); }
  ~MovementReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};

static inline void ramp(float &value, const float &target, float &timer,
                        float delta) {
  if (timer > delta) {
    value += (target - value) * delta / timer;
    timer -= delta;
  } else if (timer > 0.0f) {
    value = target;
    timer = 0.0f;
  }
}

// src: PC_PDB_2019 0x140f37e60
void MovementHandlerAgentDirectControl::UpdateSmallDelta(
    MovementHandlerAgentUpdateDataSmallDelta &arUpdateData) {
  MovementReadGuard guard(Lock);
  Movement::MaxSpeeds maxSpeeds;
  for (unsigned i = 0; i < 28; ++i)
    maxSpeeds.speeds[i] = 0.0f;
  if (state->methods->getMaxSpeeds(state, maxSpeeds)) {
    float delta = arUpdateData.input->deltaTime;
    FUN_140f386d0(State.direction, TargetMovementDirectionEuler,
                  State.directionTimer, delta);
    ramp(State.speed, fTargetMovementSpeedMult, State.speedTimer, delta);
    FUN_140f386d0(State.rotation, TargetMovementRotationSpeedMult,
                  State.rotationTimer, delta);
    arUpdateData.output->direction = State.direction;
    NiPoint3 speedVec(DAT_145c08da0);
    FUN_1424e9b50(State.direction, speedVec);
    speedVec *= State.speed;
    arUpdateData.output->speed = FUN_1424ea160(speedVec, maxSpeeds);
    NiPoint3 currentMaxRotationSpeed(DAT_145c08da0);
    state->GetMaxRotationSpeed(maxSpeeds, currentMaxRotationSpeed);
    arUpdateData.output->rotationSpeed =
        currentMaxRotationSpeed * State.rotation;
  }
}
}   // namespace f4m_140f37e60
