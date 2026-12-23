// src/f4staging/f4blk_141650000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14165a050
namespace f4m_14165a050 {
// src: PC_PDB_2019 0x14165a050

struct hknpShapeInstanceIdDiscriminant
{
};

template <typename T, int MAXIMUM, typename DISCRIMINANT>
struct hkHandle
{
    T m_value;
};

struct hkVector4
{
    float m_quad[4];
};

struct hkAabb
{
    hkVector4 m_min;
    hkVector4 m_max;
};

struct hkBool
{
    char m_value;
};

template <typename T>
class hkSignal1
{
public:
    void fire(T value);

    void* m_slots;
    int m_size;
    int m_capacity;
};

class hknpShapeInstance
{
public:
    unsigned char m_padding0[88];
    unsigned short m_shapeTag;
    unsigned char m_padding1[38];
};

struct hkFreeListArray
{
    hknpShapeInstance* m_data;
    int m_size;
    int m_capacityAllocated;
    long long m_freeList[2];
};

class hknpCompositeShape
{
public:
    unsigned char m_compositeShapeData[96];
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    void setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag);

    hkFreeListArray m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hkSignal1<unsigned char> m_mutationSignals;
};

void hknpCompoundShape::setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag)
{
    hknpShapeInstance& instance = m_instances.m_data[instanceId.m_value];
    if (instance.m_shapeTag != tag)
    {
        instance.m_shapeTag = tag;
        m_mutationSignals.fire(4);
    }
}
}   // namespace f4m_14165a050

// @f4 0x14165a300
namespace f4m_14165a300 {
struct Object;

struct Object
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void FUN_14165a300(Object* apArg1)
{
    apArg1->vf30();
}
}   // namespace f4m_14165a300

// @f4 0x14165a310
namespace f4m_14165a310 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_1417c3bd0(void*, void*);

void FUN_14165a310(Object* apArg1, void* apArg2)
{
    FUN_1417c3bd0(apArg2, &apArg1->m80);
}
}   // namespace f4m_14165a310

// @f4 0x14165a6c0
namespace f4m_14165a6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
};


void* FUN_14165a6c0(Object* apArg1)
{
    if (apArg1->ma0 != 0)
    {
        return &apArg1->ma8;
    }
    return 0;
}
}   // namespace f4m_14165a6c0

// @f4 0x14165a6e0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14165a6e0 {
#define g_vectorfConstants DAT_143828450

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};

struct hknpShapeKeyMask : hkBaseObject {
    virtual void setShapeKeyEnabled(unsigned, bool);
    virtual bool commitChanges();
    virtual bool isShapeKeyEnabled(unsigned) const;
    virtual int calcSize() const;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {
    virtual unsigned isInstanceEnabled(hknpShapeInstanceId) const;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag, m_destructionTag;
    unsigned char m_padding[30];
};
extern const unsigned DAT_142dbe8c0[];
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    void append(unsigned key, int bits) {
        unsigned suffix = ((key + 1) << (hkUlong(32) - (m_size + bits))) - 1;
        m_key = (m_key & DAT_142dbe8c0[m_size]) | suffix;
        m_size += bits;
    }
};
struct hknpShape::GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
};
class hknpCompoundShape : public hknpCompositeShape {
    struct Instances {
        hkArray<hknpShapeInstance> m_elements;
        int m_firstFree;
        int getSize() const { return m_elements.getSize(); }
        const hknpShapeInstance &operator[](short id) const { return m_elements[id]; }
    } m_instances;
public:
    virtual int getShapeKeys(unsigned *, int, unsigned, const GetShapeKeysConfig &) const;
};

// src: 0x14165a6e0 compound shape virtual method symbol
int hknpCompoundShape::getShapeKeys(unsigned *keys, int maxKeys, unsigned previousKey,
                                    const GetShapeKeysConfig &config) const {
    GetShapeKeysConfig child = config;
    int numKeys = 0;
    int i;
    if (previousKey == ~0u) {
        i = 0;
    } else {
        i = previousKey >> (hkUlong(32) - m_numShapeKeyBits);
        previousKey <<= m_numShapeKeyBits;
    }
    const int count = m_instances.getSize();
    for (; i < count; ++i, previousKey = ~0u) {
        hknpShapeInstanceId id(i);
        if (m_instances[id.m_value].m_padding[4])
            continue;
        const hknpShapeInstance &instance = m_instances[id.m_value];
        if (!(instance.m_transform.getColumn<0>().getInt16W() & 64))
            continue;
        if (config.m_mask && !static_cast<const hknpCompoundShapeKeyMask *>(config.m_mask)->isInstanceEnabled(id))
            continue;
        child.m_parentShapeKeyPath = config.m_parentShapeKeyPath;
        child.m_parentShapeKeyPath.append(i, m_numShapeKeyBits);
        child.m_mask = 0;
        numKeys += instance.m_shape->getShapeKeys(keys + numKeys, maxKeys - numKeys, previousKey, child);
        if (numKeys == maxKeys)
            return maxKeys;
    }
    return numKeys;
}
}   // namespace f4m_14165a6e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ae70
namespace f4m_14165ae70 {
// src: PC_PDB_2019 (hknpCompoundShape), 192 bytes
class hknpCompoundShape {
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x14165ae70
void hknpCompoundShape::checkConsistency() const
{
}
}   // namespace f4m_14165ae70

// @f4 0x14165ae80
namespace f4m_14165ae80 {
extern unsigned char DAT_145b07140[];

void* FUN_14165ae80()
{
    return DAT_145b07140;
}
}   // namespace f4m_14165ae80
