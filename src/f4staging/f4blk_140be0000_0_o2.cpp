// src/f4staging/f4blk_140be0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <memory>

// @f4 0x140be0010
namespace f4m_140be0010 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142d28018[];
int FUN_141b10d80(__int64, __int64, int, int);

unsigned int FUN_140be0010(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[2]; } lframe;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1028;
    void* v1029;
    __int64 v1030;
    __int64 v1031;
    unsigned char* v1032;
    __int64 v1033;
    __int64 v1048;
    __int64 t7;
    int t9;
    int t10;
    __int64 t14;
    int t16;
    __int64 t18;
    int t20;
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a0))));
    v1007 = (__int64)((__int64)DAT_142d28018);
    v1008 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (unsigned int)(v1006 & (unsigned int)2147483647);
    v1011 = (__int64)((__int64)(a0) + (__int64)904);
    v1012 = (unsigned int)((int)56);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1007);
    v1017 = (int)FUN_141b10d80((__int64)(v1011), (__int64)(v1009), (int)((int)(v1010)), (int)((int)(v1012)));
    v1026 = (__int64)((__int64)(-1));
    if (v1017 != (unsigned int)(-1)) {
        v1028 = (__int64)(*(__int64*)((char*)(a2)));
        if (v1028 != (__int64)0) {
            t7 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
            t9 = (int)_InterlockedIncrement((long*)(t7));
        }
        t10 = (int)((int)*(int*)((char*)(v1008)) & (int)((-2147483647 - 1)));
        if (t10 != (int)0) {
            v1029 = (void*)(v1008 + (__int64)8);
        } else {
            v1029 = (void*)(*(__int64*)((char*)(v1008) + 8));
        }
        v1030 = (__int64)(v1017);
        v1031 = (__int64)(v1030 * (__int64)56);
        v1032 = (unsigned char*)(v1031 + (__int64)v1029);
        if (v1032 != 0) {
            v1033 = (unsigned int)((unsigned int)0);
            *(__int64*)((char*)(v1032)) = (__int64)(v1033);
            (&*(__int64*)((char*)(v1032) + 8))[0] = (__int64)(v1028);
            if (v1028 != (__int64)0) {
                t14 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
                t16 = (int)_InterlockedIncrement((long*)(t14));
            }
            *(__int64*)((char*)(v1032) + 8) = (__int64)(v1028);
            *(__int64*)((char*)(v1032) + 16) = (__int64)(v1033);
            *(__int64*)((char*)(v1032) + 32) = (__int64)(v1026);
            *(int*)((char*)(v1032) + 40) = (int)((int)(-1082130432));
            *(int*)((char*)(v1032) + 44) = (int)((int)(-1082130432));
            *(int*)((char*)(v1032) + 48) = (int)((unsigned int)(v1033));
            *(unsigned short*)((char*)(v1032) + 52) = (unsigned short)((unsigned short)(v1033));
            *(__int64*)((char*)(v1032) + 24) = (__int64)(v1026);
        }
        if (v1028 != (__int64)0) {
            t18 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
            t20 = (int)_InterlockedDecrement((long*)(t18));
            if (t20 == (int)0) {
                ((vc0*)(v1028))->s1();
            }
        }
    }
    v1048 = (__int64)(*(__int64*)((char*)(a2)));
    if (v1048 != (__int64)0) {
        if (_InterlockedDecrement((long*)((char*)v1048 + 8)) == 0) {
            ((vc0*)(v1048))->s1();
        }
    }
    return v1017;
}
}   // namespace f4m_140be0010

// @f4 0x140be0110
namespace f4m_140be0110 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140be0110(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140be0110

// @f4 0x140be0170
namespace f4m_140be0170 {
namespace VATSMenuPrivate {
namespace VatsMenuObj {
class FXPartInfo;
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        uint8_t localStorage[N];
    };

    void* GetData() {
        return local ? static_cast<void*>(localStorage) : heap;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U aP0);
};

// src: PC_PDB_2019 0x140be0170
template <class T, class Allocator>
template <class U>
uint32_t BSTArray<T, Allocator>::Add(U aP0) {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFFu) {
        T* slot = reinterpret_cast<T*>(this->GetData()) + index;
        new (slot) T(aP0);
    }
    return index;
}

template uint32_t BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128>>::Add<VATSMenuPrivate::VatsMenuObj::FXPartInfo*>(VATSMenuPrivate::VatsMenuObj::FXPartInfo* aP0);
}   // namespace f4m_140be0170

