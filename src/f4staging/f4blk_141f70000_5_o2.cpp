// src/f4staging/f4blk_141f70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f750d0
namespace f4m_141f750d0 {
struct hkVector4f
{
    float v[4];
};

struct hkArrayBaseVector4f
{
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkArrayVector4f
{
    hkArrayBaseVector4f m_storage;
};

struct hkArrayBaseFloat
{
    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkArrayFloat
{
    hkArrayBaseFloat m_storage;
};

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" unsigned char DAT_14382a4d0[];

class hkpParametricCurve
{
public:
    virtual ~hkpParametricCurve();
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
    virtual void getPointsToDraw(hkArrayVector4f& pathPoints) const;
};

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    float m_smoothingFactor;
    int m_closedLoop;
    uint8_t pad14[12];
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArrayVector4f m_points;
    hkArrayFloat m_distance;

    virtual void getPointsToDraw(hkArrayVector4f& pathPoints) const;
};

// src: PC_PDB_2019 0x141f750d0
void hkpLinearParametricCurve::getPointsToDraw(hkArrayVector4f& pathPoints) const
{
    int oldCapacityAndFlags = pathPoints.m_storage.m_capacityAndFlags;
    int oldCapacity = oldCapacityAndFlags & 0x3fffffff;
    if (oldCapacity < m_points.m_storage.m_size)
    {
        if (oldCapacityAndFlags >= 0)
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(pathPoints.m_storage.m_data, oldCapacity * 16);
        int allocSize = m_points.m_storage.m_size * 16;
        pathPoints.m_storage.m_data = (hkVector4f*)reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufAlloc(allocSize);
        pathPoints.m_storage.m_capacityAndFlags = allocSize / 16;
    }
    int count = m_points.m_storage.m_size;
    hkVector4f* dst = pathPoints.m_storage.m_data;
    pathPoints.m_storage.m_size = count;
    hkVector4f* src = m_points.m_storage.m_data;
    for (int i = 0; i < count; ++i)
        *(__m128*)&dst[i] = *(__m128*)&src[i];
}
}   // namespace f4m_141f750d0

// @f4 0x141f751a0
namespace f4m_141f751a0 {
// Havok's four-float vector.
class hkVector4f {
public:
    void setRotatedDir(const class hkRotationf& r, const hkVector4f& v);
    void setTransformedPos(const class hkTransformf& t, const hkVector4f& v);

    __m128 m_quad;
};

// A 3x3 rotation stored as three column vectors.
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// A rotation and a translation.
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

inline void hkVector4f::setRotatedDir(const hkRotationf& r, const hkVector4f& v)
{
    const __m128 v0 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 v1 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 v2 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 a = _mm_mul_ps(r.m_col0.m_quad, v0);
    const __m128 b = _mm_mul_ps(r.m_col1.m_quad, v1);
    const __m128 c = _mm_mul_ps(r.m_col2.m_quad, v2);
    m_quad = _mm_add_ps(_mm_add_ps(b, a), c);
}

inline void hkVector4f::setTransformedPos(const hkTransformf& t, const hkVector4f& v)
{
    hkVector4f rotated;
    rotated.setRotatedDir(t.m_rotation, v);
    m_quad = _mm_add_ps(rotated.m_quad, t.m_translation.m_quad);
}

// Havok's array: data, size, capacity and flags.
template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

// A reference-counted Havok object.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}

    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

// A path a point-to-path constraint follows.
class hkpParametricCurve : public hkReferencedObject {
};

// A path made of straight segments between points.
class hkpLinearParametricCurve : public hkpParametricCurve {
public:
    virtual void transformPoints(const hkTransformf& transformation);

