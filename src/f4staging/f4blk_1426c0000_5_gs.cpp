// src/f4staging/f4blk_1426c0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "Setting.h"
#include <chrono>

// @f4 0x1426c5310
namespace f4m_1426c5310 {
extern "C" void (*DAT_1465a34c0)(void*);          // src: import table (buffer release)

// src: RTTI (bnet fixed-string types built from the game's constructors)
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, unsigned N, bool A, bool B, class Alloc>
class FixedString {
public:
    FixedString();
    FixedString(FixedString&& other);
    ~FixedString() {
        if (m_begin) {
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacity = 0;
        }
    }
    void* m_begin;
    void* m_end;
    void* m_capacity;
    void* m_allocator;
    C m_inline[N];
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > LongString;
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > ShortString;
typedef bnet::_impl::_detail::FixedString<char, 40, true, true, bnet::_impl::StdAllocator<char> > MediumString;

extern "C" void FUN_14261ae50(void*, void*) throw(...);      // src: fixed-string move construction
extern "C" void FUN_1426a90a0(void*, void*) throw(...);      // src: fixed-string move construction

struct SecondMember { char m_data[0x40]; };
struct ThirdMember  { char m_data[0x48]; };

// src: reasoned name from the constructor's four string parameters
namespace FUN_1426c5310 {
class Record : public LongString {
public:
    SecondMember m_second;
    ThirdMember m_third;
    ThirdMember m_fourth;
    Record(LongString a, ShortString b, MediumString c, MediumString d);
};

Record::Record(LongString a, ShortString b, MediumString c, MediumString d)
    : LongString(static_cast<LongString&&>(a))
{
    FUN_14261ae50(&m_second, &b);
    __nop();
    FUN_1426a90a0(&m_third, &c);
    __nop();
    FUN_1426a90a0(&m_fourth, &d);
}
}
}   // namespace f4m_1426c5310

// @f4 0x1426c5420
namespace f4m_1426c5420 {
extern void (*DAT_1465a34c0)(void*);

// src: reasoned
struct JsonErrorMessage
{
    char* heapBegin;
    char* heapEnd;
    char* heapCapacity;
    size_t inlineLength;
    char inlineText[64];

    JsonErrorMessage() : heapBegin(0), heapCapacity(0), inlineLength(0)
    {
        inlineText[0] = '\0';
        // Q14: Initialization order.
        heapEnd = heapBegin;
    }

    ~JsonErrorMessage()
    {
        if (heapBegin)
            DAT_1465a34c0(heapBegin);
    }

    const char* c_str() const
    {
        return heapCapacity == heapBegin ? inlineText : heapBegin;
    }
};

struct JsonValue;

// src: reasoned
struct JsonErrorSink
{
    char* storage;
    size_t length;
    char firstCharacter;

    void Assign(const char* text);
};

int FUN_14269f8a0(JsonValue* object, const char* key, int32_t* seconds);
JsonErrorMessage* FUN_1426c5b90(JsonErrorMessage* message, const char* format, ...);
void FUN_14260caf0(JsonErrorSink* error, const char* text);

inline void JsonErrorSink::Assign(const char* text)
{
    length = 0;
    firstCharacter = '\0';
    FUN_14260caf0(this, text);
}

// src: reasoned
struct JsonLookup
{
    JsonValue* object;
    JsonErrorSink* error;

    std::chrono::system_clock::time_point FUN_1426c5420(const char* key);
};

// src: reasoned
std::chrono::system_clock::time_point JsonLookup::FUN_1426c5420(const char* key)
{
    int32_t seconds;
    if (FUN_14269f8a0(object, key, &seconds) == 0) {
        return std::chrono::system_clock::now() + std::chrono::seconds(seconds);
    } else {
        JsonErrorMessage message;
        error->Assign(FUN_1426c5b90(&message, "\"%s\" not found in Json", key)->c_str());
    }

    return std::chrono::system_clock::time_point();
}
}   // namespace f4m_1426c5420

// @f4 0x1426c5510
namespace f4m_1426c5510 {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        FUN_1425fc510(apText, FUN_14259b740(apText));
        return *this;
    }

    // Appends text (FixedString::Append).
    void FUN_1425fc510(const char* apText, size_t auiLength);
    // char_traits length.
    static size_t FUN_14259b740(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

namespace _detail {

template <class T, int Capacity, int A, int B, class Allocator> class FixedString;

}  // namespace _detail

typedef _detail::FixedString<char, 32, 1, 1, StdAllocator<char> > ShortString;

}  // namespace _impl

struct StringRef;

}  // namespace bnet

// Parses a \u escape at the text into the string; returns how many characters it used.
size_t FUN_142631430(const char* apText, int aiLength, bnet::_impl::ShortString* apString);
// The character an escape letter stands for.
char FUN_14260e980(char acLetter);

namespace bnet {
namespace _impl {
namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    FixedString(FixedString& arOther);
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const T* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    friend void UnescapeInto(const StringRef& arView, ShortString& arString);

private:
    void Append(const T* apText, size_t auiLength);

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail

typedef _detail::FixedString<char, 64, 1, 1, StdAllocator<char> > NameString;

}  // namespace _impl
}  // namespace bnet