// @f4 0x140be0200
namespace f4m_140be0200 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140be0200 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140be0200(PointerArray_140be0200* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140be0200

// @f4 0x140be0260
namespace f4m_140be0260 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 first, A2 second);

private:
    // src: PC_PDB_2019
    template <class A1, class A2>
    void ConstructItems(uint32_t index, uint32_t count, A1 first, A2 second);
};

class BGSBodyPart;
class NiAVObject;

namespace VATSMenuPrivate {
// src: PC_PDB_2019
class PartInfo {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
}

// src: PC_PDB_2019 0x140be0260
template <>
template <>
uint32_t BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896 >>::Add<const BGSBodyPart*, NiAVObject*>(const BGSBodyPart* first, NiAVObject* second)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896 >> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(VATSMenuPrivate::PartInfo));
    if (index != 0xFFFFFFFF) {
        ConstructItems<const BGSBodyPart*, NiAVObject*>(index, 1, first, second);
    }
    return index;
}
}   // namespace f4m_140be0260

// @f4 0x140be02f0
namespace f4m_140be02f0 {
struct Handle
{
    volatile uint32_t value;
};

struct PotentialVATSTarget
{
    uint32_t handle;
    uint8_t pad4[0x4];
    uint64_t unk8;
    void* ptr10;
    float value18;
    uint8_t flag1c;
};

struct StackObj20
{
    void* vtable;
    void* allocator;
};

extern unsigned char DAT_142c4a948[];
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

uint32_t FUN_140be02f0(BSTArrayHeapAllocator* array, const Handle& aP0, float aP1)
{
    StackObj20 functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = array;
    uint32_t result = FUN_141b10d80((uint8_t*)array + 0x10, &functor, array->capacity, 0x20);
    if (result != 0xFFFFFFFF)
    {
        uint64_t index = result;
        uint64_t offset = index << 5;
        uint8_t* slot = (uint8_t*)array->data + offset;
        uint32_t handleValue = aP0.value;
        if (slot != 0)
        {
            PotentialVATSTarget* target = (PotentialVATSTarget*)slot;
            target->handle = handleValue;
            (&target->unk8)[0] = 0xFFFFFFFFFFFFFFFFULL;
            (&target->ptr10)[0] = 0;
            target->value18 = aP1;
            (&target->flag1c)[0] = 0;
        }
    }
    return result;
}
}   // namespace f4m_140be02f0

// @f4 0x140be0370
namespace f4m_140be0370 {
extern uint8_t DAT_142c4a948;

struct Object_140be0370
{
    virtual void unk00();
    virtual void unk08();
    long refCount;                      

    void decref_140be0370()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            unk08();
    }
};

struct RefObject_140be0370
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    Object_140be0370 refBase;     
};

struct Functor_140be0370
{
    Functor_140be0370(void* allocator) : vtable(&DAT_142c4a948), allocator(allocator) {}

    void* vtable;                       
    void* allocator;                    
};

struct Object2_140be0370
{
    void* data;                         
    uint32_t capacity;                  
    uint32_t unk0c;                     
    uint32_t size;                      
    uint32_t unk14;                     
};

uint32_t FUN_141b10d80(void* base, Functor_140be0370* functor, uint32_t capacity, uint32_t itemSize);

uint32_t FUN_140be0370(Object2_140be0370* array, RefObject_140be0370** source)
{
    Functor_140be0370 functor(array);
    uint32_t index = FUN_141b10d80(&array->size, &functor, array->capacity, 8);
    if (index != -1)
    {
        RefObject_140be0370* object = *source;
        if (object)
            _InterlockedIncrement(&object->refBase.refCount);
        RefObject_140be0370** slot = (RefObject_140be0370**)array->data + index;
        if (slot)
        {
            *slot = object;
            if (object)
                _InterlockedIncrement(&object->refBase.refCount);
            *slot = object;
        }
        if (object)
            object->refBase.decref_140be0370();
    }
    RefObject_140be0370* remaining = *source;
    if (remaining)
        remaining->refBase.decref_140be0370();
    return index;
}
}   // namespace f4m_140be0370

