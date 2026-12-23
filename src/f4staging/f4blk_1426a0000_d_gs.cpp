// src/f4staging/f4blk_1426a0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <algorithm>
#include <stdlib.h>
#include <type_traits>
#include <vector>

// @f4 0x1426ad140
namespace f4m_1426ad140 {
namespace bnet {
struct JsonSubString {
  const char *data;
  size_t size;
  JsonSubString() : data(0), size(0) {}
};
extern void (*DAT_1465a34c0)(void *);
class ElementNode;
namespace _impl {
template <class T> class StdAllocator {};
template <int Capacity, int Grow = 0, int Flags = 0,
          class Allocator = StdAllocator<char>>
class FixedString {
public:
  char *first, *last, *limit;
  size_t length;
  char buffer[Capacity];
  FixedString() : first(0), limit(0), length(0) {
    buffer[0] = 0;
    last = first;
  }
  ~FixedString() {
    if (first)
      DAT_1465a34c0(first);
  }
  size_t heapCapacity() const { return limit - first; }
  const char *text() const { return heapCapacity() ? first : buffer; }
};
template <> class FixedString<512> {
public:
  size_t capacity, length;
  char buffer[512];
};
} // namespace _impl
class UgcComment {
public:
  _impl::FixedString<64, 1, 1> m_username;
  _impl::FixedString<10, 1, 1> m_authorId;
  _impl::FixedString<32, 1, 1> m_commentId;
  _impl::FixedString<512, 1, 0> m_comment;
  _impl::FixedString<256, 1, 1> m_avatar;
  _impl::FixedString<33, 1, 1> m_published, m_updated;
};
enum BNetError : unsigned __int64 {
  Success = 0,
  MissingField = 0x2000000000005ULL
};
class UgcConverter {
public:
  static void ConvertComment(const ElementNode *, UgcComment &, BNetError &,
                             _impl::FixedString<512> &);
};
extern int FUN_1426a0030(const ElementNode *, const char *, JsonSubString *);
extern int FUN_14269f8a0(const ElementNode *, const char *, unsigned *);
extern size_t FUN_14259b740(const char *);
extern void FUN_1425fc510(void *, const char *, size_t);
extern void FUN_142624c00(const JsonSubString *, void *);
extern void FUN_142630f30(const JsonSubString *, void *);
extern void FUN_1426a0fc0(const JsonSubString *, void *);
extern void FUN_1426a1070(const JsonSubString *, void *);
extern void FUN_1426a0e60(const JsonSubString *, void *);
extern void FUN_14262b5d0(const JsonSubString *, void *);
extern _impl::FixedString<128, 1, 1> &
FUN_14262b1f0(_impl::FixedString<128, 1, 1> *, const char *, ...);
extern const char DAT_14306dea8[], DAT_14306dee0[], DAT_14306df20[],
    DAT_14306df60[], DAT_14306df98[], DAT_14306dfd8[];
inline void missing(_impl::FixedString<512> &error, const char *message) {
  error.length = 0;
  error.buffer[0] = 0;
  FUN_1425fc510(&error, message, FUN_14259b740(message));
}
// src: PDB 1.10.155
void UgcConverter::ConvertComment(const ElementNode *node, UgcComment &out,
                                  BNetError &result,
                                  _impl::FixedString<512> &error) {
  result = MissingField;
  JsonSubString field;
  if (FUN_1426a0030(node, "username", &field))
    return missing(error, DAT_14306dea8);
  FUN_142624c00(&field, &out.m_username);
  field.data = 0;
  field.size = 0;
  if (FUN_1426a0030(node, "comment_id", &field))
    return missing(error, DAT_14306dee0);
  FUN_142630f30(&field, &out.m_commentId);
  field.data = 0;
  field.size = 0;
  if (FUN_1426a0030(node, "comment", &field))
    return missing(error, DAT_14306df20);
  FUN_1426a0fc0(&field, &out.m_comment);
  field.data = 0;
  field.size = 0;
  if (!FUN_1426a0030(node, "updated", &field))
    FUN_1426a1070(&field, &out.m_updated);
  field.data = 0;
  field.size = 0;
  if (FUN_1426a0030(node, "avatar", &field))
    return missing(error, DAT_14306df60);
  FUN_1426a0e60(&field, &out.m_avatar);
  field.data = 0;
  field.size = 0;
  if (FUN_1426a0030(node, "published", &field))
    return missing(error, DAT_14306df98);
  FUN_1426a1070(&field, &out.m_published);
  field.data = 0;
  field.size = 0;
  if (FUN_1426a0030(node, "author_id", &field)) {
    unsigned authorId = 0;
    if (FUN_14269f8a0(node, "author_id", &authorId))
      return missing(error, DAT_14306dfd8);
    _impl::FixedString<128, 1, 1> formatted;
    FUN_14262b1f0(&formatted, "\"%d\"", authorId);
    field.data = formatted.text();
    field.size = formatted.length;
  }
  FUN_14262b5d0(&field, &out.m_authorId);
  result = Success;
}
} // namespace bnet
}   // namespace f4m_1426ad140

