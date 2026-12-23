// src/f4staging/f4blk_140be0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <windows.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140be60a0
namespace f4m_140be60a0 {
struct VATSMenuPrivate_TargetHeading;  // VATSMenuPrivate::TargetHeading

// BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>
struct VATSMenuPrivate_TargetHeadingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VATSMenuPrivate_TargetHeadingArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140be60a0

// @f4 0x140be60d0
namespace f4m_140be60d0 {
// src: PC_PDB_2019 0x140be60d0
// void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >::Clear(bool)
// (Game/Interface/Menus/VATSMenu.cpp): destroys the elements and, when asked, frees the storage; the array is then
// empty.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, reduced)
struct ActionInfo
{
    char data[0x38];
};

}   // namespace VATSMenuPrivate

template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944> >::Clear(
    bool abFreeMemory);
}   // namespace f4m_140be60d0

// @f4 0x140be6130
namespace f4m_140be6130 {
// src: PC_PDB_2019 0x140be6130
// void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >
// ::Clear(bool abFreeMemory) (Game/Interface/Menus/VATSMenu.cpp): deletes the part infos and, when asked, frees the
// storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj
{
public:
    // src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj::FXPartInfo, reduced)
    class FXPartInfo
    {
    public:
        virtual ~FXPartInfo();
    };
};

}   // namespace VATSMenuPrivate

template void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >::Clear(
    bool abFreeMemory);
}   // namespace f4m_140be6130

// @f4 0x140be61c0
namespace f4m_140be61c0 {
// src: PC_PDB_2019 0x140be61c0
// void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896> >::Clear(bool)
// (Game/Interface/Menus/VATSMenu.cpp): destroys the elements and, when asked, frees the storage; the array is then
// empty.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::PartInfo, reduced)
class PartInfo
{
public:
    char data[0x38];
};

}   // namespace VATSMenuPrivate

template void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896> >::Clear(bool abFreeMemory);
}   // namespace f4m_140be61c0

// @f4 0x140be6220
namespace f4m_140be6220 {
// FUN_140be6220: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be6220 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_140be6220 {
    void FUN_140be6220(bool a_freeMemory);

