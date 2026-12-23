// src/f4staging/f4blk_1417c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1417cf050
namespace f4m_1417cf050 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);

void FUN_1417cf050(int64_t *argument1,int64_t argument2)



{

  int *destination1;

  uint64_t *value2;

  

  if (argument2 != 0) {

    *(int *)(argument2 + 0xc) = *(int *)(argument2 + 0xc) + 1;

  }

  value2 = (uint64_t *)*argument1;

  if (value2 != (uint64_t *)0x0) {

    destination1 = (int *)((int64_t)value2 + 0xc);

    *destination1 = *destination1 + -1;

    if (*destination1 == 0) {

      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));

      *argument1 = argument2;

      return;

    }

  }

  *argument1 = argument2;

  return;

}
}   // namespace f4m_1417cf050

// @f4 0x1417cf280
namespace f4m_1417cf280 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8198[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* FUN_1417cf280(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8198);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff));             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cf280

// @f4 0x1417cf330
namespace f4m_1417cf330 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8698[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* FUN_1417cf330(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8698);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cf330

// @f4 0x1417cf490
namespace f4m_1417cf490 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkDataArrayImpl;

class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase_1417cf490
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* FUN_1417cf490(uint32_t flags);
    hkArrayBase_1417cf490<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::FUN_1417cf490(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<hkDataArrayImpl*>;
}   // namespace f4m_1417cf490

// @f4 0x1417cf540
namespace f4m_1417cf540 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 8 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8b98[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* FUN_1417cf540(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8b98);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 8);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cf540

// @f4 0x1417cf5f0
namespace f4m_1417cf5f0 {
struct Result2;
class Type1_58;

struct Result2
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int DAT_145b02960;
extern char DAT_14382a4d0[];
void FUN_1416dc710(unsigned __int64, void*);
void FUN_1416dc570(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 FUN_1417cf5f0(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	FUN_1416dc710(auiArg0, DAT_14382a4d0);
	FUN_1416dc570(auiArg0);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result2* r2 = (Result2*)TlsGetValue(DAT_145b02960);
	r2->p58->V2(auiArg0, 0x10);
	}
	}
	return auiArg0;
}
}   // namespace f4m_1417cf5f0

