// src/f4staging/f4blk_140030000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14003f040
namespace f4m_14003f040 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14003f040(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14003f040

// @f4 0x14003f0c0
namespace f4m_14003f0c0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14003f0c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14003f0c0

// @f4 0x14003f140
namespace f4m_14003f140 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14003f140(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14003f140

// @f4 0x14003f1d0
namespace f4m_14003f1d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14003f1d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14003f1d0

// @f4 0x14003f220
namespace f4m_14003f220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14003f220(ManagedObject* const& object)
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
}   // namespace f4m_14003f220

// @f4 0x14003f280
namespace f4m_14003f280 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14003f280(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14003f280

// @f4 0x14003f2d0
namespace f4m_14003f2d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14003f2d0(ManagedObject* const& object)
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
}   // namespace f4m_14003f2d0

// @f4 0x14003f350
namespace f4m_14003f350 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14003f350(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14003f350

// @f4 0x14003f370
namespace f4m_14003f370 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14003f370(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14003f370

// @f4 0x14003f3e0
namespace f4m_14003f3e0 {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14003f3e0

// @f4 0x14003f420
namespace f4m_14003f420 {
extern "C" void FUN_1400115b0(void*);
struct W { void* p; };
int FUN_14003f420(W* self)
{
    FUN_1400115b0(*(void**)self->p);
    return 1;
}
}   // namespace f4m_14003f420

// @f4 0x14003f450
namespace f4m_14003f450 {
extern "C" void* FUN_140152c90(uint32_t);
extern "C" int FUN_1402f2cd0(void*, void*, void*, uint32_t);
struct Ctx { void* f0; void* f8; void* f10; void* f18; };
struct S { Ctx* ctx; };
struct Arg { uint32_t id; };
int FUN_14003f450(S* self, Arg* arg)
{
    void* p = FUN_140152c90(arg->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90) {
        Ctx* c = self->ctx;
        void* counter = c->f0;
        int r = FUN_1402f2cd0(p, c->f8, c->f10, *(uint8_t*)c->f18);
        *(int*)counter += r;
    }
    return 1;
}
}   // namespace f4m_14003f450

// @f4 0x14003f4b0
namespace f4m_14003f4b0 {
extern "C" void* FUN_140152c90(uint32_t);
extern "C" int FUN_1402f2df0(void*, void*, void*, uint32_t);
struct Ctx { void* f0; void* f8; void* f10; void* f18; };
struct S { Ctx* ctx; };
struct Arg { uint32_t id; };
int FUN_14003f4b0(S* self, Arg* arg)
{
    void* p = FUN_140152c90(arg->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90) {
        Ctx* c = self->ctx;
        void* counter = c->f0;
        int r = FUN_1402f2df0(p, c->f8, c->f10, *(uint8_t*)c->f18);
        *(int*)counter += r;
    }
    return 1;
}
}   // namespace f4m_14003f4b0

// @f4 0x14003f510
namespace f4m_14003f510 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" int FUN_14003de60(void*, void*, void*);
struct Arg { uint32_t id; };
struct S { void* field0; };
int FUN_14003f510(S* self, Arg* arg)
{
    void* p = FUN_140152c90(arg->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        return FUN_14003de60(self->field0, p, arg);
    return 1;
}
}   // namespace f4m_14003f510

// @f4 0x14003f570
namespace f4m_14003f570 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" int FUN_14003df90(void*, void*, void*);
struct Arg { uint32_t id; };
struct S { void* field0; };
int FUN_14003f570(S* self, Arg* arg)
{
    void* p = FUN_140152c90(arg->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        return FUN_14003df90(self->field0, p, arg);
    return 1;
}
}   // namespace f4m_14003f570

// @f4 0x14003f5d0
namespace f4m_14003f5d0 {
class FullNameComponent {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual const char* GetFullName() = 0;
};

extern "C" unsigned char* FUN_140152c90(uint32_t formId);

int FUN_Unknown(uint32_t*** context, const uint32_t* formId)
{
    unsigned char* form = FUN_140152c90(*formId);
    if (form && form[0x1a] == 0x90) {
        uint32_t** counter = *context;
        const char* name = reinterpret_cast<FullNameComponent*>(form + 0x48)->GetFullName();
        if (name && *name)
            ++**counter;
    }
    return 1;
}
}   // namespace f4m_14003f5d0

// @f4 0x14003f630
namespace f4m_14003f630 {
void* FUN_140152c90(uint32_t);
void FUN_1402f2f80(void*, void*, uint8_t, uint8_t);

struct SubObj {
    virtual void* vf0();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* vf7();
};

struct Obj1 {
    char pad00[0x1a];
    uint8_t flag1a;
    char pad1b[0x2d];
    SubObj sub;
};

struct Inner {
    void* ptr0;
    void* ptr8;
    void* ptr10;
};

struct Self {
    Inner* inner;
};

int FUN_14003f630(Self* self, uint32_t* arg2)
{
    Obj1* obj = (Obj1*)FUN_140152c90(*arg2);
    if (obj && obj->flag1a == 0x90) {
        Inner* in = self->inner;
        void* p2 = obj->sub.vf7();
        if (p2 && *(uint8_t*)p2) {
            FUN_1402f2f80(obj, in->ptr0, *(uint8_t*)in->ptr8, *(uint8_t*)in->ptr10);
        }
    }
    return 1;
}
}   // namespace f4m_14003f630

// @f4 0x14003f6b0
namespace f4m_14003f6b0 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" int FUN_14003e170(void*, void*, void*);
struct Arg { uint32_t id; };
struct S { void* field0; };
int FUN_14003f6b0(S* self, Arg* arg)
{
    void* p = FUN_140152c90(arg->id);
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        return FUN_14003e170(self->field0, p, arg);
    return 1;
}
}   // namespace f4m_14003f6b0

// @f4 0x14003f710
namespace f4m_14003f710 {
extern "C" {
void* FUN_140152c90(uint32_t id);
uint32_t FUN_14003e220(void* context, void* form, uint32_t* id);
}

uint32_t FUN_Unknown(void** context, uint32_t* id)
{
    void* form = FUN_140152c90(*id);
    if (form && static_cast<const uint8_t*>(form)[0x1A] == 0x90)
        return FUN_14003e220(*context, form, id);

    return 1;
}
}   // namespace f4m_14003f710

// @f4 0x14003f770
namespace f4m_14003f770 {
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int aiFormID);
    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;         // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;    // 0x1a
};

namespace BSContainer
{
    enum ForEachResult
    {
        STOP = 0,
        CONTINUE = 1
    };
}

struct ObjectInstanceSearch
{
    bool* pbFound;
    TESForm* pTarget;
};

// src: PC_PDB_2019 0x14003f770
struct lambda_5b40e9bd10bb74aa54bc2cb1dfd234a1
{
    ObjectInstanceSearch& rCapture;
    BSContainer::ForEachResult operator()(unsigned int* apID) const;
};

BSContainer::ForEachResult lambda_5b40e9bd10bb74aa54bc2cb1dfd234a1::operator()(unsigned int* apID) const
{
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    TESForm* pForm = TESForm::GetFormByNumericID(*apID);
    if (pForm && pForm->cFormType == 0x90)
    {
        ObjectInstanceSearch* s = &rCapture;
        *s->pbFound = pForm->iFormID == s->pTarget->iFormID;
        eResult = *s->pbFound ? BSContainer::STOP : BSContainer::CONTINUE;
    }
    return eResult;
}
}   // namespace f4m_14003f770

// @f4 0x14003f7e0
namespace f4m_14003f7e0 {
// src: modding community (F4SE TESForm, formType at 0x1a)
struct TESForm
{
    uint8_t unknown000[0x1a];
    uint8_t formType;
};

struct SearchState
{
    void** found;
    void* target;
};

struct FormVisitor
{
    SearchState* state;
};

TESForm* FUN_140152c90(uint32_t formID);  // LookupFormByID (src: F4SE 0.6.23 GameForms.cpp)
void* FUN_140154b60(TESForm* form, uint32_t signature);
void FUN_1400404c0(void* entries, void* target);

int FUN_14003f7e0(FormVisitor* visitor, const uint32_t& formID)
{
    TESForm* form = FUN_140152c90(formID);
    if (form != NULL && form->formType == 0x90)
    {
        SearchState* state = visitor->state;
        char* record = static_cast<char*>(FUN_140154b60(form, 'APPA'));
        if (record != NULL)
        {
            *state->found = record;
            FUN_1400404c0(record + 8, state->target);
            *state->found = NULL;
        }
    }
    return 1;
}
}   // namespace f4m_14003f7e0

// @f4 0x14003f8c0
namespace f4m_14003f8c0 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BGSMod
{
public:
    char m_pad0[0x10];
    unsigned int uiFlags;  // 0x10
};

// One attached mod's entry in the instance data.
struct ModData
{
    unsigned int uiFormID;     // 0x00
    unsigned char ucIndex;     // 0x04
    unsigned char ucRank;      // 0x05
    bool bDisabled;            // 0x06
};

// What the search is looking for, and where the answer goes.
struct ModSearch
{
    unsigned char* pucFound;          // 0x00 (nonzero once found)
    const BGSMod* pMod;               // 0x08
    const unsigned int* puiIndex;     // 0x10
    const unsigned char* pucRank;     // 0x18
};

// The visitor of BGSObjectInstanceExtra's mod list.
struct FindModVisitor
{
    BSContainer::ForEachResult FUN_14003f8c0(const BGSMod& arMod, const ModData& arData) const;

    const bool* pbSkipFlagged;  // 0x00
    ModSearch* pSearch;         // 0x08
};

// The lambda in BGSObjectInstanceExtra.cpp that looks for one attached mod (form, index and rank).
// src: PC_PDB_2019 0x14003f8c0 (<lambda_5951aca1388a00635966e2a8027c4f73>::operator(), params arMod, arData)
// Q14: the flag test masks bit 7 with the result variable (the game tests it against the register holding 1), and the
// found flag is stored as a byte from that variable; both are written to give the game's register use.
BSContainer::ForEachResult FindModVisitor::FUN_14003f8c0(const BGSMod& arMod, const ModData& arData) const
{
    unsigned int uiResult = 1;
    if (!arData.bDisabled)
    {
        if (*pbSkipFlagged && ((unsigned char)uiResult & (unsigned char)(arMod.uiFlags >> 7)) != 0)
            return (BSContainer::ForEachResult)uiResult;
        ModSearch* pS = pSearch;
        if (pS->pMod == &arMod && *pS->puiIndex == arData.ucIndex)
        {
            if (*pS->pucRank != arData.ucRank)
                uiResult = 0;
        }
        else
            uiResult = 0;
        *pS->pucFound = (unsigned char)uiResult;
        return (BSContainer::ForEachResult)(*pS->pucFound == 0);
    }
    return (BSContainer::ForEachResult)uiResult;
}
}   // namespace f4m_14003f8c0