    SmallArrayAllocator_140be6220 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be6220::FUN_140be6220(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140be6220

// @f4 0x140be63b0
namespace f4m_140be63b0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140be63b0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140be63b0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_140be63b0

// @f4 0x140be63c0
namespace f4m_140be63c0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140be63c0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140be63c0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_140be63c0

// @f4 0x140be63d0
namespace f4m_140be63d0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140be63d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140be63d0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_140be63d0

// @f4 0x140be63e0
namespace f4m_140be63e0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140be63e0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140be63e0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_140be63e0

// @f4 0x140be63f0
namespace f4m_140be63f0 {
void FUN_141b11be0();

void FUN_140be63f0(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140be63f0

// @f4 0x140be6400
namespace f4m_140be6400 {
void FUN_141b11be0();

void FUN_140be6400(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140be6400

// @f4 0x140be6410
namespace f4m_140be6410 {
void FUN_141b11be0();

void FUN_140be6410(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140be6410

// @f4 0x140be6420
namespace f4m_140be6420 {
void FUN_141b11be0();

void FUN_140be6420(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140be6420

// @f4 0x140be6430
namespace f4m_140be6430 {
// Does nothing (an empty override or callback).
void FUN_140be6430()
{
}
}   // namespace f4m_140be6430

// @f4 0x140be6440
namespace f4m_140be6440 {
// Does nothing (an empty override or callback).
void FUN_140be6440()
{
}
}   // namespace f4m_140be6440

// @f4 0x140be6450
namespace f4m_140be6450 {
// Does nothing (an empty override or callback).
void FUN_140be6450()
{
}
}   // namespace f4m_140be6450

// @f4 0x140be6460
namespace f4m_140be6460 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Holder
{
    uint8_t unknown000[0x20];
    RefCounted refCounted;
};

struct Element
{
    Holder* unknown000;
    uint8_t unknown008[8];
    RefCounted* unknown010;
    uint8_t unknown018[0x20];
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Element* elements;
};

void FUN_140be6460(ElementArray* object, uint32_t index, uint32_t count)
{
    Element* base;
    if (object->flags & 0x80000000)
        base = (Element*)&object->elements;
    else
        base = object->elements;
    Element* current = base + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted* item = current->unknown010;
        if (item != NULL)
        {
            if (InterlockedDecrement(&item->refCount) == 0)
                item->unknown008();
        }
        Holder* holder = current->unknown000;
        if (holder != NULL)
        {
            RefCounted* target = &holder->refCounted;
            if ((InterlockedDecrement(&target->refCount) & 0x3ff) == 0)
                target->unknown008();
        }
        ++current;
    }
}
}   // namespace f4m_140be6460

// @f4 0x140be64e0
namespace f4m_140be64e0 {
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

template<class T> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

namespace VATSMenuPrivate {
    struct PotentialVATSTarget {
        unsigned targetHandle;
        size_t targetIndex;
        BSTSmartPointer<VatsEffectTarget> effectTarget;
        float distance;
        bool selected;
    };
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140be64e0
void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    using VATSMenuPrivate::PotentialVATSTarget;
    PotentialVATSTarget* item = static_cast<PotentialVATSTarget*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~PotentialVATSTarget();
}
}   // namespace f4m_140be64e0

// @f4 0x140be66a0
namespace f4m_140be66a0 {
struct Element
{
    virtual void unknown000(int value);
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Element* elements;
};

void FUN_140be66a0(ElementArray* object, uint32_t index, uint32_t count)
{
    Element** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (Element**)object->elements;
    Element** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        Element* element = *current;
        if (element != NULL)
            element->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140be66a0

// @f4 0x140be6700
namespace f4m_140be6700 {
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
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class NiAVObject : public NiRefObject {};
class BGSBodyPart;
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

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140be6700
void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef VATSMenuPrivate::PartInfo PartInfo;
    PartInfo* item = static_cast<PartInfo*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        item[i].~PartInfo();
}
}   // namespace f4m_140be6700

// @f4 0x140be6890
namespace f4m_140be6890 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140be6890 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140be6890(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140be6890::FUN_140be6890(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140be6890

// @f4 0x140be68d0
namespace f4m_140be68d0 {
class ScrapArray_140be68d0 : public BSScrapArrayAllocator
{
public:
    void FUN_140be68d0(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 16-byte items.
void ScrapArray_140be68d0::FUN_140be68d0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(&base, functor, count, 0x10);
}
}   // namespace f4m_140be68d0

// @f4 0x140be6910
namespace f4m_140be6910 {
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28040[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140be6910(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = arg0;
    out1.f0 = DAT_142d28040;
    FUN_141b10d50((arg0 + 0xB0), &out1, arg1, 0x38);
}
}   // namespace f4m_140be6910

// @f4 0x140be6950
namespace f4m_140be6950 {
// Small-array heap allocator whose inline buffer holds 16 elements of 184 bytes.
// src: RTTI (vtable ??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$0LIA@@@@@6B@)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint8_t inlineBuffer[InlineBytes];
    void* heapBlock;
};

// Grows an array's storage.  src: modding community (BSTArrayBase methods)
extern "C" void FUN_141b10d50(void* array, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t count, uint32_t itemSize);

// The allocator occupies the first 0xb88 bytes of the object; the array follows it.
// src: RTTI (allocator type) and the accessed offsets
struct SmallArrayOwner {
    BSTSmallArrayHeapAllocator<2944> allocator;
    BSTArrayBase array;

    void FUN_140be6950(uint32_t count);
};

void SmallArrayOwner::FUN_140be6950(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> > functor(&allocator);
    FUN_141b10d50(&array, &functor, count, 0xb8);
}
}   // namespace f4m_140be6950

// @f4 0x140be6990
namespace f4m_140be6990 {
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d19240[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140be6990(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = arg0;
    out1.f0 = DAT_142d19240;
    FUN_141b10d50((arg0 + 0x88), &out1, arg1, 8);
}
}   // namespace f4m_140be6990

// @f4 0x140be69d0
namespace f4m_140be69d0 {
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28018[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140be69d0(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = arg0;
    out1.f0 = DAT_142d28018;
    FUN_141b10d50((arg0 + 0x388), &out1, arg1, 0x38);
}
}   // namespace f4m_140be69d0

// @f4 0x140be6a10
namespace f4m_140be6a10 {
// A heap block with room for N bytes of inline storage.  src: RTTI (class key and template argument)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    union {
        void* heap;
        char local[N];
    } storage;
};

// A byte array with 26 bytes of inline storage.
struct BSTSmallByteArray : BSTSmallArrayHeapAllocator<26> {
    BSTArrayBase base;
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize);

// src: reasoned name (grows the small byte array to hold at least capacity items)
void BSTSmallByteArray_Reserve(BSTSmallByteArray* array, uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> > functor(array);
    FUN_141b10d50(&array->base, functor, capacity, 1);
}
}   // namespace f4m_140be6a10

// @f4 0x140be6a50
namespace f4m_140be6a50 {
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

void FUN_140be6a50(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = FUN_141b10d50(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_140be6a50

// @f4 0x140be6ab0
namespace f4m_140be6ab0 {
void FUN_1401e7f50(char*);
void FUN_140d5e1f0(char*, char*);
void FUN_140be6b00(char*);
extern char* DAT_145ac64f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140be6ab0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x88));
    if (value2 == 0) {
        char* value3 = *reinterpret_cast<char**>((value1 + 0x90));
        if (value3 == 0) {
            FUN_1401e7f50(value1);
            char* value5 = DAT_145ac64f0;
            FUN_140d5e1f0(value5, (arg0 + 0x10));
        }
    }
    FUN_140be6b00(arg0);
}
}   // namespace f4m_140be6ab0

// @f4 0x140be6b00
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140be6b00 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

extern __declspec(align(16)) const __m128 DAT_145a68fd0;
extern __declspec(align(16)) const __m128 DAT_142c49380;
extern float DAT_145a68f88;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    hkVector4f ToHavok() const {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), DAT_145a68fd0), DAT_142c49380);
        return result;
    }
};

template<class T>
class NiPointer {
public:
    T* ptr;
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }
};
struct NiTransform {
    float rotate[12];
    NiPoint3 translate;
    float scale;
};
class NiAVObject : public NiRefObject {
public:
    char pad10[0x70 - 0x10];
    NiTransform world;
};

class PlayerCamera {
public:
    bool GetCameraPosition(NiPoint3& arPosition, bool abAddPlayerPos) throw();
};
extern PlayerCamera* DAT_1458ceb28;

struct bhkCollisionQueryResultHandle {
    unsigned long long data;
    bhkCollisionQueryResultHandle() {}
};

struct hkcdRay;
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);
struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    __forceinline void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction = hkSimdFloat32::getConstant(HK_QUADREAL_1)) {
        hkVector4f direction;
        direction.setSub(end, start);
        hkcdRay_setDirection(direction, fraction, this);
        m_origin = start;
    }
};
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray) {
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
    hknpRayCastQuery(const hkVector4f& start, const hkVector4f& end) { m_ray.setEndPoints(start, end); m_flags = 0; }
};

class bhkCollisionQueryRequest {
public:
    bhkCollisionQueryRequest(const hknpRayCastQuery& query, unsigned char type) throw();
    char pad00[0x30];
    unsigned long long layerMask;
    hkRefPtr<hkReferencedObject> userData;
    char pad40[0x44 - 0x40];
    unsigned pad44 : 7;
    unsigned flag : 1;
    unsigned pad45 : 24;
};
namespace bhkCollisionQuery {
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& req) throw();
}

class CFilter {
public:
    CFilter() {}
    unsigned short layer;
    unsigned short group;
};
class Actor {
public:
    CFilter GetCollisionFilter() const throw();
};
extern Actor* DAT_145aa4388;

class BGSBodyPart;
class VatsEffectTarget;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace VATSMenuPrivate {
struct PartInfo {
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spPartObj;
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
    unsigned OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;
    void IssueRaycast();
};
}

// src: PC_PDB_2019 0x140be6b00
void VATSMenuPrivate::PartInfo::IssueRaycast() {
    if (spPartObj) {
        NiPoint3A camPos;
        DAT_1458ceb28->GetCameraPosition(camPos, true);
        hkVector4f raycastToHK;
        raycastToHK(0) = spPartObj->world.translate.x * DAT_145a68f88;
        raycastToHK(1) = spPartObj->world.translate.y * DAT_145a68f88;
        raycastToHK(2) = spPartObj->world.translate.z * DAT_145a68f88;
        raycastToHK(3) = 0.0f;
        hknpRayCastQuery raycastInput(camPos.ToHavok(), raycastToHK);
        raycastInput.m_filterData.m_collisionFilterInfo = DAT_145aa4388->GetCollisionFilter().group << 16;
        bhkCollisionQueryRequest req(raycastInput, 1);
        req.flag = 0;
        req.layerMask = 0x28026616;
        req.flag = 1;
        hPartRaycast = bhkCollisionQuery::RequestQuery(req);
    }
}
}   // namespace f4m_140be6b00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140be6cf0
namespace f4m_140be6cf0 {
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3;  // BSTSmallArray<VATSMenuPrivate::ActionInfo,3>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944>>
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944 : BSTSmallArrayHeapAllocator<2944>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 184  /* sizeof(BSTSmallArray<VATSMenuPrivate::ActionInfo,3>) */);
}
}   // namespace f4m_140be6cf0

// @f4 0x140be6d30
namespace f4m_140be6d30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140be6d30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140be6d30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140be6d30;
class Unknown140be6d30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140be6d30 {
public:
    virtual ~UnknownSink140be6d30();
    virtual int ProcessEvent(const UnknownEvent140be6d30* event, Unknown140be6d30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140be6d30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140be6d30*> sinks;
    BSTArray<UnknownSink140be6d30*> pendingRegisters;
    BSTArray<UnknownSink140be6d30*> pendingUnregisters;
    int8_t notifying;

    void FUN_140be6d30(const UnknownEvent140be6d30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140be6d30::FUN_140be6d30(const UnknownEvent140be6d30* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140be6d30