// @f4 0x1426ad480
namespace f4m_1426ad480 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            FUN_1426b47f0(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void FUN_1426b47f0(size_t auiCount);
    // Appends a copy (FixedVector::PushBack).
    void FUN_1426b3b20(const T& arValue);
    // The last element (LastSlotAddress).
    T* FUN_1426b2480();

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*DAT_1465a34b8)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T** Fixed() { return reinterpret_cast<T**>(m_acFixed); }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = static_cast<T**>(DAT_1465a34b8(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
};

// A string with a fixed buffer.  src: bnet SDK (mangled names)
template <unsigned __int64 Capacity, int A, int B, class Allocator>
class FixedString {
public:
    // Appends text.
    void FUN_1425fc510(const char* apText, size_t auiLength);

    FixedString& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        FUN_1425fc510(apText, FUN_14259b740(apText));
        return *this;
    }

    // char_traits length.
    static size_t FUN_14259b740(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;
    // This unit's own copy of GetElementNodeArray (the linker kept both); it touches only what it is given.
    __declspec(noalias) ErrorCode FUN_1426a18a0(const char* apName,
        _impl::FixedVector<const ElementNode*, 25, 1, _impl::StdAllocator<const ElementNode*> >& arNodes) const;

    // Finds the named child element of the given kind.
    ErrorCode FUN_14269fb20(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};

// Collects the children of the named array element.
template <class Vector>
ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, Vector& arNodes) const
{
    arNodes.clear();
    const ElementNode* pArray;
    ErrorCode eResult = FUN_14269fb20(apName, pArray, 2);
    if (eResult == kOK) {
        const ElementNode* pChild = pArray->m_pChildren;
        arNodes.reserve(arNodes.size() + pArray->m_uiChildCount);
        for (; pChild != pArray->m_pChildren + pArray->m_uiChildCount; ++pChild) {
            arNodes.push_back(pChild);
        }
    }
    return eResult;
}



// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// One comment on user-generated content (layout opaque here: built and destroyed out of line).
class UgcComment {
public:
    char acData[0x4a0];
};

// A comment being built: constructed by the SDK's out-of-line constructor, destroyed by its destructor.
class UgcCommentStorage_FUN_1426aa550 : public UgcComment {
public:
    ~UgcCommentStorage_FUN_1426aa550();
};
class UgcCommentTemp_FUN_1426a9b00 : public UgcCommentStorage_FUN_1426aa550 {
public:
    UgcCommentTemp_FUN_1426a9b00();
};

class UgcConverter {
public:
    static void ConvertComment(const ElementNode* apNode, UgcComment& arComment, BNetError& arError,
        _impl::FixedString<0x200, 0, 0, _impl::StdAllocator<char> >& arErrorText);
    // src: PC_PDB_2019 0x1426ad480
    static void ConvertCommentArray(const ElementNode* apRoot,
        _impl::FixedVector<UgcComment, 20, 1, _impl::StdAllocator<UgcComment> >& arComments, BNetError& arError,
        _impl::FixedString<0x200, 0, 0, _impl::StdAllocator<char> >& arErrorText);
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 25, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::UgcComment, 20, 1, bnet::_impl::StdAllocator<bnet::UgcComment> > UgcCommentArray;

// "missing comments array" message.
extern const char DAT_14306e018[];

// Parses the "comments" array of a reply into comments; stops at the first element that fails.
// src: PC_PDB_2019 0x1426ad480
void bnet::UgcConverter::ConvertCommentArray(const bnet::ElementNode* apRoot, UgcCommentArray& arComments,
    bnet::BNetError& arError, bnet::_impl::FixedString<0x200, 0, 0, bnet::_impl::StdAllocator<char> >& arErrorText)
{
    arError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    ElementNodeArray kNodes;
    if (apRoot->FUN_1426a18a0("comments", kNodes) != bnet::ElementNode::kOK) {
        arErrorText = DAT_14306e018;
        return;
    }
    arError = bnet::BNET_OK;
    arComments.reserve(arComments.size() + kNodes.size());
    for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        arComments.FUN_1426b3b20(bnet::UgcCommentTemp_FUN_1426a9b00());
        bnet::UgcConverter::ConvertComment(*pNode, *arComments.FUN_1426b2480(), arError, arErrorText);
        if (arError != bnet::BNET_OK) {
            break;
        }
    }
}
}   // namespace f4m_1426ad480

// @f4 0x1426ad610
namespace f4m_1426ad610 {


// Heap free and CRT container orphan function pointers used by bnet::_impl::StdAllocator / std::vector.
extern void (*DAT_1465a34c0)(void*);
extern void (*DAT_142c176f8)(void*);

extern const char DAT_142d13068[];  // "version"
extern const char DAT_142d13070[];  // "lang"
extern const char DAT_142d1bce0[];  // "description"
extern const char DAT_142d1edac[];  // "name"
extern const char DAT_142d1f800[];  // "price"
extern const char DAT_142d20894[];  // "rating"
extern const char DAT_142e7ea14[];  // "state"
extern const char DAT_143052db8[];  // "content_id"
extern const char DAT_1430543b0[];  // "categories"
extern const char DAT_143054420[];  // "required_mods"
extern const char DAT_143054430[];  // "required_dlc"
extern const char DAT_143054440[];  // "wip"
extern const char DAT_143054444[];  // "cc_mod"
extern const char DAT_143054460[];  // "bundle"
extern const char DAT_143054468[];  // "entitlement_id"
extern const char DAT_143054628[];  // "is_public"
extern const char DAT_143054638[];  // "is_published"
extern const char DAT_143054e28[];  // "product"
extern const char DAT_1430567e8[];  // "platform"
extern const char DAT_14305cd08[];  // "username"
extern const char DAT_143069110[];  // "catalog_item_id"
extern const char DAT_14306d818[];  // "Content converter: \"content_id\" not found in Json"
extern const char DAT_14306d84c[];  // "\"%d\""
extern const char DAT_14306d858[];  // "Content converter: \"name\" not found in Json"
extern const char DAT_14306d888[];  // "Content converter: \"description\" not found in Json"
extern const char DAT_14306d8c0[];  // "Content converter: \"product\" not found in Json"
extern const char DAT_14306d8f0[];  // "published"
extern const char DAT_14306d900[];  // "updated"
extern const char DAT_14306d908[];  // "Content converter: \"updated\" not found in Json"
extern const char DAT_14306d940[];  // "Content converter: \"content_id\" not found a required mod in Json"
extern const char DAT_14306d988[];  // "platform_data"
extern const char DAT_14306d998[];  // "Content converter: \"entitlement_id\" not found in Json"
extern const char DAT_14306d9d0[];  // "author_id"
extern const char DAT_14306d9e0[];  // "Content converter: \"author_id\" not found in Json"
extern const char DAT_14306da18[];  // "Content converter: \"username\" not found in Json"
extern const char DAT_14306da48[];  // "cdp_branch_id"
extern const char DAT_14306da58[];  // "cdp_product_id"
extern const char DAT_14306da68[];  // "Content converter: \"version\" not found in Json"
extern const char DAT_14306da98[];  // "depot_size"
extern const char DAT_14306daa8[];  // "preview_file_url"
extern const char DAT_14306dac0[];  // "preview_file_size"
extern const char DAT_14306dad8[];  // "Content converter: \"preview_file_size\" not found in Json"
extern const char DAT_14306db18[];  // "view_count"
extern const char DAT_14306db28[];  // "Content converter: \"view_count\" not found in Json"
extern const char DAT_14306db60[];  // "follower_count"
extern const char DAT_14306db70[];  // "Content converter: \"follower_count\" not found in Json"
extern const char DAT_14306dba8[];  // "like_count"
extern const char DAT_14306dbb8[];  // "Content converter: \"like_count\" not found in Json"
extern const char DAT_14306dbf0[];  // "rating_count"
extern const char DAT_14306dc00[];  // "is_subscribed"
extern const char DAT_14306dc10[];  // "Content converter: \"is_subscribed\" not found in Json"
extern const char DAT_14306dc48[];  // "can_mark_as_public"
extern const char DAT_14306dc60[];  // "mark_public_date"
extern const char DAT_14306dc78[];  // "download_count_all"
extern const char DAT_14306dc90[];  // "Content converter: \"download_count_all\" not found in Json"
extern const char DAT_14306dcd0[];  // "download_count_week"
extern const char DAT_14306dce8[];  // "Content converter: \"download_count_week\" not found in Json"
extern const char DAT_14306dd24[];  // "media"
extern const char DAT_14306dd30[];  // "Content converter: \"catalog_item_id\" not found in Json"
extern const char DAT_14306dd68[];  // "prices"
extern const char DAT_14306dd70[];  // "ConvertItem: \"prices\" or \"price\" not found in JSON"
extern const char DAT_14306ddb0[];  // "Content converter: \"state\" not found on a platform in platform_data"
extern const char DAT_14306ddf8[];  // "Content converter: \"state\" contained an invalid value"

// Callees by bound address.
extern int FUN_1426a0030(const void* node, const char* key, void* out);
extern int FUN_14269f8a0(const void* node, const char* key, int* out);
extern int FUN_14269f780(const void* node, const char* key, bool* out);
extern int FUN_14269f800(const void* node, const char* key, double* out);
extern int FUN_14269fb10(const void* node, const char* key, void** out);
extern int FUN_14269ff50(const void* node, const char* key, unsigned __int64* out);
extern int FUN_1426a0070(const void* node, const char* key, unsigned __int64* out);
extern int FUN_14262ee50(const void* node, const char* key, void* out);
extern int FUN_142662bd0(const void* node, const char* key, void* out);
extern int GetJsonElementHelper(const void* node, const char* key, const void** out, int elementType);
extern void* FUN_1426266b0(void* node);

extern void FUN_1425909b0(void* self);
extern void FUN_14262f930(void* self);
extern void FUN_14262b1f0(void* self, const char* format, ...);
extern unsigned __int64 FUN_14259b740(const char* text);
extern void FUN_1425fc510(void* self, const char* text, unsigned __int64 length);
extern void FUN_14260caf0(void* self, const char* text);
extern void FUN_142681fc0(void* self, const char* text);
extern char FUN_14260e980(char escaped);
extern unsigned __int64 FUN_14262b9e0(const char* text, unsigned __int64 length, void* out);
extern unsigned __int64 FUN_1426a24f0(const char* text, unsigned __int64 length, void* out);
extern void FUN_142594330(void* self, const char* text, unsigned __int64 length);
extern void FUN_1425949a0(void* self, const char* text, unsigned __int64 length);
extern void FUN_1426ac650(void* self, const char* text, unsigned __int64 length);
extern void FUN_142634ca0(void* subString, void* out);
extern void FUN_1426a0fc0(void* subString, void* out);
extern void FUN_1426a1070(void* subString, void* out);
extern void FUN_1426a0e60(void* subString, void* out);
extern void FUN_1426629d0(void* subString, void* out);
extern void FUN_142624c00(void* subString, void* out);
extern int FUN_142634440(const char* platformText);

namespace bnet
{
    enum Platform
    {
        PlatformUnknown = 0
    };

