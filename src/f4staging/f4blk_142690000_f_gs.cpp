// src/f4staging/f4blk_142690000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include <utility>
#include <vector>
#include <stdio.h>

// @f4 0x14269f800
namespace f4m_14269f800 {
extern void (*DAT_1465a34c0)(char* allocation);

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

// Template name and arguments come from the Append symbol. Field names are inferred.
namespace _detail {
template <class T, unsigned N, int, int, class Allocator>
class FixedString
{
public:
    T* allocation;
    T* end;
    T* capacityEnd;
    size_t uiUnknown18;  // meaning unknown
    T inlineText[N];  // Inline character storage.

    ~FixedString()
    {
        if (allocation)
            DAT_1465a34c0(allocation);
    }

    const char* GetText() const
    {
        const size_t capacity = capacityEnd - allocation;
        return capacity ? allocation : inlineText;
    }
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

// Guessed name: a pointer and length into the source text.
struct TextRange
{
    const char* data;
    size_t length;
    FixedString128 FUN_142697170() const;
};

int FUN_14269fcc0(void* context, const char* path, TextRange* range, int expectedType);

// src: reasoned from the numeric element lookup and decimal conversion
int ReadDoubleElement(void* context, const char* path, double* result)
{
    TextRange range = {};
    const int status = FUN_14269fcc0(context, path, &range, 4);
    if (status == 0)
        *result = strtod(range.FUN_142697170().GetText(), nullptr);
    return status;
}
}   // namespace f4m_14269f800

// @f4 0x14269f8a0
namespace f4m_14269f8a0 {
extern "C" {
    extern void* const DAT_1465a34c0;
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
public:
    CharT* _Myfirst;
    CharT* _Mylast;
    CharT* _Myend;
    unsigned __int64 m_length;
    CharT m_buffer[N];

    ~FixedString() throw() {
        if (_Myfirst) {
            ((void (*)(void*))DAT_1465a34c0)(_Myfirst);
        }
    }

    const CharT* c_str() const {
        return (_Myend - _Myfirst != 0) ? _Myfirst : m_buffer;
    }
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1> FixedStr128;

struct StringSlice_14269f8a0 {
    const char* ptr;
    size_t len;

    FixedStr128 FUN_142697170() const;
};

extern "C" int FUN_14269fcc0(const void* node, const char* path, StringSlice_14269f8a0* out, int type);

// FUN_14269f8a0  // src: reasoned (bnet::ElementNode integer getter)
int FUN_14269f8a0(const void* node, const char* path, int* outValue) {
    StringSlice_14269f8a0 slice;
    slice.ptr = 0;
    slice.len = 0;
    int err = FUN_14269fcc0(node, path, &slice, 4);
    if (err == 0) {
        const char* p = slice.ptr;
        const char* end = p + slice.len;
        for (; p < end; ++p) {
            if (*p == '.') {
                return 20;
            }
        }

        *outValue = atoi(slice.FUN_142697170().c_str());
    }
    return err;
}
}   // namespace f4m_14269f8a0

// @f4 0x14269f970
namespace f4m_14269f970 {
// The allocator entry the network library frees a character buffer with.
extern void (*DAT_1465a34c0)(void*);

// The dynamic character buffer of a fixed string: three pointers into the allocation.
// src: PDB 1.10.155 bnet::_impl::FixedString
struct CharBuffer
{
    __int64 capacity() const { return m_capacityEnd - m_begin; }

    ~CharBuffer()
    {
        if (m_begin)
        {
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacityEnd = 0;
        }
    }

    char* m_begin;        // 0x00
    char* m_end;          // 0x08
    char* m_capacityEnd;  // 0x10
};

// A character string that keeps short text in the object itself.
// src: PDB 1.10.155 bnet::_impl::_detail::FixedString<char,128,1,1>
struct FixedString
{
    char* c_str()
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }

