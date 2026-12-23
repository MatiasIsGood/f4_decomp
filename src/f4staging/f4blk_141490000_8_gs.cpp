// src/f4staging/f4blk_141490000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>
#include <cstring>

// @f4 0x141498b10
namespace f4m_141498b10 {
namespace Json {
class Value;
typedef unsigned int ArrayIndex;
class PathArgument {
public:
  friend class Path;

  PathArgument();
  PathArgument(ArrayIndex index);
  PathArgument(const char *key);
  PathArgument(const std::string &key);

private:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  std::string key_;
  ArrayIndex index_;
  Kind kind_;
};
class Path {
public:
  Path(const std::string &path, const PathArgument &a1 = PathArgument(),
       const PathArgument &a2 = PathArgument(),
       const PathArgument &a3 = PathArgument(),
       const PathArgument &a4 = PathArgument(),
       const PathArgument &a5 = PathArgument());

  const Value &resolve(const Value &root) const;
  Value resolve(const Value &root, const Value &defaultValue) const;

  Value &make(Value &root) const;

private:
  typedef std::vector<const PathArgument *> InArgs;
  typedef std::vector<PathArgument> Args;

  void makePath(const std::string &path, const InArgs &in);
  void addPathInArg(const std::string &path, const InArgs &in,
                    InArgs::const_iterator &itInArg, PathArgument::Kind kind);
  void invalidPath(const std::string &path, int location);

  Args args_;
};
PathArgument::PathArgument() : key_(), index_(), kind_(kindNone) {}

PathArgument::PathArgument(ArrayIndex index)
    : key_(), index_(index), kind_(kindIndex) {}

PathArgument::PathArgument(const char *key)
    : key_(key), index_(), kind_(kindKey) {}

PathArgument::PathArgument(const std::string &key)
    : key_(key.c_str()), index_(), kind_(kindKey) {}

void Path::addPathInArg(const std::string & /*path*/, const InArgs &in,
                        InArgs::const_iterator &itInArg,
                        PathArgument::Kind kind) {
  if (itInArg == in.end()) {
    // Error: missing argument %d
  } else if ((*itInArg)->kind_ != kind) {
    // Error: bad argument type
  } else {
    args_.push_back(**itInArg);
  }
}

void Path::invalidPath(const std::string & /*path*/, int /*location*/) {
  // Error: invalid path.
}

// src: PC_PDB_2019 0x141498b10
void Path::makePath(const std::string &path, const InArgs &in) {
  const char *current = path.c_str();
  const char *end = current + path.length();
  InArgs::const_iterator itInArg = in.begin();
  while (current != end) {
    if (*current == '[') {
      ++current;
      if (*current == '%')
        addPathInArg(path, in, itInArg, PathArgument::kindIndex);
      else {
        ArrayIndex index = 0;
        for (; current != end && *current >= '0' && *current <= '9'; ++current)
          index = index * 10 + ArrayIndex(*current - '0');
        args_.push_back(index);
      }
      if (current == end || *current++ != ']')
        invalidPath(path, int(current - path.c_str()));
    } else if (*current == '%') {
      addPathInArg(path, in, itInArg, PathArgument::kindKey);
      ++current;
    } else if (*current == '.') {
      ++current;
    } else {
      const char *beginName = current;
      while (current != end && !strchr("[.", *current))
        ++current;
      args_.push_back(std::string(beginName, current));
    }
  }
}

} // namespace Json
}   // namespace f4m_141498b10
