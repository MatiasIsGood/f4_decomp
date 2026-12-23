// src/f4staging/f4blk_140690000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdexcept>
#include <vector>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x140694050
namespace f4m_140694050 {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType(); bool FUN_140694050(const TypeInfo* type); };
bool Object::FUN_140694050(const TypeInfo* type) { return GetType()==type; }
}   // namespace f4m_140694050

// @f4 0x140694070
namespace f4m_140694070 {
struct TypeInfo;
struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* getType() const; };
// Compares the exact runtime type, rejecting null objects.
bool FUN_140694070(const TypeInfo* type,const Object* object) { if(!object) return false; return object->getType()==type; }
}   // namespace f4m_140694070

// @f4 0x1406940a0
namespace f4m_1406940a0 {
struct List {
    char pad[0x2d0]; void** items; char pad2[0x10]; unsigned char count;
    bool FUN_1405c0110();
    void** FUN_1405c0230();
    unsigned int FUN_1405c02e0();
    bool FUN_1406940a0(void* item);
};
bool List::FUN_1406940a0(void* item) {
    void** it = items;
    unsigned int n = count;
    if (FUN_1405c0110()) {
        it = FUN_1405c0230();
        n = FUN_1405c02e0();
    }
    bool found = false;
    for (unsigned int i = 0; i < n && !found; ++i, ++it) found = *it == item;
    return found;
}
}   // namespace f4m_1406940a0

// @f4 0x140694300
namespace f4m_140694300 {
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
    void FUN_140694300(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140694300(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140694300

// @f4 0x140694430
namespace f4m_140694430 {
namespace BSFaceGenUtils
{
    namespace
    {
        struct BoneData
        {
            BoneData() : first(0), second(0) {}

            uint64_t first;
            uint64_t second;
        };
    }
}

bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count) {}
};

// src: PC_PDB_2019 0x140694430
template <>
bool BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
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
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(BSFaceGenUtils::BoneData));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSFaceGenUtils::BoneData));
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
}   // namespace f4m_140694430

// @f4 0x140694560
namespace f4m_140694560 {
// Swaps the 16-byte elements a_first and a_second of the array through a temporary buffer.

void FUN_141b11260(void* a_first, void* a_second, void* a_buffer, uint32_t a_size);

struct Element16
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct Array140694560
{
	void FUN_140694560(uint32_t a_first, uint32_t a_second);

	Element16* data;  // 00
};

void Array140694560::FUN_140694560(uint32_t a_first, uint32_t a_second)
{
	Element16 buffer;
	FUN_141b11260(&data[a_first], &data[a_second], &buffer, sizeof(Element16));
}
}   // namespace f4m_140694560

// @f4 0x1406945a0
namespace f4m_1406945a0 {
struct Object_1406945a0;

void FUN_141b11260(Object_1406945a0* object, void* argument, void* buffer, uint32_t bufferSize);

// Calls the worker with a 16-byte scratch buffer.
void FUN_1406945a0(Object_1406945a0* object, void* argument)
{
    uint8_t buffer[0x10];
    FUN_141b11260(object, argument, buffer, sizeof(buffer));
}
}   // namespace f4m_1406945a0

// @f4 0x1406945c0
namespace f4m_1406945c0 {
namespace DirectX
{
    namespace PackedVector
    {
        // src: PC_PDB_2019 0x1406945c0
        float* XMConvertHalfToFloatStream(float* pOutputStream, unsigned __int64 OutputStride,
            const unsigned short* pInputStream, unsigned __int64 InputStride, unsigned __int64 HalfCount)
        {
            unsigned __int64 i;
            unsigned char* pHalf = reinterpret_cast<unsigned char*>(const_cast<unsigned short*>(pInputStream));
            unsigned char* pFloat = reinterpret_cast<unsigned char*>(pOutputStream);

            for (i = 0; i < HalfCount; i++)
            {
                unsigned short Value = *reinterpret_cast<unsigned short*>(pHalf);
                unsigned int Mantissa;
                unsigned int Exponent;
                unsigned int Result;

                Mantissa = static_cast<unsigned int>(Value & 0x03FF);

                if ((Value & 0x7C00) != 0)
                {
                    Exponent = static_cast<unsigned int>((Value >> 10) & 0x1F);
                }
                else if (Mantissa != 0)
                {
                    Exponent = 1;
                    do
                    {
                        Exponent--;
                        Mantissa <<= 1;
                    } while ((Mantissa & 0x0400) == 0);
                    Mantissa &= 0x03FF;
                }
                else
                {
                    Exponent = static_cast<unsigned int>(-112);
                }

                Result = ((Value & 0x8000) << 16)
                       | ((Exponent + 112) << 23)
                       | (Mantissa << 13);

                *reinterpret_cast<float*>(pFloat) = *reinterpret_cast<float*>(&Result);
                pHalf += InputStride;
                pFloat += OutputStride;
            }

            return pOutputStream;
        }
    }
}
}   // namespace f4m_1406945c0

