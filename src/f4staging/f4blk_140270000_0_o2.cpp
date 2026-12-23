// src/f4staging/f4blk_140270000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140270000
namespace f4m_140270000 {
// Does nothing (an empty override or callback).
void FUN_140270000()
{
}
}   // namespace f4m_140270000

// @f4 0x140270010
namespace f4m_140270010 {
// Does nothing (an empty override or callback).
void FUN_140270010()
{
}
}   // namespace f4m_140270010

// @f4 0x140270020
namespace f4m_140270020 {
struct Entry
{
    uint64_t value0;
    uint64_t value1;
    uint8_t unknown010[0x20];
    uint64_t value30;
    uint8_t unknown038[8];
};

struct EntryArray
{
    Entry* entries;
};

void FUN_140270020(EntryArray* object, uint32_t start, uint32_t count)
{
    Entry* entry = &object->entries[start];
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->value0 = zero;
                entry->value1 = zero;
                entry->value30 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140270020

// @f4 0x140270050
namespace f4m_140270050 {
// A 16-byte entry of the table.  src: reasoned name
struct TableEntry {
    const void* first;   // 0x00
    const void* second;  // 0x08
};

// The table owning the entries: the base pointer at +0x08.  src: reasoned name
struct EntryTable {
    TableEntry* entries;  // 0x00
};

// Clears the two pointers of each of the count entries starting at the given index.
// src: reasoned name
void FUN_140270050(EntryTable* self, uint32_t index, uint32_t count)
{
    TableEntry* entry = &self->entries[index];
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (entry != NULL) {
                entry->first = NULL;
                entry->second = NULL;
            }
            ++entry;
        } while (--remaining);
    }
}
}   // namespace f4m_140270050

// @f4 0x140270080
namespace f4m_140270080 {
// Does nothing (an empty override or callback).
void FUN_140270080()
{
}
}   // namespace f4m_140270080

// @f4 0x140270090
namespace f4m_140270090 {
// Empty no-op stub.
void __stdcall FUN_140270090() {}
}   // namespace f4m_140270090

// @f4 0x1402700a0
namespace f4m_1402700a0 {
// Does nothing (an empty override or callback).
void FUN_1402700a0()
{
}
}   // namespace f4m_1402700a0

// @f4 0x1402700b0
namespace f4m_1402700b0 {
class PinnedArrayAllocator;
void FUN_14026ae90(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1402700b0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1402700b0()
{
    FUN_14026ae90(allocator);
}
}   // namespace f4m_1402700b0

// @f4 0x1402700c0
namespace f4m_1402700c0 {
// Does nothing (an empty override or callback).
void FUN_1402700c0()
{
}
}   // namespace f4m_1402700c0

// @f4 0x1402700d0
namespace f4m_1402700d0 {
// Does nothing (an empty override or callback).
void FUN_1402700d0()
{
}
}   // namespace f4m_1402700d0

// @f4 0x1402700e0
namespace f4m_1402700e0 {
// Does nothing (an empty override or callback).
void FUN_1402700e0()
{
}
}   // namespace f4m_1402700e0

// @f4 0x1402700f0
namespace f4m_1402700f0 {
// Does nothing (an empty override or callback).
void FUN_1402700f0()
{
}
}   // namespace f4m_1402700f0

// @f4 0x140270100
namespace f4m_140270100 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct Slot_140270100
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    RefCountedObject* object;
    void* unk38;
};

struct SlotOwner_140270100
{
    Slot_140270100* slots;
};

void FUN_140270100(SlotOwner_140270100* owner, uint32_t index, uint32_t count)
{
    Slot_140270100* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}
}   // namespace f4m_140270100

// @f4 0x140270190
namespace f4m_140270190 {
extern const void* const DAT_142c67f28[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReservePinnedArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c67f28, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x4);
}
}   // namespace f4m_140270190

