// src/f4staging/f4blk_142930000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmemory>
#include <new>
#include "MemoryManager.h"
#include <vector>
#include <string.h>

// @f4 0x142932150
namespace f4m_142932150 {
class MemoryManager;

extern "C" MemoryManager DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool zeroFill);

    friend unsigned char* AllocateCharArray(unsigned __int64 count);

protected:
    static void UpdateInitState(char* pState, unsigned int* pInitState);
};

// src: reasoned equivalent of std::_Allocate<unsigned char> (no PDB name in the pack)
unsigned char* AllocateCharArray(unsigned __int64 count)
{
    unsigned char* pResult = 0;
    if (count != 0)
    {
        void* pObject = 0;
        if (count <= static_cast<unsigned __int64>(-1))
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            pObject = DAT_1438cc980.Allocate(count, 0, false);
        }

        if (pObject)
            pResult = static_cast<unsigned char*>(pObject);
        else
            std::_Xbad_alloc();
    }
    return pResult;
}
}   // namespace f4m_142932150

// @f4 0x1429321b0
namespace f4m_1429321b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

void* FUN_1429321b0(uint64_t size)
{
    void* result = 0;
    if (size != 0 && size <= 0x7fffffffffffffffULL)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        result = DAT_1438cc980.Allocate(size * 2, 0, false);
    }
    if (result == 0 && size != 0)
        std::_Xbad_alloc();
    return result;
}
}   // namespace f4m_1429321b0

// @f4 0x142932220
namespace f4m_142932220 {
// FUN_142932220: allocates room for a_count 136-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142932220 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142932220(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142932220* FUN_142932220(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142932220) < a_count ||
               (block = HeapAllocate_142932220(a_count * sizeof(Item_142932220))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142932220*>(block);
}
}   // namespace f4m_142932220

