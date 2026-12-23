// src/f4staging/f4blk_141a10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <locale.h>
#include <stdlib.h>

// @f4 0x141a1f340
namespace f4m_141a1f340 {
extern char DAT_142df7d08[];

struct ErrorInfo_141a1f340
{
    int status;            
    uint32_t unk04;        
    uint64_t unk08;        
};

struct Reporter_141a1f340
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(const char* message, ErrorInfo_141a1f340* info);
};

struct ParserState_141a1f340
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    uint64_t unk40;                    
    uint64_t unk48;                    
    uint64_t unk50;                    
    uint64_t unk58;                    
    uint64_t unk60;                    
    uint64_t unk68;                    
    uint64_t unk70;                    
    uint64_t unk78;                    
    uint64_t unk80;                    
    Reporter_141a1f340* unk88;         
};

bool FUN_141a1e7c0(uint64_t* state);
int FUN_141a1e650(uint64_t* state, bool flag);

bool FUN_141a1f340(ParserState_141a1f340* parser)
{
    bool flag = FUN_141a1e7c0(&parser->unk28);
    int status = FUN_141a1e650(&parser->unk08, flag);
    if (status == 0)
    {
        ErrorInfo_141a1f340 info;
        info.status = status;
        parser->unk88->unk10(DAT_142df7d08, &info);
    }
    return flag;
}
}   // namespace f4m_141a1f340

// @f4 0x141a1f3a0
namespace f4m_141a1f3a0 {
struct ParserState_141a1f340;

struct Stream_141a1f3a0 {
    uint64_t unk00;                      
};

struct Parser_141a1f3a0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    Stream_141a1f3a0 stream;             
};

static inline Stream_141a1f3a0* streamOf_141a1f3a0(Parser_141a1f3a0* parser)
{
    return &parser->stream;
}

int FUN_141a1e840(Stream_141a1f3a0* stream);
uint8_t FUN_141a1e830(Stream_141a1f3a0* stream);
bool FUN_141a1f340(ParserState_141a1f340*);

int FUN_141a1f3a0(Parser_141a1f3a0* parser, uint8_t expected)
{
    int count = 0;

    if (FUN_141a1e840(streamOf_141a1f3a0(parser))) {
        do {
            if (FUN_141a1e830(streamOf_141a1f3a0(parser)) != 0x3d)
                break;
            ++count;
            FUN_141a1f340(reinterpret_cast<ParserState_141a1f340*>(parser));
        } while (FUN_141a1e840(streamOf_141a1f3a0(parser)));
    }

    uint8_t current = FUN_141a1e840(streamOf_141a1f3a0(parser))
        ? FUN_141a1e830(streamOf_141a1f3a0(parser)) : 0;

    if (current == expected)
        return count;
    return -1 - count;
}
}   // namespace f4m_141a1f3a0

// @f4 0x141a1f4e0
namespace f4m_141a1f4e0 {
extern void FUN_141a1e800(uint64_t);
extern uint64_t FUN_141a1e830(uint64_t);
extern uint64_t FUN_141a1e840(uint64_t);

int * FUN_141a1f4e0(int64_t argument1,int *argument2,char argument3,char argument4,int argument5)
{
  char value1;
  int value2;

  argument1 = argument1 + 0x28;
  value2 = (int)FUN_141a1e840((uint64_t)(argument1));
  if (value2 != 0) {
    value1 = (char)FUN_141a1e830((uint64_t)(argument1));
    if (value1 == argument4) {
      FUN_141a1e800((uint64_t)(argument1));
      goto finish;
    }
  }
  argument5 = (int)argument3;
finish:
  *argument2 = argument5;
  return argument2;
}
}   // namespace f4m_141a1f4e0

// @f4 0x141a1f550
namespace f4m_141a1f550 {
// src: PC_PDB_2019 0x141a1f550 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// hkbInternal::hks::CompilerLexer::readLongString: reads a [[...]] / [==[...]==] long string or comment body.

namespace hkbInternal
{
    struct lua_State;

namespace hks
{
    class InternString;

    // src: Havok Script (CompilerToken)
    class CompilerToken
    {
    public:
        CompilerToken(int id) : m_id(id) {}

        int m_id;   // 00
        union
        {
            float m_number;
            InternString* m_string;
            unsigned __int64 m_literalInt;
        };          // 08
    };

