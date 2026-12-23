// src/f4staging/f4blk_141410000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141419010
namespace f4m_141419010 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141419010_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141419010_Holder {
    void* f00;
    _141419010_Ref* ref;
};

struct _141419010_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141419010_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_141419010_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141419010_Self {
    _141419010_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141419010_Ctx* ctx, _141419010_Target* tgt);
};

void __fastcall _141419010_Self::ApplyValue(void* key, _141419010_Ctx* ctx, _141419010_Target* tgt) {
    _141419010_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x7e, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141419010

// @f4 0x1414190e0
namespace f4m_1414190e0 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _1414190e0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1414190e0_Holder {
    void* f00;
    _1414190e0_Ref* ref;
};

struct _1414190e0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1414190e0_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_1414190e0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1414190e0_Self {
    _1414190e0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1414190e0_Ctx* ctx, _1414190e0_Target* tgt);
};

void __fastcall _1414190e0_Self::ApplyValue(void* key, _1414190e0_Ctx* ctx, _1414190e0_Target* tgt) {
    _1414190e0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x6a, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1414190e0

// @f4 0x1414191b0
namespace f4m_1414191b0 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _1414191b0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1414191b0_Holder {
    void* f00;
    _1414191b0_Ref* ref;
};

struct _1414191b0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1414191b0_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_1414191b0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1414191b0_Self {
    _1414191b0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1414191b0_Ctx* ctx, _1414191b0_Target* tgt);
};

void __fastcall _1414191b0_Self::ApplyValue(void* key, _1414191b0_Ctx* ctx, _1414191b0_Target* tgt) {
    _1414191b0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0xe, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1414191b0

// @f4 0x141419280
namespace f4m_141419280 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141419280_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141419280_Holder {
    void* f00;
    _141419280_Ref* ref;
};

struct _141419280_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141419280_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_141419280_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141419280_Self {
    _141419280_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141419280_Ctx* ctx, _141419280_Target* tgt);
};

void __fastcall _141419280_Self::ApplyValue(void* key, _141419280_Ctx* ctx, _141419280_Target* tgt) {
    _141419280_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x2f, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141419280

// @f4 0x141419350
namespace f4m_141419350 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141419350_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141419350_Holder {
    void* f00;
    _141419350_Ref* ref;
};

struct _141419350_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141419350_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_141419350_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141419350_Self {
    _141419350_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141419350_Ctx* ctx, _141419350_Target* tgt);
};