    CharBuffer m_dynamicBuffer;   // 0x00
    unsigned __int64 m_length;    // 0x18
    char m_buffer[0x80];          // 0x20
};

// A range of characters inside a parsed document.
// src: PDB 1.10.155 bnet::BasicSubString<char>
struct BasicSubString
{
    BasicSubString() : m_begin(0), m_length(0) {}

    FixedString FUN_142697170() const;

    char* m_begin;              // 0x00
    unsigned __int64 m_length;  // 0x08
};

// An element of a parsed document.
// src: PDB 1.10.155 bnet::ElementNode
namespace bnet
{
    struct ElementNode
    {
        int FUN_14269fcc0(char* name, BasicSubString& value, int kind);
        int GetLong(char* name, long& value);
    };
}

// Reads the child element `name` as a whole number; a decimal point means it is not one.
// src: PDB 1.10.155 bnet::ElementNode::GetLong(char*,long&)
int bnet::ElementNode::GetLong(char* name, long& value)
{
    BasicSubString text;
    int result = FUN_14269fcc0(name, text, 4);
    if (result == 0)
    {
        char* current = text.m_begin;
        char* last = text.m_begin + text.m_length;
        while (current < last)
        {
            if (*current == '.')
                return 21;
            ++current;
        }

        value = strtol(text.FUN_142697170().c_str(), 0, 10);
    }
    return result;
}
}   // namespace f4m_14269f970

// @f4 0x14269fa40
namespace f4m_14269fa40 {
extern void (*DAT_1465a34c0)(char* allocation);

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

// Template name and arguments from the RTTI; field names are guesses from their use.
template <unsigned N, int, int, class Allocator>
class FixedString
{
public:
    char* allocation;
    char* end;
    char* capacityEnd;
    size_t uiUnknown18;  // meaning unknown
    char inlineText[N];

    ~FixedString()
    {
        if (allocation)
            DAT_1465a34c0(allocation);
    }

    const char* GetText() const
    {
        const size_t capacity = capacityEnd - allocation;
        return capacity ? allocation : inlineText;
    }
};
}}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

// Guessed name: a pointer and length into the source text.
struct TextRange
{
    const char* data;
    size_t length;
    FixedString128 FUN_142697170() const;
};

int FUN_14269fcc0(void* context, const char* path, TextRange* range, int expectedType);

// src: reasoned from numeric element lookup and signed decimal conversion
int ReadInt64Element(void* context, const char* path, __int64* result)
{
    TextRange range = {};
    const int status = FUN_14269fcc0(context, path, &range, 4);
    if (status == 0) {
        const char* current = range.data;
        const char* end = current + range.length;
        for (; current < end; ++current) {
            if (*current == '.')
                return 23;
        }

        *result = _strtoi64(range.FUN_142697170().GetText(), nullptr, 10);
    }
    return status;
}
}   // namespace f4m_14269fa40

// @f4 0x14269fb20
namespace f4m_14269fb20 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    enum JsonError
    {
        JSON_SUCCESS = 0,
        JSON_ERROR_INVALID_TYPE = 0x1c,
        JSON_ERROR_EMPTY_PATH = 0x1e,
        JSON_ERROR_NO_CHILDREN = 0x1f,
        JSON_ERROR_WRONG_TYPE = 0x20,
        JSON_ERROR_NOT_FOUND = 0x21,
        JSON_ERROR_NULL = 0x22,
    };

    enum JsonElementType
    {
        JSON_TYPE_OBJECT = 1,
        JSON_TYPE_ARRAY = 2,
        JSON_TYPE_NULL = 6,
    };

    // A pointer/length pair into the parsed JSON text.
    struct StringRef
    {
        StringRef() {}
        StringRef(const StringRef& arOther)
        {
            const char* apData = arOther.pData;
            const size_t uiSize = arOther.uiLength;
            pData = apData;
            uiLength = uiSize;
        }

        const char* pData;
        size_t uiLength;
    };

    struct JsonElement;

    // The children of an element: their allocator, their count and the array itself.
    struct JsonChildArray
    {
        void* pAllocator;
        size_t uiCount;
        JsonElement* pNodes;

        const JsonElement* begin() const { return pNodes; }
        const JsonElement* end() const;
    };

    struct JsonElement
    {
        JsonElementType eType;
        StringRef kName;
        StringRef kValue;
        JsonChildArray kChildren;
        void* pPool;
    };

    inline const JsonElement* JsonChildArray::end() const { return pNodes + uiCount; }

    // A dotted path split into its parts: inline storage for short paths, a heap buffer for long ones.
    struct PathParts
    {
        StringRef* pBegin;
        StringRef* pEnd;
        StringRef* pCapacityEnd;
        size_t uiCount;
        StringRef akInlineParts[10];

        PathParts() : pBegin(0), pEnd(0), pCapacityEnd(0), uiCount(0) {}
        ~PathParts()
        {
            if (pBegin)
                DAT_1465a34c0(pBegin);
        }

        const StringRef& GetPart(size_t uiIndex) const
        {
            return pBegin != pEnd ? pBegin[uiIndex] : akInlineParts[uiIndex];
        }
    };
}

