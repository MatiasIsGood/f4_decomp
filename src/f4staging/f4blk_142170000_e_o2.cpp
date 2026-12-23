// src/f4staging/f4blk_142170000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14217e320
namespace f4m_14217e320 {
// src: PC_PDB_2019 0x14217e320
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;
namespace Instances { namespace fl {
class Namespace
{
public:
    const ASString& GetUri() const { return Uri; }
    char pad[0x38];
    ASString Uri; // 0x38
};
} }

class Value
{
public:
    enum KindType { kNamespace = 11 };
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    Instances::fl::Namespace& AsNamespace() const { return *pNamespace; }
    void Assign(const ASString& v);
    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    Instances::fl::Namespace* pNamespace; // 0x10
    void* pad18;
};

class VM
{
public:
    enum ErrorID { eInvalidArgumentError = 1004 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace InstanceTraits { namespace fl {
class Namespace
{
public:
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void Namespace::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.GetKind() != Value::kNamespace)
    {
        vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));
        return;
    }
    result.Assign(_this.AsNamespace().GetUri());
}
} }

} } }
}   // namespace f4m_14217e320

// @f4 0x14217e580
namespace f4m_14217e580 {
// src: PC_PDB_2019 0x14217e580

struct Map_14217e580;
struct Value_14217e580;

void FUN_1421aca00(Value_14217e580* value);
Value_14217e580* FUN_1421ac390(Map_14217e580* map, uint32_t* key, uint64_t handle);
void FUN_1421abbe0(Value_14217e580** target, const void* tag, uint32_t mode);
void FUN_1421abb80(Value_14217e580** target, const Value_14217e580* source);

struct Manager_14217e580 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Release(void* object);
};

extern Manager_14217e580* DAT_146577eb0;

struct TaggedHandle_14217e580 {
    uint64_t handle;              
    long refCount;                
    uint32_t keyData;             
};

static inline TaggedHandle_14217e580* Untag_14217e580(uint64_t tagged)
{
    return reinterpret_cast<TaggedHandle_14217e580*>(tagged & ~3ull);
}

static inline void ReleaseHandle_14217e580(uint64_t tagged)
{
    TaggedHandle_14217e580* handle = Untag_14217e580(tagged);
    if (_InterlockedDecrement(&handle->refCount) == 0)
        DAT_146577eb0->Release(handle);
}

struct Value_14217e580 {
    void* data;                   
    Map_14217e580* map;           
    uint8_t unk10[8];             
    uint32_t refCount;            
    uint8_t pad1c[4];             
    uint32_t flag;                
};

static inline void ReleaseValue_14217e580(Value_14217e580* value)
{
    if (--value->refCount == 0)
        FUN_1421aca00(value);
}

struct Holder_14217e580 {
    uint64_t handle;              
};

Holder_14217e580* FUN_142122d60(Holder_14217e580* result, const void* data, uint32_t size);
Holder_14217e580* FUN_142122cc0(Holder_14217e580* result, const void* tag);
void FUN_142123c50(Holder_14217e580* first, Holder_14217e580* result, Holder_14217e580* second);

extern uint8_t DAT_142ec2a68;
extern uint8_t DAT_142decd28;

struct ChoiceOwner_14217e580 {
    uint8_t unk00[0x38];          
    Value_14217e580* value;       
};

struct Source_14217e580 {
    uint8_t unk00[0x40];          
    Value_14217e580* base;        
    ChoiceOwner_14217e580* choice; 
};

void FUN_14217e580(Source_14217e580* source, Value_14217e580** out)
{
    ChoiceOwner_14217e580* choice = source->choice;
    if (choice == 0)
    {
        Value_14217e580* base = source->base;
        void* baseData = base->data;
        uint32_t baseFlag = base->flag;
        Holder_14217e580 holder58;
        Holder_14217e580* h58 = FUN_142122d60(&holder58, baseData, baseFlag);
        Holder_14217e580 holder50;
        Holder_14217e580* h50 = FUN_142122cc0(&holder50, &DAT_142ec2a68);
        Holder_14217e580 holder40;
        FUN_142123c50(h50, &holder40, h58);

        ReleaseHandle_14217e580(holder50.handle);
        ReleaseHandle_14217e580(holder58.handle);

        TaggedHandle_14217e580* key = Untag_14217e580(holder40.handle);
        uint32_t* keyPtr = &key->keyData;
        uint64_t keyHandle = *(uint64_t*)((char*)keyPtr - 0xc) & 0x7fffffffffffffffull;
        Map_14217e580* targetMap = (*out)->map;
        Value_14217e580* found = FUN_1421ac390(targetMap, keyPtr, keyHandle);
        ++found->refCount;
        ReleaseValue_14217e580(*out);
        *out = found;
        ReleaseHandle_14217e580(holder40.handle);
        return;
    }

    Value_14217e580* selected = choice->value;
    if (selected->flag == 0)
    {
        Value_14217e580* base = source->base;
        ++base->refCount;
        ReleaseValue_14217e580(*out);
        *out = base;
        return;
    }

    ++selected->refCount;
    ReleaseValue_14217e580(*out);
    *out = selected;
    FUN_1421abbe0(out, &DAT_142decd28, 2);
    FUN_1421abb80(out, (const Value_14217e580 *)(&source->base));
}
}   // namespace f4m_14217e580

