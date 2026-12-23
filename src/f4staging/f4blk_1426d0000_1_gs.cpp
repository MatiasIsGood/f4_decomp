// src/f4staging/f4blk_1426d0000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <string.h>
#include <algorithm>

// @f4 0x1426d1f80
namespace f4m_1426d1f80 {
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

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// FixedString<char,N,1,1,StdAllocator<char>>: the heap vector, the length and the characters in place.
template <size_t N>
struct FixedStringData_1426d1f80 {
    FixedStringData_1426d1f80() : uiLength(0) { acBuffer[0] = 0; Clear(); }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    unsigned __int64 MaxSize() const { return kHeap.capacity() ? kHeap.capacity() - 1 : N - 1; }
    static bool LogEnabled() { return DAT_1465a22c8 && DAT_1438b09d4 <= bnet::kLoggerSeverity_Error && DAT_1438b09d8 >= 0; }

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// FixedString<char,40,1,1,StdAllocator<char>>.
struct FixedString40_1426d1f80 : FixedStringData_1426d1f80<40> {
    FixedString40_1426d1f80() {}
    FixedString40_1426d1f80(const FixedString40_1426d1f80& arOther) { *this = arOther; }
    FixedString40_1426d1f80& operator=(const FixedString40_1426d1f80& arOther) { Clear(); FUN_1425ab850(arOther.c_str(), arOther.size()); return *this; }
    FixedString40_1426d1f80& operator=(FixedString40_1426d1f80&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.uiLength;
        } else {
            FUN_1425ab850(arOther.acBuffer, arOther.uiLength);
        }
        arOther.Clear();
        return *this;
    }
    void FUN_1425ab850(const char* apText, unsigned __int64 auiLength);   // Append
};

// Appends text: moves to the heap once the text outgrows the characters in place.
void FixedString40_1426d1f80::FUN_1425ab850(const char* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiNewLength = uiLength + auiLength;
    const bool bDynamic = kHeap.capacity() != 0;
    if (bDynamic || uiNewLength > MaxSize()) {
        kHeap.resize(uiNewLength + 1);
        if (!bDynamic) {
            if (LogEnabled())
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "FixedString size exceeded original capacity, memory will be allocated");
            memcpy(&*kHeap.begin(), acBuffer, uiLength + 1);
            acBuffer[0] = 0;
        }
        memcpy(&*kHeap.begin() + uiLength, apText, auiLength);
        kHeap[uiNewLength] = 0;
        uiLength = uiNewLength;
    } else {
        if (MaxSize() < uiNewLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Source is bigger than available space on buffer");
        const unsigned __int64 uiCopy = std::min(auiLength, MaxSize() - uiLength);
        memcpy(acBuffer + uiLength, apText, uiCopy);
        uiLength += uiCopy;
        acBuffer[uiLength] = 0;
    }
}

// FixedString<char,300,1,1,StdAllocator<char>>.
struct FixedString300_1426d1f80 : FixedStringData_1426d1f80<300> {
    FixedString300_1426d1f80() {}
    FixedString300_1426d1f80(const FixedString300_1426d1f80& arOther) { *this = arOther; }
    FixedString300_1426d1f80& operator=(const FixedString300_1426d1f80& arOther) { Clear(); FUN_142690f50(arOther.c_str(), arOther.size()); return *this; }
    void FUN_142690f50(const char* apText, unsigned __int64 auiLength);   // Append
    template <size_t M>
    void Append(const char (&acText)[M]) { FUN_142690f50(acText, M - 1); }
};

// Appends text: moves to the heap once the text outgrows the characters in place.
void FixedString300_1426d1f80::FUN_142690f50(const char* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiNewLength = uiLength + auiLength;
    const bool bDynamic = kHeap.capacity() != 0;
    if (bDynamic || uiNewLength > MaxSize()) {
        kHeap.resize(uiNewLength + 1);
        if (!bDynamic) {
            if (LogEnabled())
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "FixedString size exceeded original capacity, memory will be allocated");
            memcpy(&*kHeap.begin(), acBuffer, uiLength + 1);
            acBuffer[0] = 0;
        }
        memcpy(&*kHeap.begin() + uiLength, apText, auiLength);
        kHeap[uiNewLength] = 0;
        uiLength = uiNewLength;
    } else {
        if (MaxSize() < uiNewLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Source is bigger than available space on buffer");
        const unsigned __int64 uiCopy = std::min(auiLength, MaxSize() - uiLength);
        memcpy(acBuffer + uiLength, apText, uiCopy);
        uiLength += uiCopy;
        acBuffer[uiLength] = 0;
    }
}

// ConvertUTF16toUTF8Code: the code unit of four hex digits.
unsigned short FUN_14259b7f0(const char* apHexDigits);

// UTF16toUTF8<FixedString<300>>: decodes \uXXXX escapes into the string, returns the characters it used.
unsigned __int64 FUN_1426d10c0(const char* apText, unsigned __int64 auiLength, FixedString300_1426d1f80& arDest)
{
    const char* pEnd = apText + auiLength;
    for (const char* pCur = apText; pCur != pEnd; ++pCur) {
        if (*pCur == '\\' && (unsigned __int64)(pEnd - pCur) >= 6 && pCur[1] == 'u') {
            const char* pHex = pCur + 2;
            const unsigned short uiCode = FUN_14259b7f0(pHex);
            if (uiCode < 0x80) {
                char acUtf8[2] = { (char)uiCode, 0 };
                arDest.Append(acUtf8);
            } else if (uiCode < 0x800) {
                char acUtf8[3] = { (char)((uiCode >> 6) | 0xC0), (char)((uiCode & 0x3F) | 0x80), 0 };
                arDest.Append(acUtf8);
            } else if ((unsigned short)(uiCode - 0xD800) > 0x7FF) {
                char acUtf8[4] = { (char)((uiCode >> 12) | 0xE0), (char)(((uiCode >> 6) & 0x3F) | 0x80), (char)((uiCode & 0x3F) | 0x80), 0 };
                arDest.Append(acUtf8);
            }
            pCur = pHex + 3;
        } else {
            arDest.FUN_142690f50(pCur, 1);
        }
    }
    return pEnd - apText;
}

// The character an escape sequence stands for.
char FUN_14260e980(char acEscaped);
// The language the session runs in.
unsigned int FUN_14264bbd0(void* apScratch);
// The name the catalog uses for a language.
const char* FUN_1425acaf0(int aiLanguage);

// A range of characters in the reply text.
struct StringRef_1426d1f80 {
    StringRef_1426d1f80() : pText(0), uiLength(0) {}
    FixedString40_1426d1f80 FUN_1426d1940() const;   // a FixedString copy of the text

