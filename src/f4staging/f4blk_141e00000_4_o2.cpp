// src/f4staging/f4blk_141e00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141e04070
namespace f4m_141e04070 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141e13dc0(void* apThis);

void FUN_141e04070(void* apThis)
{
	if (apThis)
		FUN_141e13dc0(apThis);
}
}   // namespace f4m_141e04070

// @f4 0x141e04090
namespace f4m_141e04090 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e04090(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04090

// @f4 0x141e040a0
namespace f4m_141e040a0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void FUN_141e13dc0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141e040a0()
{
    Result result;
    FUN_141e13dc0(&result, 0);
    return result.value;
}
}   // namespace f4m_141e040a0

// @f4 0x141e04120
namespace f4m_141e04120 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e04120(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04120

// @f4 0x141e04160
namespace f4m_141e04160 {
// The default constructor of hclUpdateAllVertexFramesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (12).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04160 {
    NameString_141e04160() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e04160   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator();
    virtual ~hclUpdateAllVertexFramesOperator();
};

hclUpdateAllVertexFramesOperator::hclUpdateAllVertexFramesOperator()
{
    type = 12;
}
}   // namespace f4m_141e04160

// @f4 0x141e04340
namespace f4m_141e04340 {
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
void FUN_141e04340(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e04340

// @f4 0x141e04390
namespace f4m_141e04390 {
struct PhysicsAllocator {
    virtual void* Allocate(uint32_t bytes);
    virtual void* Reallocate(void* storage, uint32_t bytes);
    virtual void Free(void* storage, uint32_t bytes);
};

struct PhysicsMemoryRouter {
    unsigned char routerState[0x58];
    PhysicsAllocator* heap;
};

struct PhysicsObject {
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
};

extern "C" {
    extern uint32_t DAT_145b02960;
    __declspec(dllimport) void* TlsGetValue(uint32_t index);
    void FUN_141e041a0(PhysicsObject*);
}

PhysicsObject* FUN_141e04390(PhysicsObject* object, unsigned flags)
{
    FUN_141e041a0(object);
    if (flags & 1) {
        const uint16_t size = object->allocationSize;
        const uint32_t bytes = size == uint16_t(-1) ? 0x90 : size;
        PhysicsMemoryRouter* router = static_cast<PhysicsMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap->Free(object, bytes);
    }
    return object;
}
}   // namespace f4m_141e04390

// @f4 0x141e04400
namespace f4m_141e04400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e8f380;

void FUN_141e04400(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e8f380;
    }
}
}   // namespace f4m_141e04400

