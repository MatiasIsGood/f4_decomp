// src/f4staging/f4blk_141490000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x141499340
namespace f4m_141499340 {
// src: PC_PDB_2019 0x141499340
// src: jsoncpp 1.6.2 json_writer.cpp, StreamWriterBuilder::newStreamWriter (BuiltStyledStreamWriter ctor inlined)

void* AllocateDefaultAlignedBytes(size_t size);
void FreeDefaultAlignedAllocation(void* p);

inline void* operator new(size_t size) {
  return AllocateDefaultAlignedBytes(size);
}
inline void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

namespace Json {
class Value;
}
extern const Json::Value* DAT_145adfa90;

namespace Json {

class Value {
public:
  bool asBool() const;
  std::string asString() const;
  const Value* find(const char* begin, const char* end) const;
  const Value& operator[](const char* key) const {
    const Value* found = find(key, key + strlen(key));
    if (!found)
      return *DAT_145adfa90;
    return *found;
  }

private:
  char storage_[40];
};

__declspec(noreturn) void throwRuntimeError(const std::string& msg);

class StreamWriter {
public:
  StreamWriter() : sout_(0) {}
  virtual ~StreamWriter() {}
  virtual int write(const Value& root, std::ostream* sout) = 0;

protected:
  std::ostream* sout_;
};

class StreamWriterFactory {
public:
  virtual ~StreamWriterFactory() {}
  virtual StreamWriter* newStreamWriter() const = 0;
};

struct CommentStyle {
  enum Enum { None, Most, All };
};

struct BuiltStyledStreamWriter : public StreamWriter {
  BuiltStyledStreamWriter(const std::string& indentation, CommentStyle::Enum cs, const std::string& colonSymbol,
                          const std::string& nullSymbol, const std::string& endingLineFeedSymbol);
  virtual int write(const Value& root, std::ostream* sout);

private:
  typedef std::vector<std::string> ChildValues;

  ChildValues childValues_;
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

inline BuiltStyledStreamWriter::BuiltStyledStreamWriter(const std::string& indentation, CommentStyle::Enum cs,
                                                        const std::string& colonSymbol,
                                                        const std::string& nullSymbol,
                                                        const std::string& endingLineFeedSymbol)
    : rightMargin_(74),
      indentation_(indentation),
      cs_(cs),
      colonSymbol_(colonSymbol),
      nullSymbol_(nullSymbol),
      endingLineFeedSymbol_(endingLineFeedSymbol),
      addChildValues_(false),
      indented_(false) {}

class StreamWriterBuilder : public StreamWriterFactory {
public:
  virtual StreamWriter* newStreamWriter() const;

private:
  Value settings_;
};

StreamWriter* StreamWriterBuilder::newStreamWriter() const {
  std::string indentation = settings_["indentation"].asString();
  std::string cs_str = settings_["commentStyle"].asString();
  bool eyc = settings_["enableYAMLCompatibility"].asBool();
  bool dnp = settings_["dropNullPlaceholders"].asBool();
  CommentStyle::Enum cs = CommentStyle::All;
  if (cs_str == "All") {
    cs = CommentStyle::All;
  } else if (cs_str == "None") {
    cs = CommentStyle::None;
  } else {
    throwRuntimeError("commentStyle must be 'All' or 'None'");
  }
  std::string colonSymbol = " : ";
  if (eyc) {
    colonSymbol = ": ";
  } else if (indentation.empty()) {
    colonSymbol = ":";
  }
  std::string nullSymbol = "null";
  if (dnp) {
    nullSymbol = "";
  }
  std::string endingLineFeedSymbol = "";
  return new BuiltStyledStreamWriter(indentation, cs, colonSymbol, nullSymbol, endingLineFeedSymbol);
}

} // namespace Json
}   // namespace f4m_141499340