    const char* pText;
    unsigned __int64 uiLength;
};

// One node of a parsed reply (0x48 bytes).
struct ElementNode_1426d1f80 {
    int iType;                                  // 0x00
    StringRef_1426d1f80 kName;                  // 0x08
    StringRef_1426d1f80 kValue;                 // 0x18
    unsigned __int64 uiValue;                   // 0x28
    unsigned __int64 uiChildCount;              // 0x30
    ElementNode_1426d1f80* pChildren;           // 0x38
    unsigned __int64 uiReserved;                // 0x40

    const ElementNode_1426d1f80* begin() const { return pChildren; }
    const ElementNode_1426d1f80* end() const { return pChildren + uiChildCount; }
};

// The text of a string child at a path below a node.
int FUN_1426a0030(const ElementNode_1426d1f80* apNode, const char* apPath, StringRef_1426d1f80* apValue);

// LocalizationData::FieldData: a field's name and its localized text.
struct StringPair_14268ed30 {
    StringPair_14268ed30() {}
    StringPair_14268ed30(const StringPair_14268ed30& arOther);

    FixedString40_1426d1f80 kName;              // 0x000
    FixedString300_1426d1f80 kValue;            // 0x048
};

StringPair_14268ed30::StringPair_14268ed30(const StringPair_14268ed30& arOther) : kName(arOther.kName), kValue(arOther.kValue)
{
}

// The map's name for the pushed element.
struct Item_1426d34b0 : StringPair_14268ed30 {
};

// The heap part of the field list.
struct Vec_1426d34b0 : std::vector<Item_1426d34b0, bnet::_impl::StdAllocator<Item_1426d34b0> > {
    void push_back(const Item_1426d34b0& arItem);
};

void Vec_1426d34b0::push_back(const Item_1426d34b0& arItem)
{
    if (_Inside(&arItem)) {
        const size_type uiIndex = &arItem - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        _Getal().construct(_Mylast, _Myfirst[uiIndex]);
        ++_Mylast;
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        _Getal().construct(_Mylast, arItem);
        ++_Mylast;
    }
}

// FixedVector<FieldData, 5>: the heap vector, the count and five fields in place.
struct LocalizationData_1426d1f80 : Vec_1426d34b0 {
    enum { Capacity = 5 };

