// src/f4staging/f4blk_141410000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141416250
namespace f4m_141416250 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_14040eff0(void*, void*, void*);

void FUN_141416250(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14040eff0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141416250

// @f4 0x141416260
namespace f4m_141416260 {
struct Object_141416260;
struct Operations_141416260
{
    void* preceding[92];
    void (*invoke)(Object_141416260*);
};
struct Object_141416260 { Operations_141416260* operations; };

void FUN_141416260(void*, void*, Object_141416260* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_141416260

// @f4 0x141416280
namespace f4m_141416280 {
struct Object_141416280;
struct Operations_141416280
{
    void* preceding[76];
    void (*invoke)(Object_141416280*);
};
struct Object_141416280 { Operations_141416280* operations; };

void FUN_141416280(void*, void*, Object_141416280* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_141416280

// @f4 0x1414162a0
namespace f4m_1414162a0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_14047f420(void*, void*, void*);

void FUN_1414162a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14047f420(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1414162a0

// @f4 0x1414162b0
namespace f4m_1414162b0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1403fe140(void*, void*, void*);

void FUN_1414162b0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1403fe140(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1414162b0

// @f4 0x1414162c0
namespace f4m_1414162c0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_14047e5f0(void*, void*, void*);

void FUN_1414162c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14047e5f0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1414162c0

// @f4 0x1414162d0
namespace f4m_1414162d0 {
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class TESObjectREFR
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

namespace GameScript {

// src: STRING "GetLinkedRef" (native function of the script class ObjectReference)
TESObjectREFR* mem_ObjectReference_GetLinkedRef(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, BGSKeyword* apKeyword)
{
    return apRef->GetLinkedRef(apKeyword);
}

}
}   // namespace f4m_1414162d0

// @f4 0x1414162f0
namespace f4m_1414162f0 {
struct Record_1414162f0
{
    unsigned char unknown[0xb8];
    unsigned __int64 value;
};

unsigned __int64 FUN_1414162f0(void*, void*, const Record_1414162f0* self)
{
    return self->value;
}
}   // namespace f4m_1414162f0

// @f4 0x141416300
namespace f4m_141416300 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1403f8540(void*, void*, void*);

void FUN_141416300(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1403f8540(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141416300

// @f4 0x141416310
namespace f4m_141416310 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140403340(void*, void*, void*);

void FUN_141416310(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140403340(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141416310

// @f4 0x141416320
namespace f4m_141416320 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1403ee420(void*, void*, void*);

void FUN_141416320(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1403ee420(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141416320

// @f4 0x141416330
namespace f4m_141416330 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_14040f290(void*, void*, void*);

void FUN_141416330(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14040f290(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141416330

// @f4 0x141416340
namespace f4m_141416340 {
void FUN_1403f6e00(void*, void*);

void FUN_141416340(void*, void*, void* object, void* value)
{
    FUN_1403f6e00(object, value);
}
}   // namespace f4m_141416340

// @f4 0x141416360
namespace f4m_141416360 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140153cc0(void*, void*, void*);

void FUN_141416360(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140153cc0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141416360

// @f4 0x141416370
namespace f4m_141416370 {
struct Record_141416370
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char FUN_141416370(void*, void*, const Record_141416370* self)
{
    return (self->value & 0x20u) != 0;
}
}   // namespace f4m_141416370

// @f4 0x141416380
namespace f4m_141416380 {
struct Record_141416380
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char FUN_141416380(void*, void*, const Record_141416380* self)
{
    return (self->value & 0x800000u) != 0;
}
}   // namespace f4m_141416380

// @f4 0x141416390
namespace f4m_141416390 {
struct Record_141416390
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char FUN_141416390(void*, void*, const Record_141416390* self)
{
    return (self->value & 0x800u) != 0;
}
}   // namespace f4m_141416390

// @f4 0x1414163a0
namespace f4m_1414163a0 {
struct Record_1414163a0
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char FUN_1414163a0(void*, void*, const Record_1414163a0* self)
{
    return (self->value & 0x100000u) != 0;
}
}   // namespace f4m_1414163a0

// @f4 0x1414163b0
namespace f4m_1414163b0 {
namespace BSScript { class IVirtualMachine; }
class BGSSoundOutput;
class TESObjectREFR
{
public:
    void MakeReceiver(float afFrequency, float afVolume, BGSSoundOutput* apOutputModel, bool abActive, bool abNoStatic);
};

namespace GameScript {

// src: STRING "MakeRadioReceiver" (native function of the script class ObjectReference)
void mem_ObjectReference_MakeRadioReceiver(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, float afFrequency, float afVolume, BGSSoundOutput* apOutputModel, bool abActive, bool abNoStatic)
{
    apRef->MakeReceiver(afFrequency, afVolume, apOutputModel, abActive, abNoStatic);
}

}
}   // namespace f4m_1414163b0

// @f4 0x1414163e0
namespace f4m_1414163e0 {
struct Object_1414163e0;
struct Operations_1414163e0
{
    void* preceding[99];
    void (*invoke)(Object_1414163e0*);
};
struct Object_1414163e0 { Operations_1414163e0* operations; };

void FUN_1414163e0(void*, void*, Object_1414163e0* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_1414163e0

// @f4 0x141416400
namespace f4m_141416400 {
struct Object_141416400;
struct Operations_141416400
{
    void* preceding[100];
    void (*invoke)(Object_141416400*);
};
struct Object_141416400 { Operations_141416400* operations; };

void FUN_141416400(void*, void*, Object_141416400* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_141416400

// @f4 0x141416420
namespace f4m_141416420 {
namespace BSScript { class IVirtualMachine; }
class TESForm
{
public:
    void SetDestroyed(bool abDestroyed);
};

class TESObjectREFR : public TESForm
{
};

namespace GameScript {

// src: STRING "SetDestroyed" (native function of the script class ObjectReference)
void mem_ObjectReference_SetDestroyed(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, bool abDestroyed)
{
    apRef->SetDestroyed(abDestroyed);
}

}
}   // namespace f4m_141416420

// @f4 0x141416440
namespace f4m_141416440 {
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class TESObjectREFR
{
public:
    void SetLinkedRef(TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword);
};

namespace GameScript {

// src: STRING "SetLinkedRef" (native function of the script class ObjectReference)
void mem_ObjectReference_SetLinkedRef(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword)
{
    apRef->SetLinkedRef(apLinkedRef, apKeyword);
}

}
}   // namespace f4m_141416440

// @f4 0x141416460
namespace f4m_141416460 {
namespace BSScript { class IVirtualMachine; }
enum { IN_GAME_FORM_NO_FAVOR_ALLOWED = 0x10 };

class TESForm
{
public:
    void SetInGameFormFlags(unsigned short ausFlags, bool abSet);
};

class TESObjectREFR : public TESForm
{
};

namespace GameScript {

// src: STRING "SetNoFavorAllowed" (native function of the script class ObjectReference)
void mem_ObjectReference_SetNoFavorAllowed(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, bool abNoFavor)
{
    apRef->SetInGameFormFlags(IN_GAME_FORM_NO_FAVOR_ALLOWED, abNoFavor);
}

}
}   // namespace f4m_141416460

// @f4 0x141416480
namespace f4m_141416480 {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned DAT_1467347b4;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

// BSTDefaultScatterTable  // src: PDB 1.10.155
struct WaitingObjectsTable
{
    char pad00[0x20];
};

// GameScript::AnimCallbackMgr  // src: PDB 1.10.155
struct AnimCallbackMgr
{
    char pad00[0x18];
    WaitingObjectsTable kWaitingObjects; // 0x18  // src: PDB 1.10.155
};

extern AnimCallbackMgr* DAT_145adc8f8;

// BSTScatterTableBase::KillTable  // src: PDB 1.10.155
extern void FUN_1412ce4c0(WaitingObjectsTable* apTable, void (*apFunctor)(), bool abFlag);

// BSTScatterTableKernel::NoOpFunctor  // src: PDB 1.10.155
extern void FUN_1412d2cd0();

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

// GameScript::CleanupTESObjectREFRBindings  // src: PDB 1.10.155
void FUN_141416480(void* apVM)
{
    (void)apVM;
    AllocationTagScope scope(23);
    AnimCallbackMgr* mgr = DAT_145adc8f8;
    if (mgr)
    {
        FUN_1412ce4c0(&mgr->kWaitingObjects, FUN_1412d2cd0, true);
        DAT_145adc8f8 = 0;
    }
    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_141416480

// @f4 0x1414164f0
namespace f4m_1414164f0 {
extern BSSpinLock DAT_145adedd8;
extern BSTArrayHeapAllocator DAT_145adede0;
extern uint32_t DAT_145adedf0;

void FUN_1400244d0(BSSpinLock* lock, int flags);

void FUN_1414164f0()
{
    FUN_1400244d0(&DAT_145adedd8, 0);

    if (DAT_145adede0.data != nullptr)
    {
        DAT_145adede0.Deallocate();
        DAT_145adedf0 = 0;
    }

    uint32_t count = DAT_145adedd8.lockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        DAT_145adedd8.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145adedd8.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145adedd8.lockCount);
    }
}
}   // namespace f4m_1414164f0

// @f4 0x141416930
namespace f4m_141416930 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141416930(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141416930

// @f4 0x1414169b0
namespace f4m_1414169b0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1414169b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1414169b0

// @f4 0x141416a30
namespace f4m_141416a30 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141416a30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141416a30

// @f4 0x141416aa0
namespace f4m_141416aa0 {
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
void FUN_141418c00(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_141416aa0(const void* form, IVirtualMachine* vm)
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
            if (vm->GetScriptObjectType(0x40, typeInfo))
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
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_141418c00(&object, form, vm->GetObjectHandlePolicy(), vm);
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
}   // namespace f4m_141416aa0

// @f4 0x141416d10
namespace f4m_141416d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141416d10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141416d10

// @f4 0x141416d60
namespace f4m_141416d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141416d60(ManagedObject* const& object)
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
}   // namespace f4m_141416d60

// @f4 0x141416de0
namespace f4m_141416de0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141416de0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141416de0

// @f4 0x141416e00
namespace f4m_141416e00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141416e00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141416e00

// @f4 0x141416e70
namespace f4m_141416e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141416e70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141416e70

// @f4 0x141416ec0
namespace f4m_141416ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141416ec0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141416ec0