// @f4 0x140be0440
namespace f4m_140be0440 {
struct RefBase_140be0440
{
    void** vtable;              
    long refCount;              
};

struct RefObject_140be0440
{
    uint8_t unk00[0x20];        
    RefBase_140be0440 ref;      
};

struct ActionInfo_140be0440
{
    RefObject_140be0440* object; 
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t action;             
    uint32_t unk1c;              
    uint32_t unk20;              
    float value;                 
    float unk28;                 
    float unk2c;                 
    uint16_t unk30;              
};

struct SmallAllocator_140be0440
{
    uint32_t rawFlags;                       
    uint32_t unk04;                          
    ActionInfo_140be0440* heapData;          
    uint8_t unk10[0x98];                     
};

struct Object_140be0440
{
    SmallAllocator_140be0440 allocator;      
    uint64_t unkA8;                          
    BSTArrayBase base;                       
    uint32_t unkB4;                          
};

struct Functor_140be0440
{
    void** vtable;                           
    SmallAllocator_140be0440* allocator;     
};

extern void* DAT_142d28040[4];

typedef void (*ReleaseFn_140be0440)(RefBase_140be0440*);

// src: PC_PDB_2019 0x140be0440
uint32_t FUN_140be0440(Object_140be0440* array, uint32_t action, float value, RefObject_140be0440** holder)
{
    uint32_t flags = array->allocator.rawFlags;
    Functor_140be0440 functor;
    functor.vtable = DAT_142d28040;
    functor.allocator = &array->allocator;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        flags & 0x7fffffffu,
        0x38);

    if (index != 0xFFFFFFFFu)
    {
        RefObject_140be0440* object = *holder;
        if (object)
            _InterlockedIncrement(&object->ref.refCount);

        ActionInfo_140be0440* data = (array->allocator.rawFlags & 0x80000000u)
            ? reinterpret_cast<ActionInfo_140be0440*>(&array->allocator.heapData)
            : array->allocator.heapData;
        ActionInfo_140be0440* info = &data[index];

        if (info)
        {
            info->object = object;
            if (object)
                _InterlockedIncrement(&object->ref.refCount);
            (&info->object)[0] = object;
            (&info->unk08)[0] = 0;
            info->unk10 = 0;
            info->action = action;
            info->value = value;
            info->unk1c = 0;
            info->unk20 = 0;
            info->unk28 = -1.0f;
            info->unk2c = 1.0f;
            info->unk30 = 0;
        }

        if (object)
        {
            RefBase_140be0440* base = &object->ref;
            long newValue = _InterlockedDecrement(&base->refCount);
            if ((newValue & 0x3ff) == 0)
                ((ReleaseFn_140be0440)base->vtable[1])(base);
        }
    }

    RefObject_140be0440* held = *holder;
    if (held)
    {
        RefBase_140be0440* base = &held->ref;
        long newValue = _InterlockedDecrement(&base->refCount);
        if ((newValue & 0x3ff) == 0)
            ((ReleaseFn_140be0440)base->vtable[1])(base);
    }

    return index;
}
}   // namespace f4m_140be0440

// @f4 0x140be0570
namespace f4m_140be0570 {
extern "C" void FUN_141b0f450(void* lock, void* flag);
extern "C" void* FUN_141b0efd0(void* manager, uint64_t size, bool aligned, uint32_t extra);
extern "C" void* FUN_140be38d0(void* memory, void* first, void* third);
extern "C" void FUN_140be0170(void* list, void* item);

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// The list the item is added to: a flag word, an inline/heap union at +8 and a count at +0x88.
// src: reasoned name
struct ItemList {
    uint32_t flags;   // +0x00
    char pad4[4];
    void* data;       // +0x08 (or the inline first element)
    char pad10[0x78];
    uint32_t count;   // +0x88
};

// Creates the item and registers it, returning the most recently added element.
// src: reasoned name
void* AddItem(void* first, ItemList* list, void* third)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x218, false, 0);
    if (memory != NULL)
        memory = FUN_140be38d0(memory, first, third);
    FUN_140be0170(list, memory);

    void** data;
    if ((list->flags & 0x80000000u) != 0)
        data = reinterpret_cast<void**>(reinterpret_cast<char*>(list) + 8);
    else
        data = *reinterpret_cast<void***>(reinterpret_cast<char*>(list) + 8);
    uint32_t index = list->count - 1;
    return data[index];
}
}   // namespace f4m_140be0570

// @f4 0x140be0610
namespace f4m_140be0610 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

// First base of the VATS menu object: 0x28 bytes with its own vtable.
struct VatsPrimaryBase140be0610 {
    virtual void Unk00();
    uint8_t unk08[0x20];
};

// Second base of the VATS menu object at +0x28; the callback base keeps a pointer to it.
struct VatsCallbackTarget140be0610 {
    uint64_t unk00;
};

// src: RTTI
namespace VATSMenuPrivate {
class VatsMenuObj : public VatsPrimaryBase140be0610, public VatsCallbackTarget140be0610 {
};
}
using VATSMenuPrivate::VatsMenuObj;

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase140be0610 {
    uint8_t unk08[0x18];
};

