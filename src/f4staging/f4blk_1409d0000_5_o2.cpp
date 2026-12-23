// src/f4staging/f4blk_1409d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409d5130
namespace f4m_1409d5130 {
class Arg1;
struct Object;
struct Type2_0;
struct Type3_0;
struct Result1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual unsigned __int64 V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0x14];
	unsigned int u14;
};

struct Result1
{
	char pad00[0x28];
	unsigned int u28;
};

extern char DAT_146542bd8[];
Result1* FUN_141b97a10(Arg1*, void*);

unsigned int FUN_1409d5130(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V8();
	if (r0)
	{
	Result1* r1 = FUN_141b97a10(apArg1, DAT_146542bd8);
	if (r1)
	{
	Type3_0* v0 = (Type3_0*)apThis->p0->p0;
	if (r1->u28 == apThis->p0->p0->u14)
	{
	apArg1->V45(1);
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_1409d5130

// @f4 0x1409d51c0
namespace f4m_1409d51c0 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned __int64 u0;
};

struct Type3_10
{
	unsigned __int64 u0;
};

unsigned char FUN_1402f3360(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void FUN_14003bf70(unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);

unsigned int FUN_1409d51c0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_1402f3360(auiArg1, apThis->p0->u0, 0, apThis->p8->u0);
	if ((unsigned char)r0)
	{
	FUN_14003bf70(apThis->p10->u0, auiArg1, 0, 1, 1);
	}
	return 1;
}
}   // namespace f4m_1409d51c0

// @f4 0x1409d5220
namespace f4m_1409d5220 {
class DispatchInterface1409d5220_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1401be4f0(uint64_t, uint32_t, uint8_t);

void FUN_1409d5220(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value61 == 0) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1e0);
            const uint64_t callResult421 = reinterpret_cast<DispatchInterface1409d5220_2a*>(arg1 + 0x1e0)->Invoke(loopValue1);
            if (!(static_cast<uint8_t>(callResult421) == 0)) {
                const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg2);
                FUN_1401be4f0(value491, loopValue1, 1);
            }
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < 0x2c) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1409d5220

// @f4 0x1409d54e0
namespace f4m_1409d54e0 {
struct Actor;
struct Form
{
    void* dispatch;
    void* sources;
    uint32_t flags;
    uint32_t id;
    uint16_t state;
    uint8_t type;
};

struct ExtraDataList
{
    void* records;
    void* types;
    void* metadata;
};

struct InventoryLock
{
    uint32_t threadId;
    uint32_t depth;
};

struct StackData
{
    void* next;
    ExtraDataList extras;
    InventoryLock lock;
};

struct StackReference
{
    void* inventory;
    void* entry;
    void* metadata;
    StackData* stack;
};

struct InventoryEntry
{
    Form* form;
    StackReference* reference;
};

struct ActorReference
{
    Actor* actor;
};

struct Collection;
struct InventoryVisitor
{
    ActorReference* owner;
    Collection* collection;
    Form** selected;
};

extern const void* DAT_142c5c928[];
extern const void* DAT_142d11288[];
extern char DAT_1409d04f0;

struct CheckStackId
{
    const void* dispatch;
    uint32_t stackId;
};

struct RemoveLeveledExtra
{
    const void* dispatch;
    bool remove;
    bool preserve;
};

void FUN_141b10930(InventoryLock* lock);
void FUN_141b10bf0(InventoryLock* lock);
bool FUN_140080710(const ExtraDataList* extras, uint8_t type);
void FUN_1403fb430(Actor* owner, Form* form, CheckStackId* check, RemoveLeveledExtra* action,
                  const void* filter, bool update);
void FUN_1409d7310(Collection* collection, Form* form, StackReference* reference);
bool FUN_1409cb2f0(Form* form);

struct ExtraDataGuard
{
    InventoryLock* lock;

