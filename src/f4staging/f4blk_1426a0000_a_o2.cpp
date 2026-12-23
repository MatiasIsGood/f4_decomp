// src/f4staging/f4blk_1426a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <new>

// @f4 0x1426aa010
namespace f4m_1426aa010 {
// src: reasoned string layout and field names
template <size_t Capacity>
class NotificationString
{
    char* data;
    size_t length;
    size_t capacity;
    void* allocator;
    char inlineData[Capacity];

};

// src: mapped fixed-string constructor symbols
struct FixedString_1426a91c0
{
    NotificationString<14> text;

    FixedString_1426a91c0(FixedString_1426a91c0&& other);
    ~FixedString_1426a91c0();
};

namespace bnet
{
// src: fixed-string move constructors
template <size_t Capacity>
class MovableNotificationString
{
    NotificationString<Capacity> text;

public:
    MovableNotificationString(MovableNotificationString&& other);
    ~MovableNotificationString();
};

typedef MovableNotificationString<20> NotificationTitle;
typedef MovableNotificationString<256> NotificationMessage;
typedef MovableNotificationString<33> NotificationSource;
typedef MovableNotificationString<10> NotificationCategory;

void FUN_1426a8e90(NotificationTitle& destination, NotificationTitle&& source);
void FUN_14269a390(NotificationMessage& destination, NotificationMessage&& source);
void FUN_1426a9010(NotificationSource& destination, NotificationSource&& source);
void FUN_14262bc20(NotificationCategory& destination, NotificationCategory&& source);

template <>
inline MovableNotificationString<20>::MovableNotificationString(NotificationTitle&& other)
{
    FUN_1426a8e90(*this, std::move(other));
}

template <>
inline MovableNotificationString<256>::MovableNotificationString(NotificationMessage&& other)
{
    auto& destination = *this;
    auto&& source = std::move(other);
    FUN_14269a390(destination, std::move(source));
}

template <>
inline MovableNotificationString<33>::MovableNotificationString(NotificationSource&& other)
{
    FUN_1426a9010(*this, std::move(other));
}

template <>
inline MovableNotificationString<10>::MovableNotificationString(NotificationCategory&& other)
{
    auto& destination = *this;
    auto&& source = std::move(other);
    FUN_14262bc20(destination, std::move(source));
}

// src: RTTI and reasoned field names
struct UgcNotification
{
    FixedString_1426a91c0 identifier;
    NotificationTitle title;
    NotificationMessage message;
    NotificationSource source;
    NotificationCategory category;

    UgcNotification(UgcNotification&& other);
};

UgcNotification::UgcNotification(UgcNotification&& other)
    : identifier(std::move(other.identifier))
    , title(std::move(other.title))
    , message(std::move(other.message))
    , source(std::move(other.source))
    , category(std::move(other.category))
{
}
}
}   // namespace f4m_1426aa010

