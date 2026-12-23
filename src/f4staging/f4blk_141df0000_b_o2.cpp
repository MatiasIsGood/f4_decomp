// src/f4staging/f4blk_141df0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141dfb0b0
namespace f4m_141dfb0b0 {
void FUN_141f82dc0();

void FUN_141dfb0b0(void)
{
    FUN_141f82dc0();
    return;
}
}   // namespace f4m_141dfb0b0

// @f4 0x141dfb0c0
namespace f4m_141dfb0c0 {
extern char DAT_146571a40;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dfb0c0() const;
};

const void* BGSProcedureRangeExecState::FUN_141dfb0c0() const
{
    return &DAT_146571a40;
}
}   // namespace f4m_141dfb0c0

// @f4 0x141dfb0d0
namespace f4m_141dfb0d0 {
extern void* DAT_142e880c8[]; // ??_7hclConvexHeightFieldShape@@6B@

// src: RTTI (hclConvexHeightFieldShape, finished in place after loading: the type and the vtable)
struct hclConvexHeightFieldShape_141dfb0d0
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void FUN_141dfb0d0(hclConvexHeightFieldShape_141dfb0d0* shape)
{
    if (shape)
    {
        shape->type = 5;
        shape->vtable = DAT_142e880c8;
    }
}
}   // namespace f4m_141dfb0d0

// @f4 0x141dfb0f0
namespace f4m_141dfb0f0 {
// Tail call through the object's vtable: the first virtual slot is invoked
// with a single zeroed integer argument.  src: instruction bytes at 0x141dfb0f0
struct DispatchHost {
    virtual void primary(int arg);

    void FUN_141dfb0f0();
};

void DispatchHost::FUN_141dfb0f0() {
    primary(0);
}
}   // namespace f4m_141dfb0f0

// @f4 0x141dfb100
namespace f4m_141dfb100 {
// src: reasoned name

extern unsigned char DAT_142e880c8[];

void* FUN_141dfb100()
{
    return DAT_142e880c8;
}
}   // namespace f4m_141dfb100

// @f4 0x141dfb110
namespace f4m_141dfb110 {
// src: RTTI
class hclShape
{
public:
    hclShape(int32_t t) : type(t) {}
    virtual ~hclShape();

    uint64_t unk08;
    int32_t  type; // 0x10
};

// src: RTTI
class hclConvexHeightFieldShape : public hclShape
{
public:
    hclConvexHeightFieldShape();
    virtual ~hclConvexHeightFieldShape();
};

// Constructor: shape type 5.
hclConvexHeightFieldShape::hclConvexHeightFieldShape() : hclShape(5)
{
}
}   // namespace f4m_141dfb110

