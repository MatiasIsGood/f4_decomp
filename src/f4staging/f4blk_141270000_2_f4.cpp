// src/f4staging/f4blk_141270000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412725e0
namespace f4m_1412725e0 {
void FUN_141b10830(unsigned &hash, unsigned __int64 data, unsigned seed);

struct BSFixedStringCS {
  const char *data;
  BSFixedStringCS *FUN_141b42770(const BSFixedStringCS &source);
  BSFixedStringCS *FUN_141b427c0(BSFixedStringCS &source);
  void FUN_141b427e0();
  const char *FUN_141b42900() const;
  ~BSFixedStringCS() { FUN_141b427e0(); }
};
struct BSFixedStringKey {
  const char *data;
};
extern BSFixedStringKey DAT_145a69358, DAT_145a69338, DAT_145a69348,
    DAT_145a69480, DAT_145a69460, DAT_145a693a8, DAT_145a693c0, DAT_145a693c8,
    DAT_145a69388;
extern BSFixedStringCS DAT_145a680e8, DAT_145a68100, DAT_145a68208,
    DAT_145a68228, DAT_145a68230;

namespace Scaleform {
namespace GFx {
class Movie;
class Value;
class ObjectInterface {
public:
  virtual ~ObjectInterface();
  Movie *pMovieRoot;
};
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);
bool FUN_1420d05e0(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);
bool FUN_1420cfb60(ObjectInterface *self, void *data, unsigned index,
                   const Value &value);
void FUN_1420ff480(Movie *movie, Value *value, const char *className,
                   const Value *args, unsigned argCount);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_UInt = 4,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    unsigned UValue;
    const char *pString;
    void *pData;
  };
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(unsigned value) : pObjectInterface(0), Type(VT_UInt) {
    mValue.UValue = value;
  }
  Value(const char *value) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<unsigned>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool SetMember(const char *name, const Value &value) {
    return FUN_1420d05e0(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetElement(unsigned index, const Value &value) {
    return FUN_1420cfb60(pObjectInterface, mValue.pData, index, value);
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

struct PipboyValue {
  void *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedStringKey key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedStringKey &key) const {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedStringKey &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedStringKey &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct ObjectWithValue28;
struct PipboyArray : PipboyValue {
  PipboyObject **items;
};
struct Owner_140b926e0;
struct Owner_140b85640;
void *ScatterTableFindValue_140b926e0(Owner_140b926e0 *owner,
                                      const unsigned __int64 &key);
void *ScatterTableFindValue_140b85640(Owner_140b85640 *owner,
                                      const unsigned __int64 &key);
unsigned ReadValue28(const ObjectWithValue28 *object);
void FUN_140b92cf0(const PipboyObject *source, const BSFixedStringKey &key,
                   const BSFixedStringCS &scaleformKey, Value &target);
void FUN_140b8f180(const PipboyObject *source, const BSFixedStringKey &typeKey,
                   const BSFixedStringKey &key,
                   const BSFixedStringCS &scaleformKey, Value &target);

struct FavoritesMenu {
  char pad[0x40];
  Scaleform::GFx::Movie *movie;
};
struct lambda_eaef85d283fa556c9c45e047921135dd {
  FavoritesMenu *menu;
  Value *array;
  int operator()(PipboyObject *pEntry) const;
};

// src: PC_PDB_2019 0x1412725e0
int lambda_eaef85d283fa556c9c45e047921135dd::operator()(
    PipboyObject *pEntry) const {
  PipboyUInt *indexValue = pEntry->Get<PipboyUInt>(DAT_145a69358);
  if (!indexValue)
    return 1;
  int index = indexValue->value;
  if (index >= 0) {
  Value favFlashEntry;
  FUN_1420ff480(menu->movie, &favFlashEntry, 0, 0, 0);
  {
    BSFixedStringCS copy;
    copy.FUN_141b42770(pEntry->Get<PipboyString>(DAT_145a69338)->value);
    BSFixedStringCS moved;
    Value nameValue(moved.FUN_141b427c0(copy)->FUN_141b42900());
    favFlashEntry.SetMember(DAT_145a680e8.FUN_141b42900(), nameValue);
  }
  favFlashEntry.SetMember(DAT_145a68100.FUN_141b42900(),
                          Value(pEntry->Get<PipboyUInt>(DAT_145a69348)->value));
  favFlashEntry.SetMember(DAT_145a68208.FUN_141b42900(),
                          Value(pEntry->Get<PipboyUInt>(DAT_145a69480)->value));
  if (static_cast<PipboyUInt *>(ScatterTableFindValue_140b926e0(
          (Owner_140b926e0 *)pEntry, (const unsigned __int64 &)DAT_145a693c8))
          ->value &
      2) {
    PipboyArray *inventory = (PipboyArray *)ScatterTableFindValue_140b85640(
        (Owner_140b85640 *)pEntry, (const unsigned __int64 &)DAT_145a69388);
    bool found = false;
    for (unsigned i = 0; !found && i < ReadValue28((ObjectWithValue28 *)inventory);
         ++i) {
      PipboyObject *item = inventory->items[i];
      PipboyUInt *kind = (PipboyUInt *)ScatterTableFindValue_140b926e0(
          (Owner_140b926e0 *)item, (const unsigned __int64 &)DAT_145a693c0);
      if (kind && kind->value == Value::VT_DisplayObject) {
        FUN_140b92cf0(item, DAT_145a69338, DAT_145a68228, favFlashEntry);
        FUN_140b8f180(item, DAT_145a69460, DAT_145a693a8, DAT_145a68230,
                      favFlashEntry);
        found = true;
      }
    }
  }
  array->SetElement(index, favFlashEntry);
  }
  return 1;
}
}   // namespace f4m_1412725e0
