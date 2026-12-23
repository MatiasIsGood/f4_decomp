// src/f4staging/f4blk_1422a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422a0340
namespace f4m_1422a0340 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();
    void Release() const {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    mutable uint32_t RefCount;   // 20
};
template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};
namespace InstanceTraits { class Traits : public RefCountBaseGC<328> {}; }
class Traits {
public:
    virtual ~Traits();
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    SPtr<InstanceTraits::Traits> ITraits;   // c8
};
namespace fl { class Object : public ClassTraits::Traits {}; }
namespace fl_utils {
class IDataOutput : public fl::Object {
public:
    void* FUN_1422a0340(unsigned flags);   // vector deleting destructor
};
}
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a0340
void* ClassTraits::fl_utils::IDataOutput::FUN_1422a0340(unsigned flags) {
    this->IDataOutput::~IDataOutput();
    if (flags & 1)
        AS3::Traits::operator delete(this);
    return this;
}
}   // namespace f4m_1422a0340

// @f4 0x1422a0d80
namespace f4m_1422a0d80 {
extern void FUN_1420c6b30(void *), FUN_1420c6890(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
  bool Result;

public:
  CheckResult(bool b) : Result(b) {}
  operator bool() const { return Result; }
};
class Object;

class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union {
    Object *object;
    void *words[2];
  } value;
  Value() : Flags(0), Bonus(0) {}

  bool Convert2Boolean() const;
  void Swap(Value &);
  ~Value() {
    if (static_cast<int>(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        FUN_1420c6b30(this);
      else
        FUN_1420c6890(this);
    }
  }
};
extern Value FUN_142065d50(Object *);
class AbsoluteIndex {
public:
  __int64 index;
  AbsoluteIndex(long i) : index(i) {}
};
class VTable {
public:
  Value GetValue(AbsoluteIndex) const;
};
class VM {
public:
  char state[168];
  bool Exception;

private:
  void ExecuteInternalUnsafe(const Value &, const Value &, Value &, unsigned,
                             const Value *, bool);

public:
  void Execute(const Value &func, const Value &obj, Value &result,
               unsigned count, const Value *args) {
    Value temp;
    ExecuteInternalUnsafe(func, obj, temp, count, args, false);
    temp.Swap(result);
  }
};
class Traits {
public:
  char traitsData[128];
  VM *pVM;
  VTable &GetVT() const;
};
class Multiname;
class Object {
public:
  virtual ~Object();
  char objectData[32];
  Traits *pTraits;
  char slotData[16];
  CheckResult DeleteDynamicSlotValuePair(const Multiname &);
};
namespace Instances {
namespace fl_utils {
class Proxy : public Object {
public:
  long callPropertyInd, deletePropertyInd;

protected:
  long GetMethodInd(const char *) const;
  CheckResult MakeName(const Multiname &, Value &) const;

protected:
  virtual CheckResult DeleteProperty(const Multiname &);
};
// src: PC_PDB_2019 0x1422a0d80
CheckResult Proxy::DeleteProperty(const Multiname &prop_name) {
  bool success = true;
  if (!DeleteDynamicSlotValuePair(prop_name)) {
    VM &vm = *pTraits->pVM;
    if (deletePropertyInd < 0)
      deletePropertyInd = GetMethodInd("deleteProperty");
    Value funct = pTraits->GetVT().GetValue(deletePropertyInd), result, name;
    if (!MakeName(prop_name, name))
      return false;
    vm.Execute(funct, FUN_142065d50(this), result, 1, &name);
    if (vm.Exception)
      return false;
    success = result.Convert2Boolean();
  }
  return success;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a0d80
