// src/f4staging/f4blk_141940000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141942020
namespace f4m_141942020 {
class hkStreamReader;

// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:
		__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
		__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
		__forceinline hkSubString() : m_start(0), m_end(0) {}
		__forceinline void operator=(const hkSubString& rhs) { m_start = rhs.m_start; m_end = rhs.m_end; }

		const char* m_start;
		const char* m_end;
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();
		hkUlong getWithDefault(hkUlong key, hkUlong def) const;

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:
		__forceinline V getWithDefault(const char* key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const;

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
__forceinline hkSubString hkParserBuffer::getLexeme(int startIndex, int endIndex) const
{
	const char* base = m_buffer.begin() + m_bufferStart;
	return hkSubString(base + startIndex, base + endIndex);
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const { return m_buffer.getLexeme(startIndex, endIndex); }

	protected:
		hkParserBuffer m_buffer;
		int m_state;
};

// Havok 2014.1 hkXmlStreamParser.h
class hkXmlStreamParser : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_ERROR,
			TOKEN_EOF,
		};

		hkResult getValue(const char* key, hkSubString& value) const;

	protected:
		struct SubString
		{
			int m_start;
			int m_end;
		};

		hkStringMap<int> m_attribMap;
		hkArray<const char*> m_keys;
		hkArray<char> m_keyStorage;
		hkXmlLexAnalyzer m_lex;
		hkArray<SubString> m_lexemes;
		Token m_token;
};

// src: PC_PDB_2019 0x141942020
hkResult hkXmlStreamParser::getValue(const char* key, hkSubString& value) const
{
	int index = m_attribMap.getWithDefault(key, -1);
	if (index < 0)
	{
		return HK_FAILURE;
	}
	const SubString& sub = m_lexemes[index];
	value = m_lex.getLexeme(sub.m_start, sub.m_end);
	return HK_SUCCESS;
}
}   // namespace f4m_141942020

// @f4 0x1419420c0
namespace f4m_1419420c0 {
typedef int64_t hkInt64;
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }
    bool operator!=(hkResultEnum e) const { return m_enum != e; }

    hkResultEnum m_enum;
};

struct hkSubString
{
    hkSubString() : m_start(0), m_end(0) {}

