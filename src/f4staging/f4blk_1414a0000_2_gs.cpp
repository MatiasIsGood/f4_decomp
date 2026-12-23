// src/f4staging/f4blk_1414a0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <ostream>
#include <vector>

// @f4 0x1414a2470
namespace f4m_1414a2470 {
extern const char DAT_142db8898[];
extern const char DAT_142db94d8[];
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* msg, const wchar_t* file, unsigned line);

namespace Json {

static inline void fixNumericLocale(char* begin, char* end)
{
    while (begin < end)
    {
        if (*begin == ',')
            *begin = '.';
        ++begin;
    }
}

// src: PC_PDB_2019 0x1414a2470
std::string valueToString(double value)
{
    char buffer[32];
    int len = sprintf_s(buffer, sizeof(buffer), "%.17g", value);
    if (len < 0)
        _wassert((const wchar_t*)DAT_142db94d8, (const wchar_t*)DAT_142db8898, 0xfec);
    fixNumericLocale(buffer, buffer + len);
    return buffer;
}

}
}   // namespace f4m_1414a2470

// @f4 0x1414a2560
namespace f4m_1414a2560 {
extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db94a8[];
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
// src: PC_PDB_2019 0x1414a2560
std::string valueToString(__int64 value)
{
    char buffer[24];
    bool negative = value < 0;
    unsigned __int64 mag = (unsigned __int64)value;
    if (negative)
        mag = (unsigned __int64)-value;
    char* current = buffer + sizeof(buffer);
    *current = '\0';
    do {
        unsigned __int64 q = mag / 10;
        *--current = (char)('0' + (int)(mag - q * 10));
        mag = q;
    } while (mag);
    if (negative)
        *--current = '-';
    if (current < buffer)
        _wassert(DAT_142db94a8, DAT_142db8898, 0xfb4);
    return std::string(current);
}
} // namespace Json
}   // namespace f4m_1414a2560

// @f4 0x1414a2a80
namespace f4m_1414a2a80 {
extern const wchar_t DAT_142db9560[];
extern const wchar_t DAT_142db8898[];

namespace Json
{
class Value
{
public:
    unsigned size() const;
    const Value& operator[](unsigned index) const;
};

// src: PC_PDB_2019 0x1414a2a80
struct CommentStyle
{
    enum Enum
    {
        None = 0,
        Most,
        All
    };
};

// src: PC_PDB_2019 0x1414a2a80
class StreamWriter
{
public:
    virtual ~StreamWriter();
    virtual int write(const Value& root, std::ostream* sout) = 0;

protected:
    std::ostream* sout_;
};

// src: PC_PDB_2019 0x1414a2a80
struct BuiltStyledStreamWriter : StreamWriter
{
private:
    void writeArrayValue(const Value& value);
    bool isMultineArray(const Value& value);
    void unindent();
    void writeValue(const Value& value);
    void writeCommentBeforeValue(const Value& value);
    void writeCommentAfterValueOnSameLine(const Value& value);

    void pushValue(const std::string& value)
    {
        if (addChildValues_)
            childValues_.push_back(value);
        else
            *sout_ << value;
    }

    void writeIndent()
    {
        if (!indentation_.empty())
            *sout_ << '\n' << indentString_;
    }

    void writeWithIndent(const std::string& value)
    {
        if (!indented_)
            writeIndent();
        *sout_ << value;
        indented_ = false;
    }

    void indent()
    {
        indentString_ += indentation_;
    }

    std::vector<std::string> childValues_;
    std::string indentString_;
    int rightMargin_;
    std::string indentation_;
    CommentStyle::Enum cs_;
    std::string colonSymbol_;
    std::string nullSymbol_;
    std::string endingLineFeedSymbol_;
    bool addChildValues_ : 1;
    bool indented_ : 1;
};

// src: PC_PDB_2019 0x1414a2a80
void BuiltStyledStreamWriter::writeArrayValue(const Value& value)
{
    unsigned size = value.size();
    if (size == 0)
    {
        pushValue("[]");
    }
    else
    {
        bool isMultiLine = (cs_ == CommentStyle::All) || isMultineArray(value);
        if (isMultiLine)
        {
            writeWithIndent("[");
            indent();

            bool hasChildValue = !childValues_.empty();
            unsigned index = 0;
            for (;;)
            {
                const Value& childValue = value[index];
                writeCommentBeforeValue(childValue);
                if (hasChildValue)
                {
                    writeWithIndent(childValues_[index]);
                }
                else
                {
                    if (!indented_)
                        writeIndent();
                    indented_ = true;
                    writeValue(childValue);
                    indented_ = false;
                }

                if (++index == size)
                {
                    writeCommentAfterValueOnSameLine(childValue);
                    break;
                }
                *sout_ << ",";
                writeCommentAfterValueOnSameLine(childValue);
            }

            unindent();
            writeWithIndent("]");
        }
        else
        {
            if (childValues_.size() != size)
                _wassert(DAT_142db9560, DAT_142db8898, 4890);
            *sout_ << "[";
            if (!indentation_.empty())
                *sout_ << " ";
            for (unsigned index = 0; index < size; ++index)
            {
                if (index > 0)
                    *sout_ << ", ";
                *sout_ << childValues_[index];
            }
            if (!indentation_.empty())
                *sout_ << " ";
            *sout_ << "]";
        }
    }
}
}
}   // namespace f4m_1414a2a80

// @f4 0x1414a2e10
namespace f4m_1414a2e10 {
// src: PC_PDB_2019 0x1414a2e10
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::writeArrayValue)

extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db9560[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
class Value {
public:
  unsigned int size() const;
  const Value& operator[](unsigned int index) const;
};

class StyledStreamWriter {
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value) {
    if (addChildValues_)
      childValues_.push_back(value);
    else
      *document_ << value;
  }
  void writeIndent() {
    *document_ << '\n' << indentString_;
  }
  void writeWithIndent(const std::string& value) {
    if (!indented_)
      writeIndent();
    *document_ << value;
    indented_ = false;
  }
  void indent() { indentString_ += indentation_; }
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);

  typedef std::vector<std::string> ChildValues;

  ChildValues childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void StyledStreamWriter::writeArrayValue(const Value& value) {
  unsigned size = value.size();
  if (size == 0)
    pushValue("[]");
  else {
    bool isArrayMultiLine = isMultineArray(value);
    if (isArrayMultiLine) {
      writeWithIndent("[");
      indent();
      bool hasChildValue = !childValues_.empty();
      unsigned index = 0;
      for (;;) {
        const Value& childValue = value[index];
        writeCommentBeforeValue(childValue);
        if (hasChildValue)
          writeWithIndent(childValues_[index]);
        else {
          if (!indented_) writeIndent();
          indented_ = true;
          writeValue(childValue);
          indented_ = false;
        }
        if (++index == size) {
          writeCommentAfterValueOnSameLine(childValue);
          break;
        }
        *document_ << ",";
        writeCommentAfterValueOnSameLine(childValue);
      }
      unindent();
      writeWithIndent("]");
    } else {
      if (!(childValues_.size() == size)) DAT_142c17b18(DAT_142db9560, DAT_142db8898, 4616);
      *document_ << "[ ";
      for (unsigned index = 0; index < size; ++index) {
        if (index > 0)
          *document_ << ", ";
        *document_ << childValues_[index];
      }
      *document_ << " ]";
    }
  }
}
}
}   // namespace f4m_1414a2e10
