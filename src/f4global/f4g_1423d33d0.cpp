#include "f4_common.h"

extern void *FUN_1420a3920(void *);
extern bool FUN_1420dbef0(void *, void *, void *, unsigned, const void *);
extern void FUN_1422cd7e0(void *, size_t);
extern void FUN_1420c6b30(void *);
extern void FUN_1420c6890(void *);
extern void FUN_1421aca00(void *);
namespace Scaleform {
namespace Render {
template <class T> class Matrix4x4Data {
public:
  T M[4][4];
};
template <class T> class Matrix4x4 : public Matrix4x4Data<T> {
public:
  Matrix4x4(const Matrix4x4 &other) {
    for (unsigned row = 0; row < 4; ++row) {
      const T *src = other.M[row];
      T *dest = M[row];
      const T x = src[0], y = src[1], z = src[2], w = src[3];
      dest[0] = x;
      dest[1] = y;
      dest[2] = z;
      dest[3] = w;
    }
  }
  void Transpose();
};
} // namespace Render
namespace GFx {
namespace AS3 {
struct StringNode {
  char stringData[24];
  unsigned RefCount;
};
namespace ClassTraits {
class Traits;
}
class VM {
public:
  char vmData[0x1f8];
  const ClassTraits::Traits *numberTraits;
  enum ErrorID { OutOfRange = 1125 };
  class Error {
  public:
    int Code;
    StringNode *Message;
    Error(ErrorID id, VM &vm);
    ~Error() {
      StringNode *node = Message;
      if (!--node->RefCount)
        FUN_1421aca00(node);
    }
  };
  void ThrowSecurityError(const Error &);
};
struct Traits {
  char traitData[128];
  VM *pVM;
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  union {
    double number;
    struct {
      void *V1;
      void *V2;
    } VS;
  } Data;
  Value() : Flags(0), Bonus(0) {}
  explicit Value(double n) : Flags(4), Bonus(0) { Data.number = n; }
  ~Value() {
    if (int(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        FUN_1420c6b30(this);
      else
        FUN_1420c6890(this);
    }
  }
};
class CheckResult {
  bool Result;

public:
  CheckResult(bool b) : Result(b) {}
  operator bool() const { return Result; }
};

struct ArrayBase {
  void *methods;
  bool Fixed;
  VM *pVM;
  CheckResult CheckFixed() const;
  CheckResult CheckCoerce(const ClassTraits::Traits &, const Value &,
                          Value &) const;
  struct ArrayData {
    double *Data;
    size_t Size, Capacity;
  } Values;
};
template <class T> class VectorBase : public ArrayBase {
public:
  __forceinline CheckResult Set(unsigned i, const Value &v,
                                const ClassTraits::Traits &tr) {
    if (Fixed && unsigned(i) >= unsigned(Values.Size)) {
      VM &avm = *pVM;
      avm.ThrowSecurityError(VM::Error(VM::OutOfRange, avm));
      return false;
    }
    if (unsigned(i) > unsigned(Values.Size)) {
      VM &avm = *pVM;
      avm.ThrowSecurityError(VM::Error(VM::OutOfRange, avm));
      return false;
    }
    if (unsigned(i) == unsigned(Values.Size)) {
      size_t next = i + 1;
      if (!CheckFixed())
        return false;
      size_t old = Values.Size;
      FUN_1422cd7e0(&Values, next);
      for (; old < next; ++old)
        Values.Data[old] = 0.0;
    }
    Value coerced;
    if (!CheckCoerce(tr, v, coerced))
      return false;
    Values.Data[i] = coerced.Data.number;
    return true;
  }
};
template <class T> class SPtr {
public:
  T *pObject;
};
namespace Instances {
namespace fl_vec {
class Vector_double {
public:
  char objectState[40];
  Traits *pTraits;
  char objectTail[16];
  VectorBase<double> V;
};
} // namespace fl_vec
namespace fl_geom {
class Matrix3D {
public:
  char objectState[40];
  Traits *pTraits;
  char objectTail[16];
  Scaleform::Render::Matrix4x4<double> mat4;
  void rawDataGet(SPtr<fl_vec::Vector_double> &result);
};
// src: PC_PDB_2019 0x1423d33d0
void Matrix3D::rawDataGet(SPtr<fl_vec::Vector_double> &result) {
  Render::Matrix4x4<double> m4d(mat4);
  m4d.M[0][3] *= 0.05;
  m4d.M[1][3] *= 0.05;
  m4d.M[2][3] *= 0.05;
  m4d.Transpose();
  Value params(0.0);
  VM *vm = pTraits->pVM;
  void *vectorClass = FUN_1420a3920(vm);
  FUN_1420dbef0(vm, &result, vectorClass, 1, &params);
  for (int i = 0; i < 16; ++i) {
    Value v(reinterpret_cast<double *>(m4d.M)[i]);
    fl_vec::Vector_double *vector = result.pObject;
    if (!vector->V.Set(i, v, *vector->pTraits->pVM->numberTraits))
      return;
  }
}
} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