    const char* m_start;
    const char* m_end;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkXmlStreamParser : public hkReferencedObject
{
public:
    hkResult getValue(const char* key, hkSubString& valueOut) const;
    hkResult getIntAttribute(const char* key, int& value) const;
    static hkResult parseInt(const hkSubString& subString, hkInt64& valueOut);
};

// Reads the quoted value of attribute key as an integer.
// src: PC_PDB_2019 0x1419420c0
hkResult hkXmlStreamParser::getIntAttribute(const char* key, int& value) const
{
    hkSubString subString;
    if (getValue(key, subString) == HK_SUCCESS && subString.m_start[0] == '"' && subString.m_end[-1] == '"')
    {
        subString.m_start++;
        subString.m_end--;

        hkInt64 localValue = 0;
        hkResult res = parseInt(subString, localValue);
        value = int(localValue);
        return res;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1419420c0

// @f4 0x141942170
namespace f4m_141942170 {
struct StringSpan_141942170
{
    char* begin;                     
    char* end;                       
};

struct ParseResult_141942170
{
    int status;                      
};

ParseResult_141942170* FUN_141942020(void* reader, void* scratch, void* context, StringSpan_141942170* span);
void FUN_141942860(ParseResult_141942170* result, StringSpan_141942170* span, void* arg4);

ParseResult_141942170* FUN_141942170(void* reader, ParseResult_141942170* result, void* context, void* arg4)
{
    void* scratch;
    StringSpan_141942170 span;
    span.begin = 0;
    span.end = 0;

    ParseResult_141942170* parsed = FUN_141942020(reader, &scratch, context, &span);
    if (parsed->status == 0 && *span.begin == '"' && span.end[-1] == '"')
    {
        ++span.begin;
        --span.end;
        FUN_141942860(result, &span, arg4);
        return result;
    }
    result->status = 1;
    return result;
}
}   // namespace f4m_141942170

// @f4 0x141942200
namespace f4m_141942200 {
// src: PC_PDB_2019 0x141942200
// The parser looks up key and reports whether the lookup succeeded.

struct SubString
{
    unsigned __int64 begin;
    unsigned __int64 end;
};

int* FUN_141942020(void* parser, int* status, const char* key, SubString* subString);

unsigned char* FUN_141942200(void* parser, unsigned char* out, const char* key)
{
    int status;
    SubString subString;
    int* result = FUN_141942020(parser, &status, key, &subString);
    *out = (unsigned char)(*result == 0);
    return out;
}
}   // namespace f4m_141942200

// @f4 0x141942230
namespace f4m_141942230 {
int64_t * FUN_141942230(int64_t argument1,int64_t *argument2)
{
  *argument2 = (int64_t)*(int *)(argument1 + 0x6c) + *(int64_t *)(argument1 + 0x78);
  argument2[1] = *(int64_t *)(argument1 + 0x70);
  return argument2;
}
}   // namespace f4m_141942230

// @f4 0x141942250
namespace f4m_141942250 {
// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:

		const char* m_start;
		const char* m_end;

		friend hkOstream& operator<<(hkOstream& stream, const hkSubString& text);
};

// Havok 2014.1 hkXmlStreamParser.h, only what this function uses.
class hkXmlStreamParser : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_ERROR,
			TOKEN_EOF,
		};

		Token advance();
		hkSubString getBlockName() const;
		hkSubString getLexeme() const;
		void dumpParse(hkOstream& out);
};

// Writes the block name and its attributes (helper in the same unit, not in the map).
void FUN_141942ed0(hkXmlStreamParser& parser, hkOstream& out);

// Reads the whole stream and writes each token back out as XML text.
// src: PC_PDB_2019 0x141942250
void hkXmlStreamParser::dumpParse(hkOstream& out)
{
	while ( true )
	{
		Token tok = advance();
		switch (tok)
		{
			case TOKEN_QBLOCK:
			{
				out << "<?";
				FUN_141942ed0(*this, out);
				out << "?>\n";
				break;
			}
			case TOKEN_BLOCK_START:
			case TOKEN_BLOCK_START_END:
			{
				out << "<";
				FUN_141942ed0(*this, out);
				if (tok == TOKEN_BLOCK_START_END)
				{
					out << "/";
				}
				out << ">\n";
				break;
			}
			case TOKEN_BLOCK_END:
			{
				out << "</" << getBlockName() << ">\n";
				break;
			}
			case TOKEN_TEXT:
			case TOKEN_WHITESPACE:
			{
				out << getLexeme();
				break;
			}
			case TOKEN_ERROR:
			case TOKEN_EOF:
			{
				return;
			}
		}
	}
}
}   // namespace f4m_141942250

// @f4 0x1419423a0
namespace f4m_1419423a0 {
struct Range_1419423a0
{
    const char* begin;   
    const char* end;     
};

bool* FUN_1419423a0(bool* result, Range_1419423a0* range)
{
    for (const char* p = range->begin, *e = range->end; p < e; ++p)
    {
        if (*p == '&')
        {
            *result = true;
            return result;
        }
    }

    *result = false;
    return result;
}
}   // namespace f4m_1419423a0

