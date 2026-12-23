// src/f4staging/f4blk_1426c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426cf240
namespace f4m_1426cf240 {
// src: reasoned names for the string's storage and its heap state
struct DynFixedStringStorage
{
    struct HeapState
    {
        char* heapData;
        char* writePosition;
        char* bufferEnd;
        size_t length;
    };

    HeapState heap;
    char inlineData[1];

    DynFixedStringStorage()
    {
        memset(&heap, 0, sizeof(heap));
        inlineData[0] = '\0';
    }

    ~DynFixedStringStorage();


};

// src: symbol for Append
struct DynFixedString_142673c00 : DynFixedStringStorage
{
    DynFixedString_142673c00(const DynFixedString_142673c00& source)
    {
        heap.writePosition = heap.heapData;
        const size_t count = source.heap.length;
        const char* data;
        if (reinterpret_cast<uintptr_t>(source.heap.bufferEnd) - reinterpret_cast<uintptr_t>(source.heap.heapData) != 0)
            data = source.heap.heapData;
        else
            data = source.inlineData;
        Append(data, count);
    }

    void Append(const char* text, size_t count);
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cf240
{
    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;

    StringRecord_1426cf240(const StringRecord_1426cf240& source);
};

StringRecord_1426cf240::StringRecord_1426cf240(const StringRecord_1426cf240& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}
}   // namespace f4m_1426cf240

// @f4 0x1426cf2b0
namespace f4m_1426cf2b0 {
struct Object_1426cf2b0 {
    char pad00[0x728];
    void* extra;  // 728
};
void FUN_1426cec80(Object_1426cf2b0* object, Object_1426cf2b0* other);

// Copies through FUN_1426cec80, then the pointer at +0x728.
Object_1426cf2b0* FUN_1426cf2b0(Object_1426cf2b0* object, Object_1426cf2b0* other)
{
    FUN_1426cec80(object, other);
    object->extra = other->extra;
    return object;
}
}   // namespace f4m_1426cf2b0

// @f4 0x1426cf2f0
namespace f4m_1426cf2f0 {
void FUN_142672740(void* apThis);

void* FUN_1426cf2f0(void* apThis)
{
	FUN_142672740(apThis);
	return apThis;
}
}   // namespace f4m_1426cf2f0

// @f4 0x1426cf310
namespace f4m_1426cf310 {
// src: reasoned names for the string's storage and its heap state
struct DynFixedStringStorage
{
    struct HeapState
    {
        char* heapData;
        char* writePosition;
        char* bufferEnd;
        size_t length;
    };

    HeapState heap;
    char inlineData[1];

    DynFixedStringStorage()
    {
        memset(&heap, 0, sizeof(heap));
        inlineData[0] = '\0';
    }

    ~DynFixedStringStorage();


};

// src: symbol for Append
struct DynFixedString_142673c00 : DynFixedStringStorage
{
    DynFixedString_142673c00(const DynFixedString_142673c00& source)
    {
        heap.writePosition = heap.heapData;
        const size_t count = source.heap.length;
        const char* data;
        if (reinterpret_cast<uintptr_t>(source.heap.bufferEnd) - reinterpret_cast<uintptr_t>(source.heap.heapData) != 0)
            data = source.heap.heapData;
        else
            data = source.inlineData;
        Append(data, count);
    }

    void Append(const char* text, size_t count);
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord
{
    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;

    StringRecord(const StringRecord& source);
};

StringRecord::StringRecord(const StringRecord& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}
}   // namespace f4m_1426cf310

// @f4 0x1426cf380
namespace f4m_1426cf380 {
// src: reasoned names for the string's storage and its heap state
struct DynFixedStringStorage
{
    struct HeapState
    {
        char* heapData;
        char* writePosition;
        char* bufferEnd;
        size_t length;
    };

    HeapState heap;
    char inlineData[1];

    DynFixedStringStorage()
    {
        memset(&heap, 0, sizeof(heap));
        inlineData[0] = '\0';
    }

