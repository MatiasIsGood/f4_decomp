// src/f4staging/f4blk_141490000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <deque>
#include <stack>
#include <vector>
#include <map>
#include <sstream>
#include <stdlib.h>

// @f4 0x1414964a0
namespace f4m_1414964a0 {
// src: PC_PDB_2019 0x1414964a0

namespace Json {
class Value;
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
};
class OurReader {
public:
  typedef Reader::Location Location;
  std::string getFormattedErrorMessages() const;
private:
  // OurReader's deque begin/end: identical layout to Reader's; named by address (not in the symbol map)
  class Errors : public std::deque<Reader::ErrorInfo> {
  public:
    __declspec(noalias) const_iterator FUN_141491480() const;
    __declspec(noalias) const_iterator FUN_141494e50() const;
  };
  std::string getLocationLineAndColumn(Location location) const;
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
};

std::string OurReader::getFormattedErrorMessages() const {
  std::string formattedMessage;
  for (Errors::const_iterator itError = errors_.FUN_141491480();
       itError != errors_.FUN_141494e50();
       ++itError) {
    const Reader::ErrorInfo& error = *itError;
    formattedMessage +=
        "* " + getLocationLineAndColumn(error.token_.start_) + "\n";
    formattedMessage += "  " + error.message_ + "\n";
    if (error.extra_)
      formattedMessage +=
          "See " + getLocationLineAndColumn(error.extra_) + " for detail.\n";
  }
  return formattedMessage;
}
}
}   // namespace f4m_1414964a0

// @f4 0x141496740
namespace f4m_141496740 {
// src: PC_PDB_2019 0x141496740
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::getFormattedErrorMessages)

namespace Json {
class Value;
class Reader;
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  std::string getFormattedErrorMessages() const;
private:
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  std::string getLocationLineAndColumn(Location location) const;
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  int features_;
  bool collectComments_;
};

std::string Reader::getFormattedErrorMessages() const {
  std::string formattedMessage;
  for (Errors::const_iterator itError = errors_.begin();
       itError != errors_.end();
       ++itError) {
    const ErrorInfo& error = *itError;
    formattedMessage +=
        "* " + getLocationLineAndColumn(error.token_.start_) + "\n";
    formattedMessage += "  " + error.message_ + "\n";
    if (error.extra_)
      formattedMessage +=
          "See " + getLocationLineAndColumn(error.extra_) + " for detail.\n";
  }
  return formattedMessage;
}
}
}   // namespace f4m_141496740

// @f4 0x141496c40
namespace f4m_141496c40 {
// src: PC_PDB_2019 0x141496c40
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::getMemberNames)

extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db8db0[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
    bool operator<(const CZString& other) const;
    char const* data() const { return cstr_; }
    unsigned length() const { return storage_.length_; }
  private:
    struct StringStorage {
      DuplicationPolicy policy_ : 2;
      unsigned length_ : 30;
    };
    const char* cstr_;
    union {
      unsigned int index_;
      StringStorage storage_;
    };
  };
  typedef std::vector<std::string> Members;
  typedef std::map<CZString, Value> ObjectValues;
  Members getMemberNames() const;
private:
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

Value::Members Value::getMemberNames() const {
  if (!(type_ == nullValue || type_ == objectValue)) {
    std::ostringstream oss;
    oss << "in Json::Value::getMemberNames(), value must be objectValue";
    DAT_142c17b18(DAT_142db8db0, DAT_142db8898, 3560);
    abort();
  }
  if (type_ == nullValue)
    return Value::Members();
  Members members;
  members.reserve(value_.map_->size());
  ObjectValues::const_iterator it = value_.map_->begin();
  ObjectValues::const_iterator itEnd = value_.map_->end();
  for (; it != itEnd; ++it) {
    members.push_back(std::string((*it).first.data(),
                                  (*it).first.length()));
  }
  return members;
}
}
}   // namespace f4m_141496c40

// @f4 0x141496f50
namespace f4m_141496f50 {
// src: PC_PDB_2019 0x141496f50

void FUN_140003110(void* apMemory);
void FUN_14148ef00(void* apVec);
void FUN_14149ab10(void* apVec, const void* apVal);

struct SimpleString;
SimpleString* FUN_140262680(SimpleString* apDst, const SimpleString* apSrc, size_t auiOff, size_t auiCount);

struct SimpleString
{
    union _Bxty
    {
        char _Buf[16];
        char* _Ptr;
        char _Alias[16];
    } _Bx;
    size_t _Mysize;
    size_t _Myres;

    SimpleString()
    {
        _Myres = 15;
        _Mysize = 0;
        _Bx._Buf[0] = '\0';
    }

    ~SimpleString()
    {
        if (_Myres >= 16)
        {
            FUN_140003110(_Bx._Ptr);
        }
    }

    SimpleString& operator=(const SimpleString& arOther)
    {
        if (this != &arOther)
        {
            FUN_140262680(this, &arOther, 0, static_cast<size_t>(-1));
        }
        return *this;
    }
};

namespace std
{
    template<class T>
    class allocator
    {
    };

    template<class T, class Alloc = allocator<T> >
    class vector
    {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        vector()
        {
            _Myfirst = nullptr;
            _Mylast = nullptr;
            _Myend = nullptr;
        }

        ~vector()
        {
            FUN_14148ef00(this);
        }

        void push_back(const T& arVal)
        {
            FUN_14149ab10(this, &arVal);
        }
    };
}

namespace Json
{
    class OurReader
    {
    public:
        struct StructuredError
        {
            ptrdiff_t offset_start;
            ptrdiff_t offset_limit;
            SimpleString message;
        };

        struct Token
        {
            int type_;
            const char* start_;
            const char* end_;
        };

        struct ErrorInfo
        {
            Token token_;
            SimpleString message_;
            const char* extra_;
        };

        struct Deque;

        struct ContainerProxy
        {
            const Deque* _Mycont;
        };

        struct DequeIterator
        {
            const ContainerProxy* _Myproxy;
            void* _Mynextiter;
            size_t _Myoff;
        };

        struct Deque
        {
            ContainerProxy* _Myproxy;
            ErrorInfo** _Map;
            size_t _Mapsize;
            size_t _Myoff;
            size_t _Mysize;

            DequeIterator FUN_141491480() const;
            DequeIterator FUN_141494e50() const;
        };

        uint8_t nodes_[0x28];
        Deque errors_;
        SimpleString document_;
        const char* begin_;

        std::vector<StructuredError> getStructuredErrors() const;
    };

    std::vector<OurReader::StructuredError> OurReader::getStructuredErrors() const
    {
        std::vector<StructuredError> allErrors;
        DequeIterator itError = errors_.FUN_141491480();
        size_t endOff = errors_.FUN_141494e50()._Myoff;
        size_t off = itError._Myoff;
        bool notEnd = (off != endOff);
        if (notEnd)
        {
            const ContainerProxy* proxy = itError._Myproxy;
            do
            {
                {
                    const Deque* cont;
                    if (!proxy)
                    {
                        cont = nullptr;
                    }
                    else
                    {
                        cont = proxy->_Mycont;
                    }
                    const ErrorInfo& error = *cont->_Map[(cont->_Mapsize - 1) & off];
                    StructuredError structured;
                    (&structured.offset_start)[0] = error.token_.start_ - begin_;
                    structured.offset_limit = error.token_.end_ - begin_;
                    structured.message = error.message_;
                    allErrors.push_back(structured);
                }
                ++off;
            } while (off != errors_.FUN_141494e50()._Myoff);
        }
        return allErrors;
    }
}
}   // namespace f4m_141496f50
