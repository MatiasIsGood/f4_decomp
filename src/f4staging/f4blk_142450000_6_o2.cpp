// src/f4staging/f4blk_142450000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x142456080
namespace f4m_142456080 {
// Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleTextDecoration
// src: PC_PDB_2019 0x142456080

namespace Scaleform {

class ArrayDefaultPolicy {};

template <class T, int N, class Policy>
class Array {
 public:
  T* Data;
  unsigned long long Size;
  unsigned long long Capacity;
};

namespace Render {
namespace Text {

class TextFormat {
 public:
  void SetUnderline(bool enable);
};

class Style : public TextFormat {};

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

enum TokenType {
  TT_Name = 0,
  TT_QString = 1,
  TT_WhiteSpace = 2
};

template <class T>
class CSSToken {
 public:
  TokenType Type;
  T* pBase;
  unsigned long long Length;
};

template <class T>
class TextStyleParserHandler {
 private:
  void HandleTextDecoration(
      Scaleform::Array<Scaleform::Render::Text::Style*, 2, ArrayDefaultPolicy> const& styles,
      Scaleform::Array<Scaleform::GFx::Text::CSSToken<T>, 2, ArrayDefaultPolicy> const& value);
};

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform

int FUN_1423e5860(const wchar_t* pBase, const char* value, unsigned long long count);
void FUN_142271b40(Scaleform::Render::Text::Style* style, bool enable);

void Scaleform::GFx::Text::TextStyleParserHandler<wchar_t>::HandleTextDecoration(
    Scaleform::Array<Scaleform::Render::Text::Style*, 2, ArrayDefaultPolicy> const& styles,
    Scaleform::Array<Scaleform::GFx::Text::CSSToken<wchar_t>, 2, ArrayDefaultPolicy> const& value) {
  Scaleform::GFx::Text::CSSToken<wchar_t>* tokens = value.Data;
  unsigned long long i = 0;
  unsigned long long start = 0;

  if (tokens[0].Type == TT_WhiteSpace) {
    start = i + 1;
    if (value.Size < 2)
      return;
  }

  const Scaleform::GFx::Text::CSSToken<wchar_t>* token = &tokens[start];
  if (token->Type != TT_Name && (token->Type != TT_QString || token->Length <= 2))
    return;

  const wchar_t* pBase = token->pBase;
  unsigned long long length = token->Length;
  if (token->Type == TT_QString) {
    ++pBase;
    length -= 2;
  }

  if (FUN_1423e5860(pBase, "none", length < 4 ? length : 4) == 0) {
    for (; i < styles.Size; ++i)
      FUN_142271b40(styles.Data[i], false);
  } else if (FUN_1423e5860(pBase, "underline", length < 9 ? length : 9) == 0) {
    for (; i < styles.Size; ++i)
      FUN_142271b40(styles.Data[i], true);
  }
}
}   // namespace f4m_142456080

// @f4 0x142456180
namespace f4m_142456180 {
// src: PC_PDB_2019 (namespaces, class names, member names and layouts)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned short UInt16;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
namespace Text {

    struct ParagraphFormat {
        char beforeIndent[10];
        SInt16 Indent;
        char beforeMask[6];
        UInt16 PresentMask;
        void SetIndent(SInt16 v) { Indent = v; PresentMask |= 4; }
    };
    struct Style {
        char textFormat[0x60];
        ParagraphFormat mParagraphFormat;
    };
    template <class Char>
    class SGMLParser {
    public:
        static bool ParseFloat(float* pdestVal, const Char* pstr, UPInt len);
    };

}  // namespace Text
}  // namespace Render

namespace GFx {
namespace Text {

    enum CSSTokenType {
        Tok_Unknown = 0,
        Tok_Ident = 1,
        Tok_Whitespace = 2,
        Tok_Number = 3
    };

    template <class Char>
    struct CSSToken {
        int Type;
        const Char* pData;
        UPInt Length;
    };

    template <class Char>
    class TextStyleParserHandler {
        typedef Array<Render::Text::Style*, 2, ArrayDefaultPolicy> StyleArray;
        typedef Array<CSSToken<Char>, 2, ArrayDefaultPolicy> TokenArray;

    private:
        void HandleTextIndent(const StyleArray& styles, const TokenArray& value);
    };

