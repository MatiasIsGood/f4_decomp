// src/f4staging/f4blk_140220000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <utility>

// @f4 0x14022e010
namespace f4m_14022e010 {
// FUN_14022e010: sends a pair of messages to the sender's target through its virtual at +0x28 (kind 2): one built from
// the sender's own key and extra value with the given data, the other from the given key, data and extra value; the
// flag goes over inverted. True when there is no target or the target accepts. The sender, the target and the message
// parts are private stand-ins; fields that are only copied are named by their offsets.

struct MessageKey
{
    uint16_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
};

struct MessageData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t unknown18;
};

struct Message
{
    Message(const MessageKey& key, const MessageData& data, void* extra)
        : key00(key.unknown00), key04(key.unknown04), key08(key.unknown08),
          data00(data.unknown00), data08(data.unknown08), data10(data.unknown10), data18(data.unknown18), extra(extra)
    {
    }

    uint16_t key00;
    uint32_t key04;
    uint64_t key08;
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint32_t data18;
    void* extra;
};

class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(int kind, bool flag, Message* first, Message* second);
};

struct Sender
{
    bool FUN_14022e010(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag);

    Target* target;
    MessageKey key;
    uint8_t unknown018[0x8];
    void* extra;
};

bool Sender::FUN_14022e010(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag)
{
    if (target)
    {
        Message first(key, data, extra);
        Message second(otherKey, otherData, otherExtra);
        if (!target->unknown028(2, !flag, &first, &second))
            return false;
    }
    return true;
}
}   // namespace f4m_14022e010

