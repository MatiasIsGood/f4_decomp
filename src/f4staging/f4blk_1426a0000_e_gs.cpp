// src/f4staging/f4blk_1426a0000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x1426aebd0
namespace f4m_1426aebd0 {
// src: reasoned from the heap buffer destructor.
// The bnet heap's deallocator, called with the block to release.
extern void (*DAT_1465a34c0)(void* apBlock);
// Returns the length of a null-terminated message.
__declspec(noalias) size_t FUN_14259b740(const char* apText);

namespace bnet
{

// src: reasoned from the JSON field lookups.
class ElementNode;
enum Country
{
    kCountryUnknown = 0xed
};

// src: reasoned from the status values returned to the caller.
enum BNetError : __int64
{
    kError_None = 0,
    kError_AuthorFieldMissing = 0x2000000000005LL,
    kError_AuthorCountryInvalid = 0x2000000000006LL
};

namespace _impl
{

// src: reasoned from the fixed string layout and heap cleanup.
template<class T>
class StdAllocator
{
public:
    typedef T value_type;

    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }

    template<class U> struct rebind { typedef StdAllocator<U> other; };
};

namespace _detail
{

// A string of Capacity characters: an in-place buffer, an optional heap overflow buffer and the length.
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator>
class FixedString;

// The short form, with a heap overflow buffer.
template<unsigned Capacity, class Allocator>
class FixedString<char, Capacity, true, true, Allocator>
{
public:
    const char* data() const
    {
        if (m_dynamicBuffer.capacity() == 0)
            return m_buffer;
        return m_dynamicBuffer.data();
    }

    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};

// The long form, with the in-place buffer only.
template<class Allocator>
class FixedString<char, 512, false, false, Allocator>
{
public:
    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
    }
    void FUN_1425fc510(const char* apText, unsigned __int64 auiLength);
    void Append(const char* apText) { FUN_1425fc510(apText, FUN_14259b740(apText)); }
    void Append(const char* text, size_t length) { FUN_1425fc510(text, length); }
    void FUN_142694bc0(const char* apFormat, ...);

    Allocator m_allocator;
    unsigned __int64 m_length;
    char m_buffer[512];
};

} // namespace _detail
} // namespace _impl

typedef _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > FixedString64;
typedef _impl::_detail::FixedString<char, 128, true, true, _impl::StdAllocator<char> > FixedString128;
typedef _impl::_detail::FixedString<char, 512, false, false, _impl::StdAllocator<char> > FixedString512;

// src: reasoned from the character pointer and length.
struct StringRef
{
    StringRef() : mpText(0), muiLength(0) {}
    FixedString128 FUN_142634be0() const;

    const char* mpText;
    unsigned __int64 muiLength;
};

// The author record of a Creation Club item.
// src: PDB 1.10.155
struct CreationClubAuthorData
{
    FixedString64 m_firstName;
    FixedString64 m_lastName;
    FixedString64 m_username;
    Country m_country;
};

// src: PDB 1.10.155
class UgcConverter
{
public:
    static void ConvertCreationClubAuthorData(const ElementNode* apAuthorNode, CreationClubAuthorData& arAuthor,
                                              BNetError& arError, FixedString512& arErrorText);
};

} // namespace bnet

// The converter's callees.
int FUN_1426a0030(const bnet::ElementNode* apNode, const char* apName, bnet::StringRef& arValue);
void FUN_142624c00(bnet::StringRef& arValue, bnet::FixedString64& arText);
bnet::Country FUN_1425ac5f0(const char* apText);

// Reads the author block of a Creation Club item: the first and last names, the user name and the
// country, and reports the first field that is missing or invalid.
// src: PDB 1.10.155
void bnet::UgcConverter::ConvertCreationClubAuthorData(const bnet::ElementNode* apAuthorNode,
    bnet::CreationClubAuthorData& arAuthor, bnet::BNetError& arError, bnet::FixedString512& arErrorText)
{
    {
        bnet::StringRef kValue;
        if (FUN_1426a0030(apAuthorNode, "first_name", kValue) == 0)
            FUN_142624c00(kValue, arAuthor.m_firstName);
    }
    {
        bnet::StringRef kValue;
        if (FUN_1426a0030(apAuthorNode, "last_name", kValue) == 0)
            FUN_142624c00(kValue, arAuthor.m_lastName);
    }
    {
        bnet::StringRef kValue;
        if (FUN_1426a0030(apAuthorNode, "username", kValue) != 0)
        {
            arErrorText.Clear();
            const size_t length = FUN_14259b740("Content converter: \"username\" not found in Json (author)");
            arErrorText.Append("Content converter: \"username\" not found in Json (author)", length);
            arError = bnet::kError_AuthorFieldMissing;
            return;
        }
        FUN_142624c00(kValue, arAuthor.m_username);
    }
    {
        bnet::StringRef kValue;
        if (FUN_1426a0030(apAuthorNode, "country", kValue) != 0)
        {
            arErrorText.Clear();
            const size_t length = FUN_14259b740("Content converter: \"country\" not found in Json (author)");
            arErrorText.Append("Content converter: \"country\" not found in Json (author)", length);
            arError = bnet::kError_AuthorFieldMissing;
            return;
        }
        arAuthor.m_country = FUN_1425ac5f0(kValue.FUN_142634be0().data());
        if (arAuthor.m_country == bnet::kCountryUnknown)
        {
            arErrorText.FUN_142694bc0("Content converter: \"country\":\"%.*s\"  not a valid country (author)",
                               (int)kValue.muiLength, kValue.mpText);
            arError = bnet::kError_AuthorCountryInvalid;
            return;
        }
    }
    arError = bnet::kError_None;
}
}   // namespace f4m_1426aebd0

