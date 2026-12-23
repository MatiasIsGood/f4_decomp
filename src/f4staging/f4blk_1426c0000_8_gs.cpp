// src/f4staging/f4blk_1426c0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <type_traits>

// @f4 0x1426c87e0
namespace f4m_1426c87e0 {
extern void* (*DAT_1465a34b8)(size_t);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

namespace bnet
{
    class ElementNode;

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
            template <class U> struct rebind { typedef StdAllocator<U> other; };

            StdAllocator() {}
            template <class U> StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type uiCount) { return (pointer)DAT_1465a34b8(uiCount * sizeof(T)); }
            void deallocate(pointer p, size_type) { DAT_1465a34c0(p); }
            size_type max_size() const { return (size_t)-1 / sizeof(T); }
        };

        // Vector with N items stored inline; the heap part is used once it outgrows them.
        template <class T, unsigned N, bool B, class A>
        class FixedVector : public std::vector<T, A>
        {
        public:
            typedef std::vector<T, A> Base;

            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // real inline buffer: raw bytes for the first N items (constructed in place)

            FixedVector() : uiSize(0) {}

            bool UsesHeap() const { return this->_Myfirst != this->_Mylast; }
            T* begin() { return UsesHeap() ? this->_Myfirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? this->_Myfirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t size() const { return uiSize; }
            uint64_t capacity() const { return UsesHeap() ? Base::capacity() : N; }

            void clear()
            {
                if (UsesHeap())
                    this->_Mylast = this->_Myfirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                    Base::reserve(auiCount);
            }

            void HeapPushBack(const T& arValue)
            {
                if (&arValue < this->_Mylast && this->_Myfirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - this->_Myfirst;
                    if (this->_Mylast == this->_Myend)
                        this->_Reserve(1);
                    ::new ((void*)this->_Mylast) T(this->_Myfirst[uiIndex]);
                    ++this->_Mylast;
                }
                else
                {
                    if (this->_Mylast == this->_Myend)
                        this->_Reserve(1);
                    ::new ((void*)this->_Mylast) T(arValue);
                    ++this->_Mylast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = this->_Mylast - this->_Myfirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        Base::reserve(uiNewSize);
                        for (uint64_t i = 0; i < uiSize; ++i)
                            HeapPushBack(((T*)aStorage)[i]);
                        HeapPushBack(arValue);
                        uiSize = this->_Mylast - this->_Myfirst;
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

    typedef _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;
    typedef _impl::FixedVector<int, 8, true, _impl::StdAllocator<int> > IntVector;
}

struct ParseContext_1426c87e0
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

typedef void (*IntFn_1426c87e0)(const bnet::ElementNode* apNode, int* apValue, uint64_t* apErrorOut, void* apLog);

int* FUN_1426cc400(bnet::IntVector* apArray);   // appends a zero item, returns it
int* FUN_1426cc300(bnet::IntVector* apArray);   // last item
void* FUN_142694bc0(void* apLog, const char* apFormat, ...);   // formatted log line

bool FUN_1426c87e0(ParseContext_1426c87e0* apCtx, const char* apName, IntFn_1426c87e0 apFn, bnet::IntVector* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        apArray->reserve(kNodes.size());

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            FUN_1426cc400(apArray);
            apFn(*ppIt, FUN_1426cc300(apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        FUN_142694bc0(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace f4m_1426c87e0

// @f4 0x1426c8f90
namespace f4m_1426c8f90 {
struct JsonObject;
struct ErrorMessage;
struct EscapedStringView {
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
extern int FUN_1426a0030(const JsonObject *, const char *, EscapedStringView *);
extern ErrorMessage *FUN_142694bc0(ErrorMessage *, const char *, ...);

extern void (*DAT_1465a34c0)(void *);
extern void FUN_1425bf7b0(void *, const char *, size_t);
extern size_t FUN_142631430(const char *, size_t, void *);
extern char FUN_14260e980(char);
struct EnumString {
  char *begin, *end, *heapEnd;
  size_t capacity;
  char local[32];
  EnumString() : begin(0), heapEnd(0), capacity(0) {
    local[0] = 0;
    end = begin;
  }
  ~EnumString() {
    if (begin)
      DAT_1465a34c0(begin);
  }
  const char *text() const {
    return size_t(heapEnd) - size_t(begin) ? begin : local;
  }
  void Unescape(const EscapedStringView &view) {
    const char *p = view.data;
    const char *last = p + view.size;
    bool escaped = false;
    for (; p != last; ++p) {
      char c;
      if (escaped) {
        if (*p == 'u') {
          p += FUN_142631430(p - 1, 6, this) - 2;
          escaped = false;
          continue;
        }
        escaped = false;
        c = FUN_14260e980(*p);
      } else {
        if (*p == '\\') {
          escaped = true;
          continue;
        }
        c = *p;
      }
      FUN_1425bf7b0(this, &c, 1);
    }
  }
};
struct JsonRead {
  ErrorMessage *message;
  unsigned __int64 *status;
  const JsonObject *object;
  __forceinline bool optional(const char *key, EnumString &out,
                              EscapedStringView &&view) const {
    if (FUN_1426a0030(object, key, &view) == 0) {
      out.Unescape(view);
      return true;
    }
    return false;
  }
  __forceinline bool required(const char *key, EnumString &out,
                              EscapedStringView &&view) const {
    if (FUN_1426a0030(object, key, &view) == 0) {
      out.Unescape(view);
      return true;
    }
    FUN_142694bc0(message, "%s: \"%s\" not found in JSON", "ConvertEnum", key);
    *status = 0x2000000000005ULL;
    return false;
  }
};
namespace bnet {
struct EntitlementsType {
  enum Status : int;
};
template <class T, int> class Optional {
public:
  typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
  bool valid;
  T &value() { return *(reinterpret_cast<T *>(&storage)); }
  Optional(Optional &&o) : valid(o.valid) {
    if (valid) {
      ::new (reinterpret_cast<T *>(&storage)) T(o.value());
      o.reset();
    }
  }
  void reset() {
    if (valid) {
      value().~T();
      valid = false;
    }
  }
  ~Optional() { reset(); }
};
namespace ConversionUtil {
class ConvertEnumT {
public:
  const char *name;
  JsonObject *object;
  unsigned __int64 *status;
  ErrorMessage *message;
  template <class T>
  bool operator()(const char *key, Optional<T, 1> (*convert)(const char *),
                  T &output, bool optional) const;
};
// src: PDB 1.10.155 0x1426c8f90
template <>
bool ConvertEnumT::operator()<EntitlementsType::Status>(
    const char *key,
    Optional<EntitlementsType::Status, 1> (*convert)(const char *),
    EntitlementsType::Status &output, bool optional) const {
  typedef EntitlementsType::Status T;
  JsonRead reader = {message, status, object};
  EnumString text;
  if (optional ? reader.optional(key, text, EscapedStringView())
               : reader.required(key, text, EscapedStringView())) {
    Optional<T, 1> result(static_cast<Optional<T, 1> &&>(convert(text.text())));
    if (!result.valid) {
      *status = 0x2000000000006ULL;
      FUN_142694bc0(message,
                    "%s: \"%s\": \"%s\" could not be converted to a valid "
                    "enumeration value",
                    name, key, text.text());
      return false;
    }
    output = result.value();
    return true;
  }
  return false;
}
} // namespace ConversionUtil
} // namespace bnet
}   // namespace f4m_1426c8f90
