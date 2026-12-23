// src/f4staging/f4blk_142690000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>

// @f4 0x14269b060
namespace f4m_14269b060 {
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
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    const T* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Unescapes into a string.
    void FUN_142634ca0(_impl::HeapString<0x80>* apText) const;

    const char* pText;
    size_t uiLength;
};


// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, StringRef* apValue) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_FUN_1426997d0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_1426997d0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

// The depot's file list: a fixed vector (its element type is not needed here).
struct Unknown14269b060FileList {
    void* pFirst;                       // 00
    void* pLast;                        // 08
    void* pEnd;                         // 10
    size_t uiSize;                      // 18
    uint64_t auiFixed[0x230 / 8];       // 20 inline elements
};

// A depot's file information: where it is stored and its files.  src: f4decomp_symbols.json (ParseFileList),
// layout from its constructor
struct FileInfo {
    int iUnk00;                                     // 000
    int iUnk04;                                     // 004
    uint64_t uiUnk08;                               // 008
    bnet::_impl::HeapString<0x60> kUnk10;           // 010
    bnet::_impl::HeapString<0x80> kStorageUrl;      // 090
    bnet::_impl::HeapString<0x40> kUnk130;          // 130
    Unknown14269b060FileList kFiles;                // 190
};

// The file information, built by its out-of-line constructor.  src: f4decomp_symbols.json
struct Object_14269a960 : FileInfo {
    Object_14269a960() throw();
};

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 1, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > Unknown14269b060Nodes;

// A value that may be unset.
template <class T>
struct Unknown14269b060Optional {
    Unknown14269b060Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown14269b060Callback {
    char acHeader[0x10];
    Unknown14269b060Optional<bnet::UniquePtr<Object_14269a960> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_14269bca0::OnHttpError)
struct HttpResp_14269bca0 {
    // The HTTP-level error code.
    int FUN_142682670();
    // Whether the request failed.
    bool FUN_142682e30();
    // The parsed reply.
    const bnet::ElementNode* FUN_142682760();

    int iUnk00;
    int iStatus;    // 04
};

// The bnet result of an HTTP status.  src: f4decomp_symbols.json
uint64_t HttpStatusToResult(int aiStatus, int aiError, int aiUnused);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> FUN_142699bc0(Unknown14269b060Callback** appCallback);

// "depot_list", "storage_url" and their "not found" messages.
extern const char DAT_14306b660[];
extern const char DAT_14306b670[];
extern const char DAT_14306b690[];
extern const char DAT_14306b6a0[];

// Parses a depot's file list; reports what is missing through its error hook.  src: f4decomp_symbols.json
class FileListParser {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);
};

// Parses the file list element into the file information.  src: f4decomp_symbols.json
uint64_t ParseFileList(FileListParser* apParser, const bnet::ElementNode* apNode, FileInfo* apInfo);

// A request handler.  src: f4decomp_symbols.json (ReqHandler_14269bca0::OnHttpError)
class ReqHandler_14269bca0 : public FileListParser {
public:

    void OnHttpError(HttpResp_14269bca0* apResp);

    // Handles the depot reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_14269b060(HttpResp_14269bca0* apResp);

    char acData[0x22640];
    Unknown14269b060Callback* m_pCallback;      // 22648
};

// Handles the depot reply: reports HTTP errors, reads the storage url and the one depot's file list into new file
// information and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_14269bca0::FUN_14269b060(HttpResp_14269bca0* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = HttpStatusToResult(iStatus, apResp->FUN_142682670(), 0);
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    Unknown14269b060Nodes kNodes;
    if (apResp->FUN_142682760()->GetElementNodeArray(DAT_14306b660, kNodes) != bnet::ElementNode::kOK) {
        SetError(DAT_14306b670);
        return MakeResult(0x0002000000000005ull);
    }
    if (kNodes.size() != 1) {
        return MakeResult(0x0017000000000004ull);
    }
    bnet::UniquePtrTemp_FUN_1426997d0<Object_14269a960> spInfo(new (DAT_1465a34b8(sizeof(Object_14269a960))) Object_14269a960);
    bnet::StringRef kStorageUrl;
    if (apResp->FUN_142682760()->FUN_1426a0030(DAT_14306b690, &kStorageUrl) != bnet::ElementNode::kOK) {
        SetError(DAT_14306b6a0);
        return MakeResult(0x0002000000000005ull);
    }
    Object_14269a960* pInfo = spInfo.m_pObject;
    kStorageUrl.FUN_142634ca0(&pInfo->kStorageUrl);
    uint64_t uiError = ParseFileList(this, *kNodes.begin(), pInfo);
    if (uiError != 0) {
        return MakeResult(uiError);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Object_14269a960>&&>(spInfo);
    return FUN_142699bc0(&m_pCallback);
}
}   // namespace f4m_14269b060

