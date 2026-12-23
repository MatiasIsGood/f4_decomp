// src/f4staging/f4blk_1426d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>

// @f4 0x1426d6060
namespace f4m_1426d6060 {
void FUN_14267e8d0(void*, const char*);
void FUN_14267e8f0(void*);
void FUN_1426d5c00(void*, const char*, const char*);
void FUN_1426d5d60(void*, const char*, const char*);
void FUN_1426d5ec0(void*, const char*, const char*);

void FUN_1426d6060(void* apArg1)
{
    FUN_14267e8f0(apArg1);
    FUN_1426d5c00(apArg1, "x", "U");
    FUN_1426d5d60(apArg1, "x", "0");
    FUN_1426d5d60(apArg1, "x", "0");
    FUN_14267e8d0(apArg1, "application/json");
    FUN_1426d5ec0(apArg1, "x", "W");
}
}   // namespace f4m_1426d6060

// @f4 0x1426d6280
namespace f4m_1426d6280 {
__int64 FUN_14259b740(__int64);
int FUN_14259b790(__int64, __int64, __int64, __int64);

unsigned char FUN_1426d6280(__int64 a0, __int64 a1)
{
    __int64 selfPtr;
    __int64 textPtr;
    __int64 textCopy;
    __int64 value;
    __int64 fieldValue;
    __int64 firstPtr;
    __int64 firstValue;
    __int64 secondValue;
    __int64 secondPtr;
    __int64 textValue;
    __int64 chosenPtr;
    __int64 firstField;
    __int64 chosenValue;
    unsigned char returnTrue;
    unsigned char returnFalse;
    selfPtr = (__int64)((__int64)(a0));
    textPtr = (__int64)((__int64)(a1));
    textCopy = (__int64)((__int64)(a1));
    value = (__int64)FUN_14259b740((__int64)(textPtr));
    fieldValue = (__int64)(*(__int64*)((char*)(selfPtr) + 8));
    if (fieldValue == value) {
        firstPtr = (__int64)((__int64)&firstValue);
        firstValue = (__int64)(value);
        secondValue = (__int64)(fieldValue);
        secondPtr = (__int64)((__int64)&secondValue);
        textValue = (__int64)(textCopy);
        chosenPtr = (__int64)(((unsigned __int64)(value) < (unsigned __int64)(fieldValue)) ? firstPtr : secondPtr);
        firstField = (__int64)(*(__int64*)((char*)(selfPtr)));
        chosenValue = (__int64)(*(__int64*)((char*)(chosenPtr)));
        value = (int)FUN_14259b790((__int64)(firstField), (__int64)(textValue), (__int64)(chosenValue), (__int64)(fieldValue));
        if ((unsigned int)(value) == (unsigned int)0) {
            returnTrue = (unsigned char)((unsigned char)1);
            return (unsigned char)(returnTrue);
        }
    }
    returnFalse = (unsigned char)((unsigned char)0);
    return (unsigned char)(returnFalse);
}
}   // namespace f4m_1426d6280