    float m_smoothingFactor;
    bool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};

// Moves every point of the path by the transform.  src: PC_PDB_2019 0x141f751a0
void hkpLinearParametricCurve::transformPoints(const hkTransformf& transformation)
{
    const int numPoints = m_points.getSize();
    for (int i = 0; i < numPoints; i++)
    {
        m_points[i].setTransformedPos(transformation, m_points[i]);
    }
}
}   // namespace f4m_141f751a0

// @f4 0x141f753d0
namespace f4m_141f753d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f753d0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f753d0

// @f4 0x141f75420
namespace f4m_141f75420 {
// src: PC_PDB_2019 0x141f75420 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char DAT_142ea6a28[];

extern __m128 DAT_143828480;
extern __m128 DAT_143828650;
void* FUN_1418bb520(void* self, hkbNodeType);

class BSRootTwistModifier
{
public:
    BSRootTwistModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
    float m_rootTwistAngle;   // 58
    struct { uint8_t unk00; uint8_t pad01[0x3]; } m_twistType;   // 5C hkEnum<enum BSRootTwistModifier::SetTwistMethod,signed char>
    struct { __m128 unk00; __m128 unk10; __m128 unk20; } m_calculatedRotation;   // 60 hkQsTransformf
};

BSRootTwistModifier::BSRootTwistModifier()
{
    FUN_1418bb520(this, (hkbNodeType)0x79);
    unk50 = (uint8_t)0x1;
    m_rootTwistAngle = 0.0f;
    ((void**)this)[0] = (void*)DAT_142ea6a28;
    m_twistType.unk00 = 0;
    m_calculatedRotation.unk00 = _mm_setzero_ps();
    m_calculatedRotation.unk10 = DAT_143828650;
    m_calculatedRotation.unk20 = DAT_143828480;
}
}   // namespace f4m_141f75420

// @f4 0x141f75480
namespace f4m_141f75480 {
// src: PC_PDB_2019 0x141f75480

extern const __m128 DAT_143828650;
extern const __m128 DAT_143828480;

class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    uint8_t unk08[0x43 - 0x08];
    uint8_t m_type;
    uint8_t unk44[0x58 - 0x44];
};

// A translation, rotation and scale.
class hkQsTransformf {
public:
    void setIdentity()
    {
        m_translation = _mm_setzero_ps();
        m_rotation = DAT_143828650;
        m_scale = DAT_143828480;
    }

    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

class BSRootTwistModifier : public hkbNode {
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag aFlag);
    virtual ~BSRootTwistModifier();

    float m_rootTwistAngle;
    signed char m_twistType;
    hkQsTransformf m_calculatedRotation;
};

// Rebuilds the runtime state of a loaded modifier: the twist starts at identity.
BSRootTwistModifier::BSRootTwistModifier(hkFinishLoadedObjectFlag aFlag) : hkbNode(aFlag)
{
    m_calculatedRotation.setIdentity();
    if (aFlag.m_finishing)
        m_type = 0x79;
}
}   // namespace f4m_141f75480

// @f4 0x141f754e0
namespace f4m_141f754e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f759b0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f754e0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? FUN_141f759b0(mem, arg) : 0;
}
}   // namespace f4m_141f754e0

// @f4 0x141f759a0
namespace f4m_141f759a0 {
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
};


