// src/f4staging/f4blk_141570000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141573090
namespace f4m_141573090 {
// FUN_141573090: calls virtual function 5 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141573090 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_141573090 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141573090* inner;  // 48

    void FUN_141573090();
};

void Object_141573090::FUN_141573090()
{
    inner->Unk05();
}
}   // namespace f4m_141573090

// @f4 0x1415730a0
namespace f4m_1415730a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1415730a0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730a0

// @f4 0x1415730b0
namespace f4m_1415730b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1415730b0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1415730b0

// @f4 0x1415730c0
namespace f4m_1415730c0 {
// src: reasoned; a stub that reports no value.
int FUN_1415730c0()
{
    return 0;
}
}   // namespace f4m_1415730c0

// @f4 0x1415730d0
namespace f4m_1415730d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1415730d0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730d0

// @f4 0x1415730e0
namespace f4m_1415730e0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1415730e0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730e0

// @f4 0x1415730f0
namespace f4m_1415730f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1415730f0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730f0

// @f4 0x141573100
namespace f4m_141573100 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141573100(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573100

// @f4 0x141573110
namespace f4m_141573110 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141573110(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573110

// @f4 0x141573120
namespace f4m_141573120 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141573120(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573120

// @f4 0x141573130
namespace f4m_141573130 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141573130(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573130

// @f4 0x141573140
namespace f4m_141573140 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141573140(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573140

// @f4 0x141573150
namespace f4m_141573150 {
// FUN_141573150: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_141573150 {
    uint64_t unk00;  // 00
};

struct Inner_141573150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_141573150 part;  // 10
};

struct Object_141573150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_141573150* inner;  // C0

    Part_141573150* FUN_141573150();
};

Part_141573150* Object_141573150::FUN_141573150()
{
    return &inner->part;
}
}   // namespace f4m_141573150

// @f4 0x141573160
namespace f4m_141573160 {
// FUN_141573160: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_141573160 {
    uint64_t unk00;  // 00
};

struct Inner_141573160 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_141573160 part;  // 10
};

struct Object_141573160 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_141573160* inner;  // C0

    Part_141573160* FUN_141573160();
};

Part_141573160* Object_141573160::FUN_141573160()
{
    return &inner->part;
}
}   // namespace f4m_141573160

// @f4 0x141573170
namespace f4m_141573170 {
// FUN_141573170: calls virtual function 4 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141573170 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_141573170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141573170* inner;  // 48

    void FUN_141573170();
};

void Object_141573170::FUN_141573170()
{
    inner->Unk04();
}
}   // namespace f4m_141573170

// @f4 0x141573180
namespace f4m_141573180 {
// src: reasoned; an axis-aligned box as two SSE vectors (min, max)
struct Box_141573180 {
    __m128 minimum;  // 00
    __m128 maximum;  // 10
};

// src: reasoned; grows the box to include the other box. Name unknown.
void FUN_141573180(Box_141573180* box, const Box_141573180* other)
{
    __m128 lo = box->minimum;
    __m128 hi = box->maximum;
    box->minimum = _mm_min_ps(lo, other->minimum);
    box->maximum = _mm_max_ps(hi, other->maximum);
}
}   // namespace f4m_141573180

// @f4 0x1415731a0
namespace f4m_1415731a0 {
struct SlotStore
{
    long long unk00;
    long long unk08;
    void*     payload;
    int       flags;
};

void FUN_1415731a0(SlotStore* self, void* payload, int flags)
{
    self->payload = payload;
    self->flags = flags;
}
}   // namespace f4m_1415731a0

// @f4 0x1415731b0
namespace f4m_1415731b0 {
uint32_t FUN_1415731b0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg3));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg4));
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value3);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg5 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    return value7;
}
}   // namespace f4m_1415731b0

