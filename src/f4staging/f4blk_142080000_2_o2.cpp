// src/f4staging/f4blk_142080000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420823f0
namespace f4m_1420823f0 {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle14257bd20 {
public:
    void FUN_1420823f0(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle14257bd20::FUN_1420823f0(void* object) {
    unk18 = object;
}
}   // namespace f4m_1420823f0

// @f4 0x142082400
namespace f4m_142082400 {
void FUN_142082400(uint32_t *argument1,uint32_t argument2,int argument3)
{
  *argument1 = *argument1 & 0x3ff;
  *argument1 = *argument1 | (((argument3 << 5) | argument2 & 0x1f) << 10);
  return;
}
}   // namespace f4m_142082400

// @f4 0x142082420
namespace f4m_142082420 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t count);

namespace Scaleform {
class MemoryHeap;
}
extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class MemoryHeap {
public:
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};

namespace GFx {

class EventId {
public:
    unsigned long Id;
    unsigned long WcharCode;
    unsigned long KeyCode;
    unsigned char AsciiCode;
    unsigned char pad0d[3];
    unsigned char RollOverCnt;
    char ControllerIndex;
    unsigned char KeysState;
    char MouseWheelDelta;
};

class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_events {

class EventDispatcher {
public:
    bool Dispatch(const Scaleform::GFx::EventId& id, Scaleform::GFx::DisplayObject* target);
};

} // namespace fl_events

namespace fl_sensors {

class Geolocation : public fl_events::EventDispatcher {};

} // namespace fl_sensors
} // namespace Instances

class MovieRoot {
public:
    struct GeolocationArrayData {
        Instances::fl_sensors::Geolocation** Data;
        size_t Size;
        size_t Capacity;

        void RemoveAt(size_t index) {
            if (Size == 1) {
                if ((Capacity & ~size_t(1)) > 0) {
                    if (Data) {
                        DAT_146577eb0->Free(Data);
                        Data = nullptr;
                    }
                    Capacity = 0;
                }
                Size = 0;
            } else {
                FUN_142936d6e(Data + index, Data + index + 1, (Size - index - 1) * sizeof(void*));
                --Size;
            }
        }
    };

    uint8_t pad0[0x480];
    GeolocationArrayData* GeolocationArray;

    virtual void BroadcastGeolocationStatusEvent(const Scaleform::GFx::EventId* id);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x142082420
void Scaleform::GFx::AS3::MovieRoot::BroadcastGeolocationStatusEvent(
    const Scaleform::GFx::EventId* id) {
    if (!GeolocationArray) {
        return;
    }

    for (intptr_t i = static_cast<intptr_t>(GeolocationArray->Size) - 1; i >= 0; --i) {
        if (!GeolocationArray->Data[i]) {
            GeolocationArray->RemoveAt(static_cast<size_t>(i));
        } else {
            GeolocationArray->Data[i]->Dispatch(*id, nullptr);
        }
    }
}
}   // namespace f4m_142082420

// @f4 0x142082530
namespace f4m_142082530 {
// src: PC_PDB_2019 0x142082530
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc {
namespace Code {
enum OpCode { op_newobject = 0x55 };

// Stack effect of each opcode (two bytes per opcode).
struct OpCodeInfo
{
    unsigned char           : 5;
    unsigned char pop       : 2;
    unsigned char           : 1;
    unsigned char push      : 2;
    unsigned char arg_count : 1;
    unsigned char multiname : 1;
    unsigned char           : 4;
};
} // namespace Code

// Multiname kinds whose namespace and/or name live on the operand stack.
enum MultinameKind
{
    MN_RTQName = 1, MN_RTQNameL = 5, MN_RTQNameA = 6,
    MN_MultinameL = 9, MN_RTQNameLA = 13, MN_MultinameLA = 14
};

struct Multiname
{
    int pad_0[3];
    MultinameKind Kind;
};

struct ConstPool
{
    char pad_0[0xb0];
    const Multiname* Multinames;
};
} // namespace Abc

struct VMAbcFile
{
    char pad_0[0x98];
    const Abc::ConstPool* ConstPool;
};

struct CallFrame
{
    char pad_0[0x28];
    VMAbcFile* pFile;
};

struct MethodInfo
{
    unsigned __int64 MaxStackSize;
};

namespace TR {
struct Block
{
    char pad_0[0x28];
    unsigned __int64 StackSize;
};
}

}}} // namespace Scaleform::GFx::AS3

