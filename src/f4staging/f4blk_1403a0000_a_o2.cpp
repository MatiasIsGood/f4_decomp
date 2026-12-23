// src/f4staging/f4blk_1403a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x1403aa0d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403aa0d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectLAND;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectLAND, 75>* FUN_1403aa0d0(ConcreteFormFactory<TESObjectLAND, 75>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403aa0d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403aa140
namespace f4m_1403aa140 {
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
struct hkRefPtr_1403aa140 {
    hkRefPtr_1403aa140& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1403aa140& hkRefPtr_1403aa140::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_1403aa140

// @f4 0x1403aa1b0
namespace f4m_1403aa1b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403a7e40(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403aa1b0(void* object, uint32_t flags)
{
    FUN_1403a7e40(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403aa1b0

// @f4 0x1403aa210
namespace f4m_1403aa210 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c85ec0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403aa210(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c85ec0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403aa210

// @f4 0x1403aa260
namespace f4m_1403aa260 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14039c4c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403aa260(void* object, uint32_t flags)
{
    FUN_14039c4c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403aa260

// @f4 0x1403aa2c0
namespace f4m_1403aa2c0 {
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

extern void FUN_1403a9ee0(hkReferencedObject* self);

void* FUN_1403aa2c0(hkReferencedObject* self, unsigned int flags)
{
    FUN_1403a9ee0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1403aa2c0

// @f4 0x1403aa340
namespace f4m_1403aa340 {
class BSScrapArrayAllocator {
public:
    void* unk0;
    uint64_t* data;
    uint32_t capacity;
};
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};
static inline uint32_t doAdd(ScrapArray* self, uint32_t cap, uint32_t itemSize) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    return self->AddUninitialized(functor, cap, itemSize);
}
uint32_t ScrapArrayPushBack(ScrapArray* self, uint64_t* value) {
    uint32_t index = doAdd(self, self->capacity, 8);
    uint64_t* dest = self->data + index;
    if (dest) *dest = *value;
    return index;
}
}   // namespace f4m_1403aa340

// @f4 0x1403aa3a0
namespace f4m_1403aa3a0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1403aa3a0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1403aa3a0

// @f4 0x1403aa400
namespace f4m_1403aa400 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1403aa400(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1403aa400

// @f4 0x1403aa460
namespace f4m_1403aa460 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1403aa460();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1403aa460()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1403aa460

// @f4 0x1403aa4a0
namespace f4m_1403aa4a0 {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESGrassPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESGrass*));
}
}   // namespace f4m_1403aa4a0

// @f4 0x1403aa4e0
namespace f4m_1403aa4e0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1403aa4e0(bool enable);
};

void NiCamera::FUN_1403aa4e0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403aa4e0

// @f4 0x1403aa510
namespace f4m_1403aa510 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1403aa510(bool enable);
};

void NiCamera::FUN_1403aa510(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403aa510

// @f4 0x1403aa540
namespace f4m_1403aa540 {
// Base of Havok's reference-counted objects: the low half of the counter word is the reference count, the high half
// the memory size, and objects whose size is zero are not counted.  src: Havok SDK naming
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() throw();
    virtual void unknown1() throw();
    virtual void unknown2() throw();
    virtual void deleteThisReferencedObject() throw();

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// An array of counted Havok pointers.
struct HavokPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403aa540(bool deallocate) throw();
};

// Lets go of every object in the array and empties it, giving the memory back when asked to.
void HavokPointerArray::FUN_1403aa540(bool deallocate) throw()
{
    if (data) {
        hkRefPtr<hkReferencedObject>* items = static_cast<hkRefPtr<hkReferencedObject>*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i] = hkRefPtr<hkReferencedObject>();
        }
        if (deallocate) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403aa540

// @f4 0x1403aa5f0
namespace f4m_1403aa5f0 {
struct TESObjectLAND;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TESObjectLAND* FUN_14039c450(void* storage);

struct LandFormFactory
{
    TESObjectLAND* FUN_1403aa5f0();
};

TESObjectLAND* LandFormFactory::FUN_1403aa5f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, false);
    return storage ? FUN_14039c450(storage) : 0;
}
}   // namespace f4m_1403aa5f0

// @f4 0x1403aa660
namespace f4m_1403aa660 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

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

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_1403aa660 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_1403aa660(hkRefPtrArray_1403aa660* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_1403aa660

// @f4 0x1403aa760
namespace f4m_1403aa760 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectLAND factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectLANDFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x4b);
}
}   // namespace f4m_1403aa760

