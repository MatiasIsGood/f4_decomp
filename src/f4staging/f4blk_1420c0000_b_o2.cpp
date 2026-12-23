// src/f4staging/f4blk_1420c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1420cb240
namespace f4m_1420cb240 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c85f0(ArrData* self, void* heap, uint64_t newCap);

void target_1420cb240(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c85f0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c85f0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cb240

// @f4 0x1420cb2a0
namespace f4m_1420cb2a0 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class DisplayObjectBase : public RefCountNTSImpl
{
};
}

// src: PC_PDB_2019 0x1420cb2a0
template void ArrayDataBase<Ptr<GFx::DisplayObjectBase>, AllocatorDH<Ptr<GFx::DisplayObjectBase>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_1420cb2a0

// @f4 0x1420cb350
namespace f4m_1420cb350 {
struct InteractiveObjectPtr {
    void* pObject;
};

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

struct ArrayDataBase {
    InteractiveObjectPtr* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;
};

extern "C" {
void FUN_1420c8740(void* thisPtr, const void* pheapAddr, unsigned __int64 capacity);
void FUN_14210ecb0(void* object);
}

// src: PC_PDB_2019 0x1420cb350
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,
//   Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,327>,
//   Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct
void FUN_1420cb350(ArrayDataBase* array, const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = newSize;
    if (newSize < array->Size)
    {
        unsigned __int64 count = array->Size - newSize;
        InteractiveObjectPtr* item = &array->Data[newSize - 1 + count];
        while (count != 0)
        {
            if (item->pObject != nullptr)
                FUN_14210ecb0(item->pObject);
            --item;
            --count;
        }
        if (oldSize < (array->Policy.Capacity >> 1))
        {
            ArrayDataBase* self = array;
            FUN_1420c8740(array, pheapAddr, newSize);
            self->Size = oldSize;
            return;
        }
        array->Size = oldSize;
        return;
    }
    if (oldSize > array->Policy.Capacity)
    {
        newSize += newSize >> 2;
        ArrayDataBase* self = array;
        FUN_1420c8740(array, pheapAddr, newSize);
        self->Size = oldSize;
        return;
    }
    array->Size = oldSize;
}
}   // namespace f4m_1420cb350

// @f4 0x1420cb400
namespace f4m_1420cb400 {
// src: PC_PDB_2019 0x1420cb400
namespace Scaleform {

class RefCountNTSImpl;

class ArrayDefaultPolicy {
public:
    unsigned __int64 Capacity;
};

namespace GFx {
class InteractiveObject;
}

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int HeapID>
class AllocatorLH {
};

template <class T, class Alloc, class Policy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    Policy PolicyData;

    void ResizeNoConstruct(void const* pheapAddr, unsigned __int64 newSize);
};

} // namespace Scaleform

extern "C" void FUN_1420c87f0(void* self, void const* pheapAddr, unsigned __int64 newSize);
extern "C" void FUN_14210ecb0(void* object);

// src: PC_PDB_2019 0x1420cb400
void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,
                              Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 323>,
                              Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const* pheapAddr,
                                                                                unsigned __int64 newSize)
{
    unsigned __int64 size = Size;
    if (newSize < size) {
        unsigned __int64 count = size - newSize;
        Ptr<GFx::InteractiveObject>* item = &Data[newSize - 1 + count];
        for (; count != 0; --count) {
            if (item->pObject != nullptr)
                FUN_14210ecb0(item->pObject);
            --item;
        }
        if (newSize < (PolicyData.Capacity >> 1))
            FUN_1420c87f0(this, pheapAddr, newSize);
    } else {
        if (newSize > PolicyData.Capacity)
            FUN_1420c87f0(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace f4m_1420cb400

// @f4 0x1420cb4b0
namespace f4m_1420cb4b0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb4b0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorGH<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cb4b0

// @f4 0x1420cb580
namespace f4m_1420cb580 {
struct Counter_1420c65c0;

struct RefCounted_1420cb580
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct PointerArray_1420cb580
{
    void** data;
    uint64_t size;
    uint64_t capacity;
};
void FUN_1421aca00(Counter_1420c65c0*);
void FUN_1420c8930(PointerArray_1420cb580* array, void* allocator, uint64_t newCapacity);

void FUN_1420cb580(PointerArray_1420cb580* array, void* allocator, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    if (newSize < oldSize)
    {
        uint64_t count = oldSize - newSize;
        void** slot = array->data + (newSize - 1) + count;
        while (count != 0)
        {
            uintptr_t value = (uintptr_t)*slot;
            if (value != 0)
            {
                if ((value & 1) != 0)
                    *slot = (void*)(value - 1);
                else
                {
                    RefCounted_1420cb580* object = (RefCounted_1420cb580*)value;
                    if (--object->refCount == 0)
                        FUN_1421aca00((Counter_1420c65c0*)object);
                }
            }
            --slot;
            --count;
        }
        if (newSize < (array->capacity >> 1))
            FUN_1420c8930(array, allocator, newSize);
        array->size = newSize;
    }
    else
    {
        if (newSize > array->capacity)
        {
            FUN_1420c8930(array, allocator, newSize + (newSize >> 2));
            array->size = newSize;
        }
        else
        {
            array->size = newSize;
        }
    }
}
}   // namespace f4m_1420cb580

// @f4 0x1420cb640
namespace f4m_1420cb640 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb640
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cb640

// @f4 0x1420cb710
namespace f4m_1420cb710 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class NamespaceSet : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb710
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, 340>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, 340> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cb710

// @f4 0x1420cb7e0
namespace f4m_1420cb7e0 {
namespace Scaleform
{
typedef size_t UPInt;

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCCNext;
    void* pRCCPrev;
    void* pNextToKill;
    void* pPrevToKill;
    mutable unsigned int RefCount;
};

namespace ClassTraits
{
class Traits : public RefCountBaseGC<328>
{
};
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if (reinterpret_cast<UPInt>(pObject) & 1)
            {
                pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
            }
            else
            {
                pObject->Release();
            }
        }
    }

    T* pObject;
};
}
}

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* data, UPInt count)
    {
        data += count - 1;
        for (UPInt i = 0; i < count; ++i, --data)
        {
            data->~T();
        }
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

typedef GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits> TraitsPtr;

// src: PC_PDB_2019 0x1420cb7e0
template <>
void ArrayDataBase<TraitsPtr, AllocatorLH<TraitsPtr, 340>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<TraitsPtr, 340>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
        {
            Reserve(pheapAddr, newSize);
        }
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cb7e0

// @f4 0x1420cb8b0
namespace f4m_1420cb8b0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class VMFile : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class VMAbcFile : public Scaleform::GFx::AS3::VMFile
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb8b0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, AllocatorGH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cb8b0

// @f4 0x1420cb980
namespace f4m_1420cb980 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class VMFile : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class VMAbcFile : public Scaleform::GFx::AS3::VMFile
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb980
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cb980

// @f4 0x1420cba50
namespace f4m_1420cba50 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }

    size_t Capacity;
};

