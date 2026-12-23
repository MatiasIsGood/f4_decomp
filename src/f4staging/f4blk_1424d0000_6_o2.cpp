// src/f4staging/f4blk_1424d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424d6010
namespace f4m_1424d6010 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, size_t destinationSize, const void* source,
                                                        size_t count);

// Shifts count elements starting at index up by one slot.
template <class T>
inline void ShiftUp(T* items, uint32_t index, uint32_t count)
{
    memmove_s(items + index + 1, count * sizeof(T), items + index, count * sizeof(T));
}

// A 16-byte entry.
struct Entry16
{
    uint64_t first;
    uint64_t second;
};

// Two parallel fixed arrays: 16-byte entries and their 8-byte keys.
struct ParallelArrays
{
    Entry16 entries[84];
    uint64_t pad540;
    uint64_t keys[84];  // 0x548

    void FUN_1424d6010(uint32_t first, uint32_t last);
};

// Shifts the entries and keys in [first, last) up by one slot.
void ParallelArrays::FUN_1424d6010(uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count != 0)
    {
        ShiftUp(entries, first, count);
        size_t index = first;
        memmove_s(&keys[index + 1], count * sizeof(uint64_t), &keys[index], count * sizeof(uint64_t));
    }
}
}   // namespace f4m_1424d6010

// @f4 0x1424d6090
namespace f4m_1424d6090 {
struct Item_1424d6090 {
    char bytes[0x14];
};

void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x14-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void FUN_1424d6090(char* array, uint32_t first, uint32_t second)
{
    Item_1424d6090* items = *reinterpret_cast<Item_1424d6090**>(array + 8);
    char scratch[0x14];
    FUN_141b11260(&items[first], &items[second], scratch, 0x14);
}
}   // namespace f4m_1424d6090

// @f4 0x1424d60d0
namespace f4m_1424d60d0 {
struct Item_1424d60d0 {
    char bytes[0x60];
};

void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x60-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void FUN_1424d60d0(char* array, uint32_t first, uint32_t second)
{
    Item_1424d60d0* items = *reinterpret_cast<Item_1424d60d0**>(array + 8);
    char scratch[0x60];
    FUN_141b11260(&items[first], &items[second], scratch, 0x60);
}
}   // namespace f4m_1424d60d0

// @f4 0x1424d6120
namespace f4m_1424d6120 {
struct Item_1424d6120 {
    char bytes[0x10];
};

void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 16-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void FUN_1424d6120(char* array, uint32_t first, uint32_t second)
{
    Item_1424d6120* items = *reinterpret_cast<Item_1424d6120**>(array + 8);
    char scratch[0x10];
    FUN_141b11260(&items[first], &items[second], scratch, 0x10);
}
}   // namespace f4m_1424d6120

// @f4 0x1424d6160
namespace f4m_1424d6160 {
extern "C" void FUN_141b11260(void* first, void* second, void* temporary, uint32_t size);

// src: reasoned name — swaps one 20-byte element through a temporary buffer.
void SwapElement(void* first, void* second)
{
    char temporary[0x14];
    FUN_141b11260(first, second, temporary, 0x14);
}
}   // namespace f4m_1424d6160

// @f4 0x1424d6180
namespace f4m_1424d6180 {
void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls FUN_141b11260 for 0x60-byte items with room for one item on the stack.
void FUN_1424d6180(void* target, void* source)
{
    char scratch[0x60];
    FUN_141b11260(target, source, scratch, 0x60);
}
}   // namespace f4m_1424d6180

// @f4 0x1424d61a0
namespace f4m_1424d61a0 {
// A 16-byte array element.
struct Element16
{
    uint64_t first;
    uint64_t second;
};

struct ArrayStorage;

void FUN_141b11260(ArrayStorage* array, uint32_t index, Element16* scratch, uint32_t itemSize);

// Calls the shared array code for 16-byte elements, giving it a scratch element on the stack.
void FUN_1424d61a0(ArrayStorage* array, uint32_t index)
{
    Element16 scratch;
    FUN_141b11260(array, index, &scratch, sizeof(scratch));
}
}   // namespace f4m_1424d61a0

// @f4 0x1424d6210
namespace f4m_1424d6210 {
// src: PC_PDB_2019 0x1424d6210
// BSPathingSpline::FindPointOnSpline(float, float, bool, float&, NiPoint3&, float)

class BSPathingSpline
{
public:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;

    class SqrLengthFromPointFunctor
    {
    public:
        NiPoint3* m_point;
    };

    void Interpolate(float f, NiPoint3& out);

    template <typename F>
    bool FindPointOnSpline(F& f, float start, float dist, bool fwd,
        float& ret, NiPoint3& point, float eps);

    bool FindPointOnSpline(float afStartParameter, float afDistance, bool abForward,
        float& arfReturnParameter, NiPoint3& arReturnPoint, float afEpsilon);
};

bool BSPathingSpline::FindPointOnSpline(float afStartParameter, float afDistance,
    bool abForward, float& arfReturnParameter, NiPoint3& arReturnPoint, float afEpsilon)
{
    NiPoint3 startLocation;
    SqrLengthFromPointFunctor functor;

    Interpolate(afStartParameter, startLocation);

    functor.m_point = &startLocation;

    return FindPointOnSpline<SqrLengthFromPointFunctor>(functor, afStartParameter,
        afDistance, abForward, arfReturnParameter, arReturnPoint, afEpsilon);
}
}   // namespace f4m_1424d6210

// @f4 0x1424d6bb0
namespace f4m_1424d6bb0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1424d6bb0 (declaration types; members are read and written at byte offsets)

void FUN_141b15b20(uint8_t*);
void FUN_1424da020(uint8_t*);

struct Vol1424d6bb0_48_uint8_t
{
    uint8_t pad0[0x48];
    uint8_t volatile f;
};

void FUN_1424d6bb0(uint8_t* self)
{
    if ((*(uint64_t*)(self + 0x90) != (uint64_t)0)) {
        if (((uint8_t)((Vol1424d6bb0_48_uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x90)))->f != (uint8_t)0x0)) {
            FUN_1424da020((uint8_t*)*(uint64_t*)(self + 0x90));
            FUN_141b15b20((uint8_t*)*(uint64_t*)(self + 0x90));
        }
        if ((*(uint64_t*)(self + 0x90) != (uint64_t)0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x90))))(*(uint64_t*)(self + 0x90), 1);
        }
        *(uint64_t*)(self + 0x90) = (uint64_t)0;
    }
}
}   // namespace f4m_1424d6bb0
