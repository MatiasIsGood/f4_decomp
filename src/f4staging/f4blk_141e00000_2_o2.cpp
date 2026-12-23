// src/f4staging/f4blk_141e00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02060
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141e02060 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
extern const __declspec(align(16)) int DAT_142db9ea0[4];
extern const __declspec(align(16)) int DAT_142db9eb0[4];

struct hkSphere { hkVector4f pos; };

class hclSphereShape
{
public:
    virtual void getClosestPointVirtual(
        hkVector4f const& localPos, hkSimdFloat32 const& particleRadius,
        unsigned short particleIndex,
        hkVector4f& pointOnSurface, hkVector4f& normal,
        hkSimdFloat32& signedDistance) const;
private:
    char m_pad0[24];
public:
    hkSphere m_sphere;
};

// src: PC_PDB_2019 0x141e02060
void hclSphereShape::getClosestPointVirtual(
    hkVector4f const& localPos, hkSimdFloat32 const& particleRadius,
    unsigned short particleIndex,
    hkVector4f& pointOnSurface, hkVector4f& normal,
    hkSimdFloat32& signedDistance) const
{
    hkSimdFloat32 radius(m_sphere.pos(3));
    hkVector4f delta; delta.setSub(localPos, m_sphere.pos);
    hkSimdFloat32 lenSq = delta.dot<3>(delta);

    hkVector4fComparison isZero = lenSq.lessEqualZero();
    hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>();
    invLen.zeroIfTrue(isZero);

    hkVector4f nrm; nrm.setMul(delta, invLen);
    hkVector4f scaled; scaled.setMul(nrm, radius);
    hkSimdFloat32 sd; sd.setSub(hkSimdFloat32::convert(_mm_mul_ps(invLen.m_real, lenSq.m_real)), radius);
    hkVector4f pos; pos.setAdd(scaled, m_sphere.pos);

    pointOnSurface = pos; normal = nrm; signedDistance = sd;
}
}   // namespace f4m_141e02060
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141e02140
namespace f4m_141e02140 {
// Does nothing (an empty override or callback).
void FUN_141e02140()
{
}
}   // namespace f4m_141e02140

// @f4 0x141e02150
namespace f4m_141e02150 {
extern char DAT_146573530;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141e02150() const;
};

const void* BGSProcedureRangeExecState::FUN_141e02150() const
{
    return &DAT_146573530;
}
}   // namespace f4m_141e02150

// @f4 0x141e02160
namespace f4m_141e02160 {
extern char DAT_1465734e0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141e02160() const;
};

const void* BGSProcedureRangeExecState::FUN_141e02160() const
{
    return &DAT_1465734e0;
}
}   // namespace f4m_141e02160

// @f4 0x141e02170
namespace f4m_141e02170 {
// Does nothing (an empty override or callback).
void FUN_141e02170()
{
}
}   // namespace f4m_141e02170

// @f4 0x141e021c0
namespace f4m_141e021c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e021c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e021c0

// @f4 0x141e02230
namespace f4m_141e02230 {
// The default constructor of hclStandardLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (1).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02230 {
    NameString_141e02230() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02230   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet();
    virtual ~hclStandardLinkConstraintSet();
};

hclStandardLinkConstraintSet::hclStandardLinkConstraintSet()
{
    type = 1;
}
}   // namespace f4m_141e02230

// @f4 0x141e02270
namespace f4m_141e02270 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141e02270(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e02270

// @f4 0x141e022e0
namespace f4m_141e022e0 {
extern "C" void FUN_141f782c0(void* self);
extern "C" void* DAT_14382a4d0;

struct Cls_141e022e0 {
    uint8_t unk00[0x20];
    void* data;
    uint32_t size;
    int32_t capacity;
};

extern "C" void FUN_141e022e0(Cls_141e022e0* self)
{
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        void* data = self->data;
        uint32_t count = static_cast<uint32_t>(cap & 0x3FFFFFFF);
        void** vtbl = *reinterpret_cast<void***>(&DAT_14382a4d0);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&DAT_14382a4d0, data, count * 12);
    }
    self->data = nullptr;
    self->capacity = static_cast<int32_t>(0x80000000U);
    FUN_141f782c0(self);
}
}   // namespace f4m_141e022e0

