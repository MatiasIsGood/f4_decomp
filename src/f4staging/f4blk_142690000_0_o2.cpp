// src/f4staging/f4blk_142690000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <vector>
#include <new>

// @f4 0x142690050
namespace f4m_142690050 {
// src: PDB 1.10.155
namespace bnet {
namespace VCCS {
    class AssociatedMedia {
        // Only the size of the media record is known here.
        uint8_t data[1272];
    };
}

namespace _impl {
template <class T> class StdAllocator {};
}
}

typedef bnet::VCCS::AssociatedMedia Media;
typedef bnet::_impl::StdAllocator<Media> MediaAllocator;

namespace std {
template <class T, class Allocator> class vector;

template <> class vector<Media, MediaAllocator> {
public:
    vector& operator=(const vector& rhs);

private:
    Media* first;
    Media* last;
    Media* end;
};
}

typedef std::vector<Media, MediaAllocator> MediaVector;

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
void FUN_142623d60(MediaVector* self, Media* first, Media* last);
void FUN_142624020(MediaVector* self);
Media* FUN_14268d950(Media* first, Media* last, Media* dst, MediaAllocator tag) throw(...);
Media* FUN_14268e0f0(Media* first, Media* last, Media* dst, MediaAllocator* alloc, MediaAllocator tag) throw(...);
bool FUN_142691a10(MediaVector* self, size_t count) throw(...);
}

