// src/f4staging/f4blk_141e10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e14010
namespace f4m_141e14010 {
// src: PC_PDB_2019 0x141e14010
// hknpCompressedMeshShape, virtual function slot 4: the shape reports its
// type to the collision system.

class hknpShapeType
{
public:
    enum Enum
    {
        eCompressedMesh = 5,
    };
};

class hknpCompressedMeshShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpCompressedMeshShape::getType() const
{
    return hknpShapeType::eCompressedMesh;
}
}   // namespace f4m_141e14010

// @f4 0x141e14190
namespace f4m_141e14190 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e99da8[];
void FUN_14165b090(void*);

void* FUN_141e14190(Object* apArg1)
{
    FUN_14165b090(apArg1);
    apArg1->m0 = DAT_142e99da8;
    return apArg1;
}
}   // namespace f4m_141e14190

// @f4 0x141e141c0
namespace f4m_141e141c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    void* mc0; // +0xc0
};


extern unsigned char DAT_142e99da8[];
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

void FUN_141e141c0(Object* apArg1)
{
    apArg1->m0 = DAT_142e99da8;
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
        apArg1->mc0 = 0;
    }
    FUN_14165b140(apArg1);
}
}   // namespace f4m_141e141c0

// @f4 0x141e14240
namespace f4m_141e14240 {
extern unsigned char DAT_14656e350[];

void* FUN_141e14240()
{
    return DAT_14656e350;
}
}   // namespace f4m_141e14240

// @f4 0x141e14250
namespace f4m_141e14250 {
// src: PC_PDB_2019 0x141e14250
// hknpStaticCompoundShape::calcSize() const - virtual slot 5.
// The shape is 208 bytes (0xd0) wide; calcSize reports that fixed size.
class hknpStaticCompoundShape {
public:
    virtual int calcSize() const;
};

int hknpStaticCompoundShape::calcSize() const {
    return 208;
}
}   // namespace f4m_141e14250

// @f4 0x141e14260
namespace f4m_141e14260 {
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

void FUN_141e14260(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e14260

// @f4 0x141e142b0
namespace f4m_141e142b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hknpStaticCompoundShape {
public:
    virtual ~hknpStaticCompoundShape();
    uint16_t m_propertyBag;
    uint16_t m_memSizeAndRefCount;
    char pad0C[0xC4];
};

// src: PC_PDB_2019 0x141e142b0
void* FUN_141e142b0(hknpStaticCompoundShape* self, unsigned int flags) {
    self->hknpStaticCompoundShape::~hknpStaticCompoundShape();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndRefCount;
        int numBytes = (memSize == 0xffff) ? 0xd0 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(self, numBytes);
    }
    return self;
}
}   // namespace f4m_141e142b0

// @f4 0x141e14310
namespace f4m_141e14310 {
typedef uint64_t code_t(...);


extern uint64_t PTR_FUN_142e99ee8;
uint32_t * FUN_1418976d0(void);
uint64_t * FUN_141e14870(uint64_t *a1);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    uint32_t m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* __restrict o;
    o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

uint64_t * FUN_141e14310(uint64_t * __restrict a1)
{

  int64_t l2;
  uint64_t u3;

  
  FUN_1418976d0();
  *a1 = (uint64_t)(&PTR_FUN_142e99ee8);
  FUN_141e14870(a1 + 9);
  a1[0xb] = 0;
  *(0xc + a1) = 0;
  l2 = a1[6];
  HkAddReference((void *)l2);
  *(uint8_t *)(0x12 + (int64_t)a1) = 0;
  auto t1 = *(a1 + 6);
  u3 = (**(code_t **)(*(int64_t *)a1[6] + 0x98))(t1);
  *(a1 + 10) = (uint64_t)(a1);
  *(uint32_t *)(a1 + 7) = 0;
  *(a1 + 8) = u3;
  *(uint32_t *)(0xd + a1) = 0;
  return a1;
}
}   // namespace f4m_141e14310