// @f4 0x141e02350
namespace f4m_141e02350 {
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
void FUN_141e02350(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e02350

// @f4 0x141e023a0
namespace f4m_141e023a0 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void FUN_141f782c0();Owner* FUN_141e023a0(unsigned);};Owner* Owner::FUN_141e023a0(unsigned flags){array.release(12);FUN_141f782c0();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141e023a0

// @f4 0x141e02440
namespace f4m_141e02440 {
struct Element { unsigned int values[3]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141e02440(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::FUN_141e02440(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e02440

// @f4 0x141e024a0
namespace f4m_141e024a0 {
// FUN_141e024a0: empties a Havok-style array of 12-byte elements and frees the storage it owns to
// the global allocator, leaving it empty and marked as not owning storage.

class HavokAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void BlockFree(void* a_block, int a_bytes);
};

extern HavokAllocator DAT_14382a4d0;

struct Element12
{
    unsigned char pad00[0xc];
};

struct Element12Array
{
    void FUN_141e024a0();

    Element12* data;
    int size;
    int capacityAndFlags;
};

void Element12Array::FUN_141e024a0()
{
    size = 0;
    if (capacityAndFlags >= 0) {
        HavokAllocator* allocator = &DAT_14382a4d0;
        allocator->BlockFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Element12));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e024a0

// @f4 0x141e02560
namespace f4m_141e02560 {
// Does nothing (an empty override or callback).
void FUN_141e02560()
{
}
}   // namespace f4m_141e02560

// @f4 0x141e02570
namespace f4m_141e02570 {
// Does nothing (an empty override or callback).
void FUN_141e02570()
{
}
}   // namespace f4m_141e02570

// @f4 0x141e025c0
namespace f4m_141e025c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e025c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e025c0

// @f4 0x141e025d0
namespace f4m_141e025d0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e8d148[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141e025d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141e025d0()
{
    ConstraintSet141e025d0 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e8d148;
}
}   // namespace f4m_141e025d0

// @f4 0x141e02660
namespace f4m_141e02660 {
// The default constructor of hclStandardLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02660 {
    NameString_141e02660() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02660   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStandardLinkConstraintSetMx();
    virtual ~hclStandardLinkConstraintSetMx();
};

hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx()
{
    type = 13;
}
}   // namespace f4m_141e02660

// @f4 0x141e026a0
namespace f4m_141e026a0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141e026a0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e026a0

// @f4 0x141e02700
namespace f4m_141e02700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e02700(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e02700

// @f4 0x141e02780
namespace f4m_141e02780 {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; own task0848 allocator helper; target strides16/256 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator DAT_14382a4d0;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(Allocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct SmallEntry {unsigned __int64 field0,field8;};
struct LargeEntry {unsigned __int64 field0;unsigned __int64 field8;unsigned __int64 field10;unsigned __int64 field18;unsigned __int64 field20;unsigned __int64 field28;unsigned __int64 field30;unsigned __int64 field38;unsigned __int64 field40;unsigned __int64 field48;unsigned __int64 field50;unsigned __int64 field58;unsigned __int64 field60;unsigned __int64 field68;unsigned __int64 field70;unsigned __int64 field78;unsigned __int64 field80;unsigned __int64 field88;unsigned __int64 field90;unsigned __int64 field98;unsigned __int64 fielda0;unsigned __int64 fielda8;unsigned __int64 fieldb0;unsigned __int64 fieldb8;unsigned __int64 fieldc0;unsigned __int64 fieldc8;unsigned __int64 fieldd0;unsigned __int64 fieldd8;unsigned __int64 fielde0;unsigned __int64 fielde8;unsigned __int64 fieldf0;unsigned __int64 fieldf8;};
struct Object {void* field0;void* field8;void* field10;void* field18;Array<LargeEntry> first;Array<SmallEntry> second;void FUN_141f782c0();void FUN_141e02780();};
void Object::FUN_141e02780(){second.Clear(&DAT_14382a4d0);first.Clear(&DAT_14382a4d0);FUN_141f782c0();}
}   // namespace f4m_141e02780

// @f4 0x141e02820
namespace f4m_141e02820 {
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
void FUN_141e02820(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e02820

// @f4 0x141e02870
namespace f4m_141e02870 {
void FUN_141e02780(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStandardLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStandardLinkConstraintSetMx(void* object, uint32_t flags) {
    FUN_141e02780(object);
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
}   // namespace f4m_141e02870

// @f4 0x141e028d0
namespace f4m_141e028d0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141e028d0(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e028d0

// @f4 0x141e02930
namespace f4m_141e02930 {
struct Element { void* agent; void* collidable; };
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
    void FUN_141e02930(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141e02930(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e02930

// @f4 0x141e029b0
namespace f4m_141e029b0 {
// Havok array clearAndDeallocate for 256-byte elements: empties the array, returns its buffer to the container heap
// allocator unless the array does not own it, and leaves it empty and non-owning.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayElement256
{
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
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
	uint64_t unkD0;  // D0
	uint64_t unkD8;  // D8
	uint64_t unkE0;  // E0
	uint64_t unkE8;  // E8
	uint64_t unkF0;  // F0
	uint64_t unkF8;  // F8
};

struct hkArrayOfElement256
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	void FUN_141e029b0();

	hkArrayElement256* data;  // 00
	int32_t size;              // 08
	int32_t capacityAndFlags;  // 0C
};

void hkArrayOfElement256::FUN_141e029b0()
{
	size = 0;
	if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
		hkMemoryAllocator& allocator = DAT_14382a4d0;
		allocator.bufFree(data, (capacityAndFlags & CAPACITY_MASK) * (int)sizeof(hkArrayElement256));
	}
	data = 0;
	capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e029b0

// @f4 0x141e02a10
namespace f4m_141e02a10 {
struct MemoryManager;

struct MemoryManagerVtable {
    void* slots[4];
    void (*Free)(MemoryManager* manager, void* block, uint32_t size);
};

struct MemoryManager {
    const MemoryManagerVtable* vtable;
};

struct Array16 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern MemoryManager DAT_14382a4d0;

void FUN_141e02a10(Array16* array)
{
    array->size = 0;
    if ((int)array->capacity >= 0) {
        DAT_14382a4d0.vtable->Free(&DAT_14382a4d0, array->data, (array->capacity & 0x3fffffff) * 16);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141e02a10

// @f4 0x141e02ab0
namespace f4m_141e02ab0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f8ab70(void* apThis);

void FUN_141e02ab0(void* apThis)
{
	if (apThis)
		FUN_141f8ab70(apThis);
}
}   // namespace f4m_141e02ab0

// @f4 0x141e02ad0
namespace f4m_141e02ad0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e02ad0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02ad0

// @f4 0x141e02ae0
namespace f4m_141e02ae0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void FUN_141f8ab70(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e02ae0()
{
    Result result;
    FUN_141f8ab70(&result, 0);
    return result.value;
}
}   // namespace f4m_141e02ae0

// @f4 0x141e02b30
namespace f4m_141e02b30 {
extern "C" void* DAT_142e868c8;
extern "C" void* DAT_142e8da18;
extern "C" void FUN_1414b01b0(void* self);

struct hclStaticShadowBufferDefinition_141e02b30 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void FUN_141e02b30(hclStaticShadowBufferDefinition_141e02b30* self)
{
    if (self == nullptr) {
        return;
    }
    self->vtable = &DAT_142e868c8;
    FUN_1414b01b0(&self->vtable10);
    self->vtable = &DAT_142e8da18;
}
}   // namespace f4m_141e02b30

// @f4 0x141e02b70
namespace f4m_141e02b70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e02b70(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02b70

// @f4 0x141e02b80
namespace f4m_141e02b80 {
// Constructs the buffer member in place and returns its address.  src: reasoned name
extern "C" void FUN_1414b01b0(void* member, int value);

// The buffer definition's vtable.  src: RTTI (??_7hclBufferDefinition@@6B@)
extern "C" char DAT_142e868c8[];

// The static shadow buffer definition's vtable.
// src: RTTI (??_7hclStaticShadowBufferDefinition@@6B@)
extern "C" char DAT_142e8da18[];

// The generic buffer definition.  src: RTTI (class key hclBufferDefinition)
struct hclBufferDefinition {
    void* vtbl;         // +0x00
    char pad08[8];      // +0x08
    char member[0x88];  // +0x10

    hclBufferDefinition()
    {
        vtbl = DAT_142e868c8;
        FUN_1414b01b0(member, 0);
    }
};

// Returns the static shadow buffer definition's vtable for the class registry.
void* FUN_141e02b80()
{
    hclBufferDefinition instance;
    return DAT_142e8da18;
}
}   // namespace f4m_141e02b80

// @f4 0x141e02bb0
namespace f4m_141e02bb0 {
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
extern void* DAT_142e8da18[];

Object* FUN_141e02bb0(Object* apThis)
{
	apThis->pVtable = DAT_142e868c8;
	FUN_1414b01b0(&apThis->k10);
	apThis->pVtable = DAT_142e8da18;
	return apThis;
}
}   // namespace f4m_141e02bb0

// @f4 0x141e02be0
namespace f4m_141e02be0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;extern void* DAT_142c4a7c0[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void FUN_1414b01c0();};struct Object{void* vtable;void* field8;Part part;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Array a,b,c,d,e;void FUN_141e02be0();};void Object::FUN_141e02be0(){e.Clear(2);d.Clear(16);c.Clear(16);b.Clear(16);a.Clear(16);part.FUN_1414b01c0();vtable=DAT_142c4a7c0;}
}   // namespace f4m_141e02be0

// @f4 0x141e02d50
namespace f4m_141e02d50 {
// Header Havok puts in front of every reference-counted allocation; the allocator remembers the
// block size there.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};

// src: PDB 1.10.155 hkMemoryAllocator
struct Alloc_141e02d50
{
    virtual ~Alloc_141e02d50();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// The per-thread router; slot 11 is the heap allocator.
// src: PDB 1.10.155 hkMemoryRouter
struct Router_141e02d50
{
    Alloc_141e02d50* m_allocators[12];
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned DAT_145b02960;

// hclStaticShadowBufferDefinition::operator delete  // src: PDB 1.10.155
void FUN_141e02d50(unsigned short* p, unsigned __int64 nbytes)
{
    unsigned short count = p[5];
    unsigned __int64 size = nbytes;
    if (count != 0xFFFF)
        size = count;

    Router_141e02d50* router = (Router_141e02d50*)TlsGetValue(DAT_145b02960);
    router->m_allocators[11]->blockFree(p, (unsigned int)size);
}
}   // namespace f4m_141e02d50

// @f4 0x141e02da0
namespace f4m_141e02da0 {
void FUN_141e02be0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStaticShadowBufferDefinition; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStaticShadowBufferDefinition(void* object, uint32_t flags) {
    FUN_141e02be0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 152 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e02da0

// @f4 0x141e02e10
namespace f4m_141e02e10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f8bac0(void* apThis);

void FUN_141e02e10(void* apThis)
{
	if (apThis)
		FUN_141f8bac0(apThis);
}
}   // namespace f4m_141e02e10

// @f4 0x141e02e30
namespace f4m_141e02e30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e02e30(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02e30

// @f4 0x141e02e40
namespace f4m_141e02e40 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void FUN_141f8bac0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e02e40()
{
    Result result;
    FUN_141f8bac0(&result, 0);
    return result.value;
}
}   // namespace f4m_141e02e40

// @f4 0x141e02e90
namespace f4m_141e02e90 {
// Does nothing (an empty override or callback).
void FUN_141e02e90()
{
}
}   // namespace f4m_141e02e90

// @f4 0x141e02ee0
namespace f4m_141e02ee0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e02ee0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e02ee0

// @f4 0x141e02f50
namespace f4m_141e02f50 {
// The default constructor of hclStretchLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (2).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02f50 {
    NameString_141e02f50() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02f50   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet();
    virtual ~hclStretchLinkConstraintSet();
};

hclStretchLinkConstraintSet::hclStretchLinkConstraintSet()
{
    type = 2;
}
}   // namespace f4m_141e02f50

// @f4 0x141e02f90
namespace f4m_141e02f90 {
// hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::~hkArray  // src: PDB 1.10.155
// Frees the backing block (if owned) and returns the array to its empty state.

// The heap allocator singleton; its first member is its vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator {
    void* vtable;
};
extern hkContainerHeapAllocator DAT_14382a4d0;

// An hkArray of 12-byte elements.  // src: PDB 1.10.155
struct hclStretchLinkConstraintSet_LinkArray {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// bufFree(allocator, data, byteCount) is vtable slot 4 (offset 0x20).
typedef void (*BufFreeFn)(void* allocator, void* data, uint32_t byteCount);

void FUN_141e02f90(hclStretchLinkConstraintSet_LinkArray* array)
{
    int capacity = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacity >= 0) {
        ((BufFreeFn*)DAT_14382a4d0.vtable)[4](&DAT_14382a4d0, array->m_data, 12u * (capacity & 0x3FFFFFFF));
        array->m_data = nullptr;
        array->m_capacityAndFlags = (int)0x80000000;
    } else {
        array->m_data = nullptr;
        array->m_capacityAndFlags = (int)0x80000000;
    }
}
}   // namespace f4m_141e02f90