// @f4 0x14003f940
namespace f4m_14003f940 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14003f940(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14003f940

// @f4 0x14003f960
namespace f4m_14003f960 {
struct Form_14003f960
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14003f960
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_14003f960** form);

struct Functor_14003f960
{
    const uint8_t* formType;
    Collector_14003f960** collector;

    uint32_t operator()(Form_14003f960** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_14003f960(Functor_14003f960* self, Form_14003f960** form)
{
    return (*self)(form);
}
}   // namespace f4m_14003f960

// @f4 0x14003f9b0
namespace f4m_14003f9b0 {
// src: PC_PDB_2019 (TESForm: its flags at 0x10, its type at 0x1a)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    bool GetFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }

    char cData00[0x10];
    unsigned int iFormFlags;   // 0x10
    char cData14[0x1a - 0x14];
    unsigned char cFormType;   // 0x1a
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// One attached mod of an object instance: the mod's form ID, its attach index and rank, and whether it is off.
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

struct ModEntry
{
    unsigned int uiModID;          // 0x00
    unsigned char ucAttachIndex;   // 0x04
    unsigned char ucRank;          // 0x05
    bool bDisabled;                // 0x06
};

// The visitor that applies one mod to the instance (defined further on in the file).
struct ApplyModVisitor
{
    BSContainer::ForEachResult FUN_14003e7f0(BGSMod::Attachment::Mod* apMod, unsigned int aucAttachIndex, unsigned char aucRank) const;
};

// What the outer visitor captured: whether flagged mods are skipped, and where the mods go.
struct ModVisitorCaptures
{
    const bool& rbSkipFlagged;   // 0x00
    const ApplyModVisitor& rApplyMod;          // 0x08

    BSContainer::ForEachResult operator()(TESForm* apForm, const ModEntry& arData) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (!arData.bDisabled && (!rbSkipFlagged || !apForm->GetFlag(7)))
            eResult = rApplyMod.FUN_14003e7f0(reinterpret_cast<BGSMod::Attachment::Mod*>(apForm), arData.ucAttachIndex, arData.ucRank);
        return eResult;
    }
};

// Hands each enabled mod of the instance on, skipping flagged mods when asked.
// src: PC_PDB_2019 0x14003f9b0
struct ModEntryVisitor
{
    const ModVisitorCaptures& rCaptures;

    BSContainer::ForEachResult operator()(const ModEntry& arData) const;
};

BSContainer::ForEachResult ModEntryVisitor::operator()(const ModEntry& arData) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    TESForm* pForm = TESForm::GetFormByNumericID(arData.uiModID);
    if (pForm && pForm->cFormType == 0x90)
        eResult = rCaptures(pForm, arData);
    return eResult;
}
}   // namespace f4m_14003f9b0

