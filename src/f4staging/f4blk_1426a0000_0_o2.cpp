// src/f4staging/f4blk_1426a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <vector>

// @f4 0x1426a0030
namespace f4m_1426a0030 {
struct Pair_1426a0030 {
    void* a;
    void* b;
};
void* FUN_14269fcc0(void* object, void* key, Pair_1426a0030* out, uint32_t kind);

// Runs FUN_14269fcc0 for kind 3 into a cleared pair, then copies it out, returning its result.
void* FUN_1426a0030(void* object, void* key, Pair_1426a0030* out)
{
    Pair_1426a0030 result = {};
    void* found = FUN_14269fcc0(object, key, &result, 3);
    *out = result;
    return found;
}
}   // namespace f4m_1426a0030

// @f4 0x1426a01f0
namespace f4m_1426a01f0 {
struct StringSlice {
  const char *begin;
  size_t length;
};
struct TokenList;
extern size_t FUN_14259b740(const char *);
extern void FUN_14269f540(TokenList *, size_t);
extern void FUN_1426a05a0(TokenList *, size_t);

struct TokenList {
  StringSlice *first, *last, *limit;
  size_t count;
  StringSlice local[10];

  void appendHeap(const StringSlice &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        FUN_1426a05a0(this, 1);
      const StringSlice &item = first[index];
      ::new (last) StringSlice(item);
    } else {
      if (last == limit)
        FUN_1426a05a0(this, 1);
      ::new (last) StringSlice(value);
    }
    ++last;
  }

  void append(const StringSlice &value) {
    if (first != last) {
      appendHeap(value);
      count = last - first;
    } else {
      size_t required = count + 1;
      if (required > 10) {
        FUN_14269f540(this, required);
        appendHeap(value);
        count = last - first;
      } else {
        ::new (local + (required - 1)) StringSlice(value);
        ++count;
      }
    }
  }
};

void FUN_1426a01f0(const char *text, char delimiter, TokenList &tokens) {
  size_t start = 0, index = 0;
  if (tokens.first != tokens.last)
    tokens.last = tokens.first;
  tokens.count = 0;
  for (; index < FUN_14259b740(text); ++index) {
    if (text[index] == delimiter) {
      StringSlice token = {text + start, index - start};
      tokens.append(token);
      start = index + 1;
    }
  }
  if (index != start) {
    StringSlice tail = {text + start, index - start};
    tokens.append(tail);
  }
}
}   // namespace f4m_1426a01f0