void FUN_1420f0490(void* function, VatsCallbackTarget140be0610* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase140be0610 {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<VatsMenuObj> VatsFunction140be0610;

// Builds the shared part with its constructor, then the bound method on top of it.
inline VatsFunction140be0610* ConstructVatsFunction140be0610(void* memory, VatsMenuObj* hint, VatsFunction140be0610::Method method, void* arg1, void* arg2)
{
    FUN_1420f0490(memory, hint, arg1, arg2);
    return new (memory) VatsFunction140be0610(hint, method);
}

// Array of the VATS menu object's bound callbacks.
struct VatsFunctionArray140be0610 : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(VatsFunction140be0610* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(VatsFunction140be0610*));
        if (index != 0xFFFFFFFF)
            new (static_cast<VatsFunction140be0610**>(data) + index) VatsFunction140be0610*(function);
    }

    void FUN_140be0610(VatsMenuObj* hint, VatsFunction140be0610::Method method, void* arg1, void* arg2);
};

// Binds a method of the VATS menu object into a new callback and appends it to the array (a null entry when allocation fails).
void VatsFunctionArray140be0610::FUN_140be0610(VatsMenuObj* hint, VatsFunction140be0610::Method method, void* arg1, void* arg2)
{
    void* memory = FUN_141b0efd0(GetMemoryManager(), sizeof(VatsFunction140be0610), 0, false);
    VatsFunction140be0610* function = memory ? ConstructVatsFunction140be0610(memory, hint, method, arg1, arg2) : 0;
    PushBack(function);
}
}   // namespace f4m_140be0610

// @f4 0x140be0800
namespace f4m_140be0800 {
struct ItemOrder;
struct SortedItemIndices
{
    const void* allocator;
    uint32_t* indices;
};

// Comparison used by the VATS target-order partition.  src: PDB 1.10.155
int32_t FUN_140bde7b0(const ItemOrder* order, uint32_t item, uint32_t pivot);

inline uint32_t* AtByteOffset(uint32_t* indices, size_t offset)
{
    return reinterpret_cast<uint32_t*>((uintptr_t)indices + offset);
}

inline uint32_t* AtOffsetBytes(uint32_t* indices, size_t offset)
{
    return reinterpret_cast<uint32_t*>(offset + reinterpret_cast<char*>(indices));
}

// ArrayPartitionRecursive<unsigned int, lambda, BSScrapArrayAllocator>.  src: PDB 1.10.155
uint32_t FUN_140be0800(SortedItemIndices* items, const ItemOrder* order, uint32_t lower, uint32_t upper)
{
    uint32_t left = lower;
    const size_t pivotOffset = static_cast<size_t>(left) * sizeof(uint32_t);
    uint32_t* initialIndices = items->indices;
    uint32_t right = upper;

    while (left < right)
    {
        while (left < right)
        {
            const uint32_t* currentIndices = items->indices;
            const uint32_t pivotValue = *AtByteOffset(initialIndices, pivotOffset);
            if (FUN_140bde7b0(order, currentIndices[right], pivotValue) <= 0)
                break;
            --right;
        }

        while (left < right && FUN_140bde7b0(order, *AtOffsetBytes(items->indices, static_cast<size_t>(left) * sizeof(uint32_t)), *AtByteOffset(initialIndices, pivotOffset)) <= 0)
            ++left;

        if (left >= right)
            break;

        uint32_t* const first = &items->indices[left];
        uint32_t* const second = &items->indices[right];
        const uint32_t saved = *first;
        *first = *second;
        *second = saved;
    }

    uint32_t* indices = items->indices;
    uint32_t* pivotEntry = AtByteOffset(indices, pivotOffset);
    uint32_t* lastEntry = indices + right;
    const uint32_t pivotValue = *pivotEntry;
    const uint32_t lastValue = *lastEntry;
    *pivotEntry = lastValue;
    *lastEntry = pivotValue;
    return right;
}
}   // namespace f4m_140be0800