// @f4 0x1406946f0
namespace f4m_1406946f0 {
// addr: 0x1406946f0
// src: public symbols, std::vector<float>::_Reallocate (PC_PDB_2019 0x1406946f0)
// std::vector<float, std::allocator<float> >::_Reallocate: move the elements into a fresh
// array of exactly _Count elements and release the old array.

extern uint32_t DAT_1438cce00;   // MemoryManager's init fence
extern uint8_t DAT_1438cc980[];  // MemoryManager's buffer

namespace std
{
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);                            // MemoryManager::UpdateInitState
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);  // MemoryManager::Allocate
extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, bool aligned);                    // MemoryManager::Deallocate

// The engine's operator new and operator delete: every allocation goes through MemoryManager.
inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

inline void operator delete(void* ptr)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, ptr, false);
}

class FloatVector_1406946f0 : public std::_Container_base0
{
public:
    float* first;
    float* last;
    float* end;

    void FUN_1406946f0(unsigned __int64 count);
};

void FloatVector_1406946f0::FUN_1406946f0(unsigned __int64 count)
{
    float* ptr = 0;
    if (count != 0)
    {
        if (count > (size_t)(-1) / sizeof(float)
            || (ptr = static_cast<float*>(operator new(count * sizeof(float)))) == 0)
            std::_Xbad_alloc();
    }

    memmove(ptr, this->first, (this->last - this->first) * sizeof(float));

    unsigned __int64 size = this->last - this->first;
    if (this->first)
        operator delete(this->first);

    _Orphan_all();
    this->end = ptr + count;
    this->last = ptr + size;
    this->first = ptr;
}
}   // namespace f4m_1406946f0

// @f4 0x140694800
namespace f4m_140694800 {
// std::vector<float>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct float_Vector {
    // float: 4 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[4];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_1406946f0(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void float_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_1406946f0(_Grow_to(size() + count));
    }
}
}   // namespace f4m_140694800

