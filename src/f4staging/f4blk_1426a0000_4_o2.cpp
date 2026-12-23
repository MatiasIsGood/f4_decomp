// src/f4staging/f4blk_1426a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <new>
#include <vector>

// @f4 0x1426a4090
namespace f4m_1426a4090 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (1808 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[1808]; };  // src: reasoned (element stride 1808)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_1426b1220(FixedStringVector* self, size_t count);
FixedString64* FUN_1426a6940(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a6650(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a8350(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142621370(FixedString64* first, FixedString64* last, FixedStringAlloc& al, NonscalarPtrTag tag);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a4090(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x243f6f0243f6f0ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_1426b1220(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    FixedStringAlloc al;
    try
    {
      ptr = FUN_1426a6940(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a6650(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_1426a6940(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142621370(newvec, ptr, al, PtrCat(newvec, ptr));
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142621370(self->first, self->last, al, PtrCat(self->first, self->last));
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a6650(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a8350(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a4090

// @f4 0x1426a42b0
namespace f4m_1426a42b0 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (816 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[816]; };  // src: reasoned (element stride 816)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_1426b13e0(FixedStringVector* self, size_t count);
FixedString64* FUN_1426a6b70(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a66c0(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a83c0(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142623f70(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a42b0(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x50505050505050ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_1426b13e0(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = FUN_1426a6b70(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a66c0(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_1426a6b70(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142623f70(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142623f70(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a66c0(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a83c0(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a42b0

// @f4 0x1426a44e0
namespace f4m_1426a44e0 {
// src: reasoned - VC11 std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::_Insert(where, first, last, forward_iterator_tag)
enum Platform { };                        // src: reasoned (bnet::Platform, 4-byte enum)
struct PlatformAlloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Platform*&, Platform*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct PlatformIter { Platform* ptr; };   // src: reasoned (vector iterator)
struct PlatformVector { Platform* first; Platform* last; Platform* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
Platform* FUN_14258a840(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, Platform* valType, ScalarPtrTag tag);
Platform* FUN_1426a6730(PlatformIter first, PlatformIter last, Platform* dest, PlatformAlloc& al, ScalarPtrTag tag);
void FUN_14258a4b0(Platform* first, Platform* mid, Platform* last, long long* dist, Platform* valType);
inline void Rotate(Platform* first, Platform* mid, Platform* last) { if (first != mid && mid != last) FUN_14258a4b0(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a44e0(PlatformVector* self, PlatformIter where, PlatformIter first, PlatformIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x3fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x3fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Platform* newvec = (Platform*)DAT_1465a34b8(capacity * sizeof(Platform));
    Platform* ptr = newvec;
    try
    {
      PlatformAlloc al;
      ptr = FUN_14258a840(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = FUN_1426a6730(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_14258a840(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      DAT_1465a34c0(self->first);
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    PlatformAlloc al;
    FUN_1426a6730(first, last, self->last, al, PtrCat(first.ptr, self->last));
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a44e0

// @f4 0x1426a4840
namespace f4m_1426a4840 {
extern void (*DAT_1465a34c0)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 48, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_1426a4840(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_1426a4840

// @f4 0x1426a4930
namespace f4m_1426a4930 {
extern void (*DAT_1465a34c0)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct TextField {
    DynamicCharacters heap;
    size_t length;
    char local[72];
    void FUN_1426aca30(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    TextField& operator=(TextField&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            FUN_1426aca30(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
struct ElementContainer {
    void* pointers[3];
    unsigned char state[0x488 - 24];
    void FUN_1426aad10(ElementContainer&);
};
struct TextRecord {
    TextField text;
    ElementContainer elements;
    TextRecord& operator=(TextRecord&& other) {
        text = std::move(other.text);
        elements.FUN_1426aad10(other.elements);
        return *this;
    }
};

// src: contiguous move assignment of text records and the bound ElementContainer cleanup
TextRecord* MoveTextRecords(TextRecord* first, TextRecord* last, TextRecord* dest) {
    for (; first != last; ++first, ++dest)
        *dest = std::move(*first);
    return dest;
}
}   // namespace f4m_1426a4930

// @f4 0x1426a4a50
namespace f4m_1426a4a50 {
extern void (*DAT_1465a34c0)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct TextField {
    DynamicCharacters heap;
    size_t length;
    char local[304];
    void FUN_142690f50(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    TextField& operator=(TextField&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            FUN_142690f50(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
struct TextRecord {
    TextField text;
    unsigned int type;
    unsigned __int64 value;
    unsigned int flags;
    unsigned __int64 firstIndex;
    unsigned __int64 lastIndex;
    TextRecord& operator=(TextRecord&& other) {
        text = std::move(other.text);
        type = other.type;
        value = other.value;
        flags = other.flags;
        firstIndex = other.firstIndex;
        lastIndex = other.lastIndex;
        return *this;
    }
};
static_assert(sizeof(TextRecord)==0x178,"record stride");
// src: contiguous move assignment, including the bound inline-string fallback.
TextRecord* MoveTextValueRange(TextRecord* first, TextRecord* last, TextRecord* dest) {
    for (; first != last; ++first, ++dest)
        *dest = std::move(*first);
    return dest;
}
}   // namespace f4m_1426a4a50

// @f4 0x1426a4b80
namespace f4m_1426a4b80 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* DAT_1465a22c8;          // the log sink, when one is set
extern int DAT_1438b09d4;            // the most severe level that is logged
extern int DAT_1438b09d8;            // the logging threshold
extern const char DAT_1430383c0[];   // the library's log category

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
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

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { if (apWhere)
            apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector_1426a4b80;

// FixedString<char,N,1,1>: the heap vector, the length and the characters in place.
template <size_t N>
struct FixedStringData_1426a4b80 {
    unsigned __int64 size() const { return uiLength; }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

    CharVector_1426a4b80 kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// FixedString<char,72,1,1>.
struct FixedString72_1426a4b80 : FixedStringData_1426a4b80<72> {
    FixedString72_1426a4b80& operator=(FixedString72_1426a4b80&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            FUN_1426aca30(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    void FUN_1426aca30(const char* apText, unsigned __int64 auiLength);   // Append
};

// FixedString<char,300,1,1>.
struct FixedString300_1426a4b80 : FixedStringData_1426a4b80<300> {
    FixedString300_1426a4b80& operator=(FixedString300_1426a4b80&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            FUN_142690f50(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    void FUN_142690f50(const char* apText, unsigned __int64 auiLength);   // Append
};

// A record (0x1c0 bytes): a name, a value and a text.
struct TextRecord_1426a4b80 {
    TextRecord_1426a4b80& operator=(TextRecord_1426a4b80&& arOther) {
        kName = std::move(arOther.kName);
        iValue = arOther.iValue;
        kText = std::move(arOther.kText);
        return *this;
    }

    FixedString72_1426a4b80 kName;              // 0x000
    int iValue;                                 // 0x068
    FixedString300_1426a4b80 kText;             // 0x070
};

// src: reasoned name 0x1426a4b80: std::_Move over the records: move-assigns [first, last) to dest, returns the end of dest.
TextRecord_1426a4b80* FUN_1426a4b80(TextRecord_1426a4b80* apFirst, TextRecord_1426a4b80* apLast, TextRecord_1426a4b80* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = std::move(*apFirst);
    return apDest;
}
}   // namespace f4m_1426a4b80

// @f4 0x1426a4d30
namespace f4m_1426a4d30 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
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

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString of 200 characters: the heap vector, the length and the characters in place.
struct Name_1426a4d30 {
    Name_1426a4d30& operator=(const Name_1426a4d30& arOther) {
        Clear();
        FUN_1426715f0(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const {
        return kHeap.capacity() ? &*kHeap.begin() : acBuffer;
    }
    unsigned __int64 size() const { return uiLength; }
    void FUN_1426715f0(const char* apText, unsigned __int64 auiLength);   // Append

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[200];
};

// The map's StringRecord: three fixed strings (only their heap vectors matter to its destructor).
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& arOther);
    StringRecord_142611f30& operator=(const StringRecord_142611f30& arOther);

    CharVector kFirst;              // 0x00
    unsigned __int64 uiFirstLength;
    char acFirst[0x10];
    CharVector kSecond;             // 0x30
    unsigned __int64 uiSecondLength;
    char acSecond[0x18];
    CharVector kThird;              // 0x68
    unsigned __int64 uiThirdLength;
    char acThird[0x50];
};

// The map's Optional_1426d7aa0: a StringRecord and whether it holds one.
struct Optional_1426d7aa0 {
    Optional_1426d7aa0& operator=(const Optional_1426d7aa0& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().StringRecord_142611f30::~StringRecord_142611f30();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) StringRecord_142611f30(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    StringRecord_142611f30& Value() { return *reinterpret_cast<StringRecord_142611f30*>(acValue); }
    const StringRecord_142611f30& Value() const { return *reinterpret_cast<const StringRecord_142611f30*>(acValue); }

    unsigned char acValue[sizeof(StringRecord_142611f30)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x518 bytes).
struct Details_1426a4d30 {
    Details_1426a4d30& FUN_14268fb70(const Details_1426a4d30& arOther);   // its copy assignment

    unsigned char acData[0x518];
};

// The common head of a record: its kind and the fields every record carries.
struct RecordHeader_1426a4d30 {
    int iKind;
    __int64 iFirst;
    __int64 iSecond;
    bool bFlag;
};

// The map's RequestRecord (0x710 bytes), assigned member by member.
class RequestRecord : public RecordHeader_1426a4d30 {
public:
    RequestRecord(const RequestRecord& arOther);
    RequestRecord& operator=(const RequestRecord& arOther) {
        iKind = arOther.iKind;
        iFirst = arOther.iFirst;
        iSecond = arOther.iSecond;
        bFlag = arOther.bFlag;
        kName = arOther.kName;
        iThird = arOther.iThird;
        iFourth = arOther.iFourth;
        kDetails.FUN_14268fb70(arOther.kDetails);
        kOptional = arOther.kOptional;
        return *this;
    }

    Name_1426a4d30 kName;           // 0x020
    __int64 iThird;                 // 0x108
    __int64 iFourth;                // 0x110
    Details_1426a4d30 kDetails;     // 0x118
    Optional_1426d7aa0 kOptional;   // 0x630
};

// src: reasoned name 0x1426a4d30: std::copy's loop over the map's RequestRecords (each assigned member by member).
RequestRecord* FUN_1426a4d30(const RequestRecord* apFirst, const RequestRecord* apLast, RequestRecord* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_1426a4d30

// @f4 0x1426a4ef0
namespace f4m_1426a4ef0 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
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

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

// src: the shared map's FixedString<char,N,1,1,StdAllocator<char> >::Append. A heap vector, the length and the
// characters in place; the vector holds the text once it outgrows the buffer.
template <class T, int N, int A, int B, class Allocator>
class FixedString {
public:
    FixedString& operator=(const FixedString& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const T* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    std::vector<T, Allocator> kHeap;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;
typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > String10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > String32;

// The map's name for FixedString<char,512,1,0,StdAllocator<char> >.
class DynFixedString_1425947f0 {
public:
    DynFixedString_1425947f0& operator=(const DynFixedString_1425947f0& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void Append(const char* apText, unsigned __int64 auiLength);

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[512];
};

// FixedString<char,40,...>, whose Append is not in the map yet.
class String40_14263ebe0 {
public:
    String40_14263ebe0& operator=(const String40_14263ebe0& arOther) {
        Clear();
        FUN_14263ebe0(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void FUN_14263ebe0(const char* apText, unsigned __int64 auiLength);   // Append

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[40];
};

// One 0x330-byte record of the bnet library: strings and two numbers, copied member by member.
struct Record_1426a4ef0 {
    String10 kShort;              // 0x000
    int iFirst;                   // 0x030
    String32 kName;               // 0x038
    DynFixedString_1425947f0 kText;  // 0x078
    int iSecond;                  // 0x298
    String40_14263ebe0 kThird;    // 0x2a0
    String40_14263ebe0 kFourth;   // 0x2e8
};

// Copies [apFirst, apLast) over the records from apDest on and returns the end of the copy (std::copy's loop).
Record_1426a4ef0* FUN_1426a4ef0(const Record_1426a4ef0* apFirst, const Record_1426a4ef0* apLast, Record_1426a4ef0* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_1426a4ef0