// @f4 0x141e14460
namespace f4m_141e14460 {
class hknpShapeKeyMask;
class hknpMaskedShape;

// hknpDecoratorShape: polymorphic base, 64 bytes (the decorated shape is its last member).
class hknpDecoratorShape
{
public:
    hknpDecoratorShape(hkFinishLoadedObjectFlag f);
    virtual void unused0();
    char m_base[56];
};

// hknpShapeSignals: the two handlers of a shape, both null on a freshly constructed one.
struct hknpShapeSignals
{
    void* m_shapeMutated;
    void* m_shapeDestroyed;
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    struct MaskWrapper
    {
        // Q14: noalias says what the constructor does (it writes only through its own object); declared so, the
        // constructor below is the game's register for register (this kept in rdi), otherwise it keeps this in rbx.
        __declspec(noalias) void FUN_141e14890(hkFinishLoadedObjectFlag f);
        void* m_vtable;
        hknpMaskedShape* m_maskedShape;
    };

    hknpMaskedShape(hkFinishLoadedObjectFlag f);

    hknpShapeKeyMask* m_mask;
    MaskWrapper m_maskWrapper;
    hknpShapeSignals m_mutationSignals;
    int m_maskSize;
};

// src: PC_PDB_2019 0x141e14460
// hknpMaskedShape::MaskWrapper::MaskWrapper (0x141e14890) is not bound by its name: it is called as FUN_141e14890.
hknpMaskedShape::hknpMaskedShape(hkFinishLoadedObjectFlag f)
    : hknpDecoratorShape(f)
{
    m_maskWrapper.FUN_141e14890(f);

    m_mutationSignals.m_shapeMutated = 0;
    m_mutationSignals.m_shapeDestroyed = 0;

    if (f.m_finishing)
    {
        m_maskWrapper.m_maskedShape = this;
    }
}
}   // namespace f4m_141e14460

// @f4 0x141e144b0
namespace f4m_141e144b0 {
struct Object_141e144b0
{
    virtual void unk00(int flag);
};

struct ProviderObject_141e144b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual Object_141e144b0* unk98();
};

struct MainObject_141e144b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();

    uint16_t data08;                       
    uint16_t condition;                    
    uint32_t data0c;                       
    uint64_t data10;                       
    uint64_t data18;                       
    uint64_t data20;                       
    uint64_t data28;                       
    ProviderObject_141e144b0* provider;    
    uint64_t data38;                       
    Object_141e144b0* ptr;       
};

void FUN_141e144b0(MainObject_141e144b0* object)
{
    Object_141e144b0* current = object->ptr;
    if (current != 0 && object->condition != 0)
    {
        current->unk00(1);
        object->ptr = 0;
    }

    ProviderObject_141e144b0* provider = object->provider;
    object->ptr = provider->unk98();
    object->unkf8();
}
}   // namespace f4m_141e144b0

// @f4 0x141e14510
namespace f4m_141e14510 {
struct Interface_141e14510
{
    virtual uint8_t unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint8_t unk18() = 0;
};

struct Container_141e14510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Interface_141e14510* interface;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t data[1];
};

void FUN_14165bf20(void* data, uint8_t value);

uint8_t FUN_141e14510(Container_141e14510* container)
{
    Interface_141e14510* interface = container->interface;
    uint8_t result = interface->unk18();
    FUN_14165bf20(&container->data, 2);
    return result;
}
}   // namespace f4m_141e14510

// @f4 0x141e14550
namespace f4m_141e14550 {
// Empty stub: returns immediately without touching any state.
void FUN_141e14550() {
}
}   // namespace f4m_141e14550

// @f4 0x141e14560
namespace f4m_141e14560 {
class hknpMaskedShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x141e14560
int hknpMaskedShape::calcSize() const { return 112; }
}   // namespace f4m_141e14560

// @f4 0x141e14570
namespace f4m_141e14570 {
class hknpShapeKeyMask;
struct hknpShapeKeyPath { unsigned int m_key; unsigned int m_pad; };

class hknpShape
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };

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
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const GetShapeKeysConfig& config) const;
    unsigned char pad08[0x28];
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_child;   // 0x30
    unsigned char pad38[8];
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const GetShapeKeysConfig& config) const;
    hknpShapeKeyMask* m_mask;   // 0x40
};

