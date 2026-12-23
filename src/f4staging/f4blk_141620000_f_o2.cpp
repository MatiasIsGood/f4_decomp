// src/f4staging/f4blk_141620000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14162f160
namespace f4m_14162f160 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hkaSkeleton::LocalFrameOnBone>(hkaSkeleton::LocalFrameOnBone* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
}
}   // namespace f4m_14162f160

// @f4 0x14162f1e0
namespace f4m_14162f1e0 {
// src: PC_PDB_2019 0x14162f1e0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkaSkeleton
{
	class Partition
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~Partition();
}

template void hkArrayUtil::destruct<hkaSkeleton::Partition>(hkaSkeleton::Partition* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14162f1e0

// @f4 0x14162f220
namespace f4m_14162f220 {
// FUN_14162f220: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_14162f220(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_14162f220<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_14162f220

// @f4 0x14162f2b0
namespace f4m_14162f2b0 {
void FUN_1414b01c0(void** element);

// src: reasoned name, processes pointer slots from the last element to the first.
void ProcessPointerSlotsInReverse(void** elements, int32_t count)
{
    for (int32_t index = count - 1; index >= 0; --index) {
        FUN_1414b01c0(&elements[index]);
    }
}
}   // namespace f4m_14162f2b0

// @f4 0x14162f2f0
namespace f4m_14162f2f0 {
// src: PC_PDB_2019 0x14162f2f0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14162f2f0

// @f4 0x14162f3f0
namespace f4m_14162f3f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class Allocator_14162f3f0 {
public:
    virtual void Slot00();
    virtual void* Slot01(unsigned int size);
};

// src: reasoned; the per-thread context keeps its allocator at +0x58
struct ThreadContext_14162f3f0 {
    char unk00[0x58];
    Allocator_14162f3f0* allocator;  // 58
};

// src: Windows import (TlsGetValue); allocates count 24-byte items from this thread allocator (slot 1). Name unknown.
void* FUN_14162f3f0(unsigned int count)
{
    ThreadContext_14162f3f0* context = static_cast<ThreadContext_14162f3f0*>(TlsGetValue(DAT_145b02960));
    return context->allocator->Slot01(count * 24);
}
}   // namespace f4m_14162f3f0

// @f4 0x14162f420
namespace f4m_14162f420 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* FUN_14162f420(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_14162f420

// @f4 0x14162f470
namespace f4m_14162f470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[12]; };

Elem* FUN_14162f470(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_14162f470

// @f4 0x14162f4c0
namespace f4m_14162f4c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint16_t d[3]; };

Elem* FUN_14162f4c0(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_14162f4c0

// @f4 0x14162f510
namespace f4m_14162f510 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1414aea50(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void FUN_14162f510(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    FUN_1414aea50(r->m_heap, p);
}
}   // namespace f4m_14162f510

// @f4 0x14162f540
namespace f4m_14162f540 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;

// The per-thread data block, reached through the thread's slot.  src: reasoned name
struct ThreadBlock {
    char pad00[0x58];
    class Dispatcher* dispatcher;  // 0x58
};

// The interface the thread dispatcher implements.  src: reasoned name
class Dispatcher {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void Dispatch(void* owner, uint32_t offset);  // 0x10
};

// Hands the item to the thread's dispatcher at a 0x18-byte stride.
void FUN_14162f540(void* owner, unsigned int index)
{
    ThreadBlock* block = (ThreadBlock*)TlsGetValue(DAT_145b02960);
    block->dispatcher->Dispatch(owner, index * 0x18);
}
}   // namespace f4m_14162f540

// @f4 0x14162f580
namespace f4m_14162f580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<short>(short* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(short)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_14162f580

// @f4 0x14162f5f0
namespace f4m_14162f5f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct LifoAllocator_14162f5f0
{
    void* vtable;
    uint64_t unk08;
    int slabSize;
    uint32_t unk14;
    char* cur;
    char* end;
    char* firstNonLifoEnd;
};

void FUN_141507190(LifoAllocator_14162f5f0* allocator, void* p, int numBytes);

void FUN_14162f5f0(void* p, int count)
{
    int numBytes = (count * 96 + 127) & ~127;
    LifoAllocator_14162f5f0* allocator = static_cast<LifoAllocator_14162f5f0*>(TlsGetValue(DAT_145b02960));
    int alignedSize = (numBytes + 15) & ~15;
    if (numBytes <= allocator->slabSize && static_cast<char*>(p) + alignedSize == allocator->cur &&
        allocator->firstNonLifoEnd != p)
    {
        allocator->cur = static_cast<char*>(p);
    }
    else
    {
        FUN_141507190(allocator, p, alignedSize);
    }
}
}   // namespace f4m_14162f5f0

// @f4 0x14162f660
namespace f4m_14162f660 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void blockFree(void* p, int rounded)
    {
        int size = (rounded + 15) & 0xfffffff0;
        if (rounded > m_slabSize || (char*)p + size != (char*)m_cur || m_firstNonLifoEnd == p)
            slowBlockFree(p, size);
        else
            m_cur = p;
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

namespace hkbGeneratorOutputUtils
{
struct TrackInfo
{
    short m_capacity;
    short m_elementSizeBytes;
    signed char m_flags;
    signed char m_type;
};
}

template<typename T>
void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x14162f660
template<>
void hkDeallocateStack<hkbGeneratorOutputUtils::TrackInfo>(hkbGeneratorOutputUtils::TrackInfo* ptr, int n)
{
    int rounded = (n * (int)sizeof(hkbGeneratorOutputUtils::TrackInfo) + 127) & 0xffffff80;
    static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960))->blockFree(ptr, rounded);
}
}   // namespace f4m_14162f660

// @f4 0x14162f790
namespace f4m_14162f790 {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *DAT_142dbf2b0;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *FUN_14160d760();
void FUN_141646cb0(void *manager, void *creator, RegisterObject **registered);

void *FUN_14162f790(RegisterObject *self, void *creator)
{
    self->vtable = &DAT_142dbf2b0;

    RegisterObject *registered = self;
    FUN_141646cb0(&FUN_14160d760()->unk008, creator, &registered);

    return self;
}
}   // namespace f4m_14162f790

// @f4 0x14162f7e0
namespace f4m_14162f7e0 {
// Stand-in for the member at 0x18; its constructor is FUN_141b10d00 (one of the BSTArray constructors listed in BSTArray.h).
class Member_FUN_141b10d00
{
public:
    Member_FUN_141b10d00();

