// src/f4staging/f4blk_141440000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14144aa70
namespace f4m_14144aa70 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1405d6110(void*, void*, void*);

void FUN_14144aa70(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405d6110(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aa70

// @f4 0x14144aa80
namespace f4m_14144aa80 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1405d61a0(void*, void*, void*);

void FUN_14144aa80(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405d61a0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aa80

// @f4 0x14144aa90
namespace f4m_14144aa90 {
namespace BSScript { class IVirtualMachine; }
class BGSBaseAlias;
class TESQuest
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
};

namespace GameScript {

// src: STRING "GetAlias" (native function of the script class Quest)
BGSBaseAlias* mem_Quest_GetAlias(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest, unsigned int auiAliasID)
{
    return apQuest->GetAlias(auiAliasID);
}

}
}   // namespace f4m_14144aa90

// @f4 0x14144aab0
namespace f4m_14144aab0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1405d76d0(void*, void*, void*);

void FUN_14144aab0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405d76d0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aab0

// @f4 0x14144aac0
namespace f4m_14144aac0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1405d6aa0(void*, void*, void*);

void FUN_14144aac0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405d6aa0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144aac0

// @f4 0x14144aad0
namespace f4m_14144aad0 {
struct Record_14144aad0
{
    unsigned char unknown[0xf4];
    unsigned short value;
};

unsigned FUN_14144aad0(void*, void*, const Record_14144aad0* self)
{
    return (self->value >> 1) & 1;
}
}   // namespace f4m_14144aad0

// @f4 0x14144aaf0
namespace f4m_14144aaf0 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsRunning" (native function of the script class Quest)
bool mem_Quest_IsRunning(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return apQuest->QEnabled() && !apQuest->QStartStopPending() && !apQuest->pPendingStart;
}

}
}   // namespace f4m_14144aaf0

// @f4 0x14144ab20
namespace f4m_14144ab20 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStarting" (native function of the script class Quest)
bool mem_Quest_IsStarting(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return apQuest->QEnabled() && (apQuest->QStartStopPending() || apQuest->pPendingStart);
}

}
}   // namespace f4m_14144ab20

// @f4 0x14144ab50
namespace f4m_14144ab50 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStopping" (native function of the script class Quest)
bool mem_Quest_IsStopping(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return !apQuest->QEnabled() && apQuest->QStartStopPending();
}

}
}   // namespace f4m_14144ab50

// @f4 0x14144ab80
namespace f4m_14144ab80 {
namespace BSScript { class IVirtualMachine; }
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8;
    unsigned int unkF0;
    unsigned short usQuestFlags;   // 0xf4

    bool QEnabled() const { return (usQuestFlags & 0x1) != 0; }
    bool QCompleted() const { return (usQuestFlags & 0x2) != 0; }
    bool QStartStopPending() const { return (usQuestFlags & 0x80) != 0; }

    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    uint64_t unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230;
    uint64_t unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8;
    void* pPendingStart;           // 0x2d0: set while the quest waits to start
};

namespace GameScript {

// src: STRING "IsStopped" (native function of the script class Quest)
bool mem_Quest_IsStopped(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest)
{
    return !apQuest->QEnabled() && !apQuest->QStartStopPending();
}

}
}   // namespace f4m_14144ab80

// @f4 0x14144abb0
namespace f4m_14144abb0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1405d6400(void*, void*, void*);

void FUN_14144abb0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405d6400(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14144abb0

// @f4 0x14144abc0
namespace f4m_14144abc0 {
namespace BSScript { class IVirtualMachine; }
class TESQuest
{
public:
    void SetActive(bool abActive);
};

namespace GameScript {

// src: STRING "SetActive" (native function of the script class Quest)
void mem_Quest_SetActive(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest, bool abActive)
{
    apQuest->SetActive(abActive);
}

}
}   // namespace f4m_14144abc0

// @f4 0x14144abe0
namespace f4m_14144abe0 {
namespace BSScript { class IVirtualMachine; }
class TESGlobal;
class TESQuest
{
public:
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
};

namespace GameScript {

// src: STRING "UpdateCurrentInstanceGlobal" (native function of the script class Quest)
bool mem_Quest_UpdateCurrentInstanceGlobal(BSScript::IVirtualMachine*, unsigned int, TESQuest* apQuest, TESGlobal* apGlobal)
{
    return apQuest->UpdateCurrentInstanceGlobal(apGlobal);
}

}
}   // namespace f4m_14144abe0

// @f4 0x14144ac00
namespace f4m_14144ac00 {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct Singleton {
    virtual ~Singleton();
};

extern Singleton* DAT_145adcff0;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void FUN_14144ac00()
{
    AllocationContext context(0x17);
    if (DAT_145adcff0) {
        DAT_145adcff0->~Singleton();
        DAT_145adcff0 = 0;
    }
    context.Restore();
}
}   // namespace f4m_14144ac00

// @f4 0x14144ac70
namespace f4m_14144ac70 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14144ac70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144ac70

// @f4 0x14144acf0
namespace f4m_14144acf0 {
struct Callback;
struct EventTable { void* buckets; };
struct EventRegistry
{
    uint8_t registryState[0x200];
    EventTable events;
};

extern EventRegistry* DAT_1438ccfd0;
void FUN_140006a20(EventTable* table, Callback* callback, uint32_t eventId);

bool FUN_14144acf0(const uint32_t* eventId, Callback* const* callbackSlot)
{
    Callback* callback = *callbackSlot;
    if (callback)
        FUN_140006a20(&DAT_1438ccfd0->events, callback, *eventId);
    return false;
}
}   // namespace f4m_14144acf0

// @f4 0x14144ad80
namespace f4m_14144ad80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14144ad80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14144ad80

// @f4 0x14144ada0
namespace f4m_14144ada0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14144ada0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14144ada0

// @f4 0x14144adf0
namespace f4m_14144adf0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14144adf0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14144adf0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14144adf0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14144adf0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14144adf0(void* context, Entry14144adf0** item)
{
    EntryManager14144adf0* manager = DAT_1438ccfd0;
    Entry14144adf0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14144adf0

// @f4 0x14144ae40
namespace f4m_14144ae40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14144ae40(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14144ae40

// @f4 0x14144aea0
namespace f4m_14144aea0 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_14144b0d0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xa0: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_14144aea0(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0xa0, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0xa0, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_14144b0d0(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_14144aea0