// @f4 0x1426aa150
namespace f4m_1426aa150 {
extern "C" void FUN_142594330(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_1425947f0(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_1425bf7b0(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_14263ebe0(void*, const char*, unsigned __int64) throw(...);

namespace bnet
{
    enum Platform : int
    {
        PlatformUnknown
    };

    namespace _impl
    {
        template <class T>
        struct StdAllocator
        {
        };

        namespace _detail
        {
            template <int Size, int Flag1, int Flag2>
            struct FixedStringCopy;

            template <>
            struct FixedStringCopy<10, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    FUN_142594330(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<32, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    FUN_1425bf7b0(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<512, 1, 0>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    FUN_1425947f0(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<33, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    FUN_14263ebe0(destination, text, length);
                }
            };

            template <class Character, int Size, int Flag1, int Flag2, class Allocator>
            struct FixedString
            {
                struct DynamicBuffer
                {
                    Character* volatile _Myfirst;
                    Character* volatile _Mylast;
                    Character* _Myend;

                    DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
                    {
                    }

                    ~DynamicBuffer();
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[Size];

                FixedString(FixedString& other) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    FixedStringCopy<Size, Flag1, Flag2>::Apply(this, text, other.m_length);
                }

                // same copy, with the length read before the buffer test (the game's last member copy)
                FixedString(FixedString& other, bool) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    unsigned __int64 length = other.m_length;
                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    FixedStringCopy<Size, Flag1, Flag2>::Apply(this, text, length);
                }

                ~FixedString();

                void Append(const char* text, unsigned __int64 length);
            };
        }

        template <int Size, int Flag1, int Flag2, class Allocator>
        struct FixedString : _detail::FixedString<char, Size, Flag1, Flag2, Allocator>
        {
            typedef _detail::FixedString<char, Size, Flag1, Flag2, Allocator> Base;

            FixedString(FixedString& other) : Base(other)
            {
            }

            FixedString(FixedString& other, bool abLengthFirst) : Base(other, abLengthFirst)
            {
            }

            ~FixedString();
        };
    }

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_id;
        int m_version;
        _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_versionName;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;

        UgcReleaseNote(UgcReleaseNote& other);
    };

    // src: PDB 1.10.155 0x1426aa150
    UgcReleaseNote::UgcReleaseNote(UgcReleaseNote& other)
        : m_id(other.m_id),
          m_version(other.m_version),
          m_versionName(other.m_versionName),
          m_description(other.m_description),
          m_platform(other.m_platform),
          m_published(other.m_published),
          m_updated(other.m_updated, true)
    {
    }
}
}   // namespace f4m_1426aa150

// @f4 0x1426aa3c0
namespace f4m_1426aa3c0 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_1426aa3c0(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1426aa3c0

// @f4 0x1426aa410
namespace f4m_1426aa410 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1426aa410(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1426aa410

// @f4 0x1426aa460
namespace f4m_1426aa460 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1426aa460(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1426aa460

// @f4 0x1426aa4b0
namespace f4m_1426aa4b0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1426aa4b0(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1426aa4b0

// @f4 0x1426aa500
namespace f4m_1426aa500 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1426aa500(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1426aa500

// @f4 0x1426aa550
namespace f4m_1426aa550 {
extern "C" void (*DAT_1465a34c0)(void*);

struct Cls_1426aa550 {
    uint8_t unk00[0x60];
    void* ptr60;
    void* ptr68;
    void* ptr70;
    uint8_t unk78[0x18];
    void* ptr90;
    void* ptr98;
    void* ptrA0;
    uint8_t unkA8[0x28];
    void* ptrD0;
    void* ptrD8;
    void* ptrE0;
    uint8_t unkE8[0x208];
    void* ptr2F0;
    void* ptr2F8;
    void* ptr300;
    uint8_t unk308[0x108];
    void* ptr410;
    void* ptr418;
    void* ptr420;
    uint8_t unk428[0x30];
    void* ptr458;
    void* ptr460;
    void* ptr468;
};

extern "C" void FUN_1426aa550(Cls_1426aa550* self)
{
    if (self->ptr458 != nullptr) {
        DAT_1465a34c0(self->ptr458);
        self->ptr458 = nullptr;
        self->ptr460 = nullptr;
        self->ptr468 = nullptr;
    }
    if (self->ptr410 != nullptr) {
        DAT_1465a34c0(self->ptr410);
        self->ptr410 = nullptr;
        self->ptr418 = nullptr;
        self->ptr420 = nullptr;
    }
    if (self->ptr2F0 != nullptr) {
        DAT_1465a34c0(self->ptr2F0);
        self->ptr2F0 = nullptr;
        self->ptr2F8 = nullptr;
        self->ptr300 = nullptr;
    }
    if (self->ptrD0 != nullptr) {
        DAT_1465a34c0(self->ptrD0);
        self->ptrD0 = nullptr;
        self->ptrD8 = nullptr;
        self->ptrE0 = nullptr;
    }
    if (self->ptr90 != nullptr) {
        DAT_1465a34c0(self->ptr90);
        self->ptr90 = nullptr;
        self->ptr98 = nullptr;
        self->ptrA0 = nullptr;
    }
    if (self->ptr60 != nullptr) {
        DAT_1465a34c0(self->ptr60);
        self->ptr60 = nullptr;
        self->ptr68 = nullptr;
        self->ptr70 = nullptr;
    }
    void* p0 = *reinterpret_cast<void**>(self);
    if (p0 != nullptr) {
        DAT_1465a34c0(p0);
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}
}   // namespace f4m_1426aa550

// @f4 0x1426aa670
namespace f4m_1426aa670 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142690f50(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426aa670(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142690f50(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426aa670

// @f4 0x1426aa6e0
namespace f4m_1426aa6e0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1426aca30(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426aa6e0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1426aca30(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426aa6e0

// @f4 0x1426aa750
namespace f4m_1426aa750 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142690f50(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426aa750(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142690f50(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426aa750

// @f4 0x1426aa7c0
namespace f4m_1426aa7c0 {
// Heap storage: a vector of characters (first, last, end of allocation).
struct CharVector {
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    CharVector* FUN_1425926e0(CharVector* other);
};

// Text buffer that keeps short contents inline and moves to the heap vector when they grow.
struct InlineTextBuffer {
    CharVector heap;
    size_t length;
    char local[0x48];

    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    void FUN_1426aca30(const char* text, size_t count);
    InlineTextBuffer* FUN_1426aa7c0(InlineTextBuffer* other);
};

InlineTextBuffer* InlineTextBuffer::FUN_1426aa7c0(InlineTextBuffer* other) {
    Clear();
    if (other->heap.Capacity() != 0) {
        heap.FUN_1425926e0(&other->heap);
        length = other->length;
    } else {
        FUN_1426aca30(other->local, other->length);
    }
    other->Clear();
    return this;
}
}   // namespace f4m_1426aa7c0

// @f4 0x1426aabd0
namespace f4m_1426aabd0 {
// The map's stand-in name for the key half of an entry (0x68 bytes, moved by its constructor).
struct FixedString_1426a9130 {
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();

    unsigned char acData[0x68];
};

// The heap part of the nested vector: three pointers, released by its destructor.
struct EntryValueVector_1426aabd0 {
    EntryValueVector_1426aabd0() : pFirst(0), pLast(0), pEnd(0) {}
    ~EntryValueVector_1426aabd0();

    void* pFirst;
    void* pLast;
    void* pEnd;
};

// The value half: a nested FixedVector, built empty and then move-assigned.
struct EntryValue_1426aabd0 : EntryValueVector_1426aabd0 {
    EntryValue_1426aabd0(EntryValue_1426aabd0&& arOther) : uiSize(0) {
        FUN_1426aae80(std::move(arOther));
    }
    EntryValue_1426aabd0& FUN_1426aae80(EntryValue_1426aabd0&& arOther);   // its move assignment

    unsigned __int64 uiSize;
    unsigned char acStatic[0x468];
};

// One 0x4f0-byte entry: the key and its value.
struct Entry_1426aabd0 {
    Entry_1426aabd0(Entry_1426aabd0&& arOther) : kKey(std::move(arOther.kKey)), kValue(std::move(arOther.kValue)) {}

    FixedString_1426a9130 kKey;     // 0x00
    EntryValue_1426aabd0 kValue;    // 0x68
};

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

struct _Nonscalar_ptr_iterator_tag_1426aabd0 {
};

// std::_Ptr_cat as Visual C++ 2012 writes it: the tag is returned without being initialized.
inline _Nonscalar_ptr_iterator_tag_1426aabd0 _Ptr_cat_1426aabd0(Entry_1426aabd0*, Entry_1426aabd0*) {
    _Nonscalar_ptr_iterator_tag_1426aabd0 kCat;
    return kCat;
}

// std::_Destroy_range<StdAllocator<Entry_1426aabd0> > (first, last, allocator, iterator tag), out of line.
void FUN_142621120(Entry_1426aabd0* apFirst, Entry_1426aabd0* apLast, bnet::_impl::StdAllocator<Entry_1426aabd0>& arAlloc,
                   _Nonscalar_ptr_iterator_tag_1426aabd0);

// The heap part: Visual C++ 2012's vector of the records.
struct RecordVector_1426aabd0 {
    // vector::clear() as Visual C++ 2012 writes it: destroy the elements, then forget them.
    void clear() {
        bnet::_impl::StdAllocator<Entry_1426aabd0> kAlloc;
        FUN_142621120(pFirst, pLast, kAlloc, _Ptr_cat_1426aabd0(pFirst, pLast));
        pLast = pFirst;
    }
    bool empty() const { return pFirst == pLast; }
    void FUN_1426ab440(RecordVector_1426aabd0& arOther);   // the vector's move assignment

    Entry_1426aabd0* pFirst;
    Entry_1426aabd0* pLast;
    Entry_1426aabd0* pEnd;
};


// bnet::_impl::FixedVector<Entry_1426aabd0, 7, ...>: seven records in place, then the heap vector.
class RecordFixedVector_1426aabd0 {
public:
    RecordFixedVector_1426aabd0& operator=(RecordFixedVector_1426aabd0&& arOther);

    void clear() {
        if (kDynamic.empty())
            FUN_142623550();
        else
            kDynamic.clear();
        uiSize = 0;
    }

private:
    void FUN_142623550();   // ClearStaticBuffer
    Entry_1426aabd0* GetStatic() { return reinterpret_cast<Entry_1426aabd0*>(acStatic); }

    RecordVector_1426aabd0 kDynamic;              // 0x00
    unsigned __int64 uiSize;                      // 0x18
    unsigned char acStatic[0x20 * sizeof(Entry_1426aabd0) / 0x20];  // 0x20
};

// src: reasoned name 0x1426aabd0: FixedVector's move assignment for entries of a key (the map's FixedString_1426a9130) and a nested vector (it calls the key's
// move constructor and the vectors' move assignments).
RecordFixedVector_1426aabd0& RecordFixedVector_1426aabd0::operator=(RecordFixedVector_1426aabd0&& arOther) {
    clear();
    if (arOther.kDynamic.empty()) {
        for (unsigned __int64 i = 0; i < arOther.uiSize; ++i)
            ::new (&GetStatic()[i]) Entry_1426aabd0(std::move(arOther.GetStatic()[i]));
        uiSize = arOther.uiSize;
        arOther.clear();
    } else {
        kDynamic.FUN_1426ab440(arOther.kDynamic);
        uiSize = arOther.uiSize;
        arOther.uiSize = 0;
    }
    return *this;
}
}   // namespace f4m_1426aabd0

// @f4 0x1426aad10
namespace f4m_1426aad10 {
struct FixedString_1426a8e00
{
    FixedString_1426a8e00(FixedString_1426a8e00&& aOther);

    void*    pBegin;
    void*    pEnd;
    void*    pCapacity;
    uint64_t uiSize;
    char     acInlineBuffer[0x130];   // used while pBegin == pCapacity (no heap block)
};

struct ContainerElement
{
    ContainerElement(ContainerElement&& aOther)
        : kName(static_cast<FixedString_1426a8e00&&>(aOther.kName))
    {
        uiUnknown150 = aOther.uiUnknown150;
        uiUnknown158 = aOther.uiUnknown158;
        uiUnknown160 = aOther.uiUnknown160;
        uiUnknown168 = aOther.uiUnknown168;
        uiUnknown170 = aOther.uiUnknown170;
    }

    FixedString_1426a8e00 kName;
    uint32_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint32_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
};

struct ElementContainer
{
    ContainerElement* pBegin;
    ContainerElement* pEnd;
    ContainerElement* pCapacity;
    uint64_t          uiCount;
    ContainerElement  akElements[1];   // inline storage, uiCount entries used
};

extern void (*DAT_1465a34c0)(void* apObject);

void ClearElementResources(ElementContainer* apContainer);
void FUN_142624590(ElementContainer* apContainer);
void FUN_1426240b0(ElementContainer* apContainer);

// src: reasoned name (move assignment of the container)
ElementContainer* FUN_1426aad10(ElementContainer* apThis, ElementContainer* apOther)
{
    if (apThis->pBegin == apThis->pEnd)
        ClearElementResources(apThis);
    else
        FUN_142624590(apThis);
    apThis->uiCount = 0;

    if (apOther->pBegin == apOther->pEnd)
    {
        for (uint64_t i = 0; i < apOther->uiCount; ++i)
        {
            ContainerElement* pDst = &apThis->akElements[i];
            ContainerElement* pSrc = &apOther->akElements[i];
            new (pDst) ContainerElement(static_cast<ContainerElement&&>(*pSrc));
        }
        apThis->uiCount = apOther->uiCount;

        if (apOther->pBegin == apOther->pEnd)
        {
            for (uint64_t i = 0; i < apOther->uiCount; ++i)
            {
                ContainerElement* pElement = &apOther->akElements[i];
                if (pElement->kName.pBegin)
                {
                    DAT_1465a34c0(pElement->kName.pBegin);
                    pElement->kName.pBegin = 0;
                    pElement->kName.pEnd = 0;
                    pElement->kName.pCapacity = 0;
                }
            }
        }
        else
            FUN_142624590(apOther);
    }
    else
    {
        if (apThis != apOther)
        {
            FUN_1426240b0(apThis);
            apThis->pBegin = apOther->pBegin;
            apThis->pEnd = apOther->pEnd;
            apThis->pCapacity = apOther->pCapacity;
            apOther->pBegin = 0;
            apOther->pEnd = 0;
            apOther->pCapacity = 0;
        }
        apThis->uiCount = apOther->uiCount;
    }

    apOther->uiCount = 0;
    return apThis;
}
}   // namespace f4m_1426aad10

// @f4 0x1426aae80
namespace f4m_1426aae80 {
inline void* operator new(size_t size, void* place) { (void)size; return place; }
inline void operator delete(void* ptr, void* place) { (void)ptr; (void)place; }

struct MediaImageFileEntry;
void FUN_1426a98b0(MediaImageFileEntry* dest, MediaImageFileEntry* src);

struct MediaImageFileEntry {
    MediaImageFileEntry(MediaImageFileEntry* src) { FUN_1426a98b0(this, src); }
    ~MediaImageFileEntry();
    uint8_t storage[0x178];
};

struct ImageVector {
    MediaImageFileEntry* begin;
    MediaImageFileEntry* end;
    uint64_t capacity;
};

struct FixedImageVector {
    ImageVector dynamic;
    uint64_t staticCount;
    MediaImageFileEntry staticBuffer[3];
};

void FUN_142623690(FixedImageVector* vec);
void FUN_142624590(FixedImageVector* vec);
void FUN_1426ab510(FixedImageVector* dest, FixedImageVector* src);

FixedImageVector* FUN_1426aae80(FixedImageVector* dest, FixedImageVector* src)
{
    if (dest->dynamic.begin == dest->dynamic.end)
        FUN_142623690(dest);
    else
        FUN_142624590(dest);

    dest->staticCount = 0;
    FUN_1426ab510(dest, src);

    if (src->dynamic.begin == src->dynamic.end && src->staticCount > 0) {
        uint64_t i = 0;
        do {
            MediaImageFileEntry* element = dest->staticBuffer + i;
            new (element) MediaImageFileEntry(src->staticBuffer + i);
            ++i;
        } while (i < src->staticCount);
    }

    dest->staticCount = src->staticCount;
    return dest;
}
}   // namespace f4m_1426aae80

// @f4 0x1426aaf40
namespace f4m_1426aaf40 {
void FUN_142623700(void* a1);
void FUN_142623e80(void* a1, void* a2, void* a3);
void FUN_1426a9130(void* a1, void* a2);
void FUN_1426a8e00(void* a1, void* a2);
void* FUN_1426ab6d0(void* a1, void* a2);

// Fixed-capacity string of 70 characters (0x68 bytes total).  // src: PDB 1.10.155
struct FixedString70 {
    char pad[0x68];
    FixedString70() {}
    FixedString70(FixedString70&& other) {
        FUN_1426a9130(this, &other);
    }
    ~FixedString70();
};

// Fixed-capacity string of 300 characters (0x150 bytes total).  // src: PDB 1.10.155
struct FixedString300 {
    char pad[0x150];
    FixedString300() {}
    FixedString300(FixedString300&& other) {
        FUN_1426a8e00(this, &other);
    }
};

// Represents a media link element (448 bytes, 0x1C0).  // src: PDB 1.10.155
struct MediaLink {
    FixedString70 m_name;    // 0x00
    int m_linkType;          // 0x68
    int pad6C;               // 0x6C
    FixedString300 m_url;    // 0x70

    MediaLink(MediaLink&& other)
        : m_name(static_cast<FixedString70&&>(other.m_name)),
          m_linkType(other.m_linkType),
          m_url(static_cast<FixedString300&&>(other.m_url))
    {
    }
};

// Fixed-capacity vector of MediaLink: up to 10 elements in inline storage.  // src: PDB 1.10.155
struct FixedVector {
    MediaLink* first;
    MediaLink* last;
    MediaLink* capacityEnd;
    unsigned __int64 m_size;
    MediaLink m_buffer[10];

    void clear() {
        if (first == last) {
            FUN_142623700(this);
        } else {
            FUN_142623e80(this, first, last);
            last = first;
        }
        m_size = 0;
    }
};

template <typename T, typename U>
inline T* PlacementNew(void* where, U&& val) {
    return ::new (where) T(static_cast<U&&>(val));
}

// bnet::_impl::FixedVector<bnet::MediaLink,10,1,bnet::_impl::StdAllocator<bnet::MediaLink>>::operator=  // src: PDB 1.10.155
FixedVector* FUN_1426aaf40(FixedVector* thisPtr, FixedVector* rhs)
{
    thisPtr->clear();

    if (rhs->first == rhs->last) {
        for (unsigned __int64 i = 0; i < rhs->m_size; ++i) {
            PlacementNew<MediaLink>(&thisPtr->m_buffer[i], static_cast<MediaLink&&>(rhs->m_buffer[i]));
        }
        thisPtr->m_size = rhs->m_size;
        rhs->clear();
    } else {
        FUN_1426ab6d0(thisPtr, rhs);
        thisPtr->m_size = rhs->m_size;
        rhs->m_size = 0;
    }
    return thisPtr;
}
}   // namespace f4m_1426aaf40
