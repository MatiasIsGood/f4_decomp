// src/f4staging/f4blk_1400b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1400b6000
namespace f4m_1400b6000 {
void FUN_1400b6000(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 4] = value;
}
}   // namespace f4m_1400b6000

// @f4 0x1400b6010
namespace f4m_1400b6010 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1400b6010(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1400b6010

// @f4 0x1400b6020
namespace f4m_1400b6020 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1400b6020 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1400b6020(PointerArray_1400b6020* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1400b6020

// @f4 0x1400b60b0
namespace f4m_1400b60b0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1400b60b0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1400b60b0(PointerArray_1400b60b0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1400b60b0

// @f4 0x1400b6140
namespace f4m_1400b6140 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// BSTArray of 8-byte elements.
struct PointerSizedArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool FUN_1400b6140(uint32_t newSize);
};

// Sets the element count, growing the block first when needed; returns false when the allocation fails.
bool PointerSizedArray::FUN_1400b6140(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (newSize == size)
    {
        ok = true;  // already the right size
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            ok = FUN_141b10ff0(this, newSize, 8);
        else
            ok = FUN_141b11070(this, newSize, size, 0, 0, 8);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_1400b6140

// @f4 0x1400b61d0
namespace f4m_1400b61d0 {
struct FACTION_RANK
{
    FACTION_RANK() throw() : pFaction(0), cRank(0) {}

    void* pFaction;
    int8_t cRank;
};

bool FUN_141b10ff0(void* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }
};

// src: PC_PDB_2019 0x1400b61d0
template <>
bool BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(FACTION_RANK));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(FACTION_RANK));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_1400b61d0

// @f4 0x1400b62c0
namespace f4m_1400b62c0 {
struct ArrayEntry
{
    uint32_t key;
    uint32_t metadata;

    ArrayEntry() : key(0) {}
};

struct EntryArray
{
    ArrayEntry* data;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

bool FUN_141b10ff0(EntryArray* array, uint32_t capacity, uint32_t elementSize);
bool FUN_141b11070(EntryArray* array, uint32_t capacity, uint32_t count,
                   uint32_t firstIndex, uint32_t flags, uint32_t elementSize);

inline void InitializeEntries(ArrayEntry* entry, uint32_t count)
{
    if (count)
    {
        size_t remaining = count;
        do
        {
            new (entry) ArrayEntry;
            ++entry;
        } while (--remaining);
    }
}

bool FUN_1400b62c0(EntryArray* array, uint32_t count)
{
    bool resized = true;
    if (!count)
    {
        if (array->data)
            array->count = 0;
    }
    else if (count == array->count)
        resized = true;
    else
    {
        if (count > array->capacity)
        {
            if (!array->capacity)
                resized = FUN_141b10ff0(array, count, sizeof(ArrayEntry));
            else
                resized = FUN_141b11070(array, count, array->count, 0, 0, sizeof(ArrayEntry));
            if (resized)
                InitializeEntries(array->data + array->count, count - array->count);
        }
        else if (count >= array->count)
        {
            InitializeEntries(array->data + array->count, count - array->count);
        }
    }
    if (resized)
        array->count = count;
    return resized;
}
}   // namespace f4m_1400b62c0

// @f4 0x1400b63b0
namespace f4m_1400b63b0 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool ExtraGuardedRefData_GuardInfoArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1400b63b0

// @f4 0x1400b6440
namespace f4m_1400b6440 {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArrayHeapAllocator<16>  // src: PDB 1.10.155
struct SmallArrayAllocator
{
    union
    {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[24];
    } ExtendedBuffer;
};

// SubgraphHandle  // src: PDB 1.10.155
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
struct SubgraphHandleArray : SmallArrayAllocator, BSTArrayBase
{
    // BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>::SetSize  // src: PDB 1.10.155
    bool FUN_1400b6440(unsigned int aiNewSize);
};

// BSTSmallArrayHeapAllocatorCore::Allocate  // src: PDB 1.10.155
bool FUN_141b119a0(SmallArrayCore* core, unsigned int count, unsigned int itemSize, unsigned int alignment);

// BSTSmallArrayHeapAllocatorCore::Reallocate  // src: PDB 1.10.155
bool FUN_141b11a60(SmallArrayCore* core, unsigned int minCount, unsigned int frontCount,
                   unsigned int shiftCount, unsigned int backCount, unsigned int itemSize,
                   unsigned int alignment);

// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems  // src: PDB 1.10.155
void FUN_1400b2560(SmallArrayCore* array, unsigned int startIndex, unsigned int count);

bool SubgraphHandleArray::FUN_1400b6440(unsigned int aiNewSize)
{
    bool result = true;
    unsigned int iSize;

    if (aiNewSize == 0)
    {
        unsigned __int64 pBuffer;
        if (ExtendedBuffer.Core.uiUsingInternalBuffer != 0)
            pBuffer = reinterpret_cast<unsigned __int64>(&ExtendedBuffer.Core.Buffer);
        else
            pBuffer = reinterpret_cast<unsigned __int64>(ExtendedBuffer.Core.Buffer.pExternal);
        if (pBuffer != 0)
            size = 0;
        goto applyNewSize;
    }

    iSize = size;
    if (aiNewSize == iSize)
    {
        result = true;
        goto applyNewSize;
    }

    unsigned int uiAllocSize = ExtendedBuffer.Core.uiAllocSize;
    if (aiNewSize > uiAllocSize)
    {
        bool allocated;
        if (uiAllocSize == 0)
            allocated = FUN_141b119a0(&ExtendedBuffer.Core, aiNewSize, 8u, 0x10u);
        else
            allocated = FUN_141b11a60(&ExtendedBuffer.Core, aiNewSize, iSize, 0, 0, 8u, 0x10u);
        result = allocated;
        if (!allocated)
            goto done;
        iSize = size;
        FUN_1400b2560(&ExtendedBuffer.Core, iSize, aiNewSize - iSize);
    }
    else
    {
        if (aiNewSize < iSize)
            goto applyNewSize;
        FUN_1400b2560(&ExtendedBuffer.Core, iSize, aiNewSize - iSize);
    }

applyNewSize:
    size = aiNewSize;
done:
    return result;
}
}   // namespace f4m_1400b6440

// @f4 0x1400b6500
namespace f4m_1400b6500 {
struct FloatArray_FUN_1400b6500 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

bool FUN_141b10ff0(FloatArray_FUN_1400b6500* array, uint32_t newSize, uint32_t itemSize);
bool FUN_141b11070(FloatArray_FUN_1400b6500* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize);

static inline void FillLowest(float* e, uint32_t n)
{
    if (n) {
        size_t cnt = n;
        do {
            if (e)
                *e = -3.402823466e+38f;
            ++e;
            --cnt;
        } while (cnt);
    }
}

bool FUN_1400b6500(FloatArray_FUN_1400b6500* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (array->allocator.data) {
            array->count.size = 0;
        }
    } else {
        uint32_t size = array->count.size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->allocator.capacity;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = FUN_141b10ff0(array, newSize, 4);
                else
                    ok = FUN_141b11070(array, newSize, size, 0, 0, 4);
                if (ok)
                    FillLowest(static_cast<float*>(array->allocator.data) + array->count.size, newSize - array->count.size);
            } else if (newSize >= size) {
                FillLowest(static_cast<float*>(array->allocator.data) + size, newSize - size);
            }
        }
    }
    if (ok)
        array->count.size = newSize;
    return ok;
}
}   // namespace f4m_1400b6500