using namespace bnet;

// Q14: the splitter only writes through its own arguments (what the original build knew of its unit); keeps the parts cached
__declspec(noalias) void FUN_1426a01f0(const char* apPath, char acSeparator, PathParts& arParts);
const JsonElement* FUN_14269ee10(const JsonElement* apFirst, const JsonElement* apEnd, StringRef akKey);

// src: reasoned name 0x14269fb20: resolves a dotted path from a parsed JSON element to the element it names and
// checks its type (sibling of GetJsonElementValue, 0x14269fcc0, which returns the element's value instead).
JsonError GetJsonElement(const JsonElement* apElement, const char* apPath, const JsonElement** appResult, JsonElementType aeType)
{
    if (aeType != JSON_TYPE_OBJECT && aeType != JSON_TYPE_ARRAY)
        return JSON_ERROR_INVALID_TYPE;
    if (*apPath == '\0')
    {
        if (aeType != JSON_TYPE_OBJECT && apElement->eType != JSON_TYPE_ARRAY)
            return JSON_ERROR_INVALID_TYPE;
        *appResult = apElement;
        return JSON_SUCCESS;
    }

    PathParts kParts;
    FUN_1426a01f0(apPath, '.', kParts);
    const size_t uiCount = kParts.uiCount;
    if (uiCount == 0)
        return JSON_ERROR_EMPTY_PATH;

    unsigned int i = 0;
    if (apElement->kChildren.uiCount == 0)
        return JSON_ERROR_NO_CHILDREN;

    const JsonElement* pFirst = apElement->kChildren.begin();
    const JsonElement* pLast = apElement->kChildren.end();

    const JsonElement* pFound;
    for (;;)
    {
        const JsonElement* pChild = FUN_14269ee10(pFirst, pLast, kParts.GetPart(i));
        if (pChild == pLast)
            return JSON_ERROR_NOT_FOUND;
        if (uiCount == i + 1)
        {
            pFound = pChild;
            break;
        }
        if (pChild->kChildren.uiCount == 0)
            return JSON_ERROR_NOT_FOUND;
        ++i;
        pFirst = pChild->kChildren.begin();
        pLast = pChild->kChildren.end();
    }

    if (aeType == JSON_TYPE_ARRAY)
    {
        if (pFound->eType == JSON_TYPE_NULL)
            return JSON_ERROR_NULL;
        if (pFound->eType != JSON_TYPE_ARRAY)
            return JSON_ERROR_WRONG_TYPE;
    }
    *appResult = pFound;
    return JSON_SUCCESS;
}
}   // namespace f4m_14269fb20

// @f4 0x14269fcc0
namespace f4m_14269fcc0 {
extern void (*DAT_1465a34c0)(void* apBlock);
extern void* (*DAT_1465a34b8)(size_t auiSize);

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator_14269fcc0 {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator_14269fcc0<U> other; };

    StdAllocator_14269fcc0() {}
    template <class U> StdAllocator_14269fcc0(const StdAllocator_14269fcc0<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator_14269fcc0<T>&, const StdAllocator_14269fcc0<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator_14269fcc0<T>&, const StdAllocator_14269fcc0<U>&) { return false; }

}  // namespace _impl

