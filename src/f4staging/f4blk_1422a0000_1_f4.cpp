// src/f4staging/f4blk_1422a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422a10d0
namespace f4m_1422a10d0 {
namespace Scaleform {
namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

class VM;

namespace Instances {

namespace fl {
class Object;
}
}

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

struct Builtins { char pad[0x288]; ASString timer; ASString timerComplete; };
class VM { public: char pad[0x2d0]; Builtins* pBuiltins; };
struct Traits { char pad[0x80]; VM* pVM; };

namespace Instances {

namespace fl {
class Object : public RefCountBaseGC<328>
{
public:
    char pad2[4];
    Traits* pTraits;
};
}

namespace fl_events {

class Event : public fl::Object { public: char pad3[0x50 - 0x30]; };

class TimerEvent : public Event
{
public:
    SPtr<fl::Object> Target;
};

class EventDispatcher : public fl::Object
{
public:
    char pad4[0x58 - 0x30];
protected:
    bool DispatchSingleEvent(Event* e, bool capture);
};

}

namespace fl_utils {

struct IntervalTimer { char pad[0x50]; int CurrentCount; };

class Timer : public fl_events::EventDispatcher
{
public:
    int RepeatCount;
    int CurrentCount;
    double Delay;
    IntervalTimer* pCoreTimer;
    void ExecuteEvent();
protected:
    SPtr<fl_events::TimerEvent> CreateTimerEventObject(const ASString& type);
};

// src: PC_PDB_2019 0x1422a10d0
void Timer::ExecuteEvent()
{
    CurrentCount = pCoreTimer->CurrentCount;
    VM* vm = pTraits->pVM;
    SPtr<fl_events::TimerEvent> efe = CreateTimerEventObject(vm->pBuiltins->timer);
    efe.pObject->Target.SetPtr(this);
    DispatchSingleEvent(efe.pObject, false);
    if (CurrentCount >= RepeatCount)
    {
        SPtr<fl_events::TimerEvent> efe2 = CreateTimerEventObject(vm->pBuiltins->timerComplete);
        efe2.pObject->Target.SetPtr(this);
        DispatchSingleEvent(efe2.pObject, false);
    }
}

}
}
}
}
}
}   // namespace f4m_1422a10d0

// @f4 0x1422a11c0
namespace f4m_1422a11c0 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

template <typename T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}

    T* GetPtr() const { return pV; }
    T* operator->() const { return pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class Traits;
class VTable;
class Object;
class Multiname;
class SlotInfo;
class Value;

namespace Instances {
namespace fl {
class Array;
}
namespace fl_utils {
class Proxy;
}
}



class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class AbsoluteIndex {
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

    SPInt Index;
};

extern "C" {
void FUN_142065d50(Value* self, Object* v);
void FUN_1420be410(Value* self, void* v);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kFunction = 11,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        void* VPtr;
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    Value(Object* v) {
        FUN_142065d50(this, v);
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kMethodClosure) || k == kString) && value.VObj == NULL;
    }

    bool IsUndefined() const {
        return GetKind() == kUndefined;
    }

    bool IsNullOrUndefined() const {
        return IsUndefined() || IsNull();
    }

    template <typename T>
    void PickUnsafe(Pickable<T> v) {
        FUN_1420be410(this, v.GetPtr());
    }

    void Swap(Value& other);

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

namespace Impl {

class SparseArray {
public:
    void Append(unsigned int argc, const Value* argv);
};

}  // namespace Impl

class SlotInfo {
public:
    CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
};

class VTable {
public:
    Value GetValue(AbsoluteIndex ind) const;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VTable& GetVT() const;

    uint64_t BaseField0;
    uint64_t BaseField1;
    uint64_t BaseField2;
    uint64_t BaseField3;
    uint64_t BaseField4;
    uint64_t BaseField5;
    uint64_t BaseField6;
    uint64_t BaseField7;
    uint64_t BaseField8;
    uint64_t BaseField9;
    uint64_t BaseField10;
    uint64_t BaseField11;
    uint64_t BaseField12;
    uint64_t BaseField13;
    uint64_t BaseField14;
    uint64_t BaseField15;
    VM* pVM;
};

class VM {
public:
    enum ErrorID {
        eCallOfNonFunctionError = 1006
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }

    void ThrowUninitializedError(const Error& e);
    Pickable<Instances::fl::Array> MakeArray() const;

private:
    friend class Instances::fl_utils::Proxy;