void __fastcall _141419350_Self::ApplyValue(void* key, _141419350_Ctx* ctx, _141419350_Target* tgt) {
    _141419350_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x3f, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141419350

// @f4 0x141419420
namespace f4m_141419420 {
struct ScriptValue;

// Intrusively counted object (NiRefObject): deleted through its virtual destructor on the last release.
class RefObject
{
public:
    virtual ~RefObject();

    volatile long refCount;  // 0x08
};

// Holder of a counted object, with the identifying data at 0x10.
class DataObject : public RefObject
{
public:
    uint8_t identity[0x10];  // 0x10
};

// Record the binding reads its object from.
struct BindingSource
{
    void* unk00;
    DataObject* object;  // 0x08
};

// Lookup table the value is fetched from.
class ValueTable
{
public:
    virtual ~ValueTable();
    virtual bool IsValidIndex(uint32_t index, ScriptValue* value);
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual ScriptValue* GetDefault();
    virtual ScriptValue* GetValue(uint32_t kind, void* key);
};

struct ValueSink;

// Resolver that maps identity data to an index and owns the value sink.
class ValueResolver
{
public:
    virtual ~ValueResolver();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual bool FindIndex(void* identity, uint32_t* index);
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual ValueSink* GetSink();
};

// Binding from a source record to a value.
struct ValueBinding
{
    BindingSource* source;

    void FUN_141419420(void* key, ValueTable* table, ValueResolver* resolver);
};

void FUN_1426e3bc0(ValueSink* sink, ValueBinding* binding, ScriptValue* value);

// Looks up the bound object's value and hands it to the resolver's sink when it is valid or the default.
void ValueBinding::FUN_141419420(void* key, ValueTable* table, ValueResolver* resolver)
{
    uint32_t index = 0;
    DataObject* object = 0;
    if (source->object)
    {
        object = source->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (resolver->FindIndex(object->identity, &index))
    {
        ScriptValue* value = table->GetValue(0x65, key);
        if (table->IsValidIndex(index, value) || value == table->GetDefault())
            FUN_1426e3bc0(resolver->GetSink(), this, value);
    }
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace f4m_141419420

// @f4 0x1414194f0
namespace f4m_1414194f0 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _1414194f0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1414194f0_Holder {
    void* f00;
    _1414194f0_Ref* ref;
};

struct _1414194f0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1414194f0_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_1414194f0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1414194f0_Self {
    _1414194f0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1414194f0_Ctx* ctx, _1414194f0_Target* tgt);
};

void __fastcall _1414194f0_Self::ApplyValue(void* key, _1414194f0_Ctx* ctx, _1414194f0_Target* tgt) {
    _1414194f0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x4a, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1414194f0

// @f4 0x1414195e0
namespace f4m_1414195e0 {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
} // namespace BSContainer

class TESActorBase;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    void* pVTable;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& ausUniqueID, unsigned int& auiContainerID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
};

// src: PC_PDB_2019 (BGSInventoryItem::Stack)
class InventoryStack
{
public:
    void* pVTable;
    unsigned int uiRefCount;
    InventoryStack* pNextStack;
    ExtraDataList* pExtra;
};

// Finds the original leveled base of the stack with a given unique ID.  src: reasoned (lambda in BGSTESObjectREFRBindings.cpp)
struct FindStackLevBaseFunctor
{
    BSContainer::ForEachResult FUN_1414195e0(const InventoryStack& arStack) const;

    unsigned short usUniqueID;
    TESForm*** pppBase;
    TESForm** ppItemObject;
};

// src: PC_PDB_2019 0x1414195e0
BSContainer::ForEachResult FindStackLevBaseFunctor::FUN_1414195e0(const InventoryStack& arStack) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    unsigned short usitemID = 0;
    unsigned int uicontainerID = 0;
    arStack.pExtra->GetUniqueID(usitemID, uicontainerID);
    if (usitemID == usUniqueID)
    {
        TESForm** ppItem = ppItemObject;
        TESForm*** ppBase = pppBase;
        **ppBase = reinterpret_cast<TESForm*>(arStack.pExtra->GetLevCreaOriginalBase());
        if (!**ppBase)
            **ppBase = *ppItem;
        eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace f4m_1414195e0

// @f4 0x141419690
namespace f4m_141419690 {
struct Source_141419690 {
    uint16_t unk00;
    uint8_t unk02[6];
    void* unk08;
    void* unk10;
};

struct Context_141419690 {
    uint8_t unk00[0x18];
    void* unk18;
};

void FUN_140097c20(void* obj, uint16_t* outWord, uint32_t* outDword);
void FUN_141408480(void* a, void* b, void* c);

int FUN_141419690(Source_141419690* source, Context_141419690* context)
{
    uint16_t word = 0;
    uint32_t dword = 0;
    int result = 1;
    FUN_140097c20(context->unk18, &word, &dword);

    if (word == source->unk00)
    {
        FUN_141408480(source->unk08, source->unk10, context);
        result = 0;
    }
    return result;
}
}   // namespace f4m_141419690

// @f4 0x141419960
namespace f4m_141419960 {
struct Form_141419960
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141419960
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141419960** form);

struct Functor_141419960
{
    const uint8_t* formType;
    Collector_141419960** collector;

    uint32_t operator()(Form_141419960** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141419960(Functor_141419960* self, Form_141419960** form)
{
    return (*self)(form);
}
}   // namespace f4m_141419960

// @f4 0x1414199c0
namespace f4m_1414199c0 {
struct Form_1414199c0 {
    uint8_t unk00[0x1a];         
    uint8_t formType;            
};

struct ValueSlot_1414199c0 {
    Form_1414199c0** target;     
};

struct ResultRef_1414199c0 {
    ValueSlot_1414199c0* slot;   
};

struct SearchContext_1414199c0 {
    uint16_t key;                
    uint16_t unk02;              
    uint32_t unk04;              
    ResultRef_1414199c0* result; 
};

struct ListNode_1414199c0 {
    uint64_t unk00;              
    uint64_t unk08;              
    ListNode_1414199c0* next;    
    void* object;                
};

struct ListOwner_1414199c0 {
    uint64_t unk00;              
    ListNode_1414199c0* head;    
};

void FUN_140097c20(void* object, uint16_t* keyOut, uint32_t* flagsOut);
Form_1414199c0* FUN_14008afa0(void* object);

static inline void queryOutputs_1414199c0(void* object, uint16_t* keyOut, uint32_t* flagsOut)
{
    *keyOut = 0;
    *flagsOut = 0;
    FUN_140097c20(object, keyOut, flagsOut);
}

int FUN_1414199c0(SearchContext_1414199c0* context, ListOwner_1414199c0* owner)
{
    const uint16_t key = context->key;
    ResultRef_1414199c0* result = context->result;
    ListNode_1414199c0* node = owner->head;
    int matched = 1;

    while (node != 0)
    {
        uint16_t keyOut;
        uint32_t flagsOut;
        queryOutputs_1414199c0(node->object, &keyOut, &flagsOut);
        matched = 1;
        if (keyOut == key)
        {
            ValueSlot_1414199c0* slot = result->slot;
            matched = 0;
            Form_1414199c0* form = FUN_14008afa0(node->object);
            if (form != 0 && form->formType == 0x2d)
                *slot->target = form;
        }
        node = node->next;
        if (matched == 1)
            continue;
        break;
    }
    return matched;
}
}   // namespace f4m_1414199c0

// @f4 0x141419a80
namespace f4m_141419a80 {
__int64 FUN_14008b090(__int64);
void FUN_140097c20(__int64, __int64, __int64);

int FUN_141419a80(__int64 a0, __int64 a1)
{
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned short v_lh0;
    int v_lh1;
    __int64 v1028;
    __int64 v1029;
    __int64 v1034;
    __int64 v1043;
    unsigned int v1044;
    v1007 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a0))));
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
    v1010 = (unsigned int)((int)1);
    v1011 = (unsigned int)((unsigned int)0);
    L141419aa4:;
    if (v1009 != (__int64)0) {
        v1012 = (__int64)(*(__int64*)((char*)(v1009) + 24));
        v1013 = (__int64)((__int64)&v_lh1);
        v1014 = (__int64)((__int64)&v_lh0);
        v_lh0 = (unsigned short)((unsigned short)(v1011));
        v_lh1 = (int)(v1011);
        FUN_140097c20((__int64)(v1012), (__int64)(v1014), (__int64)(v1013));
        v1010 = (unsigned int)((int)1);
        if (v_lh0 == (unsigned short)(v1007)) {
            v1028 = (__int64)(*(__int64*)((char*)(v1009) + 24));
            v1029 = (__int64)(*(__int64*)((char*)(v1008)));
            v1010 = (unsigned int)(v1011);
            v1034 = (__int64)FUN_14008b090((__int64)(v1028));
            v1043 = (__int64)(*(__int64*)((char*)(v1029)));
            *(__int64*)((char*)(v1043)) = (__int64)(v1034);
        }
        v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
        if (v1010 == (unsigned int)1) goto L141419aa4;
    }
    v1044 = (unsigned int)(v1010);
    return (int)((int)(v1044));
}
}   // namespace f4m_141419a80

// @f4 0x141419ba0
namespace f4m_141419ba0 {
struct Form_141419ba0
{
	char pad[0x1a];
	uint8_t type;           // 0x1a
};

struct Item_141419ba0
{
	char pad[0x18];
};

struct Node_141419ba0
{
	char pad00[0x10];
	Node_141419ba0* next;   // 0x10
	void* item;             // 0x18
};

struct List_141419ba0
{
	char pad00[8];
	Node_141419ba0* head;   // 0x08
};

struct Slot_141419ba0
{
	Form_141419ba0* form;
};

struct Capture_141419ba0
{
	uint16_t id;            // 0x00
	Slot_141419ba0*** out;  // 0x08

	int FUN_141419ba0(List_141419ba0* list);
};

void FUN_140097c20(void* item, uint16_t* id, uint32_t* extra);
Form_141419ba0* FUN_14008afa0(void* item);

int Capture_141419ba0::FUN_141419ba0(List_141419ba0* list)
{
	uint16_t wanted = id;
	Slot_141419ba0*** target = out;
	Node_141419ba0* node = list->head;
	int result = 1;
	do {
		if (!node)
			break;
		void* item = node->item;
		uint16_t found = 0;
		uint32_t extra = 0;
		FUN_140097c20(item, &found, &extra);
		result = 1;
		if (found == wanted) {
			Slot_141419ba0** slot = *target;
			result = 0;
			Form_141419ba0* form = FUN_14008afa0(node->item);
			if (form && form->type == 0xe)
				(*slot)->form = form;
		}
		node = node->next;
	} while (result == 1);
	return result;
}
}   // namespace f4m_141419ba0

// @f4 0x141419c60
namespace f4m_141419c60 {
struct Node_141419c60;

struct Holder_141419c60 {
    uint8_t* value;                       
};

struct Spec_141419c60 {
    uint16_t targetId;                    
    uint16_t unk02;                       
    uint32_t unk04;                       
    Holder_141419c60** holderSlot;        
};

struct Context_141419c60 {
    void* unk00;                          
    Node_141419c60* head;                 
};

struct Node_141419c60 {
    void* unk00;                          
    void* unk08;                          
    Node_141419c60* next;                 
    void* object;                         
};
void FUN_140097c20(void*,uint16_t*,uint32_t*);
int FUN_14008b0d0(void* object);

int FUN_141419c60(Spec_141419c60* spec, Context_141419c60* context)
{
    uint16_t targetId = spec->targetId;
    Holder_141419c60** holderSlot = spec->holderSlot;
    Node_141419c60* node = context->head;
    int status = 1;

    while (node != 0) {
        void* object = node->object;
        uint16_t foundId = 0;
        uint32_t foundData = 0;
        FUN_140097c20(object, &foundId, &foundData);
        status = 1;
        if (foundId == targetId) {
            Holder_141419c60* holder = *holderSlot;
            status = 0;
            *holder->value = FUN_14008b0d0(node->object);
        }
        node = node->next;
        if (status == 1)
            continue;
        break;
    }

    return status;
}
}   // namespace f4m_141419c60

// @f4 0x141419d80
namespace f4m_141419d80 {
struct ExtraDataList;
struct ItemForm;
struct InventoryStack {
    void* dispatch;
    uint32_t references;
    InventoryStack* next;
    ExtraDataList* extraData;
};

struct InventoryEntry {
    ItemForm* item;
    InventoryStack* firstStack;
};

struct StackResult {
    bool* isOwned;

    void Set(bool value) { *isOwned = value; }
};

void FUN_140097c20(ExtraDataList* list, uint16_t* uniqueId, uint32_t* baseId);
bool FUN_1400989a0(ExtraDataList* list);

struct StackVisitor {
    uint16_t wantedId;
    StackResult** result;

    uint32_t FUN_141419d80(const InventoryEntry* entry) const;
};

uint32_t StackVisitor::FUN_141419d80(const InventoryEntry* entry) const
{
    const uint16_t id = wantedId;
    StackResult** output = result;
    uint32_t status = 1;
    for (InventoryStack* stack = entry->firstStack; status == 1 && stack; stack = stack->next) {
        uint16_t uniqueId = 0;
        uint32_t baseId = 0;
        FUN_140097c20(stack->extraData, &uniqueId, &baseId);
        status = 1;
        if (uniqueId == id) {
            StackResult* destination = *output;
            status = 0;
            destination->Set(FUN_1400989a0(stack->extraData));
        }
    }
    return status;
}
}   // namespace f4m_141419d80

// @f4 0x141419e10
namespace f4m_141419e10 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141419e10_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141419e10_Holder {
    void* f00;
    _141419e10_Ref* ref;
};

struct _141419e10_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141419e10_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_141419e10_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141419e10_Self {
    _141419e10_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141419e10_Ctx* ctx, _141419e10_Target* tgt);
};