// @f4 0x140be08f0
namespace f4m_140be08f0 {
struct SortItem_140be08f0;

typedef int (*ItemCompare_140be08f0)(SortItem_140be08f0* const* a, SortItem_140be08f0* const* b);

struct SortArray_140be08f0
{
    SortItem_140be08f0** data;
};

static inline void SwapItems_140be08f0(SortItem_140be08f0** a, SortItem_140be08f0** b)
{
    SortItem_140be08f0* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t FUN_140be08f0(SortArray_140be08f0* self, ItemCompare_140be08f0 compare, uint32_t low, uint32_t high)
{
    SortItem_140be08f0** pivot = self->data + low;
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem_140be08f0** items = self->data;
            if (compare(items + j, pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem_140be08f0** items = self->data;
            if (compare(items + i, pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems_140be08f0(self->data + j, self->data + i);
    }
    SwapItems_140be08f0(self->data + j, self->data + low);
    return j;
}
}   // namespace f4m_140be08f0

// @f4 0x140be09c0
namespace f4m_140be09c0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_140be0800(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_140be09c0(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_140be0800(sorter, data, low, high);
            if (pivot != 0)
                FUN_140be09c0(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140be09c0

// @f4 0x140be0a50
namespace f4m_140be0a50 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140be08f0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140be0a50(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140be08f0(range, items, low, high);
        if (split != 0) {
            FUN_140be0a50(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140be0a50

// @f4 0x140be0e10
namespace f4m_140be0e10 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};
class BSHandleRefObject : public NiRefObject {};
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class NiAVObject : public NiRefObject {};
class BGSBodyPart;
template<class T> class NiPointer {
    T* m_pObject;
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        T* object = other.m_pObject;
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
        m_pObject = object;
    }
};
namespace ActionPoints { enum Action : int; }
class VATSMenuPrivate {
public:
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};
typedef VATSMenuPrivate::ActionInfo ActionInfo;

template<> template<>
// src: PC_PDB_2019 0x140be0e10
void BSTArray<ActionInfo, BSTSmallArrayHeapAllocator<168> >::ConstructItems<const ActionInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const ActionInfo& aP0)
{
    ActionInfo* next = static_cast<ActionInfo*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActionInfo(aP0);
}
}   // namespace f4m_140be0e10

// @f4 0x140be0ec0
namespace f4m_140be0ec0 {
class VATSMenuPrivate {
public:
    struct ActionInfo {
        unsigned char actionData[56];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        unsigned char local[N];
        void* heap;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
public:
    BSTSmallArray(const BSTSmallArray& other) throw();
};

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
extern void FUN_140be2c50(ActionList*, const ActionList&) throw();
template<> inline ActionList::BSTSmallArray(const ActionList& other) throw()
{
    FUN_140be2c50(this, other);
}

template<> template<>
// src: PC_PDB_2019 0x140be0ec0
void BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> >::ConstructItems<const ActionList&>(
    unsigned aiStartIndex, unsigned aiCount, const ActionList& aP0)
{
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    ActionList* next = static_cast<ActionList*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActionList(aP0);
}
}   // namespace f4m_140be0ec0

// @f4 0x140be0fd0
namespace f4m_140be0fd0 {
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
    T* ptr;
public:
    NiPointer(T* value) : ptr(value) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
    ~NiPointer() {
        if (ptr && !_InterlockedDecrement(&ptr->refCount))
            ptr->DeleteThis();
    }
};

class BGSBodyPart;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();

class VatsEffectTarget;
extern void FUN_1401e7e60(VatsEffectTarget*) throw();

class VatsEffectTarget {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { FUN_1401e7e60(this); }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class VATSMenuPrivate {
public:
    class PartInfo {
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spPartObj;
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
        unsigned OcclusionResults[2];
        unsigned __int64 hPartRaycast;
        float fPercentVisible, fChanceToHit, fChanceToHitMod;
        bool bChanceUIDirty, bRaycastSuccess;
    public:
        PartInfo(const BGSBodyPart* part, const NiPointer<NiAVObject>& object)
            : pPart(part), spPartObj(object), spVatsEffectTarget(), hPartRaycast(-1),
              fPercentVisible(-1.0f), fChanceToHit(-1.0f), fChanceToHitMod(0.0f),
              bChanceUIDirty(false), bRaycastSuccess(false) {
            OcclusionResults[0] = OcclusionResults[1] = ~0u;
        }
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return capacityAndLocalFlag & 0x80000000u ? localStorage : heapStorage;
    }
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

typedef VATSMenuPrivate::PartInfo PartInfo;
template<> template<>
// src: PC_PDB_2019 0x140be0fd0
void BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896>>::ConstructItems<const BGSBodyPart*, NiAVObject*>(
    unsigned aiStartIndex, unsigned aiCount, const BGSBodyPart* aP0, NiAVObject* aP1)
{
    PartInfo* next = static_cast<PartInfo*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PartInfo(aP0, aP1);
}
}   // namespace f4m_140be0fd0
