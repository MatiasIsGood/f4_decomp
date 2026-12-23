// src/f4staging/f4blk_140cd0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x140cdc660
namespace f4m_140cdc660 {
extern "C" {
void FUN_140d069a0(void* obj);
void FUN_140d06340(void* obj);
bool FUN_140cdc6f0(void* self, void* arg, void* buffer);
void FUN_141b14580(void* holder, void* entries);
void FUN_140d069d0(void* obj);
}

class BGSLoadFormBuffer {
public:
    BGSLoadFormBuffer() {}
    virtual void unusedVirtual();

    void* entries;     // +0x08
    void* holder;      // +0x10
    uint32_t field18;  // +0x18
    void* field20;     // +0x20
};

bool FUN_140cdc660(void* self, void* arg)
{
    char storage[0x28];
    FUN_140d069a0(storage);
    char other[0x28];
    FUN_140d06340(other);
    BGSLoadFormBuffer* buffer = new (storage) BGSLoadFormBuffer;
    bool result = FUN_140cdc6f0(self, arg, buffer);
    FUN_141b14580(buffer->holder, buffer->entries);
    buffer->entries = nullptr;
    buffer->holder = nullptr;
    buffer->field18 = 0;
    buffer->field20 = nullptr;
    FUN_140d069d0(buffer);
    return result;
}
}   // namespace f4m_140cdc660

// @f4 0x140cdc6f0
namespace f4m_140cdc6f0 {
class TESForm;
class BGSSaveLoadGame;
class BGSSaveLoadFormInfo;
class BGSSaveLoadChangesMap;
class BGSLoadFormData { unsigned char data[16]; };
class BGSChangeFlags { public: unsigned flags; };
class BGSLoadFormBuffer {
public:
    unsigned char buffer[40];
    BGSLoadFormData formData;
    TESForm* form;
    BGSChangeFlags flags;
};
struct FormMethods {
    void* baseMethods[18];
    void (*LoadGame)(TESForm*, BGSLoadFormBuffer*);
    void* otherMethods[39];
    const char* (*GetEditorID)(TESForm*);
};
class TESForm {
public:
    FormMethods* methods;
    void* sourceFiles;
    unsigned flags, formID;
    unsigned short changeFlags;
    unsigned char formType;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm { public: unsigned char cellData[32]; unsigned char cellFlags; };
class TESObjectREFR : public TESForm {
public:
    unsigned char referenceData[152];
    TESObjectCELL* parentCell;
    unsigned char rotation[16];
    NiPoint3 location;
};
class BGSUnloadedFormBuffer { public: BGSSaveLoadFormInfo* buffer; };
class BGSFormChanges {
public:
    BGSChangeFlags flags;
    BGSUnloadedFormBuffer unloaded;
    BGSFormChanges() { flags.flags = 0; unloaded.buffer = 0; }
};
class BGSSaveLoadReferencesMap { unsigned char mapData[152]; };
struct FormDataArrayType : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(BGSLoadFormData* const& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(item));
        BGSLoadFormData** slot = static_cast<BGSLoadFormData**>(data) + index;
        new (slot) BGSLoadFormData*(item);
    }

};
class BGSSaveLoadGame {
public:
    unsigned char savedFilesAndQueues[224];
    BGSSaveLoadReferencesMap ReferencesMap;
    unsigned char mapsAndHistory[448];
    FormDataArrayType FormDataArray;
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    unsigned iGlobalFlags;
    bool GetFlag(unsigned bit) const { return ((iGlobalFlags >> bit) & 1) != 0; }
    bool LoadForm(TESForm* apForm, BGSLoadFormBuffer& arBuffer);
};
struct FormTypeInfo { const char* code; const char* name; unsigned id; };
extern FormTypeInfo DAT_1436d67d0[];
extern __declspec(thread) unsigned DAT_146a8c8bc;
extern bool FUN_140cd8160(BGSSaveLoadChangesMap *self, unsigned int aiFormID, class BGSFormChanges & arChanges);
extern int FUN_140cff550(BGSSaveLoadFormInfo *self);
extern void FUN_140cd9da0(char const * arg0, ...);
extern bool FUN_140cd8810(BGSSaveLoadChangesMap *self, unsigned int aiFormID);
extern void FUN_140d0abd0(BGSUnloadedFormBuffer *self, class BGSLoadFormBuffer & arBuffer);
extern void FUN_140cd8720(BGSSaveLoadChangesMap *self, unsigned int aiFormID, class BGSFormChanges const & arChanges);
extern int FUN_140ceb4a0(class BGSLoadFormBuffer * apLoadGameBuffer, class TESForm * apForm, class BGSChangeFlags aiChangeFlags);
extern class BGSLoadFormData * FUN_140ce30e0(BGSLoadFormData const *self);
extern class TESWorldSpace * FUN_14040f290(TESObjectREFR const *self);
extern void FUN_140ce3cb0(BGSSaveLoadReferencesMap *self, unsigned int aiCellID, unsigned int aiReferenceID);
extern void FUN_140cfd030(BGSSaveLoadReferencesMap *self, unsigned int aiWorldSpaceID, unsigned int aiReferenceID, class NiPoint3 const & arReferenceLocation);
extern bool FUN_140ce3bc0(BGSSaveLoadReferencesMap *self, unsigned int aiFormID);
extern bool FUN_14010d530(BGSSaveLoadGame *self, bool abValue);
extern bool FUN_14010d770(BGSSaveLoadGame *self, bool abValue);