// @f4 0x1417cf650
namespace f4m_1417cf650 {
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

extern void FUN_1417ce530(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1417cf650(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417ce530(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1417cf650

// @f4 0x1417cf6b0
namespace f4m_1417cf6b0 {
extern const void* const DAT_142dc8558[];
extern const void* const DAT_142dc79b0[];
extern uint32_t DAT_145b02960;
extern void* (__stdcall* DAT_142c175d0)(uint32_t index);

struct RefCounted_1417cf6b0 {
    virtual void unk00(int flags);
    uint32_t unk08;
    uint32_t refCount;   
};

struct ArrayOfTuples_1417cf6b0 {
    const void* const* vtable;   
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t field10;
    uint32_t unk14;
    RefCounted_1417cf6b0* unk18;           
    uint64_t unk20;
    RefCounted_1417cf6b0* unk28;           
};

struct Object_1417cf6b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* memory, uint32_t size);
};

struct TlsBlock_1417cf6b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object_1417cf6b0* allocator;   
};

void* FUN_1417cf6b0(ArrayOfTuples_1417cf6b0* object, uint32_t flags)
{
    object->vtable = DAT_142dc8558;

    RefCounted_1417cf6b0* first = object->unk18;
    if (first != 0 && --first->refCount == 0)
        first->unk00(1);

    RefCounted_1417cf6b0* second = object->unk28;
    if (second != 0 && --second->refCount == 0)
        second->unk00(1);

    object->vtable = DAT_142dc79b0;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        uint16_t stored = *(uint16_t*)((uint8_t*)object + 0xa);
        if (stored != 0xffff)
            size = stored;

        TlsBlock_1417cf6b0* tls = (TlsBlock_1417cf6b0*)DAT_142c175d0(DAT_145b02960);
        Object_1417cf6b0* allocator = tls->allocator;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1417cf6b0

// @f4 0x1417cf750
namespace f4m_1417cf750 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};



class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase_1417cf750
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* FUN_1417cf750(uint32_t flags);
    hkArrayBase_1417cf750<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::FUN_1417cf750(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<unsigned char>;
}   // namespace f4m_1417cf750

// @f4 0x1417cf800
namespace f4m_1417cf800 {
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

extern void FUN_1417ce720(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1417cf800(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417ce720(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1417cf800

// @f4 0x1417cf860
namespace f4m_1417cf860 {
class DispatchInterface1417cf860_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern uint32_t DAT_145b02960;

uint64_t FUN_1417cf860(uint64_t arg1, uint64_t arg2)
{
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        if (!(arg1 == 0)) {
            const uint32_t value191 = DAT_145b02960;
            const uint64_t callResult251 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value191)));
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(callResult251 + 0x58);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface1417cf860_2f*>(value401)->Invoke(arg1, 0x18);
        }
    }
    return arg1;
}
}   // namespace f4m_1417cf860

// @f4 0x1417cf8a0
namespace f4m_1417cf8a0 {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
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
extern void* DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* FUN_1417cf8a0(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x18;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(DAT_145b02960);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_1417cf8a0

// @f4 0x1417cf900
namespace f4m_1417cf900 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: RTTI (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_externalCount;  // 08
    uint16_t m_memSize;        // 0a 0xffff: allocated with the class size
    int m_count;               // 0c
};


// src: RTTI (StructArrayImplementation::Object, the hkDataObject view of one element of a struct array)
class StructArrayImplementation
{
public:
    class Object : public hkDataRefCounted
    {
    public:
        Object* ScalarDeletingDestructor(unsigned int flags);

        static void operator delete(void* p)
        {
            Object* object = static_cast<Object*>(p);
            int size = object->m_memSize == 0xffff ? sizeof(Object) : object->m_memSize;
            hkMemoryRouter::getInstance().heap().blockFree(p, size);
        }

        StructArrayImplementation* m_impl;  // 10
        int m_index;                        // 18
    };
};

// src: RTTI, virtual slot 0 (scalar deleting destructor)
StructArrayImplementation::Object* StructArrayImplementation::Object::ScalarDeletingDestructor(unsigned int flags)
{
    this->Object::~Object();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cf900

// @f4 0x1417cf960
namespace f4m_1417cf960 {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int DAT_145b02960;
void FUN_1417cc040();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 FUN_1417cf960(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	FUN_1417cc040();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(DAT_145b02960);
	r1->p58->V2(auiArg0, 0xb8);
	}
	}
	return auiArg0;
}
}   // namespace f4m_1417cf960

// @f4 0x1417cf9b0
namespace f4m_1417cf9b0 {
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

extern void FUN_1417ce860(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1417cf9b0(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417ce860(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1417cf9b0

// @f4 0x1417cfa10
namespace f4m_1417cfa10 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8698[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* FUN_1417cfa10(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8698);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cfa10

// @f4 0x1417cfac0
namespace f4m_1417cfac0 {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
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
extern void* DAT_142dc79b0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* FUN_1417cfac0(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = DAT_142dc79b0;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x28;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(DAT_145b02960);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_1417cfac0

// @f4 0x1417cfb20
namespace f4m_1417cfb20 {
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

extern void FUN_1417ce990(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1417cfb20(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417ce990(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x40);
    }
    return self;
}
}   // namespace f4m_1417cfb20

// @f4 0x1417cfb80
namespace f4m_1417cfb80 {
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

extern void FUN_1417cea90(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_1417cfb80(hkReferencedObject* self, unsigned int flags)
{
    FUN_1417cea90(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x48);
    }
    return self;
}
}   // namespace f4m_1417cfb80

// @f4 0x1417cfbe0
namespace f4m_1417cfbe0 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8a58[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* FUN_1417cfbe0(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8a58);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cfbe0

// @f4 0x1417cfc90
namespace f4m_1417cfc90 {
// ArrayOfTuplesImplementation::View::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char DAT_142dc79b0[];  // hkDataRefCounted::`vftable'
extern unsigned DAT_145b02960;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// src: PDB 1.10.155 hkDataRefCounted (the base whose fields this destructor uses)
struct View
{
    const unsigned char* vftable;              // 0x00
    unsigned char padding[2];                  // 0x08
    unsigned short m_memSizeAndExternalCount;  // 0x0a (high half of the dword)
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
View* FUN_1417cfc90(View* self, char flags)
{
    self->vftable = DAT_142dc79b0;
    if ((flags & 1) != 0)
    {
        unsigned int size = 32;
        if (self->m_memSizeAndExternalCount != (unsigned short)0xffff)
            size = self->m_memSizeAndExternalCount;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        router->m_heap->blockFree(self, (int)size);
    }
    return self;
}
}   // namespace f4m_1417cfc90

// @f4 0x1417cfcf0
namespace f4m_1417cfcf0 {
// src: PC_PDB_2019 0x1417cfcf0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
extern unsigned long DAT_145b02960;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataArrayImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1417cfcf0(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataArrayImpl::FUN_1417cfcf0(unsigned int auiFlags)
{
    this->hkDataArrayImpl::~hkDataArrayImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cfcf0

// @f4 0x1417cfd50
namespace f4m_1417cfd50 {
// src: PC_PDB_2019 0x1417cfd50
// hkDataClassDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassDict : public hkReferencedObject
{
public:
    virtual ~hkDataClassDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1417cfd50(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataClassDict::FUN_1417cfd50(unsigned int auiFlags)
{
    this->hkDataClassDict::~hkDataClassDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cfd50

// @f4 0x1417cfdb0
namespace f4m_1417cfdb0 {
// src: PC_PDB_2019 0x1417cfdb0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
extern unsigned long DAT_145b02960;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataClassImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1417cfdb0(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataClassImpl::FUN_1417cfdb0(unsigned int auiFlags)
{
    this->hkDataClassImpl::~hkDataClassImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cfdb0

// @f4 0x1417cfe10
namespace f4m_1417cfe10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc7ec8[];
void FUN_1417d6ad0(Object*, int);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* FUN_1417cfe10(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dc7ec8;
    FUN_1417d6ad0(apArg1, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (--apArg1->m10->mc == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142dc79b0;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = (Object3*)TlsGetValue(DAT_145b02960);
        result3->m58->vf2(apArg1, value4);
    }
    return apArg1;
}
}   // namespace f4m_1417cfe10

// @f4 0x1417cfea0
namespace f4m_1417cfea0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}
    uint16_t m_pad08;                   // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

// src: PC_PDB_2019 0x1417cfea0
class __declspec(novtable) hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataObjectImpl* object = static_cast<hkDataObjectImpl*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_1417cfea0(uint32_t flags);
};

void* hkDataObjectImpl::FUN_1417cfea0(uint32_t flags)
{
    this->hkDataObjectImpl::~hkDataObjectImpl();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1417cfea0

// @f4 0x1417cff00
namespace f4m_1417cff00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_count == 0xFFFF ? (int)nbytes : object->m_count);
    }

    void* FUN_1417cff00(uint32_t flags);

    uint16_t m_memSize;     // 0x08
    uint16_t m_count;       // 0x0a
    uint32_t pad0c;
};

void* hkDataRefCounted::FUN_1417cff00(uint32_t flags)
{
    this->hkDataRefCounted::~hkDataRefCounted();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1417cff00

// @f4 0x1417cff60
namespace f4m_1417cff60 {
// src: PC_PDB_2019 0x1417cff60
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
extern unsigned long DAT_145b02960;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorld : public hkReferencedObject
{
public:
    virtual ~hkDataWorld() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorld) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1417cff60(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataWorld::FUN_1417cff60(unsigned int auiFlags)
{
    this->hkDataWorld::~hkDataWorld();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cff60

// @f4 0x1417cffc0
namespace f4m_1417cffc0 {
// src: PC_PDB_2019 0x1417cffc0
// hkDataWorldDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorldDict : public hkReferencedObject
{
public:
    virtual ~hkDataWorldDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorldDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1417cffc0(unsigned int auiFlags);

    uint8_t unk10[0x120 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataWorldDict::FUN_1417cffc0(unsigned int auiFlags)
{
    this->hkDataWorldDict::~hkDataWorldDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cffc0
