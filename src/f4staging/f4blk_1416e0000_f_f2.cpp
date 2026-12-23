// src/f4staging/f4blk_1416e0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include "BSScrapArray.h"
#include <new>
#include "BSTArray_inst.h"

// @f4 0x1416ef000
namespace f4m_1416ef000 {
class BSFixedString {
public:
  unsigned int QLength() const throw();
  const char *data;
};

namespace AnimationSpeedInformationTypes {
enum GraphSpeedInputResponse { kNone = 0, kExact = 1, kAdjusted = 2 };
struct RequestedSpeed {
  float fSpeed;
};
struct GraphSpeedInput {
  GraphSpeedInput(float afSpeed) throw();
  float fSpeed;
};
struct AnimationStateAdjustment;
}

struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, unsigned N> class BSTObjectArena {
public:
  template <class A, class B> unsigned int Add(A a, B b) throw();
};

typedef BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> StateAdjustmentArena;

class AnimationSpeedContour {
public:
  virtual ~AnimationSpeedContour();
  void *unk08;
  BSTArrayHeapAllocator directionsData;
  BSTArrayBase directions;
  char pad24[0x58 - 0x24];
protected:
  bool AreDirectionsCloseEnoughToUseAsBin(float afDirection1C, float afDirection2C) const throw();
};

class IndividualClipAnimationSpeedContour : public AnimationSpeedContour {
public:
  NiPoint3 MovementDirection;
  BSFixedString PlaybackSpeedVariable;
  float fSpeed;
private:
  virtual AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionImpl(
      const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC,
      const StateAdjustmentArena &, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput,
      StateAdjustmentArena &arStateAdjustementToMakeA) const;
};

extern float DAT_14382cd18;

// src: PC_PDB_2019 0x1416ef000
AnimationSpeedInformationTypes::GraphSpeedInputResponse
IndividualClipAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl(
    const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC,
    const StateAdjustmentArena &, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput,
    StateAdjustmentArena &arStateAdjustementToMakeA) const {
  if (!directions.size ||
      !AreDirectionsCloseEnoughToUseAsBin(afDirectionC, static_cast<const float *>(directionsData.data)[0]))
    return AnimationSpeedInformationTypes::kNone;
  arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(fSpeed);
  if (PlaybackSpeedVariable.QLength()) {
    float fRatio = (arRequestedSpeed.fSpeed - fSpeed) / fSpeed;
    float fMaxAdjustment = DAT_14382cd18;
    if (fabsf(fRatio) < fMaxAdjustment) {
      arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(arRequestedSpeed.fSpeed);
      arStateAdjustementToMakeA.Add<const BSFixedString &, float>(PlaybackSpeedVariable, fRatio + 1.0f);
      return AnimationSpeedInformationTypes::kExact;
    }
    arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(
        ((fRatio > 0.0f ? 1.0f : -1.0f) * fMaxAdjustment + 1.0f) * fSpeed);
    arStateAdjustementToMakeA.Add<const BSFixedString &, float>(
        PlaybackSpeedVariable, fRatio < 1.0f ? 1.0f - fMaxAdjustment : fMaxAdjustment + 1.0f);
    return AnimationSpeedInformationTypes::kAdjusted;
  }
  if (fabsf(arRequestedSpeed.fSpeed - fSpeed) < FLT_EPSILON) {
    arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(fSpeed);
    return AnimationSpeedInformationTypes::kExact;
  }
  return AnimationSpeedInformationTypes::kNone;
}
}   // namespace f4m_1416ef000

