// src/f4staging/f4blk_142690000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <utility>
#include <vector>

// @f4 0x142699350
namespace f4m_142699350 {
void FUN_1426d4310();

int FUN_142699350()
{
    FUN_1426d4310();
    return 0;
}
}   // namespace f4m_142699350

// @f4 0x142699520
namespace f4m_142699520 {
extern void* DAT_1430734b0;
extern void* DAT_14306b0a0;
void FUN_1426d43f0(void*);
int FUN_1426d4370(void*);
int FUN_1426d3eb0(int, void*, void*, int, int, int, void*);
int FUN_142699520(void* a, size_t b, void* c, void* d)
{
    int b32 = static_cast<int>(b);
    FUN_1426d43f0(&DAT_1430734b0);
    int type = FUN_1426d4370(&DAT_14306b0a0);
    return FUN_1426d3eb0(type, c, a, b32, 0, 0x1000, d) ? 2 : 0;
}
}   // namespace f4m_142699520

// @f4 0x1426995a0
namespace f4m_1426995a0 {
int FUN_1426d4270(void* a, void* b, int c, void* d);

int FUN_1426995a0(void* a, int c, void* d)
{
    return FUN_1426d4270(a, a, c, d) != 0 ? 2 : 0;
}
}   // namespace f4m_1426995a0

// @f4 0x142699720
namespace f4m_142699720 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1425bfc70(void* output, const char* bytes, unsigned int count);
size_t FUN_142699bf0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_142699720(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_142699bf0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1425bfc70(output, &value, 1);
    }
}
}   // namespace f4m_142699720

// @f4 0x1426997d0
namespace f4m_1426997d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142699840(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426997d0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142699840);
}
}   // namespace f4m_1426997d0

