// src/f4staging/f4blk_1413f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSScript_IVirtualMachine.h"
#include <stdint.h>

// @f4 0x1413f4080
namespace f4m_1413f4080 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1413f4080(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413f4080

// @f4 0x1413f40d0
namespace f4m_1413f40d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413f40d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413f40d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413f40d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1413f40d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1413f40d0(void* context, Entry1413f40d0** item)
{
    EntryManager1413f40d0* manager = DAT_1458cd0a0;
    Entry1413f40d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413f40d0

// @f4 0x1413f4120
namespace f4m_1413f4120 {
extern void* DAT_145aa4288;

uint16_t FUN_1400f95e0(void*, void*);

uint32_t FUN_1413f4120(void*, void*, void* object)
{
    return FUN_1400f95e0(DAT_145aa4288, object);
}
}   // namespace f4m_1413f4120

// @f4 0x1413f4150
namespace f4m_1413f4150 {
extern uint8_t DAT_142da59f0;
uint32_t FUN_1405b4000(void *object);
void FUN_141359110(void *object, void *data, void *first, uint32_t second,
                   int mode);

uint32_t FUN_1413f4150(void *first, uint32_t second, void *third) {
  uint32_t flags =
      *reinterpret_cast<uint32_t *>(static_cast<char *>(third) + 0x70);
  bool enabled = static_cast<bool>((flags >> 5) & 1);
  if (enabled) {
    return FUN_1405b4000(third);
  }
  FUN_141359110(third, &DAT_142da59f0, first, second, 2);
  return 0;
}
}   // namespace f4m_1413f4150

// @f4 0x1413f41a0
namespace f4m_1413f41a0 {
class BGSOutfit;
class TESNPC : public TESForm
{
};
void FUN_1405b4ee0(TESNPC* apBase, BGSOutfit* apSleepOutfit);
void FUN_1405b4ec0(TESNPC* apBase, BGSOutfit* apDefaultOutfit);

namespace GameScript {

void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: STRING "SetOutfit" (native function of the script class ActorBase)
void mem_ActorBase_SetOutfit(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESNPC* apBase, BGSOutfit* apOutfit, bool abSleepOutfit)
{
    if (apOutfit)
    {
        if (abSleepOutfit)
            FUN_1405b4ee0(apBase, apOutfit);
        else
            FUN_1405b4ec0(apBase, apOutfit);
    }
    else
        LogFormError(apBase, "Cannot set sleep or default outfit to None", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}
}   // namespace f4m_1413f41a0

// @f4 0x1413f41f0
namespace f4m_1413f41f0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 45 as "ActorBase".  src: STRING "ActorBase"
void FUN_1413f41f0(Holder* holder)
{
    holder->sink->Report(45, "ActorBase");
}
}   // namespace f4m_1413f41f0

// @f4 0x1413f4d20
namespace f4m_1413f4d20 {
struct Record_1413f4d20
{
    unsigned char unknown[0x240];
    unsigned __int64 value;
};

unsigned __int64 FUN_1413f4d20(void*, void*, const Record_1413f4d20* self)
{
    return self->value;
}
}   // namespace f4m_1413f4d20

// @f4 0x1413f4d30
namespace f4m_1413f4d30 {
struct Record_1413f4d30
{
    unsigned char unknown[0x250];
    unsigned __int64 value;
};

unsigned __int64 FUN_1413f4d30(void*, void*, const Record_1413f4d30* self)
{
    return self->value;
}
}   // namespace f4m_1413f4d30

// @f4 0x1413f4d40
namespace f4m_1413f4d40 {
struct Record_1413f4d40
{
    unsigned char unknown[0x1b8];
    unsigned __int64 value;
};

unsigned __int64 FUN_1413f4d40(void*, void*, const Record_1413f4d40* self)
{
    return self->value;
}
}   // namespace f4m_1413f4d40

// @f4 0x1413f4d50
namespace f4m_1413f4d50 {
class ScriptFormValue;
class FormValueData;

uint16_t FUN_1401497f0(const FormValueData* data);

// src: reasoned name from returning the scaled 16-bit value in the form data.
uint32_t ReadScaledFormValue(void*, void*, const ScriptFormValue* form)
{
    const FormValueData* data = reinterpret_cast<const FormValueData*>(
        reinterpret_cast<const unsigned char*>(form) + 0x68);
    return FUN_1401497f0(data);
}
}   // namespace f4m_1413f4d50

// @f4 0x1413f4d70
namespace f4m_1413f4d70 {
struct Record_1413f4d70
{
    unsigned char unknown[0x76];
    unsigned short value;
};

unsigned short FUN_1413f4d70(void*, void*, const Record_1413f4d70* self)
{
    return self->value;
}
}   // namespace f4m_1413f4d70

// @f4 0x1413f4d80
namespace f4m_1413f4d80 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1405a2560(void*, void*, void*);

void FUN_1413f4d80(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405a2560(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413f4d80

// @f4 0x1413f4d90
namespace f4m_1413f4d90 {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

enum { ACTOR_BASE_ESSENTIAL = 0x2 };

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual void CopyFromTemplateForms();   // slot 7
    virtual bool GetIsGhost() const;        // slot 8
    virtual bool GetInvulnerable() const;   // slot 9
    void SetFlag(unsigned int auiFlag, bool abSet, bool abMarkChanged);

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "IsEssential" (native function of the script class ActorBase)
bool mem_ActorBase_IsEssential(BSScript::IVirtualMachine*, unsigned int, TESNPC* apBase)
{
    return (apBase->uiActorBaseFlags & ACTOR_BASE_ESSENTIAL) ? true : false;
}

}
}   // namespace f4m_1413f4d90

// @f4 0x1413f4da0
namespace f4m_1413f4da0 {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual void CopyFromTemplateForms();   // slot 7
    virtual bool GetIsGhost() const;        // slot 8
    virtual bool GetInvulnerable() const;   // slot 9
    void SetFlag(unsigned int auiFlag, bool abSet, bool abMarkChanged);

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "IsInvulnerable" (native function of the script class ActorBase)
bool mem_ActorBase_IsInvulnerable(BSScript::IVirtualMachine*, unsigned int, TESNPC* apBase)
{
    return apBase->GetInvulnerable();
}

}
}   // namespace f4m_1413f4da0

// @f4 0x1413f4dc0
namespace f4m_1413f4dc0 {
struct Record_1413f4dc0
{
    unsigned char unknown[0x70];
    unsigned value;
};

unsigned char FUN_1413f4dc0(void*, void*, const Record_1413f4dc0* self)
{
    return (self->value & 0x800u) != 0;
}
}   // namespace f4m_1413f4dc0

// @f4 0x1413f4dd0
namespace f4m_1413f4dd0 {
struct Record_1413f4dd0
{
    unsigned char unknown[0x70];
    unsigned value;
};

unsigned char FUN_1413f4dd0(void*, void*, const Record_1413f4dd0* self)
{
    return (self->value & 0x20u) != 0;
}
}   // namespace f4m_1413f4dd0

// @f4 0x1413f4de0
namespace f4m_1413f4de0 {
// Updates the mask in the object's flags word.  src: reasoned name
extern "C" void FUN_140149720(void* aObject, unsigned int aMask,
                              unsigned char aValue, bool aFlag);

// Sets or clears the two option bits on the object's flags word.
// src: reasoned name
void FUN_1413f4de0(void* aUnused, void* aUnused2, char* aObject, unsigned char aFlag)
{
    void* flags = aObject + 0x68;

    if (aFlag)
        FUN_140149720(flags, 0x800, 0, true);

    return FUN_140149720(flags, 2, aFlag, true);
}
}   // namespace f4m_1413f4de0

// @f4 0x1413f4e30
namespace f4m_1413f4e30 {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual void CopyFromTemplateForms();   // slot 7
    virtual bool GetIsGhost() const;        // slot 8
    virtual bool GetInvulnerable() const;   // slot 9
    void SetFlag(unsigned int auiFlag, bool abSet, bool abMarkChanged);
    void SetInvulnerable(bool abInvulnerable) { SetFlag(0x80000000, abInvulnerable, true); }

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "SetInvulnerable" (native function of the script class ActorBase)
void mem_ActorBase_SetInvulnerable(BSScript::IVirtualMachine*, unsigned int, TESNPC* apBase, bool abInvulnerable)
{
    apBase->SetInvulnerable(abInvulnerable);
}

}
}   // namespace f4m_1413f4e30

// @f4 0x1413f4e50
namespace f4m_1413f4e50 {
// The flag update.  src: traced callee
extern "C" void FUN_140149720(void* sub, uint32_t mask, bool value, bool force);

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x68];
    uint8_t m_sub68;   // +0x68
};

// Updates the sub-object flags, twice when forced.  src: reasoned name
void FUN_1413f4e50(void* a1, void* a2, Self* self, bool force)
{
    void* sub = &self->m_sub68;

    if (force)
        FUN_140149720(sub, 2, false, true);

    FUN_140149720(sub, 0x800, force, true);
}
}   // namespace f4m_1413f4e50

// @f4 0x1413f4eb0
namespace f4m_1413f4eb0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413f4eb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413f4eb0

// @f4 0x1413f4f30
namespace f4m_1413f4f30 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413f4f30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413f4f30

// @f4 0x1413f4fc0
namespace f4m_1413f4fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413f4fc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413f4fc0