    ~DynFixedStringStorage();


};

// src: symbol for Append
struct DynFixedString_142673c00 : DynFixedStringStorage
{
    DynFixedString_142673c00(const DynFixedString_142673c00& source)
    {
        heap.writePosition = heap.heapData;
        const size_t count = source.heap.length;
        const char* data;
        if (reinterpret_cast<uintptr_t>(source.heap.bufferEnd) - reinterpret_cast<uintptr_t>(source.heap.heapData) != 0)
            data = source.heap.heapData;
        else
            data = source.inlineData;
        Append(data, count);
    }

    void Append(const char* text, size_t count);
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cf380
{
    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;

    StringRecord_1426cf380(const StringRecord_1426cf380& source);
};

StringRecord_1426cf380::StringRecord_1426cf380(const StringRecord_1426cf380& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}
}   // namespace f4m_1426cf380

// @f4 0x1426cf3f0
namespace f4m_1426cf3f0 {
extern "C" {
    void FUN_1426d00f0(void* p);
    extern void* const DAT_1465a34c0;
}

struct Object_142672d70 {
    ~Object_142672d70();
    char m_data[0x730];
};

// src: reasoned from the byte pattern shared with sibling destructors in
// src/f4staging/f4blk_1426c0000_o2.cpp.
struct DynArray {
    Object_142672d70* m_begin;
    Object_142672d70* m_end;
    Object_142672d70* m_cap;
};

void FUN_1426cf3f0(DynArray* self) {
    try {
        FUN_1426d00f0(self);
    } catch (...) {
        self->m_begin = 0; self->m_end = 0; self->m_cap = 0; throw;
    }
    Object_142672d70* p = self->m_begin;
    if (p) {
        Object_142672d70* end = self->m_end;
        if (p != end) {
            do {
                if (p) p->~Object_142672d70();
                p += 1;
            } while (p != end);
        }
        ((void (*)(void*))DAT_1465a34c0)(self->m_begin);
        self->m_begin = 0;
        self->m_end = 0;
        self->m_cap = 0;
    }
}
}   // namespace f4m_1426cf3f0

// @f4 0x1426cf470
namespace f4m_1426cf470 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426cf470 {
    uint64_t raw[0x730 / 8];
};

struct Vec_1426cf470 {
    Elem_1426cf470* first;
    Elem_1426cf470* last;
    Elem_1426cf470* end;