// @f4 0x14217e740
namespace f4m_14217e740 {
struct RefCounted_1421768b0;

struct LocalData_14217e740 {
    char* first;
    void* second;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct RefObject_14217e740 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Holder_14217e740 {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020;
    uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
    uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070;
    uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8; uint64_t unk0c0;
    uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8; uint64_t unk0e0; uint64_t unk0e8;
    uint64_t unk0f0; uint64_t unk0f8; uint64_t unk100; uint64_t unk108; uint64_t unk110;
    uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160;
    uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0;
    uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200;
    void* unk208;
};

struct SubObject_14217e740 {
    uint64_t unk00;
    uint64_t unk08;
    Holder_14217e740* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

struct Intermediate_14217e740 {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    SubObject_14217e740* unk80;
};

class Context_14217e740 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0(LocalData_14217e740* data, int mode);

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    Intermediate_14217e740* field28;
};

extern char DAT_142c4bb83[];

void FUN_142122f90(LocalData_14217e740* data, void* source);
void FUN_142123710(LocalData_14217e740* data);
RefObject_14217e740* FUN_1421ac390(void* factory, char* name, void* tag);
void FUN_1421aca00(RefCounted_1421768b0*);

static inline void ReleaseRef14217e740_14217e740(RefObject_14217e740* object)
{
    if (--object->refCount == 0)
        FUN_1421aca00((RefCounted_1421768b0*)object);
}

void FUN_14217e740(Context_14217e740* context, RefObject_14217e740** outSlot)
{
    Intermediate_14217e740* intermediate = context->field28;
    SubObject_14217e740* sub = intermediate->unk80;

    LocalData_14217e740 local;
    FUN_142122f90(&local, sub->unk30);
    context->unkc0(&local, 0);

    char* name = local.first ? local.first : DAT_142c4bb83;
    void* tag = local.second;
    void* factory = sub->unk10->unk208;

    RefObject_14217e740* result = FUN_1421ac390(factory, name, tag);
    result->refCount += 2;

    ReleaseRef14217e740_14217e740(*outSlot);
    *outSlot = result;
    ReleaseRef14217e740_14217e740(result);

    FUN_142123710(&local);
}
}   // namespace f4m_14217e740

// @f4 0x14217edb0
namespace f4m_14217edb0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ASStringNode
{
    char  pad[0x18];
    int   RefCount;
    char  tail[0x28];
    void  FUN_1421aca00();
};

struct ASString
{
    ASStringNode* pNode;
};

struct CheckResult
{
    char Status;
};

struct Value
{
    char data[0x20];
};

struct StringManager
{
    char  pad[0x208];
    char* strBase;
};

struct VM
{
    char           pad[0x10];
    StringManager* sm;
    char           tail[0x2d0];
};

union TempSlot
{
    CheckResult   check;
    ASStringNode* node;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" {
CheckResult*  FUN_142087920(const Value* self, CheckResult* out, ASString* str);
ASStringNode* FUN_1421acd00(ASString* str);
void          FUN_1420810c0(Value* self, ASStringNode** str);
}

void FUN_14217edb0(void* ti, VM& vm, const Value& self, Value& result,
                    unsigned int argc, const Value* argv)
{
    TempSlot slot;
    ASString thisStr;

    thisStr.pNode = reinterpret_cast<ASStringNode*>(vm.sm->strBase + 0x40);
    ++thisStr.pNode->RefCount;

    CheckResult* cr = FUN_142087920(&self, &slot.check, &thisStr);
    if (cr->Status != 0)
    {
        slot.node = FUN_1421acd00(&thisStr);
        ++slot.node->RefCount;
        FUN_1420810c0(&result, &slot.node);
        ASStringNode* upperNode = slot.node;
        if (--upperNode->RefCount == 0)
            upperNode->FUN_1421aca00();
    }
    ASStringNode* lastNode = thisStr.pNode;
    if (--lastNode->RefCount == 0)
        lastNode->FUN_1421aca00();
}
}   // namespace f4m_14217edb0