extern const Scaleform::GFx::AS3::Abc::Code::OpCodeInfo DAT_142ec3b20[];

namespace Scaleform { namespace GFx { namespace AS3 {

class Tracer
{
public:
    void CalcOpStackSize(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2);

    void* vtable_FlashUI;
    void* FlashUI_data;
    bool Done;
    void* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
    unsigned __int64 CurrOffset;
    unsigned __int64 BCode[2];
    const unsigned char* pCode;
    unsigned __int64 CodeEnd;
    unsigned __int64 PrintOffset;
    TR::Block* CurrBlock;
};

void Tracer::CalcOpStackSize(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2)
{
    const Abc::Code::OpCodeInfo& info = DAT_142ec3b20[opcode];
    int stack = -(int)info.pop;

    if (info.multiname)
    {
        switch (CF.pFile->ConstPool->Multinames[arg1].Kind)
        {
        case Abc::MN_RTQNameL:
        case Abc::MN_RTQNameLA:
            stack -= 2;
            break;
        case Abc::MN_RTQName:
        case Abc::MN_RTQNameA:
        case Abc::MN_MultinameL:
        case Abc::MN_MultinameLA:
            --stack;
            break;
        default:
            break;
        }
    }

    if (info.arg_count)
    {
        if (opcode == Abc::Code::op_newobject)
            stack -= (int)arg2 * 2;
        else
            stack -= (int)arg2;
    }

    TR::Block& block = *CurrBlock;
    block.StackSize += stack + info.push;
    MI.MaxStackSize = (block.StackSize < MI.MaxStackSize) ? MI.MaxStackSize : block.StackSize;
}

}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_142082530

// @f4 0x142082860
namespace f4m_142082860 {
struct Target_142082860 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual bool unk58(void* value) = 0;