// @f4 0x1426a0500
namespace f4m_1426a0500 {
// The VS2012 std::vector<T>::_Reallocate of a 16-byte element, with the unit's allocation hooks (reasoned name pending).
extern void* (*DAT_1465a34b8)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// An owning pointer with its deleter (bnet).
// A 16-byte element of the vector (two pointer-sized words, no destructor).
struct VectorItem
{
    void* first;
    void* second;
};

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ItemAllocator
{
    VectorItem* allocate(size_t aCount) { return (VectorItem*)DAT_1465a34b8(aCount * sizeof(VectorItem)); }
    void deallocate(VectorItem* apBlock, size_t) { DAT_1465a34c0(apBlock); }
    void destroy(VectorItem*) {}
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(VectorItem*&, VectorItem*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<VectorItem*, VectorItem*, ItemAllocator, VectorItem>
VectorItem* FUN_14269ef80(VectorItem* _First, VectorItem* _Last, VectorItem* _Dest,
                            ItemAllocator& _Al, VectorItem* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ItemVector
{
public:
    void FUN_1426a0500(size_t _Count);

    void _Destroy(VectorItem* _First, VectorItem* _Last)
    {
        ItemAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    VectorItem* _Myfirst;   // 00
    VectorItem* _Mylast;    // 08
    VectorItem* _Myend;     // 10
};

void ItemVector::FUN_1426a0500(size_t _Count)
{
    ItemAllocator _Al;
    VectorItem* _Ptr = _Al.allocate(_Count);

    try {
        FUN_14269ef80(_Myfirst, _Mylast, _Ptr, _Al, (VectorItem*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426a0500

// @f4 0x1426a05a0
namespace f4m_1426a05a0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426a0a60 {
    char data[0x10];
};
struct Vector_1426a0a60 {
    Element_1426a0a60* first;
    Element_1426a0a60* last;
    Element_1426a0a60* end;
};
void FUN_1426a0500(Vector_1426a0a60* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_1426a05a0(const Vector_1426a0a60* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by FUN_1426a0500).
void FUN_1426a05a0(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426a0500(vector, GrowTo_1426a05a0(vector, size + count));
    }
}
}   // namespace f4m_1426a05a0

// @f4 0x1426a0630
namespace f4m_1426a0630 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426a0630(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426a0630

// @f4 0x1426a0670
namespace f4m_1426a0670 {
// FUN_1426a0670: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1426a0670()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426a0670

// @f4 0x1426a06b0
namespace f4m_1426a06b0 {
void FUN_14269f300(void* apThis);

void* FUN_1426a06b0(void* apThis)
{
	FUN_14269f300(apThis);
	return apThis;
}
}   // namespace f4m_1426a06b0

// @f4 0x1426a0730
namespace f4m_1426a0730 {
struct Element_1426a0730
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
};

class Allocator_1426a0730
{
public:
    virtual void unk00() = 0;
    virtual void deallocate(Element_1426a0730* data) = 0;
};

struct Source_1426a0730
{
    Allocator_1426a0730* allocator;  
};

struct Container_1426a0730
{
    Allocator_1426a0730* allocator;  
    uint64_t count;                  
    Element_1426a0730* data;         
};

void FUN_142683910(uint64_t* value, int flags);
Element_1426a0730* FUN_142682eb0(Container_1426a0730* container, uint64_t count);

void FUN_1426a0730(Container_1426a0730* container, Source_1426a0730* source, uint64_t count)
{
    Element_1426a0730* oldData = container->data;
    if (oldData != 0) {
        uint64_t remaining = container->count;
        if (remaining != 0) {
            Element_1426a0730* element = oldData;
            do {
                if (element != 0)
                    FUN_142683910(&element->unk28, 0);
                ++element;
                --remaining;
            } while (remaining != 0);
        }
        container->allocator->deallocate(oldData);
    }
    container->allocator = source->allocator;
    if (count != 0) {
        Element_1426a0730* newData = FUN_142682eb0(container, count);
        container->count = count;
        container->data = newData;
    } else {
        container->data = 0;
    }
    container->count = count;
}
}   // namespace f4m_1426a0730

// @f4 0x1426a0910
namespace f4m_1426a0910 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void FUN_1426a0990(void* vector, const PairItem* item);

// A vector that keeps up to 10 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector_1426a0910 {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[10];

    void FUN_14269f540(size_t needed);
    void FUN_1426a0910(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector_1426a0910::FUN_1426a0910(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 10) {
            FUN_14269f540(needed);
            FUN_1426a0990(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        FUN_1426a0990(this, item);
        count = end - begin;
    }
}
}   // namespace f4m_1426a0910

// @f4 0x1426a0990
namespace f4m_1426a0990 {
extern "C" void FUN_1426a05a0(void* self, int flag);

struct Cls_1426a0990 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_1426a0990(Cls_1426a0990* self, uint8_t* pos)
{
    uint8_t* rax = self->end;
    uint8_t* rdi = pos;
    if (pos < rax && self->begin <= pos) {
        uint64_t diff = static_cast<uint64_t>(pos - self->begin);
        if (rax == self->capacity) {
            FUN_1426a05a0(self, 1);
        }
        rdi = reinterpret_cast<uint8_t*>((diff & 0xfffffffffffffff0ULL) + reinterpret_cast<uint64_t>(self->begin));
    } else {
        if (rax == self->capacity) {
            FUN_1426a05a0(self, 1);
        }
    }
    uint8_t* rcx = self->end;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(rcx) = *reinterpret_cast<uint64_t*>(rdi);
        *reinterpret_cast<uint64_t*>(rcx + 8) = *reinterpret_cast<uint64_t*>(rdi + 8);
    }
    self->end += 0x10;
}
}   // namespace f4m_1426a0990

// @f4 0x1426a0a10
namespace f4m_1426a0a10 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Bytes_1426a0a10 {
    char* first;
    char* last;
    char* end;
};
void FUN_14261e710(Bytes_1426a0a10* bytes, size_t count);

// Reserves room for count bytes.
inline void Reserve_1426a0a10(Bytes_1426a0a10* bytes, size_t count)
{
    if (static_cast<size_t>(bytes->end - bytes->first) < count) {
        if (count > static_cast<size_t>(-1)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14261e710(bytes, count);
    }
}

// Grows the buffer when count exceeds its capacity (1000 when empty).
void FUN_1426a0a10(Bytes_1426a0a10* bytes, size_t count)
{
    size_t capacity = bytes->first != bytes->last ? bytes->end - bytes->first : 1000;
    if (count > capacity) {
        Reserve_1426a0a10(bytes, count);
    }
}
}   // namespace f4m_1426a0a10

// @f4 0x1426a0a60
namespace f4m_1426a0a60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426a0a60 {
    char data[0x10];
};
struct Vector_1426a0a60 {
    Element_1426a0a60* first;
    Element_1426a0a60* last;
    Element_1426a0a60* end;
};
void FUN_1426a0500(Vector_1426a0a60* vector, size_t count);

// Reserves room for count 16-byte elements.
void FUN_1426a0a60(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xFFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426a0500(vector, count);
    }
}
}   // namespace f4m_1426a0a60

// @f4 0x1426a0e60
namespace f4m_1426a0e60 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142594590(void* output, const char* bytes, unsigned int count);
size_t FUN_1426a1ef0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426a0e60(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426a1ef0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_142594590(output, &value, 1);
    }
}
}   // namespace f4m_1426a0e60

// @f4 0x1426a0f10
namespace f4m_1426a0f10 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1426ac840(void* output, const char* bytes, unsigned int count);
size_t FUN_1426a2070(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426a0f10(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426a2070(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1426ac840(output, &value, 1);
    }
}
}   // namespace f4m_1426a0f10

// @f4 0x1426a0fc0
namespace f4m_1426a0fc0 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1425947f0(void* output, const char* bytes, unsigned int count);
size_t FUN_1426a21f0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426a0fc0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426a21f0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1425947f0(output, &value, 1);
    }
}
}   // namespace f4m_1426a0fc0
