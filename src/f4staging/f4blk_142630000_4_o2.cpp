// src/f4staging/f4blk_142630000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xutility>
#include <vector>
#include <memory>
#include <stdint.h>

// @f4 0x142634260
namespace f4m_142634260 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_142634260 { uint64_t v[2]; };

struct DynArray_142634260;
extern void FUN_142630670(DynArray_142634260* self, size_t count);
extern void FUN_142630710(DynArray_142634260* self, size_t count);

static inline void Construct_142634260(Elem_142634260* dst, const Elem_142634260& src) { new (dst) Elem_142634260(src); }

struct DynArray_142634260 {
    Elem_142634260* m_first;
    Elem_142634260* m_last;
    Elem_142634260* m_end;
    size_t m_inlineSize;
    Elem_142634260 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142634260::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142630670(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_142634260& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142634260(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142634260(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_142634260

// @f4 0x142634360
namespace f4m_142634360 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142634360();
};

void* DataContainer::FUN_142634360()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142634360

// @f4 0x142634380
namespace f4m_142634380 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142634380(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142634380

// @f4 0x1426343a0
namespace f4m_1426343a0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426343a0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426343a0

// @f4 0x1426343b0
namespace f4m_1426343b0 {
// Answers the block's secondary link.
void* FUN_1426343b0(void** block)
{
    return block[1];
}
}   // namespace f4m_1426343b0

// @f4 0x1426343c0
namespace f4m_1426343c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426343c0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426343c0

// @f4 0x1426343d0
namespace f4m_1426343d0 {
void* FUN_1426343d0(void* value)
{
    return value;
}
}   // namespace f4m_1426343d0

// @f4 0x1426343e0
namespace f4m_1426343e0 {
void* FUN_1426343e0(void* value)
{
    return value;
}
}   // namespace f4m_1426343e0

// @f4 0x1426343f0
namespace f4m_1426343f0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426343f0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426343f0

// @f4 0x142634400
namespace f4m_142634400 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142634400(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142634400

// @f4 0x142634410
namespace f4m_142634410 {
// Always true (a trivial override).
bool FUN_142634410()
{
    return true;
}
}   // namespace f4m_142634410

// @f4 0x142634420
namespace f4m_142634420 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142634420(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142634420

// @f4 0x142634430
namespace f4m_142634430 {
class TESForm {
public:
    bool FUN_142634430();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142634430()
{
    return vtable != unk08;
}
}   // namespace f4m_142634430

// @f4 0x142634440
namespace f4m_142634440 {
extern int __fastcall FUN_14259b6d0(const char* s1, const char* s2);
extern const char DAT_14303b0d0[];
extern const char DAT_14303b0d8[];
extern const char DAT_14303b0e0[];
extern const char DAT_14303b0e8[];
extern const char DAT_14303b0f8[];
extern const char DAT_14303b100[];
extern const char DAT_14303b104[];
extern const char DAT_143055600[];
extern const char DAT_143055610[];
extern const char DAT_143055620[];
extern const char DAT_143055638[];
extern const char DAT_143055648[];

int64_t __fastcall FUN_142634440(char* platformString)  // src: PDB 1.10.155 (bnet::PlatformStringToEnum)
{
    
    if (FUN_14259b6d0(platformString, DAT_143055600) == 0)  // "GOOGLEPLAY"
        return 0;
    if (FUN_14259b6d0(platformString, DAT_143055610) == 0)  // "XBOXLIVE"
        return 1;
    if (FUN_14259b6d0(platformString, DAT_143055620) == 0)  // "PLAYSTATIONNETWORK"
        return 2;
    if (FUN_14259b6d0(platformString, DAT_14303b0d0) == 0)  // "WINDOWS"
        return 3;
    if (FUN_14259b6d0(platformString, DAT_143055638) == 0)  // "APPLEGAMECENTER"
        return 4;
    if (FUN_14259b6d0(platformString, DAT_14303b0d8) == 0)  // "LINUX"
        return 5;
    if (FUN_14259b6d0(platformString, DAT_14303b0e0) == 0)  // "BNET"
        return 6;
    if (FUN_14259b6d0(platformString, DAT_14303b0e8) == 0)  // "NINTENDONETWORK"
        return 7;
    if (FUN_14259b6d0(platformString, DAT_14303b0f8) == 0)  // "ANDROID"
        return 0;
    if (FUN_14259b6d0(platformString, DAT_14303b100) == 0)  // "XB1"
        return 1;
    if (FUN_14259b6d0(platformString, DAT_14303b104) == 0)  // "PS4"
        return 2;
    if (FUN_14259b6d0(platformString, DAT_14303b0d0) == 0)  // "WINDOWS"
        return 3;
    int result = FUN_14259b6d0(platformString, DAT_143055648) == 0 ? 4 : 8;  // "IOS"
    return result;
}
}   // namespace f4m_142634440

// @f4 0x1426345c0
namespace f4m_1426345c0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426345c0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426345c0

// @f4 0x1426345f0
namespace f4m_1426345f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426345f0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426345f0

// @f4 0x142634600
namespace f4m_142634600 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426336e0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142634600(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426336e0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142634600

// @f4 0x142634640
namespace f4m_142634640 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142634640(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142634640

// @f4 0x1426347a0
namespace f4m_1426347a0 {
void FUN_1426347a0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426347a0

// @f4 0x1426347b0
namespace f4m_1426347b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426347b0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426347b0

// @f4 0x1426347c0
namespace f4m_1426347c0 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426347c0(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426347c0

// @f4 0x1426347d0
namespace f4m_1426347d0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426347d0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426347d0

// @f4 0x1426347e0
namespace f4m_1426347e0 {
struct FUN_1426347e0_Target
{
    void* ptr00;
    void* ptr08;
    uintptr_t unk10;
};

extern "C" int64_t FUN_1426347e0(FUN_1426347e0_Target* self)
{
    void* ptr00 = self->ptr00;
    void* ptr08 = self->ptr08;

    if (ptr00 != ptr08)
    {
        int64_t res = static_cast<int64_t>(self->unk10 - reinterpret_cast<uintptr_t>(ptr00));
        return res >> 4;
    }

    return 8;
}
}   // namespace f4m_1426347e0

// @f4 0x142634800
namespace f4m_142634800 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_142634800(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_142634800

// @f4 0x142634820
namespace f4m_142634820 {
// Reasoned: an allocator's construct for 32-bit values (zero; the storage may be NULL).
struct FUN_142634820_Allocator
{
    void FUN_142634820(uint32_t* storage);
};

void FUN_142634820_Allocator::FUN_142634820(uint32_t* storage)
{
    if (storage)
        *storage = 0;
}
}   // namespace f4m_142634820

// @f4 0x142634830
namespace f4m_142634830 {
__int64 FUN_142634830(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142634830

// @f4 0x142634840
namespace f4m_142634840 {
struct Entry_1426b2b00 {
    char data[0x10];
};
struct Object_1426b2b00 {
    Entry_1426b2b00* begin;      // 00
    Entry_1426b2b00* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry_1426b2b00 inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry_1426b2b00* FUN_142634840(Object_1426b2b00* object)
{
    Entry_1426b2b00* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace f4m_142634840

// @f4 0x142634870
namespace f4m_142634870 {
struct Object_142634870
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142634870(const Object_142634870* object)
{
    return object->value;
}
}   // namespace f4m_142634870

// @f4 0x142634880
namespace f4m_142634880 {
struct Element {
    uint64_t unk00;
    uint64_t unk08;
};

struct ElementVector {
    Element* first;
    Element* last;
    Element* end;

    void FUN_142630b40(const Element& element);
};

struct ElementList {
    ElementVector heap;
    size_t count;
    Element items[8];

    void FUN_142634260(size_t capacity);
    void FUN_142634880(const Element& element);
};

// Appends an element: into the inline buffer while it fits, otherwise into the heap vector.
void ElementList::FUN_142634880(const Element& element)
{
    if (heap.first != heap.last) {
        heap.FUN_142630b40(element);
        count = heap.last - heap.first;
    } else {
        size_t required = count + 1;
        if (required > 8) {
            FUN_142634260(required);
            heap.FUN_142630b40(element);
            count = heap.last - heap.first;
        } else {
            new (&items[required - 1]) Element(element);
            ++count;
        }
    }
}
}   // namespace f4m_142634880

// @f4 0x142634900
namespace f4m_142634900 {
struct VectorPair
{
    void* key;
    void* value;
};

struct PairVector
{
    VectorPair* first;
    VectorPair* last;
    VectorPair* limit;

    void FUN_142634900(size_t requested);
};

void FUN_142630670(PairVector* vector, size_t capacity);

void PairVector::FUN_142634900(size_t requested)
{
    const size_t threshold = first != last ? limit - first : 8;
    if (requested > threshold && size_t(limit - first) < requested)
    {
        if (requested > size_t(-1) / sizeof(VectorPair))
            std::_Xlength_error("vector<T> too long");
        return FUN_142630670(this, requested);
    }
}
}   // namespace f4m_142634900

// @f4 0x142634960
namespace f4m_142634960 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142634960(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142634960

// @f4 0x1426349a0
namespace f4m_1426349a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426349a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426349a0

// @f4 0x1426349e0
namespace f4m_1426349e0 {
// src: reasoned name from the inline storage and heap range
struct SmallUIntArray {
    uint32_t* heapBegin;
    uint32_t* heapEnd;
    uint32_t* heapCapacityEnd;
    size_t size;
    uint32_t inlineItems[10];

    void Resize(size_t newSize);
};

void FUN_142596240(SmallUIntArray* array, size_t newSize);
void FUN_142634a80(SmallUIntArray* array, size_t newSize);

// src: reasoned name from changing the size and initializing new elements
void SmallUIntArray::Resize(size_t newSize)
{
    if (heapBegin == heapEnd) {
        const size_t oldSize = size;
        if (newSize > oldSize) {
            if (newSize > 10) {
                FUN_142596240(this, newSize);
            } else {
                if (oldSize < newSize) {
                    uint32_t* item = inlineItems + oldSize;
                    size_t remaining = newSize - oldSize;
                    do {
                        new (item) uint32_t();
                        ++item;
                    } while (--remaining != 0);
                }
                size = newSize;
                return;
            }
        } else {
            size = newSize;
            return;
        }
    } else {
        FUN_142634a80(this, newSize);
        size = heapEnd - heapBegin;
        return;
    }

    FUN_142634a80(this, newSize);
    size = heapEnd - heapBegin;
}
}   // namespace f4m_1426349e0

// @f4 0x142634a80
namespace f4m_142634a80 {
namespace bnet
{
enum Platform
{
};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > PlatformVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::Platform> > PlatformAlloc;

void FUN_1426337f0(bnet::Platform* first, size_t count, PlatformAlloc& al, bnet::Platform* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitDefFillN(bnet::Platform* first, size_t count, PlatformAlloc& al, bnet::Platform* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_1426337f0(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct PlatformVector : PlatformVec
{
    void FUN_1425992b0();
    void FUN_142634a80(size_t _Newsize);
};

// src: reasoned (std::vector<bnet::Platform, StdAllocator>::resize with _Tidy FUN_1425992b0 on unwind)
void PlatformVector::FUN_142634a80(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            FUN_1425992b0();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_142634a80

// @f4 0x142634be0
namespace f4m_142634be0 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_142697170
{
    void* first;
    void* last;
    void* end;
    Buffer_142697170() : first(0), last(0), end(0) {}
    ~Buffer_142697170();
};

struct String_142697170
{
    Buffer_142697170 buffer;
    void* extra;
    char flags;
    String_142697170(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        FUN_142594e60(text, length);
    }
    void FUN_142594e60(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_142697170
{
    const char* text;
    unsigned __int64 length;
    String_142697170 FUN_142634be0() const;
};

String_142697170 View_142697170::FUN_142634be0() const
{
    return String_142697170(text, length);
}
}   // namespace f4m_142634be0

// @f4 0x142634c50
namespace f4m_142634c50 {
struct Payload_142634c50 {
    uint64_t first;     
    uint64_t second;    
};

struct Local_142634c50 {
    uint32_t flags;             
    Payload_142634c50 data;     
};

void FUN_142635c60(uint32_t mode, void* destination, Payload_142634c50* data);

void* FUN_142634c50(void* destination, Payload_142634c50* source)
{
    Local_142634c50 local;
    local.data.first = source->first;
    local.flags = 0;
    local.data.second = source->second;
    FUN_142635c60(0, destination, &local.data);
    return destination;
}
}   // namespace f4m_142634c50

// @f4 0x142634ca0
namespace f4m_142634ca0 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142594e60(void* output, const char* bytes, unsigned int count);
size_t FUN_142634f90(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_142634ca0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_142634f90(current - 1, 6, output);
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
        FUN_142594e60(output, &value, 1);
    }
}
}   // namespace f4m_142634ca0

// @f4 0x142634d50
namespace f4m_142634d50 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142634de0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142634d50(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142634de0);
}
}   // namespace f4m_142634d50

// @f4 0x142634d90
namespace f4m_142634d90 {
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

// Stand-in for std::vector<bnet::_impl::FixedString<128,1,1,StdAllocator<char> >, StdAllocator<...> >
// (callee_names): its _Tidy (FUN_142599270) is not in the symbol map, so the real <vector> cannot bind it.
struct FixedStringVector_142634d90
{
    ~FixedStringVector_142634d90() { FUN_142599270(); }
    bool empty() const { return _Myfirst == _Mylast; }
    void FUN_142599c20();       // clear
    void FUN_142599270();       // _Tidy

    void* _Myfirst;             // 0x00
    void* _Mylast;              // 0x08
    void* _Myend;               // 0x10
};

// bnet small-buffer vector of FixedString<128> (0xa0-byte elements): heap std::vector + count +
// inline element storage (same layout idea as bnet::_impl::_detail::FixedString).
struct FixedVector_142634d90
{
    ~FixedVector_142634d90() { clear(); }

    void clear()
    {
        if (m_data.empty())
            FUN_142636160();    // destroys the inline elements
        else
            m_data.FUN_142599c20();
        m_size = 0;
    }
    void FUN_142636160();

    FixedStringVector_142634d90 m_data;     // 0x00
    size_t m_size;                          // 0x18
    char m_buffer[0xa0];                    // 0x20
};

void FUN_142634d90(FixedVector_142634d90* p)
{
    if (p)
    {
        p->~FixedVector_142634d90();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142634d90

// @f4 0x142634de0
namespace f4m_142634de0 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void FUN_142599270(void* v); // std::vector::~vector

struct Vector_142634de0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142599c20(); // std::vector::clear
    ~Vector_142634de0() { FUN_142599270(this); }
};

struct Obj_142634de0
{
    Vector_142634de0 items;
    unsigned __int64 count;
    ~Obj_142634de0();
};

void FUN_142636160(Obj_142634de0* self);

inline Obj_142634de0::~Obj_142634de0()
{
    if (items.empty())
        FUN_142636160(this);
    else
        items.FUN_142599c20();
    count = 0;
}

void FUN_142634de0(Obj_142634de0* p)
{
    if (p)
    {
        p->~Obj_142634de0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142634de0

// @f4 0x142634e30
namespace f4m_142634e30 {
// The allocation hook this code uses.
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction DAT_1465a34b8;

// The header of a 0x520-byte block; it starts out cleared.
struct LargeBlock {
    LargeBlock() : unk00(0), unk08(0), unk10(0), unk18(0) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Allocates a 0x520-byte block from the hook and clears its header.
LargeBlock* FUN_142634e30() {
    return new (DAT_1465a34b8(0x520)) LargeBlock;
}
}   // namespace f4m_142634e30

// @f4 0x142634ea0
namespace f4m_142634ea0 {
class Object_142634ea0;
void FUN_1426356c0(Object_142634ea0* self);

class Object_142634ea0
{
public:
    Object_142634ea0() { FUN_1426356c0(this); }
};

Object_142634ea0* FUN_142634ea0(void* memory, void* unused)
{
    return new (memory) Object_142634ea0;
}
}   // namespace f4m_142634ea0

// @f4 0x142634ee0
namespace f4m_142634ee0 {
struct MovePair_142634ee0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142634ee0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142634ee0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142634ee0 pair;

    void FUN_142634ee0(MovePair_142634ee0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142634ee0::FUN_142634ee0(MovePair_142634ee0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142634ee0

// @f4 0x142634f30
namespace f4m_142634f30 {
namespace bnet {

class BaseTarget_142634f30 {};
class DerivedSource_142634f30 : public BaseTarget_142634f30 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142634f30> FUN_142634f30(
    bnet::UniquePtr<bnet::DerivedSource_142634f30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142634f30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142634f30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142634f30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142634f30>(static_cast<bnet::BaseTarget_142634f30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142634f30

// @f4 0x142634f60
namespace f4m_142634f60 {
extern const char DAT_1425fbb30[];
void FUN_142634f30(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142634f60(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142634f30(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142634f60

// @f4 0x142634f90
namespace f4m_142634f90 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142594e60(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142634f90(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_142594e60(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142594e60(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142594e60(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142594e60(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142634f90