template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

namespace GFx {
namespace AS3 {

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint8_t pad00[0x20];
    mutable uint32_t RefCount;
};

class VMAbcFile : public RefCountBaseGC<328> {
};

template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1u) != 0) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

}  // namespace AS3
}  // namespace GFx

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x1420cba50
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
    size_t oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

template void ArrayDataBase<
    GFx::AS3::SPtr<GFx::AS3::VMAbcFile>,
    AllocatorLH<GFx::AS3::SPtr<GFx::AS3::VMAbcFile>, 340>,
    ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize);

}  // namespace Scaleform
}   // namespace f4m_1420cba50

// @f4 0x1420cbb20
namespace f4m_1420cbb20 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class VMAppDomain : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cbb20
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, 329>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, 329> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cbb20

// @f4 0x1420cbbf0
namespace f4m_1420cbbf0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class Instance : public Scaleform::GFx::AS3::Object
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::Instance
{
};

// Only the base this function needs.
class XML : public Scaleform::GFx::AS3::Instances::fl::Object
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cbbf0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cbbf0

// @f4 0x1420cbcc0
namespace f4m_1420cbcc0 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

class WeakPtrProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Memory::Free(this);
    }

    int RefCount;
    void* pObject;
};

template <class C>
class WeakPtr
{
public:
    Ptr<WeakPtrProxy> pProxy;
};

namespace GFx { class DisplayObject; }

// src: PC_PDB_2019 0x1420cbcc0
template void ArrayDataBase<WeakPtr<GFx::DisplayObject>, AllocatorLH<WeakPtr<GFx::DisplayObject>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_1420cbcc0

// @f4 0x1420cbd80
namespace f4m_1420cbd80 {
// Scaleform::ArrayDataBase<GFx::ASString, AllocatorLH<GFx::ASString, 323>, ArrayDefaultPolicy>::ResizeNoConstruct
// src: PC_PDB_2019 0x1420cbd80 (Scaleform/GFx/AS3/AS3_All.cpp); body as in the Scaleform SDK (SF_ArrayBase.h).

namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx
    {
        // src: Scaleform SDK (ASStringNode, reduced)
        class ASStringNode
        {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;          // 00
            void* pManager;             // 08
            ASStringNode* pNextAlloc;   // 10
            unsigned int RefCount;      // 18
        };

        // src: Scaleform SDK (ASString, reduced)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    // src: Scaleform SDK (AllocatorBaseLH / AllocatorLH, reduced)
    template <class T, int SID>
    struct AllocatorLH
    {
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    template void ArrayDataBase<GFx::ASString, AllocatorLH<GFx::ASString, 323>, ArrayDefaultPolicy>::ResizeNoConstruct(const void*, UPInt);
}
}   // namespace f4m_1420cbd80

// @f4 0x1420cbe30
namespace f4m_1420cbe30 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1420c9010(ArrData* self, void* heap, uint64_t newCap);

void target_1420cbe30(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1420c9010(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1420c9010(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1420cbe30

// @f4 0x1420cbe90
namespace f4m_1420cbe90 {
// src: PC_PDB_2019 0x1420cbe90
// Scaleform ArrayDataBase<AS3::Multiname>::ResizeNoConstruct: shrinking destroys the dropped multinames
// (last first) and gives memory back once under half the capacity; growing past the capacity reserves 25% extra;
// then the size is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Multiname
{
public:
    ~Multiname();

    uint8_t data[0x30];
};
}
}

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Multiname StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cbe90

// @f4 0x1420cbf50
namespace f4m_1420cbf50 {
// src: PC_PDB_2019 0x1420cbf50
// Scaleform ArrayDataBase<AS3::Value, AllocatorDH>::ResizeNoConstruct: shrinking destroys the dropped values
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorDH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Value StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorDH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorDH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cbf50

// @f4 0x1420cbff0
namespace f4m_1420cbff0 {
// src: PC_PDB_2019 0x1420cbff0
// Scaleform ArrayDataBase<AS3::Value, AllocatorGH>::ResizeNoConstruct: shrinking destroys the dropped values
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorGH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Value StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorGH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorGH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1420cbff0