// @f4 0x1403aa770
namespace f4m_1403aa770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403aa770(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403aa770

// @f4 0x1403aa780
namespace f4m_1403aa780 {
// Returns the object itself.
void* FUN_1403aa780(void* self) { return self; }
}   // namespace f4m_1403aa780

// @f4 0x1403aa790
namespace f4m_1403aa790 {
extern "C" void* FUN_1403b30f0(void* self);

struct Mid_1403aa790 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Top_1403aa790 {
    uint8_t unk00[0x128];
    void* unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" void* FUN_1403aa790(void* self, uint32_t index)
{
    Top_1403aa790* p = static_cast<Top_1403aa790*>(FUN_1403b30f0(self));
    if (p != nullptr && static_cast<uint16_t>(2) < p->unk132) {
        Mid_1403aa790* m = static_cast<Mid_1403aa790*>(p->unk128);
        void* q = m->unk10;
        if (q != nullptr) {
            void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(q) + 0x128);
            return table[index];
        }
    }
    return nullptr;
}
}   // namespace f4m_1403aa790

// @f4 0x1403aa810
namespace f4m_1403aa810 {
class TESObjectCELL;

// The child-cell interface is a secondary base of the land record.

class LandChildCell
{
public:
    TESObjectCELL* FUN_1403aa810() const;

private:
    const void* childCellVtable;
    uint32_t landFlags;
    TESObjectCELL* parentCell;
};

TESObjectCELL* LandChildCell::FUN_1403aa810() const
{
    return parentCell;
}
}   // namespace f4m_1403aa810

// @f4 0x1403aa820
namespace f4m_1403aa820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1403aa820(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1403aa820

// @f4 0x1403aa830
namespace f4m_1403aa830 {
extern float DAT_1436e35e8;

float FUN_1403aa830()
{
    return DAT_1436e35e8;
}
}   // namespace f4m_1403aa830

// @f4 0x1403aa840
namespace f4m_1403aa840 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
};

unsigned int FUN_1403aa840(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1403aa840

// @f4 0x1403aa850
namespace f4m_1403aa850 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
    uint16_t unk4A;
};

unsigned int FUN_1403aa850(UnkObject* self) {
    return self->unk4A;
}
}   // namespace f4m_1403aa850

// @f4 0x1403aa860
namespace f4m_1403aa860 {
// FUN_1403aa860: whether the 32-bit value at +0x80 is not zero.
// src: reasoned (name unknown)
struct Object_1403aa860 {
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
    uint32_t value;  // 80

    bool FUN_1403aa860();
};

bool Object_1403aa860::FUN_1403aa860()
{
    return value != 0;
}
}   // namespace f4m_1403aa860