// @f4 0x1426d6460
namespace f4m_1426d6460 {
extern uint8_t DAT_142d19c24;
extern uint8_t DAT_142ec6cc8;
uint64_t FUN_14259b740(char *);
uint8_t FUN_1425fc510(int64_t, char *, uint64_t);
char FUN_142682130(int64_t, char *);
int FUN_14269ff50(int64_t, uint8_t *, uint64_t *);
int FUN_1426a0030(int64_t, uint8_t *, uint64_t *);
uint8_t FUN_1426d0e70(uint64_t *, int64_t);

void FUN_1426d6460(int64_t a1,int64_t a2,uint64_t *a3,int64_t a4)
{
    char v1;
    int v2;
    uint64_t v3;
    uint64_t home_8;
    struct { uint64_t f0; uint64_t f1; } m_s28;

    v1 = FUN_142682130(a1 + 8,"small");
    if (v1 != '\0') {
        *(uint32_t *)(a2 + 0x160) = 0;
        *(uint64_t *)(a2 + 0x168) = 0x300;
        *(uint64_t *)(a2 + 0x170) = 0x1b0;
    }
    else {
        v1 = FUN_142682130(a1 + 8,"medium");
        if (v1 != '\0') {
            *(uint32_t *)(a2 + 0x160) = 1;
            *(uint64_t *)(a2 + 0x168) = 0x400;
            *(uint64_t *)(a2 + 0x170) = 0x240;
        }
        else {
            v1 = FUN_142682130(a1 + 8,"large");
            if (v1 != '\0') {
                *(uint32_t *)(a2 + 0x160) = 2;
                *(uint64_t *)(a2 + 0x168) = 0x523;
                *(uint64_t *)(a2 + 0x170) = 0x2e4;
            }
            else {
                *a3 = 0x7000000000067;
                return;
            }
        }
    }
    m_s28.f0 = 0;
    m_s28.f1 = 0;
    v2 = FUN_1426a0030(a1,&DAT_142ec6cc8,&m_s28.f0);
    if (v2 != 0) {
        *a3 = 0x2000000000005;
        *(uint64_t *)(a4 + 8) = 0;
        *(uint8_t *)(a4 + 0x10) = 0;
        v3 = FUN_14259b740("Media converter: \"url\" not found in Json");
        FUN_1425fc510(a4,"Media converter: \"url\" not found in Json",v3);
    }
    else {
        FUN_1426d0e70(&m_s28.f0,a2);
        home_8 = 0;
        v2 = FUN_14269ff50(a1,&DAT_142d19c24,&home_8);
        if (v2 != 0) {
            *a3 = 0x2000000000005;
            *(uint64_t *)(a4 + 8) = 0;
            *(uint8_t *)(a4 + 0x10) = 0;
            v3 = FUN_14259b740("Media converter: \"size\" not found in Json");
            FUN_1425fc510(a4,"Media converter: \"size\" not found in Json",v3);
        }
        else {
            *(uint64_t *)(a2 + 0x158) = home_8;
        }
    }
    return;
}
}   // namespace f4m_1426d6460

// @f4 0x1426d6620
namespace f4m_1426d6620 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x4f];
    unsigned char m70;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char m10;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* FUN_14259b740(const char*);
void* FUN_1425fc510(void*, const char*, void*);
int FUN_1426a0030(Object*, const char*, void*);
void* FUN_1426aca30(void*, void*, void*, void*);
void* FUN_1426d0e70(void*, void*);

void FUN_1426d6620(Object* apArg1, Object2* apArg2, Object3* apArg3, Object4* apArg4)
{
    StackObj20 tmp;
    void* value = apArg1->m8;
    void* value2 = apArg1->m10;
    apArg2->m18 = 0;
    (&apArg2->m20)[0] = 0;
    apArg2->m8 = apArg2->m0;
    FUN_1426aca30(apArg2, value, value2, apArg4);
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result2 = FUN_1426a0030(apArg1, "url", &tmp);
    if (result2 != 0)
    {
        apArg3->m0 = (void*)0x2000000000005;
        apArg4->m8 = 0;
        apArg4->m10 = 0;
        void* result3 = FUN_14259b740("Media converter: \"url\" not found in Json");
        FUN_1425fc510(apArg4, "Media converter: \"url\" not found in Json", result3);
    }
    else
    {
        FUN_1426d0e70(&tmp, &apArg2->m70);
    }
}
}   // namespace f4m_1426d6620

// @f4 0x1426d69c0
namespace f4m_1426d69c0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426d69c0 {
    uint8_t raw[0x4f0];
};

struct DynArray_1426d69c0;
extern void FUN_1426d6dc0(DynArray_1426d69c0* self, size_t count);
extern void FUN_1426d7680(DynArray_1426d69c0* self, const Elem_1426d69c0& val);
extern void FUN_142623550(DynArray_1426d69c0* self);

struct DynArray_1426d69c0 {
    Elem_1426d69c0* m_first;
    Elem_1426d69c0* m_last;
    Elem_1426d69c0* m_end;
    size_t m_inlineSize;
    Elem_1426d69c0 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426d69c0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x33d91d2a2067b2ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d6dc0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426d7680(this, m_inlineBuf[i]);
    }
    FUN_142623550(this);
}
}   // namespace f4m_1426d69c0

// @f4 0x1426d6a70
namespace f4m_1426d6a70 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_1426d6a70 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x160];
};

struct DynArray_1426d6a70;
extern void FUN_1426d6ea0(DynArray_1426d6a70* self, size_t count);
extern void FUN_1426d77a0(DynArray_1426d6a70* self, const Elem_1426d6a70& val);

