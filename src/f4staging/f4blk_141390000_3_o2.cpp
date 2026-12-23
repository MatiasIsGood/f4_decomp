// src/f4staging/f4blk_141390000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BaseFormComponent.h"
#include <type_traits>

// @f4 0x141393000
namespace f4m_141393000 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    char GetQuickkeyIndex() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when an extra data list holds it.
struct QuickkeyMatcher
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra) const
    {
        if (arExtra.GetQuickkeyIndex() == rcQuickkeyIndex)
            rcQuickkeyIndex = -1;
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// The user lambda: clears the quick key index once a stack of the item holds it.
struct QuickkeyInUseLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const QuickkeyMatcher kMatcher = { rcQuickkeyIndex };
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = kMatcher(*pStack->spExtra);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// The lambda of TESContainer::ForEachContainerObject used in BGSActorBindings.cpp: loads a base container entry into
// the scratch item and hands it to the user lambda.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult FUN_141393000(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    const QuickkeyInUseLambda& rFunctor;
};

// src: PC_PDB_2019 0x141393000
BSContainer::ForEachResult ContainerObjectLambda::FUN_141393000(const ContainerObject* apObject) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apObject)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apObject->uiCount;
        rItem.pObject = apObject->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        eResult = rFunctor(rScratchItem);
    }
    return eResult;
}
}   // namespace f4m_141393000

// @f4 0x1413930a0
namespace f4m_1413930a0 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _1413930a0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1413930a0_Holder {
    void* f00;
    _1413930a0_Ref* ref;
};