    // src: Havok Script (CompilerStateInterface, reduced)
    class CompilerStateInterface
    {
    public:
        virtual void unk00();
        virtual void unk08();
        virtual void signalError(const char* message, const CompilerToken& token);   // 10
    };

    // src: PC_PDB_2019 (HksCharacterBuffer, reduced)
    class HksCharacterBuffer
    {
    public:
        void reset();
        int push(char c);
        size_t FUN_141a1e720();
        void FUN_141a1e730(size_t len);

        lua_State* m_state;     // 00
        char* m_data;           // 08
        size_t m_capacity;      // 10
        size_t m_dataLen;       // 18
    };

    // src: PC_PDB_2019 (CompilerReader, reduced)
    class CompilerReader
    {
    public:
        char getNext();
        void skipNext();
        char peekNext() const;
        int hasMore() const;

        lua_State* m_state;     // 00 (Lua ZIO layout)
        void* m_reader;         // 08
        void* m_userData;       // 10
        const char* m_current;  // 18
        size_t m_remaining;     // 20
        int m_eof;              // 28
    };

    struct CompilerTokens {};

    // src: PC_PDB_2019 (hkbInternal::hks::CompilerLexer, reduced)
    class CompilerLexer : public CompilerTokens
    {
    public:
        enum { TK_EOS = 0x400024 };

    protected:
        static int isNewline(char c);
        char advanceAndSave();
        int skipStringSeparator(char c);
        void skipNewline(char c);
        void readLongString(int sepLevel, int collect);

        lua_State* m_state;                         // 00
        HksCharacterBuffer m_currentBuffer;         // 08
        CompilerReader m_reader;                    // 28
        unsigned int m_lineNumber;                  // 58
        unsigned int m_lastLineNumber;              // 5c
        CompilerToken m_curToken;                   // 60
        CompilerToken m_nextToken;                  // 70
        const char* m_sourceName;                   // 80
        CompilerStateInterface* m_compilerState;    // 88
    };

    void CompilerLexer::readLongString(int sepLevel, int collect)
    {
        // skip a first newline
        if (m_reader.hasMore() && isNewline(m_reader.peekNext()))
            skipNewline(m_reader.getNext());

        while (m_reader.hasMore())
        {
            switch (m_reader.peekNext())
            {
            case '[':
                if (skipStringSeparator(advanceAndSave()) == sepLevel)
                {
                    if (sepLevel == 0)
                        m_compilerState->signalError("nesting of [[...]] is deprecated", CompilerToken('['));
                    advanceAndSave();
                }
                break;
            case ']':
                {
                    size_t len = m_currentBuffer.FUN_141a1e720();
                    if (skipStringSeparator(advanceAndSave()) == sepLevel)
                    {
                        m_reader.skipNext();
                        if (collect)
                            m_currentBuffer.FUN_141a1e730(len);
                        return;
                    }
                }
                break;
            case '\n':
            case '\r':
                {
                    char c = m_reader.peekNext();
                    m_currentBuffer.push('\n');
                    m_reader.skipNext();
                    skipNewline(c);
                    if (!collect)
                        m_currentBuffer.reset();
                }
                break;
            default:
                advanceAndSave();
                break;
            }
        }
        m_compilerState->signalError(collect ? "unfinished long string" : "unfinished long comment", CompilerToken(TK_EOS));
    }
}
}
}   // namespace f4m_141a1f550

// @f4 0x141a1f720
namespace f4m_141a1f720 {
namespace hkbInternal {
struct lua_State;

namespace hks {

// src: reasoned layout from the buffer operations and lexer member sizes
class HksCharacterBuffer {
public:
    int push(char character);

private:
    lua_State* m_state;
    char* m_buffer;
    size_t m_length;
    size_t m_capacity;
};

// src: reasoned layout from the reader callback signature and lexer member sizes
class CompilerReader {
public:
    char getNext();
    char peekNext() const;
    int hasMore() const;

private:
    lua_State* m_state;
    const char* (*m_read)(lua_State*, void*, size_t*);
    void* m_context;
    const char* m_current;
    const char* m_end;
    char m_previous;
};

// src: reasoned names for the lexer diagnostics
class CompilerTokens {
protected:
    enum TokenType {
        TOKEN_UNFINISHED_STRING = 0x400023,
        TOKEN_END_OF_INPUT = 0x400024
    };
};

// src: reasoned layout from the token diagnostics and lexer member sizes
class CompilerToken {
public:
    explicit CompilerToken(int type) : m_type(type) {}

private:
    int m_type;
    union {
        double m_number;
        const char* m_text;
    };
};

// src: reasoned virtual interface from the compiler-state overrides
class CompilerStateInterface {
public:
    virtual ~CompilerStateInterface();
    virtual void signalError(const char* message, const CompilerToken& token) = 0;
    virtual void signalError(const char* message) = 0;
};

// src: PC_PDB_2019 0x141a1f720
class CompilerLexer : public CompilerTokens {
protected:
    void readString(char quote);
    void skipNewline(char newline);

private:
    enum TextModes { TEXT_MODE_DEFAULT };

