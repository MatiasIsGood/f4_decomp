// src/f4staging/f4blk_1423e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423e4050
namespace f4m_1423e4050 {
// Reading the current attribute's quoted value in place; escaped characters make it go through the parser's
// buffer. The state then moves to the next attribute or the end of the element.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* DAT_146577eb0;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 DAT_142eb5e00[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    void SetHandleEscapes(bool handle)
    {
        bool prev = HandleEscapes;
        HandleEscapes = handle;
        if (handle && !prev && *pCurChar == '&')
            DecodeEscapedChar();
    }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)DAT_146577eb0->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    bool GetNextAttributeValue(const Char** value, UPInt* valueSz);

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
bool SGMLParser<Char>::GetNextAttributeValue(const Char** value, UPInt* valueSz)
{
    bool rv = false;
    if (State == SGMLPS_VALUE)
    {
        UInt32 quote = SGMLStrIter.GetChar();
        if (quote != '"' && quote != '\'')
            State = SGMLPS_ERROR;
        else
        {
            ++SGMLStrIter;
            *value = SGMLStrIter.GetCurCharPtr();
            *valueSz = 0;
            bool bufferUsed = false;
            SGMLStrIter.SetHandleEscapes(true);
            while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != quote)
            {
                if (SGMLStrIter.IsEscapedChar())
                {
                    if (!bufferUsed)
                    {
                        BufPos = 0;
                        AppendToBuf(*value, *valueSz);
                        bufferUsed = true;
                    }
                    AppendCharToBuf((Char)SGMLStrIter.GetChar());
                }
                else if (bufferUsed)
                    AppendToBuf(SGMLStrIter.GetCurCharPtr(), SGMLStrIter.GetCurCharLen());
                else
                    *valueSz += SGMLStrIter.GetCurCharLen();
                ++SGMLStrIter;
            }
            SGMLStrIter.SetHandleEscapes(false);
            if (bufferUsed)
            {
                *value = pBuffer;
                *valueSz = BufPos;
            }
            if (SGMLStrIter.IsFinished())
                State = SGMLPS_ERROR;
            else
            {
                rv = true;
                ++SGMLStrIter;
                SkipSpaces();
                if (SGMLStrIter.GetChar() == '>' || SGMLStrIter.GetChar() == '/')
                    State = SGMLPS_END_OF_ELEMENT;
                else
                    State = SGMLPS_ATTRIBUTE;
            }
        }
    }
    if (SGMLStrIter.IsFinished())
        State = SGMLPS_ERROR;
    return rv;
}

// src: PC_PDB_2019 0x1423e4050
template bool SGMLParser<wchar_t>::GetNextAttributeValue(const wchar_t** value, UPInt* valueSz);

}}
}
}   // namespace f4m_1423e4050

// @f4 0x1423e4360
namespace f4m_1423e4360 {
// The C runtime's isdigit, called through its import thunk.
extern "C" int __cdecl isdigit(int character);

// True when the character is a decimal digit.
bool FUN_1423e4360(int character)
{
    return isdigit(character) != 0;
}
}   // namespace f4m_1423e4360

// @f4 0x1423e43d0
namespace f4m_1423e43d0 {
extern "C" const unsigned short DAT_142eb5e00[];

namespace Scaleform {
static int IsSpaceCharacter(wchar_t character)
{
    const unsigned page = DAT_142eb5e00[character >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    const unsigned bits = DAT_142eb5e00[page + ((character >> 4) & 15)];
    return (bits & (1u << (character & 15))) != 0;
}

namespace Render { namespace Text {
template<class Char> class SGMLCharIter {
public:
    static bool IsSpace(unsigned long code);
};

// src: PC_PDB_2019 0x1423e43d0
template<> bool SGMLCharIter<wchar_t>::IsSpace(unsigned long code)
{
    return IsSpaceCharacter(static_cast<wchar_t>(code)) != 0;
}
}}}
}   // namespace f4m_1423e43d0

// @f4 0x1423e4430
namespace f4m_1423e4430 {
extern "C" int isxdigit(int);
bool FUN_1423e4430(int ch)
{
    return isxdigit(ch) != 0;
}
}   // namespace f4m_1423e4430

// @f4 0x1423e4450
namespace f4m_1423e4450 {
int32_t FUN_1423e5860(void* a, void* b, void* c);

struct FUN_1423e4450_Key
{
    void* name;  // 0x00
    void* extra; // 0x08
};

// Reasoned: ordering predicate on keys.
struct FUN_1423e4450_Compare
{
    int32_t FUN_1423e4450(const FUN_1423e4450_Key* key) const;
    void* name; // 0x00
};

int32_t FUN_1423e4450_Compare::FUN_1423e4450(const FUN_1423e4450_Key* key) const
{
    return -FUN_1423e5860(key->name, name, key->extra) < 0;
}
}   // namespace f4m_1423e4450

// @f4 0x1423e44a0
namespace f4m_1423e44a0 {
// Reading element content up to the next tag in place; escapes, and runs of white space when white space is
// condensed, make it go through the parser's buffer.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* DAT_146577eb0;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 DAT_142eb5e00[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    void SetHandleEscapes(bool handle)
    {
        bool prev = HandleEscapes;
        HandleEscapes = handle;
        if (handle && !prev && *pCurChar == '&')
            DecodeEscapedChar();
    }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_NONE,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_CONTENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9,
        SGMLPS_FINISHED = 0x8000
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)DAT_146577eb0->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    bool ParseContent(const Char** content, UPInt* contentSz);

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
    bool CondenseWhite;
};

