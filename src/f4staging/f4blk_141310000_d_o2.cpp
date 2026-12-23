// src/f4staging/f4blk_141310000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x14131d0b0
namespace f4m_14131d0b0 {
extern "C" void* FUN_140153c60(void* self, uint8_t flag);

struct VTable_14131d0b0 {
    uint64_t unk_field_1[12];
    void* (__fastcall* func60)(void* self, uint32_t size, void* arg);
};

struct VTable2_14131d0b0 {
    uint64_t unk_field_2[51];
    void* (__fastcall* func198)(void* self);
};

struct Obj_14131d0b0 {
    uint64_t unk00;
    void* inner;
};

extern "C" void* FUN_14131d0b0(Obj_14131d0b0* self, void* arg)
{
    void* inner = self->inner;
    VTable2_14131d0b0* vt2 = *reinterpret_cast<VTable2_14131d0b0**>(inner);
    void* obj = vt2->func198(inner);
    VTable_14131d0b0* vt = *reinterpret_cast<VTable_14131d0b0**>(obj);
    void* result = vt->func60(obj, 0x40, arg);
    if (result != nullptr) {
        return FUN_140153c60(result, 1);
    }
    return nullptr;
}
}   // namespace f4m_14131d0b0

// @f4 0x14131d100
namespace f4m_14131d100 {
extern const char DAT_142d8fce8[];

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicy
{
    virtual void pad0() = 0;
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void pad9() = 0;
    virtual void pad10() = 0;
    virtual void pad11() = 0;
    virtual const void *GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) = 0;
};

// BSScript::IVirtualMachine  // src: PDB 1.10.155
struct IVirtualMachine
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual IObjectHandlePolicy *GetObjectHandlePolicy() = 0;
};

// BSStorage  // src: PDB 1.10.155
struct BSStorage
{
    virtual void s0() = 0;
    virtual void s1() = 0;
    virtual void s2() = 0;
    virtual void s3() = 0;
    virtual int Read(unsigned int auiSize, unsigned char *apBuffer) = 0;
};

// GameScript::ObjectBindPolicy  // src: PDB 1.10.155
struct ObjectBindPolicy
{
    void *vftable;
    IVirtualMachine *pVM;
};

struct ObjectExtraData
{
    char pad00[0x14];
    unsigned int fragmentId;
    char pad18[2];
    unsigned char fragmentKind;
};

