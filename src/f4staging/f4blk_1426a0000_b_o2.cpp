// src/f4staging/f4blk_1426a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <type_traits>
#include <stdint.h>
#include <algorithm>

// @f4 0x1426ab060
namespace f4m_1426ab060 {
// The map's stand-in name for this vector's element: a 0x710-byte record copied by its constructor.
class RequestRecord {
public:
    RequestRecord(const RequestRecord& arOther);

    unsigned char acData[0x710];
};

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

struct _Nonscalar_ptr_iterator_tag_1426ab060 {
};

// std::_Ptr_cat as Visual C++ 2012 writes it: the tag is returned without being initialized.
inline _Nonscalar_ptr_iterator_tag_1426ab060 _Ptr_cat_1426ab060(RequestRecord*, RequestRecord*) {
    _Nonscalar_ptr_iterator_tag_1426ab060 kCat;
    return kCat;
}

// std::_Destroy_range<StdAllocator<RequestRecord> > (first, last, allocator, iterator tag), out of line.
void FUN_142621370(RequestRecord* apFirst, RequestRecord* apLast, bnet::_impl::StdAllocator<RequestRecord>& arAlloc,
                   _Nonscalar_ptr_iterator_tag_1426ab060);

// The heap part: Visual C++ 2012's vector of the records.
struct RecordVector_1426ab060 {
    // vector::clear() as Visual C++ 2012 writes it: destroy the elements, then forget them.
    void clear() {
        bnet::_impl::StdAllocator<RequestRecord> kAlloc;
        FUN_142621370(pFirst, pLast, kAlloc, _Ptr_cat_1426ab060(pFirst, pLast));
        pLast = pFirst;
    }
    bool empty() const { return pFirst == pLast; }

    RequestRecord* pFirst;
    RequestRecord* pLast;
    RequestRecord* pEnd;
};

struct Handle;
Handle* MoveAssignHandle(Handle* apTarget, Handle* apSource);   // the map's name for the vector's move assignment

// bnet::_impl::FixedVector<RequestRecord, 7, ...>: seven records in place, then the heap vector.
class RecordFixedVector_1426ab060 {
public:
    RecordFixedVector_1426ab060& operator=(RecordFixedVector_1426ab060&& arOther);

    void clear() {
        if (kDynamic.empty())
            FUN_142623790();
        else
            kDynamic.clear();
        uiSize = 0;
    }

private:
    void FUN_142623790();   // ClearStaticBuffer
    RequestRecord* GetStatic() { return reinterpret_cast<RequestRecord*>(acStatic); }

    RecordVector_1426ab060 kDynamic;              // 0x00
    unsigned __int64 uiSize;                      // 0x18
    unsigned char acStatic[7 * sizeof(RequestRecord)];  // 0x20
};

// src: reasoned name 0x1426ab060: FixedVector's move assignment for the map's RequestRecord (it calls the map's
// RequestRecord copy constructor and MoveAssignHandle).
RecordFixedVector_1426ab060& RecordFixedVector_1426ab060::operator=(RecordFixedVector_1426ab060&& arOther) {
    clear();
    if (arOther.kDynamic.empty()) {
        for (unsigned __int64 i = 0; i < arOther.uiSize; ++i)
            ::new (&GetStatic()[i]) RequestRecord(arOther.GetStatic()[i]);
        uiSize = arOther.uiSize;
        arOther.clear();
    } else {
        MoveAssignHandle(reinterpret_cast<Handle*>(this), reinterpret_cast<Handle*>(&arOther));
        uiSize = arOther.uiSize;
        arOther.uiSize = 0;
    }
    return *this;
}
}   // namespace f4m_1426ab060

// @f4 0x1426ab180
namespace f4m_1426ab180 {
// Layout of a bnet fixed string (heap vector, length, inline text), as read
// by its Append calls in the item copy constructor at 0x1426aa150.
template<int N>
struct FixedText_1426ab180
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[N];   // inline text buffer of the string
};

// A bnet record of 0x330 bytes. Its real class name is not known. Layout from
// its copy constructor (0x1426aa150) and destructor (0x142622cb0).
struct Item_1426ab180
{
    Item_1426ab180(const Item_1426ab180& arSource);

    FixedText_1426ab180<10> kText00;     // meaning unknown
    int iUnknown30;                      // meaning unknown
    FixedText_1426ab180<32> kText38;     // meaning unknown
    FixedText_1426ab180<512> kText78;    // meaning unknown
    int iUnknown298;                     // meaning unknown
    FixedText_1426ab180<40> kText2A0;    // meaning unknown
    FixedText_1426ab180<40> kText2E8;    // meaning unknown
};

