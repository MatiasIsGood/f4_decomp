// src/f4staging/f4blk_141db0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x141dbedb0
namespace f4m_141dbedb0 {
struct bhkCollisionQueryRequest;

struct bhkCollisionQueryRequest
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    uint8_t pad20[0x10];
    void* CustomCollideLayers; // +0x30
    void* m38; // +0x38
    unsigned int uiFilter; // +0x40
    unsigned int uiFlags; // +0x44
    unsigned int uiResultIdx; // +0x48
    bhkCollisionQueryRequest();
};


extern __m128 DAT_143828470;

bhkCollisionQueryRequest::bhkCollisionQueryRequest()
{
    this->m0 = DAT_143828470;
    (&this->m10)[0] = DAT_143828470;
    this->CustomCollideLayers = 0;
    this->m38 = 0;
    this->uiFilter = 0;
    this->uiResultIdx = 0xffffffff;
    this->uiFlags = 7;
}
}   // namespace f4m_141dbedb0

// @f4 0x141dbedf0
namespace f4m_141dbedf0 {
struct Object_141dbedf0
{
    uint8_t pad_00[0xC];
    uint32_t filterData;
    uint8_t pad_10[0x10];
    __m128 origin;
    __m128 direction;
};

inline __m128 SplatW_141dbedf0(__m128 v)
{
    return _mm_shuffle_ps(v, v, 0xFF);
}

class Object2_141dbedf0
{
public:
    Object2_141dbedf0(const Object_141dbedf0& arQuery, unsigned char aucResultCount);

    __m128 From;
    __m128 To;
    __m128 Vec;
    uint64_t CustomCollideLayers;
    void* spShape;
    uint32_t uiFilter;
    uint32_t uiFlags;
    uint32_t uiResultIdx;
};

// src: PC_PDB_2019 0x141dbedf0
Object2_141dbedf0::Object2_141dbedf0(const Object_141dbedf0& arQuery, unsigned char aucResultCount)
{
    From = arQuery.origin;
    CustomCollideLayers = 0;
    spShape = 0;
    (&uiFilter)[0] = arQuery.filterData;
    uiFlags = 0;
    reinterpret_cast<uint8_t*>(&uiFlags)[1] = 0;
    uiResultIdx = 0xFFFFFFFF;
    uiFlags |= aucResultCount << 8;
    To = _mm_add_ps(_mm_mul_ps(SplatW_141dbedf0(_mm_load_ps(reinterpret_cast<const float*>(&arQuery.direction))), arQuery.direction), arQuery.origin);
}
}   // namespace f4m_141dbedf0

// @f4 0x141dbee40
namespace f4m_141dbee40 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() throw()
    {
        if (m_memSizeAndFlags)
        {
            long old, desired;
            do
            {
                old = *(long*)&m_referenceCount;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, desired, old) != old);
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hknpShape : public hkReferencedObject {};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(__m128 q) throw() : m_quad(q) {}
    template <int I>
    const hkSimdFloat32 getComponent() const throw()
    {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I));
        return r;
    }
    void setAddMul(const hkVector4f& a, const hkVector4f& b, const hkSimdFloat32& r) throw()
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(r.m_real, b.m_quad));
    }
    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkQuaternionf
{
public:
    void set(const hkRotationf& r) throw();
    hkVector4f m_vec;
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(T* p) throw() { if (p) p->addReference(); m_pntr = p; }
    T* m_pntr;
};

struct hknpCollisionQuery
{
    char pad00[0x0c];
    uint32_t m_filterInfo;          // 0x0c
    char pad10[0x20 - 0x10];
};

struct hkcdRay
{
    hkVector4f m_origin;            // 0x00
    hkVector4f m_direction;         // 0x10  (w = length)
    hkVector4f m_invDirection;

    void getEndPoint(hkVector4f& endOut) const throw()
    {
        endOut.setAddMul(m_origin, m_direction, m_direction.getComponent<3>());
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;       // 0x20
    void* m_shapePad;
    hkcdRay m_ray;                  // 0x30
    char pad60[0x80 - 0x60];
};

class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arShapeRotation, unsigned char aucResultCount) throw();

    hkVector4f From;                // 0x00
    hkVector4f To;                  // 0x10
    hkVector4f Vec;                 // 0x20
    unsigned __int64 CustomCollideLayers;   // 0x30
    hkRefPtr<hknpShape> spShape;    // 0x38
    uint32_t uiFilter;              // 0x40
    uint32_t uiFlags;               // 0x44
    uint32_t uiResultIdx;           // 0x48
};