    void* data[3];
};

class Container_14162f7e0
{
public:
    Container_14162f7e0(uint32_t first, uint32_t second);

    void* pointer00;               // 0x00
    uint64_t value08;              // 0x08
    uint32_t value10;              // 0x10
    Member_FUN_141b10d00 member;   // 0x18
};

void FUN_1416421b0(Container_14162f7e0* container, uint32_t first, uint32_t second);

// Clears the header fields, constructs the member, then initialises through FUN_1416421b0.
Container_14162f7e0::Container_14162f7e0(uint32_t first, uint32_t second) : pointer00(0), value08(0), value10(0)
{
    FUN_1416421b0(this, first, second);
}
}   // namespace f4m_14162f7e0

// @f4 0x14162f830
namespace f4m_14162f830 {
struct Sub { uint64_t unk; };
extern "C" void FUN_141b10d00(Sub* s);
extern "C" void FUN_141642240(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        FUN_141b10d00(&sub18);
        FUN_141642240(this, a, b);
    }
};
Obj* FUN_14162f830(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->sub18);
    FUN_141642240(self, a, b);
    return self;
}
}   // namespace f4m_14162f830

// @f4 0x14162f880
namespace f4m_14162f880 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BShkbUtils::SavedLayerData>: a BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>.
class BShkbUtils_SavedLayerDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapArray* BShkbUtils_SavedLayerDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace f4m_14162f880

// @f4 0x14162f8f0
namespace f4m_14162f8f0 {
void FUN_14162fbb0(void* apThis);

void* FUN_14162f8f0(void* apThis)
{
	FUN_14162fbb0(apThis);
	return apThis;
}
}   // namespace f4m_14162f8f0