    bool IsUsingStaticBuffer() const { return empty(); }
    void FUN_1426d37b0(unsigned __int64 auiCount);   // reserve
    void FUN_1426d2380(unsigned __int64 auiCount);   // move the fields in place to the heap

    void PushBack(const Item_1426d34b0& arItem) {
        if (!IsUsingStaticBuffer()) {
            Vec_1426d34b0::push_back(arItem);
            uiCount = size();
        } else {
            const unsigned __int64 uiNewCount = uiCount + 1;
            if (uiNewCount > Capacity) {
                FUN_1426d2380(uiNewCount);
                Vec_1426d34b0::push_back(arItem);
                uiCount = size();
            } else {
                get_allocator().construct(&acStatic[uiNewCount - 1], arItem);
                ++uiCount;
            }
        }
    }

    unsigned __int64 uiCount;
    StringPair_14268ed30 acStatic[Capacity];
};

// src: reasoned name 0x1426d1f80: Converter::ConvertLocalizationData, the localized text of every field for the session's language.
void FUN_1426d1f80(const ElementNode_1426d1f80& arNode, LocalizationData_1426d1f80& arData, __int64& arError)
{
    arError = 0;

    const ElementNode_1426d1f80* const* const pChildrenField = &arNode.pChildren;
    const unsigned __int64* const pCountField = &arNode.uiChildCount;
    char cChar;
    const unsigned int uiLanguage = FUN_14264bbd0(&cChar);
    const unsigned __int64 uiCount = arNode.uiChildCount;
    if (uiCount > (!arData.empty() ? arData.capacity() : 5))
        arData.FUN_1426d37b0(uiCount);


    for (const ElementNode_1426d1f80* pChild = arNode.pChildren; pChild != *pChildrenField + *pCountField; ++pChild) {

        Item_1426d34b0 kField;
        const char* pLanguageName = FUN_1425acaf0(uiLanguage);
        StringRef_1426d1f80 kText;
        if (FUN_1426a0030(pChild, pLanguageName, &kText) == 0) {
            const char* pText = kText.pText;
            const char* pEnd = kText.pText + kText.uiLength;
            bool bEscaped = false;
            for (; pText != pEnd; ++pText) {
                char cOut;
                if (bEscaped) {
                    if (*pText == 'u') {
                        pText = pText - 2 + FUN_1426d10c0(pText - 1, 6, kField.kValue);
                        bEscaped = false;
                        continue;
                    }
                    bEscaped = false;
                    cOut = FUN_14260e980(*pText);
                } else {
                    cOut = *pText;
                    if (cOut == '\\') {
                        bEscaped = true;
                        continue;
                    }
                }
                cChar = cOut;
                kField.kValue.FUN_142690f50(&cChar, 1);
            }
            kField.kName = pChild->kName.FUN_1426d1940();
            arData.PushBack(kField);
        }
    }
}
}   // namespace f4m_1426d1f80