    void Enter(InventoryLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

uint32_t FUN_1409d54e0(InventoryVisitor* visitor, const InventoryEntry& entry)
{
    Form* form = entry.form;
    if (form && form->type == 0x1d)
    {
        StackData* stack = entry.reference->stack;
        ExtraDataGuard guard;
        guard.Enter(&stack->lock);
        const bool hasLeveledExtra = FUN_140080710(&stack->extras, 0x2e);
        guard.Leave();

        if (hasLeveledExtra)
        {
            ActorReference* owner = visitor->owner;
            Form* baseForm = entry.form;
            CheckStackId check = { DAT_142c5c928, 0 };
            RemoveLeveledExtra remove = { DAT_142d11288, true, false };
            FUN_1403fb430(owner->actor, baseForm, &check, &remove, &DAT_1409d04f0, true);
        }
        FUN_1409d7310(visitor->collection, form, entry.reference);
    }
    else if (FUN_1409cb2f0(form))
    {
        *visitor->selected = form;
    }
    return 1;
}
}   // namespace f4m_1409d54e0

// @f4 0x1409d5610
namespace f4m_1409d5610 {
struct ActorData;
struct Inventory;
struct InstanceData;
struct EquipSlot;
struct RefCounted;
struct ObjB;
struct VTableBig;
struct TESForm;

struct Actor
{
    ActorData* m0;
    void* m8;
};

struct ActorData
{
    uint8_t pad0[0xf8];
    Inventory* mf8;
};

struct Inventory
{
    uint8_t pad0[0x78];
    uint8_t lock78;
};

struct InstanceData
{
    void* m0;
};

struct EquipSlot
{
    void* m0;
};

struct RefCounted
{
    virtual void destroy(int);
    int refCount;
};

struct ObjB
{
    void* m0;
};

struct VTableBig
{
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {} virtual void v51() {}
    virtual void v52() {} virtual void v53() {} virtual void v54() {} virtual void v55() {}
    virtual void v56() {} virtual void v57() {} virtual void v58() {} virtual void v59() {}
    virtual void v60() {} virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void v64() {} virtual void v65() {} virtual void v66() {} virtual void v67() {}
    virtual void v68() {} virtual void v69() {} virtual void v70() {} virtual void v71() {}
    virtual void v72() {} virtual void v73() {} virtual void v74() {} virtual void v75() {}
    virtual void v76() {} virtual void v77() {} virtual void v78() {} virtual void v79() {}
    virtual void v80() {} virtual void v81() {} virtual void v82() {} virtual void v83() {}
    virtual void v84() {} virtual void v85() {} virtual void v86() {} virtual void v87() {}
    virtual void v88() {} virtual void v89() {} virtual void v90() {} virtual void v91() {}
    virtual void v92() {} virtual void v93() {} virtual void v94() {} virtual void v95() {}
    virtual void v96() {} virtual void v97() {} virtual void v98() {} virtual void v99() {}
    virtual void v100() {} virtual void v101() {} virtual void v102() {} virtual void v103() {}
    virtual void v104() {} virtual void v105() {} virtual void v106() {} virtual void v107() {}
    virtual void v108() {}
    virtual void call368(void*, void*);
};

struct Functor
{
    void* vt;
    void* alloc;
};

struct ObjInst
{
    void* form;
    void* ref;
};

struct Lambda2
{
    void* pc;
    void* pd;
};

struct Lambda1
{
    void* pa;
    void* pb;
};

struct Low
{
    volatile uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1c;
    void* f0;
    uint32_t f8;
    uint32_t fc;
    void* g0;
    uint64_t g8;
    uint64_t h0;
    uint64_t spare48;
    Low() {}
};

extern void* DAT_1459d75c8;
extern unsigned char DAT_142c52e70[];
void FUN_141b10d00(void*);
void FUN_141b10fc0(void*);
void FUN_141b11be0(void*);
int FUN_141b10d80(void*, void*, int, int);
void FUN_141b10bf0(void*);
void FUN_141b10930(void*);
void* FUN_1404011f0(void*) throw();
void* FUN_1401a5f80() throw();
void FUN_1409d7800(void*, void*);
void FUN_1409d9800(void*, void*);
void FUN_1402f7b50(void*, TESForm*, InstanceData*);
bool FUN_140e1bcd0(void*, void*, void*, int, int, EquipSlot*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);

uint32_t FUN_1409d5610(Actor* apArg1, TESForm** apArg2)
{
    Functor functor;
    ObjInst inst;
    Lambda2 l2;
    Lambda1 l1;
    Low low;
    uint32_t uistackcount;
    void* outparam;
    uint32_t f = low.flags & 0x80000000;
    void* first = apArg1->m0;
    void* form = *apArg2;
    f |= 0x80000000;
    low.flags = f;
    uistackcount = 0;
    FUN_141b10d00(&low.size);
    uint32_t count = low.flags;
    count &= 0x7fffffff;
    functor.vt = DAT_142c52e70;
    functor.alloc = &low;
    low.f0 = form;
    low.f8 = 1;
    low.fc = 4;
    low.g0 = first;
    low.g8 = 0;
    low.h0 = 0;
    uint32_t index = FUN_141b10d80(&low.size, &functor, count, 4);
    if (index != 0xffffffff)
    {
        uint32_t* slot = (*(uint32_t*)&low.flags & 0x80000000) == 0 ? (uint32_t*)low.data : (uint32_t*)&low.data;
        uint32_t* elem = slot + index;
        if (elem != 0)
        {
            *elem = 0;
        }
    }
    VTableBig* root = *(VTableBig**)apArg1->m8;
    root->call368(&outparam, &low);
    ActorData* actor = apArg1->m0;
    l1.pa = apArg2;
    l1.pb = &uistackcount;
    void* inventory = actor->mf8;
    if (inventory != 0)
    {
        void* lock = (uint8_t*)inventory + 0x78;
        FUN_141b10930(lock);
        FUN_1409d7800((uint8_t*)inventory + 0x58, &l1);
        if (lock != 0)
        {
            FUN_141b10bf0(lock);
        }
    }
    else
    {
        ObjB* scratch = (ObjB*)FUN_1404011f0(actor);
        if (scratch != 0)
        {
            void* scratchItem = FUN_1401a5f80();
            l2.pc = scratchItem;
            l2.pd = &l1;
            FUN_1409d9800(scratch, &l2);
        }
    }
    InstanceData* instanceData = 0;
    FUN_1402f7b50(&inst, *apArg2, instanceData);
    EquipSlot* slot = 0;
    FUN_140e1bcd0(DAT_1459d75c8, apArg1->m0, &inst, uistackcount, 1, slot, 0, 0, 0, 0, 0);
    RefCounted* ref = (RefCounted*)inst.ref;
    if (ref != 0)
    {
        if (_InterlockedDecrement((long*)&ref->refCount) == 0)
        {
            ref->destroy(1);
        }
    }
    if ((*(uint32_t*)&low.flags & 0x80000000) != 0 || low.data != 0)
    {
        FUN_141b11be0(&low);
        low.size = 0;
    }
    FUN_141b10fc0(&low.size);
    return 1;
}
}   // namespace f4m_1409d5610

// @f4 0x1409d5ab0
namespace f4m_1409d5ab0 {
struct Node_1409d5ab0 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    Node_1409d5ab0* next;                 
};

struct Source_1409d5ab0 {
    uint64_t unk00;                       
    void* unk08;                          
};

struct Target_1409d5ab0 {
    uint64_t unk00;                       
    Node_1409d5ab0* nodes;                
};

struct Context_1409d5ab0 {
    Source_1409d5ab0* source;             
    uint32_t* counter;                    
};

bool FUN_1401a5900(void* source, Node_1409d5ab0* node);
uint32_t FUN_1401a7c40(Target_1409d5ab0* target);

int FUN_1409d5ab0(Context_1409d5ab0* context, Target_1409d5ab0* target)
{
    Source_1409d5ab0* source = context->source;
    int result = 1;
    if (target->unk00 == source->unk00)
    {
        Node_1409d5ab0* node = target->nodes;
        uint32_t* counter = context->counter;
        while (result == 1)
        {
            if (!node)
                break;
            if (FUN_1401a5900(source->unk08, node))
                result = 0;
            else
                ++*counter;
            node = node->next;
        }
        if (context->counter[0] >= FUN_1401a7c40(target))
            context->counter[0] = 0;
    }
    return result;
}
}   // namespace f4m_1409d5ab0

// @f4 0x1409d5d60
namespace f4m_1409d5d60 {
extern "C" bool FUN_1401a5900(void* self);

struct FUN_1409d5d60_Struct {
    void* unk00;
    uint32_t* unk08;
    uint32_t* unk10;
};

extern "C" uint32_t FUN_1409d5d60(FUN_1409d5d60_Struct* self)
{
    void* vtable = self->unk00;
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 8);
    if (FUN_1401a5900(obj)) {
        *self->unk08 = 0;
        return *self->unk08;
    }
    ++(*self->unk10);
    return *self->unk08;
}
}   // namespace f4m_1409d5d60

