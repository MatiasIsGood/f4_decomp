// src/f4staging/f4blk_141510000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x14151f1c0
namespace f4m_14151f1c0 {
struct Object_14151f1c0
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray_14151f1c0
{
    Object_14151f1c0* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_14151f1c0(EntryArray_14151f1c0* array, void* lock, const Object_14151f1c0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x60);

    Object_14151f1c0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14151f1c0

// @f4 0x14151f250
namespace f4m_14151f250 {
class Object_141516280;

struct Object_14151f250
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray_14151f250
{
    Object_14151f250* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141516280 DAT_14382a4d0;

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_14151f250(EntryArray_14151f250* array, const Object_14151f250* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x60);

    Object_14151f250* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14151f250

// @f4 0x14151f470
namespace f4m_14151f470 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};

extern const char DAT_142dbd6c8[];
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  char *m_end;
  char *m_capacity;
  char *m_capacityMinus16;
  void timer(const char *name) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(entry + 1);
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
};

extern const __m128 DAT_142dc0030;
extern const __m128 DAT_142c67d70;

static __forceinline hkIntVector quantize(const hkVector4f &value) {
  const __m128 overflow = _mm_cmpge_ps(value.m_quad, DAT_142c67d70);
  hkIntVector result;
  result.m_quad =
      _mm_xor_si128(_mm_cvttps_epi32(value.m_quad), _mm_castps_si128(overflow));
  return result;
}

static __forceinline hkVector4f mapToIntSpace(const hkVector4f &point,
                                              hkVector4f offset,
                                              const hkVector4f &scale) {
  hkVector4f converted;
  converted.setAdd(point, offset);
  converted.mul(scale);
  return converted;
}
struct hkIntSpaceUtil {
  hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale;

  __forceinline void convertAabb(const hkAabb &aabb, hkAabb16 &out) const {
    hkVector4f scaledMin =
        mapToIntSpace(aabb.m_min, m_bitOffsetLow, m_bitScale);
    hkVector4f scaledMax =
        mapToIntSpace(aabb.m_max, m_bitOffsetHigh, m_bitScale);
    hkVector4f floor, ceiling;
    floor.setZero();
    ceiling.m_quad = DAT_142dc0030;
    scaledMin.setMax(floor, scaledMin);
    scaledMax.setMax(floor, scaledMax);
    scaledMin.setMin(ceiling, scaledMin);
    scaledMax.setMin(ceiling, scaledMax);
    hkIntVector minInt = quantize(scaledMin);
    hkIntVector maxInt = quantize(scaledMax);
    hkIntVector packed;
    packed.setConvertU32ToU16(minInt, maxInt);
    _mm_store_si128(reinterpret_cast<__m128i *>(&out), packed.m_quad);
  }
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
class hknpCollisionFilter;
class hknpBody;
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;
};
struct hknpCollisionQuery {
  const hknpCollisionFilter *m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpAabbQuery : hknpCollisionQuery {
  hkAabb m_aabb;
};
class hknpWorld;
class hknpSimulationContext;
class hknpSimulationThreadContext;
struct hknpBodyIdPair;
struct hkTaskGraph {
  struct TaskIdDiscriminant;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class hknpBroadPhase {
public:
  struct AabbQuery {
    __declspec(align(16)) hkAabb16 m_aabb16;
    const hknpCollisionFilter *m_collisionFilter;
    hknpQueryFilterData m_filterData;
    const hknpBody *m_bodies;
  };
  enum UpdateMode {};
  virtual ~hknpBroadPhase();
  virtual void addBodies(const hknpBodyId *, int, hknpBody *);
  virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
  virtual void markBodiesDirty(hknpBodyId *, int);
  virtual void update(hknpBody *, UpdateMode);
  virtual void optimize(hknpBody *);
  virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>
  buildTaskGraph(hknpWorld *, hknpSimulationContext *,
                 hkBlockStream<hknpBodyIdPair> *, hkTaskGraph *);
  virtual void getExtents(hkAabb16 &) const;
  virtual void findAllPairs(const hknpSimulationThreadContext &,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void findNewPairs(const hknpSimulationThreadContext &, hknpBody *,
                            const hkAabb16 *,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void queryAabb(const AabbQuery &query,
                         hkArray<hknpBodyId> &hits) const;
};
class hknpWorld : public hkReferencedObject {
public:
  char bodyManagerLinks[0x10];
  hkArray<hknpBody> m_bodies;
  char managerState[0x178 - 0x30];
  hknpBroadPhase *m_broadPhase;
  hkIntSpaceUtil m_intSpaceUtil;
  char queryAndSimulationState[0x690 - 0x180 - sizeof(hkIntSpaceUtil)];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  void queryAabb(const hknpAabbQuery &query,
                 hkArray<hknpBodyId> &hitsOut) const;
};

// src: PC_PDB_2019 0x14151f470
void hknpWorld::queryAabb(const hknpAabbQuery &query,
                          hkArray<hknpBodyId> &hitsOut) const {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer(DAT_142dbd6c8);
  m_threadSafetyCheck.acquireReadAccess();
  hknpBroadPhase::AabbQuery broadPhaseQuery;
  broadPhaseQuery.m_collisionFilter = query.m_filter;
  broadPhaseQuery.m_filterData.m_materialId = query.m_filterData.m_materialId;
  broadPhaseQuery.m_filterData.m_collisionFilterInfo =
      query.m_filterData.m_collisionFilterInfo;
  broadPhaseQuery.m_filterData.m_userData = query.m_filterData.m_userData;
  m_intSpaceUtil.convertAabb(query.m_aabb, broadPhaseQuery.m_aabb16);
  broadPhaseQuery.m_bodies = m_bodies.begin();
  m_broadPhase->queryAabb(broadPhaseQuery, hitsOut);
  m_threadSafetyCheck.releaseReadAccess();
  stream.timer(DAT_142c630d0);
}
}   // namespace f4m_14151f470

// @f4 0x14151fd40
namespace f4m_14151fd40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x150];
    Object4* m178; // +0x178
    unsigned char m180; // +0x180
    uint8_t pad181[0x50f];
    unsigned char m690; // +0x690
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void* vf13(void*, void*, void*, Object3*, void*, void*, void*);
};


extern int DAT_145b02f18;
void* FUN_1414b2500(void*);
void* FUN_1414b2640(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_14151fd40(Object3* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtWorldCastShape";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    FUN_1414b2500(&apArg1->m690);
    apArg1->m178->vf13(apArg2, apArg3, apArg1->m20, apArg1, &apArg1->m180, apArg4, apArg5);
    FUN_1414b2640(&apArg1->m690);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value6 = result->m8;
        result->m8->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value6->m10;
    }
}
}   // namespace f4m_14151fd40

// @f4 0x14151fe40
namespace f4m_14151fe40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x150];
    Object4* m178; // +0x178
    unsigned char m180; // +0x180
    uint8_t pad181[0x50f];
    unsigned char m690; // +0x690
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(void*, void*, void*, void*, void*);
};


