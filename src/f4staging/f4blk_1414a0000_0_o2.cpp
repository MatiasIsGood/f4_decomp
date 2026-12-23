// src/f4staging/f4blk_1414a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <assert.h>
#include <string>
#include <sstream>
#include <stdlib.h>
#include <vector>
#include <ostream>

// @f4 0x1414a02a0
namespace f4m_1414a02a0 {
// src: PC_PDB_2019 0x1414a02a0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::skipCommentTokens, readToken inlined)

extern const char DAT_142c4c193[];
extern const char DAT_142c4c197[];
extern const char DAT_142db888f[];

namespace Json {
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType {
    tokenEndOfStream = 0, tokenObjectBegin, tokenObjectEnd, tokenArrayBegin, tokenArrayEnd, tokenString,
    tokenNumber, tokenTrue, tokenFalse, tokenNull, tokenArraySeparator, tokenMemberSeparator, tokenComment, tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  void skipCommentTokens(Token& token);
private:
  bool readToken(Token& token);
  bool readComment();
  void readNumber();
  bool readString();
  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }
  bool match(Location pattern, int patternLength) {
    if (end_ - current_ < patternLength)
      return false;
    int index = patternLength;
    while (index--)
      if (current_[index] != pattern[index + 1])
        return false;
    current_ += patternLength;
    return true;
  }
  Char getNextChar() {
    if (current_ == end_)
      return 0;
    return *current_++;
  }
  char unused_[0x78];
  Location end_;
  Location current_;
  char unused2_[0x30];
  bool allowComments_;
};

inline bool Reader::readToken(Token& token) {
  skipSpaces();
  token.start_ = current_;
  Char c = getNextChar();
  bool ok = true;
  switch (c) {
  case '{':
    token.type_ = tokenObjectBegin;
    break;
  case '}':
    token.type_ = tokenObjectEnd;
    break;
  case '[':
    token.type_ = tokenArrayBegin;
    break;
  case ']':
    token.type_ = tokenArrayEnd;
    break;
  case '"':
    token.type_ = tokenString;
    ok = readString();
    break;
  case '/':
    token.type_ = tokenComment;
    ok = readComment();
    break;
  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
  case '-':
    token.type_ = tokenNumber;
    readNumber();
    break;
  case 't':
    token.type_ = tokenTrue;
    ok = match(DAT_142c4c193, 3);
    break;
  case 'f':
    token.type_ = tokenFalse;
    ok = match(DAT_142c4c197, 4);
    break;
  case 'n':
    token.type_ = tokenNull;
    ok = match(DAT_142db888f, 3);
    break;
  case ',':
    token.type_ = tokenArraySeparator;
    break;
  case ':':
    token.type_ = tokenMemberSeparator;
    break;
  case 0:
    token.type_ = tokenEndOfStream;
    break;
  default:
    ok = false;
    break;
  }
  if (!ok)
    token.type_ = tokenError;
  token.end_ = current_;
  return true;
}

void Reader::skipCommentTokens(Token& token) {
  if (allowComments_) {
    do {
      readToken(token);
    } while (token.type_ == tokenComment);
  } else {
    readToken(token);
  }
}
}
}   // namespace f4m_1414a02a0

// @f4 0x1414a0660
namespace f4m_1414a0660 {
void FUN_1414a0690(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1414a0660(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1414a0690(auiArg0 + 8, auiArg1, auiArg2, auiArg3, 0);
	return auiArg1;
}
}   // namespace f4m_1414a0660

// @f4 0x1414a0a40
namespace f4m_1414a0a40 {
#undef NDEBUG

// jsoncpp strnpbrk (src: jsoncpp amalgamation, src/lib_json/jsoncpp.cpp)
const char* FUN_1414a0a40(const char* s, const char* accept, size_t n)
{
#line 4147 "src\\lib_json\\jsoncpp.cpp"
	assert((s || !n) && accept);
	const char* const end = s + n;
	for (const char* cur = s; cur < end; ++cur) {
		const int c = *cur;
		for (const char* a = accept; *a; ++a) {
			if (*a == c)
				return cur;
		}
	}
	return 0;
}
}   // namespace f4m_1414a0a40

// @f4 0x1414a0be0
namespace f4m_1414a0be0 {
// src: PC_PDB_2019 0x1414a0be0

namespace Json
{
	void throwLogicError(const std::string& asMessage)
	{
		std::ostringstream oss;
		oss << asMessage;
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 2578);
		abort();
	}
}
}   // namespace f4m_1414a0be0