struct _1413930a0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1413930a0_Target {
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
        typedef void* (__fastcall *Fn)(_1413930a0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1413930a0_Self {
    _1413930a0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1413930a0_Ctx* ctx, _1413930a0_Target* tgt);
};

void __fastcall _1413930a0_Self::ApplyValue(void* key, _1413930a0_Ctx* ctx, _1413930a0_Target* tgt) {
    _1413930a0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x19, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1413930a0

// @f4 0x141393170
namespace f4m_141393170 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_141393170(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_141393170

// @f4 0x141393240
namespace f4m_141393240 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141393240_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141393240_Holder {
    void* f00;
    _141393240_Ref* ref;
};

struct _141393240_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141393240_Target {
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
        typedef void* (__fastcall *Fn)(_141393240_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141393240_Self {
    _141393240_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141393240_Ctx* ctx, _141393240_Target* tgt);
};

void __fastcall _141393240_Self::ApplyValue(void* key, _141393240_Ctx* ctx, _141393240_Target* tgt) {
    _141393240_Ref* sp = 0;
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
}   // namespace f4m_141393240

// @f4 0x141393310
namespace f4m_141393310 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void FUN_1426e3bc0(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void FUN_141393310(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            FUN_1426e3bc0(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_141393310

// @f4 0x1413933e0
namespace f4m_1413933e0 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _1413933e0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1413933e0_Holder {
    void* f00;
    _1413933e0_Ref* ref;
};

struct _1413933e0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1413933e0_Target {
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
        typedef void* (__fastcall *Fn)(_1413933e0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1413933e0_Self {
    _1413933e0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1413933e0_Ctx* ctx, _1413933e0_Target* tgt);
};

void __fastcall _1413933e0_Self::ApplyValue(void* key, _1413933e0_Ctx* ctx, _1413933e0_Target* tgt) {
    _1413933e0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x52, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1413933e0

// @f4 0x1413934b0
namespace f4m_1413934b0 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void FUN_1426e3bc0(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void FUN_1413934b0(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x2b, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            FUN_1426e3bc0(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1413934b0

// @f4 0x141393580
namespace f4m_141393580 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141393580_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141393580_Holder {
    void* f00;
    _141393580_Ref* ref;
};

struct _141393580_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141393580_Target {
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
        typedef void* (__fastcall *Fn)(_141393580_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141393580_Self {
    _141393580_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141393580_Ctx* ctx, _141393580_Target* tgt);
};

void __fastcall _141393580_Self::ApplyValue(void* key, _141393580_Ctx* ctx, _141393580_Target* tgt) {
    _141393580_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x1d, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141393580

// @f4 0x141393650
namespace f4m_141393650 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141393650_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141393650_Holder {
    void* f00;
    _141393650_Ref* ref;
};

struct _141393650_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141393650_Target {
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
        typedef void* (__fastcall *Fn)(_141393650_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141393650_Self {
    _141393650_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141393650_Ctx* ctx, _141393650_Target* tgt);
};

void __fastcall _141393650_Self::ApplyValue(void* key, _141393650_Ctx* ctx, _141393650_Target* tgt) {
    _141393650_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x2d, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141393650

// @f4 0x141393720
namespace f4m_141393720 {
extern "C" void __fastcall FUN_1426e3bc0(void* target, void* src, void* val);

struct _141393720_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _141393720_Holder {
    void* f00;
    _141393720_Ref* ref;
};

struct _141393720_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _141393720_Target {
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
        typedef void* (__fastcall *Fn)(_141393720_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _141393720_Self {
    _141393720_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _141393720_Ctx* ctx, _141393720_Target* tgt);
};

void __fastcall _141393720_Self::ApplyValue(void* key, _141393720_Ctx* ctx, _141393720_Target* tgt) {
    _141393720_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x11, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            FUN_1426e3bc0(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_141393720

// @f4 0x141393850
namespace f4m_141393850 {
struct Form_141393850
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141393850
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141393850** form);

struct Functor_141393850
{
    const uint8_t* formType;
    Collector_141393850** collector;

    uint32_t operator()(Form_141393850** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141393850(Functor_141393850* self, Form_141393850** form)
{
    return (*self)(form);
}
}   // namespace f4m_141393850

// @f4 0x1413938e0
namespace f4m_1413938e0 {
// Each element is tested against two values carried by the caller's context.
int FUN_141393a70(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1413938e0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_141393a70(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1413938e0

// @f4 0x141393960
namespace f4m_141393960 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    char GetQuickkeyIndex() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when one stack of the item uses it.
struct ClearUsedQuickkeyFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.spExtra->GetQuickkeyIndex() == rcIndex)
            rcIndex = -1;
        return rcIndex == -1 ? BSContainer::Stop : BSContainer::Continue;
    }

    char& rcIndex;
};

// The lambda in BGSActorBindings.cpp that checks whether a quick key is free (it clears the index when a stack uses it).
class lambda_8d3d776e83064d999a207615cffbdb36
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const ClearUsedQuickkeyFunctor kStackFunctor = { rcQuickkeyIndex };
        arItem.ForEachStack(kStackFunctor);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x141393960
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_8d3d776e83064d999a207615cffbdb36>(
    const lambda_8d3d776e83064d999a207615cffbdb36& functor) const;
}   // namespace f4m_141393960

// @f4 0x141393a20
namespace f4m_141393a20 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141393a20 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock141393a20* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock141393a20* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141393a20 {
    explicit ReadLockGuard141393a20(ReadWriteLock141393a20* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard141393a20() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock141393a20* lock;
};

struct Collection141393a20 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141393a20 lock;  // 78

    void FUN_141393a20(void* argument);
};
// Work on the items with `argument`.
void FUN_141393960(void* items, void* argument) throw();

// Run FUN_141393960 on the items under the read lock.
void Collection141393a20::FUN_141393a20(void* argument)
{
    ReadLockGuard141393a20 guard(&lock);
    FUN_141393960(items, argument);
}
}   // namespace f4m_141393a20

// @f4 0x141393a70
namespace f4m_141393a70 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_141393a70(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_141393a70(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141393a70

// @f4 0x141393b40
namespace f4m_141393b40 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    char GetQuickkeyIndex() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when an extra data list holds it.
struct QuickkeyMatcher
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra) const
    {
        if (arExtra.GetQuickkeyIndex() == rcQuickkeyIndex)
            rcQuickkeyIndex = -1;
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// The user lambda: clears the quick key index once a stack of the item holds it.
struct QuickkeyInUseLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const QuickkeyMatcher kMatcher = { rcQuickkeyIndex };
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = kMatcher(*pStack->spExtra);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the user lambda.
class lambda_16c8da74ebde66f40ec5bf77190664d2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const QuickkeyInUseLambda& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x141393b40
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_16c8da74ebde66f40ec5bf77190664d2>(const lambda_16c8da74ebde66f40ec5bf77190664d2& arFunc);
}   // namespace f4m_141393b40

// @f4 0x141393c30
namespace f4m_141393c30 {
class Actor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual bool Check170();
};

extern "C" bool FUN_1403fb100(void* a, Actor* b, int c);

struct Ctx {
    void** first;
    uint8_t* flag;
};

class ActorArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Actor** begin() const { return empty() ? 0 : static_cast<Actor**>(data); }
    Actor** end() const { return empty() ? 0 : static_cast<Actor**>(data) + size; }
};

class Holder {
public:
    void Visit(Ctx* ctx);

    uint8_t pad[0x20];
    ActorArray actors;
};

void Holder::Visit(Ctx* ctx)
{
    for (Actor* actor : actors) {
        if (actor->Check170()) {
            if (FUN_1403fb100(*(void**)ctx->first, actor, 0)) {
                *ctx->flag = 1;
                break;
            }
        }
    }
}
}   // namespace f4m_141393c30

// @f4 0x141393cc0
namespace f4m_141393cc0 {
struct InventoryTemplate;
struct InventoryVisitor;
struct InventoryScratch;
struct InventoryItem;

struct InventoryEntries {
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
    uint32_t flags;
    float cachedWeight;
    uint32_t ownerHandle;
};

struct InventoryReadLock {
    uint64_t packedState;
};

struct InventoryCache {
    std::aligned_storage<0x58, 8>::type eventState;
    InventoryEntries entries;
    InventoryReadLock lock;
};

struct ObjectReference {
    std::aligned_storage<0xf8, 8>::type referenceState;
    InventoryCache* inventory;
    void FUN_141393cc0(InventoryVisitor* visitor, bool cachedOnly);
};

struct TemplateVisitor {
    InventoryScratch* scratch;
    InventoryVisitor* visitor;
};

InventoryTemplate* FUN_1404011f0(ObjectReference* object);
InventoryScratch* FUN_1401a5f80();
void FUN_141393960(InventoryEntries* entries, InventoryVisitor* visitor);
void FUN_141393b40(InventoryTemplate* inventory, TemplateVisitor* visitor);
void FUN_141b10930(InventoryReadLock* lock);
void FUN_141b10bf0(InventoryReadLock* lock);

struct InventoryReadScope {
    InventoryReadLock* lock;

    void Enter(InventoryReadLock* readLock)
    {
        lock = readLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            return FUN_141b10bf0(lock);
    }
};

void ObjectReference::FUN_141393cc0(InventoryVisitor* visitor, bool cachedOnly)
{
    InventoryCache* cache = inventory;
    if (cache) {
        InventoryReadScope scope;
        scope.Enter(&cache->lock);
        FUN_141393960(&cache->entries, visitor);
        return scope.Leave();
    }

    if (!cachedOnly) {
        InventoryTemplate* defaults = FUN_1404011f0(this);
        if (defaults) {
            TemplateVisitor fallback = { FUN_1401a5f80(), visitor };
            FUN_141393b40(defaults, &fallback);
        }
    }
}
}   // namespace f4m_141393cc0

// @f4 0x141393d50
namespace f4m_141393d50 {
struct Node
{
    uint8_t unknown000[0x10];
    Node* next;
    void* unknown018;
};

struct Container
{
    uint8_t unknown000[8];
    Node* first;
};

struct SearchKey
{
    uint8_t* flag;
};

extern uint8_t FUN_14008a700(void* item);

int FUN_141393d50(Container* object, SearchKey* key)
{
    Node* node = object->first;
    int result = 1;
    do
    {
        if (node == NULL)
            break;
        uint8_t value = FUN_14008a700(node->unknown018);
        if (value == *key->flag)
            *key->flag = 0xff;
        node = node->next;
        result = (*key->flag != 0xff);
    } while (result == 1);
    return result;
}
}   // namespace f4m_141393d50

// @f4 0x141393ee0
namespace f4m_141393ee0 {
struct ReferenceCount
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldReference
{
    unsigned char formState[0x20];
    ReferenceCount references;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct LinkedEntry
{
    ReferenceHandle handle;
    unsigned char entryState[0xcc];
};

struct ReferenceVisitor;

bool FUN_140023740(const ReferenceHandle* handle, WorldReference** result) throw();
uint32_t FUN_141388920(ReferenceVisitor* visitor, WorldReference* reference) throw();

struct ReferenceLookup
{
    WorldReference* found;
    WorldReference* resolved;
};

struct LinkedReferences
{
    void* allocator;
    LinkedEntry* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    uint32_t FUN_141393ee0(ReferenceVisitor* visitor, WorldReference* excluded);
};

uint32_t LinkedReferences::FUN_141393ee0(ReferenceVisitor* visitor, WorldReference* excluded)
{
    uint32_t status = 1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (status != 1)
            break;

        const ReferenceHandle handle = entries[index].handle;
        ReferenceLookup lookup;
        lookup.found = 0;
        FUN_140023740(&handle, &lookup.found);
        WorldReference* reference = lookup.found;
        lookup.resolved = reference;
        if (reference)
        {
            if (reference != excluded)
                status = FUN_141388920(visitor, reference);
            reference->references.Release();
        }
    }
    return status;
}
}   // namespace f4m_141393ee0