// @f4 0x14022e0f0
namespace f4m_14022e0f0 {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class Type5_0;

struct Object
{
	Type5_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type5_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};



unsigned char FUN_14022e0f0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned char auiArg5)
{
	Localm78 kLocalm78;
	Type5_0* v0 = apThis->p0;
	if (v0)
	{
	kLocalm78.u38 = (unsigned short)apThis->u8;
	kLocalm78.u3c = apThis->uc;
	kLocalm78.u40 = apThis->u10;
	kLocalm78.u48 = apArg1->u0;
	kLocalm78.u50 = apArg1->u8;
	kLocalm78.u58 = apArg1->u10;
	kLocalm78.u60 = apArg1->u18;
	kLocalm78.u68 = apThis->u20;
	kLocalm78.u0 = (unsigned short)apArg3->u0;
	kLocalm78.u4 = apArg3->u4;
	kLocalm78.u8 = apArg3->u8;
	kLocalm78.u10 = apArg4->u0;
	kLocalm78.u18 = apArg4->u8;
	kLocalm78.u20 = apArg4->u10;
	kLocalm78.u28 = apArg4->u18;
	kLocalm78.u30 = auiArg2;
	unsigned char r0 = v0->V5(4, !(unsigned char)auiArg5, &kLocalm78.u38, &kLocalm78);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_14022e0f0

// @f4 0x14022e1e0
namespace f4m_14022e1e0 {
struct CollisionContext;
struct CollisionBody;
struct CollisionInput;
struct ShapeKeyPath;
struct ShapeTagCodec;
struct HitCollector;
struct ContactCollector;

void FUN_14157cfe0(const CollisionContext* context, const CollisionInput* input,
                  const CollisionBody* queryBody, const CollisionBody* targetBody,
                  const ShapeKeyPath* queryPath, const ShapeKeyPath* targetPath,
                  bool swapped, HitCollector* hits, ContactCollector* contacts);

void FUN_14022e1e0(const CollisionContext* context, const CollisionInput* input,
                  const CollisionBody* queryBody, const CollisionBody* targetBody,
                  const ShapeKeyPath* queryPath, const ShapeKeyPath* targetPath,
                  const ShapeTagCodec* tagCodec, bool swapped, HitCollector* hits,
                  ContactCollector* contacts)
{
    FUN_14157cfe0(context, input, queryBody, targetBody, queryPath, targetPath,
                  swapped, hits, contacts);
}
}   // namespace f4m_14022e1e0

// @f4 0x14022e230
namespace f4m_14022e230 {
void FUN_141522cc0(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void FUN_14022e230(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    FUN_141522cc0(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_14022e230

// @f4 0x14022e280
namespace f4m_14022e280 {
void* FUN_14165e570(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a7, void* a8, void* a9);

// Forwards to the full form, dropping the seventh argument.
void* FUN_14022e280(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused, bool a7, void* a8, void* a9)
{
    return FUN_14165e570(a1, a2, a3, a4, a5, a6, a7, a8, a9);
}
}   // namespace f4m_14022e280

// @f4 0x14022e2d0
namespace f4m_14022e2d0 {
void FUN_1414e6ac0(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void FUN_14022e2d0(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    FUN_1414e6ac0(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_14022e2d0

// @f4 0x14022e320
namespace f4m_14022e320 {
void FUN_141542e30(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void FUN_14022e320(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    FUN_141542e30(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace f4m_14022e320

// @f4 0x14022e370
namespace f4m_14022e370 {
void FUN_1414db1e0(uint64_t);

void FUN_14022e370(int64_t argument1,uint32_t argument2)



{

  uint64_t value1;

  

  if (0 < (int)argument2) {

    value1 = (uint64_t)argument2;

    do {

      if (argument1 != 0) {

        FUN_1414db1e0((uint64_t)(argument1));

      }

      argument1 = argument1 + 0x60;

      value1 = value1 - 1;

    } while (value1 != 0);

  }

  return;

}
}   // namespace f4m_14022e370

// @f4 0x14022e550
namespace f4m_14022e550 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_14022e550 {
    // Drops the reference.
    ~hkRefPtr_14022e550()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement_14022e550 {
    uint8_t unk00[0x50];
    hkRefPtr_14022e550 object;
    uint8_t unk58[0x28];
};

// src: reasoned name (destroys count elements, last first, as hkArrayUtil does)
void DestructHavokElements_14022e550(HavokReferenceElement_14022e550* elements, int count)
{
    for (int i = count - 1; i >= 0; --i)
        elements[i].~HavokReferenceElement_14022e550();
}
}   // namespace f4m_14022e550

// @f4 0x14022e910
namespace f4m_14022e910 {
struct hkVector4_14022e910
{
    __m128 m_quad;
};

struct hkTransform_14022e910
{
    hkVector4_14022e910 m_col0;
    hkVector4_14022e910 m_col1;
    hkVector4_14022e910 m_col2;
    hkVector4_14022e910 m_translation;
};

struct QueryFilterData_14022e910
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_14022e910 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_14022e910 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_14022e910 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_1401fa080(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_14022e910* queryFilterData, void* targetShape, hkTransform_14022e910* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_14022e910(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_14022e910* targetFilterData, void* queryInfo, const hkTransform_14022e910* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_14022e910 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_1401fa080(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_14022e910

// @f4 0x14022ea90
namespace f4m_14022ea90 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 DAT_143828670;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = DAT_143828670;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void FUN_1415807a0(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void FUN_14022ea90(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::FUN_14022ea90(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    FUN_1415807a0(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace f4m_14022ea90

// @f4 0x14022ec10
namespace f4m_14022ec10 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 DAT_143828670;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = DAT_143828670;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void FUN_141523020(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void FUN_14022ec10(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::FUN_14022ec10(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    FUN_141523020(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace f4m_14022ec10

// @f4 0x14022ed90
namespace f4m_14022ed90 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 DAT_143828670;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = DAT_143828670;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void FUN_141602d80(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void FUN_14022ed90(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::FUN_14022ed90(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    FUN_141602d80(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace f4m_14022ed90

// @f4 0x14022ef10
namespace f4m_14022ef10 {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}

struct hkVector4f // src: RTTI
{
    __m128 m_quad;
};

struct hkSimdFloat32 // src: RTTI
{
    __m128 m_real;

    void operator=( const hkSimdFloat32& other )
    {
        m_real = other.m_real;
    }
};

struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 DAT_143828670;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo // src: reasoned
{
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=( const hknpShapeKeyInfo& rhs )
    {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo // src: reasoned
{
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = DAT_143828670;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void FUN_1414e7050(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void FUN_14022ef10(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::FUN_14022ef10(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf bTa;
    bTa.setInverse( *aTb );

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    FUN_1414e7050(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace f4m_14022ef10