    void ExecuteInternalUnsafe(
        const Value& funct,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv,
        bool discard_result);

    uint64_t VMField0;
    uint64_t VMField1;
    uint64_t VMField2;
    uint64_t VMField3;
    uint64_t VMField4;
    uint64_t VMField5;
    uint64_t VMField6;
    uint64_t VMField7;
    uint64_t VMField8;
    uint64_t VMField9;
    uint64_t VMField10;
    uint64_t VMField11;
    uint64_t VMField12;
    uint64_t VMField13;
    uint64_t VMField14;
    uint64_t VMField15;
    uint64_t VMField16;
    uint64_t VMField17;
    uint64_t VMField18;
    uint64_t VMField19;
    uint64_t VMField20;
    bool HandleException;
};

const SlotInfo* FindFixedSlot(
    VM& vm,
    const Traits& t,
    const Multiname& mn,
    UPInt& index,
    Object* obj);

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {
public:
};

class Array : public fl::Object {
public:
    void Append(unsigned int argc, const Value* argv) {
        SA.Append(argc, argv);
    }

    Impl::SparseArray SA;
};

}  // namespace fl

namespace fl_utils {

class Proxy : public Instances::fl::Object {
protected:
    virtual CheckResult ExecutePropertyUnsafe(
        const Multiname& prop_name,
        Value& result,
        unsigned int argc,
        const Value* argv);

    long GetMethodInd(const char* name) const;
    CheckResult MakeName(const Multiname& prop_name, Value& value) const;

    long callPropertyInd;
    long deletePropertyInd;
    long getDescendantsInd;
    long getPropertyInd;
    long hasPropertyInd;
    long isAttributeInd;
    long nextNameInd;
    long nextNameIndexInd;
    long nextValueInd;
    long setPropertyInd;
};

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x1422a11c0
Scaleform::GFx::AS3::CheckResult
Scaleform::GFx::AS3::Instances::fl_utils::Proxy::ExecutePropertyUnsafe(
    const Multiname& prop_name,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    VM& vm = GetVM();
    Value _this(this);
    UPInt index;

    const SlotInfo* si = FindFixedSlot(GetVM(), GetTraits(), prop_name, index, this);
    if (si != NULL) {
        Value funct;
        if (si->GetSlotValueUnsafe(funct, this)) {
            if (funct.IsNullOrUndefined()) {
                vm.ThrowUninitializedError(VM::Error(VM::eCallOfNonFunctionError, vm));
            } else {
                vm.ExecuteInternalUnsafe(funct, _this, result, argc, argv, false);
            }
        }
    } else {
        if (callPropertyInd < 0) {
            callPropertyInd = GetMethodInd("callProperty");
        }

        const Value funct = GetTraits().GetVT().GetValue(AbsoluteIndex(callPropertyInd));
        Pickable<Instances::fl::Array> array = vm.MakeArray();
        array->Append(argc, argv);

        Value args[2];
        args[1].PickUnsafe(array);

        if (!MakeName(prop_name, args[0])) {
            return false;
        }

        Value tmp;
        vm.ExecuteInternalUnsafe(funct, _this, tmp, 2, args, false);
        tmp.Swap(result);
    }

    return !vm.IsException();
}
}   // namespace f4m_1422a11c0