template <class Char>
bool SGMLParser<Char>::ParseContent(const Char** content, UPInt* contentSz)
{
    if (State == SGMLPS_CONTENT)
    {
        *content = SGMLStrIter.GetCurCharPtr();
        *contentSz = 0;
        bool bufferUsed = false;
        SGMLStrIter.SetHandleEscapes(true);
        while (!SGMLStrIter.IsFinished() && (SGMLStrIter.GetChar() != '<' || SGMLStrIter.IsEscapedChar()))
        {
            if (SFiswspace((wchar_t)SGMLStrIter.GetChar()) && CondenseWhite)
            {
                if (!bufferUsed)
                {
                    BufPos = 0;
                    AppendToBuf(*content, *contentSz);
                    bufferUsed = true;
                }
                AppendCharToBuf(' ');
                SkipSpaces();
            }
            else
            {
                if (SGMLStrIter.IsEscapedChar())
                {
                    if (!bufferUsed)
                    {
                        BufPos = 0;
                        AppendToBuf(*content, *contentSz);
                        bufferUsed = true;
                    }
                    AppendCharToBuf((Char)SGMLStrIter.GetChar());
                }
                else if (bufferUsed)
                    AppendToBuf(SGMLStrIter.GetCurCharPtr(), SGMLStrIter.GetCurCharLen());
                else
                    *contentSz += SGMLStrIter.GetCurCharLen();
                ++SGMLStrIter;
            }
        }
        if (bufferUsed)
        {
            *content = pBuffer;
            *contentSz = BufPos;
        }
        if (SGMLStrIter.IsFinished() || (SGMLStrIter.GetChar() == '<' && !SGMLStrIter.IsEscapedChar()))
            State = (ParserState)(State | SGMLPS_FINISHED);
        else
            State = SGMLPS_ERROR;
        SGMLStrIter.SetHandleEscapes(false);
    }
    return State != SGMLPS_ERROR;
}

// src: PC_PDB_2019 0x1423e44a0
template bool SGMLParser<wchar_t>::ParseContent(const wchar_t** content, UPInt* contentSz);

}}
}
}   // namespace f4m_1423e44a0

// @f4 0x1423e4770
namespace f4m_1423e4770 {
struct Cursor_FUN_1423e4770 {
    uint8_t* start;
    uint16_t* pos;
    uint16_t* end;
    uint32_t value;
    uint8_t escapes;
};

void FUN_1423e3650(Cursor_FUN_1423e4770* c);

struct Reader_FUN_1423e4770;
void FUN_1423e4bc0(Reader_FUN_1423e4770* r);

struct Reader_FUN_1423e4770 {
    void* unk00;
    uint32_t state;
    uint32_t unk0c;
    Cursor_FUN_1423e4770 cursor;

    bool FUN_1423e4770();
};

bool Reader_FUN_1423e4770::FUN_1423e4770()
{
    if (state == 4) {
        FUN_1423e4bc0(this);
        if (cursor.value == 0x3e) {
            Cursor_FUN_1423e4770* c = &cursor;
            state = 0x8004;
            bool esc = c->escapes != 0;
            c->start = (uint8_t*)c->pos;
            if (esc && *c->pos == 0x26) {
                FUN_1423e3650(c);
                return true;
            }
            if (c->pos < c->end) {
                c->value = *c->pos;
                c->pos = c->pos + 1;
            }
            return true;
        }
        state = 1;
    }
    return false;
}
}   // namespace f4m_1423e4770