// @f4 0x1415731e0
namespace f4m_1415731e0 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void FUN_1415731e0(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::FUN_1415731e0(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_1415731e0

// @f4 0x141573220
namespace f4m_141573220 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void FUN_141573220(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::FUN_141573220(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_141573220

// @f4 0x141573260
namespace f4m_141573260 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void FUN_141573260(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::FUN_141573260(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_141573260

// @f4 0x1415732a0
namespace f4m_1415732a0 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void FUN_1415732a0(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::FUN_1415732a0(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_1415732a0

// @f4 0x1415732e0
namespace f4m_1415732e0 {
struct Object_1415732e0
{
    void FUN_1415732e0(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_1415732e0::FUN_1415732e0(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_1415732e0

// @f4 0x1415732f0
namespace f4m_1415732f0 {
struct Object_1415732f0
{
    void FUN_1415732f0(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_1415732f0::FUN_1415732f0(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_1415732f0

// @f4 0x141573300
namespace f4m_141573300 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
};

class hknpBody;
class hknpShape;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpClosestPointsQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
class hknpStaticCompoundShape;

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpStaticCompoundShapeInternals;

template <class INTERNALS>
struct hknpCompoundShapeInternals {
    template <int FILTER>
    struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpStaticCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpStaticCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector);
    };
};

// src: PC_PDB_2019 0x141573300
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1>::initialize(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpStaticCompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    Accessor<1>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShapeInfo = &targetShapeInfo;
    m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_queryToTarget = queryToTarget;
    m_queryAndTargetSwapped = queryAndTargetSwapped;
    m_collector = collector;
}
}   // namespace f4m_141573300

// @f4 0x141573400
namespace f4m_141573400 {
void FUN_141573400(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace f4m_141573400

// @f4 0x141573440
namespace f4m_141573440 {
void FUN_141573440(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace f4m_141573440

// @f4 0x141573480
namespace f4m_141573480 {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void FUN_141573480(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace f4m_141573480

// @f4 0x1415734e0
namespace f4m_1415734e0 {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void FUN_1415734e0(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace f4m_1415734e0

// @f4 0x141573540
namespace f4m_141573540 {
struct FUN_141573540_Out
{
    __m128   first;  // 0x00
    __m128   second; // 0x10
    uint32_t count;  // 0x20
    uint8_t  unk24[0xc];
    void*    owner;  // 0x30
};

// Reasoned: fills the output with the two vectors (0x10, 0x20) and the owner (0x00).
struct FUN_141573540_Object
{
    void FUN_141573540(FUN_141573540_Out* out) const;

    void*   owner;  // 0x00
    uint8_t unk08[8];
    __m128  first;  // 0x10
    __m128  second; // 0x20
};

void FUN_141573540_Object::FUN_141573540(FUN_141573540_Out* out) const
{
    out->first = first;
    out->second = second;
    void* o = owner;
    out->count = 0;
    out->owner = o;
}
}   // namespace f4m_141573540

// @f4 0x141573560
namespace f4m_141573560 {
// src: reasoned; a 64-byte entry with a key at +0x30
struct Entry_141573560 {
    char unk00[0x30];
    void* key;          // 30
    char unk38[8];
};

struct Table_141573560 {
    Entry_141573560* entries;  // 00
};

// src: reasoned; true when entry i holds the key. Name unknown.
int FUN_141573560(const Table_141573560* table, unsigned long long i, void* key)
{
    return table->entries[i].key == key;
}
}   // namespace f4m_141573560

// @f4 0x1415737e0
namespace f4m_1415737e0 {
// Source: disassembly of 0x1415737e0 + library pdb_class (Tree<DynamicStoragePtr>, DynamicStoragePtr, DefaultDynamicStorage, DynamicStorage<0,AnisotropicMetric,CodecRawUlong>, CodecRaw<unsigned __int64>, CodecRawUlong, AnisotropicMetric) + shared hkPlanarPrelude.h (hkAabb, hkVector4, hkArray)

namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }

		__forceinline const hkAabb& getAabb() const { return m_aabb; }
		__forceinline void include(const hkAabb& a) { m_aabb.includeAabb(a); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUlong : public CodecRaw<unsigned __int64>
	{
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int count);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			Index i = m_firstFree;
			m_firstFree = m_nodes[(int)i].getNext();
			return i;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x1415737e0
	template <>
	void Tree<DynamicStoragePtr>::internalInsert(unsigned __int64 leafIndex, unsigned __int64 insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Index newIndex = allocateNode();
			Node* sibling = &getNode(insertionPoint);
			Node& newParent = getNode(newIndex);
			if (sibling->isInternal())
			{
				hkVector4 leafCenter; leafAabb.getCenter2(leafCenter);
				hkVector4 leafExtents; leafAabb.getExtents(leafExtents);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					hkAabb a0 = children[0]->m_aabb;
					hkAabb a1 = children[1]->m_aabb;
					hkVector4 c0; a0.getCenter2(c0);
					hkVector4 e0; a0.getExtents(e0);
					hkVector4 c1; a1.getCenter2(c1);
					hkVector4 e1; a1.getExtents(e1);
					c0.setSub(c0, leafCenter);
					e0.setAdd(e0, leafExtents);
					c1.setSub(c1, leafCenter);
					e1.setAdd(e1, leafExtents);
					hkSimdReal metric[2];
					metric[0] = c0.dot<3>(c0) * e0.horizontalAdd<3>();
					metric[1] = c1.dot<3>(c1) * e1.horizontalAdd<3>();
					sibling = children[metric[0] > metric[1] ? 1 : 0];
				} while (sibling->isInternal());
			}
			Index newParentIndex = getIndex(newParent);
			Index parent = sibling->m_parent;
			if (parent)
			{
				getNode(parent).m_children[getNode(parent).m_children[1] == getIndex(*sibling)] = newParentIndex;
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent.m_parent = sibling->m_parent;
			newParent.m_children[0] = getIndex(*sibling);
			newParent.m_children[1] = leafIndex;
			sibling->m_parent = newParentIndex;
			getNode(leafIndex).m_parent = newParentIndex;
			const hkAabb aabb = sibling->m_aabb;
			newParent.m_aabb.setUnion(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).m_parent = 0;
		}
	}
}
}   // namespace f4m_1415737e0

// @f4 0x141573a30
namespace f4m_141573a30 {
// src: PC_PDB_2019 0x141573a30

unsigned int FUN_141573a30(void const* pThis, int aInstanceId)
{
    char const* pBytes = (char const*)pThis;
    void* pShape = *(void**)(pBytes + 8);
    unsigned int const* pMask = *(unsigned int const**)(pBytes + 0x20);
    char* pData = *(char**)((char*)pShape + 0x60);

    __int64 const iOffset = (__int64)(short)aInstanceId * 0x80;
    int iValue = *(int*)(pData + iOffset + 0x3c);
    iValue &= 0xC0FFFFFF;

    __int64 const iWord = (__int64)(iValue / 32);
    int const iBit = iValue % 32;
    return (pMask[iWord] >> iBit) & 1;
}
}   // namespace f4m_141573a30

// @f4 0x141573a80
namespace f4m_141573a80 {
// src: PC_PDB_2019 0x141573a80  unsigned int hkcdDynamicTree::CodecRaw<unsigned __int64>::isInternal() const
struct FUN_141573a80
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int FUN_141573a80::get() const
{
    return value;
}
}   // namespace f4m_141573a80

// @f4 0x141573a90
namespace f4m_141573a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};


int FUN_141573a90(Object* apArg1)
{
    return apArg1->m3 & 0x80;
}
}   // namespace f4m_141573a90

// @f4 0x141573aa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141573aa0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

template<class T>
struct hkFreeListArrayElement
{
    T m_value;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkUint8 m_pad[0x80 - sizeof(hkTransformf)];
};

struct hknpCompoundShape
{
    hkUint8 m_pad00[0x12];
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_pad13[0x60 - 0x13];
    struct Instances
    {
        hkArray<hkFreeListArrayElement<hknpShapeInstance> > m_elements;
    } m_instances;

    hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpShapeKeyMask
{
public:
    virtual ~hknpShapeKeyMask() {}
    virtual void vfn_1() {}
    virtual void vfn_2() {}
    virtual void vfn_3() {}
    virtual bool isShapeKeyEnabled(unsigned int key) const = 0;
};

class hknpCompoundShapeInternalsKeyMask : public hknpShapeKeyMask
{
public:
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_instanceMasks;
    hkArray<hkUint32> m_filter;

    virtual bool isShapeKeyEnabled(unsigned int key) const;
};

// src: PDB 1.10.155
bool hknpCompoundShapeInternalsKeyMask::isShapeKeyEnabled(unsigned int key) const
{
    const hknpCompoundShape* shape = m_shape;
    int id = (short)(key >> (32 - shape->getNumShapeKeyBits()));
    hknpShapeKeyMask* instanceMask = m_instanceMasks[id];
    if (instanceMask)
    {
        unsigned int subKey = key << shape->getNumShapeKeyBits();
        return instanceMask->isShapeKeyEnabled(subKey);
    }
    int leaf = shape->m_instances.m_elements[id].m_value.m_transform.getTranslation().getInt24W();
    return ((m_filter[leaf / 32] >> (leaf % 32)) & 1) ? true : false;
}
}   // namespace f4m_141573aa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141573c70
namespace f4m_141573c70 {
class hkMemoryAllocator
{
public:
    virtual void allocatorFn0();
    virtual void allocatorFn1();
    virtual void allocatorFn2();
    virtual void allocatorFn3();
    virtual void deallocate(void* ptr, int numBytes);
};

extern char DAT_14382a4d0[8];

template <class Element, class Allocator>
class hkArray
{
public:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            ((hkMemoryAllocator*)(void*)DAT_14382a4d0)->deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(Element));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr
    {
    };

    template <class Storage>
    class Tree
    {
    public:
        struct SAHTask
        {
            hkArray<void*, DynamicStoragePtr> m_children;
            char m_padding[16];
        };
    };
}

namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x141573c70
template <>
void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::popBack(int numToRemove)
{
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask SAHTask;
    hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove);
    m_size -= numToRemove;
}
}   // namespace f4m_141573c70