// @f4 0x1419423e0
namespace f4m_1419423e0 {
struct hkSubString { const char* m_start; const char* m_end; };
class hkXmlStreamParser {
public:
    static hkResult decodeString(const hkSubString&, hkStringBuf&);
};

// src: PC_PDB_2019 0x1419423e0
hkResult hkXmlStreamParser::decodeString(const hkSubString& subString, hkStringBuf& buf) {
    buf.clear();
    const char* cur = subString.m_start;
    const char* end = subString.m_end;
    while (cur < end) {
        if (*cur == '&') {
            int remaining = int(end - cur);
            if (remaining >= 5 && !hkString::strNcmp(cur + 1, "amp;", 4)) {
                buf.append("&", 1); cur += 5;
            } else if (remaining >= 4 && !hkString::strNcmp(cur + 1, "lt;", 3)) {
                buf.append("<", 1); cur += 4;
            } else if (remaining >= 4 && !hkString::strNcmp(cur + 1, "gt;", 3)) {
                buf.append(">", 1); cur += 4;
            } else if (remaining >= 6 && !hkString::strNcmp(cur + 1, "quot;", 5)) {
                buf.append("\"", 1); cur += 6;
            } else if (remaining >= 6 && !hkString::strNcmp(cur + 1, "apos;", 5)) {
                buf.append("'", 1); cur += 6;
            } else if (cur[1] == '#' && cur[2] >= '0' && cur[2] <= '9' && remaining >= 4) {
                const char* p = cur + 2;
                while (p < end && *p >= '0' && *p <= '9') ++p;
                if (p >= end || *p != ';' || int(p - cur) > 16) return HK_FAILURE;
                char buffer[16];
                hkString::strNcpy(buffer, cur + 2, int(p - cur) - 2);
                buffer[p - cur - 2] = 0;
                int value = hkString::atoi(buffer);
                if (unsigned(value) > 255) return HK_FAILURE;
                buffer[0] = char(value);
                buffer[1] = 0;
                buf.append(buffer);
                cur = p + 1;
            } else return HK_FAILURE;
        } else {
            const char* p = cur + 1;
            while (p < end && *p != '&') ++p;
            buf.append(cur, int(p - cur));
            cur = p;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1419423e0

// @f4 0x141942650
namespace f4m_141942650 {
typedef struct
{
    const char* m_start;
    const char* m_end;
    int getLength() const { return (int)((unsigned int)(uintptr_t)m_end - (unsigned int)(uintptr_t)m_start); }
} hkSubString;

typedef struct
{
    // src: PC_PDB_2019 0x141942650
    static hkResult parseInt(const hkSubString& subString, int& signOut, unsigned __int64& magOut);
} hkXmlStreamParser;

hkResult hkXmlStreamParser::parseInt(const hkSubString& subString, int& signOut, unsigned __int64& magOut)
{
    signOut = 1;
    if (subString.getLength() <= 0)
        return HK_FAILURE;

    const char* end = subString.m_end;
    const char* start = subString.m_start;
    const char* p = subString.m_start;
    if (*p == '-')
    {
        signOut = -1;
        ++start;
        p = start;
    }
    if (p >= end)
        return HK_FAILURE;

    if (end - p > 2 && p[0] == '0' && (p[1] == 'x' || p[1] == 'X'))
    {
        p += 2;
        while (p < end)
        {
            unsigned char c = *p;
            if ((unsigned char)(c - '0') <= 9 ||
                (unsigned char)(c - 'A') <= 5 ||
                (unsigned char)(c - 'a') <= 5)
                ++p;
            else
                return HK_FAILURE;
        }
    }
    else
    {
        while (p < end)
        {
            unsigned char c = *p;
            if ((unsigned char)(c - '0') > 9)
                return HK_FAILURE;
            ++p;
        }
    }

    char buffer[0x20];
    hkString::strNcpy(buffer, start, (int)(end - start));
    buffer[end - start] = 0;
    magOut = hkString::atoull(buffer, 0);
    return HK_SUCCESS;
}
}   // namespace f4m_141942650

// @f4 0x141942780
namespace f4m_141942780 {
// src: PC_PDB_2019 0x141942780
// static hkResult hkXmlStreamParser::parseInt(const hkSubString& subString, hkInt64& valueOut)
// (Havok/Common/Serialize/Util/Xml/hkXmlStreamParser.cpp): parses an optionally negative decimal integer.

typedef __int64 hkInt64;
typedef unsigned __int64 hkUint64;

// src: PC_PDB_2019 (hkResultEnum)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: PC_PDB_2019 (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    int length() const { return int(m_end - m_start); }

    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkString)
namespace hkString
{
    void strNcpy(char* dst, const char* src, int n);
}

// True for a decimal digit.
static inline bool _isDigit(char c)
{
    return c >= '0' && c <= '9';
}

hkUint64 FUN_141654a80(const char* in, const char** end);   // hkString::atoull

// src: PC_PDB_2019 (hkXmlStreamParser, reduced)
class hkXmlStreamParser
{
public:
    static hkResult parseInt(const hkSubString& subString, hkInt64& valueOut);
};

hkResult hkXmlStreamParser::parseInt(const hkSubString& subString, hkInt64& valueOut)
{
    if (subString.length() <= 0)
        return HK_FAILURE;

    const char* start = subString.m_start;
    const char* end = subString.m_end;
    const char* cur = start;
    if (*cur == '-')
        cur++;
    if (cur >= end)
        return HK_FAILURE;

    if (!_isDigit(*cur))
        return HK_FAILURE;
    while (++cur < end) {
        if (!_isDigit(*cur))
            return HK_FAILURE;
    }

    char buffer[32];
    hkString::strNcpy(buffer, start, int(end - start));
    buffer[end - start] = 0;
    valueOut = hkInt64(FUN_141654a80(buffer, 0));
    return HK_SUCCESS;
}
}   // namespace f4m_141942780

// @f4 0x141942a30
namespace f4m_141942a30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void FUN_1414d7200(void* allocator, void* array, int entrySize);

extern unsigned char DAT_14382a4d0[];

struct Lexeme
{
    int32_t first;
    int32_t second;
};

struct LexemeArray
{
    Lexeme* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

class hkXmlStreamParser
{
public:
    void FUN_141942a30();
    uint8_t unknown000[0x68];
    int32_t unknown068;
    int32_t unknown06c;
    int32_t unknown070;
    uint8_t unknown074[0x4];
    int32_t unknown078;
    uint8_t unknown07c[0x24];
    LexemeArray lexemes;
};

void hkXmlStreamParser::FUN_141942a30()
{
    LexemeArray& array = lexemes;
    int32_t capacity = array.capacityAndFlags & 0x3fffffff;
    if (array.count == capacity)
        FUN_1414d7200(DAT_14382a4d0, &array, sizeof(Lexeme));
    int32_t index = array.count;
    Lexeme* entry = array.entries + index;
    array.count = index + 1;
    entry->first = unknown06c - unknown068;
    entry->second = unknown070 - unknown078 - unknown068;
}
}   // namespace f4m_141942a30

// @f4 0x141942aa0
namespace f4m_141942aa0 {
// src: PC_PDB_2019 0x141942aa0

class hkXmlLexAnalyzer {
public:
    enum Token {
        TOKEN_EOF = 0,
        TOKEN_OPEN = 1,
        TOKEN_EMPTY = 2,
        TOKEN_CLOSE = 3,
        TOKEN_ERROR = 6,
        TOKEN_IDENT = 8,
        TOKEN_EQ = 9,
        TOKEN_STR = 0xa,
        TOKEN_SLASH = 0xb,
    };

    Token advance();
};

class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_ERROR = 6,
        TOKEN_OPEN = 1,
        TOKEN_EMPTY = 2,
        TOKEN_CLOSE = 3,
    };

    uint8_t m_unk00[0x48];
    hkXmlLexAnalyzer m_lex;

protected:
    void _pushLexeme();
    void _extractAttributes();
    Token _parseBlock();
};

hkXmlStreamParser::Token hkXmlStreamParser::_parseBlock() {
    hkXmlLexAnalyzer::Token tok = m_lex.advance();
    if (tok == hkXmlLexAnalyzer::TOKEN_SLASH) {
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_IDENT) {
            return TOKEN_ERROR;
        }
        _pushLexeme();
        return (m_lex.advance() == hkXmlLexAnalyzer::TOKEN_ERROR)
            ? TOKEN_CLOSE
            : TOKEN_ERROR;
    }
    if (tok != hkXmlLexAnalyzer::TOKEN_IDENT) {
        return TOKEN_ERROR;
    }
    _pushLexeme();
    tok = m_lex.advance();
    while (true) {
        if (tok == hkXmlLexAnalyzer::TOKEN_ERROR) {
            _extractAttributes();
            return TOKEN_OPEN;
        }
        if (tok != hkXmlLexAnalyzer::TOKEN_IDENT) {
            if (tok != hkXmlLexAnalyzer::TOKEN_SLASH) {
                return TOKEN_ERROR;
            }
            hkXmlLexAnalyzer::Token t = m_lex.advance();
            _extractAttributes();
            return (t == hkXmlLexAnalyzer::TOKEN_ERROR)
                ? TOKEN_EMPTY
                : TOKEN_ERROR;
        }
        _pushLexeme();
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_EQ || m_lex.advance() != hkXmlLexAnalyzer::TOKEN_STR) {
            return TOKEN_ERROR;
        }
        _pushLexeme();
        tok = m_lex.advance();
    }
}
}   // namespace f4m_141942aa0