// src: PC_PDB_2019 0x140cdc6f0
bool BGSSaveLoadGame::LoadForm(TESForm* apForm, BGSLoadFormBuffer& arBuffer) {
    if (GetFlag(1)) return false;
    unsigned formID = apForm->formID;
    bool loaded = false;
    BGSFormChanges changes;
    if (FUN_140cd8160(pChangesMap, formID, changes) && changes.unloaded.buffer) {
        int savedType = FUN_140cff550(changes.unloaded.buffer);
        if (apForm->formType != savedType) {
            const char* currentName = DAT_1436d67d0[apForm->formType].name;
            const char* savedName = savedType < 159 ? DAT_1436d67d0[savedType].name : "";
            FUN_140cd9da0("(Load Error) Form '%s' (%08X) was saved with form type %s, but currently has form type %s.  Its loading will be skipped.",
                apForm->methods->GetEditorID(apForm), formID,
                savedName, currentName);
            FUN_140cd8810(pChangesMap, formID);
            return false;
        }
        bool allowChanges = !(DAT_146a8c8bc & 1);
        DAT_146a8c8bc |= 1;
        bool loading = ((DAT_146a8c8bc >> 3) & 1) != 0;
        DAT_146a8c8bc |= 8;
        FUN_140d0abd0(&changes.unloaded, arBuffer);
        FUN_140cd8720(pChangesMap, formID, changes);
        arBuffer.form = apForm;
        arBuffer.flags = changes.flags;
        apForm->flags |= 0x200000;
        int initialType = FUN_140ceb4a0(&arBuffer, apForm, changes.flags);
        apForm->methods->LoadGame(apForm, &arBuffer);
        FormDataArray.Add(FUN_140ce30e0(&arBuffer.formData));
        if (initialType == 5 || initialType == 6) {
            TESObjectREFR* ref = static_cast<TESObjectREFR*>(apForm);
            TESObjectCELL* cell = ref->parentCell;
            TESWorldSpace* world = FUN_14040f290(ref);
            if (cell && ((cell->cellFlags & 1) || cell->HasFlag(13)))
                FUN_140ce3cb0(&ReferencesMap, cell->formID, formID);
            else if (world)
                FUN_140cfd030(&ReferencesMap, world->formID, formID, ref->location);
            else
                FUN_140cd9da0("FORMS: No Worldspace or Cell could not be found while loading reference '%s' (%08X)", apForm->methods->GetEditorID(apForm), formID);
            if (initialType == 6)
                FUN_140ce3bc0(&ReferencesMap, formID);
        }
        FUN_14010d530(this, loading);
        FUN_14010d770(this, allowChanges);
        loaded = true;
    }
    return loaded;
}
}   // namespace f4m_140cdc6f0

// @f4 0x140cdc9b0
namespace f4m_140cdc9b0 {
void FUN_140cfd350(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cdc9b0(char* arg0, void* arg1)
{
    FUN_140cfd350((arg0 + 0xE0), arg1, 0);
}
}   // namespace f4m_140cdc9b0

// @f4 0x140cdccb0
namespace f4m_140cdccb0 {
class TESObjectREFR;
class Projectile;
class Explosion;

// src: PC_PDB_2019 (TESForm, reduced). Slot 51 returns this for references and null for every other form.
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual TESObjectREFR* AsReference();  // slot 51

    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }

    void* pSourceFiles;               // 08 (BaseFormComponent vtable at 00)
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

// src: reasoned names. Slots 180/182 return this only in Explosion / Projectile and its subclasses;
// slot 216 in Projectile reports that its form id was not created at run time.
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual Explosion* IsExplosion();   // slot 180
    virtual void VirtualSlot181();
    virtual Projectile* IsProjectile(); // slot 182
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual bool IsLoadedFromFile();    // slot 216
};

class BGSSaveLoadGame
{
public:
    bool ShouldUnloadForm(TESForm* apForm);
};