// @f4 0x14269b690
namespace f4m_14269b690 {
extern void* (__cdecl* DAT_1465a34b8)(uint64_t);
extern void (__cdecl* DAT_1465a34c0)(void*);

void FUN_1426254b0(const void* apFirst, const void* apLast, void* apDest);

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*); }

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    DAT_1465a34c0(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)DAT_1465a34b8(auiCount * sizeof(T));
                FUN_1426254b0(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    DAT_1465a34c0(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)((T*)aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode FUN_14269fb20(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = FUN_14269fb20(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

// File fields and diagnostic method named from their JSON strings.
struct FileInfo {
    uint32_t fileId;
    uint32_t propertiesId;
};

class FileListParser {
public:
    // Names of the preceding virtual methods are unknown.
    virtual void UnknownVirtual00() = 0;
    virtual void UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0;
    virtual void UnknownVirtual28() = 0;
    virtual void ReportError(const char*) = 0;
};

bnet::ElementNode::ErrorCode FUN_14269f8a0(const bnet::ElementNode*, const char*, uint32_t*);
uint64_t FUN_14269b790(FileListParser*, const bnet::ElementNode*, FileInfo*);

// src: reasoned from "file_list" and "properties_id"
uint64_t ParseFileList(FileListParser* parser, const bnet::ElementNode* json, FileInfo* file)
{
    bnet::ElementNodeVector nodes;
    if (json->GetElementNodeArray("file_list", nodes) != bnet::ElementNode::kOk) {
        parser->ReportError("\"file_list\" not found in Json");
        return 0x2000000000005ULL;
    }
    if (FUN_14269f8a0(json, "properties_id", &file->propertiesId) != bnet::ElementNode::kOk) {
        parser->ReportError("\"properties_id\" not found in Json");
        return 0x2000000000005ULL;
    }
    if (nodes.uiSize != 1)
        return 0x17000000000004ULL;
    return FUN_14269b790(parser, *nodes.begin(), file);
}
}   // namespace f4m_14269b690

// @f4 0x14269b790
namespace f4m_14269b790 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

// Inline element storage: raw bytes, or a plain array for pointers.
template <class T, int N>
struct FixedStorage {
    __declspec(align(8)) char acBytes[N * sizeof(T)];
    T* Get() { return reinterpret_cast<T*>(acBytes); }
    const T* Get() const { return reinterpret_cast<const T*>(acBytes); }
};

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

    __forceinline T& operator[](size_t auiIndex) { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    // Resizes to the count.
    void FUN_14269c7d0(size_t auiCount);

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
    T* const& operator[](size_t auiIndex) const { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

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

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void FUN_1425fc510(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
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
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Reads the named int child.
    ErrorCode FUN_14269f8a0(const char* apName, int* apValue) const;
    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, struct StringRef* apValue) const;
    // Reads the named unsigned 64-bit child.
    ErrorCode FUN_1426a0070(const char* apName, uint64_t* apValue) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};



// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Copies into the file name.
    void FUN_142699720(_impl::TextBuffer<0x110>* apName) const;
    // Copies into the hash text.
    void FUN_142624c00(_impl::TextBuffer<0x50>* apHash) const;

    const char* pText;
    size_t uiLength;
};

}  // namespace bnet

// One chunk of a file.
struct FileChunk {
    char acData[0x70];
};

// A file in a depot.  src: f4decomp_symbols.json (ParseFileList), layout from the code
struct FileInfo {
    int iFileId;                                // 000
    uint64_t uiFileSize;                        // 008
    bnet::_impl::TextBuffer<0x110> kName;       // 010
    bnet::_impl::TextBuffer<0x50> kSha;         // 130
    bnet::_impl::FixedVector<FileChunk, 1, 1, bnet::_impl::StdAllocator<FileChunk> > kChunks;    // 190
};

// Parses the file list of a depot; reports what is missing through its error hook.  src: f4decomp_symbols.json
class FileListParser {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void SetError(const char* apMessage);
};

typedef bnet::_impl::FixedVector<FileChunk, 1, 1, bnet::_impl::StdAllocator<FileChunk> > FileChunkArray;
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 32, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;

// Parses one chunk element.
uint64_t FUN_14269b570(FileListParser* apParser, const bnet::ElementNode* apNode, FileChunk* apChunk);

// "file_id".
extern const char DAT_14306b760[];
// file_id message.
extern const char DAT_14306b768[];
// "name".
extern const char DAT_142d1edac[];
// name message.
extern const char DAT_143053330[];
// "sha".
extern const char DAT_14306b784[];
// sha message.
extern const char DAT_14306b788[];
// "file_size".
extern const char DAT_14306b7a0[];
// file_size message.
extern const char DAT_14306b7b0[];
// "chunk_count".
extern const char DAT_14306b7d0[];
// chunk_count message.
extern const char DAT_14306b7e0[];
// negative chunk_count message.
extern const char DAT_14306b800[];
// "chunk_list".
extern const char DAT_14306b828[];
// chunk_list message.
extern const char DAT_14306b838[];

// Parses one file element: id, name, hash, size and its chunk list.
// src: reasoned from the code (bnet SDK depot file parser)
uint64_t FUN_14269b790(FileListParser* apParser, const bnet::ElementNode* apNode, FileInfo* apInfo)
{
    if (apNode->FUN_14269f8a0(DAT_14306b760, &apInfo->iFileId) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b768);
        return 0x0002000000000005ull;
    }
    bnet::StringRef kName;
    if (apNode->FUN_1426a0030(DAT_142d1edac, &kName) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_143053330);
        return 0x0002000000000005ull;
    }
    kName.FUN_142699720(&apInfo->kName);
    bnet::StringRef kSha;
    if (apNode->FUN_1426a0030(DAT_14306b784, &kSha) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b788);
        return 0x0002000000000005ull;
    }
    kSha.FUN_142624c00(&apInfo->kSha);
    uint64_t uiFileSize = 0;
    if (apNode->FUN_1426a0070(DAT_14306b7a0, &uiFileSize) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b7b0);
        return 0x0002000000000005ull;
    }
    apInfo->uiFileSize = uiFileSize;
    int iChunkCount = 0;
    if (apNode->FUN_14269f8a0(DAT_14306b7d0, &iChunkCount) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b7e0);
        return 0x0002000000000005ull;
    }
    if (iChunkCount < 0) {
        apParser->SetError(DAT_14306b800);
        return 0x0002000000000006ull;
    }
    const size_t uiChunkCount = iChunkCount;
    FileChunkArray& rChunks = apInfo->kChunks;
    rChunks.FUN_14269c7d0(uiChunkCount);
    ElementNodeArray kNodes;
    if (apNode->GetElementNodeArray(DAT_14306b828, kNodes) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b838);
        return 0x0002000000000005ull;
    }
    if (kNodes.size() != uiChunkCount) {
        return 0x0002000000000006ull;
    }
    for (size_t i = 0; i < uiChunkCount; ++i) {
        uint64_t uiError = FUN_14269b570(apParser, kNodes[i], &rChunks[i]);
        if (uiError != 0) {
            return uiError;
        }
    }
    return 0;
}
}   // namespace f4m_14269b790

// @f4 0x14269bca0
namespace f4m_14269bca0 {
struct FixedStr_14269bca0;
extern "C" void FUN_1425fc510(FixedStr_14269bca0* dst, const char* src, size_t len);

struct FixedStr_14269bca0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14269bca0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14269bca0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14269bca0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14269bca0 msg;
    FixedStr_14269bca0 detail;
};

struct ResultObj_14269bca0 {
    uint8_t pad[0x30];
    ErrorBlock_14269bca0 err;
};

struct HttpResp_14269bca0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14269bca0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14269bca0* result;

    void OnHttpError(HttpResp_14269bca0* resp);
};

extern "C" RawBody_14269bca0* FUN_142682790(HttpResp_14269bca0* resp, RawBody_14269bca0* out);
extern "C" void FUN_142608120(RawBody_14269bca0* body, FixedStr_14269bca0* out);
extern "C" uint32_t FUN_142682670(HttpResp_14269bca0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14269bca0::OnHttpError(HttpResp_14269bca0* resp) {
    RawBody_14269bca0 rawBody;
    RawBody_14269bca0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14269bca0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14269bca0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14269bca0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14269bca0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14269bca0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14269bca0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14269bca0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14269bca0
