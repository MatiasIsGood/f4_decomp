// src/f4staging/f4blk_140420000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14042f010
namespace f4m_14042f010 {
struct S { char pad[0x18]; uint16_t flags; };
void FUN_14042f010(S* self, bool set) {
    if (set) self->flags |= 8;
    else self->flags = (uint16_t)(self->flags & (uint16_t)~8);
}
}   // namespace f4m_14042f010

// @f4 0x14042f030
namespace f4m_14042f030 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
};


void FUN_14042f030(Object* apArg1)
{
    apArg1->vf35();
}
}   // namespace f4m_14042f030

// @f4 0x14042f040
namespace f4m_14042f040 {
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

// BSTArray<uint, BSTSmallArrayHeapAllocator<16>>
struct UintArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArraySmall16::SetSize(uint32_t newSize)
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
                result = Allocate(newSize, 4  /* sizeof(uint) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14042f040

// @f4 0x14042f130
namespace f4m_14042f130 {
// Does nothing (an empty override or callback).
void FUN_14042f130()
{
}
}   // namespace f4m_14042f130

// @f4 0x14042f140
namespace f4m_14042f140 {
struct S { char pad[0x140]; uint8_t flags; };
void FUN_14042f140(S* self, bool set) {
    if (set) self->flags |= 2;
    else self->flags &= 0xfd;
}
}   // namespace f4m_14042f140

// @f4 0x14042f160
namespace f4m_14042f160 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_14042f160(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_14042f160

// @f4 0x14042f1f0
namespace f4m_14042f1f0 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_14042f1f0(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, oldObject, 0);
            }
        }
    }
}
}   // namespace f4m_14042f1f0

// @f4 0x14042f260
namespace f4m_14042f260 {
struct ReferenceHandle
{
    uint32_t value;
};

struct ReferenceHandleMapItem
{
    ReferenceHandleMapItem* next;
    ReferenceHandle key;
    ReferenceHandle value;
};

class ReferenceHandleMap
{
public:
    void FUN_14042f260(ReferenceHandleMapItem* item, const ReferenceHandle& key, const ReferenceHandle& value);
};

void ReferenceHandleMap::FUN_14042f260(ReferenceHandleMapItem* item, const ReferenceHandle& key, const ReferenceHandle& value)
{
    item->key = key;
    item->value = value;
}
}   // namespace f4m_14042f260

// @f4 0x14042f270
namespace f4m_14042f270 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_14042f270(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_14042f270

// @f4 0x14042f280
namespace f4m_14042f280 {
bool FUN_14042f280(const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_14042f280

// @f4 0x14042f290
namespace f4m_14042f290 {
// src: reasoned name

extern unsigned char DAT_146542ba8[];

void* FUN_14042f290()
{
    return DAT_146542ba8;
}
}   // namespace f4m_14042f290

// @f4 0x14042f2a0
namespace f4m_14042f2a0 {
uint32_t FUN_14042f2a0(uint32_t n) {
    if (n <= 31) return 1u << n;
    return 0;
}
}   // namespace f4m_14042f2a0

// @f4 0x14042f2b0
namespace f4m_14042f2b0 {
class TESObjectREFR;

bool FUN_14042f2b0(const TESObjectREFR*)
{
    return false;
}
}   // namespace f4m_14042f2b0

// @f4 0x14042f2c0
namespace f4m_14042f2c0 {
// Does nothing (an empty override or callback).
void FUN_14042f2c0()
{
}
}   // namespace f4m_14042f2c0

// @f4 0x14042f2d0
namespace f4m_14042f2d0 {
// Does nothing (an empty override or callback).
void FUN_14042f2d0()
{
}
}   // namespace f4m_14042f2d0

// @f4 0x14042f2e0
namespace f4m_14042f2e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_14042e270(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_14042f2e0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_14042e270(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14042f2e0

// @f4 0x14042f480
namespace f4m_14042f480 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1401b0fa0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_14042f480(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_1401b0fa0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14042f480

// @f4 0x14042f620
namespace f4m_14042f620 {
struct _14042f620_BSString {
    uint8_t inlineBuf[0x100];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_14042f620(char* fmt, va_list args);
};

int _14042f620_BSString::Format_14042f620(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x100;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_14042f620

// @f4 0x14042f750
namespace f4m_14042f750 {
uint64_t FUN_140087cd0(uint64_t, uint64_t);

extern uint32_t DAT_1438cce04;

uint64_t FUN_14042f750(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    const uint32_t value1 = DAT_1438cce04;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
    outputValue1 = value1;
    const uint64_t callResult1 = FUN_140087cd0(value2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_14042f750

// @f4 0x14042f980
namespace f4m_14042f980 {
struct Source_14042f980 {
    void* base;                    
    uint8_t unk08[8];              
    uint32_t count;                
    uint8_t unk14[4];              
};

struct Result_14042f980 {
    void* value;                   
};

struct Holder_14042f980 {
    void* unk00;                   
    void* unk08;                   
    void* unk10;                   
    Result_14042f980* (*unk18)(Source_14042f980*, Result_14042f980*);  
};

Result_14042f980* FUN_14042f980(Holder_14042f980* holder, Source_14042f980* source, Result_14042f980* out)
{
    return holder->unk18(source, out);
}

Result_14042f980* computeEnd_14042f980(Source_14042f980* source, Result_14042f980* out)
{
    uint32_t count = source->count;
    if (count == 0) {
        out->value = 0;
        return out;
    }
    void* base = source->base;
    out->value = (uint8_t*)base + count * 8;
    return out;
}
}   // namespace f4m_14042f980

// @f4 0x14042f990
namespace f4m_14042f990 {
// Returns an iterator one past the last element of a pointer array, or a null iterator when the array is empty. Name unknown.
struct FUN_14042f990_Array
{
    void** pData;            // 00
    unsigned int uiCapacity; // 08
    unsigned int uiPad0C;    // 0C
    unsigned int uiSize;     // 10

    struct Iterator
    {
        Iterator(void** apCurrent) : pCurrent(apCurrent) {}
        void** pCurrent;
    };

    Iterator FUN_14042f990() const;
};

FUN_14042f990_Array::Iterator FUN_14042f990_Array::FUN_14042f990() const
{
    unsigned int uiCount = uiSize;
    if (uiCount == 0)
    {
        return Iterator(nullptr);
    }
    return Iterator(&pData[uiCount]);
}
}   // namespace f4m_14042f990

// @f4 0x14042f9c0
namespace f4m_14042f9c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14042f9c0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14042f9c0

// @f4 0x14042f9f0
namespace f4m_14042f9f0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14042f9f0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14042f9f0

// @f4 0x14042fa20
namespace f4m_14042fa20 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14042fa20(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14042fa20

// @f4 0x14042fa50
namespace f4m_14042fa50 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint64_t** FUN_14042fa50(uint64_t** result);
};

uint64_t** Object::FUN_14042fa50(uint64_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    *result = entries + count;
    return result;
}
}   // namespace f4m_14042fa50

// @f4 0x14042fa80
namespace f4m_14042fa80 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14042fa80(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14042fa80

// @f4 0x14042fab0
namespace f4m_14042fab0 {
// A small pointer array with inline storage.  src: reasoned name
struct SmallPtrArray {
    uint32_t m_uFlags;          // +0x00
    union {
        void* m_pData;          // +0x08
        uint8_t m_inline[0x200];
    };
    uint32_t m_uSize;           // +0x208
};

// Returns a pointer to the slot at the current size.  src: reasoned name
void** FUN_14042fab0(SmallPtrArray* self, void** pOut)
{
    uint32_t n = self->m_uSize;
    if (n == 0) {
        *pOut = 0;
        return pOut;
    }

    void** pBase;
    if (self->m_uFlags & 0x80000000)
        pBase = (void**)self->m_inline;
    else
        pBase = (void**)self->m_pData;

    *pOut = pBase + n;
    return pOut;
}
}   // namespace f4m_14042fab0

// @f4 0x14042faf0
namespace f4m_14042faf0 {
uint64_t FUN_14042faf0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = value2 + (static_cast<uint64_t>(value1) * 8);
    return arg2;
}
}   // namespace f4m_14042faf0

// @f4 0x14042fb20
namespace f4m_14042fb20 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14042fb20(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14042fb20

// @f4 0x14042fb50
namespace f4m_14042fb50 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14042fb50(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_14042fb50

// @f4 0x14042fb70
namespace f4m_14042fb70 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* elements;
    uint8_t unknown010[0x8];
    uint32_t count;
};

Element** FUN_14042fb70(Object* object, Element** result)
{
    if (object->count == 0)
    {
        *result = nullptr;
        return result;
    }
    *result = &object->elements[object->count];
    return result;
}
}   // namespace f4m_14042fb70

// @f4 0x14042fba0
namespace f4m_14042fba0 {
uint64_t FUN_14042fba0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x58) + value2);
    return arg2;
}
}   // namespace f4m_14042fba0

// @f4 0x14042fbd0
namespace f4m_14042fbd0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned int u18;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* FUN_14042fbd0(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u18)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u8 + (((unsigned __int64)apThis->u18 * 5) * 8);
	return apArg1;
}
}   // namespace f4m_14042fbd0

// @f4 0x14042fc00
namespace f4m_14042fc00 {
uint64_t FUN_14042fc00(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2) = value2 + (static_cast<uint64_t>(value1) * 8);
    return arg2;
}
}   // namespace f4m_14042fc00

// @f4 0x14042fc30
namespace f4m_14042fc30 {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_14042fc30
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_14042fc30
{
    hkVector4Comparison_14042fc30 FUN_14042fc30(const hkVector4_14042fc30& other) const; // equal
    __m128 quad;
};

hkVector4Comparison_14042fc30 hkVector4_14042fc30::FUN_14042fc30(const hkVector4_14042fc30& other) const
{
    hkVector4Comparison_14042fc30 result;
    result.mask = _mm_cmpeq_ps(other.quad, quad);
    return result;
}
}   // namespace f4m_14042fc30

// @f4 0x14042fc40
namespace f4m_14042fc40 {
struct Vector3
{
    float x;
    float y;
    float z;
    float unknown00c;
};

int FUN_14042fc40(const Vector3& object, const Vector3& other, float tolerance)
{
    __m128 delta = _mm_load_ps(&object.x);
    __m128 limit = _mm_set1_ps(tolerance);
    delta = _mm_sub_ps(delta, _mm_load_ps(&other.x));
    delta = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(delta), 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(delta, limit)) & 7) == 7;
}
}   // namespace f4m_14042fc40

// @f4 0x14042fc70
namespace f4m_14042fc70 {
struct BoundPair {
    uint32_t FUN_14042fc70(const BoundPair& other) const;

    __m128 center;
    __m128 extent;
};

// True when the x, y and z lanes of both vectors are equal.
uint32_t BoundPair::FUN_14042fc70(const BoundPair& other) const {
    __m128 equal = _mm_and_ps(_mm_cmpeq_ps(other.extent, extent), _mm_cmpeq_ps(other.center, center));
    return (_mm_movemask_ps(equal) & 7) == 7;
}
}   // namespace f4m_14042fc70

// @f4 0x14042fca0
namespace f4m_14042fca0 {
// src: reasoned name; compares a pointer payload only for value type 8.
int MatchesTypedPointerPayload(void* object, void* const* value, unsigned int type)
{
    if (type == 8 && *value == *reinterpret_cast<void**>(static_cast<char*>(object) + 0x18))
        return 1;
    return 0;
}
}   // namespace f4m_14042fca0

// @f4 0x14042fcc0
namespace f4m_14042fcc0 {
// src: REASONED enables all bits selected by the mask.
void EnableMaskedFlags(uint32_t* flags, uint32_t mask) {
    *flags |= mask;
}
}   // namespace f4m_14042fcc0

// @f4 0x14042fcd0
namespace f4m_14042fcd0 {
// src: Havok hkVector4
struct hkVector4_14042fcd0
{
    void FUN_14042fcd0(const hkVector4_14042fcd0& a, const hkVector4_14042fcd0& b); // setAnd
    __m128 quad;
};

void hkVector4_14042fcd0::FUN_14042fcd0(const hkVector4_14042fcd0& a, const hkVector4_14042fcd0& b)
{
    quad = _mm_and_ps(a.quad, b.quad);
}
}   // namespace f4m_14042fcd0

// @f4 0x14042fce0
namespace f4m_14042fce0 {
void FUN_14042fce0(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_mul_ps(*a, *b);
}
}   // namespace f4m_14042fce0

// @f4 0x14042fcf0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14042fcf0 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

// src: reasoned name (hkcdRay from the SDK's hkcdRay.h/.inl, members under their real names)
struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
    void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

void hkcdRay::setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = origin;
}
}   // namespace f4m_14042fcf0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