// @f4 0x141942bc0
namespace f4m_141942bc0 {
class hkStreamReader;

// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:
		__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
		__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
		__forceinline hkSubString() : m_start(0), m_end(0) {}

		const char* m_start;
		const char* m_end;
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const;

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
__forceinline hkSubString hkParserBuffer::getLexeme(int startIndex, int endIndex) const
{
	const char* base = m_buffer.begin() + m_bufferStart;
	return hkSubString(base + startIndex, base + endIndex);
}


// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,

			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,

			TOKEN_ERROR,

			TOKEN_COUNT_OF,
		};

		Token advance();

	protected:
		hkParserBuffer m_buffer;
		int m_state;
};

// Havok 2014.1 hkXmlStreamParser.h
class hkXmlStreamParser : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,

			TOKEN_ERROR,
			TOKEN_EOF,
		};

	protected:
		struct SubString
		{
			int m_start;
			int m_end;
		};

		void _pushLexeme();
		Token _parseQBlock();
		void _extractAttributes();

		hkStringMap<int> m_attribMap;
		hkArray<const char*> m_keys;
		hkArray<char> m_keyStorage;
		hkXmlLexAnalyzer m_lex;
		hkArray<SubString> m_lexemes;
		Token m_token;
};

// src: PC_PDB_2019 0x141942bc0
hkXmlStreamParser::Token hkXmlStreamParser::_parseQBlock()
{
	if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_IDENTIFIER)
	{
		return TOKEN_ERROR;
	}
	_pushLexeme();

	while (true)
	{
		switch (m_lex.advance())
		{
			case hkXmlLexAnalyzer::TOKEN_END_QBLOCK:
			{
				_extractAttributes();
				return TOKEN_QBLOCK;
			}
			case hkXmlLexAnalyzer::TOKEN_IDENTIFIER:
			{
				break;
			}
			default:
			{
				return TOKEN_ERROR;
			}
		}
		_pushLexeme();
		if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_EQUALS)
		{
			return TOKEN_ERROR;
		}
		if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_QUOTED_STRING)
		{
			return TOKEN_ERROR;
		}
		_pushLexeme();
	}
}
}   // namespace f4m_141942bc0

