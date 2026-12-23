// src/f4staging/f4blk_1426a0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426acf80
namespace f4m_1426acf80 {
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

// A FixedString without overflow: the characters always in place.  src: bnet SDK (mangled names)
template <class Char, unsigned N, bool Overflow, bool Terminate, class Allocator>
class FixedString {
public:
    FixedString& operator=(const Char* apText) {
        Clear();
        FUN_1425fc510(apText, FUN_14259b740(apText));
        return *this;
    }
    void Clear() {
        uiSize = 0;
        aStorage[0] = 0;
    }
    static unsigned __int64 FUN_14259b740(const Char* apText);   // the text's length (char_traits)

private:
    void FUN_1425fc510(const Char* apText, unsigned __int64 auiCount);   // Append

    void* pReserved;
    unsigned __int64 uiSize;
    Char aStorage[N];
};

}  // namespace _detail

template <unsigned N, bool Overflow, bool Terminate, class Allocator>
class FixedString : public _detail::FixedString<char, N, Overflow, Terminate, Allocator> {
public:
    FixedString& operator=(const char* apText) {
        _detail::FixedString<char, N, Overflow, Terminate, Allocator>::operator=(apText);
        return *this;
    }
};

}  // namespace _impl

enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedString<512, false, false, bnet::_impl::StdAllocator<char> > ErrorText_1426acf80;

// The map's FixedString_1426a90a0: a FixedString of 40 characters (heap vector, length, characters in place).
struct FixedString_1426a90a0 {
    FixedString_1426a90a0() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    FixedString_1426a90a0(FixedString_1426a90a0&& arOther);

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[40];
};

// The map's DynArray_1426b0230: a FixedVector of 20 strings (heap vector, count, strings in place).
class DynArray_1426b0230 {
public:
    unsigned __int64 size() const { return uiCount; }
    unsigned __int64 capacity() const { return !kHeap.empty() ? kHeap.capacity() : 20; }
    void reserve(unsigned __int64 auiCount) {
        if (auiCount > capacity())
            FUN_1426b4790(auiCount);
    }
    void push_back(FixedString_1426a90a0&& arValue);
    FixedString_1426a90a0& FUN_1426b2450();          // back()
    void FUN_1426b4790(unsigned __int64 auiCount);   // the heap vector's reserve

private:
    std::vector<FixedString_1426a90a0, bnet::_impl::StdAllocator<FixedString_1426a90a0> > kHeap;
    unsigned __int64 uiCount;
    unsigned char acStatic[20 * sizeof(FixedString_1426a90a0)];
};

// One child node of the reply (16 bytes).
struct NodeRef_1426acf80 {
    const void* pNode;
    const void* pExtra;
};

// A FixedVector of 40 child nodes: the heap vector, the count and the nodes in place.
struct NodeArray_1426acf80 {
    NodeArray_1426acf80() : pFirst(0), pLast(0), pEnd(0), uiCount(0) {}
    NodeRef_1426acf80* data() const { return pFirst; }
    const NodeRef_1426acf80* beginFrom(const NodeRef_1426acf80* pFirst) const { return pFirst != pLast ? pFirst : acStatic; }
    const NodeRef_1426acf80* endFrom(const NodeRef_1426acf80* pFirst, unsigned __int64 uiSize) const { return pFirst != pLast ? pFirst + uiSize : acStatic + uiSize; }
    unsigned __int64 size() const { return uiCount; }

    NodeRef_1426acf80* pFirst;
    NodeRef_1426acf80* pLast;
    NodeRef_1426acf80* pEnd;
    unsigned __int64 uiCount;
    NodeRef_1426acf80 acStatic[40];
};

struct ElementNode_1426acf80;
int FUN_14262ee50(const ElementNode_1426acf80* apNode, const char* apName, NodeArray_1426acf80& arNodes);   // GetElementNodeArray
void FUN_1426629d0(const NodeRef_1426acf80* apNode, FixedString_1426a90a0* apText);                        // converts one user

namespace bnet {
struct UgcConverter {
    static void ConvertAuthorArray(const ElementNode_1426acf80* apNode, DynArray_1426b0230& arUsers, BNetError& arError, ErrorText_1426acf80& arErrorText);
};
}  // namespace bnet

// src: PC_PDB_2019 0x1426acf80: reads the "users" array of an author reply into the user names.
void bnet::UgcConverter::ConvertAuthorArray(const ElementNode_1426acf80* apNode, DynArray_1426b0230& arUsers, bnet::BNetError& arError, ErrorText_1426acf80& arErrorText)
{
    arError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    NodeArray_1426acf80 kNodes;
    const int iError = FUN_14262ee50(apNode, "users", kNodes);
    NodeRef_1426acf80* pData = kNodes.data();
    if (iError != 0) {
        arErrorText = "Author array converter: \"users\" not found in Json";
        if (pData != 0)
            DAT_1465a34c0(pData);
        return;
    }
    arError = bnet::BNET_OK;
    const unsigned __int64 uiUsersSize = arUsers.size();
    const unsigned __int64 uiSize = kNodes.size();
    arUsers.reserve(uiUsersSize + uiSize);
    for (const NodeRef_1426acf80* pNode = kNodes.beginFrom(pData), *pEnd = kNodes.endFrom(pData, uiSize); pNode != pEnd; ++pNode) {
        arUsers.push_back(FixedString_1426a90a0());
        FUN_1426629d0(pNode, &arUsers.FUN_1426b2450());
        if (arError != bnet::BNET_OK)
            break;
    }
    if (pData != 0)
        DAT_1465a34c0(pData);
}
}   // namespace f4m_1426acf80
