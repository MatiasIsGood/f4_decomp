// src/f4staging/f4blk_1428b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1428b9130
namespace f4m_1428b9130 {
extern "C" {
extern __declspec(align(16)) const float DAT_142c5b760[4], DAT_142d51e80[4],
    DAT_14309b9d0[4];
extern const __m128i DAT_142c49190, DAT_142ea1ca0;
}
namespace Umbra {
class Vector4i {
public:
  __m128i lanes;
};

class Transformer {
  __m128 matrix[4];
  __declspec(align(16)) float clipColumns[4][4];

public:
  void transformBox(Vector4i &rect, __m128 boxMin, __m128 boxMax, bool clipNear,
                    const Vector4i &scissor, float &area) const;
};

static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}

static __forceinline void inverseWeights(const __m128 &w, const __m128 &farW,
                                         __m128 &invW, __m128 &invFarW) {
  const __m128 &nearZero = _mm_cmpeq_ps(_mm_setzero_ps(), w);
  invW = _mm_rcp_ps(_mm_or_ps(
      _mm_and_ps(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_load_ps(DAT_142c5b760)),
      _mm_andnot_ps(nearZero, w)));
  const __m128 farZero = _mm_cmpeq_ps(_mm_setzero_ps(), farW);
  invFarW = _mm_rcp_ps(select(farZero, _mm_load_ps(DAT_142c5b760), farW));
}

static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
  return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}

static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
  return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}

