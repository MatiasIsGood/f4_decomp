// src/f4staging/f4blk_141650000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x14165c240
namespace f4m_14165c240 {
struct HashSlot_14165bc00;
struct HashTable_14165bc00;

struct SourceStruct_14165c240
{
    uint64_t unk00;      
    uint32_t unk08;      
    int field;           
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_14165bc00*,void*,HashTable_14165bc00*,int,int);

uint32_t* FUN_14165c240(SourceStruct_14165c240* src, uint32_t* out, int value)
{
    if ((src->field & 0x3fffffff) < value)
        FUN_1414d7140((HashSlot_14165bc00*)out, (void*)&DAT_14382a4d0, (HashTable_14165bc00*)src, value, 0x80);
    else
        *out = 0;
    return out;
}
}   // namespace f4m_14165c240

// @f4 0x14165c360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14165c360 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setEmpty@hknpShapeInstance@@SAXAEAU1@I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Compound/hknpCompoundShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
struct hknpCollisionDispatchType;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstance
{
	static void setEmpty(hknpShapeInstance & shapeInstance, unsigned int next);
	hkTransformf m_transform;
	hkVector4f m_scale;
	hkRefPtr<hknpShape const > m_shape;
	unsigned short m_shapeTag;
	unsigned short m_destructionTag;
	unsigned char m_padding[30];
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
extern "C" int FUN_1416550c0(void const * buf1, void const * buf2, int n);
extern __declspec(align(16)) const hkVector4f DAT_143828620;
extern __declspec(align(16)) const hkVector4f DAT_143828630;
extern __declspec(align(16)) const hkVector4f DAT_143828640;
extern __declspec(align(16)) const hkVector4f DAT_143828650;
extern __declspec(align(16)) const hkVector4f DAT_143828480;

void hknpShapeInstance::setEmpty(hknpShapeInstance& shapeInstance, unsigned int next)
{
    hknpShapeInstance* p = &shapeInstance;
    if (p)
    {
        _mm_storeu_ps((float*)p, DAT_143828620.m_quad);
        _mm_storeu_ps((float*)p + 4, DAT_143828630.m_quad);
        _mm_storeu_ps((float*)p + 8, DAT_143828640.m_quad);
        _mm_storeu_ps((float*)p + 12, DAT_143828650.m_quad);
        _mm_storeu_ps((float*)p + 16, DAT_143828480.m_quad);
        *(void**)&p->m_shape = 0;
        p->m_shapeTag = 0xffff;
        p->m_destructionTag = 0xffff;
        ((hkVector4f*)p)->m_quad.m128_u32[3] = 0x3f000040;
        FUN_1416550c0(p->m_padding, 0, 30);
    }
    p->m_padding[4] = 0xff;
    *(unsigned int*)p->m_padding = next;
}
}   // namespace f4m_14165c360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14165c610
namespace f4m_14165c610 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_14165b090(ConstructedObject* object);

extern const char DAT_142dbfbb8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_14165c610(ConstructedObject* object)
{
    FUN_14165b090(object);
    object->vtable = &DAT_142dbfbb8;
    return object;
}
}   // namespace f4m_14165c610

// @f4 0x14165c640
namespace f4m_14165c640 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    void* mc0; // +0xc0
};


extern unsigned char DAT_142dbfbb8[];
void FUN_14165b140(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14165c640(Object* apArg1)
{
    apArg1->m0 = DAT_142dbfbb8;
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
        apArg1->mc0 = 0;
    }
    FUN_14165b140(apArg1);
}
}   // namespace f4m_14165c640

// @f4 0x14165c6c0
namespace f4m_14165c6c0 {
extern unsigned char DAT_145b071e0[];

void* FUN_14165c6c0()
{
    return DAT_145b071e0;
}
}   // namespace f4m_14165c6c0

