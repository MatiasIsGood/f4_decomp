// src/f4staging/f4blk_1426d0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426db360
namespace f4m_1426db360 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    const T* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            FUN_1426dbca0(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void FUN_1426dbca0(size_t auiCount);
    // Appends by moving (push_back).
    void FUN_1426dbac0(T&& arValue);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        FUN_1425fc510(apText, FUN_14259b740(apText));
        return *this;
    }

    // Appends text (FixedString::Append).
    void FUN_1425fc510(const char* apText, size_t auiLength);
    // char_traits length.
    static size_t FUN_14259b740(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString(FixedString&& arOther);
    ~FixedString()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail

typedef _detail::FixedString<char, 32, 1, 1, StdAllocator<char> > ShortString;

}  // namespace _impl
}  // namespace bnet

// The document's url string.  src: f4decomp_symbols.json (its move constructor)
struct FixedString_1426a9130 {
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x48];
};

// The document's full name string.  src: f4decomp_symbols.json (its move constructor)
struct FixedString_1426a90a0 {
    FixedString_1426a90a0(FixedString_1426a90a0&& arOther);
    ~FixedString_1426a90a0()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

namespace bnet {

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // The text as the url string.
    FixedString_1426a9130 FUN_1426db0a0() const;
    // The text as a short string.
    _impl::ShortString FUN_1426c5240() const;
    // The text as the full name string.
    FixedString_1426a90a0 FUN_1426c5290() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named int child.
    ErrorCode FUN_14269f8a0(const char* apName, int* apValue) const;
    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, StringRef* apValue) const;
};

namespace _impl {

// A legal document: its id, url, type and name.  The symbol map names its out-of-line destructor
// HttpRequestSlot (identical code folded), so the type carries that name.  src: f4decomp_symbols.json, layout
// from the code
struct HttpRequestSlot {
    HttpRequestSlot(int aiId, FixedString_1426a9130&& arUrl, ShortString&& arType, FixedString_1426a90a0&& arName)
        : iId(aiId), kUrl(static_cast<FixedString_1426a9130&&>(arUrl)), kType(static_cast<ShortString&&>(arType)),
          kName(static_cast<FixedString_1426a90a0&&>(arName)), uiUnkF8(0), uiUnk100(0), cUnk108(0), uiUnk110(0),
          uiUnk118(0), uiUnk120(0)
    {
    }
    ~HttpRequestSlot();

    int iId;                        // 000
    FixedString_1426a9130 kUrl;     // 008
    ShortString kType;              // 070
    FixedString_1426a90a0 kName;    // 0b0
    uint64_t uiUnkF8;               // 0f8
    uint64_t uiUnk100;              // 100
    char cUnk108;                   // 108
    uint64_t uiUnk110;              // 110
    uint64_t uiUnk118;              // 118
    uint64_t uiUnk120;              // 120
};

}  // namespace _impl

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_pObject(0), m_pDeleter(0) {}
    UniquePtr(T* apObject, Deleter apDeleter) : m_pObject(apObject), m_pDeleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodes;
typedef bnet::_impl::FixedVector<bnet::_impl::HttpRequestSlot, 5, 1, bnet::_impl::StdAllocator<bnet::_impl::HttpRequestSlot> > LegalDocuments;
typedef bnet::_impl::TextBuffer<0x200> ErrorText;

// bnet::UniquePtr of the documents, named after its destructor.
class FUN_1425bdfa0 {
public:
    FUN_1425bdfa0() : m_pObject(0), m_pDeleter(0) {}
    FUN_1425bdfa0(bnet::UniquePtr<LegalDocuments>&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
    ~FUN_1425bdfa0();

    LegalDocuments* m_pObject;
    void (*m_pDeleter)(LegalDocuments*);
};
typedef FUN_1425bdfa0 LegalDocumentsPtr;

namespace bnet {
class LegalConverter {
public:
    static LegalDocumentsPtr CreateLegalDocs(const ElementNodes& arNodes, BNetError& arError, ErrorText& arErrorText);
};
}

// Destroys the documents and frees them through the SDK.
void FUN_142651670(LegalDocuments* apObject);

// bnet::_impl::UniquePtrFactory::Create: owns a new object, to be freed through the SDK.
// @f4-second-body 0x1426513c0
bnet::UniquePtr<LegalDocuments> FUN_1426513c0(LegalDocuments* apObject)
{
    return bnet::UniquePtr<LegalDocuments>(apObject, &FUN_142651670);
}

// "url", "doctype", "full_name", "id" and their "not found" messages.
extern const char DAT_142ec6cc8[];
extern const char DAT_143078a48[];
extern const char DAT_143078a50[];
extern const char DAT_143078a70[];
extern const char DAT_143078a80[];
extern const char DAT_142d124d8[];
extern const char DAT_143071778[];

// Reads the legal documents: id, url, type and full name of each.
// src: PDB 1.10.155 0x1426db360
LegalDocumentsPtr bnet::LegalConverter::CreateLegalDocs(const ElementNodes& arNodes, BNetError& arError, ErrorText& arErrorText)
{
    bnet::UniquePtr<LegalDocuments> spDocuments = FUN_1426513c0(
        new (DAT_1465a34b8(sizeof(LegalDocuments))) LegalDocuments);
    LegalDocuments* pDocuments = spDocuments.m_pObject;
    pDocuments->reserve(arNodes.size());
    for (const bnet::ElementNode* const* pNode = arNodes.begin(), * const* pEnd = arNodes.end(); pNode != pEnd; ++pNode) {
        const bnet::ElementNode* pDocument = *pNode;
        if (!pDocument) {
            arError = static_cast<BNetError>(0x0001000000000004ull);
            return LegalDocumentsPtr();
        }
        bnet::StringRef kUrl;
        pDocument->FUN_1426a0030(DAT_142ec6cc8, &kUrl);
        bnet::StringRef kType;
        if (pDocument->FUN_1426a0030(DAT_143078a48, &kType) != bnet::ElementNode::kOK) {
            arError = static_cast<BNetError>(0x0002000000000005ull);
            arErrorText = DAT_143078a50;
            return LegalDocumentsPtr();
        }
        bnet::StringRef kName;
        if (pDocument->FUN_1426a0030(DAT_143078a70, &kName) != bnet::ElementNode::kOK) {
            arError = static_cast<BNetError>(0x0002000000000005ull);
            arErrorText = DAT_143078a80;
            return LegalDocumentsPtr();
        }
        int iId;
        if (pDocument->FUN_14269f8a0(DAT_142d124d8, &iId) != bnet::ElementNode::kOK) {
            arError = static_cast<BNetError>(0x0002000000000005ull);
            arErrorText = DAT_143071778;
            return LegalDocumentsPtr();
        }
        pDocuments->FUN_1426dbac0(bnet::_impl::HttpRequestSlot(iId, kUrl.FUN_1426db0a0(), kType.FUN_1426c5240(),
            kName.FUN_1426c5290()));
    }
    return static_cast<bnet::UniquePtr<LegalDocuments>&&>(spDocuments);
}
}   // namespace f4m_1426db360
