// src/f4staging/f4blk_1425f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>
#include <vector>

// @f4 0x1425f8000
namespace f4m_1425f8000 {
namespace bnet
{
	namespace _impl
	{
		template <class T>
		class StdAllocator
		{
		};

		namespace _detail
		{
			template <class CharT, size_t N, int A, int B, class Alloc>
			class FixedString
			{
			public:
				FixedString() : uiLength(0) { Buffer[0] = 0; }

				const CharT* data() const { return Buffer; }
				size_t size() const { return uiLength; }

			private:
				void Append(const CharT* apString, size_t auiLength);

			public:
				FixedString& operator=(const FixedString& arString);
				FixedString(const FixedString& arString) : uiLength(0)
				{
					Buffer[0] = 0;
					Append(arString.data(), arString.size());
				}

				CharT* pHeap;
				size_t uiLength;
				CharT Buffer[N];
			};
		}
	}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > BnetString;

// A key and its string value (0x118 bytes).
struct KeyedString
{
	unsigned __int64 uiKey;
	BnetString Value;
};

// A vector of KeyedString that keeps up to three elements inline before moving to the heap.
class KeyedStringSmallVector
{
public:
	void FUN_1425f8000(const KeyedString& arElement);
	void FUN_1425f83b0(const KeyedString& arElement);
	void FUN_1425f3ce0(size_t auiCount);