// @f4 0x1423e4950
namespace f4m_1423e4950 {
// src: PC_PDB_2019 0x1423e4950

extern "C" int __cdecl isxdigit(int c);

namespace Scaleform
{
	int SFtowlower(wchar_t c);

	namespace Render
	{
		namespace Text
		{
			// The SGML parser reads HTML/XML attribute values.
			template<class CharType>
			class SGMLParser
			{
			public:
				static bool ParseHexInt(unsigned long* pdestVal, const CharType* pstr, unsigned __int64 len);
			};

			template<>
			bool SGMLParser<wchar_t>::ParseHexInt(unsigned long* pdestVal, const wchar_t* pstr, unsigned __int64 len)
			{
				if (!len)
					return false;

				unsigned long val = 0;
				for (unsigned __int64 i = 0; i < len; ++i, ++pstr)
				{
					if (!isxdigit(*pstr))
						return false;

					val <<= 4;
					wchar_t lc = (wchar_t)SFtowlower(*pstr);
					if (lc >= L'0' && lc <= L'9')
						val |= lc & 0xF;
					else if (lc >= L'a' && lc <= L'f')
						val |= ((lc - 1) & 0xF) + 10;
				}

				*pdestVal = val;
				return true;
			}
		}
	}
}
}   // namespace f4m_1423e4950

// @f4 0x1423e4a10
namespace f4m_1423e4a10 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int Size, class Policy> class ArrayDH { public: char data[0x20]; };

class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Alloc(size_t size, const void* pinfo);
    virtual void vb();
    virtual void Free(void* ptr);
};

namespace UTF8Util
{
    size_t DecodeString(wchar_t* pbuff, const char* putf8str, long long bytesLen);
}

namespace Render { namespace Text {

class StyleManagerBase { public: virtual void v0(); };
class TextFormat { public: char pad[0x50]; };
class ParagraphFormat { public: char pad[0x28]; };

class StyledText
{
public:
    struct HTMLImageTagInfo { char pad[8]; };
    typedef ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy> ImgArray;

protected:
    bool ParseHtml(const char* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                   const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt);
private:
    template <class T>
    bool ParseHtmlImpl(const T* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                       const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt);
};

} } }

extern Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x1423e4a10
bool Scaleform::Render::Text::StyledText::ParseHtml(const char* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                                                    const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt)
{
    wchar_t* buf = (wchar_t*)DAT_146577eb0->Alloc((htmlSize + 1) * sizeof(wchar_t), 0);
    size_t len = Scaleform::UTF8Util::DecodeString(buf, phtml, (long long)htmlSize);
    bool result = ParseHtmlImpl<wchar_t>(buf, len, pimgInfoArr, multiline, condenseWhite, pstyleMgr, txtFmt, paraFmt);
    DAT_146577eb0->Free(buf);
    return result;
}
}   // namespace f4m_1423e4a10

// @f4 0x1423e4af0
namespace f4m_1423e4af0 {
void FUN_1423e0eb0(void* a, void* b, void* c, void* d, bool e, bool f);

// Reasoned: forwards to FUN_1423e0eb0.
void FUN_1423e4af0(void* a, void* b, void* c, void* d, bool e, bool f)
{
    FUN_1423e0eb0(a, b, c, d, e, f);
}
}   // namespace f4m_1423e4af0

// @f4 0x1423e4b10
namespace f4m_1423e4b10 {
extern "C" int isdigit(int c);

// Parses an optionally signed decimal number from a wide string of the given length.
bool FUN_1423e4b10(int32_t* out, const wchar_t* text, size_t length)
{
    if (!length) {
        return false;
    }
    int32_t value = 0;
    int32_t sign = 1;
    if (*text == L'-') {
        sign = -1;
        text++;
        length--;
    } else if (*text == L'+') {
        text++;
        length--;
    }
    size_t i = 0;
    if (length) {
        do {
            if (!isdigit(*text)) {
                return false;
            }
            value = value * 10 + (*text - L'0');
            i++;
            text++;
        } while (i < length);
    }
    *out = sign * value;
    return true;
}
}   // namespace f4m_1423e4b10