void FUN_1426aa150(Item_1426ab180* apItem, const Item_1426ab180* apSource);   // item copy constructor
void FUN_142622cb0(Item_1426ab180* apItem);                                   // item destructor

inline Item_1426ab180::Item_1426ab180(const Item_1426ab180& arSource)
{
    FUN_1426aa150(this, &arSource);
}

// bnet::_impl::FixedVector<Item, N, true, StdAllocator<Item> >: a heap vector
// (pFirst, pLast, pEnd), the item count, then inline storage for N items.
struct ItemVector_1426ab180
{
    ItemVector_1426ab180& operator=(ItemVector_1426ab180&& arSource);

    bool UsesHeap() const { return pFirst != pLast; }
    Item_1426ab180* Local() { return reinterpret_cast<Item_1426ab180*>(aStorage); }

    Item_1426ab180* pFirst;
    Item_1426ab180* pLast;
    Item_1426ab180* pEnd;
    uint64_t uiSize;
    char aStorage[sizeof(Item_1426ab180)];   // inline item storage (the real item count is not known)
};

void FUN_1426244b0(ItemVector_1426ab180* apVector);   // clear: destroy all items, count = 0
void FUN_142624240(ItemVector_1426ab180* apVector);   // free the heap vector buffer

// src: reasoned name 0x1426ab180 (move assignment of a bnet FixedVector of 0x330-byte items)
ItemVector_1426ab180& ItemVector_1426ab180::operator=(ItemVector_1426ab180&& arSource)
{
    FUN_1426244b0(this);
    if (!arSource.UsesHeap())
    {
        for (uint64_t i = 0; i < arSource.uiSize; ++i)
            new (Local() + i) Item_1426ab180(arSource.Local()[i]);
        uiSize = arSource.uiSize;
        if (!arSource.UsesHeap())
        {
            for (uint64_t i = 0; i < arSource.uiSize; ++i)
                FUN_142622cb0(arSource.Local() + i);
        }
        else
        {
            Item_1426ab180* pItemsEnd = arSource.pLast;
            for (Item_1426ab180* pItem = arSource.pFirst; pItem != pItemsEnd; ++pItem)
                if (pItem)
                    FUN_142622cb0(pItem);
            arSource.pLast = arSource.pFirst;
        }
    }
    else
    {
        if (this != &arSource)
        {
            FUN_142624240(this);
            pFirst = arSource.pFirst;
            pLast = arSource.pLast;
            pEnd = arSource.pEnd;
            arSource.pFirst = 0;
            arSource.pLast = 0;
            arSource.pEnd = 0;
        }
        uiSize = arSource.uiSize;
    }
    arSource.uiSize = 0;
    return *this;
}
}   // namespace f4m_1426ab180

// @f4 0x1426ab2b0
namespace f4m_1426ab2b0 {
// Vector of 32-bit values with an inline buffer; count tracks the values held inline.
struct InlineValueBuffer
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* capacityEnd;
    size_t count;        // 0x18
    uint32_t local[8];   // 0x20

    void clear()
    {
        if (first != last)
            last = first;
        count = 0;
    }

    void FUN_1426ab820(InlineValueBuffer& other);
    InlineValueBuffer& FUN_1426ab2b0(InlineValueBuffer& other);
};

// Move assignment: copies inline values across, or takes over the other buffer's heap storage.
InlineValueBuffer& InlineValueBuffer::FUN_1426ab2b0(InlineValueBuffer& other)
{
    clear();
    if (other.first == other.last)
    {
        for (size_t i = 0; i < other.count; ++i)
            new (&local[i]) uint32_t(other.local[i]);
        count = other.count;
        other.clear();
    }
    else
    {
        FUN_1426ab820(other);
        count = other.count;
        other.count = 0;
    }
    return *this;
}
}   // namespace f4m_1426ab2b0

// @f4 0x1426ab350
namespace f4m_1426ab350 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_1425991b0(Value* object);