// @f4 0x14003fa40
namespace f4m_14003fa40 {
struct Form
{
    const void* dispatch;
    const void* sourceFile;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

struct FormEntry
{
    uint32_t formId;
    uint16_t index;
    bool ignored;
};

struct FormVisitContext;
struct FormVisitor
{
    FormVisitContext* context;

    uint32_t FUN_14003fa40(const FormEntry& entry);
};

Form* FUN_140152c90(uint32_t id);
uint32_t FUN_14003f8c0(FormVisitContext* context, Form* form, const FormEntry& entry);

uint32_t FormVisitor::FUN_14003fa40(const FormEntry& entry)
{
    Form* form = FUN_140152c90(entry.formId);
    if (form && form->type == 0x90)
    {
        return FUN_14003f8c0(context, form, entry);
    }
    return 1;
}
}   // namespace f4m_14003fa40

// @f4 0x14003fa90
namespace f4m_14003fa90 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_14003fa90(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_14003fa90

// @f4 0x14003faf0
namespace f4m_14003faf0 {
struct Element_14003faf0
{
    Element_14003faf0(void* firstValue, void* secondValue) : first(firstValue), second(secondValue), flags(0) {}

    void* first;                // 0x00
    void* second;               // 0x08
    uint32_t flags;             // 0x10
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_14003faf0* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_14003faf0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t FUN_14003faf0(ScrapArray_14003faf0* array, void* first, void* second)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_14003faf0));
    if (index != 0xffffffff)
        new (array->data + index) Element_14003faf0(first, second);
    return index;
}
}   // namespace f4m_14003faf0