// src: PC_PDB_2019 0x140cdccb0
// Temporary forms are never unloaded; references stay loaded when they are run-time projectiles,
// explosions or flagged in game.
bool BGSSaveLoadGame::ShouldUnloadForm(TESForm* apForm)
{
    if (apForm->IsTemporary())
        return false;
    TESObjectREFR* pRef = apForm->AsReference();
    if (pRef)
    {
        if (pRef->IsProjectile() && !pRef->IsLoadedFromFile())
            return false;
        if (pRef->IsExplosion() || (pRef->sInGameFormFlags & 1))
            return false;
    }
    return true;
}
}   // namespace f4m_140cdccb0

// @f4 0x140cdcd40
namespace f4m_140cdcd40 {
struct SaveForm;
struct LoadContext;

struct DeferredForms
{
    std::aligned_storage<0x48, 8>::type formLists;
};

struct FormLoadQueue
{
    std::aligned_storage<0x30, 8>::type queueState;
    DeferredForms deferred;
    uint32_t count;
};

struct LoadContinuation
{
    SaveForm* form;
    LoadContext* context;
};

struct SaveGame
{
    std::aligned_storage<0xe0, 8>::type saveState;
    std::aligned_storage<0x280, 8>::type formIndex;
    uint32_t flags;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern __declspec(thread) uint32_t DAT_146a8c8bc;

bool FUN_140cdc6f0(SaveGame* save, SaveForm* form, LoadContext* context);
void FUN_140cd7b80(FormLoadQueue* queue);
void FUN_140cfd120(void* formIndex, SaveForm* form, FormLoadQueue* queue);
void FUN_140cd7bb0(FormLoadQueue* queue, bool load);
void FUN_140ce1020(DeferredForms* forms, const LoadContinuation& continuation);
void FUN_140cd7ba0(FormLoadQueue* queue);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_140cdcd40(SaveGame* save, SaveForm* form, LoadContext* context)
{
    AllocationContext allocation;
    allocation.Enter(0x67);
    if (!(static_cast<uint8_t>(save->flags >> 1) & 1))
    {
        FUN_140cdc6f0(save, form, context);
        FormLoadQueue queue;
        FUN_140cd7b80(&queue);
        FUN_140cfd120(&save->formIndex, form, &queue);
        DAT_146a8c8bc |= 2;
        FUN_140cd7bb0(&queue, true);
        DAT_146a8c8bc &= ~2u;
        const LoadContinuation continuation = {form, context};
        FUN_140ce1020(&queue.deferred, continuation);
        FUN_140cd7ba0(&queue);
    }
    allocation.Leave();
}
}   // namespace f4m_140cdcd40

// @f4 0x140cdce20
namespace f4m_140cdce20 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void FUN_140ce3500(void*);

void FUN_140cdce20(Object* apArg1)
{
    FUN_140ce3500(&apArg1->me0);
}
}   // namespace f4m_140cdce20

// @f4 0x140cdce40
namespace f4m_140cdce40 {
extern __declspec(thread) uint8_t DAT_146a8c8bc;   // thread flags
extern void* DAT_1458cf080;

bool FUN_14011b060(void* dataHandler, uint32_t formId);
bool FUN_1403f4da0(void* p);

struct Target_140cdce40
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void S8();
    virtual void S9();
    virtual void S10();
    virtual void S11();
    virtual void S12();
    virtual void S13();
    virtual void S14();
    virtual void S15();
    virtual void S16();
    virtual void S17();
    virtual void S18();
    virtual void S19();
    virtual void S20();
    virtual void S21();
    virtual void S22();
    virtual void S23();
    virtual void S24();
    virtual void S25();
    virtual void S26();
    virtual void S27();
    virtual void S28();
    virtual void S29();
    virtual void S30();
    virtual void S31();
    virtual void S32();
    virtual void S33();
    virtual void S34();
    virtual void S35();
    virtual void S36();
    virtual void S37();
    virtual void S38();
    virtual void S39();
    virtual void S40();
    virtual void S41();
    virtual void S42();
    virtual void S43();
    virtual void S44();
    virtual void S45();
    virtual void S46();
    virtual void S47();
    virtual void S48();
    virtual void S49();
    virtual void S50();
    virtual void* GetP();
    char pad[0x10 - 8];
    uint32_t flags;
    uint32_t formId;
};

struct Owner_140cdce40
{
    char pad[0x360];
    uint8_t flags360;

    bool FUN_140cdce40(Target_140cdce40* obj, bool force);
};

static inline bool NotBit0(uint8_t v) { return (~v) & 1; }
static inline bool IsBit(uint32_t v, int n) { return (v >> n) & 1; }

