// src/f4staging/f4blk_140b70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b745b0
namespace f4m_140b745b0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  struct iterator {
    T *value;
    iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const iterator &other) const {
      return value != other.value;
    }
    iterator &operator++() {
      ++value;
      return *this;
    }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

namespace Scaleform {
namespace GFx {

class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool FUN_1420a8060(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);
bool FUN_1420d05e0(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);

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
  Value(double value) : pObjectInterface(0), Type(VT_Number) {
    mValue.NValue = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }

  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
  }
  bool GetMember(const char *name, Value *value) const {
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetMember(const char *name, const Value &value) {
    return FUN_1420d05e0(pObjectInterface, mValue.pData, name, value,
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
class BSReadWriteLock;
extern BSReadWriteLock DAT_145a67c00;
extern void FUN_141b109b0(BSReadWriteLock *);
extern void FUN_141b10c00(BSReadWriteLock *);
extern void *DAT_145a679f0;
extern void FUN_142576a50(void *, unsigned __int64);
extern bool FUN_142576b30(void *, unsigned __int64);
extern bool FUN_1420b1d20(void *, void *, Value *, const char *, const Value *,
                          size_t, bool);
extern unsigned FUN_1420a1e60(void *, void *);
extern bool FUN_1420a5b50(void *, void *, unsigned, Value *);
extern Value DAT_145a67ac0, DAT_145a67a40, DAT_145a67a80;
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type, category;
  const char *userData;
};
extern BSTArray<AsyncModRequest *> DAT_145a67bd0;
extern void FUN_140b6af60(Value &);
namespace ModManager {
// src: PC_PDB_2019 0x140b745b0
void DoDeleteAllMods() {
  FUN_141b109b0(&DAT_145a67c00);
  for (auto it = DAT_145a67bd0.begin(); it != DAT_145a67bd0.end();) {
    AsyncModRequest *req = *it;
    if (req->type == 11) {
      FUN_142576a50(DAT_145a679f0, req->requestId);
      Value dataObj;
      DAT_145a67ac0.GetMember(req->userData, &dataObj);
      if ((dataObj.Type & Value::VTC_TypeMask) != Value::VT_Undefined) {
        dataObj.SetMember("downloadProgress", Value(-1.0));
        FUN_1420b1d20(DAT_145a67a40.pObjectInterface,
                      DAT_145a67a40.mValue.pData, 0, "onDataObjectChange",
                      &dataObj, 1, DAT_145a67a40.IsDisplayObject());
      }
      it = DAT_145a67bd0.erase(it.value);
      FUN_142576b30(DAT_145a679f0, req->requestId);
    } else
      ++it;
  }
  FUN_141b10c00(&DAT_145a67c00);
  Value currLibraryEntry;
  unsigned size = (DAT_145a67a80.Type & Value::VTC_TypeMask) == 9
                      ? FUN_1420a1e60(DAT_145a67a80.pObjectInterface,
                                      DAT_145a67a80.mValue.pData)
                      : 0;
  for (unsigned i = 0; i < size;) {
    FUN_1420a5b50(DAT_145a67a80.pObjectInterface, DAT_145a67a80.mValue.pData, i,
                  &currLibraryEntry);
    FUN_140b6af60(currLibraryEntry);
    unsigned next = FUN_1420a1e60(DAT_145a67a80.pObjectInterface,
                                  DAT_145a67a80.mValue.pData);
    if (next == size)
      ++i;
    size = next;
  }
}
} // namespace ModManager
}   // namespace f4m_140b745b0