    lua_State* m_state;
    HksCharacterBuffer m_currentBuffer;
    CompilerReader m_reader;
    unsigned int m_lineNumber;
    unsigned int m_lastLineNumber;
    CompilerToken m_curToken;
    CompilerToken m_nextToken;
    const char* m_sourceName;
    CompilerStateInterface* m_compilerState;
    char m_localeDecPoint;
    TextModes m_textMode;
};

// src: PC_PDB_2019 0x141a1f720
void CompilerLexer::readString(char quote)
{
    while (m_reader.hasMore()) {
        char character = m_reader.getNext();
        if (character == quote)
            return;

        if (character == '\n' || character == '\r') {
            m_compilerState->signalError("unfinished string", CompilerToken(TOKEN_UNFINISHED_STRING));
        } else if (character != '\\') {
            m_currentBuffer.push(character);
        } else if (m_reader.hasMore()) {
            char escaped = m_reader.getNext();
            int decoded;
            switch (escaped) {
            case 'a':
                decoded = '\a';
                break;
            case 'b':
                decoded = '\b';
                break;
            case 'f':
                decoded = '\f';
                break;
            case 'n':
                decoded = '\n';
                break;
            case 'r':
                decoded = '\r';
                break;
            case 't':
                decoded = '\t';
                break;
            case 'v':
                decoded = '\v';
                break;
            case '\n':
            case '\r':
                m_currentBuffer.push('\n');
                skipNewline(escaped);
                continue;
            default:
                if (!isdigit(static_cast<unsigned char>(escaped))) {
                    m_currentBuffer.push(escaped);
                } else {
                    int digits = 0;
                    unsigned int value = 0;
                    do {
                        value = 10 * value + (escaped - '0');
                        if (digits >= 2 || !m_reader.hasMore() ||
                            !isdigit(static_cast<unsigned char>(m_reader.peekNext())))
                            break;
                        escaped = m_reader.getNext();
                        ++digits;
                    } while (digits < 3);

                    if (value > 255)
                        m_compilerState->signalError("escape sequence too large", CompilerToken(TOKEN_UNFINISHED_STRING));
                    else
                        m_currentBuffer.push(static_cast<char>(value));
                }
                continue;
            }
            m_currentBuffer.push(static_cast<char>(decoded));
        }
    }

    m_compilerState->signalError("unfinished string", CompilerToken(TOKEN_END_OF_INPUT));
}

}
}
}   // namespace f4m_141a1f720