// @f4 0x141dfb130
namespace f4m_141dfb130 {
void* FUN_141dfb130(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141dfb130

// @f4 0x141dfb140
namespace f4m_141dfb140 {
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
void FUN_141dfb140(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfb140

// @f4 0x141dfb190
namespace f4m_141dfb190 {
void FUN_141f83ce0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexHeightFieldShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexHeightFieldShape(void* object, uint32_t flags) {
    FUN_141f83ce0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfb190

// @f4 0x141dfb1f0
namespace f4m_141dfb1f0 {
void FUN_141f83e50();

void FUN_141dfb1f0(void)
{
    FUN_141f83e50();
    return;
}
}   // namespace f4m_141dfb1f0

// @f4 0x141dfb200
namespace f4m_141dfb200 {
void FUN_141f83f30();

void FUN_141dfb200(void)
{
    FUN_141f83f30();
    return;
}
}   // namespace f4m_141dfb200

// @f4 0x141dfb210
namespace f4m_141dfb210 {
void FUN_141f83ec0();

void FUN_141dfb210(void)
{
    FUN_141f83ec0();
    return;
}
}   // namespace f4m_141dfb210

// @f4 0x141dfb220
namespace f4m_141dfb220 {
extern char DAT_146571ac0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dfb220() const;
};

const void* BGSProcedureRangeExecState::FUN_141dfb220() const
{
    return &DAT_146571ac0;
}
}   // namespace f4m_141dfb220

// @f4 0x141dfb230
namespace f4m_141dfb230 {
extern void* DAT_142e882f8[]; // ??_7hclConvexPlanesShape@@6B@

// src: RTTI (hclConvexPlanesShape, finished in place after loading: the type and the vtable)
struct hclConvexPlanesShape_141dfb230
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void FUN_141dfb230(hclConvexPlanesShape_141dfb230* shape)
{
    if (shape)
    {
        shape->type = 0xb;
        shape->vtable = DAT_142e882f8;
    }
}
}   // namespace f4m_141dfb230

// @f4 0x141dfb250
namespace f4m_141dfb250 {
struct Object_141dfb250
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141dfb250();
};

// Calls virtual function 0 with 0.
void Object_141dfb250::FUN_141dfb250()
{
    Call(0);
}
}   // namespace f4m_141dfb250

// @f4 0x141dfb260
namespace f4m_141dfb260 {
// src: reasoned name

extern unsigned char DAT_142e882f8[];

void* FUN_141dfb260()
{
    return DAT_142e882f8;
}
}   // namespace f4m_141dfb260

// @f4 0x141dfb270
namespace f4m_141dfb270 {
// The hclConvexPlanesShape vtable.  src: RTTI (??_7hclConvexPlanesShape@@6B@)
extern "C" uint8_t DAT_142e882f8[];

// The convex planes shape object being initialised.  src: reasoned name
struct ConvexPlanesShape
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[8];
    int32_t m_iTypeTag;   // 0x10
};

// src: reasoned name — sets the shape up as type 0xb.
ConvexPlanesShape* FUN_141dfb270(ConvexPlanesShape* self)
{
    self->m_pVtable = DAT_142e882f8;
    self->m_iTypeTag = 0xb;
    return self;
}
}   // namespace f4m_141dfb270

// @f4 0x141dfb290
namespace f4m_141dfb290 {
void* FUN_141dfb290(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141dfb290

// @f4 0x141dfb2a0
namespace f4m_141dfb2a0 {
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
void FUN_141dfb2a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfb2a0

// @f4 0x141dfb2f0
namespace f4m_141dfb2f0 {
void FUN_141f84c60(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexPlanesShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexPlanesShape(void* object, uint32_t flags) {
    FUN_141f84c60(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 224 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfb2f0

// @f4 0x141dfb350
namespace f4m_141dfb350 {
void FUN_141f84f10();

void FUN_141dfb350(void)
{
    FUN_141f84f10();
    return;
}
}   // namespace f4m_141dfb350

// @f4 0x141dfb360
namespace f4m_141dfb360 {
// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void FUN_141f84f80(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void FUN_141dfb4d0(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    FUN_141f84f80(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    FUN_141f84f80(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    FUN_141f84f80(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    FUN_141f84f80(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace f4m_141dfb360

// @f4 0x141dfb4d0
namespace f4m_141dfb4d0 {
// Forward declarations of Havok types (not in shared headers)
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;
};

// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void FUN_141f84f80(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void FUN_141dfb4d0(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    FUN_141f84f80(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    FUN_141f84f80(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    FUN_141f84f80(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    FUN_141f84f80(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace f4m_141dfb4d0

// @f4 0x141dfb640
namespace f4m_141dfb640 {
void FUN_141f84f80();

void FUN_141dfb640(void)
{
    FUN_141f84f80();
    return;
}
}   // namespace f4m_141dfb640

// @f4 0x141dfb650
namespace f4m_141dfb650 {
extern char DAT_146571b40;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dfb650() const;
};

const void* BGSProcedureRangeExecState::FUN_141dfb650() const
{
    return &DAT_146571b40;
}
}   // namespace f4m_141dfb650

// @f4 0x141dfb6a0
namespace f4m_141dfb6a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfb6a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfb6a0

// @f4 0x141dfb6b0
namespace f4m_141dfb6b0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e88458[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfb6b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dfb6b0()
{
    ConstraintSet141dfb6b0 object;
    object.vftable = DAT_142e858f8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e88458;
}
}   // namespace f4m_141dfb6b0

// @f4 0x141dfb6e0
namespace f4m_141dfb6e0 {
// The default constructor of hclCopyVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfb6e0 {
    NameString_141dfb6e0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfb6e0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCopyVerticesOperator : public hclOperator {
public:
    hclCopyVerticesOperator();
    virtual ~hclCopyVerticesOperator();
};

hclCopyVerticesOperator::hclCopyVerticesOperator()
{
    type = 4;
}
}   // namespace f4m_141dfb6e0

// @f4 0x141dfb720
namespace f4m_141dfb720 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e858f8[];
void FUN_1414b01c0(void* apThis);
extern void* DAT_142c4a7c0[];

void FUN_141dfb720(Object* apThis)
{
	apThis->pVtable = DAT_142e858f8;
	FUN_1414b01c0(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141dfb720

// @f4 0x141dfb760
namespace f4m_141dfb760 {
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
void FUN_141dfb760(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfb760

// @f4 0x141dfb7b0
namespace f4m_141dfb7b0 {
struct Object;
struct Result1;
class Type2_58;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	Member10_Object k10;
};

struct Result1
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int DAT_145b02960;
extern void* DAT_142e858f8[];
extern void* DAT_142c4a7c0[];
void FUN_1414b01c0(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* FUN_141dfb7b0(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142e858f8;
	FUN_1414b01c0(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x38;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(DAT_145b02960);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141dfb7b0

// @f4 0x141dfb880
namespace f4m_141dfb880 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfb880(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfb880

// @f4 0x141dfb890
namespace f4m_141dfb890 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e885b8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfb890 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dfb890()
{
    ConstraintSet141dfb890 object;
    object.vftable = DAT_142e858f8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e885b8;
}
}   // namespace f4m_141dfb890

// @f4 0x141dfb8c0
namespace f4m_141dfb8c0 {
// Trivial out-of-line constructor shared by the operator class hierarchy.
extern "C" void FUN_1414b01b0(void* object);

// Secondary base occupying offset 0x10 of an operator object.
struct OperatorStorage {
    OperatorStorage() { FUN_1414b01b0(this); }
    uint64_t m_storage;
};

// Common operator base.  src: RTTI
struct hclOperator {
    virtual ~hclOperator();
    uint64_t m_operand;
};

// hclGatherAllVerticesOperator constructor.  src: RTTI (class vtable name)
struct hclGatherAllVerticesOperator : hclOperator, OperatorStorage {
    hclGatherAllVerticesOperator();
    int m_type;
};

hclGatherAllVerticesOperator::hclGatherAllVerticesOperator() : m_type(2) {}
}   // namespace f4m_141dfb8c0

// @f4 0x141dfb990
namespace f4m_141dfb990 {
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
void FUN_141dfb990(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfb990

// @f4 0x141dfb9e0
namespace f4m_141dfb9e0 {
void FUN_141dfb900(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclGatherAllVerticesOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclGatherAllVerticesOperator(void* object, uint32_t flags) {
    FUN_141dfb900(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfb9e0

// @f4 0x141dfba60
namespace f4m_141dfba60 {
// Does nothing (an empty override or callback).
void FUN_141dfba60()
{
}
}   // namespace f4m_141dfba60

// @f4 0x141dfbab0
namespace f4m_141dfbab0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfbab0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfbab0

// @f4 0x141dfbac0
namespace f4m_141dfbac0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e88738[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfbac0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dfbac0()
{
    ConstraintSet141dfbac0 object;
    object.vftable = DAT_142e858f8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e88738;
}
}   // namespace f4m_141dfbac0

// @f4 0x141dfbb20
namespace f4m_141dfbb20 {
struct OperatorName;
OperatorName* FUN_1414b01b0(OperatorName* name);

struct OperatorName
{
    const char* text;

    OperatorName()
    {
        FUN_1414b01b0(this);
    }
};

class hclOperator
{
public:
    virtual ~hclOperator();

protected:
    uint32_t referenceState;
    OperatorName name;
    uint32_t operatorType;

    hclOperator() {}
};

class hclGatherSomeVerticesOperator : public hclOperator
{
public:
    hclGatherSomeVerticesOperator()
    {
        operatorType = 3;
    }

    hclGatherSomeVerticesOperator* FUN_141dfbb20();
};

hclGatherSomeVerticesOperator* hclGatherSomeVerticesOperator::FUN_141dfbb20()
{
    this->hclGatherSomeVerticesOperator::hclGatherSomeVerticesOperator();
    return this;
}
}   // namespace f4m_141dfbb20

// @f4 0x141dfbb60
namespace f4m_141dfbb60 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dfbb60(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfbb60

// @f4 0x141dfbbd0
namespace f4m_141dfbbd0 {
// Havok's memory allocator interface.  src: RTTI; layout: Havok SDK
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// The allocator Havok containers use (hkContainerHeapAllocator::s_alloc).  src: Havok SDK
extern hkMemoryAllocator DAT_14382a4d0;

// Returns a container buffer to the container allocator.  src: Havok SDK (hkContainerHeapAllocator)
inline void FreeBuffer(void* p, int numBytes) throw()
{
    hkMemoryAllocator* allocator = &DAT_14382a4d0;
    allocator->bufFree(p, numBytes);
}

// A Havok dynamic array; capacity's top bit means the buffer is not owned.  src: Havok SDK
template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            FreeBuffer(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr;
void FUN_1414b01c0(hkStringPtr* string) throw();

// A string pointer whose low bit marks ownership.  src: Havok SDK
struct hkStringPtr {
    const char* m_stringAndFlag;
    ~hkStringPtr() throw() { FUN_1414b01c0(this); }
};

// src: RTTI; layout: Havok SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A cloth operator.  src: RTTI; layout: Havok SDK
class hclOperator : public hkBaseObject {
public:
    virtual ~hclOperator() throw() {}

    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    hkStringPtr m_name;
    uint32_t m_operatorID;
};

// src: RTTI
class hclGatherSomeVerticesOperator : public hclOperator {
public:
    virtual ~hclGatherSomeVerticesOperator() throw();

    hkArray<uint32_t> m_entries;
};

hclGatherSomeVerticesOperator::~hclGatherSomeVerticesOperator() throw()
{
}
}   // namespace f4m_141dfbbd0

// @f4 0x141dfbc60
namespace f4m_141dfbc60 {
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
void FUN_141dfbc60(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfbc60

// @f4 0x141dfbcb0
namespace f4m_141dfbcb0 {
void FUN_141dfbbd0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclGatherSomeVerticesOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclGatherSomeVerticesOperator(void* object, uint32_t flags) {
    FUN_141dfbbd0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfbcb0

// @f4 0x141dfbd10
namespace f4m_141dfbd10 {
typedef float Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141dfbd10(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141dfbd10(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dfbd10

// @f4 0x141dfbd80
namespace f4m_141dfbd80 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141dfbd80(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfbd80

// @f4 0x141dfbe40
namespace f4m_141dfbe40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dfbe40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfbe40

// @f4 0x141dfbea0
namespace f4m_141dfbea0 {
// The default constructor of hclInputConvertOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (14).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfbea0 {
    NameString_141dfbea0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfbea0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator();
    virtual ~hclInputConvertOperator();
};

hclInputConvertOperator::hclInputConvertOperator()
{
    type = 14;
}
}   // namespace f4m_141dfbea0

// @f4 0x141dfbf00
namespace f4m_141dfbf00 {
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
void FUN_141dfbf00(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfbf00

// @f4 0x141dfbf50
namespace f4m_141dfbf50 {
void FUN_141ec0810(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclInputConvertOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclInputConvertOperator(void* object, uint32_t flags) {
    FUN_141ec0810(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 88 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfbf50

// @f4 0x141dfbfd0
namespace f4m_141dfbfd0 {
// Does nothing (an empty override or callback).
void FUN_141dfbfd0()
{
}
}   // namespace f4m_141dfbfd0

// @f4 0x141dfbfe0
namespace f4m_141dfbfe0 {
struct Sub10 { int unk00; int unk04; }; // +0x10 subobject
extern "C" void FUN_1414b01b0(Sub10* p);

// hclConstraintSet: Havok constraint container base (// src: RTTI ??_R0?AVhclConstraintSet@@@8)
struct hclConstraintSet
{
    virtual void vf();
    int unk08;
    int unk0c;
    Sub10 sub10; // +0x10
    hclConstraintSet() { FUN_1414b01b0(&sub10); }
};

// hclLocalRangeConstraintSet: local-range constraint set (// src: RTTI ??_R0?AVhclLocalRangeConstraintSet@@@8)
struct hclLocalRangeConstraintSet : hclConstraintSet
{
    int field18; // +0x18
    hclLocalRangeConstraintSet() : field18(5) {}
};

void FUN_141dfbfe0(hclLocalRangeConstraintSet* p)
{
    if (p)
        new (p) hclLocalRangeConstraintSet();
}
}   // namespace f4m_141dfbfe0