// @f4 0x14165c8e0
namespace f4m_14165c8e0 {
class hknpShape : public hkReferencedObject {};

extern const hkTransformf DAT_143828620;
extern const hkVector4f DAT_143828480;
extern "C" void* FUN_1416550c0(void*, int, unsigned int);

struct ShapeInstanceVector {
    explicit ShapeInstanceVector(const hkVector4f& vector) {
        memcpy(m_values, &vector, sizeof(m_values));
    }

    hkUint32 m_values[4];
};

struct ShapeInstanceTransform {
    explicit ShapeInstanceTransform(const hkTransformf& transform) {
        memcpy(m_columns, &transform, sizeof(m_columns));
    }

    hkUint32 m_columns[4][4];
};

struct hknpShapeInstance {
    hknpShapeInstance()
        : m_transform(DAT_143828620), m_scale(DAT_143828480), m_shape(), m_shapeTag(0xffff), m_reservedTag(0xffff) {
        hkVector4f firstColumn = DAT_143828620.getColumn(0);
        firstColumn.setInt24W(0x40);
        m_transform.m_columns[0][3] = reinterpret_cast<const hkUint32*>(&firstColumn)[3];
        FUN_1416550c0(m_shapeKeyData, 0, sizeof(m_shapeKeyData));
        m_shapeKeyData[4] = 0xff;
    }