void __fastcall _141419e10_Self::ApplyValue(void* key, _141419e10_Ctx* ctx, _141419e10_Target* tgt) {
    _141419e10_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(5, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141419e10

// @f4 0x141419f00
namespace f4m_141419f00 {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct ExtraDataList;

struct TESObjectREFRBindingCapture
{
    uint16_t containerID;
    uint8_t pad02[6];
    TESForm*** output;
};

struct TESObjectREFRBindingEntry
{
    uint8_t pad00[0x18];
    ExtraDataList* extraData;
};

extern "C" void FUN_140097c20(ExtraDataList* extraData, uint16_t* uicontainerID, uint32_t* usitemID);
extern "C" TESForm* FUN_14008afa0(ExtraDataList* extraData);

// src: PC_PDB_2019 0x141419f00
int FUN_141419f00(TESObjectREFRBindingCapture* aStack, TESObjectREFRBindingEntry* obj)
{
    uint16_t uicontainerID = 0;
    uint32_t usitemID = 0;
    FUN_140097c20(obj->extraData, &uicontainerID, &usitemID);
    int result = 1;
    if (uicontainerID == aStack->containerID)
    {
        TESForm*** holder = *(TESForm****)aStack->output;
        TESForm* owner = FUN_14008afa0(obj->extraData);
        TESForm* checkedOwner = owner;
        if (checkedOwner != nullptr && checkedOwner->formType == 0x2d)
        {
            TESForm** target = *holder;
            *target = checkedOwner;
        }
        result = 0;
    }
    return result;
}
}   // namespace f4m_141419f00

// @f4 0x141419fb0
namespace f4m_141419fb0 {
void FUN_140097c20(__int64, __int64, __int64);
__int64 FUN_14008b090(__int64);

int FUN_141419fb0(__int64 a0, __int64 a1)
{
    unsigned int result;
    unsigned int zero;
    unsigned short usitemID;
    unsigned int uicontainerID;

    result = 1;
    zero = 0;
    usitemID = (unsigned short)zero;
    uicontainerID = zero;
    FUN_140097c20(*(__int64*)((uint8_t*)a1 + 0x18), (__int64)&usitemID, (__int64)&uicontainerID);
    result = 1;
    if (usitemID == *(unsigned short*)((uint8_t*)a0))
    {
        void** holder = *(void***)((uint8_t*)a0 + 8);
        void** inner = (void**)*holder;
        __int64 value = FUN_14008b090(*(__int64*)((uint8_t*)a1 + 0x18));
        *(__int64*)*inner = value;
        result = zero;
    }
    return (int)result;
}
}   // namespace f4m_141419fb0