// @f4 0x1402701d0
namespace f4m_1402701d0 {
struct DispatchView1402701d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c67f28[];
void FUN_141b10d50(void* storage, const DispatchView1402701d0* view, uint32_t index, uint32_t width);

void FUN_1402701d0(void* self, uint32_t index)
{
    DispatchView1402701d0 view = { DAT_142c67f28, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_1402701d0

// @f4 0x140270210
namespace f4m_140270210 {
struct DispatchView140270210 { const void* dispatch; void* receiver; };
extern const char DAT_142c67f28[];
void FUN_141b10d50(void* storage, const DispatchView140270210* view, uint32_t index, uint32_t width);

void FUN_140270210(void* self, uint32_t index)
{
    DispatchView140270210 view = { DAT_142c67f28, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_140270210

// @f4 0x140270250
namespace f4m_140270250 {
extern const void* const DAT_142c67f28[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReservePinnedArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c67f28, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0xc);
}
}   // namespace f4m_140270250

// @f4 0x140270290
namespace f4m_140270290 {
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c67f28[];

uint64_t FUN_140270290(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c67f28);
    const uint64_t callResult1 = FUN_141b10d50((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2), 12);
    return callResult1;
}
}   // namespace f4m_140270290

// @f4 0x1402702d0
namespace f4m_1402702d0 {
struct DispatchView1402702d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c67f28[];
void FUN_141b10d50(void* storage, const DispatchView1402702d0* view, uint32_t index, uint32_t width);

void FUN_1402702d0(void* self, uint32_t index)
{
    DispatchView1402702d0 view = { DAT_142c67f28, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_1402702d0

// @f4 0x140270310
namespace f4m_140270310 {
struct NVFlex_Simulation_Explosion;  // NVFlex::Simulation::Explosion

// BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>
struct NVFlex_Simulation_ExplosionArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NVFlex_Simulation_ExplosionArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 36  /* sizeof(NVFlex::Simulation::Explosion) */);
}
}   // namespace f4m_140270310

// @f4 0x140270340
namespace f4m_140270340 {
struct FlexExtSmoothTimeStepper
{
    float mData[128];
    int mCount;
    float mMaxDt;

    float Pull() const;
};

// src: PC_PDB_2019 0x140270340
float FlexExtSmoothTimeStepper::Pull() const
{
    int count = mCount < 128 ? mCount : 128;
    if (count == 0)
        return 0.0f;

    float sum = 0.0f;
    for (int i = 0; i < count; ++i)
        sum += mData[i];

    return sum / count;
}
}   // namespace f4m_140270340

// @f4 0x1402703d0
namespace f4m_1402703d0 {
struct SampleBuffer_1402703d0
{
    void FUN_1402703d0(float value);

    float samples[128];     // 0x000
    int32_t count;          // 0x200
    float maximum;          // 0x204
};

void SampleBuffer_1402703d0::FUN_1402703d0(float value)
{
    int index = count % 128;
    if (value >= maximum)
        value = maximum;
    samples[index] = value;
    ++count;
}
}   // namespace f4m_1402703d0

// @f4 0x140270410
namespace f4m_140270410 {
struct Object_140270410
{
    uint32_t FUN_140270410() const;

    uint32_t unkBits : 14; // 0x00
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t Object_140270410::FUN_140270410() const
{
    return flag;
}
}   // namespace f4m_140270410

// @f4 0x140270420
namespace f4m_140270420 {
// src: reasoned name

extern unsigned char DAT_1436de4d8[];

void* FUN_140270420()
{
    return DAT_1436de4d8;
}
}   // namespace f4m_140270420

// @f4 0x140270430
namespace f4m_140270430 {
extern char DAT_1436de4d4;

char *FUN_140270430() { return &DAT_1436de4d4; }
}   // namespace f4m_140270430

// @f4 0x140270440
namespace f4m_140270440 {
extern void* DAT_1436de4d0;

// Returns the address of the global slot DAT_1436de4d0.
void** FUN_140270440()
{
    return &DAT_1436de4d0;
}
}   // namespace f4m_140270440

// @f4 0x140270450
namespace f4m_140270450 {
class PinnedArrayAllocator;
void FUN_14026ad90(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140270450();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140270450()
{
    FUN_14026ad90(allocator);
}
}   // namespace f4m_140270450

// @f4 0x140270460
namespace f4m_140270460 {
// FUN_140270460: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140270460 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140270460 {
    uint64_t unk00;  // 00

    void FUN_140270460(Inner_140270460* a_object);
};

void Object_140270460::FUN_140270460(Inner_140270460* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140270460

// @f4 0x140270480
namespace f4m_140270480 {
void FUN_140270480(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 36);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140270480

// @f4 0x140270660
namespace f4m_140270660 {
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 4  /* sizeof(int) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 4  /* sizeof(int) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140270660

// @f4 0x1402706f0
namespace f4m_1402706f0 {
namespace NVFlex
{
    // The block allocator of the Flex simulation's arrays.  src: PC_PDB_2019 (class layout)
    class PinnedArrayAllocator
    {
    public:
        // src: PC_PDB_2019 0x14026ad40
        bool Allocate(uint32_t auiMinNewSize, uint32_t auiElemSize);
        // src: PC_PDB_2019 0x14026ad90
        bool Reallocate(uint32_t aMinNewSizeInItems, uint32_t aFrontCopyCount, uint32_t aShiftCount, uint32_t aBackCopyCount,
                        uint32_t aElemSize);

        void* pBuffer;
        uint32_t uiAllocSize;
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->pBuffer) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T;
        }
    }

    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->pBuffer) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->pBuffer);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        // Already the requested size; the game sets the flag here as well.
        result = true;
    } else if (aiNewSize > this->uiAllocSize) {
        if (this->uiAllocSize == 0) {
            result = this->Allocate(aiNewSize, sizeof(T));
        } else {
            result = this->Reallocate(aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

// src: PC_PDB_2019 0x1402706f0
template bool BSTArray<float, NVFlex::PinnedArrayAllocator>::SetSize(uint32_t);
}   // namespace f4m_1402706f0

// @f4 0x1402708c0
namespace f4m_1402708c0 {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct Quaternion_14025cae0
{
    Quaternion_14025cae0() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct PinnedArrayAllocator_14025cae0
{
    // Allocate
    bool FUN_141b10ff0(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool FUN_141b11070(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray_14025cae0 : public PinnedArrayAllocator_14025cae0
{
    unsigned int uiSize;

    // SetSize
    bool FUN_1402708c0(unsigned int aiNewSize);
};

static inline void ConstructItems(Quaternion_14025cae0* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) Quaternion_14025cae0;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray_14025cae0::FUN_1402708c0(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = FUN_141b10ff0(aiNewSize, sizeof(Quaternion_14025cae0));
                }
                else
                {
                    bResult = FUN_141b11070(aiNewSize, uiOldSize, 0, 0, sizeof(Quaternion_14025cae0));
                }
                if (bResult)
                {
                    ConstructItems((Quaternion_14025cae0*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((Quaternion_14025cae0*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1402708c0

// @f4 0x1402709b0
namespace f4m_1402709b0 {
struct NiPoint3;  // NiPoint3
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3Array::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1402709b0

// @f4 0x140270a40
namespace f4m_140270a40 {
struct NiPoint3;  // NiPoint3
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_14026ad40(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_14026ad90(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_140270a40(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3Array::FUN_140270a40(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_14026ad40(this, newSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = FUN_14026ad90(this, newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140270a40

// @f4 0x140270ad0
namespace f4m_140270ad0 {
struct NiPoint4;  // NiPoint4
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint4, BSTArrayHeapAllocator>
struct NiPoint4Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint4Array::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(NiPoint4) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(NiPoint4) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140270ad0

// @f4 0x140270cb0
namespace f4m_140270cb0 {
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();
};

struct hknpBody
{
	uint8_t unk00[0x40];
	uint32_t m_flags;
	uint8_t unk44[0x90 - 0x44];
	bool isAddedToWorld() const { return (m_flags & 3) != 0; }
};

class hknpBodyManager
{
public:
	class BodyIterator
	{
	public:
		BodyIterator(const hknpBodyManager& manager) : m_bodyManager(manager), m_bodyIndex(0) { next(); }
		void next()
		{
			const int peak = m_bodyManager.m_peakBodyIndex;
			for (m_bodyIndex++; m_bodyIndex <= peak; m_bodyIndex++)
			{
				if (m_bodyManager.m_bodies[m_bodyIndex].isAddedToWorld())
					return;
			}
			m_bodyIndex = -1;
		}
		const hknpBodyManager& m_bodyManager;
		int m_bodyIndex;
	};

	uint8_t unk00[0x10];
	hknpBody* m_bodies;
	uint8_t unk18[0x60 - 0x18];
	int m_peakBodyIndex;
};

struct ReadAccessGuard
{
	ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
	~ReadAccessGuard() { check.releaseReadAccess(); }
	hknpThreadSafetyCheck& check;
};

class hknpWorld
{
public:
	uint8_t unk00[0x10];
	hknpBodyManager m_bodyManager;
	uint8_t unk78[0x690 - 0x78];
	hknpThreadSafetyCheck m_readWriteCheck;
	hknpBodyManager::BodyIterator getBodyIterator() const;
};

// src: PC_PDB_2019 0x140270cb0
hknpBodyManager::BodyIterator hknpWorld::getBodyIterator() const
{
	ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_readWriteCheck));
	return hknpBodyManager::BodyIterator(m_bodyManager);
}
}   // namespace f4m_140270cb0
