// src/f4staging/f4blk_1426d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <utility>
#include <type_traits>

// @f4 0x1426d1020
namespace f4m_1426d1020 {
namespace FUN_14268f020
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14268f020::Entitlement* FUN_1426d1020(void* ptr, const FUN_14268f020::Entitlement& value)
{
    return ::new (ptr) FUN_14268f020::Entitlement(value);
}
}   // namespace f4m_1426d1020

// @f4 0x1426d1050
namespace f4m_1426d1050 {
struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    uint8_t m18;
    uint8_t pad19[0x7];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    uint8_t m40;
    uint8_t pad41[0xc7];
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    void* m128;
    void* m130;
    uint8_t pad138[0x5d0];
    uint8_t m708;
};

Object* FUN_1426d1050(Object* apArg1)
{
    Object* result = apArg1;
    if (apArg1 != nullptr)
    {
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        (&apArg1->m18)[0] = 0;
        apArg1->m20 = 0;
        (&apArg1->m28)[0] = 0;
        apArg1->m30 = 0;
        apArg1->m38 = 0;
        (&apArg1->m40)[0] = 0;
        (&result->m28)[0] = apArg1->m20;
        result->m108 = 0;
        result->m110 = 0;
        result->m118 = 0;
        result->m120 = 0;
        result->m128 = 0;
        result->m130 = 0;
        (&result->m708)[0] = 0;
    }
    else
    {
        result = nullptr;
    }
    return result;
}
}   // namespace f4m_1426d1050