    uint8_t unk08Pad[0x78];
    void* unk80;
};

struct Owner_142082860 {
    uint8_t unk00[0x28];
    Target_142082860* target;
};

struct Counted_142082860 {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Message_142082860 {
    uint8_t unk00[8];
    Counted_142082860* counted;
};

extern uint8_t DAT_142ebdf70;
extern uint8_t DAT_142ebd7c0;

extern "C" void* FUN_14205fb80(Message_142082860* message, uint32_t code, void* target);
extern "C" void FUN_1420d8400(void* target, void* result, const void* name);
extern "C" void FUN_1421aca00(Counted_142082860* counted);

void FUN_142082860(Owner_142082860* owner, void* arg2, void* arg3, int mode, void* value)
{
    Message_142082860 message;
    void* object;
    void* result;
    const void* name;

    if (mode == 1)
    {
        if (owner->target->unk58(value))
            return;
        object = owner->target->unk80;
        result = FUN_14205fb80(&message, 0x40a, object);
        name = &DAT_142ebdf70;
    }
    else
    {
        object = owner->target->unk80;
        result = FUN_14205fb80(&message, 0x458, object);
        name = &DAT_142ebd7c0;
    }

    FUN_1420d8400(object, result, name);

    Counted_142082860* counted = message.counted;
    if (--counted->refCount == 0)
        FUN_1421aca00(counted);
}
}   // namespace f4m_142082860

// @f4 0x1420828f0
namespace f4m_1420828f0 {
// src: PC_PDB_2019 0x1420828f0
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

// The class object of the AS3 runtime. Only the virtual table positions the
// construct entry needs are modelled.
class ClassCallConstruct
{
public:
    virtual void Call(Value const& callThis, Value& result, unsigned int argc,
                      Value const* const argv);
    virtual void Entry1();
    virtual void Entry2();
    virtual void Entry3();
    virtual void Entry4();
    virtual void Entry5();
    virtual void Entry6();
    virtual void Entry7();
    virtual void Entry8();
    virtual void Entry9();
    virtual void Entry10();
    virtual void Entry11();
    virtual void CallConstructEntry(Value& result, unsigned int argc, Value const* const argv, char isConstruct);

private:
    unsigned char unknown_00[0x50]; // 0x00: class state
};

// Constructs an instance: the result slot and the argument list are handed to
// the construct entry.
void ClassCallConstruct::Call(Value const& callThis, Value& result, unsigned int argc,
                              Value const* const argv)
{
    CallConstructEntry(result, argc, argv, 0);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420828f0

// @f4 0x142082910
namespace f4m_142082910 {
// Empty stub: returns immediately without touching any state.
void FUN_142082910() {
}
}   // namespace f4m_142082910

// @f4 0x142082ac0
namespace f4m_142082ac0 {
struct Node_142082ac0
{
    Node_142082ac0* unk00;              
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    Node_142082ac0* unk20;              
    Node_142082ac0* unk28;              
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
    uint64_t value;                     
    uint64_t unkd0;                     
    uint64_t unkd8;                     
    uint64_t unke0;                     
    uint64_t unke8;                     
    uint64_t unkf0;                     
    uint64_t unkf8;                     
    uint64_t unk100;                    
    uint64_t unk108;                    
    uint64_t unk110;                    
    uint64_t unk118;                    
    uint64_t unk120;                    
    uint64_t unk128;                    
    uint64_t unk130;                    
    uint64_t unk138;                    
    uint64_t unk140;                    
    uint64_t unk148;                    
    uint64_t unk150;                    
    uint64_t unk158;                    
    uint64_t unk160;                    
    uint64_t unk168;                    
    uint64_t unk170;                    
    uint64_t unk178;                    
    uint64_t unk180;                    
    uint64_t unk188;                    
    uint64_t unk190;                    
    uint64_t unk198;                    
    uint64_t unk1a0;                    
    uint64_t unk1a8;                    
    uint64_t unk1b0;                    
    uint64_t unk1b8;                    
    uint64_t unk1c0;                    
    uint64_t unk1c8;                    
    uint64_t unk1d0;                    
    uint64_t unk1d8;                    
    uint64_t unk1e0;                    
    uint64_t unk1e8;                    
    Node_142082ac0* unk1f0;             
    Node_142082ac0* unk1f8;             
    Node_142082ac0* unk200;             
    Node_142082ac0* unk208;             
};

int FUN_142082ac0(Node_142082ac0* root, uint64_t key)
{
    Node_142082ac0* first = root->unk00;
    Node_142082ac0* second = first->unk20;
    Node_142082ac0* third = second->unk28;
    Node_142082ac0* fourth = third->unk28;

    int matched;
    if (key == fourth->unk200->value ||
        key == fourth->unk208->value ||
        key == fourth->unk1f8->value ||
        key == fourth->unk1f0->value)
        matched = 1;
    else
        matched = 0;

    return (uint8_t)matched ? 0 : 2;
}
}   // namespace f4m_142082ac0

// @f4 0x142082b30
namespace f4m_142082b30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Traits {
public:
    char pad00[0x70];
    struct {
        unsigned __int64 b0 : 5;
        unsigned __int64 IsClass : 1;
    } Flags;

    bool IsClassTraits() const { return Flags.IsClass != 0; }
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kClass = 8,
        kFunction = 9
    };

    enum TraceNullType {
        kNotNull = 0,
        kNull = 1,
        kCanBeNull = 2
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    Traits* VTraits;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
};

class VM {
public:
    char pad00[0x1D0];
    Traits* pTraitsA; // +0x1D0
    Traits* pTraitsB; // +0x1D8
    char pad1E0[0x90];
    Traits* pTraitsUndefined; // +0x270

    Traits& GetValueTraits(const Value& v) const;
};

struct VMHolder2 {
    char pad00[0x28];
    VM* pVM;
};

struct VMHolder1 {
    char pad00[0x28];
    VMHolder2* pH2;
};

class Tracer {
public:
    char pad00[0x20];
    VMHolder1* pH1; // +0x20

    VM* GetVM() const { return pH1->pH2->pVM; }

    Traits* GetTraits(const Value& v) const {
        Traits* tr;
        switch (v.GetKind()) {
        case Value::kUndefined:
            tr = GetVM()->pTraitsUndefined;
            break;
        case Value::kClass:
            tr = v.VTraits;
            break;
        case Value::kFunction:
            tr = v.VTraits;
            break;
        default:
            tr = &GetVM()->GetValueTraits(v);
            break;
        }
        if (tr) {
            VM* vm = GetVM();
            if (tr == vm->pTraitsA)
                return vm->pTraitsB;
        }
        return tr;
    }

    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;
    Value::TraceNullType CanBeNull_142082b30(const Value& v) const;
};

Value::TraceNullType Tracer::CanBeNull_142082b30(const Value& v) const {
    const Traits* tr;
    switch (v.GetKind()) {
    case Value::kUndefined:
        tr = GetVM()->pTraitsUndefined;
        break;
    case Value::kClass:
        tr = v.VTraits;
        break;
    case Value::kFunction:
        tr = v.VTraits;
        break;
    default:
        tr = &GetVM()->GetValueTraits(v);
        break;
    }
    if (tr) {
        VM* vm = GetVM();
        if (tr == vm->pTraitsA)
            tr = vm->pTraitsB;
    }
    if (!tr)
        return Value::kCanBeNull;
    if (tr->IsClassTraits())
        return Value::kNotNull;
    return CanBeNull(*static_cast<const InstanceTraits::Traits*>(tr));
}

}
}
}
}   // namespace f4m_142082b30