// @f4 0x1403aa870
namespace f4m_1403aa870 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_1403aa870(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1403aa870

// @f4 0x1403aa890
namespace f4m_1403aa890 {
extern uint32_t DAT_1459d6be0; // a global flag word

// Reasoned: tests one bit of the global flag word.
bool FUN_1403aa890(uint32_t bit)
{
    return ((DAT_1459d6be0 & (1 << bit)) != 0) ? true : false;
}
}   // namespace f4m_1403aa890

// @f4 0x1403aa8a0
namespace f4m_1403aa8a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_1403aa8a0(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1403aa8a0

// @f4 0x1403aa8b0
namespace f4m_1403aa8b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1403aa8b0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1403aa8b0

// @f4 0x1403aa8c0
namespace f4m_1403aa8c0 {
class SharedReferencedObject {
public:
  virtual ~SharedReferencedObject();
};
// src: reasoned — releases an intrusive reference and deletes the last owner.
void ReleaseSharedObjectReference(void *context,
                                  SharedReferencedObject *object) {
  (void)context;
  if (object && _InterlockedDecrement(reinterpret_cast<long *>(
                    reinterpret_cast<uint8_t *>(object) + 0x30)) == 0) {
    delete object;
  }
}
}   // namespace f4m_1403aa8c0

// @f4 0x1403aa8e0
namespace f4m_1403aa8e0 {
// FUN_1403aa8e0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1403aa8e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1403aa8e0 {
    uint64_t unk00;  // 00

    void FUN_1403aa8e0(Inner_1403aa8e0* a_object);
};

void Object_1403aa8e0::FUN_1403aa8e0(Inner_1403aa8e0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1403aa8e0

// @f4 0x1403aa900
namespace f4m_1403aa900 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	float fc;
};



void FUN_1403aa900(Object* apThis, Arg1* apArg1, float afArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
	apThis->fc = afArg2;
}
}   // namespace f4m_1403aa900

// @f4 0x1403aa920
namespace f4m_1403aa920 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x138.  src: reasoned name
struct Holder {
    char unknown000[0x138];
    RefObject* object;

    void FUN_1403aa920(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_1403aa920(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1403aa920

// @f4 0x1403aa960
namespace f4m_1403aa960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_1403aa960(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_1403aa960

// @f4 0x1403aa970
namespace f4m_1403aa970 {
struct Vector2
{
    float x;
    float y;
};

float FUN_1403aa970(const Vector2* vector)
{
    return vector->x * vector->x + vector->y * vector->y;
}
}   // namespace f4m_1403aa970

// @f4 0x1403aa990
namespace f4m_1403aa990 {
// Converts a 32-bit float to a 16-bit half-precision value.
uint16_t FUN_1403aa990(float Value)
{
    union {
        float f;
        uint32_t i;
    } u;
    u.f = Value;
    uint32_t IValue = u.i;

    uint32_t Sign = (IValue & 0x80000000U) >> 16U;
    IValue &= 0x7FFFFFFFU;

    uint32_t Result;
    if (IValue > 0x47FFEFFFU) {
        Result = 0x7FFFU;
    } else {
        if (IValue < 0x38800000U) {
            uint32_t Shift = 113U - (IValue >> 23U);
            IValue = (0x800000U | (IValue & 0x7FFFFFU)) >> Shift;
        } else {
            IValue += 0xC8000000U;
        }
        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return (uint16_t)(Result | Sign);
}
}   // namespace f4m_1403aa990

// @f4 0x1403aaa10
namespace f4m_1403aaa10 {
class hkMemoryAllocator_1403aaa10
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void bufFree(void* p, int numBytes);     // 0x20
};

class Element_1403aaa10
{
public:
    virtual ~Element_1403aaa10();
    char pad08[0x10];
};

struct Array_1403aaa10
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    Element_1403aaa10* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1403aaa10(Array_1403aaa10* self, hkMemoryAllocator_1403aaa10* alloc)
{
    Element_1403aaa10* base = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
        base[i].~Element_1403aaa10();
    self->m_size = 0;
    if ((self->m_capacityAndFlags & Array_1403aaa10::DONT_DEALLOCATE_FLAG) == 0)
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & Array_1403aaa10::CAPACITY_MASK) * sizeof(Element_1403aaa10));
    self->m_data = 0;
    self->m_capacityAndFlags = Array_1403aaa10::DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1403aaa10

// @f4 0x1403aaac0
namespace f4m_1403aaac0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1403aaac0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1403aaac0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hknpBSMaterial
{
public:
    virtual ~hknpBSMaterial();

    uint64_t unk08;
    uint64_t unk10;
};

template void hkArrayBase<hknpBSMaterial>::clear();
}   // namespace f4m_1403aaac0

// @f4 0x1403aab30
namespace f4m_1403aab30 {
// FUN_1403aab30: empties a Havok array of 24-byte objects with a virtual destructor and frees its buffer (the SDK's
// hkArray::clearAndDeallocate): each element is destroyed from the last to the first, the size becomes 0, the buffer
// goes back to the container heap allocator (DAT_14382a4d0) unless the array does not own it, and the array is left
// without storage. Written after the Havok 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl,
// hkMemoryAllocator.h, hkContainerAllocators.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private
// stand-ins of those classes until include/ has them. The element type is a private stand-in.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;   // the container heap allocator (hkContainerHeapAllocator::s_alloc)

// src: Havok 2014.1.0 SDK, Common/Base/Container/hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            int numBytes = getCapacity() * sizeof(T);
            alloc.bufFree(m_data, numBytes);
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    // The SDK's clearAndDeallocate.
    void FUN_1403aab30() { hkArrayBase<T>::_clearAndDeallocate(AllocatorType().get(this)); }
};

class Element
{
public:
    virtual ~Element();

    uint8_t unknown008[0x10];
};

template void hkArray<Element>::FUN_1403aab30();
}   // namespace f4m_1403aab30

// @f4 0x1403aac00
namespace f4m_1403aac00 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403aac00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403aac00

// @f4 0x1403aac50
namespace f4m_1403aac50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1403aac50(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403aac50

// @f4 0x1403aaca0
namespace f4m_1403aaca0 {
// addr: 0x1403aaca0
// src: RTTI (TESLandTexture constructor)

extern void FUN_140151e30(void* self);
extern void FUN_140153d70(void* self, bool initialized);
extern void* DAT_142c865e8[];

struct TESLandTexture_1403aaca0
{
    void* vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x05];
    void* textureSet;
    uint8_t havokFriction;
    uint8_t havokRestitution;
    uint8_t pad2a[0x06];
    void* materialType;
    uint8_t specularExponent;
    uint8_t pad39[0x03];
    int32_t shaderTextureIndex;
    BSSimpleList<void*> textureGrassList;
};

TESLandTexture_1403aaca0* FUN_1403aaca0(TESLandTexture_1403aaca0* self)
{
    FUN_140151e30(self);
    self->vtable = DAT_142c865e8;
    BSSimpleList<void*>* grassList = &self->textureGrassList;
    grassList->m_item = 0;
    grassList->m_pkNext = 0;
    self->formType = 0x17;
    FUN_140153d70(self, true);
    self->textureSet = 0;
    self->havokFriction = 0x1e;
    self->havokRestitution = 0x1e;
    self->materialType = 0;
    self->specularExponent = 0x1e;
    self->shaderTextureIndex = -1;
    return self;
}
}   // namespace f4m_1403aaca0

// @f4 0x1403aad10
namespace f4m_1403aad10 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142c865e8[];
void FUN_1403aad80(Object* apThis);
void FUN_1403ab920(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1403aad10(Object* apThis)
{
	apThis->pVtable = DAT_142c865e8;
	FUN_1403aad80(apThis);
	FUN_1403ab920(&apThis->k40);
	FUN_140152030(apThis);
}
}   // namespace f4m_1403aad10

// @f4 0x1403aad50
namespace f4m_1403aad50 {
// Sets a land texture form's data to its defaults: no texture set or material, friction, restitution and specular
// exponent 30, no shader texture index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSTextureSet;
class BGSMaterialType;

struct TEXTURE_HAVOK_DATA
{
    int8_t friction;
    int8_t restitution;
};

// src: RTTI (TESLandTexture)
class TESLandTexture
{
public:
    void FUN_1403aad50();

    unsigned char unknown000[0x20];
    BGSTextureSet* textureSet;
    TEXTURE_HAVOK_DATA havokData;
    unsigned char unknown02A[0x6];
    BGSMaterialType* materialType;
    int8_t specularExponent;
    unsigned char unknown039[0x3];
    int32_t shaderTextureIndex;
};

void TESLandTexture::FUN_1403aad50()
{
    textureSet = 0;
    havokData.friction = 30;
    havokData.restitution = 30;
    materialType = 0;
    specularExponent = 30;
    shaderTextureIndex = -1;
}
}   // namespace f4m_1403aad50

// @f4 0x1403aad80
namespace f4m_1403aad80 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1403aad80
{
    explicit ScopedMemoryContext_1403aad80(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1403aad80() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

class TESGrass;
typedef BSSimpleList<TESGrass*> GrassList;

void FUN_1403abf80(GrassList* list, void* a, void* b) throw();   // BSSimpleList<TESGrass*>::RemoveAll

class TESForm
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
    virtual void ClearData();
    char pad08[0x20 - 0x08];
};

class TESLandTexture : public TESForm
{
public:
    virtual void ClearData();

    char pad20[0x40 - 0x20];
    GrassList TextureGrassList;     // 0x40
};

// src: PC_PDB_2019 0x1403aad80
void TESLandTexture::ClearData()
{
    ScopedMemoryContext_1403aad80 scope(0x62);
    while (TextureGrassList.m_pkNext)
    {
        GrassList* node = TextureGrassList.m_pkNext;
        GrassList* next = node->m_pkNext;
        node->m_pkNext = 0;
        node = TextureGrassList.m_pkNext;
        if (node)
        {
            FUN_1403abf80(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(node, false);
        }
        TextureGrassList.m_pkNext = next;
    }
    TextureGrassList.m_item = 0;
}
}   // namespace f4m_1403aad80

// @f4 0x1403aae50
namespace f4m_1403aae50 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_HNAM = 0x4D414E48,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_GNAM = 0x4D414E47,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: modding community (BSSimpleList)
template <class T>
class BSSimpleList
{
public:
    struct Node
    {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        T m_item;       // 00
        Node* m_next;   // 08
    };

    __forceinline void PushBack(T item)
    {
        Node* last = &m_head;
        while (last->m_next)
            last = last->m_next;
        if (last->m_item)
            last->m_next = new Node(item);
        else
            last->m_item = item;
    }

    Node m_head;        // 00
};

class BGSTextureSet;
class BGSMaterialType;
class TESGrass;

// src: modding community (TESLandTexture layout)
class TESLandTexture : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BGSTextureSet* m_textureSet;            // 20 TNAM
    uint8_t m_havokData[2];                 // 28 HNAM
    uint8_t pad2a[0x30 - 0x2a];
    BGSMaterialType* m_materialType;        // 30 MNAM
    uint8_t m_specularExponent;             // 38 SNAM
    uint8_t pad39[0x40 - 0x39];
    BSSimpleList<TESGrass*> m_grasses;      // 40 GNAM
};

// src: symbol map (TESLandTexture::Load)
bool TESLandTexture::Load(TESFile* file)
{
    FormTypeScope scope(0x62);
    if (file->FUN_1401312a0() != 0x17) {
        scope.Restore();
        return false;
    }
    FUN_140154520(file);
    do {
        switch (file->FUN_1401316e0()) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope editorScope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            editorScope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_TNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_textureSet = (BGSTextureSet*)(uintptr_t)formID;
            break;
        }
        case CHUNK_HNAM:
            file->FUN_1401317f0(m_havokData, sizeof(m_havokData));
            break;
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_materialType = (BGSMaterialType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM:
            file->FUN_1401317f0(&m_specularExponent, sizeof(m_specularExponent));
            break;
        case CHUNK_GNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            if (formID)
                m_grasses.PushBack((TESGrass*)(uintptr_t)formID);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
    } while (file->NextChunk());
    FUN_140153d70(false);
    scope.Restore();
    return true;
}
}   // namespace f4m_1403aae50