// @f4 0x1426aeda0
namespace f4m_1426aeda0 {
// src: reasoned names from the notification fields and nearby element and string types
struct ElementNode;

struct BasicSubString
{
    const char* data;
    size_t length;
};

extern void (*DAT_1465a34c0)(void*);

template <size_t InlineCapacity>
struct FixedString
{
    char* allocation;
    size_t capacity;
    const char* end;
    size_t length;
    char inlineText[InlineCapacity];

    FixedString() : allocation(0), end(0), length(0)
    {
        inlineText[0] = '\0';
        capacity = 0;
    }

    ~FixedString()
    {
        if (allocation)
            DAT_1465a34c0(allocation);
    }

    const char* Data() const
    {
        return end - allocation != 0 ? allocation : inlineText;
    }
};

struct UgcNotification
{
    FixedString<16> action;
    FixedString<24> text;
    FixedString<256> url;
    FixedString<40> published;
    FixedString<128> contentId;
};

struct NotificationParseError
{
    size_t messageCapacity;
    size_t messageLength;
    char message[1];
};

extern const char DAT_14306e060[];
extern const char DAT_14306e0a0[];
extern const char DAT_14306e0e0[];
extern const char DAT_14306e120[];

int FUN_1426a0030(ElementNode* parser, const char* key, BasicSubString* value);
int FUN_14269f8a0(ElementNode* parser, const char* key, int* value);
void FUN_1426a1280(const BasicSubString* value, FixedString<16>* action);
void FUN_1426a0f10(const BasicSubString* value, FixedString<24>* text);
void FUN_1426a0e60(const BasicSubString* value, FixedString<256>* url);
void FUN_1426a1070(const BasicSubString* value, FixedString<40>* published);
void FUN_14262b5d0(const BasicSubString* value, FixedString<128>* contentId);
void FUN_14262b1f0(FixedString<128>* buffer, const char* format, ...);
size_t FUN_14259b740(const char* message);
void FUN_1425fc510(NotificationParseError* error, const char* message, size_t length);

// src: reasoned names for the failure status and field conversions
void FUN_1426aeda0(ElementNode* parser, UgcNotification* item, uint64_t* status, NotificationParseError* error)
{
    const uint64_t invalidNotification = 0x2000000000005ULL;
    *status = invalidNotification;

    BasicSubString action = {0, 0};
    if (FUN_1426a0030(parser, "action", &action) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        FUN_1425fc510(error, DAT_14306e060, FUN_14259b740(DAT_14306e060));
        return;
    }
    FUN_1426a1280(&action, &item->action);

    BasicSubString text = {0, 0};
    if (FUN_1426a0030(parser, "text", &text) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        FUN_1425fc510(error, DAT_14306e0a0, FUN_14259b740(DAT_14306e0a0));
        return;
    }
    FUN_1426a0f10(&text, &item->text);

    BasicSubString url = {0, 0};
    FUN_1426a0030(parser, "url", &url);
    FUN_1426a0e60(&url, &item->url);

    BasicSubString published = {0, 0};
    if (FUN_1426a0030(parser, "published", &published) != 0)
    {
        error->messageLength = 0;
        error->message[0] = '\0';
        FUN_1425fc510(error, DAT_14306e0e0, FUN_14259b740(DAT_14306e0e0));
        return;
    }
    FUN_1426a1070(&published, &item->published);

    BasicSubString contentId = {0, 0};
    if (FUN_1426a0030(parser, "content_id", &contentId) != 0)
    {
        int numericId = 0;
        if (FUN_14269f8a0(parser, "content_id", &numericId) != 0)
        {
            error->messageLength = 0;
            error->message[0] = '\0';
            FUN_1425fc510(error, DAT_14306e120, FUN_14259b740(DAT_14306e120));
            return;
        }

        FixedString<128> formattedId;
        FUN_14262b1f0(&formattedId, "\"%d\"", numericId);
        contentId.data = formattedId.Data();
        contentId.length = formattedId.length;
    }

    FUN_14262b5d0(&contentId, &item->contentId);
    *status = 0;
}
}   // namespace f4m_1426aeda0
