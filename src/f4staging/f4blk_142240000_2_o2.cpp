// src/f4staging/f4blk_142240000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142242140
namespace f4m_142242140 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value {
    uint32_t Flags;
    uint32_t pad;
    uint64_t Bonus;
    uint64_t v0;
    uint64_t v1;

    void AddRef() const;
private:
    void AddRefWeakRef() const;      // src: PDB
    void AddRefInternal() const;     // src: PDB
};

inline void Value::AddRef() const
{
    if ((int)(Flags & 0x1f) > 9) {
        if ((uint8_t)(Flags >> 9) & 1) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }
}

struct DefArgs4_x {
    void* a0;
    int a1;
    Value a2;
    void* a3;
};

// src: reasoned 0x142242140
DefArgs4_x* FUN_142242140(DefArgs4_x* self, void* a0, int a1, const Value& a2, void* a3)
{
    self->a0 = a0;
    self->a1 = a1;
    self->a2.Flags = a2.Flags;
    self->a2.Bonus = a2.Bonus;
    self->a2.v0 = a2.v0;
    self->a2.v1 = a2.v1;
    a2.AddRef();
    self->a3 = a3;
    return self;
}

}}}
}   // namespace f4m_142242140

// @f4 0x1422422b0
namespace f4m_1422422b0 {
struct Source_142241fb0;

struct Variant_1422422b0
{
    int32_t bits;
    uint64_t value;
    uint64_t extra0;
    uint64_t extra1;
};

struct Result_1422422b0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    int32_t bits;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};
void FUN_14207db50(Source_142241fb0*);
void FUN_14207dae0(Source_142241fb0*);

Result_1422422b0* FUN_1422422b0(Result_1422422b0* self, void* ptr, uint32_t count, Variant_1422422b0* variant, uint64_t extra, uint32_t extraCount)
{
    self->unk00 = ptr;
    self->unk08 = count;
    self->bits = variant->bits;
    self->unk18 = variant->value;
    self->unk20 = variant->extra0;
    self->unk28 = variant->extra1;

    int bitsCopy = variant->bits;
    if ((bitsCopy & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_14207db50((Source_142241fb0*)variant);
        else
            FUN_14207dae0((Source_142241fb0*)variant);
    }

    self->unk30 = extra;
    self->unk38 = extraCount;
    return self;
}
}   // namespace f4m_1422422b0

// @f4 0x142242e20
namespace f4m_142242e20 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142f07e60;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_accessibility { class AccessibilityProperties; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da);
    VM& vm;
    Value& result;
    Instances::fl_accessibility::AccessibilityProperties* a0;
};

// src: PC_PDB_2019 0x142242e20
UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, DAT_142f07e60, r, argv[0]);
        a0 = (Instances::fl_accessibility::AccessibilityProperties*)r.object;
    }
}

}}}
}   // namespace f4m_142242e20

// @f4 0x142242eb0
namespace f4m_142242eb0 {
// src: PC_PDB_2019 0x142242eb0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void FUN_1420c6890(void *object) throw();
extern char DAT_142ed9c30[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *FUN_142242eb0(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(DAT_142ed9c30), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142242eb0

// @f4 0x142242f40
namespace f4m_142242f40 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142ed8680;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142242f40
UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, DAT_142ed8680, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace f4m_142242f40

// @f4 0x142242fd0
namespace f4m_142242fd0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl {
struct Object;
}
}

template <typename T>
struct SPtr {
  T *pObject;
};

struct Value {
  struct Extra {
    void *pWeakProxy;
  };

  union VU {
    struct VS {
      struct V1 {
        void *VFunct;
      } _1;
    } VS;
  };

  unsigned long Flags;
  Extra Bonus;
  VU value;
};

void FUN_1420c6890(Value *pValue);
void FUN_1420c6b30(Value *pValue);

template <typename T>
struct DefArgs1 {
  T _0;
};

namespace ClassTraits {
namespace fl {
struct Object {
  void *vtable;
  virtual void pad_0();
  virtual void pad_1();
  virtual void pad_2();
  virtual void pad_3();
  virtual void pad_4();
  virtual void pad_5();
  virtual void pad_6();
  virtual void pad_7();
  virtual void pad_8();
  virtual void pad_9();
  virtual void pad_10();
  virtual char Coerce(const Value *pArg, Value *pResult);
};
}
}

namespace AS3 {

struct VM {
  char pad[0x1d8];
  SPtr<ClassTraits::fl::Object> TraitsObject;
};

}

template <typename T, typename U>
struct UnboxArgV1 {
  AS3::VM *Vm;
  Value *r;
  U a0;

  UnboxArgV1(AS3::VM &vm, Value &result, unsigned int argc, const Value *argv, const DefArgs1<U> &da);
};

}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

UnboxArgV1<const Value, Instances::fl::Object *>::UnboxArgV1(
    AS3::VM &vm, Value &result, unsigned int argc, const Value *argv, const DefArgs1<Instances::fl::Object *> &da) // src: PC_PDB_2019 0x142242fd0
{
  this->Vm = &vm;
  this->r = &result;
  this->a0 = da._0;
  if (argc != 0) {
    ClassTraits::fl::Object *pObject = vm.TraitsObject.pObject;
    Value v8;
    v8.Flags = 0;
    v8.Bonus.pWeakProxy = nullptr;
    if (pObject->Coerce(argv, &v8)) {
      this->a0 = (Instances::fl::Object *)v8.value.VS._1.VFunct;
    }
    unsigned int flags = v8.Flags;
    if (((int)(flags & 0x1F)) > 9) {
      if ((unsigned char)(flags >> 9) & 1) {
        FUN_1420c6b30(&v8);
      } else {
        FUN_1420c6890(&v8);
      }
    }
  }
}

}
}
}
}   // namespace f4m_142242fd0