// src: TWIN Umbra::Transformer::transformBox
void Transformer::transformBox(Vector4i &rect, __m128 boxMin, __m128 boxMax,
                               bool clipNear, const Vector4i &scissor,
                               float &area) const {
  const __m128 extent = _mm_sub_ps(boxMax, boxMin);
  const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0),
                               _mm_load_ps(clipColumns[0]));
  const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55),
                               _mm_load_ps(clipColumns[1]));
  const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa),
                               _mm_load_ps(clipColumns[2]));
  __m128 origin = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa),
                                        _mm_load_ps(clipColumns[2])),
                             _mm_load_ps(clipColumns[3]));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55),
                                         _mm_load_ps(clipColumns[1])));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0),
                                         _mm_load_ps(clipColumns[0])));

  const __m128 right = _mm_add_ps(dx, origin);
  const __m128 diagonal = _mm_add_ps(right, dy);
  const __m128 top = _mm_add_ps(origin, dy);
  const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
  const __m128 lowB = _mm_unpacklo_ps(right, top);
  const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
  const __m128 highB = _mm_unpackhi_ps(right, top);
  const __m128 x = _mm_unpacklo_ps(lowA, lowB);
  const __m128 y = _mm_unpackhi_ps(lowA, lowB);
  const __m128 w = _mm_unpackhi_ps(highA, highB);
  const __m128 farX = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0), x);
  const __m128 farY = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0x55), y);
  const __m128 farW = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0xff), w);

  __m128 invW, invFarW;
  inverseWeights(w, farW, invW, invFarW);
  const __m128 px = _mm_mul_ps(invW, x);
  const __m128 py = _mm_mul_ps(invW, y);
  const __m128 fx = _mm_mul_ps(invFarW, farX);
  const __m128 fy = _mm_mul_ps(invFarW, farY);

  __m128 lower, upper;
  if (clipNear &&
      _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
    const __m128 &nxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), x);
    const __m128 nxBelow = _mm_cmplt_ps(x, w);
    const __m128 &nyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), y);
    const __m128 nyBelow = _mm_cmplt_ps(y, w);
    const __m128 &fxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
        farX);
    const __m128 fxBelow = _mm_cmplt_ps(farX, farW);
    const __m128 &fyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
        farY);
    const __m128 fyBelow = _mm_cmplt_ps(farY, farW);
    const __m128 nxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), x),
        nxBelow);
    const __m128 nyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w), y),
        nyBelow);
    const __m128 fxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
            farX),
        fxBelow);
    const __m128 fyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW),
            farY),
        fyBelow);
    const __m128 nxLo =
        select(nxAbove, select(nxInside, px, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    const __m128 nyLo =
        select(nyAbove, select(nyInside, py, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    const __m128 fxLo =
        select(fxAbove, select(fxInside, fx, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    const __m128 fyLo =
        select(fyAbove, select(fyInside, fy, _mm_load_ps(DAT_142c5b760)),
               _mm_set1_ps(-1.0f));
    lower = minimumXY(_mm_min_ps(nxLo, fxLo), _mm_min_ps(nyLo, fyLo));
    const __m128 nxHi =
        select(nxBelow, select(nxInside, px, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    const __m128 nyHi =
        select(nyBelow, select(nyInside, py, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    const __m128 fxHi =
        select(fxBelow, select(fxInside, fx, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    const __m128 fyHi =
        select(fyBelow, select(fyInside, fy, _mm_set1_ps(-1.0f)),
               _mm_load_ps(DAT_142c5b760));
    upper = maximumXY(_mm_max_ps(nxHi, fxHi), _mm_max_ps(nyHi, fyHi));
  } else {
    lower = minimumXY(_mm_min_ps(px, fx), _mm_min_ps(py, fy));
    upper = maximumXY(_mm_max_ps(px, fx), _mm_max_ps(py, fy));
  }

  lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
  upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
  const __m128 limits = _mm_movelh_ps(lower, upper);
  const __m128 normalized = _mm_max_ps(
      _mm_min_ps(limits, _mm_load_ps(DAT_142c5b760)), _mm_set1_ps(-1.0f));
  const __m128 size =
      _mm_sub_ps(_mm_movehl_ps(normalized, normalized), normalized);
  _mm_store_ss(&area, _mm_mul_ps(_mm_shuffle_ps(size, size, 0x55), size));
  area *= 0.25f;

  const __m128i &bounds = _mm_load_si128(&scissor.lanes);
  const __m128i screen = _mm_cvttps_epi32(
      _mm_add_ps(_mm_mul_ps(_mm_load_ps(DAT_142d51e80), limits),
                 _mm_load_ps(DAT_14309b9d0)));
  const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
  const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
  const __m128i smaller =
      _mm_or_si128(_mm_and_si128(greater, _mm_load_si128(&scissor.lanes)),
                   _mm_andnot_si128(greater, screen));
  const __m128i larger =
      _mm_or_si128(_mm_and_si128(greater, screen),
                   _mm_andnot_si128(greater, _mm_load_si128(&scissor.lanes)));
  _mm_store_si128(&rect.lanes, _mm_castps_si128(_mm_or_ps(
                                   _mm_andnot_ps(_mm_castsi128_ps(leftTop),
                                                 _mm_castsi128_ps(smaller)),
                                   _mm_and_ps(_mm_castsi128_ps(DAT_142ea1ca0),
                                              _mm_castsi128_ps(larger)))));
}
} // namespace Umbra
}   // namespace f4m_1428b9130

// @f4 0x1428b9560
namespace f4m_1428b9560 {
struct Vec3f {
    float x, y, z;
};

struct Mat4f {
    float m[4][4];
};

// Transforms a point by a 4x4 matrix and divides by the resulting w.
Vec3f* FUN_1428b9560(const Mat4f* mat, Vec3f* __restrict out, const Vec3f* in)
{
    float y = in->y;
    float z = in->z;
    float x = in->x;
    double invW = 1.0 / (x * mat->m[3][0] + y * mat->m[3][1] + z * mat->m[3][2] + mat->m[3][3]);
    out->x = static_cast<float>((x * mat->m[0][0] + y * mat->m[0][1] + z * mat->m[0][2] + mat->m[0][3]) * invW);
    out->y = static_cast<float>((x * mat->m[1][0] + y * mat->m[1][1] + z * mat->m[1][2] + mat->m[1][3]) * invW);
    out->z = static_cast<float>((x * mat->m[2][0] + y * mat->m[2][1] + z * mat->m[2][2] + mat->m[2][3]) * invW);
    return out;
}
}   // namespace f4m_1428b9560

// @f4 0x1428b9650
namespace f4m_1428b9650 {
// Reference: saved FNV SpeedTree leafgeometry_ob1_variant.cpp affine transform. Target matrix has three contiguous four-float rows and returns the point by value.
struct Vector {float x,y,z;Vector(){}};
struct Transform {float m00,m01,m02,t0,m10,m11,m12,t1,m20,m21,m22,t2;Vector FUN_1428b9650(const Vector&)const;};
Vector Transform::FUN_1428b9650(const Vector& input)const{float y=input.y,z=input.z,x=input.x;Vector result;result.x=y*m01+m00*x+m02*z+t0;result.y=x*m10+y*m11+m12*z+t1;result.z=m20*x+m21*y+z*m22+t2;return result;}
}   // namespace f4m_1428b9650

// @f4 0x1428b9750
namespace f4m_1428b9750 {
struct PointerList_1428b9750 {
    uint64_t unk00;      
    uint64_t unk08;      
    void** items;        
    uint32_t unk18;      
    uint32_t unk1c;      
    uint32_t size;       
};

bool FUN_1428b9750(PointerList_1428b9750* list, void* value, int unused, int* outIndex)
{
    uint32_t count = list->size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (list->items[i] == value)
            index = i;
    }
    *outIndex = index;
    return index != ~0u;
}
}   // namespace f4m_1428b9750

// @f4 0x1428b97b0
namespace f4m_1428b97b0 {
class Track;
float FUN_14285c300(Track* track, void* time);

extern float DAT_14309ba20;

struct TrackSet {
    uint32_t count;
    uint32_t unk04;
    uint64_t unk08;
    Track** tracks;
    uint64_t unk18;
    uint32_t limit;
};

// True when the last two present tracks decrease at time (or when fewer than two are present).
bool FUN_1428b97b0(TrackSet* set, void* time) {
    uint32_t count = set->limit < set->count ? set->limit : set->count;
    float previous = DAT_14309ba20;
    bool decreasing = true;
    for (uint32_t i = 0; i < count; ++i) {
        Track* track = set->tracks[i];
        if (track) {
            float value = FUN_14285c300(track, time);
            decreasing = previous > value;
            previous = value;
        }
    }
    return decreasing;
}
}   // namespace f4m_1428b97b0

// @f4 0x1428b9840
namespace f4m_1428b9840 {
struct Arr {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    __forceinline void** first() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data);
    }
    __forceinline void** last() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data) + base.size;
    }
};

struct Target {
    int32_t cursor;
    int32_t unk04;
    int64_t unk08;
    Arr arr;
};

void FUN_14285b910(void* item, void* arg);

void FUN_1428b9840(Target* self, void* arg)
{
    if (!arg)
        return;

    void** items = self->arr.first();
    void** end = self->arr.last();

    for (void** it = items; it != end; ++it) {
        FUN_14285b910(*it, arg);
        self->cursor = -1;
    }

    if (self->arr.heap.data)
        self->arr.base.size = 0;
}
}   // namespace f4m_1428b9840

// @f4 0x1428b98e0
namespace f4m_1428b98e0 {
extern "C" float FUN_14285be50(void* a, void* b, void* c);

struct Cls_1428b98e0 {
    uint8_t unk00[0x10];
    void** data;
    uint8_t unk18[8];
    uint32_t count;
};

extern "C" float FUN_1428b98e0(Cls_1428b98e0* self, void* b, void* c, uint32_t start)
{
    float sum = 0.0f;
    for (uint32_t i = start; i < self->count; ++i) {
        void** data = self->data;
        sum += FUN_14285be50(data[i], b, c);
    }
    return sum;
}
}   // namespace f4m_1428b98e0

// @f4 0x1428b9960
namespace f4m_1428b9960 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

class BSLight;
class NiBound;

extern void FUN_14285f340(void *self, unsigned int aiIndex, unsigned int aiHowMany) throw();
extern bool FUN_141b10e10(BSTArrayBase *self, void *arFunctor, void *apBuffer, unsigned int auiAllocSize,
                          unsigned int auiIndex, unsigned int auiElemSize) throw();

extern unsigned int DAT_146721bb0;

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) throw() { return static_cast<T *>(data)[index]; }
  unsigned Find(const T &value) throw() {
    unsigned idx = unsigned(-1);
    for (unsigned i = 0; i < size && idx == unsigned(-1); ++i)
      if (static_cast<T *>(data)[i] == value)
        idx = i;
    return idx;
  }
  void Remove(unsigned index, unsigned count) throw() { FUN_14285f340(this, index, count); }
  void Insert(unsigned index, const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (FUN_141b10e10(this, &functor, data, uiCapacity, index, sizeof(T)))
      new (static_cast<T *>(data) + index) T(value);
  }
  unsigned Add(const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
    return index;
  }
};

class BSShaderPropertyLightData {
public:
  unsigned int uiLightListFence;
  unsigned int uiShadowAccumFlags;
  unsigned int uiLightListChanged;
  BSTArray<BSLight *> lLightList;

  void AttachLight(BSLight *apSSLight, NiBound *apObjBound);
};

// src: PC_PDB_2019 0x1428b9960
void BSShaderPropertyLightData::AttachLight(BSLight *apSSLight, NiBound *apObjBound) {
  MemoryContextScope context(0x1c);
  if (uiLightListFence != unsigned(-1)) {
    unsigned idx = lLightList.Find(apSSLight);
    if (idx != unsigned(-1)) {
      BSLight *pLight = lLightList[idx];
      lLightList.Remove(idx, 1);
      lLightList.Insert(uiLightListFence, pLight);
    } else {
      lLightList.Insert(uiLightListFence, apSSLight);
      uiLightListChanged = DAT_146721bb0;
    }
    ++uiLightListFence;
  } else if (lLightList.Find(apSSLight) == unsigned(-1)) {
    lLightList.Add(apSSLight);
    uiLightListChanged = DAT_146721bb0;
  }
}
}   // namespace f4m_1428b9960