// @f4 0x141942c60
namespace f4m_141942c60 {
struct hkStringMapOperations {};

template <typename OPS, typename ALLOC>
class hkCachedHashMap {
public:
    char pad[0x18];
    void clear();
    void insert(hkUlong key, hkUlong val);
};

struct Token_942c60 {
    int m_start;
    int m_end;
};

struct Obj_141942c60 {
    char pad[0x10];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    hkArray<const char*> m_ptrs;
    hkArray<char> m_buf;
    char pad2[0x68 - 0x48];
    int m_srcOffset;
    char pad3[0x78 - 0x6c];
    const char* m_srcBuf;
    char pad4[0xa0 - 0x80];
    hkArray<Token_942c60> m_tokens;

    void FUN_141942c60();
};

void Obj_141942c60::FUN_141942c60() {
    m_map.clear();
    m_ptrs.clear();
    int totalLen = 0;
    for (int i = 1; i < m_tokens.getSize(); i += 2) {
        totalLen += (m_tokens[i].m_end - m_tokens[i].m_start) + 1;
    }
    m_buf.setSize(totalLen);
    char* dst = m_buf.begin();
    for (int i = 1; i < m_tokens.getSize(); i += 2) {
        int start = m_tokens[i].m_start;
        int len = m_tokens[i].m_end - start;
        hkString::strNcpy(dst, m_srcBuf + m_srcOffset + start, len);
        dst[len] = '\0';
        m_ptrs.pushBack(dst);
        m_map.insert((hkUlong)dst, (hkUlong)(i + 1));
        dst += len + 1;
    }
}
}   // namespace f4m_141942c60

// @f4 0x141942dc0
namespace f4m_141942dc0 {
// src: PC_PDB_2019 0x141942dc0
// Havok XML stream parser: fetches the next token from the lexer, mapping the
// lexer's token onto the parser's token. Comments are skipped. Attribute,
// key and lexeme storage belong to the token that is about to be read, so
// they are emptied first.

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename KEY_OPS, typename ALLOC>
class hkCachedHashMap
{
public:
    void clear();

private:
    void* m_map;
    int m_numElems;
    int m_capacity;
    void* m_reserve;
};

template <typename T, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <typename T, typename ALLOC>
class hkArray
{
public:
    void clear() { m_size = 0; }

private:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkParserBuffer
{
public:
    void bufferCommit();

private:
    void* m_vtable;
    int m_state[14];
};

class hkXmlLexAnalyzer
{
public:
    enum Token
    {
        TOKEN_OPEN_BLOCK,
        TOKEN_OPEN_QBLOCK,
        TOKEN_DATA,
        TOKEN_WHITESPACE,
        TOKEN_COMMENT,
        TOKEN_EOF,
        TOKEN_ERROR,
        TOKEN_CLOSE_QBLOCK,
        TOKEN_NAME,
        TOKEN_ASSIGN,
        TOKEN_QUOTED_STRING,
        TOKEN_SLASH
    };