// @f4 0x1423e4bc0
namespace f4m_1423e4bc0 {
// Reading an element or attribute name in place; once an escaped character turns up, the name is copied into
// the parser's buffer with the escapes decoded.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* DAT_146577eb0;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 DAT_142eb5e00[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)DAT_146577eb0->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
void SGMLParser<Char>::ParseName(const Char** name, UPInt* nameSz)
{
    *name = SGMLStrIter.GetCurCharPtr();
    *nameSz = 0;
    bool bufferUsed = false;
    while (!SGMLStrIter.IsFinished())
    {
        UInt32 ch = SGMLStrIter.GetChar();
        if (ch == '<' || ch == '=' || ch == '>' || ch == '/' || SFiswspace((wchar_t)ch))
            break;
        if (SGMLStrIter.IsEscapedChar())
        {
            if (!bufferUsed)
            {
                BufPos = 0;
                AppendToBuf(*name, *nameSz);
                bufferUsed = true;
            }
            AppendCharToBuf((Char)SGMLStrIter.GetChar());
        }
        else if (bufferUsed)
            AppendToBuf(SGMLStrIter.GetCurCharPtr(), SGMLStrIter.GetCurCharLen());
        else
            *nameSz += SGMLStrIter.GetCurCharLen();
        ++SGMLStrIter;
    }
    if (bufferUsed)
    {
        *name = pBuffer;
        *nameSz = BufPos;
    }
}

// src: PC_PDB_2019 0x1423e4bc0
template void SGMLParser<wchar_t>::ParseName(const wchar_t** name, UPInt* nameSz);

}}
}
}   // namespace f4m_1423e4bc0

// @f4 0x1423e4d90
namespace f4m_1423e4d90 {
namespace Scaleform {
namespace Render {
namespace Text {

template <class Char>
class SGMLCharIter {
public:
    const Char* pCur; // +0x00
    const Char* pNext; // +0x08
    const Char* pEnd; // +0x10
    unsigned int CurChar; // +0x18
    bool DoDecode; // +0x1C

private:
    unsigned long DecodeEscapedChar();

public:
    void NextChar() {
        pCur = pNext;
        if (DoDecode && *pCur == '&') {
            DecodeEscapedChar();
        } else if (pCur < pEnd) {
            CurChar = *pCur;
            pNext = pCur + 1;
        }
    }
};

template <class Char>
class SGMLParser {
public:
    char pad00[8];
    int State; // +0x08
    int pad0C;
    SGMLCharIter<Char> Iter; // +0x10

protected:
    void ParseName(const Char** ppname, unsigned __int64* plen);
    void SkipSpaces();

public:
    bool ParseStartTag_1423e4d90(const Char** ppname, unsigned __int64* plen);
};

template <>
bool SGMLParser<wchar_t>::ParseStartTag_1423e4d90(const wchar_t** ppname, unsigned __int64* plen) {
    if (State == 2) {
        ParseName(ppname, plen);
        if (Iter.CurChar == '>') {
            State = 0x8002;
            Iter.NextChar();
        } else if (Iter.CurChar == '/') {
            State = 6;
        } else {
            State = 7;
            SkipSpaces();
            return true;
        }
        return true;
    }
    return false;
}

}
}
}
}   // namespace f4m_1423e4d90

// @f4 0x1423e4e30
namespace f4m_1423e4e30 {
extern "C" void FUN_1423e5190(void* self, void* a, uint64_t b);
extern "C" void FUN_1423e35b0(void* self, uint64_t count);

struct Cls_1423e4e30 {
    uint8_t* data;
    uint64_t size;
    uint8_t unk10[8];
    void* unk18;
};

extern "C" void FUN_1423e4e30(Cls_1423e4e30* self, uint64_t index)
{
    uint64_t oldSize = self->size;
    uint64_t diff = oldSize - index;
    FUN_1423e5190(self, self->unk18, diff);
    if (diff > oldSize) {
        uint64_t count = diff - oldSize;
        uint8_t* p = self->data + oldSize * 0x98;
        FUN_1423e35b0(p, count);
    }
}
}   // namespace f4m_1423e4e30