// @f4 0x1416ef1c0
namespace f4m_1416ef1c0 {
class NiPoint3
{
public:
    float x, y, z;
    float GetZAngleFromVector() const;
};
namespace AnimationSpeedInformationTypes
{
struct RequestedSpeed
{
    float speed;
    RequestedSpeed(float speed);
};
}
class BSScrapArrayAllocator
{
public:
    void* data;
    unsigned int capacity;
    void* scrapHeap;
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
template <class T, class A> unsigned int AddUnique(BSTArray<T, A>& array, const T& value);
extern const float DAT_142c49dd8;
extern const float DAT_142c49ddc;
extern const float DAT_142c54430;
extern float DAT_145b03548;
class IndividualClipAnimationSpeedContour
{
private:
    virtual bool GetOptimalSpeedsForDirectionImpl(float afDirectionC,
        BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>& arOptimalSpeedA) const;
};

// src: PC_PDB_2019 0x1416ef1c0
bool IndividualClipAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl(float afDirectionC,
    BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>& arOptimalSpeedA) const
{
    const NiPoint3& movement = *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 88);
    if (0.0f == movement.x && 0.0f == movement.y)
        return false;
    float angle = afDirectionC - movement.GetZAngleFromVector();
    if (angle > DAT_142c49dd8)
        angle = fmodf(angle - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
    else if (!(angle >= DAT_142c49ddc))
        angle = fmodf(angle - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
    const float magnitude = static_cast<float>(fabs(angle));
    if (!(magnitude >= DAT_145b03548))
    {
        const float speed = *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 112);
        AddUnique<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>(arOptimalSpeedA, AnimationSpeedInformationTypes::RequestedSpeed(speed));
        return true;
    }
    return false;
}
}   // namespace f4m_1416ef1c0

// @f4 0x1416ef2b0
namespace f4m_1416ef2b0 {
extern unsigned char DAT_142c49dd8[];
extern unsigned char DAT_142c49ddc[];
extern unsigned char DAT_142c54430[];
extern unsigned char DAT_14382cd18[];
__int64 FUN_1416eb4e0(__int64, float);
unsigned char FUN_1416f0cf0(__int64, float, int);
int FUN_141b42170(__int64);
float FUN_141b8f780(__int64);

unsigned char FUN_1416ef2b0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1008;
    float v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned char v1013;
    float v1021;
    float v1027;
    float v1028;
    float v1029;
    float v1030;
    float v1031;
    float v1039;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1057;
    float v1063;
    __int64 v1064;
    unsigned int v1069;
    float v1078;
    __int64 v1079;
    float v1080;
    float v1081;
    float v1082;
    __int64 v1087;
    float v1096;
    __int64 v1097;
    unsigned int v1098;
    __int64 v1112;
    float v1113;
    float v1114;
    float v1115;
    __int64 v1120;
    float v1129;
    __int64 v1130;
    unsigned int v1131;
    unsigned char v1136;
    __int64 v_lh0;
    v1008 = (__int64)((__int64)(a0));
    v1009 = (float)((float)0);
    v1010 = (__int64)((__int64)(a0) + (__int64)88);
    v1011 = (__int64)((__int64)(a2));
    v1012 = (__int64)((__int64)(a1));
    if (!(v1009 != (float)*(float*)((char*)(v1010)))) {
        if (!(v1009 != (float)*(float*)((char*)(v1010) + 4))) {
            v1013 = (unsigned char)((unsigned char)0);
            goto L1416ef3c8;
        }
    }
    v1021 = (float)FUN_141b8f780((__int64)(v1010));
    v1027 = (float)((float)(*(float*)DAT_142c49dd8));
    v1028 = (float)(v1021);
    if (!(v1028 <= v1027)) {
        v1029 = (float)(v1028 - (float)(*(float*)DAT_142c49ddc));
        v1030 = (float)((float)(*(float*)DAT_142c54430));
        v1031 = (float)(v1029);
        v1039 = (float)fmodf((float)(v1031), (float)(v1030));
        v1045 = (float)(v1039);
        v1028 = (float)(v1045 - v1027);
        goto L1416ef352;
    }
    v1046 = (float)((float)(*(float*)DAT_142c49ddc));
    if (!(v1028 >= v1046)) {
        v1047 = (float)((float)(*(float*)DAT_142c54430));
        v1048 = (float)(v1028 - v1046);
        v1049 = (float)(v1048);
        v1057 = (float)fmodf((float)(v1049), (float)(v1047));
        v1063 = (float)(v1057);
        v1028 = (float)(v1063 + v1027);
    }
    L1416ef352:;
    v1064 = (__int64)(v1008 + (__int64)104);
    v1069 = (int)FUN_141b42170((__int64)(v1064));
    if (v1069 != (unsigned int)0) {
        v1009 = (float)((float)(*(float*)DAT_14382cd18));
    }
    v1078 = (float)((float)1.0f);
    v1079 = (__int64)((__int64)&v_lh0);
    v1080 = (float)(v1078);
    v1081 = (float)(v1080 - v1009);
    v1082 = (float)(v1081 * (float)*(float*)((char*)(v1008) + 112));
    v1087 = (__int64)FUN_1416eb4e0((__int64)(v1079), (float)(v1082));
    v1096 = (float)(v1028);
    v1097 = (__int64)(v1012);
    v1098 = (unsigned int)(*(int*)((char*)(v1087)));
    FUN_1416f0cf0((__int64)(v1097), (float)(v1096), (int)((int)(v1098)));
    v1112 = (__int64)((__int64)&v_lh0);
    v1113 = (float)(v1078 + v1009);
    v1114 = (float)(v1113 * (float)*(float*)((char*)(v1008) + 112));
    v1115 = (float)(v1114);
    v1120 = (__int64)FUN_1416eb4e0((__int64)(v1112), (float)(v1115));
    v1129 = (float)(v1028);
    v1130 = (__int64)(v1011);
    v1131 = (unsigned int)(*(int*)((char*)(v1120)));
    v1136 = (unsigned char)FUN_1416f0cf0((__int64)(v1130), (float)(v1129), (int)((int)(v1131)));
    v1013 = (unsigned char)((unsigned char)1);
    L1416ef3c8:;
    return (unsigned char)(v1013);
}
}   // namespace f4m_1416ef2b0

