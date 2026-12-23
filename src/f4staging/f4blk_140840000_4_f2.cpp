// src/f4staging/f4blk_140840000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140844cb0
namespace f4m_140844cb0 {
extern __m128 DAT_142c49380;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __forceinline __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
  __forceinline float Length() const { return sqrtf(x * x + y * y); }
  __forceinline float Unitize() {
    float fLength = Length();
    if (fLength > 1e-06f) {
      float fRecip = 1.0f / fLength;
      x *= fRecip;
      y *= fRecip;
    } else {
      x = 0.0f;
      y = 0.0f;
      fLength = 0.0f;
    }
    return fLength;
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A &operator=(const NiPoint3A &p) {
    put(p.get());
    return *this;
  }
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  __m128 get() const { return _mm_load_ps(&x); }
  void put(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A Cross(const NiPoint3A &other) const {
    PackedFloat4 azxy = permute<0xd2>(get());
    PackedFloat4 byzx = permute<0xc9>(other.get());
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    NiPoint3A result;
    result.put(_mm_and_ps(_mm_sub_ps(positive, negative), DAT_142c49380));
    return result;
  }
};

extern const NiPoint3 DAT_1438487c0;

template <class T> class NiPointer {
  T *ptr;
public:
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heapStorage;
    unsigned char localStorage[N];
  };
  void *GetData() { return local ? localStorage : heapStorage; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
  __forceinline void DestructItems(unsigned int aiStartIndex, unsigned int aiCount) {
    T *item = static_cast<T *>(this->GetData()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
      item[i].~T();
  }
  __forceinline void clear() {
    if (this->GetData()) {
      DestructItems(0, size);
      size = 0;
    }
  }
};

extern void FUN_140844f10(NiPoint3A &arAimPos);
extern void FUN_140844f90(NiPoint3A &arAimVec);

class AimModelPlayerComponent {
public:
  class ActorTarget {
    NiPointer<Actor> target;
    unsigned char targetState[16];
  };

  class ActorTargetCollector {
  public:
    void Initialize();

    BSTSmallArray<ActorTarget, 4> Actors;
    NiPoint3A AimingPos;
    NiPoint3A AimingDir;
    NiPoint3A AimPlaneBasisX;
    NiPoint3A AimPlaneBasisY;
    NiPoint2 ZProjUnit;
    NiPoint2 ZProjPerp;
    float fZScale;
  };
};

// src: PC_PDB_2019 0x140844cb0
void AimModelPlayerComponent::ActorTargetCollector::Initialize() {
  Actors.clear();
  FUN_140844f10(AimingPos);
  FUN_140844f90(AimingDir);
  AimPlaneBasisX = NiPoint3A(DAT_1438487c0).Cross(AimingDir);
  AimPlaneBasisY = AimPlaneBasisX.Cross(AimingDir);
  ZProjUnit = NiPoint2(AimPlaneBasisX.z, AimPlaneBasisY.z);
  fZScale = ZProjUnit.Unitize();
  ZProjPerp = NiPoint2(ZProjUnit.y, -ZProjUnit.x);
}
}   // namespace f4m_140844cb0