// @f4 0x14162f910
namespace f4m_14162f910 {
struct InitializedOwner14162f910 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner14162f910* FUN_14162f910(InitializedOwner14162f910* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_14162f910

// @f4 0x14162f940
namespace f4m_14162f940 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162f940: construct the array allocator and base, then return it.
void* FUN_14162f940(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f940

// @f4 0x14162f960
namespace f4m_14162f960 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162f960: construct the array allocator and base, then return it.
void* FUN_14162f960(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f960

// @f4 0x14162f980
namespace f4m_14162f980 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162f980: construct the array allocator and base, then return it.
void* FUN_14162f980(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f980

// @f4 0x14162f9a0
namespace f4m_14162f9a0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162f9a0: construct the array allocator and base, then return it.
void* FUN_14162f9a0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f9a0

// @f4 0x14162f9c0
namespace f4m_14162f9c0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162f9c0: construct the array allocator and base, then return it.
void* FUN_14162f9c0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f9c0

// @f4 0x14162f9e0
namespace f4m_14162f9e0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162f9e0: construct the array allocator and base, then return it.
void* FUN_14162f9e0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162f9e0

// @f4 0x14162fa00
namespace f4m_14162fa00 {
void FUN_141b10d00(void*);

void* FUN_14162fa00(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_14162fa00

// @f4 0x14162fa30
namespace f4m_14162fa30 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162fa30: construct the array allocator and base, then return it.
void* FUN_14162fa30(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162fa30

// @f4 0x14162fa50
namespace f4m_14162fa50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162fa50: construct the array allocator and base, then return it.
void* FUN_14162fa50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162fa50

// @f4 0x14162fa70
namespace f4m_14162fa70 {
void FUN_141b10d00(void*);

void* FUN_14162fa70(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_14162fa70

// @f4 0x14162faa0
namespace f4m_14162faa0 {
struct Sub { uint64_t unk; };
extern "C" void FUN_141b10d00(Sub* s);
extern "C" void FUN_1416421b0(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        FUN_141b10d00(&sub18);
        FUN_1416421b0(this, a, b);
    }
};
Obj* FUN_14162faa0(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->sub18);
    FUN_1416421b0(self, a, b);
    return self;
}
}   // namespace f4m_14162faa0

// @f4 0x14162faf0
namespace f4m_14162faf0 {
struct Sub { uint64_t unk; };
extern "C" void FUN_141b10d00(Sub* s);
extern "C" void FUN_141642240(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        FUN_141b10d00(&sub18);
        FUN_141642240(this, a, b);
    }
};
Obj* FUN_14162faf0(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->sub18);
    FUN_141642240(self, a, b);
    return self;
}
}   // namespace f4m_14162faf0

// @f4 0x14162fb40
namespace f4m_14162fb40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
class BShkbUtils_SavedLayerDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapBSTArray* BShkbUtils_SavedLayerDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace f4m_14162fb40

// @f4 0x14162fca0
namespace f4m_14162fca0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_14162fca0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14162fca0

// @f4 0x14162fcd0
namespace f4m_14162fcd0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162fcd0: construct the array allocator and base, then return it.
void* FUN_14162fcd0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162fcd0

// @f4 0x14162fcf0
namespace f4m_14162fcf0 {
void FUN_141b10d00(void*);

void* FUN_14162fcf0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14162fcf0

// @f4 0x14162fd20
namespace f4m_14162fd20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14162fd20: construct the array allocator and base, then return it.
void* FUN_14162fd20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14162fd20

// @f4 0x14162fdf0
namespace f4m_14162fdf0 {
void FUN_1416308a0(void* apThis);

void* FUN_14162fdf0(void* apThis)
{
	FUN_1416308a0(apThis);
	return apThis;
}
}   // namespace f4m_14162fdf0

// @f4 0x14162fe10
namespace f4m_14162fe10 {
void FUN_141630990(void* apThis);

void* FUN_14162fe10(void* apThis)
{
	FUN_141630990(apThis);
	return apThis;
}
}   // namespace f4m_14162fe10

// @f4 0x14162fe30
namespace f4m_14162fe30 {
void FUN_141630a80(void* apThis);

void* FUN_14162fe30(void* apThis)
{
	FUN_141630a80(apThis);
	return apThis;
}
}   // namespace f4m_14162fe30

// @f4 0x14162fe50
namespace f4m_14162fe50 {
void FUN_141630b70(void* apThis);

void* FUN_14162fe50(void* apThis)
{
	FUN_141630b70(apThis);
	return apThis;
}
}   // namespace f4m_14162fe50

// @f4 0x14162fe70
namespace f4m_14162fe70 {
void FUN_141630c60(void* apThis);

void* FUN_14162fe70(void* apThis)
{
	FUN_141630c60(apThis);
	return apThis;
}
}   // namespace f4m_14162fe70

// @f4 0x14162fe90
namespace f4m_14162fe90 {
extern const char DAT_14382b67c[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_14162fe90(Entry* entry)
{
    entry->field_10 = DAT_14382b67c;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_14162fe90

// @f4 0x14162fef0
namespace f4m_14162fef0 {
void FUN_141630dc0(void* apThis);

void* FUN_14162fef0(void* apThis)
{
	FUN_141630dc0(apThis);
	return apThis;
}
}   // namespace f4m_14162fef0

// @f4 0x14162ff10
namespace f4m_14162ff10 {
void FUN_141630eb0(void* apThis);

void* FUN_14162ff10(void* apThis)
{
	FUN_141630eb0(apThis);
	return apThis;
}
}   // namespace f4m_14162ff10

// @f4 0x14162ff30
namespace f4m_14162ff30 {
void FUN_141630fa0(void* apThis);

void* FUN_14162ff30(void* apThis)
{
	FUN_141630fa0(apThis);
	return apThis;
}
}   // namespace f4m_14162ff30

// @f4 0x14162ff50
namespace f4m_14162ff50 {
void FUN_141631090(void* apThis);

void* FUN_14162ff50(void* apThis)
{
	FUN_141631090(apThis);
	return apThis;
}
}   // namespace f4m_14162ff50

// @f4 0x14162ff70
namespace f4m_14162ff70 {
void FUN_141631180(void* apThis);

void* FUN_14162ff70(void* apThis)
{
	FUN_141631180(apThis);
	return apThis;
}
}   // namespace f4m_14162ff70

// @f4 0x14162ff90
namespace f4m_14162ff90 {
void FUN_141631280(void* apThis);

void* FUN_14162ff90(void* apThis)
{
	FUN_141631280(apThis);
	return apThis;
}
}   // namespace f4m_14162ff90

// @f4 0x14162ffb0
namespace f4m_14162ffb0 {
void FUN_141631370(void* apThis);

void* FUN_14162ffb0(void* apThis)
{
	FUN_141631370(apThis);
	return apThis;
}
}   // namespace f4m_14162ffb0

// @f4 0x14162ffd0
namespace f4m_14162ffd0 {
extern const char DAT_14382b664[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_14162ffd0(Entry* entry)
{
    entry->field_10 = DAT_14382b664;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_14162ffd0