// src: PC_PDB_2019 0x141e14570
int hknpMaskedShape::getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const GetShapeKeysConfig& config) const
{
    const hknpShape* child = m_child;
    GetShapeKeysConfig childConfig = config;
    childConfig.m_mask = m_mask;
    return child->getShapeKeys(shapeKeysOut, capacity, previousKey, childConfig);
}
}   // namespace f4m_141e14570

// @f4 0x141e145d0
namespace f4m_141e145d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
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
};


void FUN_141e145d0(Object* apArg1)
{
    apArg1->m30->vf21();
}
}   // namespace f4m_141e145d0

// @f4 0x141e145f0
namespace f4m_141e145f0 {
extern "C" const uint32_t DAT_142dbe8c0[];

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator {};
template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray;

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
    __forceinline void operator=(T v) { m_storage = v; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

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

    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
    }
};

struct hknpCollisionQuery {
    uint64_t m_word0;
    uint64_t m_word1;
    uint64_t m_word2;
    uint8_t m_levelOfDetail;
    uint8_t m_flagsAndPad[7];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
};

class hknpMaskedShape : public hknpDecoratorShape {
public:
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* out,
        hkAabb* nmpInOut) const;

    hknpShapeKeyMask* m_mask;
};

// src: PC_PDB_2019 0x141e145f0
void hknpMaskedShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<unsigned int, hkContainerHeapAllocator>* out,
    hkAabb* nmpInOut) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo = targetShapeInfo;
    maskedTargetShapeInfo.m_shapeKeyMask = m_mask;
    m_childShape->queryAabbImpl(
        queryContext, query, queryShapeInfo, targetShapeFilterData, maskedTargetShapeInfo, out, nmpInOut);
}
}   // namespace f4m_141e145f0

// @f4 0x141e146b0
namespace f4m_141e146b0 {
extern "C" const uint32_t DAT_142dbe8c0[];

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator {};
template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray;

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
    __forceinline void operator=(T v) { m_storage = v; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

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

    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
    }
};

struct hknpCollisionQuery {
    uint64_t m_word0;
    uint64_t m_word1;
    uint64_t m_word2;
    uint8_t m_levelOfDetail;
    uint8_t m_flagsAndPad[7];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
};

class hknpMaskedShape : public hknpDecoratorShape {
public:
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* out,
        hkAabb* nmpInOut) const;

    hknpShapeKeyMask* m_mask;
};

// src: PC_PDB_2019 0x141e146b0
void hknpMaskedShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* out,
    hkAabb* nmpInOut) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo = targetShapeInfo;
    maskedTargetShapeInfo.m_shapeKeyMask = m_mask;
    m_childShape->queryAabbImpl(
        queryContext, query, queryShapeInfo, targetShapeFilterData, maskedTargetShapeInfo, out, nmpInOut);
}
}   // namespace f4m_141e146b0

// @f4 0x141e14770
namespace f4m_141e14770 {
// src: PC_PDB_2019 0x141e14770
class hkVector4f { public: __m128 m_quad; hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {} };

struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;

struct hknpShapeQueryInfo
{
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned __int64 m_shapeKeyPath;
    const void* m_shapeToWorld;
    const void* m_shapeKeyMask;
    unsigned int m_shapeConvexRadius;
    unsigned int m_shapeFraction;
    unsigned int m_shapeIsScaled;
    unsigned int m_pad3c;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld), m_shapeKeyMask(other.m_shapeKeyMask),
          m_shapeFraction(other.m_shapeFraction), m_shapeIsScaled(other.m_shapeIsScaled),
          m_shapeScale(other.m_shapeScale), m_shapeScaleOffset(other.m_shapeScaleOffset)
    {
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21();
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)
};

class hknpDecoratorShape : public hknpShape
{
public:
    char pad08[0x28];
    const hknpShape* m_coreShape; // +0x30
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
    char pad38[8];
    const void* m_maskWrapper; // +0x40
};

void hknpMaskedShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo(targetShapeInfo);
    maskedTargetShapeInfo.m_shapeKeyMask = m_maskWrapper;
    m_coreShape->castRayImpl(queryContext, query, targetShapeFilterData, maskedTargetShapeInfo, collector);
}
}   // namespace f4m_141e14770

// @f4 0x141e14810
namespace f4m_141e14810 {
// src: PC_PDB_2019 0x141e14810

class hknpShapeKeyMask;

// Signals other shapes subscribe to when this shape changes.
class hknpShapeSignals
{
public:
    void* m_shapeMutated;    // 0x00
    void* m_shapeDestroyed;  // 0x08
};

class hknpDecoratorShape
{
public:
    virtual ~hknpDecoratorShape();

    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
    int m_unk18;
    int m_unk1C;
    int m_unk20;
    int m_unk24;
    int m_unk28;
    int m_unk2C;
    int m_unk30;
    int m_unk34;
    int m_unk38;
    int m_unk3C;
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    struct MaskWrapper
    {
        void* m_shape;  // 0x00
        void* m_mask;   // 0x08
    };

    virtual hknpShapeSignals* getMutationSignals();

    hknpShapeKeyMask* m_mask;            // 0x40
    MaskWrapper m_maskWrapper;           // 0x48
    hknpShapeSignals m_mutationSignals;  // 0x58
    int m_maskSize;                      // 0x68
};

hknpShapeSignals* hknpMaskedShape::getMutationSignals()
{
    return &m_mutationSignals;
}
}   // namespace f4m_141e14810

// @f4 0x141e14820
namespace f4m_141e14820 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct BuildSurfaceGeometryConfig {
    uint8_t unknown000[0x18];
};

struct hkGeometry {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct hkResult {
    const void* value;
};

struct hknpShape {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0(const BuildSurfaceGeometryConfig& config, hkGeometry* geometry);
};

struct hknpMaskedShape {
    uint8_t unknown000[0x30];
    hknpShape* unknown030;
    uint8_t unknown038[0x8];
    uint64_t unknown040;
};

hkResult FUN_141e14820(const hknpMaskedShape* object, const BuildSurfaceGeometryConfig& config, hkGeometry* geometry)
{
    hkGeometry localGeometry = *geometry;
    hkResult result = { &config };
    localGeometry.unknown008 = object->unknown040;
    object->unknown030->unknown0e0(config, &localGeometry);
    return result;
}
}   // namespace f4m_141e14820

// @f4 0x141e14870
namespace f4m_141e14870 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e99eb0[];

Object* FUN_141e14870(Object* apArg1)
{
    apArg1->m0 = DAT_142e99eb0;
    return apArg1;
}
}   // namespace f4m_141e14870

// @f4 0x141e14890
namespace f4m_141e14890 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e99eb0[];

Object* FUN_141e14890(Object* apArg1)
{
    apArg1->m0 = DAT_142e99eb0;
    return apArg1;
}
}   // namespace f4m_141e14890

// @f4 0x141e148b0
namespace f4m_141e148b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_141e148b0(Object* apArg1)
{
    apArg1->m8->m40->vf2();
}
}   // namespace f4m_141e148b0

// @f4 0x141e148d0
namespace f4m_141e148d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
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
    virtual void vf31();
};


void FUN_141e148d0(Object* apArg1)
{
    apArg1->m8->vf31();
}
}   // namespace f4m_141e148d0

// @f4 0x141e148f0
namespace f4m_141e148f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void FUN_141e148f0(Object* apArg1)
{
    apArg1->m8->m40->vf4();
}
}   // namespace f4m_141e148f0

// @f4 0x141e14910
namespace f4m_141e14910 {
class hknpMaskedShape { public: class MaskWrapper { public: virtual int calcSize() const; }; };
// src: PC_PDB_2019 0x141e14910
int hknpMaskedShape::MaskWrapper::calcSize() const { return 16; }
}   // namespace f4m_141e14910