// @f4 0x1423e4e90
namespace f4m_1423e4e90 {
extern "C" void FUN_1423e5190(void* self, void* a, uint64_t b);
extern "C" void FUN_1423e2e80(void* self, void* a);

struct Cls_1423e4e90 {
    void* data;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1423e4e90(Cls_1423e4e90* self, void* a)
{
    uint64_t r8 = self->count + 1;
    void* rdx = reinterpret_cast<void*>(self->unk18);
    FUN_1423e5190(self, rdx, r8);
    uint64_t n = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x98 + n * 0x98;
    if (p != nullptr) {
        FUN_1423e2e80(p, a);
    }
}
}   // namespace f4m_1423e4e90

// @f4 0x1423e4ee0
namespace f4m_1423e4ee0 {
extern "C" void FUN_1423e5260(void* self, uint64_t param, uint64_t count);
extern "C" void FUN_1423e3080(void* self, void* param);

struct FUN_1423e4ee0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1423e4ee0(FUN_1423e4ee0_Struct* self, void* param)
{
    FUN_1423e5260(self, self->unk18, self->unk08 + 1);
    uint64_t count = self->unk08;
    uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unk00) - 0x40 + (count << 6);
    if (ptr != nullptr) {
        FUN_1423e3080(ptr, param);
    }
}
}   // namespace f4m_1423e4ee0

// @f4 0x1423e4f30
namespace f4m_1423e4f30 {
extern "C" void FUN_1423e5190(void* self, void* a, uint64_t b);
extern "C" void FUN_1423e2e80(void* self, void* a);

struct Cls_1423e4e90 {
    void* data;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1423e4f30(Cls_1423e4e90* self, void* a)
{
    uint64_t r8 = self->count + 1;
    void* rdx = reinterpret_cast<void*>(self->unk18);
    FUN_1423e5190(self, rdx, r8);
    uint64_t n = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x98 + n * 0x98;
    if (p != nullptr) {
        FUN_1423e2e80(p, a);
    }
}
}   // namespace f4m_1423e4f30

// @f4 0x1423e4f80
namespace f4m_1423e4f80 {
extern "C" void FUN_1423e5260(void* self, uint64_t param, uint64_t count);
extern "C" void FUN_1423e3080(void* self, void* param);

struct FUN_1423e4ee0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1423e4f80(FUN_1423e4ee0_Struct* self, void* param)
{
    FUN_1423e5260(self, self->unk18, self->unk08 + 1);
    uint64_t count = self->unk08;
    uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unk00) - 0x40 + (count << 6);
    if (ptr != nullptr) {
        FUN_1423e3080(ptr, param);
    }
}
}   // namespace f4m_1423e4f80

// @f4 0x1423e4fd0
namespace f4m_1423e4fd0 {
// FUN_1423e4fd0: 166 bytes.
// Real name (PC_PDB_2019): Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve
// Declaration: void Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve(void const* pheapAddr, unsigned __int64 newCapacity)
// Decorated: ?Reserve@?$ArrayDataBase@U?$SGMLStackElemDesc@_W@Text@Render@Scaleform@@U?$AllocatorDH@U?$SGMLStackElemDesc@_W@Text@Render@Scaleform@@$01@4@UArrayDefaultPolicy@4@@Scaleform@@QEAAXPEBX_K@Z
// Original source file: Scaleform/Render/Text/Text_HTMLParser.cpp
// Tag it: // src: PC_PDB_2019 0x1423e4fd0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1423e4fd0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x1423e4fd0
// Scaleform::ArrayDataBase<SGMLStackElemDesc<wchar_t>, AllocatorDH<..., 2>, ArrayDefaultPolicy>::Reserve
// (Scaleform/Render/Text/Text_HTMLParser.cpp); body as in the Scaleform SDK (SF_ArrayBase.h).

namespace Scaleform
{
    typedef size_t UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    namespace Render
    {
        namespace Text
        {
            // src: Scaleform SDK (SGMLStackElemDesc; only its size matters here)
            template <class Char>
            struct SGMLStackElemDesc
            {
                char Desc[0x98];
            };
        }
    }

    // src: Scaleform SDK (AllocatorDH: allocations from the heap passed in)
    template <class T, int SID>
    struct AllocatorDH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            AllocInfo info(SID);
            return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt GetMinCapacity() const { return 0; }
        UPInt GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
                else
                    Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Policy.SetCapacity(newCapacity);
            }
        }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    template void ArrayDataBase<Render::Text::SGMLStackElemDesc<wchar_t>,
        AllocatorDH<Render::Text::SGMLStackElemDesc<wchar_t>, 2>, ArrayDefaultPolicy>::Reserve(const void*, UPInt);
}
}   // namespace f4m_1423e4fd0