// @f4 0x142082bd0
namespace f4m_142082bd0 {
struct Ref;

// src: reasoned name
struct Slot {
    char unknown000[0xc8];
    Ref* ref;
};

// src: reasoned name
struct Holder {
    char unknown000[0x1f0];
    Slot* slot1f0;
    Slot* slot1f8;
    Slot* slot200;
    Slot* slot208;
};

// src: reasoned name
inline bool HasRef(Holder* holder, Ref* ref)
{
    return ref == holder->slot200->ref || ref == holder->slot208->ref
        || ref == holder->slot1f8->ref || ref == holder->slot1f0->ref;
}

// src: reasoned name
struct Inner {
    char unknown000[0x28];
    Holder* holder;
};

// src: reasoned name
struct Middle {
    char unknown000[0x28];
    Inner* inner;
};

// src: reasoned name
struct Object {
    char unknown000[0x20];
    Middle* middle;
};

// Returns 0 when the ref sits in one of the holder's four slots, else 2.
int32_t FUN_142082bd0(Object* object, Ref* ref)
{
    return HasRef(object->middle->inner->holder, ref) ? 0 : 2;
}
}   // namespace f4m_142082bd0

// @f4 0x142082c40
namespace f4m_142082c40 {
void FUN_142082c40(int64_t argument1,int64_t argument2)
{
  if (((*(int64_t *)(argument1 + 0x28) != 0) &&
      (*(int64_t *)(argument1 + 0x28) == *(int64_t *)(argument2 + 0x28))) ||
     ((*(int64_t *)(argument1 + 0x30) != 0 &&
      (*(int64_t *)(argument1 + 0x30) == *(int64_t *)(argument2 + 0x30))))) {
    *(uint8_t *)(argument1 + 0x25) = 1;
  }
  return;
}
}   // namespace f4m_142082c40

// @f4 0x142082ed0
namespace f4m_142082ed0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_142082ed0()
{
    return 1;
}
}   // namespace f4m_142082ed0

// @f4 0x142082ee0
namespace f4m_142082ee0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142082ee0();
};

int BGSActionData::FUN_142082ee0() {
    return 0;
}
}   // namespace f4m_142082ee0

