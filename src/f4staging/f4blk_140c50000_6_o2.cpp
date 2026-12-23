// src/f4staging/f4blk_140c50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <Windows.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c56030
namespace f4m_140c56030 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2d850[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

void* FUN_140c56030(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d2d850;
    FUN_141b41e60(&apArg1->m10, apArg2);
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
}   // namespace f4m_140c56030

// @f4 0x140c560a0
namespace f4m_140c560a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4fc10[];
extern unsigned char DAT_142d2d608[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

void* FUN_140c560a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d2d608;
    if ((&apArg1->m10)[0] != 0)
    {
        FUN_141b111f0(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    FUN_141b10fc0(&apArg1->m20);
    FUN_141b11250(&apArg1->m10);
    apArg1->m0 = DAT_142c4fc10;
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
}   // namespace f4m_140c560a0

// @f4 0x140c56140
namespace f4m_140c56140 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);
void* FUN_141cc0a30(void*);

void* FUN_140c56140(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m40, apArg2);
    FUN_141cc0a30(apArg1);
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
}   // namespace f4m_140c56140

// @f4 0x140c561c0
namespace f4m_140c561c0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140c561c0 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t FUN_140c561c0(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140c561c0::FUN_140c561c0(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140c561c0

// @f4 0x140c56240
namespace f4m_140c56240 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }
    uint32_t* GetData() throw() { return (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct IntArray_140c56240 : public BSTSmallArrayHeapAllocator<4>
{
    BSTArrayBase base;          // 0x10

    void FUN_140c56240(uint32_t value);
};

void IntArray_140c56240::FUN_140c56240(uint32_t value)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
        if (((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[i] == value)
            found = i;
    if (found >= base.size)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(uint32_t));
        if (index != 0xffffffff)
        {
            uint32_t* p = &((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[index];
            if (p)
                *p = value;
        }
    }
}
}   // namespace f4m_140c56240

// @f4 0x140c562f0
namespace f4m_140c562f0 {
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c562f0

// @f4 0x140c56330
namespace f4m_140c56330 {
// The allocator functor's vtable for a four-element small array.
// src: RTTI (??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$03@@@@6B@)
extern "C" char DAT_142cbbb98[];

// The small-array allocator: a capacity-and-flags word, a count and the heap block.
struct SmallArrayAllocator {
    uint32_t capacityAndFlags;  // +0x00
    uint32_t size;              // +0x04
    void* data;                 // +0x08
};

// The small array: the allocator followed by the shared array base.  src: reasoned name
struct SmallArray {
    SmallArrayAllocator allocator;  // +0x00
    BSTArrayBase base;              // +0x10
};

// The stack allocator functor handed to the array.  src: reasoned name
struct AllocatorFunctor {
    void* vtable;     // +0x00
    void* allocator;  // +0x08
};

// Appends one four-byte element and returns its index, or -1 when the array is full.
uint32_t FUN_140c56330(SmallArray* self)
{
    uint32_t capacity = self->allocator.capacityAndFlags;

    AllocatorFunctor functor;
    functor.allocator = self;
    functor.vtable = DAT_142cbbb98;

    return self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity & 0x7fffffff, 4);
}
}   // namespace f4m_140c56330

// @f4 0x140c56370
namespace f4m_140c56370 {
struct TimedInlineWordArray {
  uint32_t capacityFlags;
  union Storage {
    const uint32_t *heap;
    uint32_t inlineValues[2];
  } storage;
  BSTArrayBase elements;
  uint64_t nextTick;
  const uint32_t *Data() const {
    return capacityFlags & 0x80000000 ? storage.inlineValues : storage.heap;
  }
};
// src: reasoned — accepts a matching first key at most once per 200 system
// ticks.
bool AcceptTimedFirstKey(TimedInlineWordArray *object, uint32_t key) {
  if (object->elements.size && object->Data()[0] == key &&
      GetTickCount64() >= object->nextTick) {
    object->nextTick = GetTickCount64() + 200;
    return true;
  }
  return false;
}
}   // namespace f4m_140c56370

// @f4 0x140c563c0
namespace f4m_140c563c0 {
// FUN_140c563c0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c563c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140c563c0 {
    void FUN_140c563c0(bool a_freeMemory);

    SmallArrayAllocator_140c563c0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140c563c0::FUN_140c563c0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140c563c0

// @f4 0x140c56410
namespace f4m_140c56410 {
// Does nothing (an empty override or callback).
void FUN_140c56410()
{
}
}   // namespace f4m_140c56410

// @f4 0x140c56420
namespace f4m_140c56420 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_140c56420(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140c56420

// @f4 0x140c56430
namespace f4m_140c56430 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c56430(char* arg0, uint32_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0xF8));
    bool value2 = (value1 & arg1) != 0;
    return value2;
}
}   // namespace f4m_140c56430

// @f4 0x140c56440
namespace f4m_140c56440 {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    Node* next;
};

bool FUN_140c56440(Node* object, Node* target)
{
    Node* current = object->unknown010();
    while (current != NULL)
    {
        if (current == target)
            return true;
        current = current->next;
    }
    return false;
}
}   // namespace f4m_140c56440

// @f4 0x140c56480
namespace f4m_140c56480 {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    Node* next;
};

bool FUN_140c56480(Node* object, Node* target)
{
    if (target != nullptr)
    {
        Node* current = target->unknown010();
        if (current != nullptr)
        {
            do
            {
                if (current == object)
                    return true;
                current = current->next;
            } while (current != nullptr);
        }
    }
    return false;
}
}   // namespace f4m_140c56480

// @f4 0x140c564c0
namespace f4m_140c564c0 {
uint32_t FUN_140d06dc0(void*);
bool FUN_140c56980(void*, uint32_t);
void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

void FUN_140c564c0(void* pThis, void* stream) {
    char* self = (char*)pThis;
    uint32_t count = FUN_140d06dc0(stream);
    FUN_140c56980(self, count);

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t* arr = (*(uint32_t*)self & 0x80000000) ? (uint32_t*)(self + 8) : *(uint32_t**)(self + 8);
        uint32_t val;
        FUN_140d06e20(stream, &val, 4, 4);
        arr[i] = val;
    }
}
}   // namespace f4m_140c564c0