// @f4 0x1428b9b50
namespace f4m_1428b9b50 {
extern int DAT_146721bb0;

class Item;

// A BSTArray<Item*> that can remove an element by value.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1428b9f00(Item* const& item);
};

struct Stand {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    ItemArray items;

    void FUN_1428b9b50(Item* item);
};

// When the id is unset, drops the item from the array and resets the field at +0x08.
void Stand::FUN_1428b9b50(Item* item)
{
    if (unk00 == -1) {
        items.FUN_1428b9f00(item);
        unk08 = DAT_146721bb0;
    }
}
}   // namespace f4m_1428b9b50

// @f4 0x1428b9b90
namespace f4m_1428b9b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int unk20;
};

int FUN_1428b9b90(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1428b9b90

// @f4 0x1428b9ba0
namespace f4m_1428b9ba0 {
struct Owner_1428b9ba0 {
    char pad00[0x108];
    uint8_t flags;  // 108
};
struct Entry_1428b9ba0 {
    char pad00[0x18];
    uint32_t kind;          // 18
    char pad1c[0x9c];
    Owner_1428b9ba0* owner; // B8
};
struct List_1428b9ba0 {
    char pad00[0x10];
    Entry_1428b9ba0** entries;  // 10
    char pad18[8];
    uint32_t count;             // 20
};

// The number of entries that are set, not of kind 0xff, and whose owner lacks flag bit 0.
uint32_t FUN_1428b9ba0(List_1428b9ba0* list)
{
    uint32_t count = list->count;
    uint32_t result = 0;
    if (count) {
        Entry_1428b9ba0** entry = list->entries;
        size_t n = count;
        do {
            Entry_1428b9ba0* e = *entry;
            if (e && e->kind != 0xFF && !(e->owner->flags & 1)) {
                ++result;
            }
            ++entry;
        } while (--n);
    }
    return result;
}
}   // namespace f4m_1428b9ba0

// @f4 0x1428b9bf0
namespace f4m_1428b9bf0 {
int FUN_1428b9bf0()
{
    return 0;
}
}   // namespace f4m_1428b9bf0

// @f4 0x1428b9c00
namespace f4m_1428b9c00 {
struct Obj {
    int m_value;
};

void FUN_1428b9c00(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1428b9c00

// @f4 0x1428b9c10
namespace f4m_1428b9c10 {
// src: reasoned name unknown; kept as the placeholder.
// Runs and removes the queued items from the back down to the cursor, then clears the cursor.

extern uint32_t DAT_146721bb0;   // the current time

struct Item1428b9c10;
void FUN_14285b910(Item1428b9c10* item, void* context);

// A BSTArray of item pointers.
struct ItemArray1428b9c10
{
    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
        {
            if (allocator.data)
                base.size = 0;
        }
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(Item1428b9c10*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Queue1428b9c10
{
    uint32_t cursor;
    uint32_t unk04;
    uint32_t time;
    uint32_t unk0c;
    ItemArray1428b9c10 items;

    void FUN_1428b9c10(void* context);
};

void Queue1428b9c10::FUN_1428b9c10(void* context)
{
    if (cursor != 0xffffffff)
        time = DAT_146721bb0;
    uint32_t i = items.base.size - 1;
    if (items.base.size)
    {
        do
        {
            if (i < cursor || i == 0xffffffff)
                break;
            FUN_14285b910(((Item1428b9c10**)items.allocator.data)[i], context);
            items.RemoveAt(i);
            --i;
        } while (items.base.size > 0);
    }
    cursor = 0xffffffff;
}
}   // namespace f4m_1428b9c10

// @f4 0x1428b9cf0
namespace f4m_1428b9cf0 {
struct NiLight
{
	uint8_t unk000[0x108];
	uint8_t ucFlags;  // 108
};

class BSLight
{
public:
	uint8_t unk00[0xB8];
	NiLight* pLight;  // B8
};

class ShadowSceneNode
{
public:
	uint8_t unk000[0x1F8];
	BSLight* pSunLight;        // 1F8
	uint64_t unk200;           // 200
	BSLight* pShadowDirLight;  // 208
};

class BSShaderPropertyLightData
{
public:
	unsigned CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir);

	uint8_t unk00[0x10];
	BSLight** pLights;     // 10
	uint64_t unk18;        // 18
	unsigned uiNumLights;  // 20
};

// src: PC_PDB_2019 0x1428b9cf0
unsigned BSShaderPropertyLightData::CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir)
{
	apLights[0] = !abShadowDir ? apSSN->pSunLight : apSSN->pShadowDirLight;
	unsigned uiCount = 1;
	for (unsigned i = 0; i < uiNumLights && uiCount < auiLightArraySize; ++i) {
		BSLight* pLight = pLights[i];
		if (!pLight || !(pLight->pLight->ucFlags & 1))
			apLights[uiCount++] = pLight;
	}
	return uiCount;
}
}   // namespace f4m_1428b9cf0

// @f4 0x1428b9d80
namespace f4m_1428b9d80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1428b9d80(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428b9d80

// @f4 0x1428b9e10
namespace f4m_1428b9e10 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428b9e10(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428b9e10

// @f4 0x1428b9e30
namespace f4m_1428b9e30 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428b9e30(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428b9e30

// @f4 0x1428b9e60
namespace f4m_1428b9e60 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1428b9e60(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1428b9e60

// @f4 0x1428b9f00
namespace f4m_1428b9f00 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1428b9f00(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1428b9f00

// @f4 0x1428b9fb0
namespace f4m_1428b9fb0 {
struct FUN_1428b9fb0_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts an 8-byte value at the given index of the heap-allocated array; returns whether room was made.
bool FUN_1428b9fb0(FUN_1428b9fb0_Array* array, uint32_t index, const uint64_t* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, 8);
    if (inserted) {
        uint64_t* slot = (uint64_t*)array->allocator.data + index;
        if (slot) {
            *slot = *value;
        }
    }
    return inserted;
}
}   // namespace f4m_1428b9fb0
