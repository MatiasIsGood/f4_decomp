// src/f4staging/f4blk_1401a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x1401a2130
namespace f4m_1401a2130 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401a2130 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1401a2130(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401a2130::FUN_1401a2130(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401a2130

// @f4 0x1401a2170
namespace f4m_1401a2170 {
class ScrapArray_1401a2170 : public BSScrapArrayAllocator
{
public:
    void FUN_1401a2170(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 16-byte items.
void ScrapArray_1401a2170::FUN_1401a2170(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(&base, functor, count, 0x10);
}
}   // namespace f4m_1401a2170

// @f4 0x1401a21b0
namespace f4m_1401a21b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1401a21b0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1401a21b0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_1401a21b0

// @f4 0x1401a21f0
namespace f4m_1401a21f0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1401a21f0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1401a21f0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_1401a21f0

// @f4 0x1401a2230
namespace f4m_1401a2230 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1401a2230(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1401a2230(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 56);
}
}   // namespace f4m_1401a2230

// @f4 0x1401a2270
namespace f4m_1401a2270 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize30(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x30);
}
}   // namespace f4m_1401a2270

// @f4 0x1401a22a0
namespace f4m_1401a22a0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize38(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x38);
}
}   // namespace f4m_1401a22a0

// @f4 0x1401a23f0
namespace f4m_1401a23f0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct InnerItem_1401a23f0 {
    uint8_t bytes[0x20];
};

void FUN_1407ff8b0(InnerItem_1401a23f0*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_1401a1e60(void* self, uint32_t index, uint32_t count) throw();

struct Entry_1401a23f0 {
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase items;                // 0x18
    uint8_t pad1c[0xc];
    BSFixedString name;                // 0x28
    uint8_t pad30[8];

    void Destroy() {
        name.~BSFixedString();
        InnerItem_1401a23f0* inner = (InnerItem_1401a23f0*)allocator.data;
        if (inner) {
            uint32_t n = items.size;
            if (n != 0) {
                uint64_t i = n;
                do {
                    FUN_1407ff8b0(inner);
                    ++inner;
                    --i;
                } while (i != 0);
            }
            allocator.Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
    }
};

struct EntryArray_1401a23f0 {
    void* unknown00;
    Entry_1401a23f0* data;             // 0x08
    uint32_t capacity;                 // 0x10
    uint32_t pad14;
    BSTArrayBase base;                 // 0x18

    void FUN_1401a23f0(uint32_t index, uint32_t count);
};

void EntryArray_1401a23f0::FUN_1401a23f0(uint32_t index, uint32_t count)
{
    if (count == base.size) {
        Entry_1401a23f0* entry = data;
        if (entry) {
            uint32_t n = base.size;
            if (n != 0) {
                uint64_t i = n;
                do {
                    entry->Destroy();
                    ++entry;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
    } else {
        FUN_1401a1e60(this, index, count);
        base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Entry_1401a23f0));
        base.size -= count;
    }
}
}   // namespace f4m_1401a23f0

// @f4 0x1401a24e0
namespace f4m_1401a24e0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

class BGSKeyword;
extern void FUN_141b10fc0(BSTArrayBase*);

struct SubgraphIdentifier {
    size_t identifier;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTArray<const BGSKeyword*, BSScrapArrayAllocator> ScrapKeywords;
struct CollectQualifyingSubgraphsHelperData {
    ScrapKeywords keywords;
    SubgraphIdentifier subgraph;
    unsigned index;

};

template<>
// src: PC_PDB_2019 0x1401a24e0
void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    CollectQualifyingSubgraphsHelperData* first = static_cast<CollectQualifyingSubgraphsHelperData*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i, ++first)
        first->~CollectQualifyingSubgraphsHelperData();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(CollectQualifyingSubgraphsHelperData));
    size -= aiHowMany;
}
}   // namespace f4m_1401a24e0