void FUN_141f759a0(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_141f759a0

// @f4 0x141f759b0
namespace f4m_141f759b0 {
void FUN_1418bb5a0(void* self, const void* source);

extern const uint8_t DAT_142def588[8];
extern const uint8_t DAT_142ea6a28[8];
extern const __m128 DAT_143828650;
extern const __m128 DAT_143828480;

class hkbModifier {
public:
	void* vtable;
	uint8_t data[72];
	uint8_t field50;
	uint8_t pad51[7];
	hkbModifier(const hkbModifier& other);
};

inline hkbModifier::hkbModifier(const hkbModifier& other)
{
	FUN_1418bb5a0(this, &other);
	vtable = (void*)DAT_142def588;
	field50 = other.field50;
	vtable = (void*)DAT_142ea6a28;
}

class BSRootTwistModifier : public hkbModifier {
public:
	BSRootTwistModifier(const BSRootTwistModifier& arCopy);
	float m_rootTwistAngle;
	int8_t m_twistType;
	uint8_t pad5D[3];
	__m128 m_calculatedRotation[3];
};

// src: PC_PDB_2019 0x141f759b0
BSRootTwistModifier::BSRootTwistModifier(const BSRootTwistModifier& arCopy)
	: hkbModifier((const hkbModifier&)arCopy)
{
	m_rootTwistAngle = arCopy.m_rootTwistAngle;
	m_twistType = arCopy.m_twistType;
	m_calculatedRotation[0] = _mm_setzero_ps();
	m_calculatedRotation[1] = DAT_143828650;
	m_calculatedRotation[2] = DAT_143828480;
}
}   // namespace f4m_141f759b0

// @f4 0x141f75a50
namespace f4m_141f75a50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f75a50(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f75a50

// @f4 0x141f75a80
namespace f4m_141f75a80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f75a80(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f75a80

// @f4 0x141f75ae0
namespace f4m_141f75ae0 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRootTwistModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRootTwistModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 144 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f75ae0

// @f4 0x141f75b40
namespace f4m_141f75b40 {
enum hkbNodeType { HKB_NODE_TYPE_BS_SPEED_SAMPLER = 0x7a };

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody0[0x30 - 8];
    uint64_t m_flags;                   // 0x30
    unsigned char nodeBody1[0x50 - 0x38];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: PC_PDB_2019 0x141f75b40
class BSSpeedSamplerModifier : public hkbModifier {
public:
    BSSpeedSamplerModifier();
private:
    int m_state;                // 0x58
    float m_direction;          // 0x5c
    float m_goalSpeed;          // 0x60
    float m_speedOut;           // 0x64
};

BSSpeedSamplerModifier::BSSpeedSamplerModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_SPEED_SAMPLER), m_state(-1), m_direction(0.0f), m_goalSpeed(0.0f), m_speedOut(0.0f)
{
    m_flags |= 2;
}
}   // namespace f4m_141f75b40

// @f4 0x141f75b90
namespace f4m_141f75b90 {
// The modifier's virtual table.  src: reasoned name
extern "C" char DAT_142ea6b08[];

// Initialises the base modifier.  src: reasoned name
extern "C" void FUN_1418bb890(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x28];
    unsigned long long m_u30; // 0x30
    char pad038[0x0b];
    unsigned char m_b43;      // 0x43
};

// Initialises the modifier.
// src: reasoned name
Self* FUN_141f75b90(Self* self, IntRef a2)
{
    FUN_1418bb890(self, a2.m_value);
    self->m_u30 |= 2;
    self->m_pVtbl = DAT_142ea6b08;
    if (a2.m_value != 0)
        self->m_b43 = 0x7a;
    return self;
}
}   // namespace f4m_141f75b90

// @f4 0x141f75bd0
namespace f4m_141f75bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f75ce0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f75bd0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? FUN_141f75ce0(mem, arg) : 0;
}
}   // namespace f4m_141f75bd0

// @f4 0x141f75c20
namespace f4m_141f75c20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (HK_THREAD_LOCAL on Windows: a TLS slot read with TlsGetValue)
template <class T>
class hkThreadLocalData
{
public:
	T getData() const { return (T)(__int64)TlsGetValue(m_slotID); }

	unsigned long m_slotID;
};

class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		void setTime() { m_time0 = (unsigned int)__rdtsc(); }

		unsigned int m_time0;
	};

	static hkMonitorStream& getInstance() { return *DAT_145b02f18.getData(); }

	bool memoryAvailable() const { return m_end < m_capacityMinus16; }

	void timerCommand(const char* name)
	{
		if (memoryAvailable())
		{
			TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
			h->m_commandAndMonitor = name;
			h->setTime();
			m_end = (char*)(h + 1);
		}
	}

	char* m_start;              // 00
	char* m_end;                // 08
	char* m_capacity;           // 10
	char* m_capacityMinus16;    // 18
};

class hkbContext;

// src: reasoned (game-side callback the behavior modifier asks for the sampled speed)
class BSSpeedSamplerCallback
{
public:
	virtual ~BSSpeedSamplerCallback();
	virtual float GetSpeed(const hkbContext& arContext, int aiState, float afDirection, float afGoalSpeed);
};

// the registered speed sampler callback
extern BSSpeedSamplerCallback* DAT_146577420;