struct DynArray_1426d6a70 {
    Elem_1426d6a70* m_first;
    Elem_1426d6a70* m_last;
    Elem_1426d6a70* m_end;
    size_t m_inlineSize;
    Elem_1426d6a70 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426d6a70::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xae4c415c9882b9ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d6ea0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426d77a0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_1426d6a70

// @f4 0x1426d6dc0
namespace f4m_1426d6dc0 {
extern void* (*DAT_1465a34b8)(size_t bytes);
extern void (*DAT_1465a34c0)(void* memory);
struct Record { char storage[0x4f0]; };
struct RecordAllocator {};
struct MoveTag {};
void FUN_1426a6770(Record* first, Record* last, Record* destination, RecordAllocator&, Record*, MoveTag);
void FUN_142621120(Record* first, Record* last, RecordAllocator&, MoveTag);
struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
    void FUN_1426d6dc0(size_t capacity);
};
void RecordVector::FUN_1426d6dc0(size_t capacity) {
    Record* replacement = static_cast<Record*>(DAT_1465a34b8(capacity * sizeof(Record)));
    try {
        RecordAllocator allocator;
        MoveTag tag;
        FUN_1426a6770(first, last, replacement, allocator, 0, tag);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t count = last - first;
    if (first) {
        RecordAllocator allocator;
        MoveTag tag;
        FUN_142621120(first, last, allocator, tag);
        DAT_1465a34c0(first);
    }
    end = replacement + capacity;
    last = replacement + count;
    first = replacement;
}
}   // namespace f4m_1426d6dc0

// @f4 0x1426d6ea0
namespace f4m_1426d6ea0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct FixedString_1426a8e00 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString_1426a8e00(FixedString_1426a8e00&& source);

    ~FixedString_1426a8e00() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
struct Element {
    FixedString_1426a8e00 text;
    unsigned int field150;
    unsigned long long field158;
    unsigned int field160;
    unsigned long long field168;
    unsigned long long field170;
};
static_assert(sizeof(Element) == 376, "record stride");
struct StringAllocator {};
struct MoveTag {};
Element* FUN_1426a6810(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return FUN_1426a6810(begin,end,out,alloc,nullptr,tag);
}
struct Vector_1426d6ea0 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1426d6ea0(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426d6ea0::FUN_1426d6ea0(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426d6ea0

// @f4 0x1426d6fb0
namespace f4m_1426d6fb0 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate for a 0x1C0-byte element, inlined into a bnet translation unit)
// Grows the storage: moves the elements into a new block from the unit's allocation hook, destroys the old ones and
// frees the old block.

extern void* (*DAT_1465a34b8)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// The 0x1C0-byte element of the vector (layout not needed here).
struct _Elem_142623e80
{
    char bytes[0x1c0];
};

// Destroys [first, last) of the vector (the vector's _Destroy member).
void DestroyRange_142623e80(void* apVector, _Elem_142623e80* apFirst, _Elem_142623e80* apLast);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct Elem1C0Allocator
{
    _Elem_142623e80* allocate(size_t aCount) { return (_Elem_142623e80*)DAT_1465a34b8(aCount * sizeof(_Elem_142623e80)); }
    void deallocate(_Elem_142623e80* apBlock, size_t) { DAT_1465a34c0(apBlock); }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(_Elem_142623e80*&, _Elem_142623e80*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<_Elem*, _Elem*, Elem1C0Allocator, _Elem>
_Elem_142623e80* FUN_1426a68c0(_Elem_142623e80* _First, _Elem_142623e80* _Last, _Elem_142623e80* _Dest,
                               Elem1C0Allocator& _Al, _Elem_142623e80* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class Elem1C0Vector
{
public:
    void _Reallocate(size_t _Count);

    _Elem_142623e80* _Myfirst;   // 00
    _Elem_142623e80* _Mylast;    // 08
    _Elem_142623e80* _Myend;     // 10
};

void Elem1C0Vector::_Reallocate(size_t _Count)
{
    Elem1C0Allocator _Al;
    _Elem_142623e80* _Ptr = _Al.allocate(_Count);

    try {
        FUN_1426a68c0(_Myfirst, _Mylast, _Ptr, _Al, (_Elem_142623e80*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        DestroyRange_142623e80(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426d6fb0
