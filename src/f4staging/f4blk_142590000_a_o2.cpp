// src/f4staging/f4blk_142590000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <utility>
#include <stdint.h>
#include <vector>
#include <xutility>

// @f4 0x14259a000
namespace f4m_14259a000 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a000 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14259a000(void* owner, PointerVector14259a000* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a000

// @f4 0x14259a040
namespace f4m_14259a040 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a040 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14259a040(void* owner, PointerVector14259a040* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a040

// @f4 0x14259a080
namespace f4m_14259a080 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a080 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14259a080(void* owner, PointerVector14259a080* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a080

// @f4 0x14259a0c0
namespace f4m_14259a0c0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14259a0c0 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14259a0c0(void* owner, PointerVector14259a0c0* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14259a0c0

// @f4 0x14259a190
namespace f4m_14259a190 {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* p; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct ByteVec : std::_Container_base0 {
    char* first;
    char* last;
};

// ByteVectorErase -- src: reasoned name; this is the release-mode
// std::vector<char>::erase(first, last) body: erase everything, else copy the
// tail down over the hole, and hand the returned iterator back through ret.
Iter* ByteVectorErase(ByteVec* v, Iter* ret, Iter first, Iter last)
{
    char* f = first.p;
    char* l = last.p;
    if (f == v->first && l == v->last) {
        v->_Orphan_all();
        v->last = v->first;
    } else if (f != l) {
        size_t count = (size_t)(v->last - l);
        memmove(f, l, count);
        v->last = f + count;
    }
    ret->p = first.p;
    return ret;
}
}   // namespace f4m_14259a190

// @f4 0x14259a240
namespace f4m_14259a240 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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

    ValueIterator FUN_14259a240(ValueIterator first, ValueIterator last);
};

// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase in the 2019 PC symbols; placeholder name kept (template: std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase)
ValueIterator ValueList::FUN_14259a240(ValueIterator first, ValueIterator last)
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
}   // namespace f4m_14259a240

// @f4 0x14259a4d0
namespace f4m_14259a4d0 {
extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks();

// Initialises the time stamp with the current tick count and returns it.
long long* FUN_14259a4d0(long long* stamp)
{
    *stamp = _Xtime_get_ticks();
    return stamp;
}
}   // namespace f4m_14259a4d0

// @f4 0x14259a5f0
namespace f4m_14259a5f0 {
extern "C" void FUN_142596240(void* self, uint64_t count);
extern "C" void FUN_14259a7c0(void* self, void* value);

struct Container_14259a5f0 {
    uint64_t* begin;
    uint64_t* end;
    uint64_t unk10;
    int64_t count;
    uint32_t inlineData[10];
};

extern "C" void FUN_14259a5f0(Container_14259a5f0* self, void* value)
{
    uint64_t* end = self->end;
    if (self->begin == end) {
        uint64_t newCount = self->count + 1;
        if (newCount > 10) {
            FUN_142596240(self, newCount);
            FUN_14259a7c0(self, value);
            self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
            return;
        }
        uint32_t* slot = (uint32_t*)((uint8_t*)self + 0x1c + newCount * 4);
        if (slot != nullptr) {
            *slot = *(uint32_t*)value;
        }
        ++self->count;
        return;
    }
    FUN_14259a7c0(self, value);
    self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
}
}   // namespace f4m_14259a5f0

// @f4 0x14259a670
namespace f4m_14259a670 {
struct InlineIntVector {
    int* heapBegin;
    int* heapEnd;
    int* heapCapacityEnd;
    size_t inlineSize;
    int inlineValues[10];

    void FUN_142596240(size_t capacity);
    void FUN_14259a850(const int& value);
    void PushBack(const int& value);
};

// src: reasoned name from inline insertion and fallback to heap storage.
void InlineIntVector::PushBack(const int& value) {
    if (heapBegin == heapEnd) {
        size_t newSize = inlineSize + 1;
        if (newSize > 10) {
            FUN_142596240(newSize);
            FUN_14259a850(value);
            inlineSize = heapEnd - heapBegin;
        } else {
            new (inlineValues + newSize - 1) int(value);
            ++inlineSize;
        }
    } else {
        FUN_14259a850(value);
        inlineSize = heapEnd - heapBegin;
    }
}
}   // namespace f4m_14259a670

// @f4 0x14259a6f0
namespace f4m_14259a6f0 {
// The Bethesda.net client's fixed-capacity string.  src: PC_PDB_2019 (class names)
namespace bnet {
    namespace _impl {
        template <class T>
        class StdAllocator {
        public:
            template <class U, class Arg>
            void construct(U* p, Arg&& a_arg)
            {
                ::new (static_cast<void*>(p)) U(std::forward<Arg>(a_arg));
            }
        };

        namespace _detail {
            template <class Char, int Capacity, int A, int B, class Allocator>
            class FixedString {
            public:
                FixedString(FixedString&& a_rhs);

                uint8_t unk00[0x60];
            };
        }

        template <int Capacity, int A, int B, class Allocator>
        class FixedString : public _detail::FixedString<char, Capacity, A, B, Allocator> {
        public:
            typedef _detail::FixedString<char, Capacity, A, B, Allocator> Base;

            FixedString(FixedString&& a_rhs) : Base(std::move(static_cast<Base&>(a_rhs))) {}
        };
    }
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > ModString;

// std::vector<ModString, StdAllocator<ModString> > (first, last, end of storage).  src: PC_PDB_2019 (class name)
class ModStringVector {
public:
    // The allocator wrapper's construct, which forwards to the allocator's (std::_Wrap_alloc).
    struct WrapAlloc {
        template <class Arg>
        void construct(ModString* _Ptr, Arg&& _Arg)
        {
            bnet::_impl::StdAllocator<ModString> al;
            al.construct(_Ptr, std::forward<Arg>(_Arg));
        }
    };

    WrapAlloc _Getal() const { return WrapAlloc(); }

    void push_back(ModString&& _Val);

    bool _Inside(const ModString* _Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }

    ModString* _Myfirst;
    ModString* _Mylast;
    ModString* _Myend;
};

// std::vector<ModString>::_Reserve (bound in the shared symbol map)
void FUN_142598d60(ModStringVector* vector, size_t _Count);

// src: PC_PDB_2019 0x14259a6f0 (std::vector<ModString>::push_back(ModString&&))
void ModStringVector::push_back(ModString&& _Val)
{
    if (_Inside(&_Val)) {
        const size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_142598d60(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Myfirst[_Idx]));
        ++_Mylast;
    } else {
        if (_Mylast == _Myend) {
            FUN_142598d60(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Val));
        ++_Mylast;
    }
}
}   // namespace f4m_14259a6f0

// @f4 0x14259a7c0
namespace f4m_14259a7c0 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector14259a7c0 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void FUN_14259a7c0(const uint32_t& value);
};
// vector::_Reserve(count).
void FUN_142598e00(UIntVector14259a7c0* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector14259a7c0::FUN_14259a7c0(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            FUN_142598e00(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            FUN_142598e00(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_14259a7c0

// @f4 0x14259a850
namespace f4m_14259a850 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector14259a850 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void FUN_14259a850(const uint32_t& value);
};
// vector::_Reserve(count).
void FUN_142598e00(UIntVector14259a850* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector14259a850::FUN_14259a850(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            FUN_142598e00(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            FUN_142598e00(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_14259a850

// @f4 0x14259a920
namespace f4m_14259a920 {
struct _14259a920_Item {
    uint8_t data[0x60];
};

extern "C" void __fastcall FUN_142598b60(void* v, size_t n);


struct _14259a920_Vec {
    _14259a920_Item* first;
    _14259a920_Item* last;
    _14259a920_Item* end;

    // src: reasoned name
    void Reserve_14259a920(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _14259a920_Vec::Reserve_14259a920(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x2aaaaaaaaaaaaaaull) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598b60(this, n);
    }
}
}   // namespace f4m_14259a920

// @f4 0x14259a980
namespace f4m_14259a980 {
uint64_t FUN_142598c40();

extern unsigned char DAT_142c67f50[];

uint64_t FUN_14259a980(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2)) >= arg2)) {
        if (!(arg2 <= 0x3fffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return FUN_142598c40();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2));
}
}   // namespace f4m_14259a980

// @f4 0x14259a9c0
namespace f4m_14259a9c0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259a9c0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259a9c0

// @f4 0x14259aa00
namespace f4m_14259aa00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259aa00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aa00

// @f4 0x14259aa40
namespace f4m_14259aa40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259aa40(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aa40

// @f4 0x14259aa80
namespace f4m_14259aa80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259aa80(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aa80

// @f4 0x14259aac0
namespace f4m_14259aac0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259aac0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aac0

// @f4 0x14259ab00
namespace f4m_14259ab00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ab00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ab00

// @f4 0x14259ab40
namespace f4m_14259ab40 {
// FUN_14259ab40: frees the held pointer with its stored release callback, then clears it.
struct ReleaseHandle
{
	void* ptr;                      // 00
	void (*release)(void* ptr);     // 08

	void FUN_14259ab40();
};

void ReleaseHandle::FUN_14259ab40()
{
	if (release)
		release(ptr);
	ptr = 0;
}
}   // namespace f4m_14259ab40

// @f4 0x14259ab80
namespace f4m_14259ab80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ab80(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ab80

// @f4 0x14259abc0
namespace f4m_14259abc0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259abc0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259abc0

// @f4 0x14259ac00
namespace f4m_14259ac00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ac00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ac00

// @f4 0x14259ac40
namespace f4m_14259ac40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ac40(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ac40

// @f4 0x14259ac80
namespace f4m_14259ac80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ac80(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ac80

// @f4 0x14259acc0
namespace f4m_14259acc0 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void FUN_14259acc0();
};

void OwnedResource::FUN_14259acc0()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace f4m_14259acc0

// @f4 0x14259ad00
namespace f4m_14259ad00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ad00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ad00

// @f4 0x14259ad40
namespace f4m_14259ad40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ad40(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ad40

// @f4 0x14259ad80
namespace f4m_14259ad80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ad80(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ad80

// @f4 0x14259adc0
namespace f4m_14259adc0 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void FUN_14259adc0();
};

void OwnedResource::FUN_14259adc0()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace f4m_14259adc0

// @f4 0x14259ae00
namespace f4m_14259ae00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ae00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ae00

// @f4 0x14259ae40
namespace f4m_14259ae40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ae40(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ae40

// @f4 0x14259ae80
namespace f4m_14259ae80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259ae80(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259ae80

// @f4 0x14259aec0
namespace f4m_14259aec0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259aec0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259aec0

// @f4 0x14259af00
namespace f4m_14259af00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259af00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259af00

// @f4 0x14259af40
namespace f4m_14259af40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259af40(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259af40

// @f4 0x14259af80
namespace f4m_14259af80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259af80(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259af80

// @f4 0x14259afc0
namespace f4m_14259afc0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14259afc0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14259afc0