// src: Havok (hkbNode, layout reduced to its size)
class hkbModifier
{
public:
	virtual ~hkbModifier();
	virtual void update(const hkbContext& arContext, float afTimestep);

	char m_nodeData[0x50];
};

// src: PC_PDB_2019 0x141f75c20
class BSSpeedSamplerModifier : public hkbModifier
{
public:
	virtual void update(const hkbContext& arContext, float afTimestep);

	int m_state;            // 58
	float m_direction;      // 5c
	float m_goalSpeed;      // 60
	float m_speedOut;       // 64
};

// src: PC_PDB_2019 0x141f75c20
void BSSpeedSamplerModifier::update(const hkbContext& arContext, float afTimestep)
{
	hkMonitorStream::getInstance().timerCommand("TtBSSpeedSamplerModifier");
	float fSpeed = m_goalSpeed;
	if (DAT_146577420)
		fSpeed = DAT_146577420->GetSpeed(arContext, m_state, m_direction, fSpeed);
	m_speedOut = fSpeed;
	hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace f4m_141f75c20

// @f4 0x141f75ce0
namespace f4m_141f75ce0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

extern void* DAT_142def588[];
extern void* DAT_142ea6b08[];
void FUN_1418bb5a0();

Object* FUN_141f75ce0(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea6b08;
	apThis->u58 = apArg1->u58;
	apThis->u5c = apArg1->u5c;
	apThis->u60 = apArg1->u60;
	unsigned int v0 = apArg1->u64;
	apThis->u30 = apThis->u30 | 2;
	apThis->u64 = v0;
	return apThis;
}
}   // namespace f4m_141f75ce0

// @f4 0x141f75d50
namespace f4m_141f75d50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f75d50(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f75d50

// @f4 0x141f75d80
namespace f4m_141f75d80 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

struct AllocatedBlock
{
    const void* vtable;
    uint16_t allocationFlags;
    uint16_t allocationSize;
};

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
};

void FUN_141f75d80(AllocatedBlock* block, size_t fallbackSize)
{
    const uint16_t size = block->allocationSize;
    if (size != 0xffffu)
        fallbackSize = size;
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
    return router->heap->BlockFree(block, static_cast<int32_t>(fallbackSize));
}
}   // namespace f4m_141f75d80

// @f4 0x141f75dd0
namespace f4m_141f75dd0 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSSpeedSamplerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSSpeedSamplerModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f75dd0

// @f4 0x141f75e30
namespace f4m_141f75e30 {
class ValueProvider {
public:
    virtual ~ValueProvider();
    virtual float GetValue(void* object, uint32_t id, float value, float defaultValue);
};

extern ValueProvider* DAT_146577420;

// Asks the installed provider for the value, or returns the default when none is installed.
float FUN_141f75e30(void* object, uint32_t id, float value, float defaultValue)
{
    if (DAT_146577420)
        return DAT_146577420->GetValue(object, id, value, defaultValue);
    return defaultValue;
}
}   // namespace f4m_141f75e30

// @f4 0x141f75e70
namespace f4m_141f75e70 {
// src: PC_PDB_2019 0x141f75e70
// Stand-ins for Havok behavior types (not present in the shared headers).

enum hkbNodeType {
    HKB_NODE_TYPE_TIMER_MODIFIER = 0x7b
};

class hkbNode {
public:
    hkbNode(hkbNodeType type);
    virtual void getChildren();

    char m_nodeReserved0[0x28];       // 0x08
    unsigned long long m_flags;       // 0x30
    char m_nodeReserved1[0x18];       // 0x38
    bool m_enabled;                   // 0x50
    char m_nodeReserved2[7];          // 0x51
};

class hkbEventProperty {
public:
    int m_id;                         // 0x00
    char m_eventReserved[4];          // 0x04
    void* m_payload;                  // 0x08
};

inline void setFlags(unsigned long long& flags)
{
    flags |= 2;
}

inline void initEvent(hkbEventProperty& event)
{
    event.m_id = -1;
    event.m_payload = nullptr;
}

class BSTimerModifier : public hkbNode {
public:
    BSTimerModifier();                // src: PC_PDB_2019 0x141f75e70
    virtual void getChildren();

