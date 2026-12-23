// src/f4staging/f4blk_1422a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422a5bb0
namespace f4m_1422a5bb0 {
extern const char *DAT_14386f200[], *DAT_14386f258[], *DAT_14386f280[];
namespace Scaleform {
namespace GFx {
class ASStringManager;
struct ASStringNode {
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
  void release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASString {
public:
  ASStringNode *pNode;
  explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  ~ASString() { pNode->release(); }
  ASString &operator=(const ASString &other) {
    ASStringNode *next = other.pNode;
    ++next->RefCount;
    pNode->release();
    pNode = next;
    return *this;
  }
};
class ASStringManager {
public:
  ASStringNode *CreateStringNode(const char *, unsigned __int64);
  ASStringNode *CreateStringNode(const wchar_t *, __int64);
};
namespace AS3 {
struct StringManager {
  void *Builtins[65];
  ASStringManager *pStringManager;
};
class VM {
public:
  enum ErrorID { UnknownCharset = 1508 };
  class Error {
    int ID;
    ASString Message;

  public:
    Error(ErrorID id, VM &vm);
  };
  void *base[2];
  StringManager &StringManagerRef;
  void ThrowUninitializedError(const Error &);
};
struct Traits {
  char objectState[128];
  VM *pVM;
};
namespace Instances {
namespace fl_utils {
class ByteArray {
  char objectState[40];
  Traits *pTraits;
  void *pSlots, *pDynamicAttrs;
  unsigned EncodingAndEndian;
  unsigned long Position, Length;
  struct {
    unsigned char *data;
    size_t size;
    size_t capacity;
  } Data;
  ASStringManager *strings() {
    return pTraits->pVM->StringManagerRef.pStringManager;
  }

protected:
  void ThrowEOFError();

private:
  static bool hasCharset(const ASString &charSet, const char *const *aliases) {
    for (unsigned i = 0; aliases[i]; ++i)
      if (strcmp(charSet.pNode->pData, aliases[i]) == 0)
        return true;
    return false;
  }

public:
  void readMultiByte(ASString &, unsigned long, const ASString &);
};

// src: PC_PDB_2019 0x1422a5bb0
void ByteArray::readMultiByte(ASString &result, unsigned long length,
                              const ASString &charSet) {
  if (hasCharset(charSet, DAT_14386f200)) {
    unsigned long count = length < Length ? length : Length;
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const char *>(Data.data + Position), count));
    Position += count;
    return;
  }
  if (hasCharset(charSet, DAT_14386f258)) {
    if (Position + length > Data.size) {
      ThrowEOFError();
      return;
    }
    if (length > 2) {
      const unsigned char *bytes = Data.data + Position;
      if (bytes[0] == 0xef && bytes[1] == 0xbb && bytes[2] == 0xbf) {
        Position += 3;
        length -= 3;
      }
    }
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const char *>(Data.data + Position), length));
    Position += length;
    return;
  }
  if (hasCharset(charSet, DAT_14386f280)) {
    unsigned long count = length < Length ? length : Length;
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const wchar_t *>(Data.data + Position), count));
    Position += count;
    return;
  }
  {
    VM &vm = *pTraits->pVM;
    vm.ThrowUninitializedError(VM::Error(VM::UnknownCharset, vm));
  }
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5bb0