    namespace _impl
    {
        template <class T>
        class StdAllocator;
        template <int CharacterCount, int Flag1, int Flag2, class Allocator = StdAllocator<char> >
        class FixedString;
    }

    namespace VCCS
    {
        struct Price;
    }
}

extern void FUN_14259a530(void* self, const bnet::_impl::FixedString<64, 1, 1>& value);
extern void FUN_14263c4d0(void* self, const bnet::_impl::FixedString<10, 1, 1>& value);
extern void FUN_1426b3860(void* self, const bnet::_impl::FixedString<128, 1, 1>& value);

extern void FUN_142664e20(void* self);
extern void FUN_1426653d0(void* self);
extern unsigned __int64 FUN_1426674f0(void* self);
extern void* FUN_1426b25e0(void* self);
extern void* FUN_1426b2f40(void* self);

extern void FUN_1426d66f0(void* children, void* mediaImages, void* mediaLinks, void* error, void* message);
extern void FUN_1426af680(const void* node, void* releaseNotes, void* error, void* message);
extern void FUN_1426d8560(const void* node, void* price, void* error, void* message);
extern void* FUN_1426b0670(void* content);
extern void* FUN_1426b0680(void* content);
extern void* FUN_1426b08e0(void* content);
extern void FUN_1426b0c30(void* content, bool isBrief);
extern void FUN_1426b0d00(void* content, int weekDownloadCount);
extern bool FUN_142570e80(const void* content);
extern void FUN_1426b39a0(void* self, const bnet::VCCS::Price& value);
extern void FUN_1426b4540(void* self, unsigned __int64 count);
extern void* FUN_1426b2420(void* self);
extern void FUN_142622850(void* self);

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
            StdAllocator(const StdAllocator&) {}
            template <class U>
            StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type count)
            {
                return static_cast<pointer>(::operator new(count * sizeof(T)));
            }

            void deallocate(pointer ptr, size_type)
            {
                DAT_1465a34c0(ptr);
            }

            void construct(pointer ptr, const T& value)
            {
                ::new ((void*)ptr) T(value);
            }

            void construct(pointer ptr, T&& value)
            {
                ::new ((void*)ptr) T(std::move(value));
            }

            void destroy(pointer ptr)
            {
                ptr->~T();
            }

            size_type max_size() const
            {
                return static_cast<size_type>(-1) / sizeof(T);
            }

            bool operator==(const StdAllocator&) const { return true; }
            bool operator!=(const StdAllocator&) const { return false; }
        };

        namespace _detail
        {
            template <class Character, int CharacterCount, int Flag1, int Flag2, class Allocator>
            class FixedString
            {
            public:
                std::vector<Character, Allocator> m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[CharacterCount];

                void clear()
                {
                    m_length = 0;
                    m_buffer[0] = 0;
                    m_dynamicBuffer.clear();
                }

                FixedString() : m_dynamicBuffer()
                {
                    clear();
                }

                FixedString(const Character* text, unsigned __int64 length) : m_dynamicBuffer()
                {
                    clear();
                    FUN_1426ac650(this, text, length);
                }

                ~FixedString()
                {
                }

                const Character* c_str() const
                {
                    return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_buffer;
                }
            };
        }

        template <int CharacterCount, int Flag1, int Flag2, class Allocator>
        class FixedString : public _detail::FixedString<char, CharacterCount, Flag1, Flag2, Allocator>
        {
        public:
            typedef _detail::FixedString<char, CharacterCount, Flag1, Flag2, Allocator> Base;

            FixedString() : Base()
            {
            }

            FixedString(const char* text, unsigned __int64 length) : Base(text, length)
            {
            }
        };

        template <int CharacterCount, class Allocator>
        class FixedString<CharacterCount, 0, 0, Allocator>
        {
        public:
            char* m_text;
            unsigned __int64 m_length;
            char m_buffer[CharacterCount];

            void clear()
            {
                m_length = 0;
                m_buffer[0] = 0;
            }

            void Append(const char* text)
            {
                FUN_1425fc510(this, text, FUN_14259b740(text));
            }

            void Assign(const char* text)
            {
                clear();
                Append(text);
            }

            void AssignShort(const char* text)
            {
                clear();
                FUN_14260caf0(this, text);
            }
        };

        // Raw std::vector<char> buffer layout without a member destructor, for out-of-line dtor types.
        struct RawCharVector : std::_Container_base0
        {
            char* _Myfirst;
            char* _Mylast;
            char* _Myend;

            RawCharVector() : _Myfirst(nullptr), _Mylast(nullptr), _Myend(nullptr)
            {
            }

            void clear()
            {
                _Orphan_all();
                _Mylast = _Myfirst;
            }

            unsigned __int64 capacity() const
            {
                return static_cast<unsigned __int64>(_Myend - _Myfirst);
            }
        };

        // Out-of-line destructor specialization for function-scoped FixedString<128> locals.
        class LongStringLocal
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            void clear()
            {
                m_length = 0;
                m_buffer[0] = 0;
                m_dynamicBuffer.clear();
            }

            LongStringLocal() : m_dynamicBuffer()
            {
                clear();
            }

            ~LongStringLocal()
            {
                FUN_1425909b0(this);
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        // Out-of-line destructor specialization for authorIdText (with out-of-line _Orphan_all in clear).
        class AuthorLongStringLocal
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            AuthorLongStringLocal() : m_dynamicBuffer()
            {
                m_length = 0;
                m_buffer[0] = 0;
                DAT_142c176f8(&m_dynamicBuffer);
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            ~AuthorLongStringLocal()
            {
                FUN_1425909b0(this);
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        // Temporary FixedString<128> whose inlined destructor calls _Orphan_all before deallocating.
        class LongStringWithOrphan
        {
        public:
            RawCharVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[128];

            ~LongStringWithOrphan()
            {
                if (m_dynamicBuffer._Myfirst != nullptr)
                {
                    DAT_142c176f8(&m_dynamicBuffer);
                    DAT_1465a34c0(m_dynamicBuffer._Myfirst);
                }
            }

            const char* c_str() const
            {
                return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
            }
        };

        template <class T, int Capacity, int Flag, class Allocator = StdAllocator<T> >
        class FixedVector
        {
        public:
            std::vector<T, Allocator> m_dynamic;
            unsigned __int64 m_size;
            typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type m_static[Capacity];

            FixedVector() : m_dynamic(), m_size(0)
            {
            }

            ~FixedVector()
            {
            }

            T* static_data()
            {
                return reinterpret_cast<T*>(m_static);
            }

            T* begin()
            {
                return !m_dynamic.empty() ? &m_dynamic[0] : static_data();
            }

            T* end()
            {
                return !m_dynamic.empty() ? &m_dynamic[0] + m_size : static_data() + m_size;
            }

            void clear_raw()
            {
                if (m_dynamic._Myfirst != m_dynamic._Mylast)
                    m_dynamic._Mylast = m_dynamic._Myfirst;
                m_size = 0;
            }

            void grow_raw(unsigned __int64 newCap)
            {
                if (newCap > static_cast<unsigned __int64>(-1) / sizeof(T))
                    std::_Xlength_error("vector<T> too long");
                unsigned __int64 curCap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                if (newCap <= curCap)
                    return;
                unsigned __int64 count = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                T* buf = static_cast<T*>(::operator new(newCap * sizeof(T)));
                for (unsigned __int64 i = 0; i < count; ++i)
                    ::new ((void*)(buf + i)) T(m_dynamic._Myfirst[i]);
                if (m_dynamic._Myfirst != nullptr)
                    DAT_1465a34c0(m_dynamic._Myfirst);
                m_dynamic._Myfirst = buf;
                m_dynamic._Mylast = buf + count;
                m_dynamic._Myend = buf + newCap;
            }

            void reserve_raw(unsigned __int64 count)
            {
                unsigned __int64 cap = (m_dynamic._Myfirst != m_dynamic._Mylast)
                    ? static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst)
                    : static_cast<unsigned __int64>(Capacity);
                if (count > cap)
                    grow_raw(count);
            }

            void push_back_raw(const T& value)
            {
                if (m_dynamic._Myfirst != m_dynamic._Mylast)
                {
                    if (&value < m_dynamic._Mylast && m_dynamic._Myfirst <= &value)
                    {
                        __int64 idx = &value - m_dynamic._Myfirst;
                        if (m_dynamic._Mylast == m_dynamic._Myend)
                        {
                            unsigned __int64 cap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                            grow_raw(cap + (cap >> 1) + 1);
                        }
                        ::new ((void*)m_dynamic._Mylast) T(m_dynamic._Myfirst[idx]);
                    }
                    else
                    {
                        if (m_dynamic._Mylast == m_dynamic._Myend)
                        {
                            unsigned __int64 cap = static_cast<unsigned __int64>(m_dynamic._Myend - m_dynamic._Myfirst);
                            grow_raw(cap + (cap >> 1) + 1);
                        }
                        ::new ((void*)m_dynamic._Mylast) T(value);
                    }
                    ++m_dynamic._Mylast;
                    m_size = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > static_cast<unsigned __int64>(Capacity))
                    {
                        grow_raw(required);
                        for (unsigned __int64 i = 0; i < m_size; ++i)
                        {
                            ::new ((void*)m_dynamic._Mylast) T(static_data()[i]);
                            ++m_dynamic._Mylast;
                        }
                        ::new ((void*)m_dynamic._Mylast) T(value);
                        ++m_dynamic._Mylast;
                        m_size = static_cast<unsigned __int64>(m_dynamic._Mylast - m_dynamic._Myfirst);
                    }
                    else
                    {
                        ::new ((void*)(static_data() + m_size)) T(value);
                        ++m_size;
                    }
                }
            }
        };

        // Platform FixedVector<Platform, 10, 1> using external vector growth helpers.
        class PlatformFixedVector
        {
        public:
            Platform* m_first;
            Platform* m_last;
            Platform* m_end;
            unsigned __int64 m_size;
            Platform m_static[10];

            void FUN_142596240(unsigned __int64 required);
            void FUN_142598e00(unsigned __int64 count);

            void FUN_14259a7c0(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 idx = &value - m_first;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, m_first[idx]);
                }
                else
                {
                    Platform copied = value;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, copied);
                }
                ++m_last;
            }

            void FUN_14259a850(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 idx = &value - m_first;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, m_first[idx]);
                }
                else
                {
                    Platform copied = value;
                    if (m_last == m_end)
                    {
                        unsigned __int64 count = static_cast<unsigned __int64>(m_last - m_first);
                        unsigned __int64 cap = static_cast<unsigned __int64>(m_end - m_first);
                        if (cap > static_cast<unsigned __int64>(-1) / sizeof(Platform) - 1)
                            std::_Xlength_error("vector<T> too long");
                        unsigned __int64 newCap = cap + (cap >> 1) + 1;
                        Platform* buf = static_cast<Platform*>(::operator new(newCap * sizeof(Platform)));
                        for (unsigned __int64 i = 0; i < count; ++i)
                            buf[i] = m_first[i];
                        if (m_first != nullptr)
                            DAT_1465a34c0(m_first);
                        m_first = buf;
                        m_last = buf + count;
                        m_end = buf + newCap;
                    }
                    construct_at(m_last, copied);
                }
                ++m_last;
            }

            bool empty_dynamic() const
            {
                return m_first == m_last;
            }

            unsigned __int64 dynamic_size() const
            {
                return static_cast<unsigned __int64>(m_last - m_first);
            }

            bool inside(const Platform* ptr) const
            {
                return ptr < m_last && m_first <= ptr;
            }

            static void construct_at(Platform* ptr, const Platform& value)
            {
                ::new ((void*)ptr) Platform(value);
            }

            void push_back_dynamic(const Platform& value)
            {
                if (inside(&value))
                {
                    __int64 index = &value - m_first;
                    if (m_last == m_end)
                        FUN_142598e00(1);
                    construct_at(m_last, m_first[index]);
                }
                else
                {
                    if (m_last == m_end)
                        FUN_142598e00(1);
                    construct_at(m_last, value);
                }
                ++m_last;
                m_size = dynamic_size();
            }

            void push_back(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        FUN_142596240(required);
                        FUN_14259a7c0(value);
                        m_size = dynamic_size();
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }

            void push_back_public(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        FUN_142596240(required);
                        push_back_dynamic(value);
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }

            void push_back_private(const Platform& value)
            {
                if (!empty_dynamic())
                {
                    push_back_dynamic(value);
                }
                else
                {
                    unsigned __int64 required = m_size + 1;
                    if (required > 10)
                    {
                        FUN_142596240(required);
                        FUN_14259a850(value);
                        m_size = dynamic_size();
                    }
                    else
                    {
                        construct_at(&m_static[required - 1], value);
                        ++m_size;
                    }
                }
            }
        };

        typedef FixedString<10, 1, 1> ContentIdString;
        typedef FixedString<16, 1, 1> PlatformNameString;
        typedef FixedString<40, 1, 1> AuthorIdString;
        typedef FixedString<50, 1, 1> LanguageString;
        typedef FixedString<64, 1, 1> CategoryString;
        typedef FixedString<128, 1, 1> LongString;
        typedef FixedString<512, 0, 0> ErrorMessageString;
    }

    struct JsonSubString
    {
        char* m_str;
        unsigned __int64 m_length;

        JsonSubString() : m_str(nullptr), m_length(0)
        {
        }

        void Set(const char* text, unsigned __int64 length)
        {
            m_str = const_cast<char*>(text);
            m_length = length;
        }

        _impl::CategoryString FUN_1426a8430() const;
        _impl::ContentIdString FUN_14262bbb0() const;
        _impl::LongString FUN_142635630() const
        {
            _impl::LongString out;
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += FUN_14262b9e0(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = FUN_14260e980(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                FUN_1426ac650(&out, &decoded, 1);
            }
            return out;
        }
        _impl::LongStringWithOrphan FUN_142635630();
        _impl::LongString FUN_142634be0() const
        {
            _impl::LongString out;
            const char* text = m_str;
            unsigned __int64 len = m_length;
            for (unsigned __int64 i = 0; i < len; ++i)
            {
                char c = text[i];
                FUN_1426ac650(&out, &c, 1);
            }
            return out;
        }

        void CopyToContentId(_impl::ContentIdString& out) const
        {
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += FUN_14262b9e0(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = FUN_14260e980(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                FUN_142594330(&out, &decoded, 1);
            }
        }

        void CopyToLanguage(_impl::LanguageString& out) const
        {
            char* cursor = m_str;
            char* end = cursor + m_length;
            bool escaped = false;
            for (; cursor != end; ++cursor)
            {
                char decoded;
                if (escaped)
                {
                    if (*cursor == 'u')
                    {
                        cursor += FUN_1426a24f0(cursor - 1, 6, &out) - 2;
                        escaped = false;
                        continue;
                    }
                    escaped = false;
                    decoded = FUN_14260e980(*cursor);
                }
                else if (*cursor == '\\')
                {
                    escaped = true;
                    continue;
                }
                else
                {
                    decoded = *cursor;
                }
                FUN_1425949a0(&out, &decoded, 1);
            }
        }
    };

    class ElementNode
    {
    public:
        unsigned __int64 m_type;
        JsonSubString m_name;
        unsigned __int64 m_value;
        unsigned __int64 m_flags;
        unsigned __int64 m_subType;
        unsigned __int64 m_childCount;
        ElementNode* m_children;
        unsigned __int64 m_reserved;

        int FUN_1426a1500(const char* key, _impl::FixedVector<const ElementNode*, 16, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
                out.push_back_raw(child);
            return err;
        }

        int FUN_1426310c0(const char* key, _impl::FixedVector<JsonSubString, 16, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
            {
                if (child->m_type != 1)
                {
                    out.clear_raw();
                    return 2;
                }
                JsonSubString s;
                s.m_str = child->m_name.m_str;
                s.m_length = child->m_name.m_length;
                out.push_back_raw(s);
            }
            return err;
        }

        int FUN_1426a1a70(const char* key, _impl::FixedVector<JsonSubString, 10, 1>& out) const
        {
            out.clear_raw();
            const ElementNode* arr = nullptr;
            int err = GetJsonElementHelper(this, key, reinterpret_cast<const void**>(&arr), 2);
            if (err != 0)
                return err;
            out.reserve_raw(arr->m_childCount);
            const ElementNode* child = arr->m_children;
            const ElementNode* endChild = child + arr->m_childCount;
            for (; child != endChild; ++child)
            {
                if (child->m_type != 1)
                {
                    out.clear_raw();
                    return 2;
                }
                JsonSubString s;
                s.m_str = child->m_name.m_str;
                s.m_length = child->m_name.m_length;
                out.push_back_raw(s);
            }
            return err;
        }
    };

    namespace _impl
    {
        // Out-of-line destructor wrapper for the function-scoped category vector.
        class CategoryVectorLocal
        {
        public:
            JsonSubString* m_first;
            JsonSubString* m_last;
            JsonSubString* m_end;
            unsigned __int64 m_size;
            std::aligned_storage<sizeof(JsonSubString), std::alignment_of<JsonSubString>::value>::type m_static[40];

            CategoryVectorLocal() : m_first(nullptr), m_last(nullptr), m_end(nullptr), m_size(0)
            {
            }

            ~CategoryVectorLocal()
            {
                FUN_14262f930(this);
            }

            JsonSubString* static_data()
            {
                return reinterpret_cast<JsonSubString*>(m_static);
            }

            JsonSubString* begin()
            {
                return m_first != m_last ? m_first : static_data();
            }

            JsonSubString* end()
            {
                return m_first != m_last ? m_first + m_size : static_data() + m_size;
            }
        };

        // Out-of-line ctor/dtor/accessors wrapper for the 32-element price node vector.
        class PriceNodeVectorLocal
        {
        public:
            ElementNode** m_first;
            ElementNode** m_last;
            ElementNode** m_end;
            unsigned __int64 m_size;
            ElementNode* m_static[32];

            PriceNodeVectorLocal()
            {
                FUN_142664e20(this);
            }

            ~PriceNodeVectorLocal()
            {
                FUN_1426653d0(this);
            }

            unsigned __int64 size()
            {
                return FUN_1426674f0(this);
            }

            ElementNode** begin()
            {
                return static_cast<ElementNode**>(FUN_1426b25e0(this));
            }

            ElementNode** end()
            {
                return static_cast<ElementNode**>(FUN_1426b2f40(this));
            }
        };
    }

    struct MediaImageFile
    {
        unsigned char m_storage[376];
    };

    struct MediaImage
    {
        _impl::FixedString<70, 1, 1> m_name;
        _impl::FixedVector<MediaImageFile, 3, 1> m_files;
    };

    struct MediaLink
    {
        _impl::FixedString<70, 1, 1> m_name;
        int m_linkType;
        _impl::FixedString<300, 1, 1> m_url;
    };

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1> m_id;
        int m_version;
        _impl::FixedString<32, 1, 1> m_versionName;
        _impl::FixedString<512, 1, 0> m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1> m_published;
        _impl::FixedString<33, 1, 1> m_updated;
    };

    namespace VCCS
    {
        struct Price
        {
            unsigned char m_storage[0x710];

            ~Price()
            {
                FUN_142622850(this);
            }
        };
    }

    class UgcContent
    {
    public:
        _impl::FixedString<10, 1, 1> m_contentId;                                 // +0x0000
        _impl::FixedString<128, 1, 1> m_name;                                     // +0x0030
        _impl::FixedString<512, 1, 0> m_description;                              // +0x00D0
        _impl::FixedString<128, 1, 1> m_product;                                  // +0x02F0
        _impl::FixedString<33, 1, 1> m_published;                                 // +0x0390
        _impl::FixedString<33, 1, 1> m_updated;                                   // +0x03D8
        _impl::FixedVector<_impl::CategoryString, 40, 1> m_categories;            // +0x0420
        _impl::FixedVector<_impl::ContentIdString, 16, 1> m_requiredMods;         // +0x1340
        _impl::FixedVector<_impl::LongString, 16, 1> m_requiredDlc;               // +0x1660
        _impl::FixedString<50, 1, 1> m_language;                                  // +0x2080
        _impl::PlatformFixedVector m_platforms;                                   // +0x20D8
        int m_entitlementId;                                                      // +0x2120
        _impl::FixedString<40, 1, 1> m_authorId;                                  // +0x2128
        _impl::FixedString<64, 1, 1> m_username;                                  // +0x2170
        int m_projectId;                                                          // +0x21D0
        int m_branchId;                                                           // +0x21D4
        int m_version;                                                            // +0x21D8
        unsigned __int64 m_fileSize;                                              // +0x21E0
        _impl::FixedString<256, 1, 1> m_urlPreview;                               // +0x21E8
        unsigned __int64 m_previewSize;                                           // +0x2308
        int m_viewCount;                                                          // +0x2310
        int m_followerCount;                                                      // +0x2314
        int m_likeCount;                                                          // +0x2318
        float m_rating;                                                           // +0x231C
        int m_ratingCount;                                                        // +0x2320
        bool m_isPublished;                                                       // +0x2324
        bool m_isSubscribed;                                                      // +0x2325
        bool m_isPublic;                                                          // +0x2326
        bool m_canBeMarkedPublic;                                                 // +0x2327
        _impl::FixedString<33, 1, 1> m_canBeMarkedPublicDate;                     // +0x2328
        bool m_isWip;                                                             // +0x2370
        int m_downloadCount;                                                      // +0x2374
        int m_weekDownloadCount;                                                  // +0x2378
        bool m_isBrief;                                                           // +0x237C
        _impl::FixedVector<MediaImage, 10, 1> m_mediaImages;                      // +0x2380
        _impl::FixedVector<MediaLink, 10, 1> m_mediaLinks;                        // +0x55E0
        _impl::FixedVector<UgcReleaseNote, 10, 1> m_releaseNotes;                 // +0x69E0
        _impl::PlatformFixedVector m_publicPlatforms;                             // +0x86A0
        _impl::PlatformFixedVector m_privatePlatforms;                            // +0x86E8
        bool m_cc_isCreationClubContent;                                          // +0x8730
        int m_cc_catalogItemId;                                                   // +0x8734
        _impl::FixedVector<VCCS::Price, 8, 1> m_priceList;                        // +0x8738
        bool m_isBundle;                                                          // +0xBFD8

        // Q14: the platform is taken by value; this reproduces the shared frame slot of the platform loop
        void AddPlatform(Platform p) { m_platforms.push_back(p); }
        void AddPublicPlatform(const Platform& p) { m_publicPlatforms.push_back_public(p); }
        void AddPrivatePlatform(const Platform& p) { m_privatePlatforms.push_back_private(p); }
        _impl::FixedString<10, 1, 1>& GetContentId() { return m_contentId; }
        _impl::FixedString<128, 1, 1>& GetName() { return m_name; }
        _impl::FixedString<512, 1, 0>& GetDescription() { return m_description; }
        _impl::FixedString<128, 1, 1>& GetProduct() { return m_product; }
        _impl::FixedString<33, 1, 1>& GetPublished() { return m_published; }
        _impl::FixedString<33, 1, 1>& GetUpdated() { return m_updated; }
        _impl::FixedVector<_impl::CategoryString, 40, 1>& GetCategories() { return m_categories; }
        _impl::FixedVector<_impl::ContentIdString, 16, 1>& GetRequiredMods() { return m_requiredMods; }
        _impl::FixedVector<_impl::LongString, 16, 1>& GetRequiredDlc() { return m_requiredDlc; }
        _impl::FixedString<50, 1, 1>& GetLanguage() { return m_language; }
        void SetEntitlementId(int v) { m_entitlementId = v; }
        _impl::FixedString<40, 1, 1>& GetAuthorId() { return m_authorId; }
        _impl::FixedString<64, 1, 1>& GetUsername() { return m_username; }
        void SetProjectId(int v) { m_projectId = v; }
        void SetBranchId(int v) { m_branchId = v; }
        void SetVersion(int v) { m_version = v; }
        void SetFileSize(unsigned __int64 v) { m_fileSize = v; }
        _impl::FixedString<256, 1, 1>& GetUrlPreview() { return m_urlPreview; }
        void SetPreviewSize(unsigned __int64 v) { m_previewSize = v; }
        void SetViewCount(int v) { m_viewCount = v; }
        void SetFollowerCount(int v) { m_followerCount = v; }
        void SetLikeCount(int v) { m_likeCount = v; }
        void SetRating(float v) { m_rating = v; }
        void SetRatingCount(int v) { m_ratingCount = v; }
        void SetIsPublished(bool v) { m_isPublished = v; }
        void SetIsSubscribed(bool v) { m_isSubscribed = v; }
        void SetIsPublic(bool v) { m_isPublic = v; }
        _impl::FixedString<33, 1, 1>& GetCanBeMarkedPublicDate() { return m_canBeMarkedPublicDate; }
        void SetDownloadCount(int v) { m_downloadCount = v; }
    };

    // 64-bit error enum (the decorated name of the target takes BNetError as an enum); enumerator names are stand-ins
    enum BNetError : unsigned __int64
    {
        BNetError_None = 0,
        BNetError_InvalidData = 0x2000000000005
    };

    struct UgcConverter
    {
        // src: PDB 1.10.155 0x1426ad610
        static void ConvertContent(const ElementNode* node, bool allowMissing, UgcContent& content, BNetError& error,
                                   _impl::ErrorMessageString& message);
    };
}

