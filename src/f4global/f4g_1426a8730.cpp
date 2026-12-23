#include "f4_common.h"
#include <utility>

extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

namespace std {

// The parts of Visual C++ 2012's vector<char, StdAllocator<char> > this code uses; its move assignment is out of line.
template <class T, class A>
class vector {
public:
    ~vector() {
        if (pFirst)
            DAT_1465a34c0(pFirst);
    }
    vector& operator=(vector&& arOther);
    unsigned __int64 capacity() const { return pEnd - pFirst; }

    T* pFirst;
    T* pLast;
    T* pEnd;
};

}  // namespace std

// The map's stand-in name for the key: characters in place after the heap vector and the length.
struct FixedString_1426a9130 {
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    FixedString_1426a9130& operator=(FixedString_1426a9130&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.uiLength;
        } else {
            FUN_1426aca30(arOther.acBuffer, arOther.uiLength);
        }
        arOther.Clear();
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.pLast = kHeap.pFirst;
    }
    void FUN_1426aca30(const char* apText, unsigned __int64 auiLength);   // Append

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0x48];
};

struct ElementContainer;
void ClearElementResources(ElementContainer* apContainer);   // the map's name for the container's ClearStaticBuffer

// The heap part of the value container: three pointers, released out of line.
struct ValueVector_1426a8730 {
    ValueVector_1426a8730() : pFirst(0), pLast(0), pEnd(0) {}
    ~ValueVector_1426a8730() { FUN_1426240b0(); }
    void FUN_1426240b0();   // the vector's destructor body
    void FUN_142624590();   // the vector's clear

    void* pFirst;
    void* pLast;
    void* pEnd;
};

// The value: a FixedVector (the map's ElementContainer), built empty and then moved into.
struct Value_1426a8730 : ValueVector_1426a8730 {
    Value_1426a8730(Value_1426a8730&& arOther) : uiSize(0) { FUN_1426aae80(std::move(arOther)); }
    ~Value_1426a8730() {
        if (pFirst == pLast)
            ClearElementResources(reinterpret_cast<ElementContainer*>(this));
        else
            FUN_142624590();
        uiSize = 0;
    }
    Value_1426a8730& FUN_1426aae80(Value_1426a8730&& arOther);   // move from (used by the move constructor)
    Value_1426a8730& FUN_1426aad10(Value_1426a8730&& arOther);   // move assignment

    unsigned __int64 uiSize;
    unsigned char acStatic[0x468];
};

// One entry (MediaImage per an earlier contributor): the key string and the value container.
struct Entry_1426a8730 {
    Entry_1426a8730(Entry_1426a8730&& arOther) : kKey(std::move(arOther.kKey)), kValue(std::move(arOther.kValue)) {}
    Entry_1426a8730& operator=(Entry_1426a8730&& arOther) {
        kKey = std::move(arOther.kKey);
        kValue.FUN_1426aad10(std::move(arOther.kValue));
        return *this;
    }
    Entry_1426a8730& FUN_1426ab890(Entry_1426a8730&& arOther);   // the same move assignment, out of line

    FixedString_1426a9130 kKey;   // 0x00
    Value_1426a8730 kValue;       // 0x68
};

// src: reasoned name 0x1426a8730: std::swap of two entries, as Visual C++ 2012's <utility> writes it.
void FUN_1426a8730(Entry_1426a8730& arLeft, Entry_1426a8730& arRight) {
    Entry_1426a8730 kTmp = std::move(arLeft);
    arLeft.FUN_1426ab890(std::move(arRight));
    arRight = std::move(kTmp);
}