// @f4 0x1416ef570
namespace f4m_1416ef570 {
template <class T> struct ContourSamples : BSTArrayHeapAllocator, BSTArrayBase {
  const T &at(unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
  void find(const float &value, unsigned &index) const {
    unsigned result = unsigned(-1);
    if (!size)
      result = 0;
    else {
      int low = 0;
      int high = size - 1;
      while (low <= high && result == unsigned(-1)) {
        unsigned mid = low + ((high - low) >> 1);
        int order = at(mid).compare(value);
        if (order > 0)
          low = mid + 1;
        else if (order < 0)
          high = mid - 1;
        else
          result = mid;
      }
      if (result == unsigned(-1))
        result = low;
    }
    index = result;
  }
};

struct SpeedPoint {
  float value, key;
  int compare(float a) const { return a > key ? 1 : (a < key ? -1 : 0); }
};
struct DirectionCurve {
  ContourSamples<SpeedPoint> points;
  float key;
  int compare(float a) const { return a > key ? 1 : (a < key ? -1 : 0); }
};
struct SpeedSampledAnimationSpeedContour {
  char contourData[0x58];
  ContourSamples<DirectionCurve> curves;
  char samplingData[0x30];
  bool linear;
};
extern float DAT_14382cd08;
extern const SpeedPoint DAT_145c08fd8;
struct SpeedValue {
  float value;
};
extern SpeedValue *FUN_1416eb500(SpeedValue *, float);

int FUN_1416ef570(const SpeedSampledAnimationSpeedContour *contour,
                  const float &speed, float inputAngle, void *,
                  SpeedValue &out) {
  float angle = inputAngle;
  if (!contour->linear) {
    float period = DAT_14382cd08;
    if (period >= 0) {
      if (angle > period)
        angle = fmodf(angle, period);
      else if (angle < 0)
        angle = fmodf(angle, period) + period;
    }
  }
  unsigned curveIndex;
  contour->curves.find(angle, curveIndex);
  if (curveIndex == unsigned(-1) || curveIndex == contour->curves.size)
    curveIndex = 0;
  if (curveIndex < contour->curves.size) {
    const ContourSamples<SpeedPoint> &points =
        contour->curves.at(curveIndex).points;
    unsigned pointIndex;
    points.find(speed, pointIndex);
    if (pointIndex != unsigned(-1) && pointIndex < points.size) {
      const SpeedPoint &next = points.at(pointIndex);
      const SpeedPoint &previous =
          pointIndex ? points.at(pointIndex - 1) : DAT_145c08fd8;
      float span = next.key - previous.key;
      float weight = 1.0f;
      if (fabsf(span) > FLT_EPSILON)
        weight = (next.key - speed) / span;
      SpeedValue result;
      out = *FUN_1416eb500(&result, previous.value * weight +
                                        next.value * (1.0f - weight));
      return 1;
    }
    if (pointIndex == points.size) {
      SpeedValue result;
      out = *FUN_1416eb500(&result, points.at(points.size - 1).value);
      return 2;
    }
  }
  return 0;
}
}   // namespace f4m_1416ef570

// @f4 0x1416ef7b0
namespace f4m_1416ef7b0 {
namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float fSpeed;
    explicit RequestedSpeed(float afSpeed);
    bool operator==(const RequestedSpeed& other) const { return fSpeed == other.fSpeed; }
};
}
using AnimationSpeedInformationTypes::RequestedSpeed;
template<class K, class V> struct BSTTuple { K first; V second; };
template<class T> struct BSTArrayIterator {
    const T* current;
    explicit BSTArrayIterator(const T* p) : current(p) {}
    const T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() const { const T* first; if (!size) first = 0; else first = static_cast<const T*>(data); return Iterator(first); }
    Iterator end() const { const T* last; if (!size) last = 0; else last = static_cast<const T*>(data)+size; return Iterator(last); }
};
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline unsigned Find(const T& item) const {
        unsigned found = -1;
        for (unsigned i = 0; i < size && found == -1; ++i)
            if (static_cast<const T*>(data)[i] == item)
                found = i;
        return found;
    }
    __forceinline void AddUnique(const T& item) {
        if (Find(item) != -1)
            return;
        ScrapFunctor functor = {DAT_142c49db8, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != -1)
            new (&static_cast<T*>(data)[index]) T(item);
    }
};
extern const float DAT_142c49dd8;
extern float DAT_145b0354c;
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
    char contourState[0x50];
};
struct BSSpeedSampleStateData { char state[0x30]; };
class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour {
    BSSpeedSampleStateData StoredSpeedData;
    BSTArray<BSTTuple<float,float> > OptimalDirectionAndSpeedA;
    bool DataZeroCentered;
    virtual bool GetOptimalSpeedsForDirectionImpl(float afDirectionC, BSScrapArray<RequestedSpeed>& arOptimalSpeedA) const;
};

