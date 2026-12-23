#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

extern void (*DAT_1465a34c0)(void* apBlock);
extern void* (*DAT_1465a34b8)(size_t auiSize);

namespace bnet {
namespace _impl {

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

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector_14269f660;

struct FixedString128_14269f660 {
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acInline; }

    CharVector_14269f660 kHeap;
    unsigned __int64 uiLength;
    char acInline[128];
};

namespace bnet {

enum JsonError_14269fcc0 {
    kJsonErrorOk = 0,
    kJsonErrorDecodeFailed = 0x1d
};

enum JsonElementType_14269fcc0 {
    kJsonElementString = 3
};

struct JsonElement_14269fcc0;

struct StringRef_14269fcc0 {
    StringRef_14269fcc0() : pData(0), uiLength(0) {}
    FixedString128_14269f660 FUN_142697170() const;

    const char* pData;
    unsigned __int64 uiLength;
};

}  // namespace bnet

void FUN_14261e710(CharVector_14269f660* apVector, unsigned __int64 auiCount);

namespace std {
// Q14: out-of-line vector::_Reallocate bound to FUN_14261e710.
template <>
inline void vector<char, bnet::_impl::StdAllocator<char> >::_Reallocate(size_type auiCount) {
    FUN_14261e710(this, auiCount);
}
}  // namespace std

class FixedByteVector1000_14269f660 : public CharVector_14269f660 {
public:
    unsigned __int64 capacity() const { return !empty() ? CharVector_14269f660::capacity() : 1000; }
    void reserve(unsigned __int64 auiCount) {
        if (auiCount > capacity())
            CharVector_14269f660::reserve(auiCount);
    }

    unsigned __int64 uiStaticCount;
    char acInline[1000];
};

bnet::JsonError_14269fcc0 GetJsonElementValue(
    const bnet::JsonElement_14269fcc0* apNode,
    const char* apPath,
    bnet::StringRef_14269fcc0& arValue,
    bnet::JsonElementType_14269fcc0 aeExpectedType);
bool LookupFoundSlot(void* apText, void* apLength, void* apOut);

// src: reasoned name 0x14269f660: sibling of ReadDoubleElement/ReadInt64Element; reads a base64 JSON string element and decodes it into bytes.
bnet::JsonError_14269fcc0 ReadBase64Element(
    const bnet::JsonElement_14269fcc0* apNode,
    const char* apPath,
    FixedByteVector1000_14269f660* apOut)
{
    bnet::StringRef_14269fcc0 kValue;
    bnet::JsonError_14269fcc0 aeResult[1];   // Q14: 1-element array SROA keeps result in ebx and apOut in rdi
    aeResult[0] = GetJsonElementValue(apNode, apPath, kValue, bnet::kJsonElementString);
    if (aeResult[0] == bnet::kJsonErrorOk) {
        unsigned __int64 auiBlocks[1] = { kValue.uiLength / 4 };   // Q14: 1-element array SROA keeps block count in rcx
        apOut->reserve(auiBlocks[0] * 3 + 1);
        if (!LookupFoundSlot(
                const_cast<char*>(kValue.FUN_142697170().c_str()),
                reinterpret_cast<void*>(kValue.uiLength),
                apOut)) {
            aeResult[0] = bnet::kJsonErrorDecodeFailed;
        }
    }
    return aeResult[0];
}