// @f4 0x1422a1680
namespace f4m_1422a1680 {
namespace Scaleform {
namespace GFx {
struct ASStringNode;
namespace AS3 {
class CheckResult {
public:
  bool Result;
  CheckResult(const CheckResult &other) : Result(other.Result) {}
  operator bool() const { return Result; }
};
CheckResult GetStrNumber(ASStringNode *, double &);
class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union {
    double number;
    ASStringNode *string;
    void *object;
  } V;
  void *extra;
  enum Kind { kInt = 2, kUInt = 3, kNumber = 4, kString = 10 };
  int kind() const { return Flags & 31; }
  Value(double value) : Flags(kNumber), Bonus(0) { V.number = value; }

private:
  void ReleaseWeakRef();

public:
  ~Value();
  CheckResult Convert2Number(double &) const;
  struct HashFunctor {
    size_t operator()(const Value &) const;
  };
};
extern void FUN_1420c6890(Value *);
inline Value::~Value() {
  const unsigned long flags = Flags;
  if (static_cast<int>(flags & 31) > 9) {
    if (static_cast<unsigned char>(flags >> 9) & 1)
      ReleaseWeakRef();
    else
      FUN_1420c6890(this);
  }
}
extern size_t FUN_142074ea0(const void *, const Value &);
inline size_t Value::HashFunctor::operator()(const Value &v) const {
  return FUN_142074ea0(this, v);
}
bool StrictEqual(const Value &, const Value &);
class Multiname {
public:
  unsigned long Kind;
  void *Obj;
  Value Name;
};
} // namespace AS3
} // namespace GFx
template <class K, class V, class H> struct HashNode {
  K First;
  V Second;
  struct NodeHashF {};
  struct NodeAltHashF {};
};
template <class T, int Id> struct AllocatorLH {};
template <class C, class H> class HashsetCachedNodeEntry {
public:
  __int64 NextInChain;
  size_t HashValue;
  C Data;
};
template <class C, class H, class A, class Alloc, class Entry>
class HashSetBase {
  struct Table {
    size_t EntryCount, SizeMask;
    Entry entries[1];
  };
  Table *pTable;

public:
  struct Iterator {
    const HashSetBase *pTable;
    __int64 Index;
    Iterator() : pTable(0), Index(0) {}
    Iterator(const HashSetBase *table, __int64 i) : pTable(table), Index(i) {}
  };
  typedef GFx::AS3::Value Value;

private:
  template <class K> __int64 findIndexCore(const K &key, size_t hash) const {
    __int64 index = hash;
    const Entry *e = &pTable->entries[index];
    if (e->NextInChain == -2 || e->HashValue != hash)
      return -1;
    for (;;) {
      if (e->HashValue == hash && GFx::AS3::StrictEqual(e->Data.First, key))
        return index;
      index = e->NextInChain;
      if (index == -1)
        return -1;
      e = &pTable->entries[index];
    }
  }

public:
  Iterator Find(const Value &key) const {
    if (pTable) {
      size_t hash = Value::HashFunctor()(key) & pTable->SizeMask;
      __int64 index = findIndexCore(key, hash);
      if (index >= 0)
        return Iterator(this, index);
    }
    return Iterator();
  }
};
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {
typedef HashNode<Value, Value, Value::HashFunctor> Node;
typedef HashSetBase<Node, Node::NodeHashF, Node::NodeAltHashF,
                    AllocatorLH<Value, 2>,
                    HashsetCachedNodeEntry<Node, Node::NodeHashF>>
    ValueHash;
class Dictionary {
  char objectState[64];
  bool WeakKeys;
  ValueHash ValueH;

protected:
  ValueHash::Iterator FindKey(const Multiname &) const;
};
// src: PC_PDB_2019 0x1422a1680
ValueHash::Iterator Dictionary::FindKey(const Multiname &prop_name) const {
  ValueHash::Iterator result;
  const Value &name = prop_name.Name;
  double num;
  switch (name.kind()) {
  case Value::kInt:
  case Value::kUInt:
    if (name.Convert2Number(num)) {
      result = ValueH.Find(Value(num));
    }
    break;
  case Value::kString:
    if (GetStrNumber(name.V.string, num)) {
      result = ValueH.Find(Value(num));
      break;
    }
  default:
    result = ValueH.Find(name);
  }
  return result;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a1680

// @f4 0x1422a1d30
namespace f4m_1422a1d30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422a1d30 {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422a1d30() {}
    explicit VU_1422a1d30(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422a1d30 value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422a1d30(b);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422a1d30 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422a1d30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422a1d30 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422a1d30 DAT_146580e90;

static inline Scaleform::GFx::AS3::Value GetDef_1422a1d30() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422a1d30(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422a1d30 {
    VM_1422a1d30* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422a1d30(VM_1422a1d30& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422a1d30() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1_1422a1d30 : public UnboxArgV0_1422a1d30 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422a1d30(VM_1422a1d30& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422a1d30(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a1d30
void FUN_1422a1d30(
    const void*,
    VM_1422a1d30& vm,
    const ThunkInfo_1422a1d30& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422a1d30(GetDef_1422a1d30()));
    UnboxArgV1_1422a1d30 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580e90.adj;
        DAT_146580e90.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422a1d30

// @f4 0x1422a1eb0
namespace f4m_1422a1eb0 {
struct AS3Value_1422a1eb0;

extern "C" {
void FUN_14207db50(const AS3Value_1422a1eb0* v);
void FUN_14207dae0(const AS3Value_1422a1eb0* v);
void FUN_1420c6b30(AS3Value_1422a1eb0* v);
void FUN_1420c6890(AS3Value_1422a1eb0* v);
const AS3Value_1422a1eb0& FUN_1420ae1d0();
}

struct VU_1422a1eb0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_1422a1eb0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422a1eb0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_1422a1eb0(const AS3Value_1422a1eb0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_1422a1eb0();
};

AS3Value_1422a1eb0::~AS3Value_1422a1eb0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422a1eb0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422a1eb0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422a1eb0 {
    void (*fn)(void*, AS3Value_1422a1eb0&, const AS3Value_1422a1eb0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422a1eb0 DAT_146580ea0;

static inline AS3Value_1422a1eb0 GetDef_1422a1eb0() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_1422a1eb0& PassRef_1422a1eb0(const AS3Value_1422a1eb0& v) {
    return v;
}

struct UnboxArgV0_1422a1eb0 {
    VM_1422a1eb0* vm;
    AS3Value_1422a1eb0* result;

    UnboxArgV0_1422a1eb0(VM_1422a1eb0& v, AS3Value_1422a1eb0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1422a1eb0 : public UnboxArgV0_1422a1eb0 {
    const AS3Value_1422a1eb0* v1;

    UnboxArgV1_1422a1eb0(VM_1422a1eb0& vm, AS3Value_1422a1eb0& r, uint32_t argc, const AS3Value_1422a1eb0* argv, const AS3Value_1422a1eb0& def)
        : UnboxArgV0_1422a1eb0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a1eb0
void FUN_1422a1eb0(
    const void*,
    VM_1422a1eb0& vm,
    const ThunkInfo_1422a1eb0& ti,
    AS3Value_1422a1eb0& result,
    uint32_t argc,
    const AS3Value_1422a1eb0* argv
) {
    void* obj = ti.obj;
    AS3Value_1422a1eb0 defVal(PassRef_1422a1eb0(GetDef_1422a1eb0()));
    UnboxArgV1_1422a1eb0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580ea0.adj;
        DAT_146580ea0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_1422a1eb0

// @f4 0x1422a1ff0
namespace f4m_1422a1ff0 {
struct AS3Value_1422a1ff0;

extern "C" {
void FUN_14207db50(const AS3Value_1422a1ff0* v);
void FUN_14207dae0(const AS3Value_1422a1ff0* v);
void FUN_1420c6b30(AS3Value_1422a1ff0* v);
void FUN_1420c6890(AS3Value_1422a1ff0* v);
const AS3Value_1422a1ff0& FUN_1420ae1d0();
}

struct VU_1422a1ff0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_1422a1ff0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422a1ff0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_1422a1ff0(const AS3Value_1422a1ff0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_1422a1ff0();
};

AS3Value_1422a1ff0::~AS3Value_1422a1ff0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422a1ff0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422a1ff0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422a1ff0 {
    void (*fn)(void*, AS3Value_1422a1ff0&, const AS3Value_1422a1ff0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422a1ff0 DAT_146580eb0;

static inline AS3Value_1422a1ff0 GetDef_1422a1ff0() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_1422a1ff0& PassRef_1422a1ff0(const AS3Value_1422a1ff0& v) {
    return v;
}

struct UnboxArgV0_1422a1ff0 {
    VM_1422a1ff0* vm;
    AS3Value_1422a1ff0* result;

    UnboxArgV0_1422a1ff0(VM_1422a1ff0& v, AS3Value_1422a1ff0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1422a1ff0 : public UnboxArgV0_1422a1ff0 {
    const AS3Value_1422a1ff0* v1;

    UnboxArgV1_1422a1ff0(VM_1422a1ff0& vm, AS3Value_1422a1ff0& r, uint32_t argc, const AS3Value_1422a1ff0* argv, const AS3Value_1422a1ff0& def)
        : UnboxArgV0_1422a1ff0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a1ff0
void FUN_1422a1ff0(
    const void*,
    VM_1422a1ff0& vm,
    const ThunkInfo_1422a1ff0& ti,
    AS3Value_1422a1ff0& result,
    uint32_t argc,
    const AS3Value_1422a1ff0* argv
) {
    void* obj = ti.obj;
    AS3Value_1422a1ff0 defVal(PassRef_1422a1ff0(GetDef_1422a1ff0()));
    UnboxArgV1_1422a1ff0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580eb0.adj;
        DAT_146580eb0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_1422a1ff0