// @f4 0x141e04420
namespace f4m_141e04420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e04420(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04420

// @f4 0x141e04430
namespace f4m_141e04430 {
// src: reasoned name

extern unsigned char DAT_142e8f380[];

void* FUN_141e04430()
{
    return DAT_142e8f380;
}
}   // namespace f4m_141e04430

// @f4 0x141e04440
namespace f4m_141e04440 {
struct DispatchObject141e04440 { const void* dispatch; };
extern const char DAT_142e8f380[];

DispatchObject141e04440* FUN_141e04440(DispatchObject141e04440* self)
{
    self->dispatch = DAT_142e8f380;
    return self;
}
}   // namespace f4m_141e04440

// @f4 0x141e04450
namespace f4m_141e04450 {
struct DispatchObject141e04450 { const void* dispatch; };
extern const char DAT_142dba648[];

DispatchObject141e04450* FUN_141e04450(DispatchObject141e04450* self)
{
    self->dispatch = DAT_142dba648;
    return self;
}
}   // namespace f4m_141e04450

// @f4 0x141e04460
namespace f4m_141e04460 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void FUN_141e04460(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141e04460

// @f4 0x141e04470
namespace f4m_141e04470 {
// Returns its second argument unchanged.
void* FUN_141e04470(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141e04470

// @f4 0x141e04480
namespace f4m_141e04480 {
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
void FUN_141e04480(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e04480

// @f4 0x141e044d0
namespace f4m_141e044d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141e044d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e044d0

// @f4 0x141e04550
namespace f4m_141e04550 {
// Does nothing (an empty override or callback).
void FUN_141e04550()
{
}
}   // namespace f4m_141e04550

// @f4 0x141e045a0
namespace f4m_141e045a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e045a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e045a0

// @f4 0x141e04610
namespace f4m_141e04610 {
// The default constructor of hclUpdateSomeVertexFramesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04610 {
    NameString_141e04610() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e04610   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator();
    virtual ~hclUpdateSomeVertexFramesOperator();
};

hclUpdateSomeVertexFramesOperator::hclUpdateSomeVertexFramesOperator()
{
    type = 13;
}
}   // namespace f4m_141e04610

// @f4 0x141e04650
namespace f4m_141e04650 {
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

void FUN_141e04650(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e04650

// @f4 0x141e046c0
namespace f4m_141e046c0 {
// src: RTTI hclUpdateSomeVertexFramesOperator -> hclOperator -> hkBaseObject; FNV owned-array teardown reference.
extern const unsigned char DAT_142e8f6c8[];
extern const unsigned char DAT_142e858f8[];
extern const unsigned char DAT_142c4a7c0[];
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator DAT_14382a4d0;
struct Triple{unsigned short a,b,c;};template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Member{void* value;void FUN_1414b01c0();};struct OperatorView{const void* vptr;void* field8;Member member;void* field18;Array<Triple> array20;Array<unsigned short> array30,array40,array50;Array<unsigned char> array60;Array<unsigned short> array70;Array<unsigned> array80,array90,arraya0;void FUN_141e046c0();};
void OperatorView::FUN_141e046c0(){vptr=DAT_142e8f6c8;arraya0.Clear(DAT_14382a4d0);array90.Clear(DAT_14382a4d0);array80.Clear(DAT_14382a4d0);array70.Clear(DAT_14382a4d0);array60.Clear(DAT_14382a4d0);array50.Clear(DAT_14382a4d0);array40.Clear(DAT_14382a4d0);array30.Clear(DAT_14382a4d0);array20.Clear(DAT_14382a4d0);vptr=DAT_142e858f8;member.FUN_1414b01c0();vptr=DAT_142c4a7c0;}
}   // namespace f4m_141e046c0

// @f4 0x141e04930
namespace f4m_141e04930 {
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
void FUN_141e04930(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e04930

// @f4 0x141e049e0
namespace f4m_141e049e0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hclUpdateSomeVertexFramesOperator {
public:
    // class key unknown (no RTTI)
    struct Triangle {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclUpdateSomeVertexFramesOperator::Triangle>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclUpdateSomeVertexFramesOperator::Triangle)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141e049e0

// @f4 0x141e04a40
namespace f4m_141e04a40 {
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

void FUN_141e04a40(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e04a40

// @f4 0x141e04ae0
namespace f4m_141e04ae0 {
// Does nothing (an empty override or callback).
void FUN_141e04ae0()
{
}
}   // namespace f4m_141e04ae0

// @f4 0x141e04af0
namespace f4m_141e04af0 {
// Does nothing (an empty override or callback).
void FUN_141e04af0()
{
}
}   // namespace f4m_141e04af0

// @f4 0x141e04b40
namespace f4m_141e04b40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e04b40(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04b40

// @f4 0x141e04b50
namespace f4m_141e04b50 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e8f938[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void FUN_1414b01b0(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141e04b50 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* FUN_141e04b50()
{
    ConstraintSet141e04b50 object;
    object.vftable = DAT_142e842b8;
    FUN_1414b01b0(object.name, 0);
    return DAT_142e8f938;
}
}   // namespace f4m_141e04b50

// @f4 0x141e04be0
namespace f4m_141e04be0 {
// The default constructor of hclVolumeConstraint: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (6).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04be0 {
    NameString_141e04be0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e04be0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraint : public hclConstraintSet {
public:
    hclVolumeConstraint();
    virtual ~hclVolumeConstraint();
};

hclVolumeConstraint::hclVolumeConstraint()
{
    type = 6;
}
}   // namespace f4m_141e04be0

// @f4 0x141e04c20
namespace f4m_141e04c20 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e04c20(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e04c20

// @f4 0x141e04c80
namespace f4m_141e04c80 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e04c80(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e04c80

// @f4 0x141e04d00
namespace f4m_141e04d00 {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; own task0949 allocator helper; target strides32/32 independently verified and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator DAT_14382a4d0;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(Allocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Entry {unsigned __int64 field0,field8,field10,field18;};
struct Object {void* field0;void* field8;void* field10;void* field18;Array<Entry> first;Array<Entry> second;void FUN_141f782c0();void FUN_141e04d00();};
void Object::FUN_141e04d00(){second.Clear(&DAT_14382a4d0);first.Clear(&DAT_14382a4d0);FUN_141f782c0();}
}   // namespace f4m_141e04d00

// @f4 0x141e04da0
namespace f4m_141e04da0 {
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
void FUN_141e04da0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e04da0

// @f4 0x141e04df0
namespace f4m_141e04df0 {
void FUN_141e04d00(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclVolumeConstraint; REASONED destroys the object and conditionally releases its storage.
void* DeletehclVolumeConstraint(void* object, uint32_t flags) {
    FUN_141e04d00(object);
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
}   // namespace f4m_141e04df0

// @f4 0x141e04e50
namespace f4m_141e04e50 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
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
    void FUN_141e04e50(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141e04e50(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e04e50

// @f4 0x141e04eb0
namespace f4m_141e04eb0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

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
    void FUN_141e04eb0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141e04eb0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e04eb0

// @f4 0x141e04f30
namespace f4m_141e04f30 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e04f30(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e04f30

// @f4 0x141e04f90
namespace f4m_141e04f90 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e04f90(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e04f90