    Token advance();

    void* m_vtable;
    void* m_streamReader;
    hkParserBuffer m_buffer;
    unsigned int m_flags;
    int m_lineNumber;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    int m_referenceCount;
};

struct SubString
{
    const char* m_start;
    const char* m_end;
};

class hkXmlStreamParser : public hkReferencedObject
{
public:
    enum Token
    {
        TOKEN_NULL,
        TOKEN_OPEN_BLOCK,
        TOKEN_OPEN_BLOCK_SELF_CLOSING,
        TOKEN_CLOSE_BLOCK,
        TOKEN_DATA,
        TOKEN_WHITESPACE,
        TOKEN_ERROR,
        TOKEN_EOF
    };

protected:
    Token _advance();
    Token _parseBlock();
    Token _parseQBlock();

private:
    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;
    hkArray<const char*, hkContainerHeapAllocator> m_keys;
    hkArray<char, hkContainerHeapAllocator> m_keyStorage;
    hkXmlLexAnalyzer m_lex;
    hkArray<SubString, hkContainerHeapAllocator> m_lexemes;
    Token m_token;
};

hkXmlStreamParser::Token hkXmlStreamParser::_advance()
{
    m_keys.clear();
    m_attribMap.clear();
    m_lex.m_buffer.bufferCommit();
    m_lexemes.clear();

    hkXmlLexAnalyzer::Token lexToken = m_lex.advance();
    for (;;)
    {
        switch (lexToken)
        {
        case hkXmlLexAnalyzer::TOKEN_OPEN_BLOCK:
            return _parseBlock();
        case hkXmlLexAnalyzer::TOKEN_OPEN_QBLOCK:
            return _parseQBlock();
        case hkXmlLexAnalyzer::TOKEN_DATA:
            return TOKEN_DATA;
        case hkXmlLexAnalyzer::TOKEN_WHITESPACE:
            return TOKEN_WHITESPACE;
        case hkXmlLexAnalyzer::TOKEN_EOF:
            return TOKEN_EOF;
        case hkXmlLexAnalyzer::TOKEN_COMMENT:
            break;
        default:
            return TOKEN_ERROR;
        }
        lexToken = m_lex.advance();
    }
}
}   // namespace f4m_141942dc0

// @f4 0x141942ed0
namespace f4m_141942ed0 {
extern uint8_t DAT_142c4c170[];
extern uint8_t DAT_142c50118[];
extern uint64_t FUN_14174d030(uint64_t, uint64_t);
extern void FUN_141941890(uint64_t, uint64_t);
extern uint64_t FUN_141941fd0(uint64_t, uint64_t);
extern void FUN_141942020(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141942ed0(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t value2;
  int64_t value3;
  int value4;
  uint8_t buffer8 [8];
  uint64_t frame28[2];

  value1 = FUN_141941fd0((uint64_t)(argument1), (uint64_t)(frame28));
  FUN_141941890((uint64_t)(argument2), (uint64_t)(value1));
  value4 = 0;
  if (0 < *(int *)(argument1 + 0x30)) {
    value3 = 0;
    do {
      value1 = *(uint64_t *)(value3 + *(int64_t *)(argument1 + 0x28));
      value2 = FUN_14174d030((uint64_t)(argument2), (uint64_t)(DAT_142c50118));
      value2 = FUN_14174d030((uint64_t)(value2), (uint64_t)(value1));
      FUN_14174d030((uint64_t)(value2), (uint64_t)(DAT_142c4c170));
      frame28[0] = 0;
      frame28[1] = 0;
      FUN_141942020((uint64_t)(argument1), (uint64_t)(buffer8), (uint64_t)(value1), (uint64_t)(frame28));
      FUN_141941890((uint64_t)(argument2), (uint64_t)(frame28));
      value4 = value4 + 1;
      value3 = value3 + 8;
    } while (value4 < *(int *)(argument1 + 0x30));
  }
  return;
}
}   // namespace f4m_141942ed0