// @f4 0x1426d10c0
namespace f4m_1426d10c0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d10c0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142690f50(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426d10c0(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142690f50(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142690f50(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142690f50(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142690f50(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426d10c0

// @f4 0x1426d12a0
namespace f4m_1426d12a0 {
// src: placeholder name FUN_1426d12a0 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void FUN_14268ec60(void *dst, void *src);

struct Element {
	Element(Element &other) { FUN_14268ec60(this, &other); }
};

void FUN_1426d12a0(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426d12a0

// @f4 0x1426d12d0
namespace f4m_1426d12d0 {
// The element type; its constructor from another element is FUN_14268ed30.
struct Element_1426d12d0;

Element_1426d12d0* FUN_14268ed30(Element_1426d12d0* a_this, Element_1426d12d0& a_source);

struct Element_1426d12d0
{
    void* m_unk00;

    Element_1426d12d0(Element_1426d12d0&& a_source) { FUN_14268ed30(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426d12d0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_1426d12d0(std::_Wrap_int, ElementAllocator_1426d12d0&, Element_1426d12d0* a_where, Element_1426d12d0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426d12d0(std::forward<Element_1426d12d0>(a_value));
}
}   // namespace f4m_1426d12d0

// @f4 0x1426d1340
namespace f4m_1426d1340 {
// FUN_1426d1340: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x14268f020.
struct _FUN_14268f020
{
    int unk00;

    _FUN_14268f020(const _FUN_14268f020& src);
};

void FUN_1426d1340(void* unused, void* unused2, _FUN_14268f020* dest, const _FUN_14268f020* src)
{
    new (dest) _FUN_14268f020(*src);
}
}   // namespace f4m_1426d1340

// @f4 0x1426d13e0
namespace f4m_1426d13e0 {
struct Tag
{
};
void FUN_1426d14a0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426d13e0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426d14a0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426d13e0

// @f4 0x1426d1420
namespace f4m_1426d1420 {
struct Tag
{
};
void FUN_1426d1510(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426d1420(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426d1510(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426d1420

// @f4 0x1426d1460
namespace f4m_1426d1460 {
struct Tag
{
};
void FUN_1426d1580(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426d1460(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426d1580(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426d1460

// @f4 0x1426d14a0
namespace f4m_1426d14a0 {
// src: PDB 1.10.155

namespace bnet {
class VCCS {
public:
    struct AssociatedMedia {
        std::aligned_storage<0x4f8, 8>::type storage;

        AssociatedMedia(AssociatedMedia&);
        ~AssociatedMedia();
    };
};

namespace _impl {
template <class T>
class StdAllocator;
}
}

using bnet::VCCS;
typedef VCCS::AssociatedMedia Media;
typedef bnet::_impl::StdAllocator<Media> MediaAllocator;

void FUN_142621780(MediaAllocator* allocator, Media* item);

// src: PDB 1.10.155
Media* UninitMove_1426d14a0(Media* _First, Media* _Last, Media* _Dest,
                           MediaAllocator& _Al) {
    Media* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Media(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            FUN_142621780(&_Al, _Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426d14a0

// @f4 0x1426d1510
namespace f4m_1426d1510 {
// Copy-constructs a range of 0x198-byte string pairs into uninitialized storage,
// destroying the already built elements if a constructor throws. Returns the end of the destination.
// src: StringPair_14268ed30 copy ctor in shared symbol map; reasoned: FUN_1426d1510

struct StringPair_14268ed30 {
    __int64 data[51];
    StringPair_14268ed30(const StringPair_14268ed30& o);
    ~StringPair_14268ed30();
};

typedef StringPair_14268ed30 Pair;

void FUN_14268b180(void* al, Pair* p);

inline void construct(Pair* where, const Pair& v) { ::new ((void*)where) Pair(v); }

Pair* FUN_1426d1510(Pair* first, Pair* last, Pair* dest, void* al)
{
    Pair* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, *first);
    } catch (...) {
        for (; next != dest; ++next)
            FUN_14268b180(al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426d1510

// @f4 0x1426d1580
namespace f4m_1426d1580 {
// src: PDB 1.10.155

struct Elem_1426d1580 {
    uint8_t unk00[0x298];
    __forceinline Elem_1426d1580(Elem_1426d1580& o);
    ~Elem_1426d1580();
};
void FUN_14268f020(Elem_1426d1580* dst, Elem_1426d1580* src);
extern "C" void FUN_14268b240(void* alloc, void* elem);
inline Elem_1426d1580::Elem_1426d1580(Elem_1426d1580& o) { FUN_14268f020(this, &o); }

struct Alloc_1426d1580 {
    void destroy(Elem_1426d1580* p) { FUN_14268b240(this, p); }
};

Elem_1426d1580* UninitMove_1426d1580(Elem_1426d1580* _First, Elem_1426d1580* _Last, Elem_1426d1580* _Dest, Alloc_1426d1580& _Al) {
    Elem_1426d1580* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_1426d1580(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426d1580

// @f4 0x1426d15f0
namespace f4m_1426d15f0 {
// FUN_1426d15f0: passes its four arguments on to FUN_1426d14a0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426d15f0 {
};

void FUN_1426d14a0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426d15f0 a_tag);

void FUN_1426d15f0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426d15f0 tag;
    FUN_1426d14a0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426d15f0

// @f4 0x1426d1610
namespace f4m_1426d1610 {
// FUN_1426d1610: passes its four arguments on to FUN_1426d1510 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426d1610 {
};

void FUN_1426d1510(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426d1610 a_tag);

void FUN_1426d1610(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426d1610 tag;
    FUN_1426d1510(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426d1610

// @f4 0x1426d1630
namespace f4m_1426d1630 {
// FUN_1426d1630: passes its four arguments on to FUN_1426d1580 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426d1630 {
};

void FUN_1426d1580(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426d1630 a_tag);

void FUN_1426d1630(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426d1630 tag;
    FUN_1426d1580(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426d1630

// @f4 0x1426d1710
namespace f4m_1426d1710 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void FUN_1426d1710(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_1426d1710

// @f4 0x1426d1740
namespace f4m_1426d1740 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void FUN_1426d1740(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_1426d1740

// @f4 0x1426d1770
namespace f4m_1426d1770 {
void FUN_14268ed30(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            FUN_14268ed30(this, arg);
    }
};

// src: PC_PDB_2019 0x1426d1770
void FUN_1426d1770(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426d1770

// @f4 0x1426d17a0
namespace f4m_1426d17a0 {
// src: placeholder name FUN_1426d17a0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14268ed30(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14268ed30(this, &other); }
};

void FUN_1426d17a0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d17a0

// @f4 0x1426d1810
namespace f4m_1426d1810 {
void FUN_14268f020(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            FUN_14268f020(this, arg);
    }
};

// src: PC_PDB_2019 0x1426d1810
void FUN_1426d1810(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426d1810

// @f4 0x1426d1840
namespace f4m_1426d1840 {
// src: placeholder name FUN_1426d1840 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14268f020(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14268f020(this, &other); }
};

void FUN_1426d1840(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d1840

// @f4 0x1426d1940
namespace f4m_1426d1940 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_1426d1940
{
    void* first;
    void* last;
    void* end;
    Buffer_1426d1940() : first(0), last(0), end(0) {}
    ~Buffer_1426d1940();
};

struct String_1426d1940
{
    Buffer_1426d1940 buffer;
    void* extra;
    char flags;
    String_1426d1940(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        FUN_1425ab850(text, length);
    }
    void FUN_1425ab850(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_1426d1940
{
    const char* text;
    unsigned __int64 length;
    String_1426d1940 FUN_1426d1940() const;
};

String_1426d1940 View_1426d1940::FUN_1426d1940() const
{
    return String_1426d1940(text, length);
}
}   // namespace f4m_1426d1940

// @f4 0x1426d19b0
namespace f4m_1426d19b0 {
// src: PC_PDB_2019 0x1426d19b0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426d19b0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426d19b0();
};

void FUN_1425ab850(void* apThis);

FixedVectorImpl2_1426d19b0::FixedVectorImpl2_1426d19b0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425ab850(this);
}
}   // namespace f4m_1426d19b0

// @f4 0x1426d1a30
namespace f4m_1426d1a30 {
// src: PC_PDB_2019 0x1426d1a30
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426d1a30 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426d1a30();
};

void FUN_1425ab850(void* apThis);

FixedVectorImpl2_1426d1a30::FixedVectorImpl2_1426d1a30()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425ab850(this);
}
}   // namespace f4m_1426d1a30

// @f4 0x1426d1cf0
namespace f4m_1426d1cf0 {
namespace bnet {

class ElementNode;
struct ErrorMessage;

struct JsonStringSlice {
    const char* data;
    uint64_t length;
};

struct JsonParseContext {
    JsonParseContext(
        const char* inFunctionName,
        ElementNode* inObject,
        uint64_t* inErrorCode,
        ErrorMessage* inErrorText)
        : functionName(inFunctionName),
          object(inObject),
          errorCode(inErrorCode),
          errorText(inErrorText) {}

    const char* functionName;
    ElementNode* object;
    uint64_t* errorCode;
    ErrorMessage* errorText;
};

namespace VCCS {

struct FixedString112 {
    uint64_t length;
    char text[0x70 - sizeof(uint64_t)];
};

struct FixedString88 {
    uint64_t length;
    char text[0x58 - sizeof(uint64_t)];
};

struct FixedString336 {
    uint64_t length;
    char text[0x150 - sizeof(uint64_t)];
};

struct FixedString72 {
    uint64_t length;
    char text[0x48 - sizeof(uint64_t)];
};

struct FixedString232 {
    uint64_t length;
    char text[0xE8 - sizeof(uint64_t)];
};

struct PriceList {
    uint64_t entries[0x38A0 / sizeof(uint64_t)];
};

struct FulfillmentList {
    uint64_t entries[0x2B8 / sizeof(uint64_t)];
};

struct AssociatedMediaList {
    uint64_t entries[0x518 / sizeof(uint64_t)];
};

struct LocalizedData {
    uint64_t head;
};

struct CatalogItem {
    uint32_t catalogItemId;
    FixedString112 externalId;
    FixedString88 name;
    FixedString336 description;
    FixedString72 sku;
    PriceList prices;
    FixedString232 image;
    FulfillmentList fulfillments;
    AssociatedMediaList associatedMedia;
    LocalizedData localizedData;
};

}  // namespace VCCS

}  // namespace bnet

typedef void (*JsonElementConverter)();

extern "C" {
bool FUN_1426de890(
    bnet::JsonParseContext* context,
    const char* field,
    int64_t* value,
    uint32_t flags);
uint32_t FUN_1426a0030(
    bnet::ElementNode* object,
    const char* field,
    bnet::JsonStringSlice* value);
void FUN_142694bc0(bnet::ErrorMessage* buffer, const char* format, ...);
void FUN_1426c9710(bnet::JsonStringSlice* value, void* dest);
void FUN_1426a1120(bnet::JsonStringSlice* value, void* dest);
void FUN_1426d0e70(bnet::JsonStringSlice* value, void* dest);
void FUN_1426629d0(bnet::JsonStringSlice* value, void* dest);
void FUN_1426c97c0(bnet::JsonStringSlice* value, void* dest);
bool FUN_1426d0a60(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
bool FUN_1426d08d0(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
bool FUN_1426d0740(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
uint32_t FUN_14269fb10(
    bnet::ElementNode* object,
    const char* field,
    int64_t* value);
void FUN_1426d1f80(
    int64_t node,
    void* dest,
    uint64_t* errorCode,
    bnet::ErrorMessage* errorText);
void FUN_1426d8560();
void FUN_1426e1e80();
void FUN_1426d8290();
}

namespace bnet {
namespace VCCS {

static const uint64_t kErrorMissingField = 0x2000000000005ULL;
static const uint64_t kErrorInvalidValue = 0x2000000000006ULL;

// src: string "ConvertItem"
void ConvertCatalogItem(
    ElementNode* object,
    CatalogItem* item,
    uint64_t* errorCode,
    ErrorMessage* errorText) {
    JsonParseContext idContext("ConvertItem", object, errorCode, errorText);
    JsonParseContext arrayContext("ConvertItem", object, errorCode, errorText);
    JsonStringSlice slice;
    int64_t value;

    *errorCode = 0;

    if (!FUN_1426de890(&idContext, "catalog_item_id", &value, 0)) {
        return;
    }

    if (value < 0) {
        *errorCode = kErrorInvalidValue;
        FUN_142694bc0(
            errorText,
            "ConvertItem: \"catalog_item_id\" had invalid value %lld",
            value);
        return;
    }
    item->catalogItemId = static_cast<uint32_t>(value);

    slice.data = 0;
    slice.length = 0;
    if (!FUN_1426a0030(object, "catalog_item_external_id", &slice)) {
        FUN_1426c9710(&slice, &item->externalId);
    } else {
        FUN_142694bc0(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "catalog_item_external_id");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!FUN_1426a0030(object, "name", &slice)) {
        FUN_1426a1120(&slice, &item->name);
    } else {
        FUN_142694bc0(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "name");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!FUN_1426a0030(object, "description", &slice)) {
        FUN_1426d0e70(&slice, &item->description);
    } else {
        FUN_142694bc0(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "description");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!FUN_1426a0030(object, "sku", &slice)) {
        FUN_1426629d0(&slice, &item->sku);
    }

    slice.data = 0;
    slice.length = 0;
    if (!FUN_1426a0030(object, "image", &slice)) {
        FUN_1426c97c0(&slice, &item->image);
    }

    if (!FUN_1426d0a60(&arrayContext, "prices", FUN_1426d8560, &item->prices, false)) {
        return;
    }

    FUN_1426d08d0(&arrayContext, "fulfillments", FUN_1426e1e80, &item->fulfillments, true);
    FUN_1426d0740(&arrayContext, "associated_media", FUN_1426d8290, &item->associatedMedia, true);

    if (FUN_14269fb10(object, "localized_data", &value)) {
        return;
    }

    FUN_1426d1f80(value, &item->localizedData, errorCode, errorText);
}

}  // namespace VCCS
}  // namespace bnet
}   // namespace f4m_1426d1cf0
