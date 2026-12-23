// src/f4staging/f4blk_1426a0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>

// @f4 0x1426af320
namespace f4m_1426af320 {
struct JsonObject;
struct PlatformString;
struct EscapedStringView {
  PlatformString FUN_142634be0() const;
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
template <unsigned N> struct FixedString {
  char *begin, *end, *heapEnd;
  size_t capacity;
  char local[N];
};
struct ResponseError {
  size_t capacity, length;
  char text[1];
  void assign(const char *message);
};

extern int FUN_1426a0030(const JsonObject *, const char *, EscapedStringView *);
extern size_t FUN_14259b740(const char *);
extern void FUN_1425fc510(ResponseError *, const char *, size_t);
extern int FUN_14269f8a0(const JsonObject *, const char *, unsigned *);
inline void ResponseError::assign(const char *message) {
  length = 0;
  text[0] = 0;
  FUN_1425fc510(this, message, FUN_14259b740(message));
}

extern void (*DAT_1465a34c0)(void *);
struct PlatformString : FixedString<128> {
  ~PlatformString() {
    if (begin)
      DAT_1465a34c0(begin);
  }
  const char *c_str() const {
    if (heapEnd - begin)
      return begin;
    return local;
  }
};
struct Note {
  FixedString<16> id;
  unsigned version;
  FixedString<32> versionName;
  FixedString<512> description;
  unsigned platform;
  FixedString<40> published, updated;
};
extern void FUN_14262b5d0(const EscapedStringView *, FixedString<16> *);
extern void FUN_142630f30(const EscapedStringView *, FixedString<32> *);
extern void FUN_1426a1070(const EscapedStringView *, FixedString<40> *);
extern void FUN_1426a0fc0(const EscapedStringView *, FixedString<512> *);
extern int FUN_142634440(const char *);
extern void FUN_1426b33f0(FixedString<16> *, const char *, ...);
extern void FUN_1425e5c50(FixedString<32> *, const char *, ...);
extern const char DAT_142c4c18c[], DAT_14306e3c0[], DAT_14306e400[],
    DAT_14306e440[], DAT_14306e480[], DAT_14306e4c0[], DAT_14306e500[],
    DAT_14306e540[];
void FUN_1426af320(const JsonObject *object, Note *note,
                   unsigned __int64 *result, ResponseError *error) {
  *result = 0x2000000000005ULL;
  {
    EscapedStringView id;
    int status = FUN_1426a0030(object, "note_id", &id);
    if (status) {
      if (status == 32) {
        unsigned value;
        if (FUN_14269f8a0(object, "note_id", &value))
          return error->assign(DAT_14306e3c0);
        FUN_1426b33f0(&note->id, DAT_142c4c18c, value);
      } else
        return error->assign(DAT_14306e400);
    } else
      FUN_14262b5d0(&id, &note->id);
  }
  {
    unsigned version = -1;
    if (FUN_14269f8a0(object, "version", &version))
      return error->assign(DAT_14306e440);
    note->version = version;
  }
  {
    EscapedStringView name;
    if (!FUN_1426a0030(object, "version_name", &name))
      FUN_142630f30(&name, &note->versionName);
    else
      FUN_1425e5c50(&note->versionName, DAT_142c4c18c, note->version);
  }
  {
    EscapedStringView updated;
    if (FUN_1426a0030(object, "updated", &updated))
      return error->assign(DAT_14306e480);
    FUN_1426a1070(&updated, &note->updated);
  }
  {
    EscapedStringView published;
    if (FUN_1426a0030(object, "published", &published))
      return error->assign(DAT_14306e4c0);
    FUN_1426a1070(&published, &note->published);
  }
  {
    EscapedStringView description;
    if (FUN_1426a0030(object, "description", &description))
      return error->assign(DAT_14306e500);
    FUN_1426a0fc0(&description, &note->description);
  }
  {
    EscapedStringView platform;
    if (FUN_1426a0030(object, "platform", &platform))
      return error->assign(DAT_14306e540);
    note->platform = FUN_142634440(platform.FUN_142634be0().c_str());
  }
  *result = 0;
}
}   // namespace f4m_1426af320

// @f4 0x1426af680
namespace f4m_1426af680 {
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

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            FUN_1426b48f0(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void FUN_1426b48f0(size_t auiCount);
    // Appends a copy (FixedVector::push_back).
    void FUN_1426b3d30(const T& arValue);
    // The last element (LastSlotAddress).
    T* FUN_1426b2510();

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

    // Finds the named child element of the given kind.
    ErrorCode FUN_14269fb20(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};



// One release note entry.  src: layout from the code (five strings and an index)
struct ReleaseNote {
    ReleaseNote() : iIndex(-1) {}

    _impl::HeapString<0x10> kId;            // 000
    int iIndex;                             // 030
    _impl::HeapString<0x20> kVersion;       // 038
    _impl::HeapString<0x208> kText;         // 078
    _impl::HeapString<0x28> kDate;          // 2a0
    _impl::HeapString<0x28> kPlatform;      // 2e8
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 10, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::ReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::ReleaseNote> > ReleaseNoteArray;

// Parses one release note element.
void FUN_1426af320(const bnet::ElementNode* apNode, bnet::ReleaseNote* apNote, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText);

// Parses the "release_notes" array of a reply; stops at the first element that fails.
// src: reasoned from the code (bnet SDK release notes reply parser)
void FUN_1426af680(const bnet::ElementNode& arRoot, ReleaseNoteArray& arNotes, uint64_t& arError,
    bnet::_impl::TextBuffer<0x200>& arErrorText)
{
    arError = 0;
    ElementNodeArray kNodes;
    if (arRoot.GetElementNodeArray("release_notes", kNodes) == bnet::ElementNode::kOK) {
        arNotes.reserve(arNotes.size() + kNodes.size());
        for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
            arNotes.FUN_1426b3d30(bnet::ReleaseNote());
            FUN_1426af320(*pNode, arNotes.FUN_1426b2510(), arError, arErrorText);
            if (arError != 0) {
                break;
            }
        }
    }
}
}   // namespace f4m_1426af680
