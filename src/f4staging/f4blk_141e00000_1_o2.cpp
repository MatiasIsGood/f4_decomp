// src/f4staging/f4blk_141e00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e01010
namespace f4m_141e01010 {
typedef float Element;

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
    void FUN_141e01010(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141e01010(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e01010

// @f4 0x141e01080
namespace f4m_141e01080 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141e01080(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e01080

// @f4 0x141e01110
namespace f4m_141e01110 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e8c3a8;

void FUN_141e01110(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e8c3a8;
    }
}
}   // namespace f4m_141e01110

// @f4 0x141e01130
namespace f4m_141e01130 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e01130(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e01130

// @f4 0x141e01140
namespace f4m_141e01140 {
// src: reasoned name

extern unsigned char DAT_142e8c3a8[];

void* FUN_141e01140()
{
    return DAT_142e8c3a8;
}
}   // namespace f4m_141e01140

// @f4 0x141e01150
namespace f4m_141e01150 {
struct DispatchObject141e01150 { const void* dispatch; };
extern const char DAT_142e8c368[];

DispatchObject141e01150* FUN_141e01150(DispatchObject141e01150* self)
{
    self->dispatch = DAT_142e8c368;
    return self;
}
}   // namespace f4m_141e01150

// @f4 0x141e01160
namespace f4m_141e01160 {
struct DispatchObject141e01160 { const void* dispatch; };
extern const char DAT_142e8c3a8[];

DispatchObject141e01160* FUN_141e01160(DispatchObject141e01160* self)
{
    self->dispatch = DAT_142e8c3a8;
    return self;
}
}   // namespace f4m_141e01160

// @f4 0x141e01170
namespace f4m_141e01170 {
void* FUN_141e01170(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141e01170

// @f4 0x141e01180
namespace f4m_141e01180 {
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
void FUN_141e01180(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e01180

// @f4 0x141e011d0
namespace f4m_141e011d0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAction(void* object, uint32_t flags) {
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
}   // namespace f4m_141e011d0

// @f4 0x141e01230
namespace f4m_141e01230 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimpleWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimpleWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 80 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e01230

// @f4 0x141e012f0
namespace f4m_141e012f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e012f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e012f0

// @f4 0x141e01330
namespace f4m_141e01330 {
// The default constructor of hclSimulateOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (1).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01330 {
    NameString_141e01330() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e01330   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator();
    virtual ~hclSimulateOperator();
};

hclSimulateOperator::hclSimulateOperator()
{
    type = 1;
}
}   // namespace f4m_141e01330

// @f4 0x141e01370
namespace f4m_141e01370 {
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
class hclSimulateOperator : public hclOperator {
public:
    virtual ~hclSimulateOperator() throw();

    char unknown020[0x10];
    hkArray<uint32_t> m_entries;
};

hclSimulateOperator::~hclSimulateOperator() throw()
{
}
}   // namespace f4m_141e01370

// @f4 0x141e01400
namespace f4m_141e01400 {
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
void FUN_141e01400(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e01400

// @f4 0x141e01450
namespace f4m_141e01450 {
void FUN_141e01370(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimulateOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimulateOperator(void* object, uint32_t flags) {
    FUN_141e01370(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e01450

// @f4 0x141e01500
namespace f4m_141e01500 {
// Does nothing (an empty override or callback).
void FUN_141e01500()
{
}
}   // namespace f4m_141e01500

// @f4 0x141e01550
namespace f4m_141e01550 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e01550(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e01550

// @f4 0x141e015c0
namespace f4m_141e015c0 {
// The default constructor of hclSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (8).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e015c0 {
    NameString_141e015c0() { FUN_1414b01b0(); }

    void FUN_1414b01b0();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e015c0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator();
    virtual ~hclSkinOperator();
};

hclSkinOperator::hclSkinOperator()
{
    type = 8;
}
}   // namespace f4m_141e015c0

// @f4 0x141e01600
namespace f4m_141e01600 {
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

void FUN_141e01600(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e01600

// @f4 0x141e01680
namespace f4m_141e01680 {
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
void FUN_141e01680(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e01680

// @f4 0x141e016d0
namespace f4m_141e016d0 {
void FUN_141e36b10(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSkinOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSkinOperator(void* object, uint32_t flags) {
    FUN_141e36b10(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e016d0

// @f4 0x141e01730
namespace f4m_141e01730 {
typedef unsigned short Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array {
    Element* data;
    int count;
    unsigned capacity;
    void FUN_141e01730(Allocator* allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141e01730(Allocator* allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e01730

// @f4 0x141e017a0
namespace f4m_141e017a0 {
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

void FUN_141e017a0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e017a0

// @f4 0x141e01860
namespace f4m_141e01860 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141e01860;

struct Object_141e01860
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142e8cbc8[];

void FUN_141e01860(Object_141e01860* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m10 = 0;
        apArg1->m0 = DAT_142e8cbc8;
    }
}
}   // namespace f4m_141e01860

// @f4 0x141e01880
namespace f4m_141e01880 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e01880(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e01880

// @f4 0x141e01890
namespace f4m_141e01890 {
// src: reasoned name

extern unsigned char DAT_142e8cbc8[];

void* FUN_141e01890()
{
    return DAT_142e8cbc8;
}
}   // namespace f4m_141e01890

// @f4 0x141e018a0
namespace f4m_141e018a0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};
extern void* DAT_142e8cbc8[];

Object* FUN_141e018a0(Object* apThis)
{
	apThis->u10 = 0;
	apThis->pVtable = DAT_142e8cbc8;
	return apThis;
}
}   // namespace f4m_141e018a0

// @f4 0x141e018c0
namespace f4m_141e018c0 {
// src: RTTI
class hkBaseObject
{
public:
    hkBaseObject() {}
    virtual ~hkBaseObject();

    void FUN_141e018c0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void hkBaseObject::FUN_141e018c0()
{
    this->hkBaseObject::hkBaseObject();
}
}   // namespace f4m_141e018c0

// @f4 0x141e018d0
namespace f4m_141e018d0 {
// Returns its second argument unchanged.
void* FUN_141e018d0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141e018d0

// @f4 0x141e018e0
namespace f4m_141e018e0 {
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
void FUN_141e018e0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e018e0

// @f4 0x141e01930
namespace f4m_141e01930 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSphereShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSphereShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 48 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e01930

// @f4 0x141e01990
namespace f4m_141e01990 {
extern const __m128 DAT_143865680; // Four copies of single-precision epsilon.

class hclSphereShape
{
public:
    static void _getClosestPoint4(const hkVector4f* const localPos,
        const hkVector4f& particleRadii, const hkSimdFloat32& sphereRadius,
        const hkVector4f& c, hkVector4f* const pointOnSurface,
        hkVector4f* const normal, hkVector4f& signedDistance);
};

// src: PC_PDB_2019 0x141e01990
void hclSphereShape::_getClosestPoint4(const hkVector4f* const localPos,
    const hkVector4f& /* particleRadii */, const hkSimdFloat32& sphereRadius,
    const hkVector4f& c, hkVector4f* const pointOnSurface,
    hkVector4f* const normal, hkVector4f& signedDistance)
{
    const hkSimdFloat32 radius = sphereRadius;
    hkVector4f delta0;
    delta0.setSub(localPos[0], c);
    hkVector4f delta1;
    delta1.setSub(localPos[1], c);
    hkVector4f delta2;
    delta2.setSub(localPos[2], c);
    hkVector4f delta3;
    delta3.setSub(localPos[3], c);

    hkVector4f lengthSquared;
    hkVector4UtilImpl<hkFloat32>::dot3_4vs4(delta0, delta0, delta1, delta1,
        delta2, delta2, delta3, delta3, lengthSquared);
    lengthSquared.m_quad = _mm_add_ps(lengthSquared.m_quad, DAT_143865680);
    hkVector4f inverseLength;
    inverseLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lengthSquared);

    // Each lane holds the reciprocal length for one of the four offsets.
    hkVector4f lane0;
    lane0.setBroadcast<0>(inverseLength);
    hkVector4f lane1;
    lane1.setBroadcast<1>(inverseLength);
    hkVector4f lane2;
    lane2.setBroadcast<2>(inverseLength);
    hkVector4f lane3;
    lane3.setBroadcast<3>(inverseLength);
    delta0.mul(lane0);
    delta1.mul(lane1);
    delta2.mul(lane2);
    delta3.mul(lane3);

    // Q14: Keep the products and center additions in this order.
    hkVector4f surface0;
    surface0.m_quad = _mm_mul_ps(radius.m_real, delta0.m_quad);
    const hkSimdFloat32 localRadius = radius; // Q14: Separate radius copy for the second point.
    hkVector4f surface1;
    surface1.m_quad = _mm_mul_ps(localRadius.m_real, delta1.m_quad);
    hkVector4f surface2;
    surface2.setAddMul(c, delta2, sphereRadius);
    hkVector4f surface3;
    surface3.m_quad = _mm_mul_ps(radius.m_real, delta3.m_quad);
    surface0.add(c);
    surface1.add(c);
    surface3.add(c);

    pointOnSurface[0] = surface0;
    pointOnSurface[1] = surface1;
    pointOnSurface[2] = surface2;
    pointOnSurface[3] = surface3;

    normal[0] = delta0;
    normal[1] = delta1;
    // Q14: Form the distance between the two pairs of normal stores.
    const __m128 distance = _mm_sub_ps(
        _mm_mul_ps(inverseLength.m_quad, lengthSquared.m_quad), radius.m_real);
    normal[2] = delta2;
    normal[3] = delta3;
    signedDistance.m_quad = distance;
}
}   // namespace f4m_141e01990

// @f4 0x141e01b20
namespace f4m_141e01b20 {
extern __declspec(align(16)) const hkInt32 DAT_142db9ea0[4];
extern __declspec(align(16)) const hkInt32 DAT_142db9eb0[4];

__forceinline static hkQuadFloat32 __cdecl quadRsqrt_141e01b20(const hkQuadFloat32& r)
{
    const hkQuadFloat32 e = _mm_rsqrt_ps(r);
    const hkQuadFloat32 he = _mm_mul_ps(*(__m128*)DAT_142db9eb0, e);
    const hkQuadFloat32 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*(__m128*)DAT_142db9ea0, ree));
}

template <hkMathAccuracyMode A>
__forceinline static hkSingleFloat32 sqrtInv_141e01b20(hkSimdFloat32Parameter self)
{
    const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
    hkSimdFloat32 selfNonZero = self;
    hkSingleFloat32 e;
    switch (A)
    {
        case HK_ACC_23_BIT: e = quadRsqrt_141e01b20(selfNonZero.m_real); break;
        case HK_ACC_12_BIT: e = _mm_rsqrt_ps(selfNonZero.m_real); break;
        default: e = _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], _mm_sqrt_ps(selfNonZero.m_real)); break;
    }
    return _mm_andnot_ps(equalsZero, e);
}

class hclSphereShape
{
 public:
    static void _getClosestPoint(
        const hkVector4f& localPos,
        const hkSimdFloat32& particleRadius,
        const hkSimdFloat32& sphereRadius,
        const hkVector4f& c,
        hkVector4f& pointOnSurface,
        hkVector4f& normal,
        hkSimdFloat32& signedDistance);
};

// src: PC_PDB_2019 0x141e01b20
void hclSphereShape::_getClosestPoint(
    const hkVector4f& localPos,
    const hkSimdFloat32& particleRadius,
    const hkSimdFloat32& sphereRadius,
    const hkVector4f& c,
    hkVector4f& pointOnSurface,
    hkVector4f& normal,
    hkSimdFloat32& signedDistance)
{
    hkVector4f d;
    d.setSub(localPos, c);
    const hkSimdFloat32 len2 = d.lengthSquared<3>();
    const hkSimdFloat32 lenInv = hkSimdFloat32::convert(sqrtInv_141e01b20<HK_ACC_23_BIT>(len2));
    d.mul(lenInv);
    const hkSimdFloat32 dlen = len2 * lenInv;
    pointOnSurface.setAddMul(c, d, sphereRadius);
    normal = d;
    signedDistance.setSub(dlen, sphereRadius);
}
}   // namespace f4m_141e01b20

// @f4 0x141e01bb0
namespace f4m_141e01bb0 {
union SphereParameters
{
    __m128 vector;
    struct
    {
        float x;
        float y;
        float z;
        float radius;
    } components;
};

struct Transform
{
    __m128 xAxis;
    __m128 yAxis;
    __m128 zAxis;
    __m128 translation;
};

struct SphereShape
{
    uint8_t shapeState[0x20];
    SphereParameters sphere;

    SphereShape* FUN_141e01bb0(const Transform& transform, SphereShape* storage) const;
};

SphereShape* FUN_141f89e00(SphereShape* storage, const SphereParameters& sphere);

SphereShape* SphereShape::FUN_141e01bb0(const Transform& transform, SphereShape* storage) const
{
    const __m128 center = sphere.vector;
    const __m128 y = _mm_shuffle_ps(center, center, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 x = _mm_shuffle_ps(center, center, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 z = _mm_shuffle_ps(center, center, _MM_SHUFFLE(2, 2, 2, 2));

    const __m128 scaledY = _mm_mul_ps(y, transform.yAxis);
    const __m128 scaledX = _mm_mul_ps(x, transform.xAxis);
    const __m128 scaledZ = _mm_mul_ps(z, transform.zAxis);
    SphereParameters result;
    result.vector = _mm_add_ps(_mm_add_ps(_mm_add_ps(scaledY, scaledX), scaledZ), transform.translation);
    result.components.radius = sphere.components.radius;
    return storage ? FUN_141f89e00(storage, result) : 0;
}
}   // namespace f4m_141e01bb0

// @f4 0x141e01c10
namespace f4m_141e01c10 {
struct hkSphere
{
    __m128 m_quad;
};

struct hclShapeBufferStorage
{
    char m_storage[512];
};

struct hclSphereShape
{
    char pad[0x20];
    hkSphere m_sphere; // 0x20
};

struct hkTransformf
{
    __m128 m_col0;       // 0x00
    __m128 m_col1;       // 0x10
    __m128 m_col2;       // 0x20
    __m128 m_translation; // 0x30
};

extern "C" void* FUN_141f89e00(hclShapeBufferStorage* buffer, const hkSphere* sphere);

// FUN_141e01c10: transforms the sphere by the given transform into the supplied buffer.
void* FUN_141e01c10(const hclSphereShape* shape, const hkTransformf* transform, hclShapeBufferStorage* buffer)
{
    const __m128 q = shape->m_sphere.m_quad;
    const __m128 y = _mm_shuffle_ps(q, q, 0x55);
    const __m128 x = _mm_shuffle_ps(q, q, 0x00);
    const __m128 z = _mm_shuffle_ps(q, q, 0xaa);
    const __m128 ry = _mm_mul_ps(y, transform->m_col1);
    const __m128 rx = _mm_mul_ps(x, transform->m_col0);
    const __m128 rz = _mm_mul_ps(z, transform->m_col2);

    hkSphere result;
    result.m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(ry, rx), rz), transform->m_translation);
    reinterpret_cast<float*>(&result.m_quad)[3] = reinterpret_cast<const float*>(&shape->m_sphere.m_quad)[3];

    if (buffer)
        return FUN_141f89e00(buffer, &result);
    return nullptr;
}
}   // namespace f4m_141e01c10

// @f4 0x141e01c70
namespace f4m_141e01c70 {
extern const __m128 DAT_143865680; // Four copies of single-precision epsilon.

class hkSphere
{
public:
    const hkSimdFloat32 getRadiusSimdReal() const { hkSimdFloat32 r; r.setFromFloat(m_pos.m_quad.m128_f32[3]); return r; }
    hkVector4f m_pos;
};

class hclShape
{
public:
    unsigned char pad00[0x20];
};

class hclSphereShape : public hclShape
{
public:
    void getClosestPoint4(const hkVector4f* const localPos, const hkVector4f& particleRadii, const unsigned short* const particleIndices,
                          hkVector4f* const pointOnSurface, hkVector4f* const normal, hkVector4f& signedDistance) const;

    hkSphere m_sphere;   // 0x20
};

// src: PC_PDB_2019 0x141e01c70
void hclSphereShape::getClosestPoint4(const hkVector4f* const localPos, const hkVector4f& particleRadii, const unsigned short* const particleIndices,
                                      hkVector4f* const pointOnSurface, hkVector4f* const normal, hkVector4f& signedDistance) const
{
    const hkVector4f& c = m_sphere.m_pos;
    const hkSimdFloat32 radius = m_sphere.getRadiusSimdReal();
    hkVector4f delta0;
    delta0.setSub(localPos[0], c);
    hkVector4f delta1;
    delta1.setSub(localPos[1], c);
    hkVector4f delta2;
    delta2.setSub(localPos[2], c);
    hkVector4f delta3;
    delta3.setSub(localPos[3], c);

    hkVector4f lengthSquared;
    hkVector4UtilImpl<hkFloat32>::dot3_4vs4(delta0, delta0, delta1, delta1,
        delta2, delta2, delta3, delta3, lengthSquared);
    lengthSquared.m_quad = _mm_add_ps(lengthSquared.m_quad, DAT_143865680);
    hkVector4f inverseLength;
    inverseLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lengthSquared);

    // Each lane holds the reciprocal length for one of the four offsets.
    hkVector4f lane0;
    lane0.setBroadcast<0>(inverseLength);
    hkVector4f lane1;
    lane1.setBroadcast<1>(inverseLength);
    hkVector4f lane2;
    lane2.setBroadcast<2>(inverseLength);
    hkVector4f lane3;
    lane3.setBroadcast<3>(inverseLength);
    delta0.mul(lane0);
    delta1.mul(lane1);
    delta2.mul(lane2);
    delta3.mul(lane3);

    hkVector4f surface0; surface0.setMul(delta0, radius); surface0.add(c);
    hkVector4f surface1; surface1.setMul(delta1, radius); surface1.add(c);
    hkVector4f surface2; surface2.setMul(delta2, radius); surface2.add(c);
    hkVector4f surface3; surface3.setMul(delta3, radius); surface3.add(c);
    pointOnSurface[0] = surface0;
    pointOnSurface[1] = surface1;
    pointOnSurface[2] = surface2;
    pointOnSurface[3] = surface3;

    normal[0] = delta0;
    normal[1] = delta1;
    // Q14: Form the distance between the two pairs of normal stores.
    const __m128 distance = _mm_sub_ps(
        _mm_mul_ps(inverseLength.m_quad, lengthSquared.m_quad), radius.m_real);
    normal[2] = delta2;
    normal[3] = delta3;
    signedDistance.m_quad = distance;
}
}   // namespace f4m_141e01c70

// @f4 0x141e01e10
namespace f4m_141e01e10 {
class hkSphere
{
public:
    __forceinline const hkVector4f& getPosition() const { return m_pos; }
    __forceinline const hkFloat32& getRadius() const { return m_pos(3); }

    hkVector4f m_pos;
};

class hclShape : public hkReferencedObject
{
public:
    int m_type;
};

class hclSphereShape : public hclShape
{
public:
    virtual void getClosestPoint4Virtual(
        const hkVector4f* const localPos,
        const hkVector4f& particleRadii,
        const unsigned short* const particleIndices,
        hkVector4f* const pointOnSurface,
        hkVector4f* const normal,
        hkVector4f& signedDistance) const;

    hkSphere m_sphere;
};

static __forceinline void computeSphereClosestPoint4(
    const hkVector4f* const localPos,
    const hkVector4f& /* particleRadii */,
    const hkSimdFloat32& sphereRadius,
    const hkVector4f& c,
    hkVector4f* const pointOnSurface,
    hkVector4f* const normal,
    hkVector4f& signedDistance)
{
    hkVector4f radiusVec;
    radiusVec.setAll(sphereRadius);

    hkVector4f delta0;
    delta0.setSub(localPos[0], c);
    hkVector4f delta1;
    delta1.setSub(localPos[1], c);
    hkVector4f delta2;
    delta2.setSub(localPos[2], c);
    hkVector4f delta3;
    delta3.setSub(localPos[3], c);

    hkVector4f lengthSquared;
    hkVector4UtilImpl<hkFloat32>::dot3_4vs4(
        delta0, delta0, delta1, delta1,
        delta2, delta2, delta3, delta3,
        lengthSquared);
    hkVector4f eps;
    eps.setAll(1.192092896e-07F);
    lengthSquared.add(eps);

    hkVector4f inverseLength;
    inverseLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lengthSquared);

    delta0.mul(inverseLength.getComponent<0>());
    delta1.mul(inverseLength.getComponent<1>());
    delta2.mul(inverseLength.getComponent<2>());
    delta3.mul(inverseLength.getComponent<3>());

    hkVector4f p0, p1, p2, p3;
    p0.setAddMul(c, delta0, sphereRadius);
    p1.setAddMul(c, delta1, sphereRadius);
    p2.setAddMul(c, delta2, sphereRadius);
    p3.setAddMul(c, delta3, sphereRadius);

    pointOnSurface[0] = p0;
    pointOnSurface[1] = p1;
    pointOnSurface[2] = p2;
    pointOnSurface[3] = p3;

    normal[0] = delta0;
    normal[1] = delta1;
    normal[2] = delta2;
    normal[3] = delta3;

    hkVector4f distance;
    distance.setMul(inverseLength, lengthSquared);
    distance.sub(radiusVec);
    signedDistance = distance;
}

// src: PC_PDB_2019 0x141e01e10
void hclSphereShape::getClosestPoint4Virtual(
    const hkVector4f* const localPos,
    const hkVector4f& particleRadii,
    const unsigned short* const /* particleIndices */,
    hkVector4f* const pointOnSurface,
    hkVector4f* const normal,
    hkVector4f& signedDistance) const
{
    hkSimdFloat32 radius;
    radius.setFromFloat(m_sphere.getRadius());
    computeSphereClosestPoint4(
        localPos, particleRadii, radius, m_sphere.getPosition(),
        pointOnSurface, normal, signedDistance);
}
}   // namespace f4m_141e01e10

// @f4 0x141e01fb0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141e01fb0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
extern const __declspec(align(16)) int DAT_142db9ea0[4];
extern const __declspec(align(16)) int DAT_142db9eb0[4];

struct hkSphere { hkVector4f pos; };

class hclSphereShape
{
public:
    virtual void getClosestPointVirtual_141e01fb0(
        hkVector4f const& localPos, hkSimdFloat32 const& particleRadius,
        unsigned short particleIndex,
        hkVector4f& pointOnSurface, hkVector4f& normal,
        hkSimdFloat32& signedDistance) const;
private:
    char m_pad0[24];
public:
    hkSphere m_sphere;
};

// src: PC_PDB_2019 0x141e01fb0
void hclSphereShape::getClosestPointVirtual_141e01fb0(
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
}   // namespace f4m_141e01fb0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