// @f4 0x142699810
namespace f4m_142699810 {
extern void* DAT_1465a34c0;

void FUN_14269aba0(void* apArg1);

void FUN_142699810(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14269aba0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142699810

// @f4 0x142699840
namespace f4m_142699840 {
extern void* DAT_1465a34c0;

void FUN_14269aba0(void* apArg1);

void FUN_142699840(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14269aba0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142699840

// @f4 0x142699870
namespace f4m_142699870 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _14269b3a0_Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 1, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 1) {
                    reinterpret_cast<_14269b3a0_Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_142699870

// @f4 0x142699a40
namespace f4m_142699a40 {
extern void* (*DAT_1465a34b8)(int);

void FUN_14269a960(void*);

void FUN_142699a40()
{
    void* result = DAT_1465a34b8(992);
    if (result != 0) {
        FUN_14269a960(result);
    }
}
}   // namespace f4m_142699a40

// @f4 0x142699a70
namespace f4m_142699a70 {
extern "C" void* DAT_1465a34c0;

extern "C" void FUN_142699a70(void* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x10);
    if (ptr != nullptr) {
        typedef void (*FreeFunc)(void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        func(ptr);
        *reinterpret_cast<void**>(p + 0x10) = nullptr;
        *reinterpret_cast<void**>(p + 0x18) = nullptr;
        *reinterpret_cast<void**>(p + 0x20) = nullptr;
    }
}
}   // namespace f4m_142699a70

// @f4 0x142699af0
namespace f4m_142699af0 {
// Move-constructs a {key, id, 64-char bnet string} record in place (placement new) and returns it.
// src: reasoned names (ConstructRecord_142699af0, Record_142699af0, Moved_142699af0); the FixedString move constructor is from the shared map.
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x50 / 8]; }; } } }
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_142699af0 : Base {
  Moved_142699af0(Moved_142699af0&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_142699af0(T& v) { return static_cast<T&&>(v); }
struct Record_142699af0 {
  __int64 key;
  __int64 id;
  Moved_142699af0<bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > > text;
  Record_142699af0(Record_142699af0&& other) : key(other.key), id(other.id), text(move_142699af0(other.text)) {}
};
Record_142699af0* ConstructRecord_142699af0(void* where, Record_142699af0& value)
{
  return ::new (where) Record_142699af0(move_142699af0(value));
}
}   // namespace f4m_142699af0

// @f4 0x142699b40
namespace f4m_142699b40 {
struct MovePair_142699b40 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142699b40& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142699b40 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142699b40 pair;

    void FUN_142699b40(MovePair_142699b40* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142699b40::FUN_142699b40(MovePair_142699b40* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142699b40

// @f4 0x142699b90
namespace f4m_142699b90 {
namespace bnet {

class BaseTarget_142699b90 {};
class DerivedSource_142699b90 : public BaseTarget_142699b90 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142699b90> FUN_142699b90(
    bnet::UniquePtr<bnet::DerivedSource_142699b90>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142699b90*))
{
    bnet::UniquePtr<bnet::DerivedSource_142699b90> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142699b90>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142699b90>(static_cast<bnet::BaseTarget_142699b90*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142699b90

// @f4 0x142699bc0
namespace f4m_142699bc0 {
struct Request142699bc0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142699b90(Request142699bc0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142699bc0 {
    Request142699bc0* FUN_142699bc0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request142699bc0* Request142699bc0::FUN_142699bc0(void* name, void* unused, void* context)
{
    FUN_142699b90(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_142699bc0

// @f4 0x142699bf0
namespace f4m_142699bf0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142699bf0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425bfc70(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142699bf0(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1425bfc70(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425bfc70(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425bfc70(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425bfc70(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142699bf0

// @f4 0x142699d70
namespace f4m_142699d70 {
struct FUN_142699d70_Element {
    uint8_t base[0x10];
    void* buffer;
    uint64_t size;
    uint64_t capacity;
    uint8_t rest[0x48];
};

extern void (*DAT_1465a34c0)(void* block);

// Destroys the elements in [first, last): frees each element's buffer and clears its size fields.
void FUN_142699d70(FUN_142699d70_Element* first, FUN_142699d70_Element* last)
{
    for (; first != last; ++first) {
        if (first && first->buffer) {
            DAT_1465a34c0(first->buffer);
            first->buffer = 0;
            first->size = 0;
            first->capacity = 0;
        }
    }
}
}   // namespace f4m_142699d70

// @f4 0x142699dd0
namespace f4m_142699dd0 {
extern void (*DAT_1465a34c0)(void* storage);

struct BufferStorage
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedEntry
{
    uint64_t key;
    uint64_t state;
    BufferStorage storage;
    uint8_t inlineBuffer[0x48];
};

void FUN_142699dd0(BufferedEntry* first, BufferedEntry* last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->storage.Release();
    }
}
}   // namespace f4m_142699dd0

// @f4 0x142699e70
namespace f4m_142699e70 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142699e70 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void FUN_142699e70(void* a, void* b, Object_142699e70* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_142699e70

// @f4 0x142699eb0
namespace f4m_142699eb0 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {};

namespace _detail {

template <class CharT, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString();
    FixedString(const FixedString& other);
    FixedString(FixedString&& other);
    ~FixedString();
    CharT data[N];
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;

struct Wrapper
{
    uint64_t field0;
    uint64_t field8;
    FixedString64 field10;

    Wrapper(Wrapper&& other)
        : field0(other.field0), field8(other.field8),
          field10(static_cast<FixedString64&&>(((char*)&field10) ? other.field10 : other.field10))
    {
    }
};

void FUN_142699eb0(void* unused1, void* unused2, Wrapper* destination, Wrapper* source)
{
    ::new ((void*)destination) Wrapper(static_cast<Wrapper&&>(*source));
}
}   // namespace f4m_142699eb0

// @f4 0x142699f00
namespace f4m_142699f00 {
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

namespace _detail {

// FixedString<char,N,1,1>: the heap vector, the length and the characters in place.
template <class T, int N, int B1, int B2, class TAllocator>
class FixedString {
public:
    FixedString& operator=(FixedString&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            Append(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    unsigned __int64 size() const { return uiLength; }
    const T* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    std::vector<T, TAllocator> kHeap;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

// A named record (0x70 bytes): two values and a name.
struct NamedRecord_142699f00 {
    NamedRecord_142699f00& operator=(NamedRecord_142699f00&& arOther) {
        uiFirst = arOther.uiFirst;
        uiSecond = arOther.uiSecond;
        kName = std::move(arOther.kName);
        return *this;
    }

    unsigned __int64 uiFirst;                   // 0x00
    unsigned __int64 uiSecond;                  // 0x08
    bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > kName;   // 0x10
};

// src: reasoned name 0x142699f00: std::_Move over the records: move-assigns [first, last) to dest, returns the end of dest.
NamedRecord_142699f00* FUN_142699f00(NamedRecord_142699f00* apFirst, NamedRecord_142699f00* apLast, NamedRecord_142699f00* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = std::move(*apFirst);
    return apDest;
}
}   // namespace f4m_142699f00
