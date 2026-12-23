#include "f4_common.h"
extern void FUN_1420c6b30(void *);
extern void FUN_1420c6890(void *);
extern void FUN_142065d50(void *, void *);
extern void FUN_142098020(void *, const void *, const void *, void *, unsigned,
                          void *, bool);
extern void FUN_1421aca00(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ASStringNode {
  char state[24];
  unsigned refs;
};
class VM {
public:
  enum ErrorID { NotCallable = 1034 };
  class Error {
    unsigned id;
    ASStringNode *message;

  public:
    Error(ErrorID, VM &);
    ~Error() {
      ASStringNode *node = message;
      if (!--node->refs)
        FUN_1421aca00(node);
    }
  };
  char state[0x30];
  void *heap;
  char runtime[0x70];
  bool exception;
  void ThrowUninitializedError(const Error &);
};
class Object;
template <class T> static inline bool flag(T flags, unsigned n) {
  return static_cast<unsigned char>(flags >> n) & 1;
}
class Value {
private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;

public:
  int kind() const { return flags & 31; }
  unsigned long flags;
  void *bonus;
  struct ValueData {
    union {
      void *object;
      unsigned index;
      bool boolean;
    };
    void *second;
  } data;
  Value() : flags(0), bonus(0) {}
  Value(unsigned i) : flags(3), bonus(0) { data.index = i; }
  static const Value &GetUndefined();
  Value(Object &obj) { FUN_142065d50(this, &obj); }
  Value(const Value &src) : flags(src.flags), bonus(src.bonus), data(src.data) {
    if (src.kind() > 9) {
      if (flag(src.flags, 9))
        src.AddRefWeakRef();
      else
        src.AddRefInternal();
    }
  }
  ~Value() {
    if (kind() > 9) {
      if (flag(flags, 9))
        FUN_1420c6b30(this);
      else
        FUN_1420c6890(this);
    }
  }
  bool nullish() const {
    int k = flags & 31;
    return !k || ((k >= 12 && k <= 15 || k == 10) && !data.object);
  }
};

class ArrayBase {
public:
  virtual ~ArrayBase();
  virtual unsigned GetSize() const = 0;
  virtual void Resize(unsigned) = 0;
  virtual void Get(unsigned, Value &) const = 0;
  bool fixed;
  VM *vm;
  bool Some(const Value &callback, const Value &thisObject, Object &currObj);
};
// src: PC_PDB_2019 0x1422ceec0
bool ArrayBase::Some(const Value &callback, const Value &thisObject,
                     Object &currObj) {
  if (callback.nullish())
    return false;
  int kind = callback.kind();
  if (kind <= 4 || static_cast<unsigned>(kind - 8) <= 3) {
    VM &machine = *vm;
    machine.ThrowUninitializedError(VM::Error(VM::NotCallable, machine));
    return false;
  }
  Value _this(!thisObject.nullish() ? thisObject : callback);
  unsigned n = GetSize();
  for (unsigned i = 0; i < n; ++i) {
    Value argv[3] = {Value::GetUndefined(), Value(i), Value(currObj)};
    Value result;
    Get(i, argv[0]);
    FUN_142098020(vm, &callback, &_this, &result, 3, argv, false);
    if (vm->exception)
      break;
    if (result.kind() != 1)
      return false;
    if (result.data.boolean == true)
      return true;
  }
  return false;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