// @f4 0x1401a25a0
namespace f4m_1401a25a0 {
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
    void FUN_1401a25a0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1401a25a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1401a25a0

// @f4 0x1401a25e0
namespace f4m_1401a25e0 {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSBehaviorRootDataArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace f4m_1401a25e0

// @f4 0x1401a2620
namespace f4m_1401a2620 {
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
    void FUN_1401a2620(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1401a2620(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_1401a2620

// @f4 0x1401a2660
namespace f4m_1401a2660 {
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
    void FUN_1401a2660(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1401a2660(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_1401a2660

// @f4 0x1401a26a0
namespace f4m_1401a26a0 {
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
    void FUN_1401a26a0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1401a26a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1401a26a0

// @f4 0x1401a26e0
namespace f4m_1401a26e0 {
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
    void FUN_1401a26e0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1401a26e0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 56);
}
}   // namespace f4m_1401a26e0

// @f4 0x1401a2720
namespace f4m_1401a2720 {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool TESIdleFormPtrArrayScrap::SetSize(uint32_t newSize)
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
            result = FUN_141b112d0(this, newSize, sizeof(TESIdleForm*));
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, sizeof(TESIdleForm*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1401a2720

// @f4 0x1401a27b0
namespace f4m_1401a27b0 {
class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    void SetCol(unsigned index, float x, float y, float z) {
        m_pEntry[index].Set(x, y, z, 0.0f);
    }
};
class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void ToRotation(NiMatrix3& rot) const;
};

// src: PC_PDB_2019 0x1401a27b0
void NiQuaternion::ToRotation(NiMatrix3& rot) const
{
    float tx = 2.0f * m_fX;
    float ty = 2.0f * m_fY;
    float tz = 2.0f * m_fZ;
    float twx = tx * m_fW;
    float twy = ty * m_fW;
    float twz = tz * m_fW;
    float txx = tx * m_fX;
    float txy = ty * m_fX;
    float txz = tz * m_fX;
    float tyy = ty * m_fY;
    float tyz = tz * m_fY;
    float tzz = tz * m_fZ;

    rot.SetCol(0, 1.0f-(tyy+tzz), txy+twz, txz-twy);
    rot.SetCol(1, txy-twz, 1.0f-(txx+tzz), tyz+twx);
    rot.SetCol(2, txz+twy, tyz-twx, 1.0f-(txx+tyy));
}
}   // namespace f4m_1401a27b0

// @f4 0x1401a2b70
namespace f4m_1401a2b70 {
struct Source {
    uint8_t pad0[0x30];
    uint16_t m30;
    uint16_t m32;
};

extern uint8_t DAT_1436d8db8[];

void FUN_1401a2b70(Source* src, uint8_t* indices, int index, __m128* __restrict out)
{
    uint16_t* arr = (uint16_t*)((char*)src + 0x30);
    __m128* table = (__m128*)((uintptr_t)arr + arr[1]);
    _mm_store_ps((float*)&out[0], table[indices[0]]);
    _mm_store_ps((float*)&out[1], table[DAT_1436d8db8[index + 1] & indices[1]]);
    _mm_store_ps((float*)&out[2], table[DAT_1436d8db8[index] & indices[2]]);
}
}   // namespace f4m_1401a2b70

// @f4 0x1401a2c90
namespace f4m_1401a2c90 {
int64_t * FUN_1401a2c90(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = *(int64_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x18) * 8;
  return argument2;
}
}   // namespace f4m_1401a2c90

// @f4 0x1401a2cc0
namespace f4m_1401a2cc0 {
int64_t * FUN_1401a2cc0(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x20 + *(int64_t *)(argument1 + 8);
  return argument2;
}
}   // namespace f4m_1401a2cc0

// @f4 0x1401a2cf0
namespace f4m_1401a2cf0 {
int64_t * FUN_1401a2cf0(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x20 + *(int64_t *)(argument1 + 8);
  return argument2;
}
}   // namespace f4m_1401a2cf0

// @f4 0x1401a2d20
namespace f4m_1401a2d20 {
namespace InteractionUtils {
struct MarkerData {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
};
}

struct MarkerIterator_1401a2d20 {
    InteractionUtils::MarkerData* ptr;
};

// src: PC_PDB_2019 0x1401a2d20 (BSTArray end; name unverified)
class MarkerArray_1401a2d20 {
public:
    MarkerIterator_1401a2d20 FUN_1401a2d20();
private:
    void* allocator; void* data; void* unk10; uint32_t count;
};

MarkerIterator_1401a2d20 MarkerArray_1401a2d20::FUN_1401a2d20()
{
    MarkerIterator_1401a2d20 result;
    if (count == 0) {
        result.ptr = nullptr;
    } else {
        result.ptr = (InteractionUtils::MarkerData*)((char*)data + count * sizeof(InteractionUtils::MarkerData));
    }
    return result;
}
}   // namespace f4m_1401a2d20

// @f4 0x1401a2d50
namespace f4m_1401a2d50 {
int64_t * FUN_1401a2d50(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = *(int64_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x28;
  return argument2;
}
}   // namespace f4m_1401a2d50

// @f4 0x1401a2d80
namespace f4m_1401a2d80 {
class hknpConvexShape
{
public:
    virtual int getNumberOfFaces() const;
};

// src: PC_PDB_2019 0x1401a2d80
int hknpConvexShape::getNumberOfFaces() const
{
    return 0;
}
}   // namespace f4m_1401a2d80