// @f4 0x1414a0ca0
namespace f4m_1414a0ca0 {
// src: PC_PDB_2019 0x1414a0ca0

namespace Json
{
	void throwRuntimeError(const std::string& asMessage)
	{
		std::ostringstream oss;
		oss << asMessage;
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 2570);
		abort();
	}
}
}   // namespace f4m_1414a0ca0

// @f4 0x1414a0e60
namespace f4m_1414a0e60 {
// src: PC_PDB_2019 0x1414a0e60
// std::stack<Json::Value *, std::deque<Json::Value *, std::allocator<Json::Value *> > >::top

namespace {
struct Deque;
struct Iterator {
    uint64_t map;
    uint64_t reserved;
    uint64_t index;
};
struct Block {
    uint64_t reserved;
    uint64_t blocks;
    uint64_t count;
};
}

extern "C" {
Iterator* FUN_141494e10(Deque* self, Iterator* result);
Iterator* FUN_14148c0a0(Iterator* self, Iterator* result, long long offset);
}

uint64_t* FUN_1414a0e60(Deque* self)
{
    Iterator after;
    Iterator end;
    Iterator* const last = FUN_141494e10(self, &end);
    Iterator* const position = FUN_14148c0a0(last, &after, 1);

    uint64_t* block = reinterpret_cast<uint64_t*>(position->map);
    if (block != nullptr) {
        block = reinterpret_cast<uint64_t*>(*block);
    }
    Block* const control = reinterpret_cast<Block*>(block);
    const uint64_t countValue = control->count;
    const uint64_t index = position->index;
    const uint64_t slotIndex = (index >> 1) & (countValue - 1);
    uint64_t** const slots = reinterpret_cast<uint64_t**>(control->blocks);
    uint64_t* const slot = slots[slotIndex];
    return slot + (index & 1);
}
}   // namespace f4m_1414a0e60

// @f4 0x1414a0f20
namespace f4m_1414a0f20 {
extern const char DAT_142db8898[];
extern const char DAT_142db9600[];
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* msg, const wchar_t* file, unsigned line);

struct String140262570
{
    String140262570& Append(uint64_t count, char ch);   // FUN_140262570

    union
    {
        char buf[16];
        char* ptr;
    } bx;                       // 0x00
    uint64_t size;              // 0x10
    uint64_t capacity;          // 0x18

    char* Data() { return capacity < 16 ? bx.buf : bx.ptr; }

    void Resize(uint64_t newSize, char ch)
    {
        if (newSize <= size)
        {
            size = newSize;
            Data()[newSize] = 0;
        }
        else
            Append(newSize - size, ch);
    }
};

struct Owner_1414a0f20
{
    char pad00[0x28];
    String140262570 text;       // 0x28
    char pad48[0x18];
    uint64_t trim;              // 0x60
};

void FUN_1414a0f20(Owner_1414a0f20* self)
{
    if (!(self->text.size >= self->trim))
        _wassert((const wchar_t*)DAT_142db9600, (const wchar_t*)DAT_142db8898, 0x1360);
    self->text.Resize(self->text.size - self->trim, 0);
}
}   // namespace f4m_1414a0f20

// @f4 0x1414a0f90
namespace f4m_1414a0f90 {
// src: PC_PDB_2019 0x1414a0f90
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::unindent)

extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db9600[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
class StyledStreamWriter {
public:
  void unindent();
private:
  std::vector<std::string> childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_;
};

void StyledStreamWriter::unindent() {
  if (!(indentString_.size() >= indentation_.size())) DAT_142c17b18(DAT_142db9600, DAT_142db8898, 4680);
  indentString_.resize(indentString_.size() - indentation_.size());
}
}
}   // namespace f4m_1414a0f90
