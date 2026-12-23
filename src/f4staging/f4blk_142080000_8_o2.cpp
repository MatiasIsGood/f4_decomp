// src/f4staging/f4blk_142080000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1420885d0
namespace f4m_1420885d0 {
typedef void (*Callback1V)(uint64_t);
extern uint64_t FUN_142196b90(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_14219a230(uint64_t, uint64_t);

uint32_t * FUN_1420885d0(int64_t argument1,uint32_t *argument2,int64_t argument3)
{
  uint64_t value1;
  int64_t *value2;
  uint64_t *value3;
  uint8_t buffer8 [8];

  value1 = *(uint64_t *)(argument3 + 0x10);
  value2 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + 0x80) + 0x1e8) + 200);
  if (value2[0x11] == 0) {
    ((Callback1V)(*(uint64_t *)(*value2 + 0x50)))((uint64_t)(value2));
  }
  value3 = (uint64_t *)FUN_142196b90((uint64_t)(value2[0x11]), (uint64_t)(buffer8), (uint64_t)(argument1), (uint64_t)(value1));
  value1 = *value3;
  *argument2 = 0;
  *(uint64_t *)(argument2 + 2) = 0;
  FUN_14219a230((uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_1420885d0

// @f4 0x142088660
namespace f4m_142088660 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct CountedString
{
    uint64_t unk00, unk08, unk10;
    unsigned int refCount;          // 0x18
};
struct CountedObject
{
    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }

    uint64_t unk00, unk08, unk10, unk18;
    unsigned int refCount;          // 0x20: the count in the low bits, the state of the collector above
};
class Value
{
public:
    __forceinline Value(const Value& other) : flags(other.flags), weakProxy(other.weakProxy), data(other.data) { other.AddRef(); }

    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    __forceinline void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ++*weakProxy;
            else
                AddStrongRef();
        }
    }
    __forceinline void AddStrongRef() const
    {
        switch (GetKind())
        {
        case 10:
            ++data.string->refCount;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (data.object)
                data.object->AddRef();
            break;
        case 16:
        case 17:
            if (data.method)
                data.method->AddRef();
            break;
        }
    }

private:
    struct Data
    {
        union
        {
            CountedString* string;
            CountedObject* object;
            uint64_t bits;
        };
        CountedObject* method;
    };

    unsigned int flags;             // 0x00: the kind in the low 5 bits, bit 9: weak reference
    int* weakProxy;                 // 0x08
    Data data;                      // 0x10
};

namespace Classes { namespace fl {
class String
{
public:
    Value FUN_142088660(const Value& argument) const;
};

// Function of the string prototype: returns its argument unchanged.
Value String::FUN_142088660(const Value& argument) const
{
    return argument;
}
} }

} } }
}   // namespace f4m_142088660

// @f4 0x1420886e0
namespace f4m_1420886e0 {
// src: PC_PDB_2019 0x1420886e0 (Scaleform/GFx/AS3/AS3_All.cpp)

namespace Scaleform { namespace GFx {

namespace NumberUtil {

    inline bool IsNaNOrInfinity(double v)
    {
        union {
            double d;
            uint64_t i;
        } u;
        u.d = v;
        return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL;
    }
}

// NumberUtil::IsPOSITIVE_ZERO and NumberUtil::IsNEGATIVE_ZERO; the symbol map has no names for them.
bool FUN_1421ae800(double v);
bool FUN_1421ae820(double v);

namespace AS3 {

// ECMA-262 ToInt32.
int ConvertDouble2SInt32(double n)
{
    if (NumberUtil::IsNaNOrInfinity(n) || FUN_1421ae800(n) || FUN_1421ae820(n))
        return 0;

    double absValue = n;
    if (n < 0)
        absValue = -n;
    double posInt = floor(absValue);

    if (posInt > 4294967295.0)
        posInt = fmod(posInt, 4294967296.0);

    if (posInt >= 2147483648.0)
    {
        posInt -= 2147483648.0;
        const unsigned r = (unsigned)(int)posInt;
        return (int)(n < 0 ? 0x80000000u - r : 0x80000000u + r);
    }

    if (n < 0)
        posInt = -posInt;
    return (int)posInt;
}

}

} }
}   // namespace f4m_1420886e0

// @f4 0x142088860
namespace f4m_142088860 {
// src: PC_PDB_2019 0x142088860
// Scaleform::GFx::AS3::TR::State::ConvertRegisterTo(AbsoluteIndex, Traits&, Value::TraceNullType)

namespace Scaleform { namespace GFx { namespace AS3 {

class AbsoluteIndex
{
public:
    __int64 Index;
};

class Value
{
public:
    enum TraceNullType
    {
        TNT_None = 0,
        TNT_Null = 8,
        TNT_Undefined = 16
    };