    ShapeInstanceTransform m_transform;
    ShapeInstanceVector m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_reservedTag;
    hkUint8 m_shapeKeyData[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template <typename T> struct __declspec(align(16)) hkFreeListArrayElement {
    T& value() { return *reinterpret_cast<T*>(m_storage); }

    union {
        unsigned char m_storage[sizeof(T)];
        struct {
            char m_stateBeforeNext[0x5c];
            int m_next;
        } m_empty;
    };
};

template <typename T, typename Id, int Growth, typename Policy> struct hkFreeListArray {
    void release(Id id) {
        hkFreeListArrayElement<T>& element = m_elements[id.value()];
        element.value().m_shape = nullptr;
        const int next = m_firstFree;
        ::new (&element.value()) T;
        element.m_empty.m_next = next;
        m_firstFree = id.value();
    }

    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};

template <typename T> class hkSignal1 {
public:
    void fire(T);

private:
    void* m_slots;
};

class hknpDynamicCompoundShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb() const;
    virtual void getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual void getSupportVertices() const;
    virtual void getSupportingVertex() const;
    virtual void convertVertexIdsToVertices() const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo() const;
    virtual void getFaceVertices() const;
    virtual void getSupportingFace() const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances() const;
    virtual void getSignedDistanceContacts() const;
    virtual void createShapeKeyMask() const;
    virtual void getShapeKeys() const;
    virtual void getLeafShapes() const;
    virtual void castRayImpl() const;
    virtual void queryPointImpl() const;
    virtual void queryAabbCollectorImpl() const;
    virtual void queryAabbKeysImpl() const;
    virtual void selectLevelOfDetail() const;
    virtual void buildMassProperties() const;
    virtual void buildSurfaceGeometry() const;
    virtual void checkConsistency() const;
    virtual bool updateAabb();

    void removeInstances(const hknpShapeInstanceId* instanceIds, int numInstances);

protected:
    void removeInstancesFromBoundingVolume(const hknpShapeInstanceId* instanceIds, int numInstances);

private:
    hkUint8 m_stateBeforeInstances[0x50];
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkUint8 m_stateBeforeShapeChanged[0x30];
    hkSignal1<hkUint8> m_shapeChanged;
};

static_assert(sizeof(hkFreeListArrayElement<hknpShapeInstance>) == 0x80, "Instance slot layout");

// src: PC_PDB_2019 0x14165c8e0
void hknpDynamicCompoundShape::removeInstances(const hknpShapeInstanceId* instanceIds, int numInstances) {
    removeInstancesFromBoundingVolume(instanceIds, numInstances);
    for (int index = 0; index < numInstances; ++index)
        m_instances.release(instanceIds[index]);

    enum MutationFlags { AABB_CHANGED = 1, INSTANCES_REMOVED = 4 };
    hkUint8 mutationFlags = INSTANCES_REMOVED;
    if (updateAabb())
        mutationFlags |= AABB_CHANGED;
    m_shapeChanged.fire(mutationFlags);
}
}   // namespace f4m_14165c8e0

// @f4 0x14165ca40
namespace f4m_14165ca40 {
namespace hknpShapeType {
enum Enum : int;
}

class hkcdVertex;
class hknpShapeSignals;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpSolverInfo;
struct hknpCdBody;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
namespace hkcdGsk {
struct Cache;
}

template <typename T> class hkBlockStream {
public:
    class Writer;
};

class hknpShape : public hkReferencedObject {
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool,
        unsigned int, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const unsigned int*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned int>*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
    virtual void checkConsistency() const;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_reservedTag;
    char m_shapeKeyData[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template <typename T> struct __declspec(align(16)) hkFreeListArrayElement {
    T& value() { return *reinterpret_cast<T*>(m_storage); }

    unsigned char m_storage[sizeof(T)];
};

template <typename T, typename Id, int Growth, typename Policy>
struct hkFreeListArray {
    T& operator[](Id id) { return m_elements[id.value()].value(); }

    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};

template <typename T> class hkSignal1 {
public:
    void fire(T);

private:
    void* m_slots;
};

class hknpCompoundShape : public hknpShape {
public:
    virtual bool updateAabb();

protected:
    hkUint8 m_stateBeforeInstances[0x50];
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkUint8 m_stateBeforeShapeChanged[0x30];
    hkSignal1<hkUint8> m_shapeChanged;
};

class hknpDynamicCompoundShape : public hknpCompoundShape {
public:
    void updateInstances(const hknpShapeInstanceId* ids, int numInstances, const hknpShapeInstance* instances);

protected:
    void updateInstancesInBoundingVolume(const hknpShapeInstanceId*, int);
};

// src: PC_PDB_2019 0x14165ca40
void hknpDynamicCompoundShape::updateInstances(const hknpShapeInstanceId* ids, int numInstances,
    const hknpShapeInstance* instances)
{
    for (int index = 0; index < numInstances; ++index)
        m_instances[ids[index]] = instances[index];

    updateInstancesInBoundingVolume(ids, numInstances);

    enum MutationFlags { AABB_CHANGED = 1, INSTANCES_UPDATED = 4 };
    hkUint8 flags = INSTANCES_UPDATED;
    if (updateAabb())
        flags |= AABB_CHANGED;
    m_shapeChanged.fire(flags);
}
}   // namespace f4m_14165ca40

// @f4 0x14165cbd0
namespace f4m_14165cbd0 {
// A four-component float vector.  src: PC_PDB_2019 (class name)
class hkVector4f {
public:
    __m128 m_quad;
};

// A rotation and a translation.  src: PC_PDB_2019 (class name)
class hkTransformf {
public:
    hkVector4f m_rotationColumn0;  // src: reasoned name
    hkVector4f m_rotationColumn1;  // src: reasoned name
    hkVector4f m_rotationColumn2;  // src: reasoned name
    hkVector4f m_translation;
};

// A typed integer handle.  src: PC_PDB_2019 (class name)
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

// src: PC_PDB_2019 (class name)
struct hknpShapeInstanceIdDiscriminant;

typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// A signal with one argument.  src: PC_PDB_2019 (class name)
template <class P0>
class hkSignal1 {
public:
    // src: PC_PDB_2019 0x14165bf20
    void fire(P0 p0);