extern void FUN_14131e200(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void FUN_14131e460(ObjectBindPolicy *, const void *, unsigned __int16, BSStorage *);
extern void FUN_14131e510(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void FUN_14131e740(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void FUN_14131ea90(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void FUN_14131ece0(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void FUN_14131ef10(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void FUN_141322250(IVirtualMachine *, const char *, unsigned int);

// GameScript::ObjectBindPolicy::ReadExtraInfo  // src: PDB 1.10.155
void FUN_14131d100(ObjectBindPolicy *aThis, unsigned __int64 auiCObjHandle,
                   unsigned __int16 ausHandleVersion, const void *akHandleReaderWriter,
                   BSStorage *akStorage)
{
    IObjectHandlePolicy *policy = aThis->pVM->GetObjectHandlePolicy();
    if (!policy->HandleIsType(0, auiCObjHandle))
        return;

    const ObjectExtraData *object = (const ObjectExtraData *)policy->GetObjectForHandle(0, auiCObjHandle);
    if (!object)
        return;

    unsigned int fragmentId = object->fragmentId;
    unsigned char fragmentKind = object->fragmentKind;
    unsigned char version;

    if (fragmentKind == 'P')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
        {
            FUN_14131e200(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
            FUN_14131e460(aThis, akHandleReaderWriter, ausHandleVersion, akStorage);
        }
        else
            FUN_141322250(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == 'O')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            FUN_14131e510(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            FUN_141322250(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == '~')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            FUN_14131e740(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            FUN_141322250(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == 'R')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            FUN_14131ea90(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            FUN_141322250(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == '_')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            FUN_14131ece0(aThis, fragmentId, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            FUN_141322250(aThis->pVM, DAT_142d8fce8, 2);
    }
    else if (fragmentKind == '7')
    {
        unsigned char terminalVersion = 0;
        if (akStorage->Read(1, &version) == 0)
            terminalVersion = version;
        FUN_14131ef10(aThis, fragmentId, terminalVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
    }
}
}   // namespace f4m_14131d100

// @f4 0x14131d380
namespace f4m_14131d380 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_14131d380 {
    uint8_t unk00[0x50];
    BSSpinLock lock;
    uint8_t flag58;
    bool flag59;
};

bool FUN_14131d380(Obj_14131d380* self) {
    LockGuard guard(&self->lock);
    return self->flag59;
}
}   // namespace f4m_14131d380

// @f4 0x14131d3e0
namespace f4m_14131d3e0 {
// src: PC_PDB_2019 0x14131d3e0

extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f4;
void FUN_141b0f450(void* allocator, uint32_t* initState);
void* FUN_141b0e470(void* memoryManager);
void FUN_141323ac0(void* table);
}

struct PropertyMap_14131d3e0
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* sentinel;
    void* scrapHeap;
    uint64_t entries;
};

struct ScriptObject_14131d3e0
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void Resolve(void* object, PropertyMap_14131d3e0* properties, uint32_t nonConvertedCount, bool initValues);
};

struct ObjectBindPolicy_14131d3e0
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void slot60();
    virtual void slot68();
    virtual void slot70();
    virtual void CollectProperties(uint64_t objTarget, void* boundScript, bool postSaveConstOnly, PropertyMap_14131d3e0* properties, uint32_t* nonConvertedCount);

    void* unk08;
    ScriptObject_14131d3e0* scriptObject;
};

void FUN_14131d3e0(ObjectBindPolicy_14131d3e0* policy, uint64_t auiCObjTarget, void* akObject, void* akBoundScript, bool abPostSaveConstOnly)
{
    PropertyMap_14131d3e0 kproperties;
    uint32_t uinonConvertedProperties;

    kproperties.sentinel = &DAT_14380e1f4;
    kproperties.unk0c = 0;
    kproperties.unk10 = 0;
    kproperties.unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* scrapHeap = FUN_141b0e470(&DAT_1438cc980);

    kproperties.entries = 0;
    uinonConvertedProperties = 0;
    kproperties.scrapHeap = scrapHeap;

    policy->CollectProperties(auiCObjTarget, akBoundScript, abPostSaveConstOnly, &kproperties, &uinonConvertedProperties);

    policy->scriptObject->Resolve(akObject, &kproperties, uinonConvertedProperties, !abPostSaveConstOnly);
    FUN_141323ac0(&kproperties.unk08);
}
}   // namespace f4m_14131d3e0

// @f4 0x14131d4d0
namespace f4m_14131d4d0 {
struct ScriptRequest;
struct ScriptContext;
struct ArgumentList;
struct ArgumentTable
{
    uint32_t entryLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    void* allocator;
    void* entries;
};

struct PreparedArguments
{
    ArgumentTable* table;
};

struct ScriptDispatcher;
struct DispatcherOperations
{
    void (*reserved[10])();
    void (*dispatch)(ScriptDispatcher*, ScriptContext*, const PreparedArguments*, uint32_t, bool);
};

struct ScriptDispatcher
{
    const DispatcherOperations* operations;
};

struct ScriptCall;
struct ScriptCallOperations
{
    void (*reserved[14])();
    void (*prepare)(ScriptCall*, ScriptRequest*, const ArgumentList*, bool, PreparedArguments*, uint32_t*);
};

struct ScriptCall
{
    const ScriptCallOperations* operations;
    void* owner;
    ScriptDispatcher* dispatcher;

    void FUN_14131d4d0(ScriptRequest* request, ScriptContext* context,
                       const ArgumentList* arguments, bool deferred);
};

uint32_t FUN_1426ff890(const ArgumentList* arguments);
void FUN_141322f20(ArgumentTable* table, uint32_t capacity);
void FUN_141323ac0(ArgumentTable* table);

void ScriptCall::FUN_14131d4d0(ScriptRequest* request, ScriptContext* context,
                              const ArgumentList* arguments, bool deferred)
{
    ArgumentTable table;
    FUN_141322f20(&table, FUN_1426ff890(arguments));
    PreparedArguments prepared;
    uint32_t argumentCount = 0;

    operations->prepare(this, request, arguments, deferred, &prepared, &argumentCount);
    dispatcher->operations->dispatch(dispatcher, context, &prepared, argumentCount, !deferred);
    FUN_141323ac0(&table);
}
}   // namespace f4m_14131d4d0