extern bnet::VCCS::Price FUN_1426a99b0();

using bnet::_impl::AuthorLongStringLocal;
using bnet::_impl::CategoryVectorLocal;
using bnet::_impl::ErrorMessageString;
using bnet::_impl::FixedString;
using bnet::_impl::FixedVector;
using bnet::_impl::LongStringLocal;
using bnet::_impl::PlatformNameString;
using bnet::_impl::PriceNodeVectorLocal;
using bnet::ElementNode;
using bnet::JsonSubString;
using bnet::Platform;
using bnet::UgcContent;

// Q14: the platform state lookup and its missing-state message sit in a small helper; this keeps the two platform error tails separate
inline bool ReadPlatformState(const ElementNode* platformNode, int& state, ErrorMessageString& message)
{
    if (FUN_14269f8a0(platformNode, DAT_142e7ea14, &state) != 0)
    {
        message.Assign(DAT_14306ddb0);
        return false;
    }
    return true;
}

// Q14: the missing-field option is carried in a small local object with a constructor; this reproduces the frame and the saved-register layout
struct ConvertOptions
{
    bool allowMissing;

    explicit ConvertOptions(bool allow) : allowMissing(allow)
    {
    }
};
// src: PDB 1.10.155 0x1426ad610
void bnet::UgcConverter::ConvertContent(const ElementNode* node, bool allowMissing, UgcContent& content,
                                        BNetError& error, ErrorMessageString& message)
{
    const ConvertOptions options(allowMissing);
    error = BNetError_InvalidData;

    LongStringLocal contentIdText;

    JsonSubString contentIdValue;

    if (FUN_1426a0030(node, DAT_143052db8, &contentIdValue) != 0)
    {
        int contentIdNumber = 0;
        if (FUN_14269f8a0(node, DAT_143052db8, &contentIdNumber) != 0)
        {
            message.Assign(DAT_14306d818);
            return;
        }
        FUN_14262b1f0(&contentIdText, DAT_14306d84c, contentIdNumber);
        contentIdValue.m_str = const_cast<char*>(contentIdText.c_str());
        contentIdValue.m_length = contentIdText.m_length;
    }

    contentIdValue.CopyToContentId(content.GetContentId());

    JsonSubString nameValue;
    if (FUN_1426a0030(node, DAT_142d1edac, &nameValue) != 0)
    {
        message.Assign(DAT_14306d858);
        return;
    }
    FUN_142634ca0(&nameValue, &content.GetName());

    JsonSubString descriptionValue;
    if (FUN_1426a0030(node, DAT_142d1bce0, &descriptionValue) != 0 && !options.allowMissing)
    {
        message.Assign(DAT_14306d888);
        return;
    }
    FUN_1426a0fc0(&descriptionValue, &content.GetDescription());

    JsonSubString productValue;
    if (FUN_1426a0030(node, DAT_143054e28, &productValue) != 0 && !options.allowMissing)
    {
        message.Assign(DAT_14306d8c0);
        return;
    }
    FUN_142634ca0(&productValue, &content.GetProduct());

    JsonSubString publishedValue;
    FUN_1426a0030(node, DAT_14306d8f0, &publishedValue);
    FUN_1426a1070(&publishedValue, &content.GetPublished());

    JsonSubString updatedValue;
    if (FUN_1426a0030(node, DAT_14306d900, &updatedValue) != 0)
    {
        message.Assign(DAT_14306d908);
        return;
    }
    FUN_1426a1070(&updatedValue, &content.GetUpdated());

    CategoryVectorLocal categoryValues;
    if (FUN_14262ee50(node, DAT_1430543b0, &categoryValues) == 0)
    {
        JsonSubString* category = categoryValues.begin();
        JsonSubString* categoryEnd = categoryValues.end();
        for (; category != categoryEnd; ++category)
        {
            FUN_14259a530(&content.GetCategories(), category->FUN_1426a8430());
        }
    }

    {
        FixedVector<const ElementNode*, 16, 1> requiredModNodes;
        if (node->FUN_1426a1500(DAT_143054420, requiredModNodes) == 0)
        {
            const ElementNode** requiredMod = requiredModNodes.begin();
            const ElementNode** requiredModEnd = requiredModNodes.end();
            for (; requiredMod != requiredModEnd; ++requiredMod)
            {
                JsonSubString requiredModId;
                if (FUN_1426a0030(*requiredMod, DAT_143052db8, &requiredModId) != 0)
                {
                    message.Assign(DAT_14306d940);
                    return;
                }
                FUN_14263c4d0(&content.GetRequiredMods(), requiredModId.FUN_14262bbb0());
            }
        }
    }

    {
        FixedVector<JsonSubString, 16, 1> dlcValues;
        if (node->FUN_1426310c0(DAT_143054430, dlcValues) == 0)
        {
            const JsonSubString* dlc = dlcValues.begin();
            const JsonSubString* dlcEnd = dlcValues.end();
            for (; dlc != dlcEnd; ++dlc)
            {
                FUN_1426b3860(&content.GetRequiredDlc(), dlc->FUN_142635630());
            }
        }
    }

    JsonSubString languageValue;
    if (FUN_1426a0030(node, DAT_142d13070, &languageValue) == 0)
    {
        languageValue.CopyToLanguage(content.GetLanguage());
    }

    {
        FixedVector<JsonSubString, 10, 1> platformValues;
        if (node->FUN_1426a1a70(DAT_1430567e8, platformValues) == 0)
        {
            JsonSubString* platform = platformValues.begin();
            JsonSubString* platformEnd = platformValues.end();
            for (; platform != platformEnd; ++platform)
            {
                content.AddPlatform(static_cast<Platform>(FUN_142634440(platform->FUN_142634be0().c_str())));
            }
        }
    }

    {
        ElementNode* platformData;
        if (FUN_14269fb10(node, DAT_14306d988, reinterpret_cast<void**>(&platformData)) == 0)
        {
            ElementNode* platformNode = platformData->m_children;
            ElementNode* platformNodeEnd = platformNode + platformData->m_childCount;
            for (; platformNode != platformNodeEnd; ++platformNode)
            {
                const Platform platform = static_cast<Platform>(FUN_142634440(
                    PlatformNameString(platformNode->m_name.m_str, platformNode->m_name.m_length).c_str()));

                int platformState;
                if (!ReadPlatformState(platformNode, platformState, message))
                    return;
                switch (platformState)
                {
                case 0:
                    content.AddPrivatePlatform(platform);
                    break;
                case 1:
                    content.AddPublicPlatform(platform);
                    break;
                default:
                    message.Assign(DAT_14306ddf8);
                    return;
                }
            }
        }
    }

    int entitlementId = -1;
    if (FUN_14269f8a0(node, DAT_143054468, &entitlementId) != 0 && !options.allowMissing)
    {
        message.Assign(DAT_14306d998);
        return;
    }
    content.SetEntitlementId(entitlementId);

    AuthorLongStringLocal authorIdText;

    JsonSubString authorIdValue;
    if (FUN_1426a0030(node, DAT_14306d9d0, &authorIdValue) != 0 && !options.allowMissing)
    {
        int authorIdNumber = 0;
        if (FUN_14269f8a0(node, DAT_14306d9d0, &authorIdNumber) != 0)
        {
            message.AssignShort(DAT_14306d9e0);
            return;
        }
        FUN_14262b1f0(&authorIdText, DAT_14306d84c, authorIdNumber);
        authorIdValue.Set(authorIdText.c_str(), authorIdText.m_length);
    }
    FUN_1426629d0(&authorIdValue, &content.GetAuthorId());

    JsonSubString usernameValue;
    if (FUN_1426a0030(node, DAT_14305cd08, &usernameValue) != 0)
    {
        message.Assign(DAT_14306da18);
        return;
    }
    FUN_142624c00(&usernameValue, &content.GetUsername());

    int projectId = -1;
    int branchId = -1;
    if (FUN_14269f8a0(node, DAT_14306da48, &branchId) != 0)
    {
        branchId = -1;
    }
    else if (FUN_14269f8a0(node, DAT_14306da58, &projectId) != 0)
    {
        projectId = 20;
    }
    content.SetProjectId(projectId);
    content.SetBranchId(branchId);

    int version = -1;
    if (FUN_14269f8a0(node, DAT_142d13068, &version) != 0)
    {
        message.AssignShort(DAT_14306da68);
        return;
    }
    content.SetVersion(version);

    unsigned __int64 fileSize = 0;
    if (FUN_1426a0070(node, DAT_14306da98, &fileSize) != 0)
    {
        fileSize = 0;
        JsonSubString fileSizeValue;
        if (FUN_1426a0030(node, DAT_14306da98, &fileSizeValue) == 0)
        {
            int fileSizeNumber = atoi(fileSizeValue.FUN_142635630().c_str());
            fileSize = static_cast<unsigned __int64>(std::max(0, fileSizeNumber));
        }
    }
    content.SetFileSize(fileSize);

    JsonSubString previewValue;
    if (FUN_1426a0030(node, DAT_14306daa8, &previewValue) != 0)
    {
        previewValue.m_str = nullptr;
        previewValue.m_length = 0;
    }
    FUN_1426a0e60(&previewValue, &content.GetUrlPreview());

    unsigned __int64 previewSize = 0;
    if (FUN_14269ff50(node, DAT_14306dac0, &previewSize) != 0)
    {
        previewSize = 0;
        if (previewValue.m_length != 0)
        {
            message.AssignShort(DAT_14306dad8);
            return;
        }
    }
    content.SetPreviewSize(previewSize);

    int viewCount = 0;
    if (FUN_14269f8a0(node, DAT_14306db18, &viewCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306db28);
        return;
    }
    content.SetViewCount(viewCount);

    int followerCount = 0;
    if (FUN_14269f8a0(node, DAT_14306db60, &followerCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306db70);
        return;
    }
    content.SetFollowerCount(followerCount);

    int likeCount = 0;
    if (FUN_14269f8a0(node, DAT_14306dba8, &likeCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306dbb8);
        return;
    }
    content.SetLikeCount(likeCount);

    double rating = 0.0;
    FUN_14269f800(node, DAT_142d20894, &rating);
    content.SetRating(static_cast<float>(rating));

    int ratingCount = 0;
    FUN_14269f8a0(node, DAT_14306dbf0, &ratingCount);
    content.SetRatingCount(ratingCount);

    bool isPublished = true;
    FUN_14269f780(node, DAT_143054638, &isPublished);
    content.SetIsPublished(isPublished);

    bool isSubscribed = true;
    if (FUN_14269f780(node, DAT_14306dc00, &isSubscribed) != 0)
    {
        message.AssignShort(DAT_14306dc10);
        return;
    }
    content.SetIsSubscribed(isSubscribed);

    bool isPublic = true;
    FUN_14269f780(node, DAT_143054628, &isPublic);
    content.SetIsPublic(isPublic);

    if (FUN_14269f780(node, DAT_14306dc48, &content.m_canBeMarkedPublic) != 0)
        content.m_canBeMarkedPublic = true;

    {
        JsonSubString publicDateValue;
        FUN_1426a0030(node, DAT_14306dc60, &publicDateValue);
        FUN_1426a1070(&publicDateValue, &content.GetCanBeMarkedPublicDate());
    }

    if (FUN_14269f780(node, DAT_143054440, &content.m_isWip) != 0)
        content.m_isWip = false;

    int downloadCount = 0;
    if (FUN_14269f8a0(node, DAT_14306dc78, &downloadCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306dc90);
        return;
    }
    content.SetDownloadCount(downloadCount);

    int weekDownloadCount = 0;
    if (FUN_14269f8a0(node, DAT_14306dcd0, &weekDownloadCount) != 0 && !options.allowMissing)
    {
        message.AssignShort(DAT_14306dce8);
        return;
    }
    FUN_1426b0d00(&content, weekDownloadCount);
    FUN_1426b0c30(&content, options.allowMissing);

    ElementNode* mediaNode = nullptr;
    if (FUN_14269fb10(node, DAT_14306dd24, reinterpret_cast<void**>(&mediaNode)) == 0)
    {
        void* mediaLinks = FUN_1426b0680(&content);
        void* mediaImages = FUN_1426b0670(&content);
        FUN_1426d66f0(FUN_1426266b0(mediaNode), mediaImages, mediaLinks, &error, &message);
        if (error != BNetError_None)
            return;
    }

    FUN_1426af680(node, FUN_1426b08e0(&content), &error, &message);
    if (error != BNetError_None)
        return;

    if (FUN_14269f780(node, DAT_143054444, &content.m_cc_isCreationClubContent) != 0)
        content.m_cc_isCreationClubContent = false;

    if (FUN_142570e80(&content))
    {
        if (FUN_14269f8a0(node, DAT_143069110, &content.m_cc_catalogItemId) != 0)
        {
            FUN_142681fc0(&message, DAT_14306dd30);
            return;
        }

        PriceNodeVectorLocal priceNodes;
        if (FUN_142662bd0(node, DAT_14306dd68, &priceNodes) != 0)
        {
            ElementNode* priceNode = nullptr;
            if (FUN_14269fb10(node, DAT_142d1f800, reinterpret_cast<void**>(&priceNode)) == 0)
            {
                FUN_1426b39a0(&content.m_priceList, FUN_1426a99b0());
                FUN_1426d8560(priceNode, FUN_1426b2420(&content.m_priceList), &error, &message);
                if (error != BNetError_None)
                    return;
            }
            else
            {
                error = BNetError_InvalidData;
                FUN_142681fc0(&message, DAT_14306dd70);
                return;
            }
        }
        else
        {
            FUN_1426b4540(&content.m_priceList, priceNodes.size());
            ElementNode** priceNodeIt = priceNodes.begin();
            ElementNode** priceNodeEnd = priceNodes.end();
            for (; priceNodeIt != priceNodeEnd; ++priceNodeIt)
            {
                ElementNode* priceNode = *priceNodeIt;
                FUN_1426b39a0(&content.m_priceList, FUN_1426a99b0());
                FUN_1426d8560(priceNode, FUN_1426b2420(&content.m_priceList), &error, &message);
                if (error != BNetError_None)
                    return;
            }
        }
    }

    if (FUN_14269f780(node, DAT_143054460, &content.m_isBundle) != 0)
        content.m_isBundle = false;

    error = BNetError_None;
}
}   // namespace f4m_1426ad610