enum JsonError_14269fcc0
{
    kJsonSuccess = 0,
    kJsonEmptyPath = 30,
    kJsonNoChildren = 31,
    kJsonWrongType = 32,
    kJsonElementNotFound = 33,
    kJsonNullElement = 34
};

enum JsonElementType_14269fcc0
{
    kJsonTypeNull = 6
};

struct StringRef_14269fcc0
{
    StringRef_14269fcc0() {}
    StringRef_14269fcc0(const StringRef_14269fcc0& arOther)
        : pData(arOther.pData), uiLength(arOther.uiLength) {}
    const char* pData;
    size_t uiLength;
};

struct JsonElement_14269fcc0;

template <typename T>
struct JsonChildArray_14269fcc0
{
    void* pAllocator;
    size_t uiCount;
    T* pNodes;

    size_t size() const { return uiCount; }
    bool empty() const { return uiCount == 0; }
    const T* begin() const { return pNodes; }
    const T* end() const;
};

struct JsonElement_14269fcc0
{
    JsonElementType_14269fcc0 eType;
    StringRef_14269fcc0 kName;
    StringRef_14269fcc0 kValue;
    JsonChildArray_14269fcc0<JsonElement_14269fcc0> kChildren;
    void* pPool;
};

template <typename T>
inline const T* JsonChildArray_14269fcc0<T>::end() const
{
    return pNodes + uiCount;
}

struct PathParts_14269fcc0
{
    std::vector<StringRef_14269fcc0, _impl::StdAllocator_14269fcc0<StringRef_14269fcc0> > kHeap;
    size_t uiCount;
    StringRef_14269fcc0 akInlineParts[10];

    PathParts_14269fcc0() : uiCount(0) {}
    const StringRef_14269fcc0& operator[](size_t auiIndex) const
    {
        return !kHeap.empty() ? kHeap[auiIndex] : akInlineParts[auiIndex];
    }
    size_t size() const { return uiCount; }
    void clear()
    {
        if (!kHeap.empty())
            kHeap.clear();
        uiCount = 0;
    }
    void MigrateToDynamic(size_t auiCount)
    {
        kHeap.reserve(auiCount);
        for (size_t i = 0; i < uiCount; ++i)
            kHeap.push_back(akInlineParts[i]);
    }
    void push_back(const StringRef_14269fcc0& arValue)
    {
        if (!kHeap.empty()) {
            kHeap.push_back(arValue);
            uiCount = kHeap.size();
        } else if (uiCount + 1 > 10) {
            MigrateToDynamic(uiCount + 1);
            kHeap.push_back(arValue);
            uiCount = kHeap.size();
        } else {
            akInlineParts[uiCount++] = arValue;
        }
    }
};

}  // namespace bnet

size_t FUN_14259b740(const char* apText);

// Q14: Defined in-unit (as in the original TU) so intra-TU alias analysis proves PathParts does not escape across FUN_14269ee10.
void FUN_1426a01f0(const char* apText, char acSeparator, bnet::PathParts_14269fcc0& arParts)
{
    arParts.clear();
    size_t uiStart = 0;
    size_t i = 0;
    for (; i < FUN_14259b740(apText); ++i) {
        if (apText[i] == acSeparator) {
            bnet::StringRef_14269fcc0 kPart;
            kPart.pData = apText + uiStart;
            kPart.uiLength = i - uiStart;
            arParts.push_back(kPart);
            uiStart = i + 1;
        }
    }
    if (i != uiStart) {
        bnet::StringRef_14269fcc0 kPart;
        kPart.pData = apText + uiStart;
        kPart.uiLength = i - uiStart;
        arParts.push_back(kPart);
    }
}

const bnet::JsonElement_14269fcc0* FUN_14269ee10(
    const bnet::JsonElement_14269fcc0* apFirst,
    const bnet::JsonElement_14269fcc0* apLast,
    bnet::StringRef_14269fcc0 akName);

