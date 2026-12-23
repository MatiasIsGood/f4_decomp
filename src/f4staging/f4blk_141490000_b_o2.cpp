// src/f4staging/f4blk_141490000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14149bb70
namespace f4m_14149bb70 {
// src: PC_PDB_2019 0x14149bb70
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readComment)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter };
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  bool readComment();
private:
  Char getNextChar() {
    if (current_ == end_) return 0;
    return *current_++;
  }
  bool readCStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == '*' && *current_ == '/')
        break;
    }
    return getNextChar() == '/';
  }
  bool readCppStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == 10)
        break;
      if (c == 13) {
        if (current_ != end_ && *current_ == 10)
          getNextChar();
        break;
      }
    }
    return true;
  }
  void addComment(Location begin, Location end, CommentPlacement placement);
  char unused_[0x70];
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  char unused2_[0x38];
  bool collectComments_;
};

static bool containsNewLine(OurReader::Location begin, OurReader::Location end) {
  for (; begin < end; ++begin)
    if (*begin == 10 || *begin == 13)
      return true;
  return false;
}

bool OurReader::readComment() {
  Location commentBegin = current_ - 1;
  Char c = getNextChar();
  bool successful = false;
  if (c == '*')
    successful = readCStyleComment();
  else if (c == '/')
    successful = readCppStyleComment();
  if (!successful)
    return false;

  if (collectComments_) {
    CommentPlacement placement = commentBefore;
    if (lastValueEnd_ && !containsNewLine(lastValueEnd_, commentBegin)) {
      if (c != '*' || !containsNewLine(commentBegin, current_))
        placement = commentAfterOnSameLine;
    }

    addComment(commentBegin, current_, placement);
  }
  return true;
}
}
}   // namespace f4m_14149bb70

// @f4 0x14149bcb0
namespace f4m_14149bcb0 {
// src: PC_PDB_2019 0x14149bcb0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readComment)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter };
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  bool readComment();
private:
  Char getNextChar() {
    if (current_ == end_) return 0;
    return *current_++;
  }
  bool readCStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == '*' && *current_ == '/')
        break;
    }
    return getNextChar() == '/';
  }
  bool readCppStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == 10)
        break;
      if (c == 13) {
        if (current_ != end_ && *current_ == 10)
          getNextChar();
        break;
      }
    }
    return true;
  }
  void addComment(Location begin, Location end, CommentPlacement placement);
  char unused_[0x70];
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  char unused2_[0x2c];
  bool collectComments_;
};

static bool containsNewLine(Reader::Location begin, Reader::Location end) {
  for (; begin < end; ++begin)
    if (*begin == 10 || *begin == 13)
      return true;
  return false;
}

bool Reader::readComment() {
  Location commentBegin = current_ - 1;
  Char c = getNextChar();
  bool successful = false;
  if (c == '*')
    successful = readCStyleComment();
  else if (c == '/')
    successful = readCppStyleComment();
  if (!successful)
    return false;

  if (collectComments_) {
    CommentPlacement placement = commentBefore;
    if (lastValueEnd_ && !containsNewLine(lastValueEnd_, commentBegin)) {
      if (c != '*' || !containsNewLine(commentBegin, current_))
        placement = commentAfterOnSameLine;
    }

    addComment(commentBegin, current_, placement);
  }
  return true;
}
}
}   // namespace f4m_14149bcb0

// @f4 0x14149be90
namespace f4m_14149be90 {
// src: PC_PDB_2019 0x14149be90
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readNumber)

namespace Json {
class OurReader {
public:
  void readNumber();
private:
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
};

void OurReader::readNumber() {
  const char *p = current_;
  char c = '0';
  while (c >= '0' && c <= '9')
    c = (current_ = p) < end_ ? *p++ : 0;
  if (c == '.') {
    c = (current_ = p) < end_ ? *p++ : 0;
    while (c >= '0' && c <= '9')
      c = (current_ = p) < end_ ? *p++ : 0;
  }
  if (c == 'e' || c == 'E') {
    c = (current_ = p) < end_ ? *p++ : 0;
    if (c == '+' || c == '-')
      c = (current_ = p) < end_ ? *p++ : 0;
    while (c >= '0' && c <= '9')
      c = (current_ = p) < end_ ? *p++ : 0;
  }
}
}
}   // namespace f4m_14149be90

// @f4 0x14149bf60
namespace f4m_14149bf60 {
// Json::Reader::readNumber  // src: PDB 1.10.155
struct JsonReaderNumber
{
	char pad0[0x78];
	const char* end_;
	const char* current_;
};

void FUN_14149bf60(JsonReaderNumber* self)
{
	const char* current = self->current_;
	const char* end;
	char i;

	for (i = '0'; i >= '0'; i = *current++)
	{
		if (i > '9')
			break;
		self->current_ = current;
		if (current >= self->end_)
			return;
	}

	if (i == '.')
	{
		self->current_ = current;
		end = self->end_;
		if (current >= end)
			return;
		for (i = *current++; i >= '0'; i = *current++)
		{
			if (i > '9')
				break;
			self->current_ = current;
			if (current >= end)
				return;
		}
	}

	if (((unsigned char)(i - 'E') & 0xdf) == 0)
	{
		end = self->end_;
		self->current_ = current;
		if (current >= end)
			return;
		i = *current++;
		if ((i == '+') || (i == '-'))
		{
			self->current_ = current;
			if (current >= end)
				return;
			i = *current++;
		}
		if (i < '0')
			return;
		for (; i >= '0'; i = *current++)
		{
			if (i > '9')
				return;
			self->current_ = current;
			if (current >= end)
				return;
		}
	}
}
}   // namespace f4m_14149bf60
