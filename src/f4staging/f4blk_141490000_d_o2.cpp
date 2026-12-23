// src/f4staging/f4blk_141490000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14149d0f0
namespace f4m_14149d0f0 {
// src: PC_PDB_2019 0x14149d0f0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readString)

namespace Json {
class OurReader {
public:
  typedef char Char;
  bool readString();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

OurReader::Char OurReader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool OurReader::readString() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == '"')
      break;
  }
  return c == '"';
}
}
}   // namespace f4m_14149d0f0

// @f4 0x14149d140
namespace f4m_14149d140 {
// src: PC_PDB_2019 0x14149d140
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readString)

namespace Json {
class Reader {
public:
  typedef char Char;
  bool readString();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

Reader::Char Reader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool Reader::readString() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == '"')
      break;
  }
  return c == '"';
}
}
}   // namespace f4m_14149d140

// @f4 0x14149d190
namespace f4m_14149d190 {
// src: PC_PDB_2019 0x14149d190
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readStringSingleQuote)

namespace Json {
class OurReader {
public:
  typedef char Char;
  bool readStringSingleQuote();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

OurReader::Char OurReader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool OurReader::readStringSingleQuote() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == 0x27)
      break;
  }
  return c == 0x27;
}
}
}   // namespace f4m_14149d190

// @f4 0x14149d1e0
namespace f4m_14149d1e0 {
// Json::OurReader::readToken  // src: PDB 1.10.155

struct OurFeatures  // src: PDB 1.10.155
{
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;
    bool allowSingleQuotes_;
    bool failIfExtra_;
    bool rejectDupKeys_;
    int stackLimit_;
};

struct Token  // src: PDB 1.10.155
{
    enum TokenType  // src: PDB 1.10.155
    {
        tokenEndOfStream = 0,
        tokenObjectBegin,
        tokenObjectEnd,
        tokenArrayBegin,
        tokenArrayEnd,
        tokenString,
        tokenNumber,
        tokenTrue,
        tokenFalse,
        tokenNull,
        tokenArraySeparator,
        tokenMemberSeparator,
        tokenComment,
        tokenError
    };

    TokenType type_;
    const char* start_;
    const char* end_;
};

struct OurReader  // src: PDB 1.10.155
{
    char nodesPad[0x78];
    const char* end_;
    const char* current_;
    const char* lastValueEnd_;
    void* lastValue_;
    char commentsBeforePad[0x24];
    OurFeatures features_;
    bool collectComments_;

    void skipSpaces();
    char getNextChar();

    // The keyword literals sit one byte after a NUL marker in the image, so the
    // comparison reads the characters that follow pattern[0].
    bool match(const char* pattern, int patternLength)
    {
        if (end_ - current_ < patternLength)
            return false;
        int index = patternLength;
        while (index--)
            if (current_[index] != pattern[index + 1])
                return false;
        current_ += patternLength;
        return true;
    }
};

extern "C" const char DAT_142c4c193[];  // NUL marker, then "rue"
extern "C" const char DAT_142c4c197[];  // NUL marker, then "alse"
extern "C" const char DAT_142db888f[];  // NUL marker, then "ull"

bool FUN_14149bb70(OurReader*);   // readComment
void FUN_14149be90(OurReader*);   // readNumber
bool FUN_14149d0f0(OurReader*);   // readString
bool FUN_14149d190(OurReader*);   // readStringSingleQuote

void OurReader::skipSpaces()
{
    while (current_ != end_)
    {
        char c = *current_;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            ++current_;
        else
            break;
    }
}

char OurReader::getNextChar()
{
    if (current_ == end_)
        return 0;
    return *current_++;
}

char FUN_14149d1e0(OurReader* reader, Token* token)
{
    reader->skipSpaces();
    token->start_ = reader->current_;
    char c = reader->getNextChar();
    bool ok = true;

    switch (c)
    {
    case '{':
        token->type_ = Token::tokenObjectBegin;
        break;
    case '}':
        token->type_ = Token::tokenObjectEnd;
        break;
    case '[':
        token->type_ = Token::tokenArrayBegin;
        break;
    case ']':
        token->type_ = Token::tokenArrayEnd;
        break;
    case '"':
        token->type_ = Token::tokenString;
        ok = FUN_14149d0f0(reader);
        break;
    case '\'':
        if (reader->features_.allowSingleQuotes_)
        {
            token->type_ = Token::tokenString;
            ok = FUN_14149d190(reader);
            break;
        }
        // fall through
    case '/':
        token->type_ = Token::tokenComment;
        ok = FUN_14149bb70(reader);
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
        token->type_ = Token::tokenNumber;
        FUN_14149be90(reader);
        break;
    case 't':
        token->type_ = Token::tokenTrue;
        ok = reader->match(DAT_142c4c193, 3);
        break;
    case 'f':
        token->type_ = Token::tokenFalse;
        ok = reader->match(DAT_142c4c197, 4);
        break;
    case 'n':
        token->type_ = Token::tokenNull;
        ok = reader->match(DAT_142db888f, 3);
        break;
    case ',':
        token->type_ = Token::tokenArraySeparator;
        break;
    case ':':
        token->type_ = Token::tokenMemberSeparator;
        break;
    case 0:
        token->type_ = Token::tokenEndOfStream;
        break;
    default:
        ok = false;
        break;
    }

    if (!ok)
        token->type_ = Token::tokenError;
    token->end_ = reader->current_;
    return 1;
}
}   // namespace f4m_14149d1e0

// @f4 0x14149d4e0
namespace f4m_14149d4e0 {
// src: PC_PDB_2019 0x14149d4e0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readToken)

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
  bool readToken(Token& token);
private:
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
};

bool Reader::readToken(Token& token) {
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
}
}   // namespace f4m_14149d4e0