    unsigned int Flags;             // +0
    unsigned int pad0;              // +4
    void* Data;                     // +8
    void* Obj;                      // +16
    unsigned long long pad1;        // +24

    void Assign(Value const& other);
};

namespace InstanceTraits {

class Traits
{
public:
    unsigned char pad[208];
};

} // namespace InstanceTraits

namespace TR {

class State
{
public:
    void* pTracer;                  // +0
    unsigned long long BCP;         // +8
    unsigned long long OpcodeCP;    // +16
    Value* Registers;               // +24

    void ConvertRegisterTo(AbsoluteIndex index, InstanceTraits::Traits& tr, Value::TraceNullType isNull);
};

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_1420c6890(void* value);
extern "C" { extern void* DAT_146577eb0; }

namespace {
struct RefCount
{
    int count;
};
}

void Scaleform::GFx::AS3::TR::State::ConvertRegisterTo(
    Scaleform::GFx::AS3::AbsoluteIndex index,
    Scaleform::GFx::AS3::InstanceTraits::Traits& tr,
    Scaleform::GFx::AS3::Value::TraceNullType isNull)
{
    Scaleform::GFx::AS3::Value v;
    v.Data = 0;
    v.Obj = &tr;
    v.Flags = ((unsigned int)isNull & 0xfffffff7u) << 5 | 8u;

    Registers[(unsigned int)index.Index].Assign(v);

    int fs = v.Flags;
    if ((fs & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)fs >> 9)) & 1u)
        {
            RefCount* pRef = (RefCount*)v.Data;
            if (--pRef->count == 0)
            {
                void** vt = *(void***)DAT_146577eb0;
                ((void (*)(void*, RefCount*))vt[12])(DAT_146577eb0, pRef);
            }
        }
        else
        {
            FUN_1420c6890(&v);
        }
    }
}
}   // namespace f4m_142088860

// @f4 0x142088a40
namespace f4m_142088a40 {
// Empty stub: returns immediately without touching any state.
void FUN_142088a40() {
}
}   // namespace f4m_142088a40

// @f4 0x142088a50
namespace f4m_142088a50 {
// Empty stub: returns immediately without touching any state.
void FUN_142088a50() {
}
}   // namespace f4m_142088a50

// @f4 0x142088a60
namespace f4m_142088a60 {
// Empty stub: returns immediately without touching any state.
void FUN_142088a60() {
}
}   // namespace f4m_142088a60

// @f4 0x142088a70
namespace f4m_142088a70 {
// Empty stub: returns immediately without touching any state.
void FUN_142088a70() {
}
}   // namespace f4m_142088a70

// @f4 0x142088a90
namespace f4m_142088a90 {
// Empty stub: returns immediately without touching any state.
void FUN_142088a90() {
}
}   // namespace f4m_142088a90

// @f4 0x142088aa0
namespace f4m_142088aa0 {
typedef void (*Callback1V)(uint64_t);
extern uint32_t DAT_14657d414;
extern void FUN_142071eb0(uint64_t, uint64_t);

void FUN_142088aa0(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  FUN_142071eb0((uint64_t)(argument2), (uint64_t)(argument1));
  value1 = *(int64_t *)(argument1 + 0x90);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  value1 = *(int64_t *)(argument2 + 0x90);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *(uint64_t *)(argument2 + 0x90) = *(uint64_t *)(argument1 + 0x90);
  *(uint32_t *)(argument2 + 0x98) = *(uint32_t *)(argument1 + 0x98);
  DAT_14657d414 = DAT_14657d414 + 1;
  return;
}
}   // namespace f4m_142088aa0

// @f4 0x142088fe0
namespace f4m_142088fe0 {
extern uint64_t FUN_142082920(uint64_t, uint64_t);
extern uint64_t FUN_142089030(void);

uint64_t FUN_142088fe0(int64_t argument1,uint8_t argument2)
{
  char value1;
  uint64_t value2;

  if ((*(int64_t *)(argument1 + 0x10) == 0) && (*(int64_t *)(argument1 + 8) == 0)) {
    value1 = (char)FUN_142089030();
    if (value1 != '\0') {
      value2 = FUN_142082920((uint64_t)(argument1), (uint64_t)(argument2));
      return value2;
    }
  }
  return 0;
}
}   // namespace f4m_142088fe0
