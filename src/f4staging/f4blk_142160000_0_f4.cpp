// src/f4staging/f4blk_142160000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142160f50
namespace f4m_142160f50 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class Class;
struct TypeInfo;
class Value {
public:
    Value() : Flags(0), pWeakProxy(0) {}
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
    enum KindType { kUndefined = 0, kThunkFunction = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void* GetObject() const { return VObj; }
private:
    void ReleaseWeakRef();
    void FUN_1420c6890();   // Value::ReleaseInternal
public:
    uint32_t Flags;     // 00
    void* pWeakProxy;   // 08
    void* VObj;         // 10
    void* VObj2;        // 18
};
namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}
template <class T>
void ReadArg(VM& vm, unsigned n, T& result, unsigned argc, const Value* argv);
}}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebcd38;   // fl::ClassTI

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142160f50
template <>
void Scaleform::GFx::AS3::ReadArg<Class*>(VM& vm, unsigned n, Class*& result, unsigned argc, const Value* argv) {
    if (argc > n) {
        Value v;
        Impl::CoerceInternal(vm, DAT_142ebcd38, v, argv[n]);
        result = static_cast<Class*>(v.GetObject());
    }
}
}   // namespace f4m_142160f50