// @f4 0x14003fb70
namespace f4m_14003fb70 {
struct ObjectInterface
{
    const void* dispatch;
};

struct InterfaceOwner
{
    const void* dispatch;
    uint64_t objectState;
    ObjectInterface interfaceView;

    ObjectInterface* GetInterface() { return &interfaceView; }
};

struct InterfacePointer
{
    ObjectInterface* value;

    explicit InterfacePointer(InterfaceOwner* owner)
        : value(owner ? owner->GetInterface() : 0) {}
};

struct ScrapArray;
struct AllocatorFunctorVTable;
extern const AllocatorFunctorVTable DAT_142c49db8;

struct ScrapAllocatorFunctor
{
    const AllocatorFunctorVTable* vtable;
    ScrapArray* array;
};

uint32_t FUN_141b10d80(uint32_t* size, ScrapAllocatorFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);

struct ScrapArray
{
    void* scrapHeap;
    InterfacePointer* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    uint32_t FUN_14003fb70(InterfaceOwner* owner);
};

uint32_t ScrapArray::FUN_14003fb70(InterfaceOwner* owner)
{
    ScrapAllocatorFunctor allocator = { &DAT_142c49db8, this };
    uint32_t index = FUN_141b10d80(&size, &allocator, capacity, sizeof(InterfacePointer));
    if (index != UINT32_MAX)
        new (entries + index) InterfacePointer(owner);
    return index;
}
}   // namespace f4m_14003fb70

// @f4 0x14003fbf0
namespace f4m_14003fbf0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_14003fbf0(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_14003fbf0

// @f4 0x14003fcb0
namespace f4m_14003fcb0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14003fcb0: hash a 64-bit value with the supplied seed.
uint32_t FUN_14003fcb0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14003fcb0

// @f4 0x14003fcd0
namespace f4m_14003fcd0 {
extern "C" void FUN_141b10830(uint32_t*, void*, uint32_t);
uint32_t FUN_14003fcd0(void** a1, uint32_t a2, uint32_t a3)
{
    uint32_t out;
    FUN_141b10830(&out, *a1, a2);
    return out;
}
}   // namespace f4m_14003fcd0

// @f4 0x14003fdd0
namespace f4m_14003fdd0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14003fdd0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14003fdd0Functor {
    const void* const* vtable;
    Unknown14003fdd0Allocator* allocator;
};

class Unknown14003fdd0Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown14003fdd0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_140044460(Unknown14003fdd0Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown14003fdd0Iterator {
public:
    explicit Unknown14003fdd0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14003fdd0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14003fdd0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown14003fdd0Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown14003fdd0Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14003fdd0Iterator<void*>(first);
    }
    Unknown14003fdd0Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14003fdd0Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown14003fdd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown14003fdd0Array& other) const;

    Unknown14003fdd0Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown14003fdd0Array::CopyTo(Unknown14003fdd0Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_140044460(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown14003fdd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_14003fdd0