    float m_alarmTimeSeconds;         // 0x58
    hkbEventProperty m_alarmEvent;    // 0x60
    bool m_resetAlarm;                // 0x70
    char m_reserved[3];               // 0x71
    float m_secondsElapsed;           // 0x74
};

BSTimerModifier::BSTimerModifier()
    : hkbNode(HKB_NODE_TYPE_TIMER_MODIFIER)
{
    m_enabled = true;
    m_alarmTimeSeconds = 0.0f;
    initEvent(m_alarmEvent);
    m_resetAlarm = false;
    setFlags(m_flags);
    m_secondsElapsed = 0.0f;
}
}   // namespace f4m_141f75e70

// @f4 0x141f75ec0
namespace f4m_141f75ec0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class BSTimerModifier : public hkbModifier
{
public:
    BSTimerModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141f75ec0
BSTimerModifier::BSTimerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    m_flags |= 2;
    if (flag.m_finishing)
    {
        m_flagsByte = 0x7b;
    }
}
}   // namespace f4m_141f75ec0

// @f4 0x141f75f00
namespace f4m_141f75f00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f76040(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f75f00(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x78);
    return mem ? FUN_141f76040(mem, arg) : 0;
}
}   // namespace f4m_141f75f00

// @f4 0x141f75f50
namespace f4m_141f75f50 {
struct Obj {
    char m_pad_0x0[0x74];
    int m_value;
};

void FUN_141f75f50(Obj* self) { self->m_value = 0; }
}   // namespace f4m_141f75f50

// @f4 0x141f75f60
namespace f4m_141f75f60 {
struct Listener_141f75f60
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual uint32_t GetId();
};

struct Behavior_141f75f60
{
    char pad00[0xf0];
    Listener_141f75f60* listener;     // 0xf0
};

template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
};

class hkbEvent;

class hkbEventQueue : public hkQueue<hkbEvent>
{
};

struct Character_141f75f60
{
    char pad00[0xb8];
    hkbEventQueue* eventQueue;      // 0xb8
};

class hkbContext
{
public:
    Character_141f75f60* m_character;     // 0x00
    void* m_rootBehavior;                 // 0x08
    Behavior_141f75f60* m_behavior;       // 0x10
    void* m_nodeToIndexMap;               // 0x18
    hkbEventQueue* m_eventQueue;        // 0x20
};

class hkbEvent
{
public:
    uint32_t id;                      // 0x00
    char pad04[4];
    void* payload;                    // 0x08
    void* sender;                     // 0x10
};



class hkbModifier
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void update(const hkbContext& context, float timestep);

    char pad08[0x50];
};

class BSTimerModifier : public hkbModifier
{
public:
    virtual void update(const hkbContext& context, float timestep);

    float m_alarmTimeSeconds;             // 0x58
    char pad5c[4];
    uint32_t m_alarmEventId;              // 0x60
    char pad64[4];
    void* m_alarmEventPayload;            // 0x68
    uint8_t m_resetAlarm;                 // 0x70
    char pad71[3];
    float m_secondsElapsed;               // 0x74
};

// src: PC_PDB_2019 0x141f75f60
void BSTimerModifier::update(const hkbContext& context, float timestep)
{
    float newTime = m_secondsElapsed + timestep;
    if (m_secondsElapsed <= m_alarmTimeSeconds && !(m_alarmTimeSeconds >= newTime))
    {
        if (m_alarmEventId != 0xffffffff)
        {
            Listener_141f75f60* listener = context.m_behavior->listener;
            hkbEventQueue* queue = context.m_eventQueue;
            if (!queue)
                queue = context.m_character->eventQueue;
            hkbEvent event;
            event.id = m_alarmEventId;
            event.payload = m_alarmEventPayload;
            event.sender = this;
            if (listener)
                event.id = listener->GetId();
            queue->enqueue(event);
        }
        if (m_resetAlarm)
            newTime = 0.0f;
    }
    m_secondsElapsed = newTime;
}
}   // namespace f4m_141f75f60