	KeyedString* pBegin;
	KeyedString* pEnd;
	KeyedString* pCapacityEnd;
	size_t uiSize;
	KeyedString Inline[3];
};

void KeyedStringSmallVector::FUN_1425f8000(const KeyedString& arElement)
{
	if (pBegin != pEnd)
	{
		FUN_1425f83b0(arElement);
		uiSize = pEnd - pBegin;
	}
	else
	{
		const size_t newSize = uiSize + 1;
		if (newSize > 3)
		{
			FUN_1425f3ce0(newSize);
			FUN_1425f83b0(arElement);
			uiSize = pEnd - pBegin;
		}
		else
		{
			KeyedString* pSlot = &Inline[newSize - 1];
			new (pSlot) KeyedString(arElement);
			++uiSize;
		}
	}
}
}   // namespace f4m_1425f8000

// @f4 0x1425f80e0
namespace f4m_1425f80e0 {
extern void FUN_1425f3d80(void* self, uint64_t newCap);
extern void FUN_1425f8540(void* self, const uint64_t* val);

void FUN_1425f80e0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x4) {
            FUN_1425f3d80(self, nextCount);
            FUN_1425f8540(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1425f8540(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1425f80e0

// @f4 0x1425f8160
namespace f4m_1425f8160 {
extern void FUN_1425f6a00(void* self, uint32_t count);

// A growable array of pointer-sized elements, with a write cursor.
struct ElementStack {
    uint64_t* begin; // +0
    uint64_t* write; // +8
    uint64_t* end;   // +0x10
};

// Inserts an element at the write cursor.  When ptr points inside the live
// portion of the array the existing element at that index is copied, otherwise
// the value at ptr is taken.
void FUN_1425f8160(ElementStack* self, uint64_t* ptr)
{
    uint64_t* write = self->write;
    if (ptr >= write || self->begin > ptr) {
        if (write == self->end)
            FUN_1425f6a00(self, 1);
        if (self->write)
            *self->write = *ptr;
        self->write++;
    } else {
        uint64_t index = ptr - self->begin;
        if (write == self->end)
            FUN_1425f6a00(self, 1);
        if (self->write)
            *self->write = self->begin[index];
        self->write++;
    }
}
}   // namespace f4m_1425f8160

// @f4 0x1425f81f0
namespace f4m_1425f81f0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_1425f6a00(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_1425f81f0(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_1425f6a00(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_1425f6a00(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1425f81f0

// @f4 0x1425f8280
namespace f4m_1425f8280 {
extern "C" void FUN_1425f6a90(void* self, int32_t flag);

struct Container_1425ed3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1425f8280(Container_1425ed3c0* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            FUN_1425f6a90(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            FUN_1425f6a90(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}
}   // namespace f4m_1425f8280

// @f4 0x1425f8310
namespace f4m_1425f8310 {
struct VectorEntry
{
    uint8_t storage[0x118];
};

struct EntryVector
{
    VectorEntry* first;
    VectorEntry* last;
    VectorEntry* endOfStorage;

    void FUN_1425f8310(const VectorEntry& value);
};

void FUN_1425f6b20(EntryVector* vector, size_t extraEntries);
void FUN_1425eeb50(VectorEntry* destination, const VectorEntry& source);

void EntryVector::FUN_1425f8310(const VectorEntry& value)
{
    const VectorEntry* source = &value;
    if (source < last && first <= source)
    {
        const size_t index = source - first;
        if (last == endOfStorage)
        {
            FUN_1425f6b20(this, 1);
        }
        FUN_1425eeb50(last, first[index]);
        ++last;
    }
    else
    {
        if (last == endOfStorage)
        {
            FUN_1425f6b20(this, 1);
        }
        FUN_1425eeb50(last, value);
        ++last;
    }
}
}   // namespace f4m_1425f8310

// @f4 0x1425f83b0
namespace f4m_1425f83b0 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Expand, bool Terminate, class Alloc> class FixedString;
template<class C, size_t N, class Alloc>
class FixedString<C,N,false,false,Alloc> {
    unsigned long long field0;
    size_t length;
    C text[N];
    void Append(const C* source, size_t count);
public:
    FixedString(const FixedString& source) : length(0) {
        text[0] = 0;
        Append(source.text, source.length);
    }
};
}
}}
namespace bnet {
struct BNetErrorResult {
    unsigned long long field0;
    _impl::_detail::FixedString<char,256,false,false,_impl::StdAllocator<char> > message;
};
}
typedef bnet::BNetErrorResult Element;
static_assert(sizeof(Element) == 0x118, "error result stride");
class bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void _Reserve(size_t extra);
    void FUN_1425f83b0(const Element& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector::FUN_1425f83b0(const Element& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, first[index]);
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, entry);
    }
    ++last;
}
}   // namespace f4m_1425f83b0

// @f4 0x1425f84b0
namespace f4m_1425f84b0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_1425f6bc0(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_1425f84b0(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_1425f6bc0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_1425f6bc0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1425f84b0

// @f4 0x1425f8540
namespace f4m_1425f8540 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_1425f6bc0(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_1425f8540(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_1425f6bc0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_1425f6bc0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1425f8540

// @f4 0x1425f85d0
namespace f4m_1425f85d0 {
struct _1425f85d0_Item {
    uint8_t data[0x4];
};

extern "C" void __fastcall FUN_1425c2090(void* v, size_t n);

struct _1425f85d0_Vec {
    _1425f85d0_Item* first;
    _1425f85d0_Item* last;
    _1425f85d0_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x3fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_1425c2090(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 4;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1425f85d0_Helper {
    // src: reasoned name
    static void EnsureVecCap_1425f85d0(_1425f85d0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1425f85d0_Helper::EnsureVecCap_1425f85d0(_1425f85d0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1425f85d0

// @f4 0x1425f8630
namespace f4m_1425f8630 {
struct _1425f8630_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall FUN_1425f6940(void* v, size_t n);

struct _1425f8630_Vec {
    _1425f8630_Item* first;
    _1425f8630_Item* last;
    _1425f8630_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_1425f6940(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 4;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1425f8630_Helper {
    // src: reasoned name
    static void EnsureVecCap_1425f8630(_1425f8630_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1425f8630_Helper::EnsureVecCap_1425f8630(_1425f8630_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1425f8630

// @f4 0x1425f8690
namespace f4m_1425f8690 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void FUN_1425f6710(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void FUN_1425f8690(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f6710(vector, count);
    }
}
}   // namespace f4m_1425f8690

// @f4 0x1425f86d0
namespace f4m_1425f86d0 {
struct _1425f86d0_Item {
    uint8_t data[0x118];
};

extern "C" void __fastcall FUN_1425f6880(void* v, size_t n);


struct _1425f86d0_Vec {
    _1425f86d0_Item* first;
    _1425f86d0_Item* last;
    _1425f86d0_Item* end;

    // src: reasoned name
    void Reserve_1425f86d0(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _1425f86d0_Vec::Reserve_1425f86d0(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0xea0ea0ea0ea0eaull) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f6880(this, n);
    }
}
}   // namespace f4m_1425f86d0

// @f4 0x1425f8730
namespace f4m_1425f8730 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void FUN_1425f6940(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void FUN_1425f8730(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425f6940(vector, count);
    }
}
}   // namespace f4m_1425f8730

// @f4 0x1425f8770
namespace f4m_1425f8770 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f8770(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f8770

// @f4 0x1425f87b0
namespace f4m_1425f87b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f87b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f87b0

// @f4 0x1425f87f0
namespace f4m_1425f87f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f87f0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f87f0

// @f4 0x1425f89d0
namespace f4m_1425f89d0 {
// src: reasoned name

extern unsigned char DAT_14304ca90[];

void* FUN_1425f89d0()
{
    return DAT_14304ca90;
}
}   // namespace f4m_1425f89d0

// @f4 0x1425f89e0
namespace f4m_1425f89e0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1425f89e0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1425f89e0

// @f4 0x1425f89f0
namespace f4m_1425f89f0 {
// Does nothing (an empty override or callback).
void FUN_1425f89f0()
{
}
}   // namespace f4m_1425f89f0

// @f4 0x1425f8a00
namespace f4m_1425f8a00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1425f8a00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1425f8a00

// @f4 0x1425f8a10
namespace f4m_1425f8a10 {
struct Arg1;
struct Object;

struct Arg1
{
	int u0;
};

struct Object
{
	unsigned __int64 u0;
};



Object* FUN_1425f8a10(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1425f8a10

// @f4 0x1425f8a20
namespace f4m_1425f8a20 {
// Reasoned: a duration in milliseconds, built from minutes.
struct FUN_1425f8a20_Duration
{
    FUN_1425f8a20_Duration* FUN_1425f8a20(const int32_t& minutes);
    int64_t milliseconds;
};

FUN_1425f8a20_Duration* FUN_1425f8a20_Duration::FUN_1425f8a20(const int32_t& minutes)
{
    milliseconds = (int64_t)minutes * 60000;
    return this;
}
}   // namespace f4m_1425f8a20

// @f4 0x1425f8a40
namespace f4m_1425f8a40 {
struct Object_1425f8a40
{
    Object_1425f8a40& FUN_1425f8a40(const Object_1425f8a40& other);

    void* value; // 0x00
};

// Assignment.
Object_1425f8a40& Object_1425f8a40::FUN_1425f8a40(const Object_1425f8a40& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1425f8a40

// @f4 0x1425f8a50
namespace f4m_1425f8a50 {
extern void* DAT_14304d788[];

struct FUN_1425f8a50_Caller {
    FUN_1425f8a50_Caller(void* callback, void* argument) : callback(callback), argument(argument) { vtable = DAT_14304d788; }

    void** vtable;
    void* callback;
    void* argument;
};

struct FUN_1425f8a50_Handler {
    FUN_1425f8a50_Caller* caller;
    uint64_t reserved;
    uint32_t state;
    void* owner;
};

void* FUN_1425ed840(FUN_1425f8a50_Handler* handler);

extern void* (*DAT_1465a34b8)(size_t size);

// Constructor: allocates a caller bound to the callback and argument, and initialises the handler state.
FUN_1425f8a50_Handler* FUN_1425f8a50(FUN_1425f8a50_Handler* handler, void* callback, void* argument)
{
    handler->caller = new (DAT_1465a34b8(0x18)) FUN_1425f8a50_Caller(callback, argument);
    handler->reserved = 0;
    handler->state = 0;
    handler->owner = FUN_1425ed840(handler);
    return handler;
}
}   // namespace f4m_1425f8a50

// @f4 0x1425f8bd0
namespace f4m_1425f8bd0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425f8df0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425f8bd0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425f8df0);
}
}   // namespace f4m_1425f8bd0

// @f4 0x1425f8c00
namespace f4m_1425f8c00 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304d750[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425f8bd0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425f8c00 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425f8c00 {
    size_t status;
    uint64_t state;
    RespText_1425f8c00<0x208> textBuf;
    RespText_1425f8c00<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425f8c00 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425f8c00 resp;

    CallbackBase_1425f8c00(const CallbackBase_1425f8c00& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425f8c00 : CallbackBase_1425f8c00 {
    DerivedCB_1425f8c00(const CallbackBase_1425f8c00& o)
        : CallbackBase_1425f8c00(o)
    {
        vtbl = DAT_14304d750;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425f8c00 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425f8c00(const CallbackBase_1425f8c00* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425f8c00::CallbackHandle_1425f8c00(const CallbackBase_1425f8c00* src, void* a3, void* a4)
{
    FUN_1425f8bd0(this, new (src, a3, a4, 0) DerivedCB_1425f8c00(*src));
}
}   // namespace f4m_1425f8c00

// @f4 0x1425f8ca0
namespace f4m_1425f8ca0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304d750[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425f8bd0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425f8ca0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1425f8ca0 {
    size_t len;
    char text[0x208];

    HdrBuf_1425f8ca0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1425f8ca0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1425f8ca0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1425f8ca0(const CallbackBase_1425f8ca0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425f8ca0 : CallbackBase_1425f8ca0 {
    HdrBuf_1425f8ca0 headerBuf;

    DerivedCB_1425f8ca0(const CallbackBase_1425f8ca0& o)
        : CallbackBase_1425f8ca0(o)
    {
        vtbl = DAT_14304d750;
    }
};


struct CallbackHandle_1425f8ca0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425f8ca0(const CallbackBase_1425f8ca0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1425f8ca0::CallbackHandle_1425f8ca0(const CallbackBase_1425f8ca0* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_1425f8ca0), src, a3, a4, 0);
    DerivedCB_1425f8ca0* p = mem ? new (mem) DerivedCB_1425f8ca0(*src) : 0;
    FUN_1425f8bd0(this, p);
}
}   // namespace f4m_1425f8ca0

// @f4 0x1425f8d40
namespace f4m_1425f8d40 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425f8e20(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425f8d40(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425f8e20);
}
}   // namespace f4m_1425f8d40

// @f4 0x1425f8d90
namespace f4m_1425f8d90 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425f8d90(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425f8d90

// @f4 0x1425f8dc0
namespace f4m_1425f8dc0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425f8dc0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425f8dc0

// @f4 0x1425f8df0
namespace f4m_1425f8df0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425f8df0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425f8df0

// @f4 0x1425f8e20
namespace f4m_1425f8e20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425f8e20(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425f8e20

// @f4 0x1425f8e50
namespace f4m_1425f8e50 {
extern char DAT_14304d750[];

typedef volatile int32_t vint32;

struct WrapperLayout {
    void* vptr;
    int64_t f08;
    uint8_t f10;
    int64_t f18;
    int64_t f20;
    char pad28[8];
    int64_t f30;
    uint8_t f38;
    char pad39[0x240 - 0x39];
    int64_t f240;
    uint8_t f248;
};

WrapperLayout* FUN_1425f8e50(WrapperLayout* self) {
    uint8_t local[16];
    vint32* pl = (vint32*)(void*)local;
    *pl = 0;
    self->f08 = -1;
    self->f10 = 0;
    self->f18 = 0;
    int64_t* pf = &self->f20; *pf = -1;
    self->f30 = 0;
    self->f38 = 0;
    self->f240 = 0;
    self->f248 = 0;
    self->vptr = DAT_14304d750;
    return self;
}
}   // namespace f4m_1425f8e50

// @f4 0x1425f8ea0
namespace f4m_1425f8ea0 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304d750[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_ede56f28 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_ede56f28(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_14304d750;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_ede56f28* CreateHttpResponseWrapper_ede56f28(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_ede56f28(*callback);
}
}   // namespace f4m_1425f8ea0

// @f4 0x1425f8f10
namespace f4m_1425f8f10 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_14304d750[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_14304d750; }

    ResponseCallbackWrapper* FUN_1425f8f10() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_1425f8f10() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1425f8f10

// @f4 0x1425f8f90
namespace f4m_1425f8f90 {
extern void* (*DAT_1465a34b8)(size_t size);

inline void* operator new(size_t, void* where) { return where; }

namespace bnet {

class InternalBNet;

class __declspec(novtable) CallerBase {
public:
    virtual void Invoke() = 0;
};

template <class Function, class Argument>
class Caller : public CallerBase {
public:
    Caller(Function function, Argument argument) : function(function), argument(argument) {}
    virtual void Invoke() { function(argument); }

    Function function;
    Argument argument;
};

}

typedef void (*BNetCallback)(bnet::InternalBNet*);

// Allocates a deferred call of callback(argument).
bnet::CallerBase* FUN_1425f8f90(BNetCallback* callback, bnet::InternalBNet** argument) {
    void* memory = DAT_1465a34b8(0x18);
    return new (memory) bnet::Caller<BNetCallback, bnet::InternalBNet*>(*callback, *argument);
}
}   // namespace f4m_1425f8f90

// @f4 0x1425f8fe0
namespace f4m_1425f8fe0 {
extern "C" void* (*DAT_1465a34b8)(size_t);

namespace bnet {
class UserProcessor {
public:
    unsigned char data[0x1b8];
    UserProcessor(void* user, void* const* err);
};
}

bnet::UserProcessor* FUN_1425f8fe0(void** user, void* const* err) {
    void* mem = DAT_1465a34b8(sizeof(bnet::UserProcessor));
    return ::new (mem) bnet::UserProcessor(*user, err);
}
}   // namespace f4m_1425f8fe0