// src: PDB 1.10.155
MediaVector& MediaVector::operator=(const MediaVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            FUN_142623d60(this, first, last);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            MediaAllocator tag;
            Media* copyEnd = FUN_14268d950(rhs.first, rhs.last, first, tag);
            FUN_142623d60(this, copyEnd, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            MediaAllocator tag;
            Media* mid = rhs.first + (last - first);
            FUN_14268d950(rhs.first, mid, first, tag);
            last = FUN_14268e0f0(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                FUN_142623d60(this, first, last);
                DAT_1465a34c0(first);
            }
            if (FUN_142691a10(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    MediaAllocator tag;
                    MediaAllocator alloc;
                    last = FUN_14268e0f0(rhs.first, rhs.last, first, &alloc, tag);
                } catch (...) {
                    FUN_142624020(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_142690050

// @f4 0x142690220
namespace f4m_142690220 {
// std::vector<char,bnet::_impl::StdAllocator<char> >, the dynamic tail of a FixedString.  // src: PDB 1.10.155
struct LocalizationCharVector
{
    char* _Myfirst;     // start of the text
    char* _Mylast;      // end of the text
    char* _Myend;       // end of the allocated storage
};

// bnet::_impl::_detail::FixedString<char,40,1,1,bnet::_impl::StdAllocator<char> >  // src: PDB 1.10.155
struct LocalizationKeyString
{
    LocalizationCharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

// bnet::_impl::_detail::FixedString<char,300,1,1,bnet::_impl::StdAllocator<char> >  // src: PDB 1.10.155
struct LocalizationValueString
{
    LocalizationCharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[300];
};

// bnet::VCCS::Catalog::LocalizationData::FieldData: the key and the value of one table row.
// src: PDB 1.10.155
struct LocalizationFieldData
{
    LocalizationKeyString m_key;
    LocalizationValueString m_value;
};

// bnet::_impl::StdAllocator<FieldData>: no state, so it takes no room in the vector.
struct LocalizationFieldDataAllocator
{
    LocalizationFieldDataAllocator() {}
};

// The tag whose type selects the element-by-element copy over a plain block copy.
struct LocalizationNonScalarTag
{
    LocalizationNonScalarTag() {}
};

class LocalizationFieldDataVector;

// std::vector<FieldData>::_Destroy, the destructor of a range of elements.
void FUN_14268cd80(LocalizationFieldDataVector* apVector, LocalizationFieldData* apFirst,
                   LocalizationFieldData* apLast);
// std::_Copy_impl<FieldData*, FieldData*>: assignment copy over elements that already exist.
LocalizationFieldData* FUN_14268da50(LocalizationFieldData* apFirst, LocalizationFieldData* apLast,
                                     LocalizationFieldData* apDest, LocalizationNonScalarTag aTag);
// std::_Uninit_copy<FieldData*, FieldData*, StdAllocator>: copy construction of new elements.
LocalizationFieldData* FUN_14268e160(LocalizationFieldData* apFirst, LocalizationFieldData* apLast,
                                     LocalizationFieldData* apDest, LocalizationFieldDataAllocator& arAllocator,
                                     LocalizationNonScalarTag aTag);
// std::vector<FieldData>::_Buy: takes storage for the given number of elements.
bool FUN_142691a80(LocalizationFieldDataVector* apVector, unsigned __int64 auiCapacity);
// std::vector<FieldData>::_Tidy: releases the elements and their storage.
void FUN_14268cec0(LocalizationFieldDataVector* apVector);

// bnet's own deallocator, called with the block to release.
extern void (*DAT_1465a34c0)(void* apBlock);

// std::vector<bnet::VCCS::Catalog::LocalizationData::FieldData,
//            bnet::_impl::StdAllocator<bnet::VCCS::Catalog::LocalizationData::FieldData> >  // src: PDB 1.10.155
class LocalizationFieldDataVector
{
public:
    typedef LocalizationFieldData* pointer;
    typedef unsigned __int64 size_type;

    size_type size() const { return _Mylast - _Myfirst; }
    size_type capacity() const { return _Myend - _Myfirst; }

    LocalizationFieldDataVector& operator=(const LocalizationFieldDataVector& arRight);

    pointer _Myfirst;   // start of the used elements
    pointer _Mylast;    // end of the used elements
    pointer _Myend;     // end of the allocated storage
};

// Copy assignment: assign over the elements that fit the storage the vector already has, and only take new
// storage when the source is longer than the capacity.  // src: PDB 1.10.155
LocalizationFieldDataVector& LocalizationFieldDataVector::operator=(const LocalizationFieldDataVector& arRight)
{
    if (this == &arRight)
        return *this;

    pointer pSourceBegin = arRight._Myfirst;
    pointer pSourceEnd = arRight._Mylast;
    if (pSourceBegin == pSourceEnd)
    {   // nothing to copy: drop the elements, keep the storage
        FUN_14268cd80(this, _Myfirst, _Mylast);
        _Mylast = _Myfirst;
    }
    else if (arRight.size() <= size())
    {   // enough elements in place: assign over them, then destroy the tail
        pointer pCopied = FUN_14268da50(arRight._Myfirst, arRight._Mylast, _Myfirst, LocalizationNonScalarTag());
        FUN_14268cd80(this, pCopied, _Mylast);
        _Mylast = _Myfirst + arRight.size();
    }
    else if (arRight.size() <= capacity())
    {   // the storage is long enough: assign over the elements in place, build the rest at the end
        pointer pMiddle = arRight._Myfirst + size();
        FUN_14268da50(arRight._Myfirst, pMiddle, _Myfirst, LocalizationNonScalarTag());
        _Mylast = FUN_14268e160(pMiddle, arRight._Mylast, _Mylast, LocalizationFieldDataAllocator(),
                                LocalizationNonScalarTag());
    }
    else
    {   // too long for the storage: give the old block back, take a new one and build every element in it
        if (_Myfirst != 0)
        {
            FUN_14268cd80(this, _Myfirst, _Mylast);
            DAT_1465a34c0(_Myfirst);
        }

        if (FUN_142691a80(this, arRight.size()))
        {
            try
            {
                _Mylast = FUN_14268e160(arRight._Myfirst, arRight._Mylast, _Myfirst,
                                        LocalizationFieldDataAllocator(), LocalizationNonScalarTag());
            }
            catch (...)
            {   // an element could not be built: give the new storage back
                FUN_14268cec0(this);
                throw;
            }
        }
    }

    return *this;
}
}   // namespace f4m_142690220

// @f4 0x1426903f0
namespace f4m_1426903f0 {
// src: PDB 1.10.155
namespace bnet {
    namespace VCCS {
        class Fulfillment {
        public:
            class Item {
                // Only the item stride is known. Copies and destruction use the range helpers.
                std::aligned_storage<664, 8>::type storage;
            };
        };
    }

    namespace _impl {
        template <class T> class StdAllocator {};
    }
}

typedef bnet::VCCS::Fulfillment::Item Item;
typedef bnet::_impl::StdAllocator<Item> ItemAllocator;

// src: PDB 1.10.155
namespace std {
    template <class T, class Allocator> class vector;

    template <> class vector<Item, ItemAllocator> {
        Item* first;
        Item* last;
        Item* end;

    public:
        vector& operator=(const vector& rhs);
    };
}

typedef std::vector<Item, ItemAllocator> ItemVector;

extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr);
    void FUN_14268ce10(ItemVector* self, Item* first, Item* last);
    void FUN_14268cf00(ItemVector* self);
    Item* FUN_14268db30(Item* first, Item* last, Item* dst, ItemAllocator tag);
    Item* FUN_14268e1d0(Item* first, Item* last, Item* dst, ItemAllocator* alloc, ItemAllocator tag);
    bool FUN_142691af0(ItemVector* self, size_t count);
}

// src: PDB 1.10.155
ItemVector& ItemVector::operator=(const ItemVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            FUN_14268ce10(this, first, last);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            ItemAllocator tag;
            Item* copyEnd = FUN_14268db30(rhs.first, rhs.last, first, tag);
            FUN_14268ce10(this, copyEnd, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            ItemAllocator tag;
            Item* mid = rhs.first + (last - first);
            FUN_14268db30(rhs.first, mid, first, tag);
            last = FUN_14268e1d0(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                FUN_14268ce10(this, first, last);
                DAT_1465a34c0(first);
            }
            if (FUN_142691af0(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    ItemAllocator tag;
                    ItemAllocator allocator;
                    last = FUN_14268e1d0(rhs.first, rhs.last, first, &allocator, tag);
                } catch (...) {
                    FUN_14268cf00(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1426903f0

// @f4 0x1426905c0
namespace f4m_1426905c0 {
// src: PDB 1.10.155
namespace bnet {
    class VCCS {
    public:
        class Price {
            uint8_t data[1808];
        };
    };

    namespace _impl {
        template <class T> class StdAllocator {};
    }
}

typedef bnet::VCCS::Price Price;
typedef bnet::_impl::StdAllocator<Price> PriceAllocator;

namespace std {
    template <class T, class Alloc> class vector;
    template <> class vector<Price, PriceAllocator> {
    public:
        Price* first;
        Price* last;
        Price* end;

        vector& operator=(const vector& rhs);
    };
}

typedef std::vector<Price, PriceAllocator> PriceVector;

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
void FUN_142621370(Price* first, Price* last, PriceAllocator* alloc, PriceAllocator tag);
Price* FUN_14268dc60(Price* first, Price* last, Price* dst, PriceAllocator tag);
Price* FUN_14268e240(Price* first, Price* last, Price* dst, PriceAllocator* alloc, PriceAllocator tag);
void FUN_142624180(PriceVector* self);
bool FUN_142691b60(PriceVector* self, size_t count);
}

// src: PDB 1.10.155
PriceVector& PriceVector::operator=(const PriceVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            PriceAllocator alloc;
            FUN_142621370(first, last, &alloc, alloc);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            PriceAllocator alloc;
            Price* ptr = FUN_14268dc60(rhs.first, rhs.last, first, alloc);
            FUN_142621370(ptr, last, &alloc, alloc);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            PriceAllocator alloc;
            Price* mid = rhs.first + (last - first);
            FUN_14268dc60(rhs.first, mid, first, alloc);
            last = FUN_14268e240(mid, rhs.last, last, &alloc, alloc);
        } else {
            if (first) {
                PriceAllocator alloc;
                PriceAllocator rangeAlloc;
                FUN_142621370(first, last, &rangeAlloc, alloc);
                DAT_1465a34c0(first);
            }
            if (FUN_142691b60(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    PriceAllocator alloc;
                    PriceAllocator rangeAlloc;
                    last = FUN_14268e240(rhs.first, rhs.last, first, &rangeAlloc, alloc);
                } catch (...) {
                    FUN_142624180(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_1426905c0

// @f4 0x1426907a0
namespace f4m_1426907a0 {
// bnet::VCCS::AssociatedMedia::operator=  // src: PDB 1.10.155

struct CharVector
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
};

template <int N>
struct FixedString
{
    CharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];
};

struct AssociatedMedia
{
    int m_id;
    FixedString<200> m_tag;
    FixedString<1000> m_url;
};

extern "C" void FUN_1426715f0(FixedString<200>* aString, const char* aData, unsigned __int64 aLength);
extern "C" void FUN_142691140(FixedString<1000>* aString, const char* aData, unsigned __int64 aLength);

template <int N, void (*Append)(FixedString<N>*, const char*, unsigned __int64)>
__forceinline void AssignString(FixedString<N>& aDst, const FixedString<N>& aSrc)
{
    aDst.m_length = 0;
    aDst.m_buffer[0] = 0;
    aDst.m_dynamicBuffer.m_end = aDst.m_dynamicBuffer.m_begin;
    const char* text = aSrc.m_dynamicBuffer.m_begin;
    if (aSrc.m_dynamicBuffer.m_capacity == text)
        text = aSrc.m_buffer;
    Append(&aDst, text, aSrc.m_length);
}

template <int N, void (*Append)(FixedString<N>*, const char*, unsigned __int64)>
__forceinline void AssignStringWithLength(FixedString<N>& aDst, const FixedString<N>& aSrc)
{
    aDst.m_length = 0;
    aDst.m_buffer[0] = 0;
    aDst.m_dynamicBuffer.m_end = aDst.m_dynamicBuffer.m_begin;
    if (aSrc.m_dynamicBuffer.m_capacity == aSrc.m_dynamicBuffer.m_begin)
        Append(&aDst, aSrc.m_buffer, aSrc.m_length);
    else
        Append(&aDst, aSrc.m_dynamicBuffer.m_begin, aSrc.m_length);
}

AssociatedMedia* FUN_1426907a0(AssociatedMedia* aThis, const AssociatedMedia* aOther)
{
    aThis->m_id = aOther->m_id;
    AssignString<200, FUN_1426715f0>(aThis->m_tag, aOther->m_tag);
    AssignStringWithLength<1000, FUN_142691140>(aThis->m_url, aOther->m_url);
    return aThis;
}
}   // namespace f4m_1426907a0

// @f4 0x142690830
namespace f4m_142690830 {
// src: reasoned from the inline character storage and copy operations.
struct InlineString {
    char* bufferStart;
    char* writeCursor;
    const char* inlineMarker;
    size_t length;
    char inlineBuffer[40];

    void FUN_142690f50(const char* characters, size_t length);

    // src: reasoned from the cursor reset and character copy.
    void CopyCharactersFrom(const InlineString& source)
    {
        writeCursor = bufferStart;
        const char* characters = source.bufferStart;
        // Q14: Keep the copy call in each branch so the length is loaded before selecting storage.
        if (source.inlineMarker != characters)
            FUN_142690f50(characters, source.length);
        else
            FUN_142690f50(source.inlineBuffer, source.length);
    }
};

// src: reasoned from the two string members copied by the constructor.
struct StringPair {
    InlineString first;
    InlineString second;
};

void FUN_1425ab850(InlineString* destination, const char* characters, size_t length);

// src: reasoned copy initialization of the two strings.
StringPair* FUN_142690830(StringPair* destination, const StringPair* source)
{
    InlineString* first = &destination->first;
    first->length = 0;
    first->inlineBuffer[0] = '\0';
    first->writeCursor = first->bufferStart;
    const char* firstCharacters = source->first.bufferStart;
    if (source->first.inlineMarker == firstCharacters)
        firstCharacters = source->first.inlineBuffer;
    FUN_1425ab850(first, firstCharacters, source->first.length);

    destination->second.length = 0;
    destination->second.inlineBuffer[0] = '\0';
    destination->second.CopyCharactersFrom(source->second);
    return destination;
}
}   // namespace f4m_142690830

// @f4 0x1426908b0
namespace f4m_1426908b0 {
// src: shared symbol map (DynFixedString_1426123e0: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0& operator=(const DynFixedString_1426123e0& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
        return *this;
    }

    void Append(const char* str, size_t len);
    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[16];         // +20
};

class DynFixedString_142612520;
void FUN_142612520(DynFixedString_142612520* str, const char* text, size_t len);   // Append

// src: reasoned name, after its Append (FUN_142612520): the same string with an 80-byte buffer
class DynFixedString_142612520
{
public:
    DynFixedString_142612520& operator=(const DynFixedString_142612520& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        FUN_142612520(this, rhs.GetString(), len);
        return *this;
    }

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string (its copy constructor is
// 0x142611f30)
struct StringRecord_142611f30
{
    StringRecord_142611f30& operator=(const StringRecord_142611f30& rhs);

    DynFixedString_1426123e0 kFirst;    // +00
    DynFixedString_1426123e0 kSecond;   // +30
    int iValue;                         // +60
    DynFixedString_142612520 kThird;    // +68
};

// src: reasoned (member-wise copy assignment)
StringRecord_142611f30& StringRecord_142611f30::operator=(const StringRecord_142611f30& rhs)
{
    kFirst = rhs.kFirst;
    kSecond = rhs.kSecond;
    iValue = rhs.iValue;
    kThird = rhs.kThird;
    return *this;
}
}   // namespace f4m_1426908b0

// @f4 0x142690960
namespace f4m_142690960 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0x23f];
    void* m278; // +0x278
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    unsigned char m290; // +0x290
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    unsigned char m38; // +0x38
    uint8_t pad39[0x23f];
    void* m278; // +0x278
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    unsigned char m290; // +0x290
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

void FUN_1426122e0(void*, void*);
void FUN_1426123e0(Object3*, void*, void*);

void* FUN_142690960(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Object3* sub = (Object3*)&apArg1->m8;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* value3 = apArg2->m8;
    if ((void*)apArg2->m18 == (void*)apArg2->m8)
    {
        value3 = &apArg2->m28;
    }
    FUN_1426123e0(sub, value3, apArg2->m20);
    FUN_1426122e0(&apArg1->m38, &apArg2->m38);
    apArg1->m278 = apArg2->m278;
    (&apArg1->m280)[0] = apArg2->m280;
    if (apArg1->m290 != 0)
    {
        if (apArg2->m290 != 0)
        {
            apArg1->m288 = apArg2->m288;
            return apArg1;
        }
        apArg1->m290 = 0;
        return apArg1;
    }
    if (apArg2->m290 != 0)
    {
        (&apArg1->m288)[0] = apArg2->m288;
        apArg1->m290 = 1;
    }
    return apArg1;
}
}   // namespace f4m_142690960

// @f4 0x142690a40
namespace f4m_142690a40 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

Object2* FUN_142690a40(Object2* apArg1, Object* apArg2)
{
    void* value = apArg1->m8;
    apArg1->m8 = apArg2->m8;
    void* value2 = apArg2->m0;
    apArg2->m8 = value;
    void* value3 = apArg1->m0;
    apArg1->m0 = value2;
    void* value4 = apArg2->m8;
    apArg2->m0 = value3;
    if (value4 != 0)
    {
        ((void (*)(void*, Object*, void*))value4)(value3, apArg2, value);
    }
    (&apArg2->m0)[0] = 0;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_142690a40

// @f4 0x142690aa0
namespace f4m_142690aa0 {
struct BNetString;
struct SubPayload;
struct StringRecord_142611f30;

void FUN_1426715f0(BNetString* self, const char* str, size_t len);
void FUN_14268fb70(SubPayload* self, const SubPayload* rhs);
void FUN_1426908b0(StringRecord_142611f30* self, const StringRecord_142611f30* rhs);
void FUN_1426121d0(StringRecord_142611f30* self);

struct BNetString {
    char* pHeapBegin;
    char* pHeapEnd;
    char* pHeapCap;
    size_t uiLength;
    char szInline[0xc8];

    const char* Data() const {
        return (pHeapCap == pHeapBegin) ? szInline : pHeapBegin;
    }

    void Assign(const BNetString& rhs) {
        uiLength = 0;
        szInline[0] = '\0';
        pHeapEnd = pHeapBegin;
        FUN_1426715f0(this, rhs.Data(), rhs.uiLength);
    }
};

struct SubPayload {
    uint8_t storage[0x518];

    void Assign(const SubPayload& rhs) {
        FUN_14268fb70(this, &rhs);
    }
};

struct StringRecord_142611f30 {
    uint8_t storage[0xd8];

    StringRecord_142611f30(const StringRecord_142611f30& rhs);
};

struct OptionalRecord {
    uint8_t storage[0xd8];
    bool hasValue;

    void* GetStorage() { return storage; }
    OptionalRecord& operator=(const OptionalRecord& rhs) {
        if (hasValue) {
            if (rhs.hasValue) {
                FUN_1426908b0(
                    reinterpret_cast<StringRecord_142611f30*>(storage),
                    reinterpret_cast<const StringRecord_142611f30*>(rhs.storage));
            } else {
                FUN_1426121d0(reinterpret_cast<StringRecord_142611f30*>(storage));
                hasValue = false;
            }
        } else if (rhs.hasValue) {
            new (GetStorage()) StringRecord_142611f30(*reinterpret_cast<const StringRecord_142611f30*>(rhs.storage));
            hasValue = true;
        }
        return *this;
    }
};

struct UgcRecord {
    uint32_t field00;
    uint32_t pad04;
    uint64_t field08;
    uint64_t field10;
    uint8_t field18;
    uint8_t pad19[7];
    BNetString name;
    uint64_t field108;
    uint64_t field110;
    SubPayload payload;
    OptionalRecord optionalRecord;

    UgcRecord& FUN_142690aa0(const UgcRecord& rhs);
};

UgcRecord& UgcRecord::FUN_142690aa0(const UgcRecord& rhs) {
    field00 = rhs.field00;
    field08 = rhs.field08;
    field10 = rhs.field10;
    field18 = rhs.field18;
    name.Assign(rhs.name);
    field108 = rhs.field108;
    field110 = rhs.field110;
    payload.Assign(rhs.payload);
    optionalRecord = rhs.optionalRecord;
    return *this;
}
}   // namespace f4m_142690aa0

// @f4 0x142690ce0
namespace f4m_142690ce0 {
extern "C" {
    extern void* DAT_143069d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142690ce0 {
    ~Member_142690ce0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142690ce0 {
    void* vftable;
    ~Base_142690ce0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142690ce0 : public Base_142690ce0 {
    char unk08[0x215d0];
    Member_142690ce0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142690ce0() {
        vftable = &DAT_143069d38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142690ce0(HttpRequest_142690ce0* p, unsigned int flags) {
    p->~HttpRequest_142690ce0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142690ce0

// @f4 0x142690d60
namespace f4m_142690d60 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine
void FreeDefaultAlignedAllocation(void* p);

struct Elem_142690d60 { char data[0x4bd8]; };

void FUN_14268c030(Elem_142690d60* e) throw();

struct Vec_142690d60
{
    ~Vec_142690d60() throw()
    {
        if (first)
        {
            Elem_142690d60* last = this->last;
            for (Elem_142690d60* p = first; p != last; ++p)
            {
                if (p)
                    FUN_14268c030(p);
            }
            DAT_1465a34c0(first);
            first = 0;
            this->last = 0;
            end = 0;
        }
    }
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

    void* FUN_142690d60(uint32_t flags);

    Elem_142690d60* first;
    Elem_142690d60* last;
    Elem_142690d60* end;
};

void* Vec_142690d60::FUN_142690d60(uint32_t flags)
{
    this->~Vec_142690d60();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142690d60

// @f4 0x142690df0
namespace f4m_142690df0 {
extern "C" {
    extern void* DAT_143069d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142690df0 {
    ~Member_142690df0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142690df0 {
    void* vftable;
    ~Base_142690df0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142690df0 : public Base_142690df0 {
    char unk08[0x215d0];
    Member_142690df0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142690df0() {
        vftable = &DAT_143069d38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142690df0(HttpRequest_142690df0* p, unsigned int flags) {
    p->~HttpRequest_142690df0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142690df0

// @f4 0x142690f50
namespace f4m_142690f50 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 299;
    }

    void FUN_142690f50(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[300];
};

void FixedString::FUN_142690f50(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142690f50