// @f4 0x1409d5db0
namespace f4m_1409d5db0 {
struct HandleRefObject_1409d5db0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_1409d5db0
{
    char pad00[0x20];
    HandleRefObject_1409d5db0 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_1409d5db0* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

struct Provider_1409d5db0;
void FUN_140099b90(Provider_1409d5db0* provider, uint32_t* handle);

struct Callback_1409d5db0
{
    SmartPtr_14000ac90* sp;
};

struct Target_1409d5db0;
void FUN_1409d8740(Target_1409d5db0* target, Callback_1409d5db0* cb);

extern uint32_t DAT_1438cce04;

struct Owner_1409d5db0
{
    char pad[0x100];
    Provider_1409d5db0* provider;       // 0x100

    void FUN_1409d5db0(Target_1409d5db0* target);
};

void Owner_1409d5db0::FUN_1409d5db0(Target_1409d5db0* target)
{
    uint32_t handle = DAT_1438cce04;
    FUN_140099b90(provider, &handle);
    SmartPtr_14000ac90 sp;
    sp.ptr = 0;
    ResolveHandle_14000ac90(&handle, sp);
    if (sp.ptr)
    {
        Callback_1409d5db0 cb;
        cb.sp = &sp;
        FUN_1409d8740(target, &cb);
    }
    TESObjectREFR_1409d5db0* refr = sp.ptr;
    if (refr)
    {
        HandleRefObject_1409d5db0* o = &refr->handleRefObject;
        if ((_InterlockedDecrement(&o->count) & 0x3ff) == 0)
            o->DeleteThis();
    }
}
}   // namespace f4m_1409d5db0

// @f4 0x1409d5e50
namespace f4m_1409d5e50 {
extern unsigned __int64 DAT_1458cf080;

struct FormArray1409d5e50 {
    unsigned char reserved[0xdd0];
    void* data;
    unsigned char gap[8];
    unsigned int size;

    bool empty() const { return size == 0; }
    unsigned long long** begin() const { return empty() ? 0 : static_cast<unsigned long long**>(data); }
    unsigned long long** end() const { return empty() ? 0 : static_cast<unsigned long long**>(data) + size; }
};

struct FormProbe1409d5e50 {
    const void** modOut;
    bool* found;
    const void* formVftable;
};

extern "C" int FUN_1409d5f00(FormProbe1409d5e50* probe, unsigned long long* candidate);

// src: PC_PDB_2019 0x1409d5e50
int FUN_1409d5e50(const void** pmod, const void* pmoda)
{
    bool bfound = false;
    FormProbe1409d5e50 apForm;
    apForm.modOut = &pmoda;
    apForm.found = &bfound;
    apForm.formVftable = *pmod;

    FormArray1409d5e50* list = reinterpret_cast<FormArray1409d5e50*>(DAT_1458cf080);
    unsigned long long** pBuffer = list->begin();
    unsigned long long** v2 = list->end();
    while (pBuffer != v2) {
        unsigned long long* candidate = *pBuffer;
        if (candidate && FUN_1409d5f00(&apForm, candidate) == 0)
            break;
        ++pBuffer;
    }
    return 1;
}
}   // namespace f4m_1409d5e50
