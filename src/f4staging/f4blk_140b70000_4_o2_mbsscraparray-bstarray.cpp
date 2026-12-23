// src/f4staging/f4blk_140b70000_4_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <string.h>

// @f4 0x140b74330
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b74330 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool FUN_1420a8060(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject) throw();
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data) throw();
class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Null = 1,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_Number = 5,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int IValue;
    uint32_t UValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  bool GetBool() const { return mValue.BValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  unsigned GetType() const { return Type & VTC_TypeMask; }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;
class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char *, unsigned, unsigned) throw();
  virtual ~BSSystemFileStorage() throw();
  bool IsGood() const throw();
  char storageState[24];
  char TheFile[16];
  bool ReadSupported, WriteSupported, FileIsGood;
};
struct IteratorBase {
  ~IteratorBase() throw() {}
};
template <class T> struct ArrayIterator : IteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  T *operator->() const { return current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &p) const { return current != p.current; }
};

extern void FUN_141b41e60(BSFixedString *);
extern const char *FUN_141b41fe0(const BSFixedString *);
class PluginFiles : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~PluginFiles() {
    if (data) {
      BSFixedString *p = static_cast<BSFixedString *>(data);
      if (size) {
        size_t n = size;
        do {
          FUN_141b41e60(p++);
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
  typedef ArrayIterator<BSFixedString> Iterator;
  BSFixedString *begin() const {
    BSFixedString *p = static_cast<BSFixedString *>(data);
    if (!size)
      p = 0;
    return p;
  }
  BSFixedString *end() const {
    if (!size)
      return 0;
    return static_cast<BSFixedString *>(data) + size;
  }
};
extern void FUN_140b64670(const BSSystemFileStorage &, PluginFiles &);
struct ManifestName;
extern bool FUN_14003b0a0(ManifestName *, const char *, size_t);
extern Value DAT_145a67ac0;
extern Value DAT_145a67ae0;
struct ManifestSearch {
  char *modName;
  bool &found;
  const Value &plugin;
  ManifestName &manifestName;
};
// src: PC_PDB_2019 0x140b74330
unsigned FUN_140b74330(ManifestSearch *search, const char *apFilePath) throw() {
  const char *name = strrchr(apFilePath, '/') + 1;
  const char *suffix = strrchr(apFilePath, '-');
  const char *extension = strrchr(apFilePath, '.');
  if (extension && !_stricmp(extension, ".manifest")) {
    Value modDataObj;
    size_t length = suffix - name;
    strncpy_s(search->modName, length + 1, name, length);
    if (!DAT_145a67ac0.GetMember(search->modName, &modDataObj) &&
        !DAT_145a67ae0.GetMember(search->modName, &modDataObj)) {
      BSSystemFileStorage manifestFile(apFilePath, 0, 0);
      if (manifestFile.IsGood()) {
        PluginFiles pluginFiles;
        FUN_140b64670(manifestFile, pluginFiles);
        for (PluginFiles::Iterator it(pluginFiles.begin());
             !search->found && it != PluginFiles::Iterator(pluginFiles.end());
             ++it) {
          if (!_stricmp(FUN_141b41fe0(it.operator->()),
                        search->plugin.GetString())) {
            search->found = true;
            FUN_14003b0a0(&search->manifestName, apFilePath, 0);
          }
        }
      }
    }
  }
  return !search->found;
}
}   // namespace f4m_140b74330
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
