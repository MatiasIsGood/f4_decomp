// src/f4staging/f4blk_141df0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dff020
namespace f4m_141dff020 {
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
void FUN_141dff020(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dff020

// @f4 0x141dff070
namespace f4m_141dff070 {
void FUN_141e91720(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceSkinPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceSkinPNTOperator(void* object, uint32_t flags) {
    FUN_141e91720(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 192 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dff070

// @f4 0x141dff120
namespace f4m_141dff120 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dff120(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dff120

// @f4 0x141dff160
namespace f4m_141dff160 {
// The default constructor of hclObjectSpaceSkinPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (22).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff160 {
    NameString_141dff160() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dff160   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator();
    virtual ~hclObjectSpaceSkinPOperator();
};

hclObjectSpaceSkinPOperator::hclObjectSpaceSkinPOperator()
{
    type = 22;
}
}   // namespace f4m_141dff160

// @f4 0x141dff1b0
namespace f4m_141dff1b0 {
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
void FUN_141dff1b0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dff1b0

// @f4 0x141dff200
namespace f4m_141dff200 {
extern void FUN_141e847e0(void* object);
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// src: reasoned name; deletes a sized object through the thread-local memory router.
void* DeleteThreadAllocatedSizedObject(void* object, unsigned int flags)
{
    FUN_141e847e0(object);
    if (flags & 1) {
        unsigned short recordedSize = *reinterpret_cast<unsigned short*>(static_cast<char*>(object) + 0xa);
        unsigned int size = 0xc0;
        if (recordedSize != 0xffff)
            size = recordedSize;
        void* router = TlsGetValue(DAT_145b02960);
        void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
        void** vtable = *static_cast<void***>(allocator);
        typedef void (*FreeSized)(void*, void*, unsigned int);
        ((FreeSized)vtable[2])(allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dff200

// @f4 0x141dff2b0
namespace f4m_141dff2b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dff2b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dff2b0

// @f4 0x141dff2f0
namespace f4m_141dff2f0 {
// The default constructor of hclOutputConvertOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff2f0 {
    NameString_141dff2f0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dff2f0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator();
    virtual ~hclOutputConvertOperator();
};

hclOutputConvertOperator::hclOutputConvertOperator()
{
    type = 15;
}
}   // namespace f4m_141dff2f0

// @f4 0x141dff340
namespace f4m_141dff340 {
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
void FUN_141dff340(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dff340

// @f4 0x141dff390
namespace f4m_141dff390 {
void FUN_141ec0fe0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclOutputConvertOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclOutputConvertOperator(void* object, uint32_t flags) {
    FUN_141ec0fe0(object);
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
}   // namespace f4m_141dff390

// @f4 0x141dff400
namespace f4m_141dff400 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141dff400;

struct Object_141dff400
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142e8a5c8[];

void FUN_141dff400(Object_141dff400* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m10 = 1;
        apArg1->m0 = DAT_142e8a5c8;
    }
}
}   // namespace f4m_141dff400

// @f4 0x141dff420
namespace f4m_141dff420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dff420(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dff420

// @f4 0x141dff430
namespace f4m_141dff430 {
// src: reasoned name

extern unsigned char DAT_142e8a5c8[];

void* FUN_141dff430()
{
    return DAT_142e8a5c8;
}
}   // namespace f4m_141dff430

// @f4 0x141dff440
namespace f4m_141dff440 {
// src: RTTI — the executable's vtable symbol ??_7hclPlaneShape@@6B@
class hclPlaneShape {
public:
    virtual void update() {}
    uint64_t field8;
    uint32_t field10;

    hclPlaneShape() : field10(1) {}
};

void* FUN_141dff440(void* p) {
    hclPlaneShape* s = static_cast<hclPlaneShape*>(p);
    s->hclPlaneShape::hclPlaneShape();
    return s;
}
}   // namespace f4m_141dff440

// @f4 0x141dff460
namespace f4m_141dff460 {
extern void* DAT_142c4a7c0[];

void FUN_141dff460(void** apObject)
{
	*apObject = DAT_142c4a7c0;
}
}   // namespace f4m_141dff460

// @f4 0x141dff470
namespace f4m_141dff470 {
void* FUN_141dff470(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141dff470

// @f4 0x141dff480
namespace f4m_141dff480 {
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
void FUN_141dff480(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dff480

// @f4 0x141dff4d0
namespace f4m_141dff4d0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

struct PhysicsObject : hkBaseObject
{
    uint16_t referenceCount;
    uint16_t allocationSize;
    uint32_t unknown0c;
    std::aligned_storage<0x20, 8>::type objectData;
};

struct PhysicsAllocator
{
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Free(void* object, uint32_t size);
};

struct MemoryRouter
{
    std::aligned_storage<0x58, 8>::type routerData;
    PhysicsAllocator* heap;
};

extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);

PhysicsObject* FUN_141dff4d0(PhysicsObject* object, uint32_t flags)
{
    object->hkBaseObject::~hkBaseObject();
    if (flags & 1)
    {
        const uint16_t storedSize = object->allocationSize;
        const uint32_t size = storedSize == 0xffff ? sizeof(PhysicsObject) : storedSize;
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->Free(object, size);
    }
    return object;
}
}   // namespace f4m_141dff4d0

// @f4 0x141dffa90
namespace f4m_141dffa90 {
struct Object
{
    uint8_t unknown000[0x20];
    __m128 unknown020;
};

void FUN_141dffa90(Object* object, const __m128* point, void* contextA, void* contextB, float* projected, float* normal, float* distance)
{
    __m128 product = _mm_mul_ps(*point, object->unknown020);
    __m128 unpacked = _mm_unpackhi_ps(product, object->unknown020);
    __m128 partial = _mm_shuffle_ps(product, unpacked, 0xc4);
    __m128 swapped = _mm_shuffle_ps(partial, partial, 0x4e);
    __m128 pairSum = _mm_add_ps(swapped, partial);
    __m128 pairs = _mm_shuffle_ps(pairSum, pairSum, 0xb1);
    __m128 dot = _mm_add_ps(pairs, pairSum);
    _mm_store_ps(distance, dot);
    __m128 plane = object->unknown020;
    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(normal, plane);
    __m128 negated = _mm_sub_ps(zero, _mm_load_ps(distance));
    __m128 scaled = _mm_mul_ps(negated, plane);
    __m128 result = _mm_add_ps(scaled, *point);
    _mm_store_ps(projected, result);
}
}   // namespace f4m_141dffa90

// @f4 0x141dffaf0
namespace f4m_141dffaf0 {
extern char DAT_146572740;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dffaf0() const;
};

const void* BGSProcedureRangeExecState::FUN_141dffaf0() const
{
    return &DAT_146572740;
}
}   // namespace f4m_141dffaf0

// @f4 0x141dffb00
namespace f4m_141dffb00 {
extern char DAT_146572830;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dffb00() const;
};

const void* BGSProcedureRangeExecState::FUN_141dffb00() const
{
    return &DAT_146572830;
}
}   // namespace f4m_141dffb00

// @f4 0x141dffb10
namespace f4m_141dffb10 {
extern char DAT_1465727e0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dffb10() const;
};

const void* BGSProcedureRangeExecState::FUN_141dffb10() const
{
    return &DAT_1465727e0;
}
}   // namespace f4m_141dffb10

// @f4 0x141dffb20
namespace f4m_141dffb20 {
extern char DAT_146572790;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dffb20() const;
};

const void* BGSProcedureRangeExecState::FUN_141dffb20() const
{
    return &DAT_146572790;
}
}   // namespace f4m_141dffb20

// @f4 0x141dffb30
namespace f4m_141dffb30 {
extern char DAT_146572880;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141dffb30() const;
};

const void* BGSProcedureRangeExecState::FUN_141dffb30() const
{
    return &DAT_146572880;
}
}   // namespace f4m_141dffb30

// @f4 0x141dffb40
namespace f4m_141dffb40 {
extern "C" void* DAT_142e868c8;
extern "C" void* DAT_142e8a830;
extern "C" void FUN_1414b01b0(void* self);

extern "C" void FUN_141dffb40(void* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e868c8;
    FUN_1414b01b0(p + 0x10);
    *reinterpret_cast<void**>(p) = &DAT_142e8a830;
}
}   // namespace f4m_141dffb40

// @f4 0x141dffb80
namespace f4m_141dffb80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dffb80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dffb80

// @f4 0x141dffb90
namespace f4m_141dffb90 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e868c8[];
extern const void* const DAT_142e8a830[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dffb90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x50];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dffb90()
{
    ConstraintSet141dffb90 object;
    object.vftable = DAT_142e868c8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e8a830;
}
}   // namespace f4m_141dffb90

// @f4 0x141dffbc0
namespace f4m_141dffbc0 {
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
extern void* DAT_142e868c8[];
void FUN_1414b01b0(void* apThis);
extern void* DAT_142e8a830[];

Object* FUN_141dffbc0(Object* apThis)
{
	apThis->pVtable = DAT_142e868c8;
	FUN_1414b01b0(&apThis->k10);
	apThis->pVtable = DAT_142e8a830;
	return apThis;
}
}   // namespace f4m_141dffbc0

// @f4 0x141dffbf0
namespace f4m_141dffbf0 {
// vftable of hkBaseObject.  src: RTTI
extern const void* const DAT_142c4a7c0[];

// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dffbf0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A Havok object with a member at +0x10 and an hkArray<hkUint16> at +0x48.
struct HavokObject141dffbf0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char member[0x38];           // 10
    uint16_t* indices;           // 48
    int32_t indexCount;          // 50
    int32_t indexCapacity;       // 54

    void FUN_141dffbf0();
};
// Destructor of the member at +0x10.
void FUN_1414b01c0(void* member);

// Destructor: free the index array, destroy the member, then become an hkBaseObject.
void HavokObject141dffbf0::FUN_141dffbf0()
{
    indexCount = 0;
    if (indexCapacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dffbf0*>(DAT_14382a4d0)->BufFree(indices, (indexCapacity & 0x3fffffff) * static_cast<int32_t>(sizeof(uint16_t)));
    }
    indices = NULL;
    indexCapacity = static_cast<int32_t>(0x80000000);
    FUN_1414b01c0(member);
    vftable = DAT_142c4a7c0;
}
}   // namespace f4m_141dffbf0

// @f4 0x141dffc60
namespace f4m_141dffc60 {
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
void FUN_141dffc60(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dffc60

// @f4 0x141dffcb0
namespace f4m_141dffcb0 {
// Reference: saved FNV hkxmaterialeffectclass.cpp ClearAndNotify; local task-0851 allocator/TLS helpers. Target final vtable is RTTI hkBaseObject.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator DAT_14382a4d0;
struct Array {unsigned short* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*2);data=0;capacity=0x80000000;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void slot1();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
struct Member {void* field0;void FUN_1414b01c0();};
extern const unsigned char DAT_142c4a7c0[];
struct Owner {const void* vtable;unsigned short field8,size;unsigned fieldc;Member member;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
Array array;Owner* FUN_141dffcb0(unsigned);};
Owner* Owner::FUN_141dffcb0(unsigned flags){array.Clear(&DAT_14382a4d0);member.FUN_1414b01c0();vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x60:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141dffcb0

// @f4 0x141dffd70
namespace f4m_141dffd70 {
extern const void* DAT_142e868c8[];
extern const void* DAT_142e8a998[];

struct ShadowBufferDefinitionStorage
{
    const void* vtable;
    unsigned __int64 referenceState;
    void* name;
};

extern void FUN_1414b01b0(void* name);

// src: RTTI hclBufferDefinition and hclShadowBufferDefinition vtables; reasoned initialization name.
void InitializeShadowBufferDefinition(ShadowBufferDefinitionStorage* definition)
{
    if (definition) {
        definition->vtable = DAT_142e868c8;
        FUN_1414b01b0(&definition->name);
        definition->vtable = DAT_142e8a998;
    }
}
}   // namespace f4m_141dffd70

// @f4 0x141dffdb0
namespace f4m_141dffdb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141dffdb0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dffdb0

// @f4 0x141dffdc0
namespace f4m_141dffdc0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e868c8[];
extern const void* const DAT_142e8a998[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dffdc0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x50];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141dffdc0()
{
    ConstraintSet141dffdc0 object;
    object.vftable = DAT_142e868c8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e8a998;
}
}   // namespace f4m_141dffdc0

// @f4 0x141dffdf0
namespace f4m_141dffdf0 {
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
extern void* DAT_142e868c8[];
void FUN_1414b01b0(void* apThis);
extern void* DAT_142e8a998[];

Object* FUN_141dffdf0(Object* apThis)
{
	apThis->pVtable = DAT_142e868c8;
	FUN_1414b01b0(&apThis->k10);
	apThis->pVtable = DAT_142e8a998;
	return apThis;
}
}   // namespace f4m_141dffdf0

// @f4 0x141dffe20
namespace f4m_141dffe20 {
// vftable of hkBaseObject.  src: RTTI
extern const void* const DAT_142c4a7c0[];

// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dffe20 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A Havok object with a member at +0x10 and an hkArray<hkUint16> at +0x48.
struct HavokObject141dffe20 {
    const void* const* vftable;  // 00
    char pad08[8];
    char member[0x38];           // 10
    uint16_t* indices;           // 48
    int32_t indexCount;          // 50
    int32_t indexCapacity;       // 54

    void FUN_141dffe20();
};
// Destructor of the member at +0x10.
void FUN_1414b01c0(void* member);

// Destructor: free the index array, destroy the member, then become an hkBaseObject.
void HavokObject141dffe20::FUN_141dffe20()
{
    indexCount = 0;
    if (indexCapacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dffe20*>(DAT_14382a4d0)->BufFree(indices, (indexCapacity & 0x3fffffff) * static_cast<int32_t>(sizeof(uint16_t)));
    }
    indices = NULL;
    indexCapacity = static_cast<int32_t>(0x80000000);
    FUN_1414b01c0(member);
    vftable = DAT_142c4a7c0;
}
}   // namespace f4m_141dffe20

// @f4 0x141dffe90
namespace f4m_141dffe90 {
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
void FUN_141dffe90(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dffe90

// @f4 0x141dffee0
namespace f4m_141dffee0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* DAT_142c4a7c0[];struct Member{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void FUN_1414b01c0();};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;Member member;ArrayStorage array;void* field58;Owner* FUN_141dffee0(unsigned);};Owner* Owner::FUN_141dffee0(unsigned flags){array.release(2);member.FUN_1414b01c0();vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x60:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141dffee0

// @f4 0x141dfffc0
namespace f4m_141dfffc0 {
// Does nothing (an empty override or callback).
void FUN_141dfffc0()
{
}
}   // namespace f4m_141dfffc0

// @f4 0x141dfffd0
namespace f4m_141dfffd0 {
void FUN_141769e30(void* object);

// Hands the object to FUN_141769e30 unless it is null.
void FUN_141dfffd0(void* object)
{
    if (object) {
        FUN_141769e30(object);
    }
}
}   // namespace f4m_141dfffd0

// @f4 0x141dffff0
namespace f4m_141dffff0 {
struct Object_141dffff0
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141dffff0();
};

// Calls virtual function 0 with 0.
void Object_141dffff0::FUN_141dffff0()
{
    Call(0);
}
}   // namespace f4m_141dffff0