// @f4 0x141a1fa50
namespace f4m_141a1fa50 {
namespace hkbInternal {
namespace hks {
class HksCharacterBuffer {
  char storage[32];

public:
  int push(char);
  const char *getBuffer() const;
  void FUN_141a1e700();
  size_t FUN_141a1e720() const;
  void replaceChar(char, char);
};
class CompilerReader {
  char state[96];

public:
  int hasMore() const;
  char peekNext() const;
};
enum TokenType { Number = 0x40001f, Int64Literal, Error = 0x400024 };
class CompilerToken {
public:
  TokenType type;
  union {
    float number;
    unsigned __int64 integer;
  };
  explicit CompilerToken(TokenType kind) : type(kind) {}
  CompilerToken(TokenType kind, float f) : type(kind), number(f) {}
  CompilerToken(TokenType kind, unsigned __int64 i) : type(kind), integer(i) {}
};
class ErrorHandler {
public:
  virtual ~ErrorHandler();
  virtual void report(const char *);
  virtual void error(const char *, const CompilerToken &);
};
int stringToNumber(const char *, size_t, float &);
class CompilerLexer {
  void *state;
  HksCharacterBuffer buffer;
  CompilerReader reader;
  ErrorHandler *handler;
  char decimalPoint;

protected:
  char advanceAndSave();
  int bufferLiteralType();
  void error(const char *message, TokenType kind) {
    // Drop the trailing terminator before reporting the token.
    buffer.FUN_141a1e700();
    handler->error(message, CompilerToken(kind));
  }
  bool nextIs(char a, char b) const {
    if (!reader.hasMore())
      return false;
    char c = reader.peekNext();
    return c == a || c == b;
  }

protected:
  CompilerToken readNumeral(char);
};
CompilerToken CompilerLexer::readNumeral(char first) {
  buffer.push(first);
  while (reader.hasMore() &&
         (isdigit(static_cast<unsigned char>(reader.peekNext())) ||
          reader.peekNext() == '.'))
    advanceAndSave();
  if (nextIs('e', 'E')) {
    advanceAndSave();
    if (nextIs('+', '-'))
      advanceAndSave();
  }
  while (reader.hasMore() &&
         (isalnum(static_cast<unsigned char>(reader.peekNext())) ||
          reader.peekNext() == '_'))
    advanceAndSave();
  buffer.push(0);
  buffer.replaceChar('.', decimalPoint);
  TokenType kind = static_cast<TokenType>(bufferLiteralType());
  if (kind == Number) {
    float value;
    if (!stringToNumber(buffer.getBuffer(), buffer.FUN_141a1e720() - 1,
                        value)) {
      const lconv *locale = localeconv();
      char oldPoint = decimalPoint;
      decimalPoint = locale ? *locale->decimal_point : '.';
      buffer.replaceChar(oldPoint, decimalPoint);
      if (!stringToNumber(buffer.getBuffer(), buffer.FUN_141a1e720() - 1,
                          value)) {
        buffer.replaceChar(decimalPoint, '.');
        error("malformed number", kind);
        return CompilerToken(Error);
      }
    }
    return CompilerToken(kind, value);
  } else {
    char *end;
    const char *digits = buffer.getBuffer() + 2;
    unsigned __int64 value = _strtoui64(digits, &end, 16);
    if (end == digits || digits + (buffer.FUN_141a1e720() - 5) != end)
      error("malformed int literal", kind);
    if (kind == Int64Literal) {
      return CompilerToken(Int64Literal, value);
    }
    if (!(value & 15)) {
      return CompilerToken(kind, value);
    }
    error("60-bit literal must have lowest 4 bits zero", kind);
    return CompilerToken(kind, value);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1fa50

// @f4 0x141a1fd50
namespace f4m_141a1fd50 {
int FUN_141a1fd50(unsigned char apArg1)
{
    if (apArg1 != 0xd)
    {
        if (apArg1 != 0xa)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141a1fd50

// @f4 0x141a1fd70
namespace f4m_141a1fd70 {
extern int (*DAT_142c17fd0)(int);

struct Object2_141a1fd70 {
    uint64_t unk00;                    
};

struct Object_141a1fd70 {
    uint64_t unk00;                    
    Object2_141a1fd70 text;        
};

const char* FUN_141a1e710(const Object2_141a1fd70* text);
uint64_t FUN_141a1e720(const Object2_141a1fd70* text);

int FUN_141a1fd70(const Object_141a1fd70* object)
{
    const Object2_141a1fd70* text = &object->text;
    const char* data = FUN_141a1e710(text);
    uint64_t length = FUN_141a1e720(text);

    if (length >= 6) {
        if (data[0] == '0') {
            if (DAT_142c17fd0(data[1] != 'x') == 0) {
                if (DAT_142c17fd0(data[length - 3]) == 'h') {
                    if (DAT_142c17fd0(data[length - 2]) == 'i')
                        return 0x400020;
                    return DAT_142c17fd0(data[length - 2]) == 'l' ? 0x400021 : 0x40001f;
                }
            }
        }
    }
    return 0x40001f;
}
}   // namespace f4m_141a1fd70

// @f4 0x141a1fe20
namespace f4m_141a1fe20 {
struct Object
{
    uint8_t pad0[0x28];
    uint8_t m28;
};

struct Object2
{
    int m0;
};

extern "C" uint8_t FUN_141a1e7c0(void*);
extern "C" uint8_t FUN_141a1e830(void*);

extern "C" void* FUN_141a1fe20(Object* lexer, Object2* token)
{
    uint8_t c = FUN_141a1e7c0(&lexer->m28);
    if (c != 0xef)
    {
        if (c != 0xfe)
        {
            if (c != 0xff)
            {
                if (c == 0)
                {
                    if (FUN_141a1e7c0(&lexer->m28) == 0)
                    {
                        if (FUN_141a1e7c0(&lexer->m28) == 0xfe)
                        {
                            if (FUN_141a1e7c0(&lexer->m28) == 0xff)
                            {
                                (&token->m0)[0] = 0x40002a;
                                return token;
                            }
                        }
                    }
                }
            }
            else
            {
                if (FUN_141a1e7c0(&lexer->m28) == 0xfe)
                {
                    (&token->m0)[0] = 0x400027;
                    return token;
                }
            }
        }
        else
        {
            if (FUN_141a1e7c0(&lexer->m28) == 0xff)
            {
                if (FUN_141a1e830(&lexer->m28) != 0)
                {
                    (&token->m0)[0] = 0x400028;
                    return token;
                }
                FUN_141a1e7c0(&lexer->m28);
                if (FUN_141a1e830(&lexer->m28) == 0)
                {
                    (&token->m0)[0] = 0x400029;
                    return token;
                }
            }
        }
    }
    else
    {
        if (FUN_141a1e7c0(&lexer->m28) == 0xbb)
        {
            if (FUN_141a1e7c0(&lexer->m28) == 0xbf)
            {
                (&token->m0)[0] = 0x400026;
                return token;
            }
        }
    }
    (&token->m0)[0] = 0x400025;
    return token;
}
}   // namespace f4m_141a1fe20

// @f4 0x141a1ff60
namespace f4m_141a1ff60 {
int64_t FUN_141a1ff60(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  *(uint64_t *)(argument1 + 8) = argument2;
  *(uint64_t *)(argument1 + 0x18) = argument3;
  *(uint64_t *)(argument1 + 0x10) = argument5;
  *(uint64_t *)(argument1 + 0x20) = argument4;
  *(uint32_t *)(argument1 + 0x28) = 0;
  *(uint64_t *)(argument1 + 0x30) = 0;
  return argument1;
}
}   // namespace f4m_141a1ff60

// @f4 0x141a1ff90
namespace f4m_141a1ff90 {
struct Obj_141a1ff90
{
    void FUN_141a1ff90();
};

void Obj_141a1ff90::FUN_141a1ff90()
{
}
}   // namespace f4m_141a1ff90

// @f4 0x141a1ffa0
namespace f4m_141a1ffa0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x141a1ffa0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142df8010[];
uint64_t FUN_141a1ecf0(uint64_t);
void FUN_141a1ec80(uint8_t*);
void FUN_141a1ed90(uint8_t*);
void FUN_141a1ee30(uint8_t*, int32_t);
void FUN_141a20030(uint8_t*, uint8_t*);
void FUN_141a20050(uint8_t*);
void FUN_141a22000(uint8_t*, int32_t);

struct Vol141a1ffa0_0_uint32_t
{
    uint32_t volatile f;
};

void FUN_141a1ffa0(uint8_t* self)
{
    uint64_t t0;
    uint64_t r1;
    FUN_141a1ed90((uint8_t*)*(uint64_t*)(self + 0x18));
    t0 = *(uint64_t*)(self + 0x18);
    r1 = FUN_141a1ecf0(t0);
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)r1) == 0x400026)) {
        FUN_141a1ee30((uint8_t*)*(uint64_t*)(self + 0x18), 1);
        FUN_141a1ec80((uint8_t*)*(uint64_t*)(self + 0x18));
    } else {
        if (((((Vol141a1ffa0_0_uint32_t*)((uint8_t*)(uint8_t*)r1))->f - 0x400025) <= 5)) {
            FUN_141a20030(self, DAT_142df8010);
        }
    }
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x8))(*(uint64_t*)(self + 0x20));
    FUN_141a20050(self);
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x10))(*(uint64_t*)(self + 0x20));
    FUN_141a22000(self, 0x400024);
}
}   // namespace f4m_141a1ffa0