// @f4 0x140c56550
namespace f4m_140c56550 {
extern "C" void FUN_141b10d10(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_140c56550 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void FUN_140c56550(Array_140c56550* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    FUN_141b10d10(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace f4m_140c56550

// @f4 0x140c56590
namespace f4m_140c56590 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void FUN_140f632a0(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void FUN_140c56590(Object* object, uint8_t flag)
{
    float result;
    FUN_140f632a0(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140c56590

// @f4 0x140c56710
namespace f4m_140c56710 {
extern "C" void FUN_141b10d10(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Cls_140c56710 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t size;
};

extern "C" void FUN_140c56710(Cls_140c56710* self, uint32_t srcIndex, uint32_t count)
{
    uint32_t size = self->size;
    if (count == size) {
        void* data;
        if (self->flags & 0x80000000U) {
            data = &self->unk08;
        } else {
            data = *reinterpret_cast<void**>(&self->unk08);
        }
        if (data != nullptr) {
            self->size = 0;
        }
        return;
    }
    uint32_t remaining = size - srcIndex - count;
    void* data;
    if (self->flags & 0x80000000U) {
        data = &self->unk08;
    } else {
        data = *reinterpret_cast<void**>(&self->unk08);
    }
    FUN_141b10d10(&self->size, data, srcIndex, srcIndex + count, remaining, 4);
    self->size -= count;
}
}   // namespace f4m_140c56710

// @f4 0x140c56800
namespace f4m_140c56800 {
class Actor;

class ActorWardHealthChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c56800(BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>* object)
{
}
}   // namespace f4m_140c56800

// @f4 0x140c56810
namespace f4m_140c56810 {
// src: PC_PDB_2019 (BGSSaveGameBuffer, 24 bytes: the buffer at 0x8, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(unsigned int auiValue) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* Buffer;                      // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;          // 0x10
    unsigned int iBufferPosition;      // 0x14
};

namespace
{
    // src: PC_PDB_2019 (ReticuleController: a small array of form ids (local storage while bit 31 of the capacity is set))
    class ReticuleController
    {
    public:
        void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

        // The id count; a controller that was never created has none.
        unsigned int QSize() const { return this ? uiSize : 0; }

        unsigned int uiCapacityAndFlags;   // 0x00
        unsigned int uiPad04;
        unsigned int* pHeapData;           // 0x08
        unsigned int uiSize;               // 0x10
    };

    // Saves the controller's form ids: their count, then each one.
    // src: PC_PDB_2019 0x140c56810
    void ReticuleController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
    {
        const unsigned int uiCount = QSize();
        apSaveGameBuffer->SaveVariableSizedValue(uiCount);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            const unsigned int* pIds = (uiCapacityAndFlags & 0x80000000) ? reinterpret_cast<const unsigned int*>(&pHeapData) : pHeapData;
            const unsigned int uiFormID = pIds[i];
            apSaveGameBuffer->SaveData(uiFormID);
        }
    }
}
}   // namespace f4m_140c56810

// @f4 0x140c56920
namespace f4m_140c56920 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c56920(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        long value1 = _InterlockedIncrement(reinterpret_cast<long*>((arg1 + 0x8)));
    }
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value2 != arg1) {
        if (arg1 != 0) {
            long value3 = _InterlockedIncrement(reinterpret_cast<long*>((arg1 + 0x8)));
        }
        *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
        if (value2 != 0) {
            long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
            if (value4 == 0) {
                char* value5 = *reinterpret_cast<char**>(value2);
                (*reinterpret_cast<void (***)(char*)>(value2))[1](value2);
            }
        }
    }
    if (arg1 != 0) {
        long value10 = _InterlockedDecrement(reinterpret_cast<long*>((arg1 + 0x8)));
        if (value10 == 0) {
            char* value11 = *reinterpret_cast<char**>(arg1);
            (*reinterpret_cast<void (***)(char*)>(arg1))[1](arg1);
        }
    }
}
}   // namespace f4m_140c56920

// @f4 0x140c56980
namespace f4m_140c56980 {
struct MagicSystem_CastingSource;  // MagicSystem::CastingSource

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b119a0(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b11a60(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return FUN_141b119a0(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return FUN_141b11a60(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>
struct MagicSystem_CastingSourceArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool MagicSystem_CastingSourceArraySmall4::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(MagicSystem::CastingSource) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(MagicSystem::CastingSource) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140c56980

// @f4 0x140c56a30
namespace f4m_140c56a30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c56a30(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(arg0))[107](arg0);
    bool value3 = result2 == 2;
    return value3;
}
}   // namespace f4m_140c56a30

// @f4 0x140c56ac0
namespace f4m_140c56ac0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c56ac0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c56ac0

// @f4 0x140c56b10
namespace f4m_140c56b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c56b10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c56b10

// @f4 0x140c56b60
namespace f4m_140c56b60 {
extern unsigned char DAT_140c56d10[];
extern unsigned char DAT_142d2d9b0[];
extern __declspec(thread) unsigned char DAT_146a8d539;
void FUN_140424750(__int64, __int64, __int64);
__int64 FUN_1414c1bb0(__int64, int, int);
void FUN_141d6d890(__int64);
void FUN_141d6d8b0(__int64);
void FUN_141d6d8f0(__int64);
__int64 FUN_141d7f7c0(__int64, __int64);
__int64 FUN_141d7f880();

void FUN_140c56b60(__int64 value)
{
    __int64 value2;
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 value6;
    __int64 value7;
    value2 = FUN_141d7f880();
    value3 = value2;
    if (value2 != 0) {
        value4 = value2;
        value5 = 1;
        if (DAT_146a8d539 == 0) {
            FUN_141d6d890(value4);
        } else {
            value4 = 0;
            value5 = (unsigned int)value4 + 2;
        }
        FUN_140424750(FUN_1414c1bb0(value3, 3, (unsigned int)*(int*)FUN_141d7f7c0(value, (__int64)&value7)), (__int64)DAT_140c56d10, (__int64)DAT_142d2d9b0);
        if (value4 != 0) {
            value6 = value4;
            if (value5 == 0) {
                FUN_141d6d8f0(value6);
                goto done;
            }
            FUN_141d6d8b0(value6);
        }
        done:;
    }
}
}   // namespace f4m_140c56b60

// @f4 0x140c56c30
namespace f4m_140c56c30 {
// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

// src: Havok (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}

    unsigned int m_serialAndIndex;
};

// src: Havok (hknpEventType)
struct hknpEventType
{
    enum Enum
    {
        CONTACT_IMPULSE = 3
    };
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: Havok (hkSignal)
class hkSignal
{
public:
    hkBool unsubscribeInternal(void* object, const void* method, int methodSize);
};

// src: Havok (hknpEventSignal: hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>)
struct hknpEventSignal : public hkSignal
{
    typedef void (*Callback)(const hknpEventHandlerInput&, const hknpEvent&);

    hkBool unsubscribe(Callback callback) { return unsubscribeInternal(0, &callback, sizeof(callback)); }
};

// src: Havok (hknpWorld)
class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

void FUN_141d6d890(hknpBSWorld* apWorld) throw();  // hknpBSWorld::markForWrite
void FUN_141d6d8b0(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForWrite
void FUN_141d6d8f0(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForRead

// Set while this thread is inside the Havok step, so the world is not marked again.
extern __declspec(thread) bool DAT_146a8d539;

// Marks a world for writing for the lifetime of the object, unless this thread is inside the Havok step.  Reasoned name.
struct bhkWorldWriteScope
{
    enum Mode
    {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NONE = 2
    };

    bhkWorldWriteScope(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(MODE_WRITE)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                FUN_141d6d890(pWorld);
        }
        else
        {
            pWorld = 0;
            eMode = MODE_NONE;
        }
    }

    ~bhkWorldWriteScope()
    {
        if (pWorld)
        {
            if (eMode == MODE_READ)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int eMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject* apColObj) throw();  // bhkNPCollisionObject::AccessWorld (src: PC_PDB_2019)

namespace bhkTelekinesisListener
{
    void onContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
    void UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw();
}

// src: PC_PDB_2019 0x140c56c30
// Stops listening for the contact impulses of the collision object's body.
void bhkTelekinesisListener::UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw()
{
    hknpBSWorld* pWorld = FUN_141d7f880(apColObj);
    if (pWorld)
    {
        bhkWorldWriteScope kLock(pWorld);
        hknpEventSignal& kSignal = pWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, apColObj->GetBodyId());
        kSignal.unsubscribe(onContactImpulseEvent);
    }
}
}   // namespace f4m_140c56c30

// @f4 0x140c56d10
namespace f4m_140c56d10 {
struct RefCounted {
    virtual void vf0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Form {
    char pad[0x20];
    RefCounted ref;
};

struct Link {
    char pad[16];
    void* owner;
    void* GetOwner() const { return owner; }
};

struct Entry {
    char pad[0x88];
    Link* link;
};

struct Table {
    char pad[0x20];
    Entry* entries;
    char pad28[0x668];
    char lock[8];
};

struct Selector {
    Table* table;
    char pad[0x18];
    int side;
};

struct IdPair {
    char pad[8];
    int ids[2];
};

void FUN_1414b2500(void* lock);
void FUN_1414b2640(void* lock);
Form* FUN_140408580(void* owner);

void FUN_140c56d10(Selector* selector, IdPair* pair)
{
    if (pair->ids[0] == 0x7FFFFFFF || pair->ids[1] == 0x7FFFFFFF)
        return;
    Table* table = selector->table;
    unsigned int which = 1 - selector->side;
    __int64 id = pair->ids[which];
    FUN_1414b2500(table->lock);
    Entry* entry = &table->entries[id];
    FUN_1414b2640(table->lock);
    Link* link = entry->link;
    void* owner = link ? link->GetOwner() : 0;
    if (owner) {
        Form* form = FUN_140408580(owner);
        if (form) {
            _InterlockedIncrement(&form->ref.refCount);
            RefCounted* ref = &form->ref;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_140c56d10

// @f4 0x140c56de0
namespace f4m_140c56de0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c56de0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c56de0

// @f4 0x140c56e60
namespace f4m_140c56e60 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c56e60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c56e60

// @f4 0x140c56ef0
namespace f4m_140c56ef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c56ef0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c56ef0

// @f4 0x140c56f10
namespace f4m_140c56f10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c56f10(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c56f10

// @f4 0x140c56f60
namespace f4m_140c56f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c56f60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c56f60

// @f4 0x140c56fb0
namespace f4m_140c56fb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c56fb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c56fb0