bool Owner_140cdce40::FUN_140cdce40(Target_140cdce40* obj, bool force)
{
    if ((NotBit0(DAT_146a8c8bc) && NotBit0(flags360)) || force)
    {
        uint32_t f = obj->flags;
        if (IsBit(f, 14))
            return false;
        uint32_t id = obj->formId;
        if (id == 0)
            return false;
        if (IsBit(f, 5))
        {
            if (FUN_14011b060(DAT_1458cf080, id))
            {
                void* p = obj->GetP();
                if (!p)
                    return false;
                if (!FUN_1403f4da0(p))
                    return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140cdce40

// @f4 0x140cdcee0
namespace f4m_140cdcee0 {
class TESForm { public: char pad[0x14]; uint32_t iFormID; };
class BGSChangeFlags { public: int iFlags; };
class BGSSaveLoadChangesMap { public: void AddChangeFlags(uint32_t aiFormID, BGSChangeFlags aChanges); };
class BGSSaveLoadGame {
public:
    char pad[0x350];
    BGSSaveLoadChangesMap* pChangesMap;
    bool ShouldAddChanges(TESForm* apForm, bool abForceAdd);
    bool AddChange(TESForm* apForm, BGSChangeFlags aiChanges, bool abForceAdd);
};

// src: PC_PDB_2019 0x140cdcee0
bool BGSSaveLoadGame::AddChange(TESForm* apForm, BGSChangeFlags aiChanges, bool abForceAdd) {
    if (!ShouldAddChanges(apForm, abForceAdd)) return false;
    pChangesMap->AddChangeFlags(apForm->iFormID, aiChanges);
    return true;
}
}   // namespace f4m_140cdcee0

// @f4 0x140cdcf40
namespace f4m_140cdcf40 {
// Which parts of a form changed.  src: modding community (Buffout 4 PDB)
struct BGSChangeFlags {
    uint32_t flags;
};

// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community
};

// The change records of a save.  src: modding community (Buffout 4 PDB)
class BGSSaveLoadChangesMap {
public:
    // BGSSaveLoadChangesMap::CheckChangeFlags  // src: modding community (Buffout 4 PDB)
    bool FUN_140cd8290(uint32_t formID, BGSChangeFlags flags);
};

// The save/load manager.  src: modding community (Buffout 4 PDB)
class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);

    uint8_t pad000[0x350];
    BGSSaveLoadChangesMap* changesMap;  // src: reasoned
};

// Whether the form has any of these changes recorded.  src: modding community (Buffout 4 PDB)
bool BGSSaveLoadGame::GetChange(TESForm* form, BGSChangeFlags flags)
{
    return changesMap->FUN_140cd8290(form->formID, flags);
}
}   // namespace f4m_140cdcf40

// @f4 0x140cdcf60
namespace f4m_140cdcf60 {
struct FUN_140cdcf60_Part;
struct FUN_140cdcf60_ID
{
    uint32_t value;
};
bool FUN_140cd8290(FUN_140cdcf60_Part* part, FUN_140cdcf60_ID id);

// A record passed by value (the caller makes the copy).
struct FUN_140cdcf60_Form
{
    uint8_t  unk00[0x14];
    FUN_140cdcf60_ID formID; // 0x14
};

// A form pointer wrapped in a struct, passed by value.
struct FUN_140cdcf60_FormPtr
{
    const FUN_140cdcf60_Form* form;
};

// Reasoned: asks the part (0x358) about the form's id; false without one.
struct FUN_140cdcf60_Object
{
    bool FUN_140cdcf60(FUN_140cdcf60_FormPtr form) const;

    uint8_t             unk00[0x358];
    FUN_140cdcf60_Part* part; // 0x358
};

bool FUN_140cdcf60_Object::FUN_140cdcf60(FUN_140cdcf60_FormPtr form) const
{
    if (part)
        return FUN_140cd8290(part, form.form->formID);
    return false;
}
}   // namespace f4m_140cdcf60

// @f4 0x140cdcf90
namespace f4m_140cdcf90 {
void FUN_140cd81c0(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140cdcf90(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg2 + 0x14));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x350));
    FUN_140cd81c0(value2, arg1, value1);
    return arg1;
}
}   // namespace f4m_140cdcf90

// @f4 0x140cdcfc0
namespace f4m_140cdcfc0 {
extern __declspec(thread) uint8_t DAT_146a8c8bc;

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint8_t state;
};

struct Item {
    bool IsExcluded() const throw() { return (flags >> 14) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

// Whether the item may be handled now: not while the thread or the owner is busy, and not an excluded item.
bool FUN_140cdcfc0(Owner* owner, Item* item)
{
    if ((static_cast<uint8_t>(~DAT_146a8c8bc) & 1) && (static_cast<uint8_t>(~owner->state) & 1) && !item->IsExcluded()) {
        return true;
    }
    return false;
}
}   // namespace f4m_140cdcfc0