    // src: PC_PDB_2019 0x142456180
    template <>
    void TextStyleParserHandler<wchar_t>::HandleTextIndent(const StyleArray& styles, const TokenArray& value)
    {
        UPInt i = 0;
        if (value[0].Type == Tok_Whitespace) {
            ++i;
            if (value.GetSize() < 2) {
                return;
            }
        }
        if (value[i].Type == Tok_Number) {
            UPInt len = value[i].Length;
            const wchar_t* pstr = value[i].pData;
            float num = 0;
            Render::Text::SGMLParser<wchar_t>::ParseFloat(&num, pstr, len);
            if (num != 0) {
                UPInt j = 0;
                if (j < styles.GetSize()) {
                    SInt16 valueToSet = static_cast<SInt16>(num);
                    for (; j < styles.GetSize(); ++j) {
                        styles[j]->mParagraphFormat.SetIndent(valueToSet);
                    }
                }
            }
        }
    }

}  // namespace Text
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142456180

// @f4 0x142456270
namespace f4m_142456270 {
extern uint16_t DAT_142eb53a0[];

uint32_t FUN_142456270(void* object, uint16_t value)
{
    uint32_t kind = DAT_142eb53a0[value >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (value >> 4) & 0xf;
    uint32_t index = value & 0xf;
    uint32_t bits = DAT_142eb53a0[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_142456270

// @f4 0x1424562c0
namespace f4m_1424562c0 {
extern uint16_t DAT_142eb5a40[];

uint32_t FUN_1424562c0(void* object, uint16_t value)
{
    uint32_t kind = DAT_142eb5a40[value >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (value >> 4) & 0xf;
    uint32_t index = value & 0xf;
    uint32_t bits = DAT_142eb5a40[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_1424562c0

// @f4 0x142456310
namespace f4m_142456310 {
bool FUN_142456310(const uint64_t* self)
{
    return *self == 0xffffffffffffffffULL;
}
}   // namespace f4m_142456310

// @f4 0x142456320
namespace f4m_142456320 {
// Always true (a trivial override).
bool FUN_142456320()
{
    return true;
}
}   // namespace f4m_142456320

// @f4 0x142456330
namespace f4m_142456330 {
// Always true (a trivial override).
bool FUN_142456330()
{
    return true;
}
}   // namespace f4m_142456330

// @f4 0x142456340
namespace f4m_142456340 {
// The two-level bit table.  src: reasoned name
extern "C" uint16_t DAT_142eb5e00[];

// Decodes the bit selected by the value's page, row and bit fields.
int FUN_142456340(void* unused, uint16_t value)
{
    uint32_t page = DAT_142eb5e00[value >> 8];
    if (page == 0)
        return 0;
    if (page == 1)
        return (int)page;

    uint32_t bits = DAT_142eb5e00[page + ((value >> 4) & 0xf)];
    if (bits & (1u << (value & 0xf)))
        return 1;

    return 0;
}
}   // namespace f4m_142456340

// @f4 0x142456390
namespace f4m_142456390 {
extern uint16_t DAT_142eb60a0[];

uint32_t FUN_142456390(void* object, uint16_t value)
{
    uint32_t kind = DAT_142eb60a0[value >> 8];
    if (kind == 0)
        return 0;
    if (kind == 1)
        return kind;
    uint32_t field = (value >> 4) & 0xf;
    uint32_t index = value & 0xf;
    uint32_t bits = DAT_142eb60a0[kind + field];
    return (bits & (1u << index)) != 0;
}
}   // namespace f4m_142456390

// @f4 0x142456600
namespace f4m_142456600 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp, CSSParser<T>::Parse
// src: PC_PDB_2019 0x142456600

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }

    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

template<class T, int Stat> struct AllocatorGH
{
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize);

    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void Clear() { Data.Resize(0); }
    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template<class T, int Stat = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Stat>, SizePolicy> >
{
};

namespace GFx { namespace Text {

template <typename T>
struct CSSToken
{
    enum TokenType
    {
        TT_Name,
        TT_QString,
        TT_WhiteSpace,
        TT_Number,
        TT_HexNumber,
        TT_Comma,
        TT_OpenBrace,
        TT_CloseBrace,
        TT_SemiColon,
        TT_Colon,
        TT_EOF,
        TT_Unknown,
    };

    TokenType       Type;
    const T*        pBase;
    UPInt           Length;

    CSSToken() : Type(TT_Unknown), pBase(0), Length(0) {}
    CSSToken(TokenType type) : Type(type), pBase(0), Length(0) {}
    CSSToken(TokenType type, const T* pbase, UPInt sz)
        : Type(type), pBase(pbase), Length(sz) {}

    bool operator== (TokenType type)
    {
        return Type == type;
    }

    void operator+= (const CSSToken& tok)
    {
        Length += tok.Length;
    }
};

template <typename T>
class CSSTokenizer
{
public:
    CSSTokenizer(const T* buffer, UPInt len)
        : pCurr(buffer), pEnd(buffer+len), CurrentToken(CSSToken<T>::TT_Unknown),
          LineNo(1), ColNo(1), LineDev(0), ColDev(0) {}

    CSSToken<T>     GetNextToken();

    UPInt           GetLineNo()     { return LineNo; }
    UPInt           GetColNo()      { return ColNo; }

private:
    const T*        pCurr;
    const T*        pEnd;
    CSSToken<T>     CurrentToken;
    UPInt           LineNo;
    UPInt           ColNo;
    UPInt           LineDev;
    UPInt           ColDev;
};

template <typename T>
class CSSHandler
{
public:
    virtual ~CSSHandler() {}

    virtual void    OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata) = 0;
    virtual void    CloseCSSSelectorBlock(void* pdata) = 0;
    virtual void    PushCSSSelectorProperty(const CSSToken<T>& name,
        const Array< CSSToken<T> >& value,
        void* pdata) = 0;
};

template <typename T>
class CSSParser
{
private:
    enum ParseState
    {
        PS_ReadStyleName,
        PS_ReadPropertyName,
        PS_ReadPropertyValue,
        PS_Success,
        PS_Error,
    };

    CSSToken<T>             SelectorName;
    CSSToken<T>             PropertyName;
    Array< CSSToken<T> >   PropertyValue;

    bool                    bPseudoClass;
    bool                    bPropValSpool;
    UPInt                   PropValLinePos, PropValColPos;

public:
    CSSParser() : bPseudoClass(false), bPropValSpool(false) {}

    bool Parse(const T* buffer, UPInt len, CSSHandler<T>* handler, void* pdata);
};

template <typename T>
bool CSSParser<T>::Parse(const T* buffer, UPInt len, CSSHandler<T>* handler, void* pdata)
{
    bool                        done = false;
    CSSTokenizer<T>             tokens(buffer, len);
    CSSToken<T>                 token;
    ParseState                  state = PS_ReadStyleName;
    bool                        preserveToken = false;

    while ( !done )
    {
        if (state == PS_Error)
            break;
        if (!preserveToken)
            token = tokens.GetNextToken();
        else
            preserveToken = false;
        if (token == CSSToken<T>::TT_EOF)
            state = PS_Success;
        switch (state)
        {
        case PS_ReadStyleName:
            {
                switch (token.Type)
                {
                case CSSToken<T>::TT_WhiteSpace:
                    if (bPseudoClass)
                    {
                        state = PS_Error;
                    }
                    break;

                case CSSToken<T>::TT_Name:
                    if (!bPseudoClass)
                    {
                        SelectorName = token;
                        token = tokens.GetNextToken();
                        if (token == CSSToken<T>::TT_Colon)
                        {
                            SelectorName += token;
                            bPseudoClass = true;
                            break;
                        }
                        preserveToken = true;
                    }
                    else
                        SelectorName += token;
                    handler->OpenCSSSelectorBlock(SelectorName, pdata);
                    if (!preserveToken)
                        token = tokens.GetNextToken();
                    else
                        preserveToken = false;
                    if (token == CSSToken<T>::TT_WhiteSpace) token = tokens.GetNextToken();
                    switch (token.Type)
                    {
                    case CSSToken<T>::TT_Comma:
                        state = PS_ReadStyleName;
                        bPseudoClass = false;
                        break;
                    case CSSToken<T>::TT_OpenBrace:
                        state = PS_ReadPropertyName;
                        bPseudoClass = false;
                        break;
                    default:
                        state = PS_Error;
                    }
                    break;

                default:
                    state = PS_Error;
                }
                break;
            }

        case PS_ReadPropertyName:
            {
                switch (token.Type)
                {
                case CSSToken<T>::TT_WhiteSpace:   break;

                case CSSToken<T>::TT_CloseBrace:
                    handler->CloseCSSSelectorBlock(pdata);
                    state = PS_ReadStyleName;
                    break;

                case CSSToken<T>::TT_Name:
                    PropertyName = token;
                    token = tokens.GetNextToken();
                    if (token == CSSToken<T>::TT_WhiteSpace) token = tokens.GetNextToken();
                    if (token == CSSToken<T>::TT_Colon)
                        state = PS_ReadPropertyValue;
                    else
                    {
                        state = PS_Error;
                    }
                    break;

                default:
                    {
                        state = PS_Error;
                    }
                }
                break;
            }

        case PS_ReadPropertyValue:
            {
                switch (token.Type)
                {
                case CSSToken<T>::TT_SemiColon:
                    handler->PushCSSSelectorProperty(
                        PropertyName,
                        PropertyValue,
                        pdata);

                    bPropValSpool = false;
                    state = PS_ReadPropertyName;
                    break;

                case CSSToken<T>::TT_CloseBrace:
                    handler->PushCSSSelectorProperty(
                        PropertyName,
                        PropertyValue,
                        pdata);
                    handler->CloseCSSSelectorBlock(pdata);
                    bPropValSpool = false;
                    state = PS_ReadStyleName;
                    break;

                default:
                    if (!bPropValSpool)
                    {
                        PropertyValue.Clear();
                        bPropValSpool = true;
                        if (token == CSSToken<T>::TT_WhiteSpace)
                            token = tokens.GetNextToken();
                        PropValLinePos = tokens.GetLineNo();
                        PropValColPos = tokens.GetColNo();
                    }
                    PropertyValue.PushBack(token);
                }
                break;
            }
        default:
                done = true;
        }
    }
    if (state == PS_Success)
        return true;
    else
    {
        return false;
    }
}

template bool CSSParser<wchar_t>::Parse(const wchar_t*, UPInt, CSSHandler<wchar_t>*, void*);

}}}
}   // namespace f4m_142456600

// @f4 0x1424569b0
namespace f4m_1424569b0 {
extern "C" void* DAT_146577eb0;
extern "C" void* FUN_14211d2f0(void* dst, const void* src, uint64_t count);
extern "C" bool FUN_1424537d0(void* self, void* a, void* b);

extern "C" bool FUN_1424569b0(void* self, const void* src, uint64_t count)
{
    void* mgr = DAT_146577eb0;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    void* buf = reinterpret_cast<void*(*)(void*, uint64_t, uint64_t)>(vtbl[0x50 / 8])(mgr, count * 2 + 2, 0);
    void* converted = FUN_14211d2f0(buf, src, count);
    bool result = FUN_1424537d0(self, buf, converted);
    void* mgr2 = DAT_146577eb0;
    void** vtbl2 = *reinterpret_cast<void***>(mgr2);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[0x60 / 8])(mgr2, buf);
    return result;
}
}   // namespace f4m_1424569b0

// @f4 0x142456a60
namespace f4m_142456a60 {
void FUN_142456e60(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            FUN_142456e60(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        FUN_142456e60(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void FUN_142456a60(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142456a60

// @f4 0x142456ae0
namespace f4m_142456ae0 {
namespace Scaleform {

typedef uint64_t UPInt;

namespace GFx {
namespace Text {
template <class Char>
struct CSSToken {
    enum TokenType {
        Tok_Empty,
    };

    TokenType Type;
    const Char* pBase;
    UPInt Length;
};
}  // namespace Text
}  // namespace GFx

// Allocates array storage from the global heap under the stat id SID.
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count) {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);
};

// src: PC_PDB_2019 0x142456ae0
template <class T, class Allocator, class SizePolicy>
void ArrayData<T, Allocator, SizePolicy>::PushBack(const T& val) {
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
}

template void ArrayData<GFx::Text::CSSToken<wchar_t>, AllocatorGH<GFx::Text::CSSToken<wchar_t>, 2>, ArrayDefaultPolicy>::PushBack(
    const GFx::Text::CSSToken<wchar_t>& val);

}  // namespace Scaleform
}   // namespace f4m_142456ae0

// @f4 0x142456e60
namespace f4m_142456e60 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace Render {
namespace Text {
struct Style;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142456e60
template <>
void ArrayDataBase<Scaleform::Render::Text::Style*, AllocatorGH<Scaleform::Render::Text::Style*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::Text::Style*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Text::Style**)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::Style*) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::Style**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::Style*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142456e60

// @f4 0x142456f00
namespace f4m_142456f00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve_142456f00(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
class Formatter;

class MsgFormat
{
public:
    enum ERecType : int;

    struct str_ptr
    {
        const char* Str;
        unsigned char Len;
        unsigned char ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool Allocated;
    };

    union fmt_value
    {
        Scaleform::MsgFormat::str_ptr String;
        Scaleform::MsgFormat::fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        Scaleform::MsgFormat::ERecType RecType;
        Scaleform::MsgFormat::fmt_value RecValue;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142456f00
template <>
void ArrayDataBase<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::Reserve_142456f00(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Realloc(Data, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        } else {
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142456f00

// @f4 0x142456fa0
namespace f4m_142456fa0 {
extern "C" void FUN_142456e60(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_142456fa0(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            FUN_142456e60(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        FUN_142456e60(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_142456fa0