extern int DAT_145b02f18;
void* FUN_1414b2500(void*);
void* FUN_1414b2640(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_14151fe40(Object3* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtWorldPointQuery";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    FUN_1414b2500(&apArg1->m690);
    apArg1->m178->vf14(apArg2, apArg1->m20, apArg1, &apArg1->m180, apArg3);
    FUN_1414b2640(&apArg1->m690);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value6 = result->m8;
        result->m8->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value6->m10;
    }
}
}   // namespace f4m_14151fe40

// @f4 0x14151ff30
namespace f4m_14151ff30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x150];
    Object4* m178; // +0x178
    unsigned char m180; // +0x180
    uint8_t pad181[0x50f];
    unsigned char m690; // +0x690
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*, void*, void*, Object3*, void*, void*);
};


extern int DAT_145b02f18;
void* FUN_1414b2500(void*);
void* FUN_1414b2640(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_14151ff30(Object3* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtWorldGetClosestPoints";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    FUN_1414b2500(&apArg1->m690);
    apArg1->m178->vf15(apArg2, apArg3, apArg1->m20, apArg1, &apArg1->m180, apArg4);
    FUN_1414b2640(&apArg1->m690);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value6 = result->m8;
        result->m8->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value6->m10;
    }
}
}   // namespace f4m_14151ff30
