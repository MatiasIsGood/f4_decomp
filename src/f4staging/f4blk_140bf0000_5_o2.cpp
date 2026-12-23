// src/f4staging/f4blk_140bf0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140bf5480
namespace f4m_140bf5480 {
struct Target_140bf5480
{
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0A();
    virtual void slot0B();
    virtual void slot0C();
    virtual void slot0D();
    virtual void slot0E();
    virtual void slot0F();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot1A();
    virtual void slot1B();
    virtual void slot1C();
    virtual void slot1D();
    virtual void slot1E();
    virtual void slot1F();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot2A();
    virtual void slot2B();
    virtual void slot2C();
    virtual void slot2D();
    virtual void slot2E();
    virtual void slot2F();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void Notify(void* item, bool flag);
};

struct Holder_140bf5480
{
    char pad00[0x28];
    Target_140bf5480* target;       // 0x28
};

struct Owner_140bf5480
{
    char pad00[0x380];
    Holder_140bf5480* holder;       // 0x380

    void FUN_140bf54e0(void* a, void* b, void* c, uint32_t d, float e);
    void FUN_140bf5480(void* a, void* b, void* c, uint32_t d, float e);
};

void Owner_140bf5480::FUN_140bf5480(void* a, void* b, void* c, uint32_t d, float e)
{
    FUN_140bf54e0(a, b, c, d, e);
    holder->target->Notify(b, true);
}
}   // namespace f4m_140bf5480

// @f4 0x140bf5ae0
namespace f4m_140bf5ae0 {
struct ScriptHandle2 {
    uint32_t id;
    uint32_t aux;
};

struct ScriptArg {
    void* value;
    uint32_t kind;
    uint32_t reserved;
    ScriptHandle2 handle;
    uint64_t spare;
    bool NeedsCleanup() const { return ((kind >> 6) & 1) != 0; }
};

struct ScriptHandle {
    uint32_t id;
    uint32_t aux;
};

struct ScriptTarget {
    char pad[0x20];
    void* vm;
    uint32_t flags;
    void* object;
};

void FUN_1420b1d20(void* vm, void* object, void* result, const char* name, ScriptArg* args, int64_t count, bool flag);
void FUN_1420b9c80(void* value, ScriptArg* arg, ScriptHandle2 extra);

void FUN_140bf5ae0(ScriptTarget* self, uint32_t id) {
    ScriptArg arg;
    arg.value = 0;
    arg.kind = 4;
    arg.handle.id = id;
    bool flag = (self->flags & 0x8f) == 10;
    FUN_1420b1d20(self->vm, self->object, 0, "SetItemIsNew", &arg, 1, flag);
    if (arg.NeedsCleanup()) FUN_1420b9c80(arg.value, &arg, arg.handle);
}
}   // namespace f4m_140bf5ae0

// @f4 0x140bf5e60
namespace f4m_140bf5e60 {
template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    operator const uint32_t*() const { return &uiHandle; }
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    H handle;
    operator const uint32_t*() const { return handle; }
};

class TESObjectREFR;

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR> QActivatePickRef() const;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    char pad0[0x20];
    BSHandleRefObject handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* p;
    SmartPtr_14000ac90() : p(0) {}
};

bool ResolveHandle_14000ac90(const uint32_t* apHandle, SmartPtr_14000ac90& arPtr);

extern ViewCasterBase* DAT_1458e2b30;

class WorkshopMenu
{
public:
    static TESObjectREFR* GetWorkshopPickRef(void* apUnused);
};

// src: PC_PDB_2019 0x140bf5e60
TESObjectREFR* WorkshopMenu::GetWorkshopPickRef(void*)
{
    const uint32_t* handle = DAT_1458e2b30->QActivatePickRef();
    SmartPtr_14000ac90 ref;
    ResolveHandle_14000ac90(handle, ref);
    if (ref.p)
        ref.p->handleRefObject.DecRefCount();
    return ref.p;
}
}   // namespace f4m_140bf5e60

// @f4 0x140bf5ec0
namespace f4m_140bf5ec0 {
extern "C" bool FUN_14020d7f0(uint32_t* puiOut, uint32_t uiId, uint32_t uiValue);

bool FUN_140bf5ec0(void* pUnused, uint16_t uiId, uint32_t uiValue)
{
    uint32_t uiOut;
    bool bFound = FUN_14020d7f0(&uiOut, uiId, uiValue);
    uint32_t uiValue2 = uiOut;
    if (!bFound) uiValue2 = 0;
    return uiValue2 != 0;
}
}   // namespace f4m_140bf5ec0
