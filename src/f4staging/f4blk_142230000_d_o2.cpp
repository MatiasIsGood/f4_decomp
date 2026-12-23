// src/f4staging/f4blk_142230000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223d080
namespace f4m_14223d080 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult FUN_14223d080(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult FUN_1420dc340(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d080
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::FUN_14223d080(void* a1, void* a2, int a3, void* a4)
{
    return FUN_1420dc340(a1, a2, a3, a4);
}
}   // namespace f4m_14223d080

// @f4 0x14223d0b0
namespace f4m_14223d0b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult FUN_14223d0b0(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult FUN_1420dc340(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0b0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::FUN_14223d0b0(void* a1, void* a2, int a3, void* a4)
{
    return FUN_1420dc340(a1, a2, a3, a4);
}
}   // namespace f4m_14223d0b0

// @f4 0x14223d0e0
namespace f4m_14223d0e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult FUN_14223d0e0(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult FUN_1420dc340(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::FUN_14223d0e0(void* a1, void* a2, int a3, void* a4)
{
    return FUN_1420dc340(a1, a2, a3, a4);
}
}   // namespace f4m_14223d0e0

// @f4 0x14223d110
namespace f4m_14223d110 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;
class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
};

namespace Instances {
namespace fl_vec {
class Vector_double;
}
}

class VM {
public:
    template <class T>
    CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d110
template <class T>
CheckResult VM::ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv) {
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_double>(
    SPtr<Instances::fl_vec::Vector_double>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace f4m_14223d110

// @f4 0x14223d140
namespace f4m_14223d140 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value;

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    CheckResult(bool r);
    ~CheckResult()
    {
    }

private:
    bool Result;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint : public Object
{
};
}
}

class VM
{
public:
    template <class C>
    CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d140
template <class C>
CheckResult VM::ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_uint>(SPtr<Instances::fl_vec::Vector_uint>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace f4m_14223d140

// @f4 0x14223d410
namespace f4m_14223d410 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142f0a010;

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

namespace Instances { namespace fl_geom { class Matrix; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d410
template <>
void Convert<Instances::fl_geom::Matrix*, Value>(VM& vm, Instances::fl_geom::Matrix*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, DAT_142f0a010, r, from);
    to = (Instances::fl_geom::Matrix*)r.object;
}

}}}
}   // namespace f4m_14223d410

// @f4 0x14223d540
namespace f4m_14223d540 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142f09060;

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

namespace Instances { namespace fl_geom { class Rectangle; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d540
template <>
void Convert<Instances::fl_geom::Rectangle*, Value>(VM& vm, Instances::fl_geom::Rectangle*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, DAT_142f09060, r, from);
    to = (Instances::fl_geom::Rectangle*)r.object;
}

}}}
}   // namespace f4m_14223d540

// @f4 0x14223d720
namespace f4m_14223d720 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo DAT_142ee5380;

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_double; } }

// src: PC_PDB_2019 0x14223d720
template <class T, class F>
void Convert(VM& vm, T& to, const F& from);

template <>
void Convert<Instances::fl_vec::Vector_double*, Value>(VM& vm, Instances::fl_vec::Vector_double*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ee5380, v, from);
    to = static_cast<Instances::fl_vec::Vector_double*>(v.pObject);
}

}}}
}   // namespace f4m_14223d720

// @f4 0x14223d8a0
namespace f4m_14223d8a0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223d8a0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d8a0

// @f4 0x14223d8f0
namespace f4m_14223d8f0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223d8f0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d8f0

// @f4 0x14223d940
namespace f4m_14223d940 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223d940(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d940

// @f4 0x14223d990
namespace f4m_14223d990 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223d990(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d990

// @f4 0x14223d9e0
namespace f4m_14223d9e0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223d9e0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d9e0

// @f4 0x14223da30
namespace f4m_14223da30 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223da30(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223da30

// @f4 0x14223da80
namespace f4m_14223da80 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223da80(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223da80

// @f4 0x14223dad0
namespace f4m_14223dad0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dad0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dad0

// @f4 0x14223db20
namespace f4m_14223db20 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223db20(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223db20

// @f4 0x14223db70
namespace f4m_14223db70 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223db70(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223db70

// @f4 0x14223dbc0
namespace f4m_14223dbc0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dbc0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dbc0

// @f4 0x14223dc10
namespace f4m_14223dc10 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dc10(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dc10

// @f4 0x14223dc60
namespace f4m_14223dc60 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dc60(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dc60

// @f4 0x14223dcb0
namespace f4m_14223dcb0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dcb0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dcb0

// @f4 0x14223dd00
namespace f4m_14223dd00 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dd00(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dd00

// @f4 0x14223dd50
namespace f4m_14223dd50 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dd50(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dd50

// @f4 0x14223dda0
namespace f4m_14223dda0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223dda0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dda0

// @f4 0x14223ddf0
namespace f4m_14223ddf0 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223ddf0(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223ddf0

// @f4 0x14223de40
namespace f4m_14223de40 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223de40(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223de40

// @f4 0x14223de90
namespace f4m_14223de90 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_14223de90(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223de90