    uint64_t m_slots;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpShape {
public:
    // src: PC_PDB_2019
    enum ScaleMode {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    // src: reasoned name
    enum MutationFlags {
        MUTATION_AABB_CHANGED = 1 << 0,
        MUTATION_DISCARD_CACHED_DISTANCES = 1 << 1
    };
};

// One instance of a compound shape.  src: PC_PDB_2019 (class name)
struct hknpShapeInstance {
    // src: reasoned name
    enum Flags {
        SCALE_SURFACE = 1 << 5
    };

    // src: PC_PDB_2019 0x141659af0
    void setTransform(const hkTransformf& transform);

    // src: PC_PDB_2019 0x141659bc0
    void setScale(const hkVector4f& scale, hknpShape::ScaleMode mode);

    // src: PC_PDB_2019 0x140068fe0
    hknpShape::ScaleMode getScaleMode() const
    {
        return (m_flags & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t m_flags;  // src: reasoned name
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// src: PC_PDB_2019 (class name)
class hknpDynamicCompoundShape {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    // src: PC_PDB_2019 0x1415223a0
    virtual bool updateAabb();

    // src: PC_PDB_2019 0x14165cbd0
    void setInstanceTransforms(const hknpShapeInstanceId* ids, int numIds, const hkTransformf* transforms, const hkVector4f* scales);

protected:
    // src: PC_PDB_2019 0x141524000
    void updateInstancesInBoundingVolume(const hknpShapeInstanceId* ids, int numIds);

public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpShapeInstance* m_instances;  // src: reasoned name
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    hkSignal1<uint8_t> m_mutationSignal;  // src: reasoned name
};

// src: PC_PDB_2019 0x14165cbd0
void hknpDynamicCompoundShape::setInstanceTransforms(const hknpShapeInstanceId* ids, int numIds, const hkTransformf* transforms, const hkVector4f* scales)
{
    for (int i = 0; i < numIds; i++) {
        hknpShapeInstance& instance = m_instances[ids[i].m_value];
        if (transforms) {
            instance.setTransform(transforms[i]);
        }
        if (scales) {
            instance.setScale(scales[i], instance.getScaleMode());
        }
    }

    updateInstancesInBoundingVolume(ids, numIds);

    uint8_t mutationFlags = hknpShape::MUTATION_DISCARD_CACHED_DISTANCES;
    if (updateAabb()) {
        mutationFlags |= hknpShape::MUTATION_AABB_CHANGED;
    }
    m_mutationSignal.fire(mutationFlags);
}
}   // namespace f4m_14165cbd0

// @f4 0x14165ccd0
namespace f4m_14165ccd0 {
class hknpDynamicCompoundShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x14165ccd0
int hknpDynamicCompoundShape::calcSize() const { return 208; }
}   // namespace f4m_14165ccd0

// @f4 0x14165cce0
namespace f4m_14165cce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_14165cce0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14165cce0

// @f4 0x14165cd30
namespace f4m_14165cd30 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x14165cd30)

struct hkRefObj_14165cd30 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_14165cd30*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_14165cd30 {
    const hkRefObj_14165cd30* m_pntr;

    void FUN_14165cd30(const hkRefPtr_14165cd30& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_14165cd30(hkRefPtr_14165cd30* a, const hkRefPtr_14165cd30& b) {
    a->FUN_14165cd30(b);
}
}   // namespace f4m_14165cd30

// @f4 0x14165cdd0
namespace f4m_14165cdd0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hknpShapeInstance& operator=(const hknpShapeInstance& __that);

    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x14165cdd0
hknpShapeInstance& hknpShapeInstance::operator=(const hknpShapeInstance& __that)
{
    m_transform = __that.m_transform;
    m_scale = __that.m_scale;
    m_shape = __that.m_shape;
    m_shapeTag = __that.m_shapeTag;
    m_destructionTag = __that.m_destructionTag;
    for (int i = 0; i < 30; ++i)
    {
        m_padding[i] = __that.m_padding[i];
    }
    return *this;
}
}   // namespace f4m_14165cdd0

// @f4 0x14165ced0
namespace f4m_14165ced0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14165c640(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14165ced0(hkObj* self, uint32_t flags) {
    FUN_14165c640(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14165ced0

// @f4 0x14165cff0
namespace f4m_14165cff0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_14165cff0()
{
    return 8;
}
}   // namespace f4m_14165cff0