    void FUN_1426cf470();
};

void FUN_142672d70(Elem_1426cf470* p);

// src: reasoned name (destroy and free element range)
void Vec_1426cf470::FUN_1426cf470() {
    Elem_1426cf470* p = first;
    if (p) {
        for (Elem_1426cf470* q = last; p != q; ++p) {
            if (p) {
                FUN_142672d70(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426cf470

// @f4 0x1426cf4f0
namespace f4m_1426cf4f0 {
struct CallbackOwnedPointer1426cf4f0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426cf4f0* MoveCallbackOwnedPointer_1426cf4f0(CallbackOwnedPointer1426cf4f0* destination, CallbackOwnedPointer1426cf4f0* source)
{
    const CallbackOwnedPointer1426cf4f0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426cf4f0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426cf4f0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426cf4f0

// @f4 0x1426cf5e0
namespace f4m_1426cf5e0 {
void FUN_1426cf3f0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426cf5e0(void* apArg1, int apArg2)
{
    FUN_1426cf3f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426cf5e0

// @f4 0x1426cf610
namespace f4m_1426cf610 {
void FUN_142672d70(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426cf610(void* apArg1, int apArg2)
{
    FUN_142672d70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426cf610

// @f4 0x1426cf640
namespace f4m_1426cf640 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 36;
    }

    void FUN_1426cf640(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[37];
};

void FixedString::FUN_1426cf640(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426cf640

// @f4 0x1426cf870
namespace f4m_1426cf870 {
struct Element_1426cfc60 {
    char data[0x730];
};
struct Array_1426cf870 {
    char pad00[0x18];
    size_t count;                 // 18
    Element_1426cfc60 items[1];   // 20
};
void FUN_142672d70(Element_1426cfc60* element);

// Destroys the count elements of the inline array (FUN_142672d70).
void FUN_1426cf870(Array_1426cf870* array)
{
    for (size_t i = 0; i < array->count; ++i) {
        FUN_142672d70(&array->items[i]);
    }
}
}   // namespace f4m_1426cf870

// @f4 0x1426cf8c0
namespace f4m_1426cf8c0 {
// src: string "VCCS::Wallet::ConvertBalance"

struct JsonValue;
struct Logger;

// Result code written back to the caller: the error number in the low half and its category in the high half; 0 on success.
typedef uint64_t ErrorCode;
static const ErrorCode ERROR_FIELD_NOT_FOUND = (0x20000ull << 32) | 5;

// A string returned by the JSON lookup.
struct JsonString {
    JsonString() : data(0), length(0) {}
    const char* data;
    size_t length;
};

// A wallet entry of the virtual currency service.
struct Wallet {
    uint32_t currencyId;
    uint32_t pad04;
    uint8_t externalId[0x70];
    int64_t balance;
};

// Field reader that reports missing fields against the parsing function's name.
struct JsonFieldReader {
    const char* functionName;
    const JsonValue* json;
    ErrorCode* result;
    Logger* log;
};

bool FUN_1426de910(JsonFieldReader* reader, const char* key, void* value, bool optional);
int FUN_1426a0030(const JsonValue* json, const char* key, JsonString* value);
void FUN_1426c9710(JsonString* value, void* destination);
void FUN_142694bc0(Logger* log, const char* format, ...);

// Reads a wallet entry (currency id, external id, balance) from its JSON object.
void FUN_1426cf8c0(const JsonValue* json, Wallet* wallet, ErrorCode* result, Logger* log)
{
    const char* functionName = "VCCS::Wallet::ConvertBalance";
    JsonFieldReader reader = { functionName, json, result, log };
    if (!FUN_1426de910(&reader, "currency_id", &wallet->currencyId, false))
        return;

    JsonString externalId;
    if (FUN_1426a0030(json, "currency_external_id", &externalId) == 0) {
        FUN_1426c9710(&externalId, wallet->externalId);
        if (FUN_1426de910(&reader, "balance", &wallet->balance, false))
            *result = 0;
    } else {
        FUN_142694bc0(log, "%s: \"%s\" not found in JSON", functionName, "currency_external_id");
        *result = ERROR_FIELD_NOT_FOUND;
    }
}
}   // namespace f4m_1426cf8c0

// @f4 0x1426cf9c0
namespace f4m_1426cf9c0 {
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



// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Copies into the transaction id.
    void FUN_1426ce450(_impl::TextBuffer<0x40>* apText) const;

    const char* pText;
    size_t uiLength;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    // Takes the object, with the SDK's default deleter.
    explicit UniquePtr(T* apObject);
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

    T& operator*() const { return *m_pObject; }

    T* m_pObject;
    Deleter m_pDeleter;
};

// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_FUN_1426ce500 : public UniquePtr<T> {
public:
    explicit UniquePtrTemp_FUN_1426ce500(T* apObject);
};

namespace VCCS {
namespace Wallet {

// One entitlement mapping of a purchase (layout opaque here: filled by its parser).
struct EntitlementMapping {
    char acData[0x170];
};

typedef _impl::FixedVector<EntitlementMapping, 5, 1, _impl::StdAllocator<EntitlementMapping> > EntitlementMappingArray;

// The result of a purchase.  src: f4decomp_symbols.json (UniquePtr<PurchaseResult>), layout from the code
struct PurchaseResult {
    UniquePtr<EntitlementMappingArray> spMappings;     // 00
    _impl::TextBuffer<0x40> kTransactionId;             // 10
};

}  // namespace Wallet
}  // namespace VCCS

}  // namespace bnet

typedef bnet::_impl::TextBuffer<0x200> Unknown1426cf9c0ErrorText;

// What a reply parser carries: the reply's name, its root, the error and its text.
struct Unknown1426cf9c0Context {
    const char* pName;
    const bnet::ElementNode* pRoot;
    bnet::BNetError* pError;
    Unknown1426cf9c0ErrorText* pErrorText;
};

// "%s: \"%s\" not found in JSON".
extern const char DAT_14306a278[];

// Formats into the error text.
void FUN_142694bc0(Unknown1426cf9c0ErrorText* apText, const char* apFormat, ...);

typedef bool (*Unknown1426cf9c0Parser)(const bnet::ElementNode* apNode, bnet::VCCS::Wallet::EntitlementMapping* apItem,
    bnet::BNetError* apError, Unknown1426cf9c0ErrorText* apErrorText);

// Parses one entitlement mapping.
bool FUN_1426cbdd0(const bnet::ElementNode* apNode, bnet::VCCS::Wallet::EntitlementMapping* apItem,
    bnet::BNetError* apError, Unknown1426cf9c0ErrorText* apErrorText);

// Parses the named array of the reply with the given element parser.
bool FUN_1426ce1b0(const Unknown1426cf9c0Context& arContext, const char* apName, Unknown1426cf9c0Parser apParse,
    bnet::VCCS::Wallet::EntitlementMappingArray& arItems, bool abOptional);

// "VCCS::Wallet::ConvertPurchaseResult", "mtx_transaction_id", "entitlement_mappings".
extern const char DAT_143072ca8[];
extern const char DAT_143072cd0[];
extern const char DAT_143072ce8[];

// Reads the transaction id into the result.
inline bool ReadTransactionId(const bnet::ElementNode* apRoot, bnet::VCCS::Wallet::PurchaseResult* apResult)
{
    bnet::StringRef kTransactionId;
    if (apRoot->FUN_1426a0030(DAT_143072cd0, &kTransactionId) != bnet::ElementNode::kOK) {
        return false;
    }
    kTransactionId.FUN_1426ce450(&apResult->kTransactionId);
    return true;
}

// Reads a purchase result: its transaction id and its entitlement mappings.
// src: reasoned from the code (bnet SDK VCCS::Wallet::ConvertPurchaseResult, named by its own error text)
void FUN_1426cf9c0(const bnet::ElementNode* apRoot, bnet::VCCS::Wallet::PurchaseResult* apResult,
    bnet::BNetError* apError, Unknown1426cf9c0ErrorText* apErrorText)
{
    Unknown1426cf9c0Context kContext = { DAT_143072ca8, apRoot, apError, apErrorText };
    if (ReadTransactionId(apRoot, apResult)) {
        apResult->spMappings = bnet::UniquePtrTemp_FUN_1426ce500<bnet::VCCS::Wallet::EntitlementMappingArray>(
            new (bnet::_impl::DAT_1465a34b8(sizeof(bnet::VCCS::Wallet::EntitlementMappingArray))) bnet::VCCS::Wallet::EntitlementMappingArray);
        if (FUN_1426ce1b0(kContext, DAT_143072ce8, FUN_1426cbdd0, *apResult->spMappings, false)) {
            *apError = bnet::BNET_OK;
        }
    } else {
        FUN_142694bc0(apErrorText, DAT_14306a278, DAT_143072ca8, DAT_143072cd0);
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    }
}
}   // namespace f4m_1426cf9c0

// @f4 0x1426cfb10
namespace f4m_1426cfb10 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426cfb10 {
    uint8_t raw[0x730];
};

struct DynArray_1426cfb10;
extern void FUN_1426cfd40(DynArray_1426cfb10* self, size_t count);
extern void FUN_1426d0410(DynArray_1426cfb10* self, const Elem_1426cfb10& val);
extern void FUN_142672d70(Elem_1426cfb10* elem);

struct DynArray_1426cfb10 {
    Elem_1426cfb10* m_first;
    Elem_1426cfb10* m_last;
    Elem_1426cfb10* m_end;
    size_t m_inlineSize;
    Elem_1426cfb10 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426cfb10::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x239e0d5b450239ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426cfd40(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426d0410(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142672d70(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426cfb10

// @f4 0x1426cfc60
namespace f4m_1426cfc60 {
struct Element_1426cfc60 {
    char data[0x730];
};
void FUN_142672d70(Element_1426cfc60* element);

// Destroys the element (when there is one).
inline void Destroy_1426cfc60(Element_1426cfc60* element)
{
    if (element) {
        FUN_142672d70(element);
    }
}

// Destroys the elements of [first, last).
void FUN_1426cfc60(void* allocator, Element_1426cfc60* first, Element_1426cfc60* last)
{
    for (; first != last; ++first) {
        Destroy_1426cfc60(first);
    }
}
}   // namespace f4m_1426cfc60

// @f4 0x1426cfcb0
namespace f4m_1426cfcb0 {
size_t FUN_1426cfcb0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1840);
    const size_t maxSize = 0x239e0d5b450239ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_1426cfcb0

// @f4 0x1426cfd10
namespace f4m_1426cfd10 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426cfd10(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426cfd10

// @f4 0x1426cfd30
namespace f4m_1426cfd30 {
// Does nothing (an empty override or callback).
void FUN_1426cfd30()
{
}
}   // namespace f4m_1426cfd30

// @f4 0x1426cfd40
namespace f4m_1426cfd40 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Object_142672d70 {
    unsigned long long storage[230];
    ~Object_142672d70();
};
typedef Object_142672d70 Element;
static_assert(sizeof(Element) == 0x730, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_1426ce950(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_1426ce950(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426cfd40 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1426cfd40(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426cfd40::FUN_1426cfd40(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426cfd40

// @f4 0x1426cfe30
namespace f4m_1426cfe30 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426cfe30 {
    char data[0x730];
};
struct Vector_1426cfe30 {
    Element_1426cfe30* first;
    Element_1426cfe30* last;
    Element_1426cfe30* end;
};
size_t FUN_1426cfcb0(Vector_1426cfe30* vector, size_t count);
void FUN_1426cfd40(Vector_1426cfe30* vector, size_t capacity);

// Makes room for count more 0x730-byte elements (growth from FUN_1426cfcb0, reallocation by FUN_1426cfd40).
void FUN_1426cfe30(Vector_1426cfe30* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x239E0D5B450239 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426cfd40(vector, FUN_1426cfcb0(vector, size + count));
    }
}
}   // namespace f4m_1426cfe30

// @f4 0x1426cfed0
namespace f4m_1426cfed0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426cfed0 {
    uint64_t raw[0x730 / 8];
};

struct Vec_1426cfed0 {
    Elem_1426cfed0* first;
    Elem_1426cfed0* last;
    Elem_1426cfed0* end;

    void FUN_1426cfed0();
};

void FUN_142672d70(Elem_1426cfed0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426cfed0::FUN_1426cfed0() {
    Elem_1426cfed0* p = first;
    if (p) {
        for (Elem_1426cfed0* q = last; p != q; ++p) {
            if (p) {
                FUN_142672d70(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426cfed0

// @f4 0x1426cff70
namespace f4m_1426cff70 {
// FUN_1426cff70: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1426cff70()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426cff70

// @f4 0x1426cffd0
namespace f4m_1426cffd0 {
void FUN_1426cf640(void* apThis);

void* FUN_1426cffd0(void* apThis)
{
	FUN_1426cf640(apThis);
	return apThis;
}
}   // namespace f4m_1426cffd0

// @f4 0x1426cfff0
namespace f4m_1426cfff0 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride730(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x730;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x730 + base;
    }
    return offset - 0x710 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426cfff0