// src: PC_PDB_2019 0x1416ef7b0
bool SpeedSampledAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl(float afDirectionC, BSScrapArray<RequestedSpeed>& arOptimalSpeedA) const {
    bool result = false;
    for (const auto& optimal : OptimalDirectionAndSpeedA) {
        float direction = optimal.first - afDirectionC;
        if (direction > DAT_142c49dd8)
            direction = fmodf(direction - -3.1415927f, 6.2831855f) - DAT_142c49dd8;
        else if (!(direction >= -3.1415927f))
            direction = fmodf(direction - -3.1415927f, 6.2831855f) + DAT_142c49dd8;
        if (fabsf(direction) < DAT_145b0354c) {
            arOptimalSpeedA.AddUnique(RequestedSpeed(optimal.second));
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1416ef7b0

// @f4 0x1416efa20
namespace f4m_1416efa20 {
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

template <class T>
struct BSTArrayIterator1416efa20
{
    const T* ptr;

    explicit BSTArrayIterator1416efa20(const T* p) : ptr(p) {}
    const T& operator*() const { return *ptr; }
    const T* operator->() const { return ptr; }
    BSTArrayIterator1416efa20& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator1416efa20& other) const { return ptr != other.ptr; }
};

template <class T>
BSTArrayIterator1416efa20<T> Begin1416efa20(const BSTArray<T, BSTArrayHeapAllocator>& a)
{
    const T* first = 0;
    if (a.size)
        first = static_cast<const T*>(a.data);
    return BSTArrayIterator1416efa20<T>(first);
}

template <class T>
BSTArrayIterator1416efa20<T> End1416efa20(const BSTArray<T, BSTArrayHeapAllocator>& a)
{
    const T* last = 0;
    if (!a.size)
        last = 0;
    else
        last = static_cast<const T*>(a.data) + a.size;
    return BSTArrayIterator1416efa20<T>(last);
}

template <class TupleT, class T1, class T2>
uint32_t Add1416efa20(BSTArray<TupleT, BSTArrayHeapAllocator>& a, T1 aFirst, T2 aSecond)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(static_cast<BSTArrayHeapAllocator*>(&a));
    uint32_t uiIndex = a.AddUninitialized(functor, a.capacity, sizeof(TupleT));
    reinterpret_cast<const void**>(&functor)[0] = DAT_142c496c8;
    if (uiIndex != 0xFFFFFFFF)
        new (static_cast<TupleT*>(a.data) + uiIndex) TupleT(aFirst, aSecond);
    return uiIndex;
}

namespace AnimationSpeedInformationTypes
{
struct RequestedSpeed
{
    RequestedSpeed(float afSpeed);

    float fSpeed;
};
}

class BSSpeedSampleStateData
{
public:
    struct DirectionSampleData
    {
        BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator> SpeedSamplesA;
        float fDirection;
    };

    BSTArray<DirectionSampleData, BSTArrayHeapAllocator> DirectionSamplesA;
    uint32_t uiUnknown18;
    float fUnknown1C;
    float fUnknown20;
    float fUnknown24;
    float fUnknown28;
};

typedef BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> RequestedSpeedArray;

class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();

private:
    virtual bool CreateDirectionalMinAndMaxArraysImpl(RequestedSpeedArray& arDirectionMinA, RequestedSpeedArray& arDirectionMaxA) const = 0;

public:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
private:
    virtual bool CreateDirectionalMinAndMaxArraysImpl(RequestedSpeedArray& arDirectionMinA, RequestedSpeedArray& arDirectionMaxA) const;

public:
    BSSpeedSampleStateData StoredSpeedData;
    BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator> OptimalDirectionAndSpeedA;
    bool DataZeroCentered;
};

extern const float DAT_142c49dd8;
extern const float DAT_142c49ddc;
extern const float DAT_142c54430;

// src: PC_PDB_2019 0x1416efa20
bool SpeedSampledAnimationSpeedContour::CreateDirectionalMinAndMaxArraysImpl(RequestedSpeedArray& arDirectionMinA, RequestedSpeedArray& arDirectionMaxA) const
{
    const float fMinAngle = -3.1415927f;
    const float fAngleRange = 6.2831855f;

    bool result = false;
    BSTArrayIterator1416efa20<BSSpeedSampleStateData::DirectionSampleData> it = Begin1416efa20(StoredSpeedData.DirectionSamplesA);
    BSTArrayIterator1416efa20<BSSpeedSampleStateData::DirectionSampleData> end = End1416efa20(StoredSpeedData.DirectionSamplesA);
    for (; it != end; ++it)
    {
        if (it->SpeedSamplesA.size == 0)
            continue;

        float direction = it->fDirection;
        if (!DataZeroCentered)
        {
            if (direction > DAT_142c49dd8)
                direction = fmodf(direction - fMinAngle, fAngleRange) - DAT_142c49dd8;
            else if (direction < fMinAngle)
                direction = fmodf(direction - fMinAngle, fAngleRange) + DAT_142c49dd8;
        }

        Add1416efa20(arDirectionMinA, direction, AnimationSpeedInformationTypes::RequestedSpeed(static_cast<const BSTTuple<float, float>*>(it->SpeedSamplesA.data)[0].second));
        uint32_t lastIndex = it->SpeedSamplesA.size - 1;
        Add1416efa20(arDirectionMaxA, direction, AnimationSpeedInformationTypes::RequestedSpeed(static_cast<const BSTTuple<float, float>*>(it->SpeedSamplesA.data)[lastIndex].second));
        result = true;
    }
    return result;
}
}   // namespace f4m_1416efa20
