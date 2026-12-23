// src/f4staging/f4blk_1426a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <iterator>
#include <utility>
#include <type_traits>
#include <vector>

// @f4 0x1426a6000
namespace f4m_1426a6000 {
struct Tag
{
};
void FUN_1426a6810(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a6000(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a6810(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6000

// @f4 0x1426a6040
namespace f4m_1426a6040 {
struct Tag
{
};
void FUN_1426a68c0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a6040(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a68c0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6040

// @f4 0x1426a6080
namespace f4m_1426a6080 {
struct Tag
{
};
void FUN_1426a6940(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a6080(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a6940(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6080

// @f4 0x1426a60c0
namespace f4m_1426a60c0 {
struct Tag
{
};
void FUN_1426a69a0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a60c0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a69a0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a60c0

// @f4 0x1426a6100
namespace f4m_1426a6100 {
struct Tag
{
};
void FUN_1426a6a00(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a6100(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a6a00(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6100

// @f4 0x1426a6140
namespace f4m_1426a6140 {
struct Tag
{
};
void FUN_1426a6a60(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a6140(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a6a60(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6140

// @f4 0x1426a6180
namespace f4m_1426a6180 {
struct Tag
{
};
void FUN_1426a6ac0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a6180(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a6ac0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a6180

// @f4 0x1426a61c0
namespace f4m_1426a61c0 {
struct Tag
{
};
void FUN_1426a6b70(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a61c0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a6b70(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a61c0

// @f4 0x1426a6270
namespace f4m_1426a6270 {
// Uninitialized move of 0x178-byte elements with exception rollback via FUN_142621880.
// src: reasoned name

struct Elem_1426a6270;
extern void FUN_1426a98b0(Elem_1426a6270* dst, Elem_1426a6270* src);
extern void FUN_142621880(void* alloc, Elem_1426a6270* p);

struct Elem_1426a6270
{
    uint8_t unk00[0x178];
    Elem_1426a6270(Elem_1426a6270& other) { FUN_1426a98b0(this, &other); }
};

struct Alloc_1426a6270
{
    void destroy(Elem_1426a6270* p) { FUN_142621880(this, p); }
};

Elem_1426a6270* UninitMove_1426a6270(Elem_1426a6270* first, Elem_1426a6270* last, Elem_1426a6270* dest, Alloc_1426a6270& alloc)
{
    Elem_1426a6270* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            new (static_cast<void*>(dest)) Elem_1426a6270(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6270

// @f4 0x1426a62e0
namespace f4m_1426a62e0 {
// Uninitialized move of 10-char bnet FixedString elements with exception rollback via FUN_14258ad90.

extern void FUN_14258ad90(void* alloc, void* ptr);

namespace bnet
{
namespace _impl
{

template <typename T>
class StdAllocator
{
public:
    template <typename U>
    void construct(U* ptr, U&& val)
    {
        new (static_cast<void*>(ptr)) U(static_cast<U&&>(val));
    }
    void destroy(T* ptr) { FUN_14258ad90(this, ptr); }
};

namespace _detail
{

template <typename CharT, size_t N, bool B1, bool B2, typename Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > StringItem;

struct MoveIter
{
    StringItem* ptr;
};

StringItem* FUN_1426a62e0(MoveIter first, MoveIter last, StringItem* dest, bnet::_impl::StdAllocator<StringItem>& alloc)
{
    StringItem* next = dest;
    try
    {
        for (; first.ptr != last.ptr; ++dest, ++first.ptr)
        {
            alloc.construct(dest, static_cast<StringItem&&>(*first.ptr));
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a62e0

// @f4 0x1426a6360
namespace f4m_1426a6360 {
// Uninitialized move of 64-byte bnet FixedString elements via std::move_iterator with exception rollback.
// src: reasoned name

extern void FUN_14258ae90(void* alloc, void* elem);

namespace bnet
{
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
        void deallocate(T* p, size_t);
        void destroy(T* p) { FUN_14258ae90(this, p); }
    };

namespace _detail
{
    template <class Char, int N1, int N2, int N3, class Alloc>
    class FixedString
    {
    public:
        char pad[0x60];
        FixedString(FixedString&& other);
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr_1426a6360;
typedef std::move_iterator<FixedStr_1426a6360*> MoveIt_1426a6360;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedStr_1426a6360> > WrapAlloc_1426a6360;

FixedStr_1426a6360* UninitMove_1426a6360(
    MoveIt_1426a6360 first,
    MoveIt_1426a6360 last,
    FixedStr_1426a6360* dest,
    WrapAlloc_1426a6360& alloc,
    std::_Nonscalar_ptr_iterator_tag)
{
    FixedStr_1426a6360* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6360

// @f4 0x1426a63e0
namespace f4m_1426a63e0 {
// Uninitialized move of bnet FixedString elements via std::move_iterator with exception rollback.
// src: reasoned name

extern void FUN_14258af10(void* alloc, void* elem);

namespace bnet
{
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
        void deallocate(T* p, size_t);
        void destroy(T* p) { FUN_14258af10(this, p); }
    };

namespace _detail
{
    template <class Char, int N1, int N2, int N3, class Alloc>
    class FixedString
    {
    public:
        char pad[0xa0];
        FixedString(FixedString&& other);
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr_1426a63e0;
typedef std::move_iterator<FixedStr_1426a63e0*> MoveIt_1426a63e0;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedStr_1426a63e0> > WrapAlloc_1426a63e0;

FixedStr_1426a63e0* UninitMove_1426a63e0(
    MoveIt_1426a63e0 first,
    MoveIt_1426a63e0 last,
    FixedStr_1426a63e0* dest,
    WrapAlloc_1426a63e0& alloc,
    std::_Nonscalar_ptr_iterator_tag)
{
    FixedStr_1426a63e0* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a63e0

// @f4 0x1426a6460
namespace f4m_1426a6460 {
struct FixedString_1426a9130
{
	FixedString_1426a9130(FixedString_1426a9130&& a_other);
	~FixedString_1426a9130();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
};

struct MediaImageBuffer_1426a6460
{
	MediaImageBuffer_1426a6460() : unk00(0), unk08(0), unk10(0) {}
	~MediaImageBuffer_1426a6460();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
};

struct MediaImageData_1426a6460
{
	MediaImageData_1426a6460(const MediaImageData_1426a6460& a_other) : kBuffer(), unk18(0) { FUN_1426aae80(a_other); }
	~MediaImageData_1426a6460();
	MediaImageData_1426a6460& FUN_1426aae80(const MediaImageData_1426a6460& a_other);

	MediaImageBuffer_1426a6460 kBuffer;
	unsigned long long unk18;
};

struct MediaImage_1426a6460
{
	MediaImage_1426a6460(MediaImage_1426a6460&& a_other) :
		unk00(static_cast<FixedString_1426a9130&&>(a_other.unk00)),
		unk68(a_other.unk68)
	{
	}
	~MediaImage_1426a6460();

	FixedString_1426a9130 unk00;
	MediaImageData_1426a6460 unk68;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1A0;
	unsigned long long unk1A8;
	unsigned long long unk1B0;
	unsigned long long unk1B8;
	unsigned long long unk1C0;
	unsigned long long unk1C8;
	unsigned long long unk1D0;
	unsigned long long unk1D8;
	unsigned long long unk1E0;
	unsigned long long unk1E8;
	unsigned long long unk1F0;
	unsigned long long unk1F8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
	unsigned long long unk250;
	unsigned long long unk258;
	unsigned long long unk260;
	unsigned long long unk268;
	unsigned long long unk270;
	unsigned long long unk278;
	unsigned long long unk280;
	unsigned long long unk288;
	unsigned long long unk290;
	unsigned long long unk298;
	unsigned long long unk2A0;
	unsigned long long unk2A8;
	unsigned long long unk2B0;
	unsigned long long unk2B8;
	unsigned long long unk2C0;
	unsigned long long unk2C8;
	unsigned long long unk2D0;
	unsigned long long unk2D8;
	unsigned long long unk2E0;
	unsigned long long unk2E8;
	unsigned long long unk2F0;
	unsigned long long unk2F8;
	unsigned long long unk300;
	unsigned long long unk308;
	unsigned long long unk310;
	unsigned long long unk318;
	unsigned long long unk320;
	unsigned long long unk328;
	unsigned long long unk330;
	unsigned long long unk338;
	unsigned long long unk340;
	unsigned long long unk348;
	unsigned long long unk350;
	unsigned long long unk358;
	unsigned long long unk360;
	unsigned long long unk368;
	unsigned long long unk370;
	unsigned long long unk378;
	unsigned long long unk380;
	unsigned long long unk388;
	unsigned long long unk390;
	unsigned long long unk398;
	unsigned long long unk3A0;
	unsigned long long unk3A8;
	unsigned long long unk3B0;
	unsigned long long unk3B8;
	unsigned long long unk3C0;
	unsigned long long unk3C8;
	unsigned long long unk3D0;
	unsigned long long unk3D8;
	unsigned long long unk3E0;
	unsigned long long unk3E8;
	unsigned long long unk3F0;
	unsigned long long unk3F8;
	unsigned long long unk400;
	unsigned long long unk408;
	unsigned long long unk410;
	unsigned long long unk418;
	unsigned long long unk420;
	unsigned long long unk428;
	unsigned long long unk430;
	unsigned long long unk438;
	unsigned long long unk440;
	unsigned long long unk448;
	unsigned long long unk450;
	unsigned long long unk458;
	unsigned long long unk460;
	unsigned long long unk468;
	unsigned long long unk470;
	unsigned long long unk478;
	unsigned long long unk480;
	unsigned long long unk488;
	unsigned long long unk490;
	unsigned long long unk498;
	unsigned long long unk4A0;
	unsigned long long unk4A8;
	unsigned long long unk4B0;
	unsigned long long unk4B8;
	unsigned long long unk4C0;
	unsigned long long unk4C8;
	unsigned long long unk4D0;
	unsigned long long unk4D8;
	unsigned long long unk4E0;
	unsigned long long unk4E8;
};

extern void FUN_142622740(MediaImage_1426a6460*);

struct MoveIterator_1426a6460
{
	MediaImage_1426a6460* m_current;
	MediaImage_1426a6460& operator*() const { return *m_current; }
	MoveIterator_1426a6460& operator++() { ++m_current; return *this; }
	bool operator!=(const MoveIterator_1426a6460& a_other) const { return m_current != a_other.m_current; }
};

MediaImage_1426a6460* FUN_1426a6460(MoveIterator_1426a6460 first, MoveIterator_1426a6460 last, MediaImage_1426a6460* output, void* a_alloc)
{
	MediaImage_1426a6460* next = output;
	try {
		for (; first != last; ++output, ++first)
			new (output) MediaImage_1426a6460(static_cast<MediaImage_1426a6460&&>(*first));
	} catch (...) {
		for (; next != output; ++next)
			if (next) FUN_142622740(next);
		throw;
	}
	return output;
}
}   // namespace f4m_1426a6460

// @f4 0x1426a6500
namespace f4m_1426a6500 {
// src: reasoned name (VS2012 std::_Uninit_copy through std::move_iterator, i.e. an uninitialized move, for a 0x178-byte
// Bethesda.net record): move-constructs [first, last) into raw storage at dest while a vector grows; on an exception it
// destroys what it built and rethrows.

// Bethesda.net fixed-capacity string (0x150 bytes); its move constructor is not inlined in the game.
struct FixedString_1426a8e00
{
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
    ~FixedString_1426a8e00();

    char* m_begin;        // 00
    char* m_end;          // 08
    char* m_capacity;     // 10
    size_t m_length;      // 18
    char m_local[0x130];  // 20
};

// The record: a string followed by plain values (layout from the member-wise move).
struct Elem_1426a6500
{
    Elem_1426a6500(Elem_1426a6500&& other)
        : m_name(static_cast<FixedString_1426a8e00&&>(other.m_name)),
          m_type(other.m_type),
          m_value(other.m_value),
          m_flags(other.m_flags),
          m_data(other.m_data),
          m_extra(other.m_extra)
    {
    }

    FixedString_1426a8e00 m_name;   // 000
    int m_type;                     // 150
    void* m_value;                  // 158
    int m_flags;                    // 160
    void* m_data;                   // 168
    void* m_extra;                  // 170
};

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
        void destroy(T* p) { extern void FUN_142621880(void*, void*); FUN_142621880(this, p); }
    };
}
}

typedef std::move_iterator<Elem_1426a6500*> MoveIt;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<Elem_1426a6500> > ElemAlloc;

Elem_1426a6500* UninitMove_1426a6500(MoveIt _First, MoveIt _Last, Elem_1426a6500* _Dest, ElemAlloc& _Al,
                              std::_Nonscalar_ptr_iterator_tag)
{
    Elem_1426a6500* _Next = _Dest;
    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, *_First);
    }
    catch (...)
    {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426a6500

// @f4 0x1426a65c0
namespace f4m_1426a65c0 {
struct FixedString_1426a9130
{
	FixedString_1426a9130(FixedString_1426a9130&& a_other);
	~FixedString_1426a9130();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
};

struct FixedString_1426a8e00
{
	FixedString_1426a8e00(FixedString_1426a8e00&& a_other);
	~FixedString_1426a8e00();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
};

struct Value_1426a65c0
{
	Value_1426a65c0(Value_1426a65c0&& a_other) :
		unk00(std::move(a_other.unk00))
	{
	}

	FixedString_1426a8e00 unk00;
};

struct Record_1426a65c0
{
	Record_1426a65c0(Record_1426a65c0&& a_other);

	FixedString_1426a9130 unk00;
	unsigned int unk68;
	Value_1426a65c0 unk70;
};

Record_1426a65c0::Record_1426a65c0(Record_1426a65c0&& a_other) :
	unk00(std::move(a_other.unk00)),
	unk68(a_other.unk68),
	unk70(std::move(a_other.unk70))
{
}

struct Allocator_1426a65c0
{
};

extern void FUN_1426218e0(Allocator_1426a65c0* a_alloc, Record_1426a65c0* a_record);

struct MoveIterator_1426a65c0
{
	Record_1426a65c0* m_current;
	Record_1426a65c0& operator*() const { return *m_current; }
	MoveIterator_1426a65c0& operator++() { ++m_current; return *this; }
	bool operator!=(const MoveIterator_1426a65c0& a_other) const { return m_current != a_other.m_current; }
};

Record_1426a65c0* FUN_1426a65c0(MoveIterator_1426a65c0 first, MoveIterator_1426a65c0 last, Record_1426a65c0* output, Allocator_1426a65c0& a_alloc)
{
	Record_1426a65c0* next = output;
	try {
		for (; first != last; ++output, ++first)
			new (output) Record_1426a65c0(static_cast<Record_1426a65c0&&>(*first));
	} catch (...) {
		for (; next != output; ++next)
			FUN_1426218e0(&a_alloc, next);
		throw;
	}
	return output;
}
}   // namespace f4m_1426a65c0

// @f4 0x1426a6650
namespace f4m_1426a6650 {
// Uninitialized copy of RequestRecord elements from an iterator range with exception rollback.

class RequestRecord
{
public:
    RequestRecord(const RequestRecord& other);
    uint8_t data[0x710];
};

extern void FUN_142622850(RequestRecord* record);

struct RequestRecordIter
{
    RequestRecord* ptr;
    bool operator!=(const RequestRecordIter& other) const { return ptr != other.ptr; }
    RequestRecordIter& operator++() { ++ptr; return *this; }
    RequestRecord& operator*() const { return *ptr; }
};

RequestRecord* FUN_1426a6650(
    RequestRecordIter first,
    RequestRecordIter last,
    RequestRecord* dest,
    void* alloc)
{
    (void)alloc;
    RequestRecord* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            ::new (static_cast<void*>(dest)) RequestRecord(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            if (next)
                FUN_142622850(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6650

// @f4 0x1426a66c0
namespace f4m_1426a66c0 {
// src: PDB 1.10.155
namespace bnet
{
    struct UgcReleaseNote
    {
        UgcReleaseNote(UgcReleaseNote& other);
        ~UgcReleaseNote();

        // Only the element size is needed for iteration.
        std::aligned_storage<0x330, 8>::type storage;
    };

    namespace _impl
    {
        template <class T> class StdAllocator;
    }
}

// src: PDB 1.10.155
typedef std::move_iterator<std::vector<bnet::UgcReleaseNote>::iterator> ReleaseNoteMoveIterator;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::UgcReleaseNote> > ReleaseNoteAllocator;

// src: reasoned from destruction of the successfully constructed range
void FUN_142622cb0(bnet::UgcReleaseNote* note);

// src: PDB 1.10.155 - std::_Uninit_copy
bnet::UgcReleaseNote* FUN_1426a66c0(ReleaseNoteMoveIterator first, ReleaseNoteMoveIterator last,
    bnet::UgcReleaseNote* output, ReleaseNoteAllocator&, std::_Nonscalar_ptr_iterator_tag)
{
    bnet::UgcReleaseNote* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) bnet::UgcReleaseNote(*first.base());
    } catch (...) {
        for (; next != output; ++next) {
            if (next)
                FUN_142622cb0(next);
        }
        throw;
    }
    return output;
}
}   // namespace f4m_1426a66c0

// @f4 0x1426a6730
namespace f4m_1426a6730 {
// vector<unsigned int> const iterator (pointer wrapper, passed by value)
struct UIntIterator_1426a6730
{
    uint32_t* ptr;
    const uint32_t& operator*() const { return *ptr; }
    UIntIterator_1426a6730& operator++() { ++ptr; return *this; }
    bool operator!=(const UIntIterator_1426a6730& right) const { return ptr != right.ptr; }
};
struct UIntAllocator_1426a6730
{
    void construct(uint32_t* p, const uint32_t& v) { ::new ((void*)p) uint32_t(v); }
    void destroy(uint32_t*) {}
};

// std::_Uninit_copy-style copy into raw storage
uint32_t* FUN_1426a6730(UIntIterator_1426a6730 first, UIntIterator_1426a6730 last, uint32_t* dest, UIntAllocator_1426a6730& al)
{
    uint32_t* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            al.construct(dest, *first);
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6730

// @f4 0x1426a6770
namespace f4m_1426a6770 {
// Move-constructs a range of 0x4f0-byte entries (a fixed string and a four-word container, rest left
// untouched) into uninitialised storage (uninitialized move), destroying the already built entries
// if a constructor throws. Returns the end of the destination.
// src: reasoned: FixedString_1426a9130 (move ctor named in the map), Container_1426a6770 with its member FUN_1426aae80 (the unnamed move helper), Entry_1426a6770, FUN_1426a6770
struct FixedString_1426a9130 {
    __int64 data[13];
    FixedString_1426a9130(FixedString_1426a9130&& o);
    ~FixedString_1426a9130();
};
struct Inner_1426a6770 {
    __int64 w0, w1, w2;
    Inner_1426a6770() : w0(0), w1(0), w2(0) {}
    ~Inner_1426a6770();
};
struct Container_1426a6770 {
    Inner_1426a6770 inner;
    __int64 w3;

    Container_1426a6770(Container_1426a6770&& o) : w3(0) { FUN_1426aae80(o); }
    void FUN_1426aae80(Container_1426a6770& o);
};
struct Entry_1426a6770 {
    FixedString_1426a9130 s;
    Container_1426a6770 c;
    __int64 rest[0x468 / 8];
    Entry_1426a6770(Entry_1426a6770&& o) : s(static_cast<FixedString_1426a9130&&>(o.s)), c(static_cast<Container_1426a6770&&>(o.c)) {}
};
extern void FUN_142622740(Entry_1426a6770* p);
struct Alloc_1426a6770 { void destroy(Entry_1426a6770* p) { if (p) FUN_142622740(p); } };
inline void construct(Entry_1426a6770* where, Entry_1426a6770&& v) { new ((void*)where) Entry_1426a6770(static_cast<Entry_1426a6770&&>(v)); }

Entry_1426a6770* FUN_1426a6770(Entry_1426a6770* first, Entry_1426a6770* last, Entry_1426a6770* dest, Alloc_1426a6770& al)
{
    Entry_1426a6770* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry_1426a6770&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6770

// @f4 0x1426a6810
namespace f4m_1426a6810 {
// src: reasoned from the fixed string move constructor and storage size
struct FixedString_1426a8e00 {
    __int64 data[42];
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
    ~FixedString_1426a8e00();
};

// src: PDB 1.10.155
namespace bnet {
    class MediaImageFile {
    public:
        MediaImageFile(MediaImageFile&& other)
            : name(std::move(other.name)), a(other.a), b(other.b), c(other.c),
              d(other.d), e(other.e) {}

        FixedString_1426a8e00 name;
        int a;
        __int64 b;
        int c;
        __int64 d;
        __int64 e;
    };

    namespace _impl {
        template<class T> class StdAllocator;
        void FUN_142621880(StdAllocator<MediaImageFile>* alloc, MediaImageFile* image);

        template<class T>
        class StdAllocator : public std::allocator<T> {
        public:
            void destroy(T* image) { FUN_142621880(this, image); }
        };
    }
}

// src: PDB 1.10.155
typedef bnet::MediaImageFile Image;
typedef bnet::_impl::StdAllocator<Image> ImageAllocator;

// src: PDB 1.10.155
// std::_Uninit_move for bnet::MediaImageFile
Image* FUN_1426a6810(Image* first, Image* last, Image* dest,
                     std::_Wrap_alloc<ImageAllocator>& alloc, Image*,
                     std::_Nonscalar_ptr_iterator_tag)
{
    Image* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, std::move(*first));
    } catch (...) {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6810

// @f4 0x1426a68c0
namespace f4m_1426a68c0 {
// Move-constructs a range of entries (a string, an int and a second string) into uninitialised
// storage (uninitialized move), destroying the already built entries if a constructor throws.
// Returns the end of the destination.
// src: reasoned: FixedString_1426a9130 and FixedString_1426a8e00 (move ctors named in the map), Entry_1426a68c0, Alloc_1426a68c0, FUN_1426a68c0
struct FixedString_1426a9130 {
    __int64 data[13];
    FixedString_1426a9130(FixedString_1426a9130&& o);
    ~FixedString_1426a9130();
};
struct FixedString_1426a8e00 {
    __int64 data[42];
    FixedString_1426a8e00(FixedString_1426a8e00&& o);
    ~FixedString_1426a8e00();
};
struct Moved_1426a8e00 : FixedString_1426a8e00 {
    Moved_1426a8e00(Moved_1426a8e00&& o) : FixedString_1426a8e00(static_cast<FixedString_1426a8e00&&>(o)) {}
};
struct Entry_1426a68c0 {
    FixedString_1426a9130 a;
    int n;
    Moved_1426a8e00 b;
    Entry_1426a68c0(Entry_1426a68c0&& o) : a(static_cast<FixedString_1426a9130&&>(o.a)), n(o.n), b(static_cast<Moved_1426a8e00&&>(o.b)) {}
};
extern void FUN_1426218e0(void* alloc, Entry_1426a68c0* p);
struct Alloc_1426a68c0 { void destroy(Entry_1426a68c0* p) { FUN_1426218e0(this, p); } };
inline void construct(Entry_1426a68c0* where, Entry_1426a68c0&& v) { new ((void*)where) Entry_1426a68c0(static_cast<Entry_1426a68c0&&>(v)); }

Entry_1426a68c0* FUN_1426a68c0(Entry_1426a68c0* first, Entry_1426a68c0* last, Entry_1426a68c0* dest, Alloc_1426a68c0& al)
{
    Entry_1426a68c0* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry_1426a68c0&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a68c0

// @f4 0x1426a6940
namespace f4m_1426a6940 {
// Uninitialized copy of RequestRecord elements with exception rollback via FUN_142622850.

class RequestRecord
{
public:
    RequestRecord(const RequestRecord& other);
    char data[0x710];
};

extern void FUN_142622850(RequestRecord* record);

RequestRecord* FUN_1426a6940(RequestRecord* first, RequestRecord* last, RequestRecord* dest)
{
    RequestRecord* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) RequestRecord(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            if (next)
                FUN_142622850(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6940

// @f4 0x1426a69a0
namespace f4m_1426a69a0 {
// Move-constructs a range of fixed-size strings into uninitialized storage (uninitialized move),
// destroying the already built strings if a constructor throws. Returns the end of the destination.
// src: FixedString_1426a90a0 move ctor in shared symbol map; reasoned: FUN_1426a69a0
struct FixedString_1426a90a0 {
    __int64 data[9];
    FixedString_1426a90a0(FixedString_1426a90a0&& o);
    ~FixedString_1426a90a0();
};
typedef FixedString_1426a90a0 Str;
void FUN_142637270(void* al, Str* p);
inline void construct(Str* where, Str&& v) { ::new ((void*)where) Str(static_cast<Str&&>(v)); }

Str* FUN_1426a69a0(Str* first, Str* last, Str* dest, void* al)
{
    Str* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Str&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            FUN_142637270(al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a69a0

// @f4 0x1426a6a00
namespace f4m_1426a6a00 {
// Uninitialized move of 0x4a0-byte elements with exception rollback via FUN_1426aa550.
// src: reasoned name

struct Elem_1426a6a00;
extern void FUN_1426a9a50(Elem_1426a6a00* dst, Elem_1426a6a00* src);
extern void FUN_1426aa550(Elem_1426a6a00* p);

struct Elem_1426a6a00
{
    uint8_t unk00[0x4a0];
    Elem_1426a6a00(Elem_1426a6a00& other) { FUN_1426a9a50(this, &other); }
};

struct Alloc_1426a6a00
{
    void destroy(Elem_1426a6a00* p)
    {
        if (p)
            FUN_1426aa550(p);
    }
};

Elem_1426a6a00* UninitMove_1426a6a00(Elem_1426a6a00* first, Elem_1426a6a00* last, Elem_1426a6a00* dest, Alloc_1426a6a00& alloc)
{
    Elem_1426a6a00* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            new (static_cast<void*>(dest)) Elem_1426a6a00(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6a00

// @f4 0x1426a6a60
namespace f4m_1426a6a60 {
// src: PDB 1.10.155

struct Elem_1426a6a60 {
    uint8_t unk00[0xbfe0];
    __forceinline Elem_1426a6a60(Elem_1426a6a60& o);
    ~Elem_1426a6a60();
};
void FUN_1426a9c30(Elem_1426a6a60* dst, Elem_1426a6a60* src);
inline Elem_1426a6a60::Elem_1426a6a60(Elem_1426a6a60& o) { FUN_1426a9c30(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_FUN_142622920(Elem_1426a6a60* element);

struct Alloc_1426a6a60 {
    void destroy(Elem_1426a6a60* p) { if (p) DestroyElement_FUN_142622920(p); }
};

Elem_1426a6a60* UninitMove_1426a6a60(Elem_1426a6a60* _First, Elem_1426a6a60* _Last, Elem_1426a6a60* _Dest, Alloc_1426a6a60& _Al) {
    Elem_1426a6a60* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_1426a6a60(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426a6a60

// @f4 0x1426a6ac0
namespace f4m_1426a6ac0 {
// src: PDB 1.10.155
// std::_Uninit_move for bnet::UgcNotification.
// src: Fixed string move constructors from the shared map, member order inferred from construction.
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[((N == 256) ? 0x120 : 0x30) / 8];
    FixedString(FixedString&& o);
    ~FixedString();
};
}
template <int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[0x38 / 8];
    FixedString(FixedString&& o);
    ~FixedString();
};
} }
struct FixedString_1426a91c0 {
    __int64 data[6];
    FixedString_1426a91c0(FixedString_1426a91c0&& o);
    ~FixedString_1426a91c0();
};
struct FixedString_1426a9010 {
    __int64 data[9];
    FixedString_1426a9010(FixedString_1426a9010&& o);
    ~FixedString_1426a9010();
};
typedef bnet::_impl::FixedString<20, true, true, bnet::_impl::StdAllocator<char> > S20;
typedef bnet::_impl::_detail::FixedString<char, 256, true, true, bnet::_impl::StdAllocator<char> > S256;
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > S10;
template <class B> struct Moved : B {
    Moved(Moved&& o) : B(static_cast<B&&>(o)) {}
};
namespace bnet {
class UgcNotification {
public:
    FixedString_1426a91c0 a;
    Moved<S20> b;
    Moved<S256> c;
    Moved<FixedString_1426a9010> d;
    Moved<S10> e;
    UgcNotification(UgcNotification&& o)
        : a(static_cast<FixedString_1426a91c0&&>(o.a)),
          b(static_cast<Moved<S20>&&>(o.b)),
          c(static_cast<Moved<S256>&&>(o.c)),
          d(static_cast<Moved<FixedString_1426a9010>&&>(o.d)),
          e(static_cast<Moved<S10>&&>(o.e)) {}
};
}
using bnet::UgcNotification;
// src: reasoned from the destruction of each completed notification during unwinding.
void FUN_142638a70(UgcNotification* notification);

namespace std {
template <class Alloc> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};

// src: PDB 1.10.155
template <class Input, class Output, class Alloc, class Value>
Output _Uninit_move(Input first, Input last, Output dest, _Wrap_alloc<Alloc>&,
                    Value*, _Nonscalar_ptr_iterator_tag)
{
    Output next = dest;
    try {
        for (; first != last; ++dest, ++first)
            ::new (static_cast<void*>(dest)) Value(static_cast<Value&&>(*first));
    } catch (...) {
        for (; next != dest; ++next) {
            if (next)
                FUN_142638a70(next);
        }
        throw;
    }
    return dest;
}

template UgcNotification* _Uninit_move(
    UgcNotification*, UgcNotification*, UgcNotification*,
    _Wrap_alloc<bnet::_impl::StdAllocator<UgcNotification> >&,
    UgcNotification*, _Nonscalar_ptr_iterator_tag);
}
}   // namespace f4m_1426a6ac0

// @f4 0x1426a6b70
namespace f4m_1426a6b70 {
// Uninitialized move of 0x330-byte elements with exception rollback via FUN_142622cb0.
// src: reasoned name

struct Elem_1426a6b70;
extern void FUN_1426aa150(Elem_1426a6b70* dst, Elem_1426a6b70* src);
extern void FUN_142622cb0(Elem_1426a6b70* p);

struct Elem_1426a6b70
{
    uint8_t unk00[0x330];
    Elem_1426a6b70(Elem_1426a6b70& other) { FUN_1426aa150(this, &other); }
};

struct Alloc_1426a6b70
{
    void destroy(Elem_1426a6b70* p)
    {
        if (p)
            FUN_142622cb0(p);
    }
};

Elem_1426a6b70* UninitMove_1426a6b70(Elem_1426a6b70* first, Elem_1426a6b70* last, Elem_1426a6b70* dest, Alloc_1426a6b70& alloc)
{
    Elem_1426a6b70* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            ::new (dest) Elem_1426a6b70(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1426a6b70

// @f4 0x1426a6bd0
namespace f4m_1426a6bd0 {
struct Tag
{
};
void FUN_1426a6270(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6bd0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a6270(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6bd0

// @f4 0x1426a6bf0
namespace f4m_1426a6bf0 {
struct Tag
{
};
void FUN_1426a62e0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6bf0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a62e0(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6bf0

// @f4 0x1426a6c10
namespace f4m_1426a6c10 {
struct Tag
{
};
void FUN_1426a6360(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6c10(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a6360(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c10

// @f4 0x1426a6c30
namespace f4m_1426a6c30 {
struct Tag
{
};
void FUN_1426a63e0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6c30(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a63e0(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c30

// @f4 0x1426a6c50
namespace f4m_1426a6c50 {
struct Tag
{
};
void FUN_1426a6460(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6c50(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a6460(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c50

// @f4 0x1426a6c70
namespace f4m_1426a6c70 {
struct Tag
{
};
void FUN_1426a6500(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6c70(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a6500(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c70

// @f4 0x1426a6c90
namespace f4m_1426a6c90 {
struct Tag
{
};
void FUN_1426a65c0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6c90(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a65c0(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6c90

// @f4 0x1426a6cb0
namespace f4m_1426a6cb0 {
struct Tag
{
};
void FUN_1426a6650(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6cb0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a6650(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6cb0

// @f4 0x1426a6cd0
namespace f4m_1426a6cd0 {
struct Tag
{
};
void FUN_1426a66c0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6cd0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a66c0(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6cd0

// @f4 0x1426a6cf0
namespace f4m_1426a6cf0 {
struct Tag
{
};
void FUN_1426a6730(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426a6cf0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_1426a6730(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_1426a6cf0

// @f4 0x1426a6d10
namespace f4m_1426a6d10 {
// FUN_1426a6d10: passes its four arguments on to FUN_1426a6770 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d10 {
};

void FUN_1426a6770(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d10 a_tag);

void FUN_1426a6d10(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d10 tag;
    FUN_1426a6770(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d10

// @f4 0x1426a6d30
namespace f4m_1426a6d30 {
// FUN_1426a6d30: passes its four arguments on to FUN_1426a6810 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d30 {
};

void FUN_1426a6810(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d30 a_tag);

void FUN_1426a6d30(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d30 tag;
    FUN_1426a6810(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d30

// @f4 0x1426a6d50
namespace f4m_1426a6d50 {
// FUN_1426a6d50: passes its four arguments on to FUN_1426a68c0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d50 {
};

void FUN_1426a68c0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d50 a_tag);

void FUN_1426a6d50(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d50 tag;
    FUN_1426a68c0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d50

// @f4 0x1426a6d70
namespace f4m_1426a6d70 {
// FUN_1426a6d70: passes its four arguments on to FUN_1426a6940 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d70 {
};

void FUN_1426a6940(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d70 a_tag);

void FUN_1426a6d70(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d70 tag;
    FUN_1426a6940(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d70

// @f4 0x1426a6d90
namespace f4m_1426a6d90 {
// FUN_1426a6d90: passes its four arguments on to FUN_1426a69a0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6d90 {
};

void FUN_1426a69a0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6d90 a_tag);

void FUN_1426a6d90(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6d90 tag;
    FUN_1426a69a0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6d90

// @f4 0x1426a6db0
namespace f4m_1426a6db0 {
// FUN_1426a6db0: passes its four arguments on to FUN_1426a6a00 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6db0 {
};

void FUN_1426a6a00(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6db0 a_tag);

void FUN_1426a6db0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6db0 tag;
    FUN_1426a6a00(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6db0

// @f4 0x1426a6dd0
namespace f4m_1426a6dd0 {
// FUN_1426a6dd0: passes its four arguments on to FUN_1426a6a60 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6dd0 {
};

void FUN_1426a6a60(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6dd0 a_tag);

void FUN_1426a6dd0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6dd0 tag;
    FUN_1426a6a60(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6dd0

// @f4 0x1426a6df0
namespace f4m_1426a6df0 {
// FUN_1426a6df0: passes its four arguments on to FUN_1426a6ac0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6df0 {
};

void FUN_1426a6ac0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6df0 a_tag);

void FUN_1426a6df0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6df0 tag;
    FUN_1426a6ac0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6df0

// @f4 0x1426a6e10
namespace f4m_1426a6e10 {
// FUN_1426a6e10: passes its four arguments on to FUN_1426a6b70 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426a6e10 {
};

void FUN_1426a6b70(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426a6e10 a_tag);

void FUN_1426a6e10(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426a6e10 tag;
    FUN_1426a6b70(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426a6e10

// @f4 0x1426a6fa0
namespace f4m_1426a6fa0 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a6fa0
{
};

// An element of the array (only its address is used here).
struct Element_1426a6fa0
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a6fa0
{
	const Element_1426a6fa0* m_ptr;
};

inline ForwardIteratorTag_1426a6fa0 IteratorCategory_1426a6fa0(const ElementIterator_1426a6fa0&)
{
	ForwardIteratorTag_1426a6fa0 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a6fa0
{
	Element_1426a6fa0* m_begin;
	Element_1426a6fa0* m_last;
	Element_1426a6fa0* m_end;

	void FUN_142599a70();
	void FUN_1426a33d0(Element_1426a6fa0* a_where, ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last, ForwardIteratorTag_1426a6fa0 a_category);
	void Insert(Element_1426a6fa0* a_where, ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last)
	{
		FUN_1426a33d0(a_where, a_first, a_last, IteratorCategory_1426a6fa0(a_first));
	}
	void FUN_1426a6fa0(ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a6fa0::FUN_1426a6fa0(ElementIterator_1426a6fa0 a_first, ElementIterator_1426a6fa0 a_last)
{
	FUN_142599a70();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a6fa0

// @f4 0x1426a6fe0
namespace f4m_1426a6fe0 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag_1426a6fe0
{
};

// An element of the array (only its address is used here).
struct Element_1426a6fe0
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator_1426a6fe0
{
	const Element_1426a6fe0* m_ptr;
};

inline ForwardIteratorTag_1426a6fe0 IteratorCategory_1426a6fe0(const ElementIterator_1426a6fe0&)
{
	ForwardIteratorTag_1426a6fe0 category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector_1426a6fe0
{
	Element_1426a6fe0* m_begin;
	Element_1426a6fe0* m_last;
	Element_1426a6fe0* m_end;

	void FUN_142599b90();
	void FUN_1426a35f0(Element_1426a6fe0* a_where, ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last, ForwardIteratorTag_1426a6fe0 a_category);
	void Insert(Element_1426a6fe0* a_where, ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last)
	{
		FUN_1426a35f0(a_where, a_first, a_last, IteratorCategory_1426a6fe0(a_first));
	}
	void FUN_1426a6fe0(ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector_1426a6fe0::FUN_1426a6fe0(ElementIterator_1426a6fe0 a_first, ElementIterator_1426a6fe0 a_last)
{
	FUN_142599b90();
	Insert(m_begin, a_first, a_last);
}
}   // namespace f4m_1426a6fe0