// @f4 0x1429322e0
namespace f4m_1429322e0 {
uint16_t* FUN_1429322e0(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_1429322e0

// @f4 0x142932320
namespace f4m_142932320 {
uint16_t* FUN_142932320(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_142932320

// @f4 0x142932370
#pragma push_macro("_HAS_EXCEPTIONS")
namespace f4m_142932370 {
#define _HAS_EXCEPTIONS 0

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

// A dense matrix over a vector of values.  src: PC_PDB_2019 (class name).  Reasoned members.
template <class T>
class FR2MatrixVTC {
public:
    FR2MatrixVTC(const FR2MatrixVTC& arOther);
    ~FR2MatrixVTC();

    FR2MatrixVTC& operator=(const FR2MatrixVTC& arOther)
    {
        if (this != &arOther) {
            uiRows = arOther.uiRows;
            uiCols = arOther.uiCols;
            kData.resize(uiRows * uiCols);
            memcpy(&kData[0], &arOther.kData[0], uiCols * uiRows * sizeof(T));
        }
        return *this;
    }

    std::vector<T> kData;
    unsigned int uiRows;
    unsigned int uiCols;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: two header values, then four residual matrices.
struct FanFgResidualS {
    float fData00;
    float fData04;
    FR2MatrixVTC<float> kResiduals[4];
};

// src: PC_PDB_2019 0x142932370
template FanFgResidualS* std::_Move(FanFgResidualS* _First, FanFgResidualS* _Last, FanFgResidualS* _Dest, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_142932370
#pragma pop_macro("_HAS_EXCEPTIONS")

// @f4 0x142932470
namespace f4m_142932470 {
// Moves [first, last) to destination and returns the end of the moved range.
char* FUN_142932470(void* unused, const char* first, const char* last, char* destination)
{
    size_t count = last - first;
    return static_cast<char*>(memmove(destination, first, count)) + count;
}
}   // namespace f4m_142932470

// @f4 0x142932590
namespace f4m_142932590 {
// Zero-fills count 16-bit elements.
void FUN_142932590(int16_t* dst, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        dst[i] = 0;
    }
}
}   // namespace f4m_142932590

// @f4 0x1429325c0
namespace f4m_1429325c0 {
// src: PC_PDB_2019 0x1429325c0
// std::_Uninit_def_fill_n<FanFgResidualS *,unsigned __int64,std::allocator<FanFgResidualS>,FanFgResidualS>

template <class T>
class FR2MatrixVTC
{
public:
    float m[8];
    FR2MatrixVTC();
    FR2MatrixVTC(const FR2MatrixVTC& o);
    ~FR2MatrixVTC();
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

// src: PC_PDB_2019 0x1429325c0
void FUN_1429325c0(FanFgResidualS* first, unsigned __int64 count)
{
    for (; 0 < count; --count, ++first)
        ::new ((void*)first) FanFgResidualS();
}
}   // namespace f4m_1429325c0

// @f4 0x142932640
namespace f4m_142932640 {
char* FUN_142932640(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_142932640

// @f4 0x142932670
namespace f4m_142932670 {
extern void* (*DAT_142c17928)(void*, const void*, size_t);

uint16_t* FUN_142932670(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    size_t byteCount = count + count;
    uint16_t* result = (uint16_t*)DAT_142c17928(destination, sourceBegin, byteCount);
    return result + count;
}
}   // namespace f4m_142932670

// @f4 0x142932760
namespace f4m_142932760 {
// Zero-fills count 16-bit elements.
void FUN_142932760(int16_t* dst, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        dst[i] = 0;
    }
}
}   // namespace f4m_142932760

// @f4 0x142932790
namespace f4m_142932790 {
struct Tag
{
};
void FUN_1429325c0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_142932790(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1429325c0(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_142932790

// @f4 0x1429327b0
namespace f4m_1429327b0 {
char* FUN_1429327b0(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_1429327b0

// @f4 0x1429327e0
namespace f4m_1429327e0 {
extern void* (*DAT_142c17928)(void*, const void*, size_t);

uint16_t* FUN_1429327e0(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    size_t byteCount = count + count;
    uint16_t* result = (uint16_t*)DAT_142c17928(destination, sourceBegin, byteCount);
    return result + count;
}
}   // namespace f4m_1429327e0

// @f4 0x142932810
namespace f4m_142932810 {
// FUN_142932810: passes its four arguments on to FUN_1429326a0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142932810 {
};

void FUN_1429326a0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142932810 a_tag);

void FUN_142932810(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142932810 tag;
    FUN_1429326a0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142932810

// @f4 0x142932a70
namespace f4m_142932a70 {
// src: PC_PDB_2019 0x140692d30
void FUN_140692d30(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FUN_140670600(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void FUN_142937b90(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    FUN_142937b90(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FUN_140692d30),
        reinterpret_cast<EhVecDtor>(&FUN_140670600));
}

namespace std {

template <class T>
class allocator
{
};

template <class Alloc>
class _Wrap_alloc : public Alloc
{
public:
    // src: PC_PDB_2019 0x142932a70
    template <class _Ty, class _TArg>
    void construct(_Ty* _Ptr, _TArg&& _V0)
    {
        ::new (static_cast<void*>(_Ptr)) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932a70
template void std::_Wrap_alloc<std::allocator<FanFgResidualS> >::construct<FanFgResidualS, FanFgResidualS>(
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace f4m_142932a70

// @f4 0x142932ad0
namespace f4m_142932ad0 {
// src: PC_PDB_2019 0x140692d30
void FUN_140692d30(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FUN_140670600(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void FUN_142937b90(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    FUN_142937b90(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FUN_140692d30),
        reinterpret_cast<EhVecDtor>(&FUN_140670600));
}

namespace std {

template <class T>
class allocator
{
public:
    // src: PC_PDB_2019 0x142932ad0
    template <class _Ty, class _TArg>
    void construct(_Ty* _Ptr, _TArg&& _V0)
    {
        ::new (static_cast<void*>(_Ptr)) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932ad0
template void std::allocator<FanFgResidualS>::construct<FanFgResidualS, FanFgResidualS>(
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace f4m_142932ad0

// @f4 0x142932b30
namespace f4m_142932b30 {
// src: PC_PDB_2019 0x140692d30
void FUN_140692d30(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FUN_140670600(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void FUN_142937b90(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    FUN_142937b90(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FUN_140692d30),
        reinterpret_cast<EhVecDtor>(&FUN_140670600));
}

namespace std {

template <class T>
class allocator
{
};

template <class _Alloc>
struct allocator_traits
{
    // src: PC_PDB_2019 0x142932b30
    template <class _Ty, class _TArg>
    static void construct(_Alloc& _Al, _Ty* _Ptr, _TArg&& _V0)
    {
        (void)_Al;
        ::new (static_cast<void*>(_Ptr)) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932b30
template void std::allocator_traits<std::allocator<FanFgResidualS> >::construct<FanFgResidualS, FanFgResidualS>(
    std::allocator<FanFgResidualS>& _Al,
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace f4m_142932b30

// @f4 0x142932cd0
namespace f4m_142932cd0 {
// Copy constructor of a record holding two counters and four 32-byte elements; the elements are copied through the
// compiler's vector copy-constructor helper with the element copy constructor and destructor.
// src: reasoned name unknown; kept as the placeholder.

struct Element142932cd0 {
    uint8_t unk00[0x20];
};

struct Record142932cd0 {
    uint32_t a;
    uint32_t b;
    Element142932cd0 items[4];
};

void FUN_140692d30(Element142932cd0* element, const Element142932cd0* other);   // element copy constructor
void FUN_140670600(Element142932cd0* element);                                  // element destructor
void FUN_142937b90(void* destination, const void* source, uint64_t size, int32_t count,
                   void (*copy)(Element142932cd0*, const Element142932cd0*), void (*destroy)(Element142932cd0*));

Record142932cd0* FUN_142932cd0(Record142932cd0* record, const Record142932cd0* other)
{
    record->a = other->a;
    record->b = other->b;
    FUN_142937b90(record->items, other->items, sizeof(Element142932cd0), 4, FUN_140692d30, FUN_140670600);
    return record;
}
}   // namespace f4m_142932cd0

// @f4 0x142932d20
namespace f4m_142932d20 {
struct Object_142932d20 {
    char pad00[8];
    char items[4][0x20];  // 08
};
void FUN_14066f0e0(void* item);
void FUN_140670600(void* item);
void FUN_142937244(void* items, size_t size, int count, void (*construct)(void*), void (*destroy)(void*));

// Constructs the four 0x20-byte items at +8.
Object_142932d20* FUN_142932d20(Object_142932d20* object)
{
    FUN_142937244(object->items, 0x20, 4, FUN_14066f0e0, FUN_140670600);
    return object;
}
}   // namespace f4m_142932d20

// @f4 0x142932d70
namespace f4m_142932d70 {
extern MemoryManager DAT_1438cc980;  // the memory manager instance
extern int DAT_1438cce00;            // its one-time initialisation state (2 once it is ready)
void FUN_141b0f450(MemoryManager* manager, int* state);

// A heap buffer: the block pointer followed by two fields that are cleared when the block is released.
struct HeapBuffer {
    void* data;
    uint64_t unk08;
    uint64_t unk10;
};

// FUN_142932d70: releases the heap block of a buffer and clears the buffer.  src: reasoned name (placeholder kept)
void FUN_142932d70(HeapBuffer* buffer)
{
    void* block = buffer->data;
    if (block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
        buffer->data = 0;
        buffer->unk08 = 0;
        buffer->unk10 = 0;
    }
}
}   // namespace f4m_142932d70

// @f4 0x142932dd0
namespace f4m_142932dd0 {
namespace std
{
template <class T>
class allocator
{
};

template <class T, class A>
class vector
{
 public:
    T* data;
    uint64_t unk08;
    int64_t unk10;

    void resize(uint64_t count);
    T* data_ptr() const { return data; }
};
}

struct FR2MatrixVTC_float_64B_128B
{
    std::vector<float, std::allocator<float> > values;
    uint32_t cols;
    unsigned int rows;
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC_float_64B_128B resMode[4];

    FanFgResidualS& operator=(FanFgResidualS const& __that);
};

void FUN_140694cf0(void* vector, uint64_t count);
void FUN_142936d44(void* dst, void const* src, int64_t size);

// src: PC_PDB_2019 0x142932dd0
FanFgResidualS& FanFgResidualS::operator=(FanFgResidualS const& __that)
{
    resOffset = __that.resOffset;
    resScale = __that.resScale;
    for (int32_t i = 0; 4 != i; ++i)
    {
        FR2MatrixVTC_float_64B_128B& dst = resMode[i];
        FR2MatrixVTC_float_64B_128B const& src = __that.resMode[i];
        if (&dst != &src)
        {
            dst.cols = src.cols;
            dst.rows = src.rows;
            FUN_140694cf0(&dst.values, (uint64_t)(dst.cols * dst.rows));
            FUN_142936d44(dst.values.data_ptr(), src.values.data_ptr(), (uint64_t)((&dst.rows)[0] * dst.cols) * 4);
        }
    }
    return *this;
}
}   // namespace f4m_142932dd0