// @f4 0x1400b6610
namespace f4m_1400b6610 {
struct RefCountedObject
{
    virtual void vf0(int);
    long refCount;
};

struct BGSObjectInstance
{
    void* m0;
    RefCountedObject* m8;
};

extern "C" void FUN_1400b25f0(void*, uint32_t, uint32_t);
extern "C" void FUN_1400b2bd0(void*, uint32_t, uint32_t);
extern "C" bool FUN_141b10ff0(void*, uint32_t, uint32_t);
extern "C" bool FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class BSTArray_BGSObjectInstance : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool FUN_1400b6610(uint32_t aiNewSize);
};

bool BSTArray_BGSObjectInstance::FUN_1400b6610(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                BGSObjectInstance* entry = (BGSObjectInstance*)data;
                uint64_t count = size;
                do
                {
                    RefCountedObject* obj = entry->m8;
                    if (obj != nullptr)
                    {
                        if (_InterlockedDecrement(&obj->refCount) == 0)
                        {
                            obj->vf0(1);
                        }
                    }
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = FUN_141b10ff0(this, aiNewSize, 0x10);
            }
            else
            {
                result = FUN_141b11070(this, aiNewSize, oldSize, 0, 0, 0x10);
            }
            if (result)
            {
                FUN_1400b25f0(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            FUN_1400b2bd0(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            FUN_1400b25f0(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace f4m_1400b6610

// @f4 0x1400b6800
namespace f4m_1400b6800 {
// Does nothing (an empty override or callback).
void FUN_1400b6800()
{
}
}   // namespace f4m_1400b6800

// @f4 0x1400b6810
namespace f4m_1400b6810 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1400b6810 {
    uint8_t unknown0[84];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_1400b6810(Owner_1400b6810* self, int value) { self->value = value; }
}   // namespace f4m_1400b6810

// @f4 0x1400b6820
namespace f4m_1400b6820 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1400b6820(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1400b6820

// @f4 0x1400b6830
namespace f4m_1400b6830 {
// FUN_1400b6830: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct Self1400b6830 {
    void* f00; void* f08; void* f10;
    int value;
};
void FUN_1400b6830(Self1400b6830* self, int* src) { self->value = *src; }
}   // namespace f4m_1400b6830

// @f4 0x1400b68f0
namespace f4m_1400b68f0 {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*DAT_142c18040)(void*, uint64_t, const void*, uint64_t);

void FUN_1400b68f0(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    DAT_142c18040(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    DAT_142c18040(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace f4m_1400b68f0

// @f4 0x1400b69c0
namespace f4m_1400b69c0 {
// Does nothing (an empty override or callback).
void FUN_1400b69c0()
{
}
}   // namespace f4m_1400b69c0

// @f4 0x1400b69d0
namespace f4m_1400b69d0 {
void FUN_140c63700(void*, int, unsigned char);

void FUN_1400b69d0(void* apArg1)
{
    FUN_140c63700(apArg1, 0, 1);
}
}   // namespace f4m_1400b69d0

// @f4 0x1400b69e0
namespace f4m_1400b69e0 {
struct Object1400b69e0;
void FUN_140c66bd0(Object1400b69e0* object);

// Runs the update on the object and always reports success.
bool FUN_1400b69e0(Object1400b69e0* object)
{
    FUN_140c66bd0(object);
    return true;
}
}   // namespace f4m_1400b69e0

// @f4 0x1400b69f0
namespace f4m_1400b69f0 {
extern "C" void FUN_140c66c10(void* self);
// src: PC_PDB_2019 0x1400b69f0
void FUN_1400b69f0(void* self) { FUN_140c66c10(self); }
}   // namespace f4m_1400b69f0

// @f4 0x1400b6a00
namespace f4m_1400b6a00 {
struct Swap18 { void* p; uint32_t a; uint32_t pad; uint32_t b; };
template <class T> inline void Swap2(T& x, T& y) { T t = x; x = y; y = t; }
void SwapEntryFields_1400b6a00(Swap18* x, Swap18* y) { Swap2(y->b, x->b); Swap2(y->a, x->a); Swap2(y->p, x->p); }
}   // namespace f4m_1400b6a00

// @f4 0x1400b6a30
namespace f4m_1400b6a30 {
void FUN_141b109b0( void* lock ) throw();
void FUN_141b10c00( void* lock ) throw();
void* FUN_140080530( void* extraList, uint8_t type ) throw();

struct PresenceBitfield  // src: reasoned
{
	uint8_t bits[0x1b];

	bool HasType( uint32_t type ) const
	{
		uint32_t byteIndex = type >> 3;
		if ( byteIndex >= 0x1b )
		{
			return false;
		}
		return ( bits[byteIndex] & ( 1 << ( type & 7 ) ) ) != 0;
	}
};

struct BaseExtraList  // src: reasoned
{
	void* head;
	void* tail;
	PresenceBitfield* presence;

	bool HasType( uint8_t type ) const
	{
		return presence && presence->HasType( type );
	}
};

struct ScopedReadLock  // src: reasoned
{
	void* lock;
	ScopedReadLock( void* l ) : lock( l ) { FUN_141b109b0( lock ); }
	~ScopedReadLock()
	{
		if ( lock )
		{
			FUN_141b10c00( lock );
		}
	}
};

struct ExtraDataHolder  // src: reasoned
{
	void* vftable;
	BaseExtraList extraData;
	uint64_t lockStorage;

	void* FUN_1400b6a30( uint8_t type );  // src: reasoned
};

void* ExtraDataHolder::FUN_1400b6a30( uint8_t type )
{
	ScopedReadLock guard( &lockStorage );
	if ( extraData.HasType( type ) )
	{
		return FUN_140080530( &extraData, type );
	}
	return nullptr;
}
}   // namespace f4m_1400b6a30

// @f4 0x1400b6ca0
namespace f4m_1400b6ca0 {
struct IteratorOwner;

struct EntryBlock
{
    void* entries[32];
    void* continuation;
};

struct EntryIterator
{
    void* entry;
    IteratorOwner* owner;

    explicit EntryIterator(void* position) : entry(position), owner(0) {}
    EntryIterator(void* position, IteratorOwner* source)
        : entry(source ? position : 0), owner(source) {}
};

struct IteratorOwner
{
    void* virtualFunctions;
    IteratorOwner* nextOwner;
    void* allocationContext;
    EntryBlock* block;
    void* blockCursor;
    void* current;
    void* limit;

    EntryIterator FUN_1400b6ca0();
};

inline void* ResolvePosition(EntryBlock* block, void* position)
{
    if (block && position >= &block->continuation)
    {
        void* continuation = block->continuation;
        if (continuation)
        {
            position = continuation;
        }
    }
    return position;
}

EntryIterator IteratorOwner::FUN_1400b6ca0()
{
    void* end = limit;
    void* position = current;
    return end == position
        ? EntryIterator(ResolvePosition(block, position))
        : EntryIterator(end, nextOwner);
}
}   // namespace f4m_1400b6ca0

// @f4 0x1400b6fb0
namespace f4m_1400b6fb0 {
void* ourMemcpy(void* dst, const void* src, size_t n)
{
    memcpy(dst, src, n);
    return dst;
}
}   // namespace f4m_1400b6fb0
