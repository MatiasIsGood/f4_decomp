// src/f4staging/f4blk_140b90000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Scaleform_GFx_Value.h"
#include <stdio.h>
#include <utility>
#include <string.h>
#include <stdarg.h>

// @f4 0x140b9a210
namespace f4m_140b9a210 {
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;

class BSFixedStringCS {
  BSStringPool::Entry *pData;

public:
  BSFixedStringCS(const BSFixedStringCS &);
  BSFixedStringCS(BSFixedStringCS &&);
  ~BSFixedStringCS();
  const char *QString() const;
};

template<class T, int MaxLen> class DynamicMemoryManagementPol {};

template<class T, int MaxLen, template<class, int> class Policy> class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
extern bool FUN_140044040(BSString *, const char *, size_t);
template<class T, int MaxLen, template<class, int> class Policy>
class BSStringT : public Policy<T, MaxLen> {
public:
  unsigned GetLength() const { return sLen == 65535 ? (unsigned)strlen(pString) : sLen; }
  T *pString;
  unsigned short sLen, sMaxLen;
  explicit BSStringT(const T *str) : pString(0), sLen(0), sMaxLen(0) {
    FUN_140044040(this, str, 0);
  }
  ~BSStringT() {
    if (pString)
      MemoryManager::Instance().Deallocate(pString, false);
  }
};

// The allocation call passes the policy object first and writes through the third argument.
// @f4-second-body 0x140043110
unsigned __int64 FUN_140043110(DynamicMemoryManagementPol<char, -1> *self, unsigned __int64 uiSize, char *&arpArray) {
  const size_t limit = static_cast<size_t>(-1);
  const size_t size = limit < uiSize ? limit : uiSize;
  arpArray = static_cast<char *>(MemoryManager::Instance().Allocate(size, 0, false));
  return arpArray ? size : 0;
}

// The destination string precedes the source and length limit.
// @f4-second-body 0x140044040
bool FUN_140044040(BSString *self, const char *apString, unsigned __int64 auiMaxLen) {
  size_t length = apString ? strlen(apString) : 0;
  if (!auiMaxLen)
    auiMaxLen = length + 1;
  else
    ++auiMaxLen;
  char *old = self->pString;
  if (auiMaxLen > self->sMaxLen) {
    size_t capacity = FUN_140043110(self, auiMaxLen, self->pString);
    self->sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
    if (self->sMaxLen < auiMaxLen)
      auiMaxLen = self->sMaxLen;
  }
  if (auiMaxLen <= length)
    length = auiMaxLen - 1;
  if (self->pString) {
    if (apString) {
      if (self->sMaxLen >= 1) {
        size_t copied = self->sMaxLen < length ? self->sMaxLen : length;
        if (apString + length > self->pString && self->pString + copied > apString)
          memmove_s(self->pString, copied, apString, length);
        else
          memcpy_s(self->pString, copied, apString, length);
        self->pString[length] = 0;
        self->sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
      } else {
        self->sLen = 0;
      }
    } else if (auiMaxLen) {
      *self->pString = 0;
      self->sLen = 0;
    } else {
      self->pString = 0;
      self->sLen = self->sMaxLen = 0;
    }
    if (old != self->pString && old)
      MemoryManager::Instance().Deallocate(old, false);
  }
  return length != 0;
}

// The destination string precedes the format and argument list.
// @f4-second-body 0x14006e520
int FUN_14006e520(BSString *self, const char *apFormat, va_list aList) {
  char buffer[4096];
  if (strlen(apFormat) > sizeof(buffer))
    const_cast<char *>(apFormat)[sizeof(buffer) - 1] = 0;
  int length = vsprintf_s(buffer, sizeof(buffer), apFormat, aList);
  FUN_140044040(self, buffer, 0);
  return length;
}

// The string object precedes the variable argument list.
// @f4-second-body 0x14006e490
int FUN_14006e490(BSString *self, const char *apFormat, ...) {
  va_list args;
  va_start(args, apFormat);
  int length = FUN_14006e520(self, apFormat, args);
  va_end(args);
  return length;
}

// Appending takes the destination first and returns it by reference.
// @f4-second-body 0x14006e150
BSString &FUN_14006e150(BSString *self, const char *apString) {
    if (apString) {
        size_t added = strlen(apString);
        size_t newLength = self->GetLength() + added;
        if (newLength >= self->sMaxLen) {
            FUN_140044040(self, self->pString, newLength);
            size_t available = size_t(self->sMaxLen) - 1;
            newLength = newLength < available ? newLength : available;
            added = newLength - self->GetLength();
        }
        if (self->pString) {
            unsigned start = self->GetLength();
            size_t room = self->sMaxLen - size_t(start);
            size_t size = room < added ? room : added;
            if (apString + added > self->pString + start && self->pString + size > apString)
                memmove_s(self->pString + start, size, apString, added);
            else
                memcpy_s(self->pString + start, size, apString, added);
            self->pString[newLength] = 0;
            self->sLen = (unsigned short)(newLength <= 65535 ? newLength : 65535);
        } else
            FUN_140044040(self, apString, 0);
    }
    return *self;
}


extern const char DAT_142c4bb83[];
extern const char *DAT_14372fe30, *DAT_14372fe48;

static inline const char *text(const BSString &s) { return s.pString ? s.pString : DAT_142c4bb83; }

static __forceinline void clearText(BSString &s) {
  char *old = s.pString;
  size_t required = 1;
  if (required > s.sMaxLen) {
    size_t capacity = FUN_140043110(&s, required, s.pString);
    const size_t actual = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
    s.sMaxLen = static_cast<unsigned short>(actual);
    required = actual < size_t(1) ? actual : size_t(1);
  }
  if (s.pString) {
    if (required) {
      s.pString[0] = 0;
      s.sLen = 0;
    } else {
      s.pString = 0;
      s.sLen = s.sMaxLen = 0;
    }
    if (old != s.pString && old)
      MemoryManager::Instance().Deallocate(old, false);
  }
}

struct PipboyValue {
  void *methods;
  char valueState[16];
};
template <class T> struct Primitive : PipboyValue {
  T value;
  T GetValue() const { return value; }
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key.pData, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
extern Primitive<bool> *FUN_140b99330(PipboyObject *, const BSFixedString &);
extern Primitive<unsigned> *FUN_140b8acf0(PipboyObject *, const BSFixedString &);
extern Primitive<int> *FUN_140b9aea0(PipboyObject *, const BSFixedString &);

extern BSFixedString DAT_145a698d0, DAT_145a69938, DAT_145a698f8, DAT_145a69900;
extern BSFixedString DAT_145a69930, DAT_145a698f0, DAT_145a698e0, DAT_145a698e8, DAT_145a69918;

extern bool FUN_1420d05e0(Value::ObjectInterface *, void *, const char *, const Value &, bool);
extern void FUN_1420b9c80(Value::ObjectInterface *, Value *, void *);
extern bool FUN_1420c2970(Value::ObjectInterface *, void *, const Value &);
// The movie call receives a class name, constructor arguments and an argument count.
extern void FUN_1420ff480(Movie *, Value *, const char *, const Value *, unsigned);

struct ScopedValue : Value {
  ScopedValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ScopedValue(bool b) {
    pObjectInterface = 0;
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  ScopedValue(unsigned n) {
    pObjectInterface = 0;
    Type = VT_UInt;
    mValue.UIValue = n;
  }
  ScopedValue(int n) {
    pObjectInterface = 0;
    Type = VT_Int;
    mValue.IValue = n;
  }
  ScopedValue(const char *s) {
    pObjectInterface = 0;
    Type = VT_String;
    mValue.pString = s;
  }
  bool IsManagedValue() const { return ((static_cast<unsigned>(Type) >> 6) & 1) != 0; }
  ~ScopedValue() {
    if (IsManagedValue())
      FUN_1420b9c80(pObjectInterface, this, mValue.pData);
  }
  void set(const char *name, const ScopedValue &value) {
    FUN_1420d05e0(pObjectInterface, mValue.pData, name, value, (Type & VTC_TypeMask) == VT_DisplayObject);
  }
};
struct ObjectiveClosure {
  BSString *prefix;
  Movie **movie;
  const unsigned *questType;
  Value *objectives;

  unsigned operator()(PipboyObject &arObjective) const;
};

// The objective visitor is a closure with four captured references.
// src: PC_PDB_2019 0x140b9a210
unsigned ObjectiveClosure::operator()(PipboyObject &arObjective) const {
  BSString objectiveText(BSFixedStringCS(std::move(arObjective.Get<Primitive<BSFixedStringCS>>(DAT_145a698d0)->GetValue())).QString());
  if (arObjective.Get<Primitive<bool>>(DAT_145a69938)->value) {
    FUN_14006e490(prefix, " %s %s%s", DAT_14372fe48, text(objectiveText),
                  text(*prefix));
  } else {
    ScopedValue sfObjective;
    FUN_1420ff480(*movie, &sfObjective, 0, 0, 0);
    if (prefix->sLen) {
      FUN_14006e150(&objectiveText, text(*prefix));
      clearText(*prefix);
    }
    sfObjective.set("enabled", FUN_140b99330(&arObjective, DAT_145a698f8)->value);
    sfObjective.set("completed", FUN_140b99330(&arObjective, DAT_145a69900)->value);
    bool failed = FUN_140b99330(&arObjective, DAT_145a69930)->value;
    sfObjective.set("failed", failed);
    if (failed)
      FUN_14006e490(&objectiveText, "%s: %s", DAT_14372fe30, text(objectiveText));
    sfObjective.set("text", text(objectiveText));
    if (*questType == 6) {
      sfObjective.set("active", FUN_140b99330(&arObjective, DAT_145a698f0)->value);
      sfObjective.set("formID", FUN_140b8acf0(&arObjective, DAT_145a698e0)->value);
      sfObjective.set("instance", FUN_140b8acf0(&arObjective, DAT_145a698e8)->value);
    }
    Primitive<int> *target = FUN_140b9aea0(&arObjective, DAT_145a69918);
    if (target)
      sfObjective.set("questTargetID", target->value);
    Value *array = objectives;
    FUN_1420c2970(array->pObjectInterface, array->mValue.pData, sfObjective);
  }

  return 1;
}
}   // namespace f4m_140b9a210