// src: PC_PDB_2019 0x141dbee40
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arShapeRotation, unsigned char aucResultCount) throw()
    : From(arQuery.m_ray.m_origin.m_quad), CustomCollideLayers(0), spShape((hknpShape*)arQuery.m_shape)
{
    uiFilter = arQuery.m_filterInfo;
    uiFlags = 0;
    uiResultIdx = 0xffffffff;
    arQuery.m_ray.getEndPoint(To);
    uiFlags = 1;
    uiFlags &= 0xffff00ff;
    uiFlags |= aucResultCount << 8;
    hkQuaternionf rot;
    rot.set(arShapeRotation);
    Vec.m_quad = rot.m_vec.m_quad;
}
}   // namespace f4m_141dbee40

// @f4 0x141dbef00
namespace f4m_141dbef00 {
struct hknpShape;
struct hknpBody;

struct HkReferencedObject
{
    void* vtable;
    unsigned int m_memSizeAndRefCount;
};

struct hknpClosestPointsQuery
{
    unsigned char m_padding0[0x0c];
    unsigned int m_filterInfo;
    unsigned char m_padding1[0x10];
    hknpShape* m_shape;
    float m_maxDistance;
    hknpBody* m_body;
};

extern "C" __m128 DAT_143828470;
extern "C" void FUN_14169aa80(hkQuaternionf* result, const hkRotationf& rotation);

class bhkCollisionQueryRequest
{
public:
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hknpShape* spShape;
    unsigned int uiFilter;
    union
    {
        unsigned int uiFlags;
        struct
        {
            unsigned int flagBits : 8;
            unsigned int resultCount : 8;
            unsigned int reservedBits : 16;
        };
        unsigned char uiFlagsBytes[4];
    };
    unsigned int uiResultIdx;

    // src: PC_PDB_2019 0x141dbef00
    bhkCollisionQueryRequest(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, unsigned char aucResultCount);
};

// src: PC_PDB_2019 0x141dbef00
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, unsigned char aucResultCount)
{
    From = arTransform.getTranslation();
    To.m_quad = DAT_143828470;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    CustomCollideLayers = 0;

    hknpShape* shape = arQuery.m_shape;
    HkReferencedObject* shapeObject = reinterpret_cast<HkReferencedObject*>(shape);
    if (shapeObject != nullptr && static_cast<unsigned short>(shapeObject->m_memSizeAndRefCount >> 16) != 0)
    {
        long* count = reinterpret_cast<long*>(&shapeObject->m_memSizeAndRefCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *count;
            newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
        } while (_InterlockedCompareExchange(count, newValue, oldValue) != oldValue);
    }
    spShape = shape;

    unsigned int filter = arQuery.m_filterInfo;
    unsigned int count = aucResultCount;
    uiFlags = 2;
    uiFilter = filter;
    resultCount = 0;
    uiFlags |= count << 8;
    uiResultIdx = 0xffffffff;

    hkQuaternionf rot;
    FUN_14169aa80(&rot, arTransform.getRotation());
    Vec = rot.m_vec;

    __m128 distance = _mm_load_ss(&arQuery.m_maxDistance);
    To.m_quad = _mm_shuffle_ps(distance, distance, 0);
}
}   // namespace f4m_141dbef00

// @f4 0x141dbefc0
namespace f4m_141dbefc0 {
extern __m128 DAT_143828470;

class bhkCollisionQueryRequest
{
public:
    __m128 From;
    __m128 To;
    __m128 Vec;
    uint64_t CustomCollideLayers;
    void* spShape;
    uint32_t uiFilter;
    uint32_t uiFlags;
    uint32_t uiResultIdx;
};

bhkCollisionQueryRequest* FUN_141dbefc0(bhkCollisionQueryRequest* thisPtr, const __m128& arTranslWS, float afRadius, uint32_t auiFilter, uint8_t aucResultCount)
{
    thisPtr->From = arTranslWS;
    (&thisPtr->To)[0] = DAT_143828470;
    thisPtr->CustomCollideLayers = 0;
    (&thisPtr->spShape)[0] = nullptr;
    thisPtr->uiFlags = 2;
    *((uint8_t*)&thisPtr->uiFlags + 1) = 0;
    uint32_t flags = aucResultCount;
    flags |= 0x100;
    thisPtr->uiFilter = auiFilter;
    (&thisPtr->uiResultIdx)[0] = 0xffffffff;
    flags <<= 8;
    thisPtr->uiFlags |= flags;
    *((float*)&thisPtr->To + 0) = afRadius;
    return thisPtr;
}
}   // namespace f4m_141dbefc0