// An id string.  src: f4decomp_symbols.json (its move constructor)
struct FixedString_1426a90a0 {
    FixedString_1426a90a0(FixedString_1426a90a0& arOther);
    FixedString_1426a90a0(FixedString_1426a90a0&& arOther);
    ~FixedString_1426a90a0()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

namespace bnet {

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}
    void clear()
    {
        pText = 0;
        uiLength = 0;
    }

    // Copies into an id string.
    void FUN_1426629d0(FixedString_1426a90a0* apString) const;
    // Copies into a name string.
    void FUN_142624c00(_impl::NameString* apString) const;
    // The text as a name string.
    _impl::NameString FUN_1426a8430() const;
    // The text as a short string.
    _impl::ShortString FUN_1426c5240() const;
    // The text as an id string.
    FixedString_1426a90a0 FUN_1426c5290() const;

    const char* pText;
    size_t uiLength;
};

namespace _impl {
namespace _detail {

// Unescapes the text into the string (UnescapeString for this string type).
__forceinline void UnescapeInto(const StringRef& arView, ShortString& arString)
{
    const char* pText = arView.pText;
    const char* pEnd = arView.pText + arView.uiLength;
    bool bEscaped = false;
    for (; pText != pEnd; ++pText) {
        char cChar;
        if (bEscaped) {
            if (*pText == 'u') {
                pText += FUN_142631430(pText - 1, 6, &arString) - 2;
                bEscaped = false;
                continue;
            }
            bEscaped = false;
            cChar = FUN_14260e980(*pText);
        } else if (*pText == '\\') {
            bEscaped = true;
            continue;
        } else {
            cChar = *pText;
        }
        arString.Append(&cChar, 1);
    }
}

}  // namespace _detail
}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named object child.
    ErrorCode FUN_14269fb10(const char* apName, const ElementNode** appNode) const;
    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, StringRef* apValue) const;
};

typedef _impl::TextBuffer<0x200> ErrorText;

}  // namespace bnet

// A point in time, in ticks.
class Unknown1426c5510Time {
public:
    int64_t Ticks() const { return m_iTicks; }

private:
    int64_t m_iTicks;
};

// Reads times from the reply, reporting a missing one.
struct Unknown1426c5510ConvertTime {
    // Reads the named seconds-from-now child as a time; zero when it is missing.
    Unknown1426c5510Time FUN_1426c5420(const char* apName) const;

    const bnet::ElementNode* pNode;
    bnet::ErrorText* pErrorText;
};

// An external account: name, platform, id and secondary id.  src: layout from the code
class Unknown1426c5510ExternalAccount {
public:
    // Builds the account from its strings (the constructor).
    static Unknown1426c5510ExternalAccount FUN_1426c5310(bnet::_impl::NameString aName, bnet::_impl::ShortString aPlatform,
        FixedString_1426a90a0 aId, FixedString_1426a90a0 aSecondaryId);
    __forceinline ~Unknown1426c5510ExternalAccount() { FUN_1425df560(); }

    // Copies the account (operator=).
    void FUN_1425ff630(const Unknown1426c5510ExternalAccount& arOther);
    // Destroys the strings.
    void FUN_1425df560();

private:
    char acData[0x130];
};

// Reads the named time's ticks.
__forceinline int64_t GetTicks(const Unknown1426c5510ConvertTime& arConvert, const char* apName)
{
    Unknown1426c5510Time kTime = arConvert.FUN_1426c5420(apName);
    return kTime.Ticks();
}

// A validated session.  src: layout from the code
struct Unknown1426c5510Session {
    FixedString_1426a90a0 kToken;                   // 000
    FixedString_1426a90a0 kMasterAccountId;         // 048
    bnet::_impl::NameString kUsername;              // 090
    bnet::_impl::NameString kApplicationId;         // 0f0
    char acUnk150[0x18];                            // 150
    int iLanguage;                                  // 168
    int iScope;                                     // 16c
    Unknown1426c5510ExternalAccount kExternal;            // 170
};

// Formats into the error text.
void FUN_142694bc0(bnet::ErrorText* apText, const char* apFormat, ...);
// The scope flags of a scope string.
int FUN_1426de660(const char* apScope);
// The language code of a language name.
int FUN_1425acda0(const char* apLanguage);

// The field names, the caller's name, the "not found" formats.
extern const char DAT_1430715d0[];
extern const char DAT_1430715e8[];
extern const char DAT_143071688[];
extern const char DAT_143071618[];
extern const char DAT_143071670[];
extern const char DAT_1430716a0[];
extern const char DAT_143071658[];
extern const char DAT_142d13070[];
extern const char DAT_1430715f8[];
extern const char DAT_14307160c[];
extern const char DAT_1430716b8[];
extern const char DAT_1430716c8[];
extern const char DAT_14305cd08[];
extern const char DAT_14306a278[];
extern const char DAT_143071630[];
extern const char DAT_142d124d8[];
extern const char DAT_142df5704[];
extern const char DAT_1430716d8[];

