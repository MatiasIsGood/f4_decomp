// src/f4staging/f4blk_1416f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1416f9040
namespace f4m_1416f9040 {
class MemoryAllocator {
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char DAT_14382a4d0[];

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((MemoryAllocator*)DAT_14382a4d0)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

struct SubObject {
    uint8_t bytes[0x10];
};
extern void FUN_1416dc710(SubObject* s, void* allocator);
extern void FUN_1416dc570(SubObject* s);

class Holder : public hkBaseObject {
public:
    uint64_t unk08;
    HkArray<uint32_t> values;     // +0x10
    SubObject sub;                // +0x20
};

void FUN_1416f9040(Holder* self)
{
    FUN_1416dc710(&self->sub, DAT_14382a4d0);
    FUN_1416dc570(&self->sub);
    self->values.~HkArray();
    self->hkBaseObject::~hkBaseObject();
}
}   // namespace f4m_1416f9040

// @f4 0x1416f90c0
namespace f4m_1416f90c0 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_1416f90c0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416f90c0

// @f4 0x1416f90f0
namespace f4m_1416f90f0 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_1416f90f0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416f90f0

// @f4 0x1416f9120
namespace f4m_1416f9120 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_1416f9120()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416f9120

// @f4 0x1416f9160
namespace f4m_1416f9160 {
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
void* FUN_1416f9160(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1416f9160

// @f4 0x1416f9190
namespace f4m_1416f9190 {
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
void* FUN_1416f9190(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1416f9190

// @f4 0x1416f91d0
namespace f4m_1416f91d0 {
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
void FUN_1416f91d0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1416f91d0

// @f4 0x1416f9220
namespace f4m_1416f9220 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

Object2* FUN_1416f9220(Object2* apArg1, Object* apArg2)
{
    if ((void*)apArg2->m0 != (void*)apArg1->m0)
    {
        void* value3 = apArg2->m0;
        void* value4 = apArg1->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            void* value2 = apArg1->m0;
            HkAddReference(apArg2->m0);
            value3 = value;
            value4 = value2;
        }
        apArg1->m0 = value3;
        if (value4 != 0)
        {
            HkRemoveReference(value4);
        }
    }
    return apArg1;
}
}   // namespace f4m_1416f9220

// @f4 0x1416f92b0
namespace f4m_1416f92b0 {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject_1416f92b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct hkRefPtr_1416f92b0
{
    void FUN_1416f92b0(const hkRefPtr_1416f92b0& other);

    hkReferencedObject_1416f92b0* object;
};

// operator=: takes a reference to the other object, drops the old one.
void hkRefPtr_1416f92b0::FUN_1416f92b0(const hkRefPtr_1416f92b0& other)
{
    if (other.object)
        other.object->AddReference();
    if (object)
        object->RemoveReference();
    object = other.object;

}
}   // namespace f4m_1416f92b0

// @f4 0x1416f9350
namespace f4m_1416f9350 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1416f9350(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416f9350

// @f4 0x1416f9760
namespace f4m_1416f9760 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1416f8f60(void*, int);

void* FUN_1416f9760(void* apArg1, int apArg2)
{
    FUN_1416f8f60((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416f9760

// @f4 0x1416f97c0
namespace f4m_1416f97c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416f8980(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416f97c0(void* apArg1, int apArg2)
{
    FUN_1416f8980(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416f97c0

// @f4 0x1416f9820
namespace f4m_1416f9820 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416f9820 {
    hkRefPtr_1416f9820& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1416f9820& hkRefPtr_1416f9820::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_1416f9820

// @f4 0x1416f9890
namespace f4m_1416f9890 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSBehaviorGraphSwapSingleton (src: RTTI)
struct BSBehaviorGraphSwapSingleton {
    const void* const* vtable;
    const void* const* vtableIBehaviorGraphSymbolSwapSingleton;
};

// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6B@
extern const void* const DAT_142dc17f8[];
// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6BIBehaviorGraphSymbolSwapSingleton@@@
extern const void* const DAT_142dc1818[];
extern void* DAT_145a58600;
void FUN_1418a4de0(void* object);
void FUN_1418a4790(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSBehaviorGraphSwapSingleton vtable)
BSBehaviorGraphSwapSingleton* BSBehaviorGraphSwapSingleton_ScalarDeletingDestructor(BSBehaviorGraphSwapSingleton* object, uint32_t flags)
{
    object->vtable = DAT_142dc17f8;
    object->vtableIBehaviorGraphSymbolSwapSingleton = DAT_142dc1818;
    DAT_145a58600 = 0;
    FUN_1418a4de0(&object->vtableIBehaviorGraphSymbolSwapSingleton);
    FUN_1418a4790(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416f9890

// @f4 0x1416f9920
namespace f4m_1416f9920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416f8df0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416f9920(void* apArg1, int apArg2)
{
    FUN_1416f8df0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416f9920

// @f4 0x1416f9980
namespace f4m_1416f9980 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b03590;
void* FUN_1416f8440(void*);
void* FUN_141710dc0(void*, Object*);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);

Object* FUN_1416f9980(Object* apArg1, int apArg2)
{
    if (apArg1->m40 > 0 || apArg1->m41 != 0)
    {
        FUN_141710dc0(DAT_145b03590, apArg1);
    }
    FUN_1416f8440(&apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416f9980

// @f4 0x1416f9a00
namespace f4m_1416f9a00 {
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

extern void FUN_14173bce0(hkReferencedObject* self);

void* FUN_1416f9a00(hkReferencedObject* self, unsigned int flags)
{
    FUN_14173bce0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x60);
    }
    return self;
}
}   // namespace f4m_1416f9a00

// @f4 0x1416f9a60
namespace f4m_1416f9a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1418a4790(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416f9a60(void* apArg1, int apArg2)
{
    FUN_1418a4790(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416f9a60

// @f4 0x1416f9ac0
namespace f4m_1416f9ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1418a4de0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416f9ac0(void* apArg1, int apArg2)
{
    FUN_1418a4de0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416f9ac0

// @f4 0x1416f9b20
namespace f4m_1416f9b20 {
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

extern void FUN_1416f9040(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1416f9b20(hkReferencedObject* self, unsigned int flags)
{
    FUN_1416f9040(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace f4m_1416f9b20

// @f4 0x1416f9b80
namespace f4m_1416f9b80 {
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

extern void FUN_1416f9040(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1416f9b80(hkReferencedObject* self, unsigned int flags)
{
    FUN_1416f9040(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace f4m_1416f9b80

// @f4 0x1416f9be0
namespace f4m_1416f9be0 {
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

extern void FUN_1416f9040(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1416f9be0(hkReferencedObject* self, unsigned int flags)
{
    FUN_1416f9040(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace f4m_1416f9be0

// @f4 0x1416f9c40
namespace f4m_1416f9c40 {
struct Object_1416f9c40;
struct Object2_1416f9c40;
struct Object3_1416f9c40;

struct Object_1416f9c40
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
};

struct Object2_1416f9c40
{
    uint8_t pad0[0x58];
    Object3_1416f9c40* m58; // +0x58
};

struct Object3_1416f9c40
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*, int);
};

extern int DAT_145b02960;
void* FUN_1416f9040(void*, int);

void* FUN_1416f9c40(Object_1416f9c40* apArg1, int apArg2)
{
    FUN_1416f9040(apArg1, apArg2);
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2_1416f9c40* result2 = (Object2_1416f9c40*)((Object2_1416f9c40*)TlsGetValue(DAT_145b02960));
        result2->m58->unk10(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace f4m_1416f9c40

// @f4 0x1416f9cd0
namespace f4m_1416f9cd0 {
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c62ea8[];

// src: PDB 1.10.155
struct SubGraphCharacterPropertySymbolMap;

// src: PDB 1.10.155
struct SymbolMapCollection {
    void* spEventSymbolMap;
    void* spVariableSymbolMap;
    SubGraphCharacterPropertySymbolMap* spCharacterPropertySymbolMap;
};

// src: PDB 1.10.155
struct SymbolMapTuple {
    const void* First;
    SymbolMapCollection Second;
};

extern "C" void FUN_1416f8320(SymbolMapCollection* dest, const SymbolMapCollection& src);

// src: PDB 1.10.155
struct SmallArrayCore {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    union {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[40];
    } ExtendedBuffer;
};

// src: PDB 1.10.155
struct SymbolMapArray : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
};

uint32_t FUN_1416f9cd0(SymbolMapArray* thisPtr, const SymbolMapTuple& value)  // src: PDB 1.10.155
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(thisPtr);
    uint32_t index = thisPtr->BSTArrayBase::AddUninitialized(
        functor, thisPtr->ExtendedBuffer.Core.uiAllocSize, sizeof(SymbolMapTuple));
    *reinterpret_cast<const void**>(&functor) = DAT_142c496c8;
    if (index != 0xFFFFFFFFu)
    {
        SmallArrayCore& core = thisPtr->ExtendedBuffer.Core;
        void* storage = core.uiUsingInternalBuffer ? static_cast<void*>(&core.Buffer) : core.Buffer.pExternal;
        SymbolMapTuple* element = reinterpret_cast<SymbolMapTuple*>(
            static_cast<unsigned char*>(storage) + index * sizeof(SymbolMapTuple));
        if (element != nullptr)
        {
            element->First = value.First;
            FUN_1416f8320(&element->Second, value.Second);
        }
    }
    return index;
}
}   // namespace f4m_1416f9cd0

// @f4 0x1416f9d70
namespace f4m_1416f9d70 {
void* FUN_1416fbf60(void*, void*);

int FUN_1416f9d70(void* apArg1, void* apArg2)
{
    void* result = FUN_1416fbf60(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_1416f9d70

// @f4 0x1416f9da0
namespace f4m_1416f9da0 {
class Shared_1416f9da0
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref_1416f9da0
{
    Shared_1416f9da0* object;
};

struct Pool_1416fc080
{
    char pad00[0x30];
    int count;                      // 0x30
};

void* PoolAlloc_1416fc080(Pool_1416fc080* pool);

int FUN_1416f9da0(Pool_1416fc080* pool, Ref_1416f9da0* ref)
{
    Ref_1416f9da0* slot = (Ref_1416f9da0*)PoolAlloc_1416fc080(pool);
    if (slot)
    {
        Shared_1416f9da0* p = ref->object;
        if (p)
            p->AddRef();
        slot->object = ref->object;
    }
    return pool->count - 1;
}
}   // namespace f4m_1416f9da0

// @f4 0x1416f9e00
namespace f4m_1416f9e00 {
// FUN_1416f9e00: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void FUN_1416fba60(void* object, void* argument);
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_1416f9e00(char* object, void* argument)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x73;
    FUN_1416fba60(object + 0x80, argument);
    DAT_146a8c9c0 = previous;
}
}   // namespace f4m_1416f9e00

// @f4 0x1416f9e50
namespace f4m_1416f9e50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing1416f9e50 {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1416f9e50(LockFreePointerRing1416f9e50* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1416f9e50

// @f4 0x1416f9f10
namespace f4m_1416f9f10 {
uint64_t FUN_141b10d80(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c62ea8[];

uint64_t FUN_1416f9f10(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c62ea8);
    const uint64_t callResult1 = FUN_141b10d80((arg1 + 0x28), reinterpret_cast<uintptr_t>(&localState1), (value1 & ~(1u << 31)), 0x20);
    return callResult1;
}
}   // namespace f4m_1416f9f10

// @f4 0x1416f9f50
namespace f4m_1416f9f50 {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_BehaviorGraphSwapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace f4m_1416f9f50

// @f4 0x1416f9f90
namespace f4m_1416f9f90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_1416f9f90;
struct Object2_1416f9f90;
struct Object3_1416f9f90;

struct Object_1416f9f90
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2_1416f9f90
{
    void* m0; // +0x0
};

struct Object3_1416f9f90
{
    void* m0; // +0x0
};


void* FUN_1416f9e50(void*, Object3_1416f9f90*);
Object3_1416f9f90* FUN_1416fb330(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTrans in the 2019 PC symbols; placeholder name kept (template: BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionD)
bool FUN_1416f9f90(Object_1416f9f90* apArg1, Object2_1416f9f90* apArg2)
{
    Object3_1416f9f90* result = (Object3_1416f9f90*)(FUN_1416fb330(&apArg1->m800, apArg2));
    if (result == 0)
    {
        return 0;
    }
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (result->m0 != 0)
    {
        HkRemoveReference(result->m0);
    }
    result->m0 = apArg2->m0;
    FUN_1416f9e50(&apArg1->m200, result);
    return true;
}
}   // namespace f4m_1416f9f90