// Q14: Models the inlined std::find_if wrapper (0x14269f060) forwarding its by-value predicate to std::_Find_if (0x14269ee10).
inline const bnet::JsonElement_14269fcc0* FindChildByName_14269fcc0(
    const bnet::JsonElement_14269fcc0* apFirst,
    const bnet::JsonElement_14269fcc0* apLast,
    bnet::StringRef_14269fcc0 akName)
{
    return FUN_14269ee10(apFirst, apLast, akName);
}

// src: reasoned name 0x14269fcc0: walks a dotted path from a parsed JSON element and extracts its raw value when its type matches.
bnet::JsonError_14269fcc0 GetJsonElementValue(
    const bnet::JsonElement_14269fcc0* apNode,
    const char* apPath,
    bnet::StringRef_14269fcc0& arValue,
    bnet::JsonElementType_14269fcc0 aeExpectedType)
{
    using namespace bnet;

    if (!*apPath) {
        if (apNode->eType == kJsonTypeNull)
            return kJsonNullElement;
        if (apNode->eType != aeExpectedType)
            return kJsonWrongType;
        arValue = apNode->kValue;
        return kJsonSuccess;
    }

    PathParts_14269fcc0 kParts;
    FUN_1426a01f0(apPath, '.', kParts);
    if (kParts.size() == 0)
        return kJsonEmptyPath;
    if (apNode->kChildren.empty())
        return kJsonNoChildren;

    const JsonElement_14269fcc0* pFirst = apNode->kChildren.begin();
    const JsonElement_14269fcc0* pEnd = apNode->kChildren.end();
    const JsonElement_14269fcc0* pFound = 0;
    for (size_t i = 0;;) {
        const JsonElement_14269fcc0* pChild = FindChildByName_14269fcc0(pFirst, pEnd, kParts[i]);
        if (pChild == pEnd)
            return kJsonElementNotFound;
        if (kParts.size() == i + 1) {
            pFound = pChild;
            break;
        }
        if (pChild->kChildren.empty())
            return kJsonElementNotFound;
        ++i;
        pFirst = pChild->kChildren.begin();
        pEnd = pChild->kChildren.end();
    }

    if (pFound->eType == kJsonTypeNull)
        return kJsonNullElement;
    if (pFound->eType != aeExpectedType)
        return kJsonWrongType;
    arValue = pFound->kValue;
    return kJsonSuccess;
}
}   // namespace f4m_14269fcc0

// @f4 0x14269ff50
namespace f4m_14269ff50 {
extern char DAT_143067674[];
extern void (*DAT_1465a34c0)(void* p);

namespace std
{
    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector
    {
    public:
        ~vector()
        {
            if (_Myfirst)
                Alloc().deallocate(_Myfirst, _Myend - _Myfirst);
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        const CharT* c_str() const
        {
            return (m_dynamicBuffer._Myend - m_dynamicBuffer._Myfirst) != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
        }

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };
}

    struct StringView
    {
        _detail::FixedString<char, 32, 1, 1, StdAllocator<char> > FUN_14269f0a0() const;

        bool Contains(char c) const
        {
            for (const char* p = m_data; p < m_data + m_length; ++p)
            {
                if (*p == c)
                    return true;
            }
            return false;
        }

        const char* m_data;
        unsigned __int64 m_length;
    };
}
}

int FUN_14269fcc0(const void* apObject, const char* apKey, bnet::_impl::StringView* apValue, int aiType);

int FUN_14269ff50(const void* apObject, const char* apKey, unsigned __int64* apValue)
{
    bnet::_impl::StringView kView = { 0, 0 };
    int iResult = FUN_14269fcc0(apObject, apKey, &kView, 4);
    if (iResult == 0)
    {
        if (kView.Contains('.') || kView.Contains('-'))
            return 22;
        sscanf_s(kView.FUN_14269f0a0().c_str(), DAT_143067674, apValue);
    }
    return iResult;
}
}   // namespace f4m_14269ff50