// @f4 0x1406948a0
namespace f4m_1406948a0 {
// FUN_1406948a0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1406948a0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1406948a0

// @f4 0x1406948c0
namespace f4m_1406948c0 {
// FUN_1406948c0: allocates room for a_count 4-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1406948c0 {
    uint32_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1406948c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1406948c0 {
    Item_1406948c0* FUN_1406948c0(size_t a_count);
};

Item_1406948c0* Allocator_1406948c0::FUN_1406948c0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1406948c0) < a_count ||
               (block = HeapAllocate_1406948c0(a_count * sizeof(Item_1406948c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1406948c0*>(block);
}
}   // namespace f4m_1406948c0

// @f4 0x140694930
namespace f4m_140694930 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Allocates storage for the given number of 4-byte elements; throws std::bad_alloc when too large or out of memory.
void* FUN_140694930(void* unused, size_t count)
{
    void* result = 0;
    if (count) {
        if (count <= 0x3fffffffffffffff) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            result = FUN_141b0efd0(&DAT_1438cc980, count * 4, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace f4m_140694930

// @f4 0x140694a30
namespace f4m_140694a30 {
struct ValueList;
extern void (*const DAT_142c176f8)(ValueList*);

struct ValueIterator
{
    uint32_t* current;

    explicit ValueIterator(uint32_t* value) : current(value) {}
};

struct ValueList
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* allocationEnd;

    ValueIterator FUN_140694a30(ValueIterator first, ValueIterator last);
};

ValueIterator ValueList::FUN_140694a30(ValueIterator first, ValueIterator last)
{
    if (first.current == begin && last.current == end)
    {
        // Orphan iterators before clearing the complete range.
        DAT_142c176f8(this);
        end = begin;
    }
    else if (first.current != last.current)
    {
        uint32_t* destination = first.current;
        uint32_t* source = last.current;
        const ptrdiff_t remaining = end - source;
        const size_t bytes = static_cast<size_t>(remaining) * sizeof(uint32_t);
        memmove(destination, source, bytes);
        end = destination + remaining;
    }

    return first;
}
}   // namespace f4m_140694a30

// @f4 0x140694af0
namespace f4m_140694af0 {
// Dense row-major float matrix.
struct Matrix
{
    float* data;       // 0x00
    uint8_t pad08[0x10];
    uint32_t rows;     // 0x18
    uint32_t columns;  // 0x1c

    float Get(size_t row, size_t column) const { return data[row * columns + column]; }

    float FUN_140694af0() const;
};

// Sum of the squares of all elements (the squared Frobenius norm).
float Matrix::FUN_140694af0() const
{
    float sum = 0.0f;
    for (uint32_t row = 0; row < rows; ++row)
    {
        for (uint32_t column = 0; column < columns; ++column)
        {
            float value = Get(row, column);
            sum += value * value;
        }
    }
    return sum;
}
}   // namespace f4m_140694af0

// @f4 0x140694c40
namespace f4m_140694c40 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector140694c40 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void FUN_140694c40(const uint32_t& value);
};
// vector::_Reserve(count).
void FUN_140694800(UIntVector140694c40* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector140694c40::FUN_140694c40(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            FUN_140694800(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            FUN_140694800(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_140694c40

// @f4 0x140694e90
namespace f4m_140694e90 {
// addr: 0x140694e90
// src: reasoned; PC_PDB_2019 0x140694e90 (BSTreeManager constructor)

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemContextScope_140694e90
{
    uint32_t saved;
    MemContextScope_140694e90(uint32_t ctx) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemContextScope_140694e90() throw() { DAT_146a8c9c0 = saved; }
};

struct Settings_140694e90
{
    char pad00[0x328];
    float value;
};

extern class BSTreeManager_140694e90* DAT_1458d0890;
extern bool DAT_143734350;
extern bool DAT_143734320;
extern bool DAT_143734338;
extern Settings_140694e90* DAT_146721b70;

extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10fd0(void*);

struct BSTArray_140694e90
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray_140694e90() throw() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};

struct NiPoint2_140694e90
{
    float x;
    float y;
};

template <class T>
struct BSTSingletonExplicit_140694e90
{
    BSTSingletonExplicit_140694e90() throw() { DAT_1458d0890 = static_cast<T*>(this); }
};

struct SpinLock_140694e90
{
    BSSpinLock lock;
    SpinLock_140694e90() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

class BSTreeManager_140694e90 : public BSTSingletonExplicit_140694e90<BSTreeManager_140694e90>
{
public:
    BSTreeManager_140694e90();

    char pad00;
    bool bTreesEnabled;
    bool bTreeAnimationsEnabled;
    bool m_bForceFullDetail;
    void* pICamera;
    SpinLock_140694e90 kSkinnedLock;
    SpinLock_140694e90 kTreeLock;
    BSTArray_140694e90 skinned;
    BSTArray_140694e90 sorted;
    BSTArray_140694e90 tree;
    char pad68[8];
    NiPoint2_140694e90 kWindDir;
    float fWindStrength;
    float fLastUpdateTime;
    float fLodDistSqr;
};

BSTreeManager_140694e90::BSTreeManager_140694e90() : pICamera(0)
{
    kWindDir.x = 0.0f;
    kWindDir.y = 1.0f;
    MemContextScope_140694e90 scope(0x47);
    m_bForceFullDetail = DAT_143734350;
    fWindStrength = 0.0300000012f;
    DAT_146721b70->value = 3.0f;
    bTreesEnabled = DAT_143734320;
    bTreeAnimationsEnabled = DAT_143734338;
    fLodDistSqr = 3.402823466e+38F;
}
}   // namespace f4m_140694e90

// @f4 0x140694ff0
namespace f4m_140694ff0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_140694ff0(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_140694ff0