Value* FUN_1426ab350(Value* object, Value* source)
{
    if (object != source)
    {
        FUN_1425991b0(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab350

// @f4 0x1426ab3a0
namespace f4m_1426ab3a0 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_142599230(Value* object);

Value* FUN_1426ab3a0(Value* object, Value* source)
{
    if (object != source)
    {
        FUN_142599230(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab3a0

// @f4 0x1426ab3f0
namespace f4m_1426ab3f0 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_142599270(Value* object);

Value* FUN_1426ab3f0(Value* object, Value* source)
{
    if (object != source)
    {
        FUN_142599270(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab3f0

// @f4 0x1426ab440
namespace f4m_1426ab440 {
struct Entry;

struct EntryAllocator
{
};

void FUN_142621120(Entry* begin, Entry* end, EntryAllocator& allocator, EntryAllocator policy);
extern void (*DAT_1465a34c0)(void* memory);

struct EntryVector
{
    Entry* begin;
    Entry* end;
    Entry* capacity;

    void Release()
    {
        if (begin)
        {
            EntryAllocator allocator;
            FUN_142621120(begin, end, allocator, allocator);
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    EntryVector& FUN_1426ab440(EntryVector&& source);
};

EntryVector& EntryVector::FUN_1426ab440(EntryVector&& source)
{
    if (this != &source)
    {
        Release();
        begin = source.begin;
        end = source.end;
        capacity = source.capacity;
        source.begin = 0;
        source.end = 0;
        source.capacity = 0;
    }
    return *this;
}
}   // namespace f4m_1426ab440

// @f4 0x1426ab4c0
namespace f4m_1426ab4c0 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_1426240b0(Value* object);

Value* FUN_1426ab4c0(Value* object, Value* source)
{
    if (object != source)
    {
        FUN_1426240b0(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1426ab4c0

// @f4 0x1426ab510
namespace f4m_1426ab510 {
// src: PDB 1.10.155
namespace bnet {
class MediaImageFile {
    // Only the element size and alignment are needed for vector arithmetic.
    std::aligned_storage<376, 8>::type storage;
};

namespace _impl {
template <class T> class StdAllocator {};
}
}

namespace std {
template <class T, class Allocator> class vector;
}

typedef bnet::MediaImageFile Image;
typedef bnet::_impl::StdAllocator<Image> ImageAllocator;
typedef std::vector<Image, ImageAllocator> ImageVector;

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
void FUN_1426240b0(ImageVector* self);
void FUN_142624590(ImageVector* self);
void FUN_142623e20(ImageVector* self, Image* first, Image* last);
Image* FUN_1426a2a00(Image* first, Image* last, Image* dst, ImageAllocator tag) throw(...);
Image* FUN_1426a6270(Image* first, Image* last, Image* dst, ImageAllocator* alloc, ImageAllocator tag) throw(...);
bool FUN_1426b0f70(ImageVector* self, size_t count) throw(...);
}

namespace std {
template <> class vector<Image, ImageAllocator> {
    Image* first;
    Image* last;
    Image* end;

public:
    ImageVector& operator=(const ImageVector& rhs);
};
}

// Copy-assigns a vector of 0x178-byte elements, reusing capacity or reallocating when needed.
// src: PDB 1.10.155
ImageVector& ImageVector::operator=(const ImageVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            FUN_142624590(this);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            ImageAllocator tag;
            Image* ptr = FUN_1426a2a00(rhs.first, rhs.last, first, tag);
            FUN_142623e20(this, ptr, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            ImageAllocator tag;
            Image* mid = rhs.first + (last - first);
            FUN_1426a2a00(rhs.first, mid, first, tag);
            last = FUN_1426a6270(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                FUN_142623e20(this, first, last);
                DAT_1465a34c0(first);
            }
            if (FUN_1426b0f70(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    ImageAllocator tag;
                    ImageAllocator alloc;
                    last = FUN_1426a6270(rhs.first, rhs.last, first, &alloc, tag);
                } catch (...) {
                    FUN_1426240b0(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1426ab510

// @f4 0x1426ab6d0
namespace f4m_1426ab6d0 {
uint64_t FUN_142623e80(uint64_t, uint64_t, uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t FUN_1426ab6d0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == arg2)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value211 == 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            FUN_142623e80(arg1, value211, value361);
            const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1);
            DAT_1465a34c0(value451);
            *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        }
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1) = value651;
        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value711;
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value791;
        *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x10) = static_cast<uint64_t>(0);
    }
    return arg1;
}
}   // namespace f4m_1426ab6d0

// @f4 0x1426ab750
namespace f4m_1426ab750 {
// src: reasoned name - move assignment of a three-pointer refcounted handle
extern void (*DAT_1465a34c0)(void*);
void FUN_142621370(void*, void*, void*, uint8_t);

struct Handle
{
    void* a;   // 0x00
    void* b;   // 0x08
    void* c;   // 0x10
};

Handle* MoveAssignHandle(Handle* self, Handle* other)
{
    if (self != other)
    {
        void* p = self->a;
        if (p)
        {
            uint8_t flag;
            uint8_t* pf = &flag;
            FUN_142621370(self->a, self->b, pf, *pf);
            DAT_1465a34c0(self->a);
            self->a = 0; self->b = 0; self->c = 0;
        }
        self->a = other->a; self->b = other->b; self->c = other->c;
        other->a = 0; other->b = 0; other->c = 0;
    }
    return self;
}
}   // namespace f4m_1426ab750

// @f4 0x1426ab7d0
namespace f4m_1426ab7d0 {
typedef struct {
    __int64 m_first;
    __int64 m_last;
    __int64 m_end;
} VectorLike;

__int64 FUN_142624240(__int64 a1);

__int64 FUN_1426ab7d0(__int64 a1, __int64 a2)
{
    if (a1 != a2)
    {
        FUN_142624240(a1);
        *(unsigned __int64 *)a1 = *(unsigned __int64 *)a2;
        *(unsigned __int64 *)(a1 + 8) = *(unsigned __int64 *)(a2 + 8);
        *(unsigned __int64 *)(a1 + 0x10) = *(unsigned __int64 *)(a2 + 0x10);
        *(unsigned __int64 *)a2 = 0LL;
        *(unsigned __int64 *)(a2 + 8) = 0LL;
        *(unsigned __int64 *)(a2 + 0x10) = 0LL;
    }
    return a1;
}
}   // namespace f4m_1426ab7d0

// @f4 0x1426ab820
namespace f4m_1426ab820 {
struct Buffer
{
    void* data;
    void* end;
    void* capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

Buffer* FUN_1426ab820(Buffer* object, Buffer* source)
{
    if (object != source)
    {
        void* data = object->data;
        if (data != NULL)
        {
            DAT_1465a34c0(data);
            object->data = NULL;
            object->end = NULL;
            object->capacity = NULL;
        }
        object->data = source->data;
        object->end = source->end;
        object->capacity = source->capacity;
        source->data = NULL;
        source->end = NULL;
        source->capacity = NULL;
    }
    return object;
}
}   // namespace f4m_1426ab820

// @f4 0x1426ab890
namespace f4m_1426ab890 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    unsigned char m68;
};

struct Object2
{
    void* m0;
    void* __restrict m8;
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    bool m68;
};

void FUN_1425926e0(Object*, Object2*);
void FUN_1426aad10(void*, void*);
void FUN_1426aca30(Object*, void*, void*);

Object* FUN_1426ab890(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m8)[0] = apArg1->m0;
    void* __restrict value = apArg2->m10;
    Object2* other = apArg2;
    Object* dest = apArg1;
    Object2* src = apArg2;
    if (value != (&other->m0)[0])
    {
        FUN_1425926e0(dest, src);
        apArg1->m18 = (&apArg2->m18)[0];
    }
    else
    {
        void* __restrict second = (&apArg2->m20);
        FUN_1426aca30(dest, second, ((apArg2->m18)));
    }
    (&apArg2->m18)[0] = 0;
    (&apArg2->m20)[0] = 0;
    (&apArg2->m8)[0] = apArg2->m0;
    FUN_1426aad10(&apArg1->m68, &apArg2->m68);
    return apArg1;
}
}   // namespace f4m_1426ab890

// @f4 0x1426ab910
namespace f4m_1426ab910 {
struct Move_1426ab910 {
    char* begin; char* cur; char* p10; void* count; char buf[1];
    void Clear() { count = 0; buf[0] = 0; cur = begin; }
};

struct Tail_1426ab910
{
    Move_1426ab910 text;            // 0x00
    char pad21[0x150 - sizeof(Move_1426ab910)];
    int a;                          // 0x150
    uint64_t b;                     // 0x158
    int c;                          // 0x160
    uint64_t d;                     // 0x168
    uint64_t e;                     // 0x170
};

void FUN_1425926e0(Move_1426ab910* self, Move_1426ab910* other);
void FUN_142690f50(Move_1426ab910* self, void* buf, void* count);

Tail_1426ab910* FUN_1426ab910(Tail_1426ab910* self, Tail_1426ab910* other)
{
    self->text.Clear();
    if (other->text.p10 - other->text.begin != 0)
    {
        FUN_1425926e0(&self->text, &other->text);
        self->text.count = other->text.count;
    }
    else
    {
        FUN_142690f50(&self->text, other->text.buf, other->text.count);
    }
    other->text.Clear();
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->d = other->d;
    self->e = other->e;
    return self;
}
}   // namespace f4m_1426ab910

// @f4 0x1426ab9c0
namespace f4m_1426ab9c0 {
struct Str_1426ab9c0 {
    char* begin; char* cur; char* p10; uint64_t count; char buf[1];
    char* Data() { return p10 == begin ? buf : begin; }
};

struct Tail_1426ab9c0
{
    Str_1426ab9c0 text;             // 0x00
    char pad21[0x150 - sizeof(Str_1426ab9c0)];
    int a;                          // 0x150
    uint64_t b;                     // 0x158
    int c;                          // 0x160
    uint64_t d;                     // 0x168
    uint64_t e;                     // 0x170
};

void FUN_142690f50(Str_1426ab9c0* self, char* data, uint64_t count);

Tail_1426ab9c0* FUN_1426ab9c0(Tail_1426ab9c0* self, Tail_1426ab9c0* other)
{
    self->text.count = 0;
    self->text.buf[0] = 0;
    self->text.cur = self->text.begin;
    FUN_142690f50(&self->text, other->text.Data(), other->text.count);
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->d = other->d;
    self->e = other->e;
    return self;
}
}   // namespace f4m_1426ab9c0

// @f4 0x1426aba50
namespace f4m_1426aba50 {
namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator;
	}
}

namespace std
{
	// reduced: only the members these strings use
	template <class T, class A> class vector
	{
	public:
		vector& operator=(vector&& _Right);

		size_t capacity() const { return _Myend - _Myfirst; }
		void clear() { _Mylast = _Myfirst; }

		T* _Myfirst;
		T* _Mylast;
		T* _Myend;
	};
}

// src: reasoned (bnet fixed string whose Append is FUN_1426aca30)
class DynFixedString_1426aca30
{
public:
	DynFixedString_1426aca30& operator=(DynFixedString_1426aca30&& arOther)
	{
		m_uiLength = 0;
		m_acBuffer[0] = 0;
		m_kHeap.clear();
		if (arOther.m_kHeap.capacity() != 0)
		{
			m_kHeap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(arOther.m_kHeap);
			m_uiLength = arOther.m_uiLength;
		}
		else
		{
			FUN_1426aca30(arOther.m_acBuffer, arOther.m_uiLength);
		}
		arOther.m_uiLength = 0;
		arOther.m_acBuffer[0] = 0;
		arOther.m_kHeap.clear();
		return *this;
	}

	void FUN_1426aca30(const char* apText, size_t auiLength);   // Append

	std::vector<char, bnet::_impl::StdAllocator<char> > m_kHeap;   // 00
	uint64_t m_uiLength;                                           // 18
	char m_acBuffer[0x48];                                         // 20
};

// src: reasoned (bnet fixed string whose Append is FUN_142690f50)
class DynFixedString_142690f50
{
public:
	DynFixedString_142690f50& operator=(DynFixedString_142690f50&& arOther)
	{
		m_uiLength = 0;
		m_acBuffer[0] = 0;
		m_kHeap.clear();
		if (arOther.m_kHeap.capacity() != 0)
		{
			m_kHeap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(arOther.m_kHeap);
			m_uiLength = arOther.m_uiLength;
		}
		else
		{
			FUN_142690f50(arOther.m_acBuffer, arOther.m_uiLength);
		}
		arOther.m_uiLength = 0;
		arOther.m_acBuffer[0] = 0;
		arOther.m_kHeap.clear();
		return *this;
	}

	void FUN_142690f50(const char* apText, size_t auiLength);   // Append

	std::vector<char, bnet::_impl::StdAllocator<char> > m_kHeap;   // 00
	uint64_t m_uiLength;                                           // 18
	char m_acBuffer[0x28];                                         // 20
};

// src: reasoned (a bnet record of two fixed strings around a 32-bit value; its move assignment is the target)
struct Record_1426aba50
{
	Record_1426aba50& operator=(Record_1426aba50&& arOther);

	DynFixedString_1426aca30 kFirst;    // 00
	unsigned int uiValue;               // 68
	DynFixedString_142690f50 kSecond;   // 70
};

Record_1426aba50& Record_1426aba50::operator=(Record_1426aba50&& arOther)
{
	kFirst = static_cast<DynFixedString_1426aca30&&>(arOther.kFirst);
	uiValue = arOther.uiValue;
	kSecond = static_cast<DynFixedString_142690f50&&>(arOther.kSecond);
	return *this;
}
}   // namespace f4m_1426aba50

// @f4 0x1426abc10
namespace f4m_1426abc10 {
int FUN_14259b790(const void* a, const void* b, size_t n);

struct Span {
    const void* data;
    size_t count;
    size_t size() const { return count; }
};

bool FUN_1426abc10(const Span* a, const Span* b)
{
    if (a->size() == b->size()) {
        if (FUN_14259b790(a->data, b->data, std::min(a->size(), b->size())) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1426abc10