// @f4 0x142082ef0
namespace f4m_142082ef0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct State
{
    uint8_t pad00[0x18];
    unsigned char flag;
};

struct StateBag
{
    virtual void* Unknown0();
    virtual void* Unknown1();
    virtual void* Unknown2();
    virtual State* GetStateAddRef(unsigned int index);
};

struct MovieImplBase
{
    virtual void* Unknown();
    uint8_t pad08[8];
};

struct Heap
{
    virtual void* Unknown0();
    virtual void* Unknown1();
    virtual void* Unknown2();
    virtual void* Unknown3();
    virtual void* Unknown4();
    virtual void* Unknown5();
    virtual void* Unknown6();
    virtual void* Unknown7();
    virtual void* Unknown8();
    virtual void* Unknown9();
    virtual void* Alloc_2(unsigned int size, void* hint);
};

struct MovieImpl : MovieImplBase, StateBag
{
    uint8_t pad18[0x28];
    Heap* pHeap;
};

struct MemContext
{
    uint8_t pad00[0x20];
    void* asgc;
};

struct ASVM
{
    virtual void Destroy(unsigned int flags);
};

struct FlashUI
{
    uint8_t pad00[8];
};

struct BuiltinsMgr
{
    uint8_t pad00[8];
};

struct MovieRoot
{
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
    uint8_t pad18[0x10];
    FlashUI flashUI;
    unsigned int state;
    unsigned char needToCheck;
    uint8_t pad35[0xb];
    MemContext* memContext;
    ASVM* pAvm;
    unsigned char owner;
    uint8_t pad51[0x10f];
    BuiltinsMgr builtins;

    bool CheckAvm();
};

struct SelfHolder
{
    MovieRoot* root;
};

struct NextHolder
{
    ASVM* vm;
};

struct AllocHolder
{
    void* mem;
};

struct AddrPair
{
    void* flash;
    void* builtins;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void FUN_14210ec90(void* obj);
void* FUN_14205de40(void* allocation, void* root, void* flashUI, void* builtins, void* asgc);
void FUN_142093ff0(void* vm, unsigned int code);

// src: PC_PDB_2019 0x142082ef0
bool Scaleform::GFx::AS3::MovieRoot::CheckAvm()
{
    SelfHolder self;
    self.root = this;
    NextHolder holder;

    if (self.root->pAvm == nullptr)
    {
        State* addedState = self.root->pMovieImpl->GetStateAddRef(3);
        if (addedState != nullptr)
        {
            FUN_14210ec90(addedState);
            self.root->needToCheck = (addedState->flag & 1) != 0;
        }
        else
        {
            self.root->needToCheck = false;
        }

        self.root->state = 3;

        AllocHolder alloc;
        alloc.mem = self.root->pMovieImpl->pHeap->Alloc_2(0x3c8, nullptr);
        if (alloc.mem != nullptr)
        {
            AddrPair pair;
            pair.flash = &self.root->flashUI;
            pair.builtins = &self.root->builtins;
            holder.vm = (ASVM*)FUN_14205de40(alloc.mem, self.root, pair.flash, pair.builtins, self.root->memContext->asgc);
        }
        else
            holder.vm = nullptr;

        ASVM* previous = self.root->pAvm;
        if (previous != holder.vm)
        {
            if (previous != nullptr && self.root->owner)
            {
                self.root->owner = false;
                previous->Destroy(1);
            }
            self.root->pAvm = holder.vm;
        }
        self.root->owner = holder.vm != nullptr;
        FUN_142093ff0(self.root->pAvm, 1);
    }
    return self.root->pAvm != nullptr;
}
}   // namespace f4m_142082ef0

// @f4 0x142082fe0
namespace f4m_142082fe0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142082fe0()
{
    return false;
}
}   // namespace f4m_142082fe0

// @f4 0x142082ff0
namespace f4m_142082ff0 {
// Empty stub: returns immediately without touching any state.
void FUN_142082ff0() {
}
}   // namespace f4m_142082ff0