// @f4 0x141e14920
namespace f4m_141e14920 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e14920(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e14920

// @f4 0x141e14930
namespace f4m_141e14930 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141e14930(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141e14930

// @f4 0x141e14970
namespace f4m_141e14970 {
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

void FUN_141e14970(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e14970

// @f4 0x141e149c0
namespace f4m_141e149c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141e149c0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141e149c0

// @f4 0x141e14a00
namespace f4m_141e14a00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141e143a0(void* self);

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

hkObj* target_141e14a00(hkObj* self, uint32_t flags) {
    FUN_141e143a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e14a00

// @f4 0x141e14a60
namespace f4m_141e14a60 {
// src: PC_PDB_2019 0x141e14a60

class hknpCharacterState {
public:
    enum hknpCharacterStateType {
        STATE_CLIMBING = 12
    };
};

class bhkCharacterStateClimbing : public hknpCharacterState {
public:
    hknpCharacterState::hknpCharacterStateType getType() const;
};

hknpCharacterState::hknpCharacterStateType bhkCharacterStateClimbing::getType() const
{
    return hknpCharacterState::STATE_CLIMBING;
}
}   // namespace f4m_141e14a60

// @f4 0x141e14a70
namespace f4m_141e14a70 {
class bhkCharacterStateClimbing;

unsigned int FUN_141e14a70(const bhkCharacterStateClimbing*)
{
    return 0x3u;
}
}   // namespace f4m_141e14a70

// @f4 0x141e14a80
namespace f4m_141e14a80 {
struct bhkCharacterController_141e14a80
{
    char pad000[0x160];
    __m128 velocity;            // 0x160
    char pad170[0x24];
    float verticalSpeed;        // 0x194
    char pad198[0x168];
    uint32_t flags;             // 0x300
    int32_t state;              // 0x304
};

void FUN_141d9a640(bhkCharacterController_141e14a80* controller);

class bhkCharacterStateClimbing
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void FUN_141e14a80(bhkCharacterController_141e14a80* controller);
};

void bhkCharacterStateClimbing::FUN_141e14a80(bhkCharacterController_141e14a80* controller)
{
    if (controller->state != 0xb)
    {
        FUN_141d9a640(controller);
        return;
    }
    uint32_t* flags = &controller->flags;
    *flags |= 0x400;
    controller->velocity = _mm_set_ps(0.0f, controller->verticalSpeed, 0.0f, 0.0f);
}
}   // namespace f4m_141e14a80

// @f4 0x141e14ac0
namespace f4m_141e14ac0 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e9a108[];

Object* FUN_141e14ac0(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e9a108;
	return apThis;
}
}   // namespace f4m_141e14ac0

// @f4 0x141e14ae0
namespace f4m_141e14ae0 {
class bhkCharacterStateFloating;

unsigned int FUN_141e14ae0(const bhkCharacterStateFloating*)
{
    return 0x6u;
}
}   // namespace f4m_141e14ae0

// @f4 0x141e14d40
namespace f4m_141e14d40 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateFloating; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateFloating(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e14d40

// @f4 0x141e14db0
namespace f4m_141e14db0 {
class bhkCharacterStateFlying;

unsigned int FUN_141e14db0(const bhkCharacterStateFlying*)
{
    return 0x4u;
}
}   // namespace f4m_141e14db0

// @f4 0x141e14dc0
namespace f4m_141e14dc0 {
class bhkCharacterStateFlying;

// src: RTTI (slot 9 of bhkCharacterStateFlying's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141e14dc0(bhkCharacterStateFlying* object)
{
}
}   // namespace f4m_141e14dc0

// @f4 0x141e14dd0
namespace f4m_141e14dd0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141e14dd0(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141e14dd0

// @f4 0x141e14e00
namespace f4m_141e14e00 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};
extern void* DAT_142e9a278[];

Object* FUN_141e14e00(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 0x44fa0000;
	apThis->pVtable = DAT_142e9a278;
	return apThis;
}
}   // namespace f4m_141e14e00

// @f4 0x141e14e30
namespace f4m_141e14e30 {
class bhkCharacterStateInAir;

unsigned int FUN_141e14e30(const bhkCharacterStateInAir*)
{
    return 0x2u;
}
}   // namespace f4m_141e14e30
