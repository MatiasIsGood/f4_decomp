// src/f4staging/f4blk_142570000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x142571000
namespace f4m_142571000 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPlatform_BNetPlatformArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPlatform::BNetPlatform) */);
}
}   // namespace f4m_142571000

// @f4 0x142571030
namespace f4m_142571030 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPlatform_BSUserContent_DLCArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
}
}   // namespace f4m_142571030

// @f4 0x142571130
namespace f4m_142571130 {
extern "C" void FUN_140021bd0(void*);

struct Item_142571130 {
    void* ptr;
    uint64_t unk08;
};

struct Arr_142571130 {
    Item_142571130* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void FUN_142571130(Arr_142571130* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        if (arr->data) {
            Item_142571130* it = arr->data;
            if (size) {
                size_t i = size;
                do {
                    if (it->ptr) {
                        FUN_140021bd0(it->ptr);
                        it->ptr = 0;
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_142571130* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            if (it->ptr) {
                FUN_140021bd0(it->ptr);
                it->ptr = 0;
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_142571130));
    arr->base.size -= count;
}
}   // namespace f4m_142571130

// @f4 0x142571210
namespace f4m_142571210 {
void FUN_142571210(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace f4m_142571210

// @f4 0x142571270
namespace f4m_142571270 {
void FUN_142571270(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace f4m_142571270

// @f4 0x142571340
namespace f4m_142571340 {
namespace BSPlatform
{
    // The platform identifiers stored in the array.  // src: PDB 1.10.155
    enum BNetPlatform
    {
        BNetPlatform_Unknown = 0
    };
}

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// Computes the iterator past the last element.  // src: PDB 1.10.155
void FUN_142571e20(void* self, BSTArrayIterator<BSPlatform::BNetPlatform>* result);

template <class T, class Alloc>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    // Remove the element at aWhere and return the iterator for the next element.  // src: PC_PDB_2019 0x142571340
    BSTArrayIterator<T>* RemoveAt(BSTArrayIterator<T>* result, const BSTArrayIterator<T>& where)
    {
        uint32_t oldSize = size;
        T* items = (T*)data;
        ArrayIndex index = ((__int64)where.pCurrent - (__int64)items) >> 2;

        if (oldSize == 1)
        {
            if (items != nullptr)
                size = 0;
        }
        else
        {
            MoveItems(items, index, (uint32_t)index + 1, oldSize - index - 1, sizeof(T));
            --size;
        }

        if (size == 0)
            FUN_142571e20(this, result);
        else
            result->pCurrent = (T*)data + (uint32_t)index;
        return result;
    }
};

// Instantiate only the platform-id array.  // src: PC_PDB_2019 0x142571340
template struct BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>;
}   // namespace f4m_142571340

// @f4 0x1425713e0
namespace f4m_1425713e0 {
namespace BSPlatform
{
    namespace BSUserContent
    {
        enum DLC
        {
            DLC_Unknown = 0
        };
    }
}

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// Computes the iterator past the last element.  // src: PDB 1.10.155
void FUN_140b7a730(void* self, BSTArrayIterator<BSPlatform::BSUserContent::DLC>* result);

template <class T, class Alloc>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    // Remove the element at aWhere and return the iterator for the next element.  // src: PC_PDB_2019 0x142571340
    BSTArrayIterator<T>* RemoveAt(BSTArrayIterator<T>* result, const BSTArrayIterator<T>& where)
    {
        uint32_t oldSize = size;
        T* items = (T*)data;
        ArrayIndex index = ((__int64)where.pCurrent - (__int64)items) >> 2;

        if (oldSize == 1)
        {
            if (items != nullptr)
                size = 0;
        }
        else
        {
            MoveItems(items, index, (uint32_t)index + 1, oldSize - index - 1, sizeof(T));
            --size;
        }

        if (size == 0)
            FUN_140b7a730(this, result);
        else
            result->pCurrent = (T*)data + (uint32_t)index;
        return result;
    }
};

// Instantiate only the platform-id array.  // src: PC_PDB_2019 0x142571340
template struct BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace f4m_1425713e0

// @f4 0x142571480
namespace f4m_142571480 {
// src: PC_PDB_2019 0x142571480
// bool BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

class BSStringT
{
	unsigned char m_storage[16];
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool FUN_142571480(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return FUN_141b10f40(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSStringT, BSTArrayHeapAllocator>::FUN_142571480(unsigned int);
}   // namespace f4m_142571480

// @f4 0x1425714d0
namespace f4m_1425714d0 {
// src: PC_PDB_2019 0x1425714d0
// bool BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

namespace BSPlatform
{
	class BNetImage
	{
		unsigned char m_storage[24];
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool FUN_1425714d0(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return FUN_141b10f40(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::FUN_1425714d0(unsigned int);
}   // namespace f4m_1425714d0

// @f4 0x142571520
namespace f4m_142571520 {
// src: PC_PDB_2019 0x142571520 (BSPlatform/BSUserContent.cpp)
// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::SetAllocSize(unsigned int)


namespace BSPlatform
{
	namespace BSUserContent
	{
		class ReleaseNote
		{
			unsigned char m_storage[88];
		};
	}
}

// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header.
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool FUN_142571520(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			// the BSTArrayBase subobject follows the allocator base
			return FUN_141b10f40(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(BSTArrayHeapAllocator)),
								 functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::FUN_142571520(unsigned int);
}   // namespace f4m_142571520

// @f4 0x142571570
namespace f4m_142571570 {
extern "C" void* DAT_142c4a948;
extern "C" bool FUN_141b10f40(void* self, const void* functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct Functor
{
    void* vtable;
    void* owner;
};

struct Array
{
    void* vtable;
    uint32_t capacity;
    uint32_t size;
};

bool FUN_142571570(Array* self, uint32_t newSize)
{
    try {
        Functor functor;
        functor.vtable = &DAT_142c4a948;
        functor.owner = self;
        return FUN_141b10f40((char*)self + 0x10, &functor, self->capacity, newSize, 4);
    } catch (...) {
        throw;
    }
}
}   // namespace f4m_142571570

// @f4 0x1425715c0
namespace f4m_1425715c0 {
// src: PC_PDB_2019 0x1425715c0
// bool BSTArray<BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

namespace BSPlatform
{
	namespace BSUserContent
	{
		class DLC
		{
			unsigned char m_storage[4];
		};
}
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool FUN_1425715c0(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return FUN_141b10f40(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::FUN_1425715c0(unsigned int);
}   // namespace f4m_1425715c0

// @f4 0x142571610
namespace f4m_142571610 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_140b5d240(void* arr, uint32_t idx, uint32_t count);

struct BSStr_142571610 {
    BSStr_142571610() : data(0), len(0), maxLen(0) {}
    ~BSStr_142571610() {
        if (data) {
            FUN_140021bd0(data);
            data = 0;
        }
    }
    char* data;
    uint16_t len;
    uint16_t maxLen;
};

struct Arr_142571610 : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        BSStr_142571610* p = static_cast<BSStr_142571610*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) BSStr_142571610();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571610
bool Arr_142571610::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            uint32_t count = size;
            BSStr_142571610* p = static_cast<BSStr_142571610*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                p->~BSStr_142571610();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(BSStr_142571610));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(BSStr_142571610));
        }
        if (ok) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140b5d240(this, newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_142571610

// @f4 0x142571740
namespace f4m_142571740 {
namespace BSPlatform
{
    class BNetImage
    {
    public:
        ~BNetImage() { if (pixels) { delete[] pixels; pixels = 0; } }

        unsigned char* pixels;
        char pad08[0x10];
    };
}

bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                p->~T();
                ++p;
            } while (--i);
        }
    }
};

// src: PC_PDB_2019 0x142571740
template <>
bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(BSPlatform::BNetImage));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BNetImage));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_142571740

// @f4 0x142571830
namespace f4m_142571830 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_142570730(void* arr, uint32_t idx, uint32_t count);
extern "C" void FUN_140b797c0(void* arr, uint32_t idx, uint32_t count);

struct BSStr_142571830 {
    char* data;
    uint16_t len;
    uint16_t maxLen;
    uint32_t unk0c;
};

struct ReleaseNote_142571830 {
    BSStr_142571830 s[5];
    uint64_t unk50;
};

struct Arr_142571830 : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571830
bool Arr_142571830::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            uint32_t count = size;
            ReleaseNote_142571830* p = static_cast<ReleaseNote_142571830*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                if (p->s[4].data) { FUN_140021bd0(p->s[4].data); p->s[4].data = 0; }
                if (p->s[3].data) { FUN_140021bd0(p->s[3].data); p->s[3].data = 0; }
                if (p->s[2].data) { FUN_140021bd0(p->s[2].data); p->s[2].data = 0; }
                if (p->s[1].data) { FUN_140021bd0(p->s[1].data); p->s[1].data = 0; }
                if (p->s[0].data) { FUN_140021bd0(p->s[0].data); p->s[0].data = 0; }
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(ReleaseNote_142571830));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(ReleaseNote_142571830));
        }
        if (ok) {
            FUN_142570730(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140b797c0(this, newSize, size - newSize);
    } else {
        FUN_142570730(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_142571830

// @f4 0x142571960
namespace f4m_142571960 {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPlatform_BNetPlatformArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 4  /* sizeof(BSPlatform::BNetPlatform) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 4  /* sizeof(BSPlatform::BNetPlatform) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_142571960

// @f4 0x1425719f0
namespace f4m_1425719f0 {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPlatform_BSUserContent_DLCArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1425719f0

// @f4 0x142571b10
namespace f4m_142571b10 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_142571b10 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_142571b10(Source_142571b10* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_142571b10

// @f4 0x142571b30
namespace f4m_142571b30 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571b30(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571b30

// @f4 0x142571b40
namespace f4m_142571b40 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571b40(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571b40

// @f4 0x142571b50
namespace f4m_142571b50 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571b50(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571b50

// @f4 0x142571b60
namespace f4m_142571b60 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571b60(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571b60

// @f4 0x142571b70
namespace f4m_142571b70 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571b70(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571b70

// @f4 0x142571b80
namespace f4m_142571b80 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571b80(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571b80

// @f4 0x142571b90
namespace f4m_142571b90 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571b90(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571b90

// @f4 0x142571ba0
namespace f4m_142571ba0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142571ba0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142571ba0

// @f4 0x142571bb0
namespace f4m_142571bb0 {
__int64 FUN_142571bb0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142571bb0

// @f4 0x142571bc0
namespace f4m_142571bc0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571bc0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571bc0

// @f4 0x142571bd0
namespace f4m_142571bd0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571bd0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571bd0

// @f4 0x142571be0
namespace f4m_142571be0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571be0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571be0

// @f4 0x142571bf0
namespace f4m_142571bf0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571bf0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571bf0

// @f4 0x142571c00
namespace f4m_142571c00 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571c00(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571c00

// @f4 0x142571c10
namespace f4m_142571c10 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571c10(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571c10

// @f4 0x142571c20
namespace f4m_142571c20 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



unsigned __int64 FUN_142571c20(Object* apThis)
{

	return (apThis->u8 * 0x710) + apThis->u0;
}
}   // namespace f4m_142571c20

// @f4 0x142571c30
namespace f4m_142571c30 {
int64_t * FUN_142571c30(int64_t *argument1)



{

  if (*argument1 != argument1[1]) {

    return (int64_t *)(argument1[3] * 0x30 + *argument1);

  }

  return argument1 + argument1[3] * 6 + 4;

}
}   // namespace f4m_142571c30

// @f4 0x142571c60
namespace f4m_142571c60 {
int64_t * FUN_142571c60(int64_t *argument1)



{

  if (*argument1 != argument1[1]) {

    return (int64_t *)(argument1[3] * 0x60 + *argument1);

  }

  return argument1 + argument1[3] * 0xc + 4;

}
}   // namespace f4m_142571c60

// @f4 0x142571c90
namespace f4m_142571c90 {
int64_t * FUN_142571c90(int64_t *argument1)



{

  if (*argument1 != argument1[1]) {

    return (int64_t *)(argument1[3] * 0xa0 + *argument1);

  }

  return argument1 + argument1[3] * 0x14 + 4;

}
}   // namespace f4m_142571c90

// @f4 0x142571cc0
namespace f4m_142571cc0 {
uint64_t FUN_142571cc0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x4f0) + value2);
    }
    return (((value1 * 0x4f0) + 0x20) + arg1);
}
}   // namespace f4m_142571cc0

// @f4 0x142571ce0
namespace f4m_142571ce0 {
uint64_t FUN_142571ce0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x330) + value2);
    }
    return (((value1 * 0x330) + 0x20) + arg1);
}
}   // namespace f4m_142571ce0

// @f4 0x142571d00
namespace f4m_142571d00 {
struct Buffer_142571d00 {
    int* begin;
    int* end;
    void* unused10;
    int64_t index;
    int local[1];
};

// Returns the address of the current element (+0x18): in the heap block while one is in use, otherwise in the inline
// storage at +0x20.
int* FUN_142571d00(Buffer_142571d00* buffer)
{
    if (buffer->begin != buffer->end) {
        return &buffer->begin[buffer->index];
    }
    return &buffer->local[buffer->index];
}
}   // namespace f4m_142571d00

// @f4 0x142571d20
namespace f4m_142571d20 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571d20(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571d20

// @f4 0x142571d30
namespace f4m_142571d30 {
__int64 FUN_142571d30(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142571d30

// @f4 0x142571d40
namespace f4m_142571d40 {
__int64 FUN_142571d40(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142571d40

// @f4 0x142571d50
namespace f4m_142571d50 {
struct Object_142571d50
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142571d50(const Object_142571d50* object)
{
    return object->value;
}
}   // namespace f4m_142571d50

// @f4 0x142571d60
namespace f4m_142571d60 {
__int64 FUN_142571d60(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142571d60

// @f4 0x142571d70
namespace f4m_142571d70 {
__int64 FUN_142571d70(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142571d70

// @f4 0x142571d80
namespace f4m_142571d80 {
__int64 FUN_142571d80(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142571d80

// @f4 0x142571d90
namespace f4m_142571d90 {
struct Object_142571d90
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142571d90(const Object_142571d90* object)
{
    return object->value;
}
}   // namespace f4m_142571d90

// @f4 0x142571da0
namespace f4m_142571da0 {
struct Object_142571da0
{
    bool FUN_142571da0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_142571da0::FUN_142571da0() const
{
    return first == last;
}
}   // namespace f4m_142571da0

// @f4 0x142571db0
namespace f4m_142571db0 {
struct Object_142571db0
{
    bool FUN_142571db0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_142571db0::FUN_142571db0() const
{
    return first == last;
}
}   // namespace f4m_142571db0

// @f4 0x142571dc0
namespace f4m_142571dc0 {
struct Object_142571dc0
{
    bool FUN_142571dc0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_142571dc0::FUN_142571dc0() const
{
    return first == last;
}
}   // namespace f4m_142571dc0

// @f4 0x142571dd0
namespace f4m_142571dd0 {
struct Object_142571dd0
{
    bool FUN_142571dd0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_142571dd0::FUN_142571dd0() const
{
    return first == last;
}
}   // namespace f4m_142571dd0

// @f4 0x142571de0
namespace f4m_142571de0 {
struct Object_142571de0
{
    bool FUN_142571de0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_142571de0::FUN_142571de0() const
{
    return first == last;
}
}   // namespace f4m_142571de0

// @f4 0x142571df0
namespace f4m_142571df0 {
struct Object_142571df0
{
    bool FUN_142571df0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_142571df0::FUN_142571df0() const
{
    return first == last;
}
}   // namespace f4m_142571df0

// @f4 0x142571e00
namespace f4m_142571e00 {
struct Object_142571e00
{
    bool FUN_142571e00() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_142571e00::FUN_142571e00() const
{
    return first == last;
}
}   // namespace f4m_142571e00

// @f4 0x142571e10
namespace f4m_142571e10 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



unsigned __int64 FUN_142571e10(Object* apThis)
{

	return (apThis->u8 * 0x710) + apThis->u0;
}
}   // namespace f4m_142571e10

// @f4 0x142571e20
namespace f4m_142571e20 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* FUN_142571e20(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_142571e20

// @f4 0x142571e50
namespace f4m_142571e50 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_142571e50(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_142571e50

// @f4 0x142571e60
namespace f4m_142571e60 {
struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *FUN_142571e60(const Object *object)
{
    return object->value;
}
}   // namespace f4m_142571e60

// @f4 0x142571e70
namespace f4m_142571e70 {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* FUN_142571e70(PayloadHolder* self)
{
    return self->payload;
}
}   // namespace f4m_142571e70

// @f4 0x142571e80
namespace f4m_142571e80 {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* FUN_142571e80(PayloadHolderB* self)
{
    return self->payload;
}
}   // namespace f4m_142571e80

// @f4 0x142571e90
namespace f4m_142571e90 {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderC {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* FUN_142571e90(PayloadHolderC* self)
{
    return self->payload;
}
}   // namespace f4m_142571e90

// @f4 0x142571ea0
namespace f4m_142571ea0 {
struct PointerView142571ea0
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *FUN_142571ea0(const PointerView142571ea0 *object)
{
    return object->value;
}
}   // namespace f4m_142571ea0

// @f4 0x142571eb0
namespace f4m_142571eb0 {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderD {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* FUN_142571eb0(PayloadHolderD* self)
{
    return self->payload;
}
}   // namespace f4m_142571eb0

// @f4 0x142571ec0
namespace f4m_142571ec0 {
namespace BSPlatform {
class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    static void InitSDM();
};
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern unsigned char DAT_146595360[];

// src: PC_PDB_2019 0x142571ec0
void BSPlatform::BSBethesdaPlatform::InitSDM() {
    if (!DAT_145a679f0) {
        void* storage = DAT_146595360;
        DAT_145a679f0 = new (storage) BSBethesdaPlatform();
    }
}
}   // namespace f4m_142571ec0

// @f4 0x142571f00
namespace f4m_142571f00 {
extern "C" void FUN_142572740(void* self);
extern "C" void* DAT_145a679f0;

extern "C" void FUN_142571f00()
{
    FUN_142572740(DAT_145a679f0);
    void* obj = DAT_145a679f0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*DestroyFunc)(void*, uint32_t);
        DestroyFunc destroy = reinterpret_cast<DestroyFunc>(vtable[0]);
        destroy(obj, 0);
        DAT_145a679f0 = nullptr;
    }
}
}   // namespace f4m_142571f00