// Reads a validated session: token, names, scope, language, the external account and the times.
// src: reasoned from the code (bnet SDK ConvertValidateSession, named by its own error text)
void FUN_1426c5510(const bnet::ElementNode* apNode, Unknown1426c5510Session* apSession, uint64_t* apError,
    bnet::ErrorText* apErrorText)
{
    {
        bnet::StringRef kValue;
        if (apNode->FUN_1426a0030(DAT_142d124d8, &kValue) == bnet::ElementNode::kOK) {
            kValue.FUN_1426629d0(&apSession->kToken);
            kValue.clear();
            if (apNode->FUN_1426a0030(DAT_14305cd08, &kValue) == bnet::ElementNode::kOK) {
                kValue.FUN_142624c00(&apSession->kUsername);
                kValue.clear();
                if (apNode->FUN_1426a0030(DAT_1430715e8, &kValue) == bnet::ElementNode::kOK) {
                    kValue.FUN_142624c00(&apSession->kApplicationId);
                } else {
                    FUN_142694bc0(apErrorText, DAT_14306a278, DAT_1430715d0, DAT_1430715e8);
                    *apError = 0x0002000000000005ull;
                    return;
                }
            } else {
                FUN_142694bc0(apErrorText, DAT_14306a278, DAT_1430715d0, DAT_14305cd08);
                *apError = 0x0002000000000005ull;
                return;
            }
        } else {
            FUN_142694bc0(apErrorText, DAT_14306a278, DAT_1430715d0, DAT_142d124d8);
            *apError = 0x0002000000000005ull;
            return;
        }
        kValue.clear();
        if (apNode->FUN_1426a0030(DAT_1430715f8, &kValue) == bnet::ElementNode::kOK) {
            kValue.FUN_1426629d0(&apSession->kMasterAccountId);
        } else {
            FUN_142694bc0(apErrorText, DAT_14306a278, DAT_1430715d0, DAT_1430715f8);
            *apError = 0x0002000000000005ull;
        }
        {
            bnet::_impl::ShortString kScope;
            kValue.clear();
            if (apNode->FUN_1426a0030(DAT_14307160c, &kValue) == bnet::ElementNode::kOK) {
                UnescapeInto(kValue, kScope);
                apSession->iScope = FUN_1426de660(kScope.c_str());
            } else {
                FUN_142694bc0(apErrorText, DAT_14306a278, DAT_1430715d0, DAT_14307160c);
                *apError = 0x0002000000000005ull;
                return;
            }
        }
        {
            bnet::_impl::ShortString kLanguage;
            kValue.clear();
            if (apNode->FUN_1426a0030(DAT_142d13070, &kValue) == bnet::ElementNode::kOK) {
                UnescapeInto(kValue, kLanguage);
            } else {
                FUN_142694bc0(apErrorText, DAT_14306a278, DAT_1430715d0, DAT_142d13070);
                *apError = 0x0002000000000005ull;
            }
            apSession->iLanguage = FUN_1425acda0(kLanguage.c_str());
        }
    }
    {
        const bnet::ElementNode* pExternal;
        if (apNode->FUN_14269fb10(DAT_143071618, &pExternal) != bnet::ElementNode::kOK) {
            *apError = 0x0002000000000005ull;
            *apErrorText = DAT_143071630;
        }
        bnet::StringRef kUsername;
        pExternal->FUN_1426a0030(DAT_143071658, &kUsername);
        bnet::StringRef kPlatform;
        pExternal->FUN_1426a0030(DAT_143071670, &kPlatform);
        bnet::StringRef kAccountId;
        pExternal->FUN_1426a0030(DAT_143071688, &kAccountId);
        bnet::StringRef kSecondaryId;
        pExternal->FUN_1426a0030(DAT_1430716a0, &kSecondaryId);
        Unknown1426c5510ExternalAccount kAccount = Unknown1426c5510ExternalAccount::FUN_1426c5310(
            kUsername.FUN_1426a8430(), kPlatform.FUN_1426c5240(), kAccountId.FUN_1426c5290(), kSecondaryId.FUN_1426c5290());
        apSession->kExternal.FUN_1425ff630(kAccount);
        {
            Unknown1426c5510ConvertTime kConvertTime = { apNode, apErrorText };
            int64_t iExpire = GetTicks(kConvertTime, DAT_1430716b8);
            if (iExpire == 0) {
                *apError = 0x0002000000000005ull;
            } else if (GetTicks(kConvertTime, DAT_142df5704) == 0) {
                *apError = 0x0002000000000005ull;
            } else {
                int64_t iRefresh = GetTicks(kConvertTime, DAT_1430716c8);
                if (iRefresh == 0) {
                    *apError = 0x0002000000000005ull;
                } else if (iExpire < iRefresh) {
                    *apErrorText = DAT_1430716d8;
                    *apError = 0x0002000000000006ull;
                } else {
                    *apError = 0;
                }
            }
        }
    }
}
}   // namespace f4m_1426c5510
