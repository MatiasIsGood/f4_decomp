// src/f4staging/f4blk_1409e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>

// @f4 0x1409ea020
namespace f4m_1409ea020 {
// src: reasoned name. The functor's context: a byte at +0x4c is passed on.
struct VisitContext020 {
    char unk00[0x4c];
    uint8_t mode;  // 4C
};

void FUN_1409e8740(VisitContext020* context, void* item, uint8_t mode, bool flag);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item with the context's mode and true when
// there is one; asks to continue.
uint32_t FUN_1409ea020(VisitContext020* const* functor, void* item)
{
    if (item) {
        VisitContext020* context = *functor;
        FUN_1409e8740(context, item, context->mode, true);
    }
    return 1;
}
}   // namespace f4m_1409ea020

// @f4 0x1409ea470
namespace f4m_1409ea470 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int formID);

    void* vtable;                // 00
    void* sourceFiles;           // 08
    unsigned int formFlags;      // 10
    unsigned int formID;         // 14
    unsigned short inGameFormFlags;  // 18
    unsigned char formType;      // 1a
};

class TESRace;
class TESBoundObject;
class TBO_InstanceData;

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char type);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* pObject, bool bForce);
};

enum RESET_3D_FLAGS
{
    RESET_3D_SKIN = 4
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    void Clear3DUpdateFlag(RESET_3D_FLAGS flag);
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void SetScale(float scale);

    char pad[0xe0];
    TESBoundObject* pObjectReference;   // e0
    char pad2[0x18];
    ExtraDataList* pExtraList;          // 100
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
    void DispelPermanentMagic(bool a, bool b, bool c, bool d, bool e);
    void UpdateMagic(float delta);
    void SwitchRace(TESRace* pRace, bool a, bool b);
    void Reset3D(bool bReloadAll, unsigned int additionalFlags, bool bQueueReset, unsigned int excludeFlags);

    char pad3[0x1f8];
    AIProcess* pCurrentProcess;         // 300
};

// src: PC_PDB_2019 (ScrapHeap, reduced)
class ScrapHeap
{
public:
    void Deallocate(void* p);
};

// BSTHashMap<unsigned int, unsigned int> entry
struct RaceMapEntry
{
    unsigned int key;       // 00
    unsigned int value;     // 04
    RaceMapEntry* next;     // 08
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>, reduced)
struct RaceMap
{
    __forceinline RaceMapEntry* find(unsigned int key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        RaceMapEntry* pResult = 0;
        if (entries) {
            RaceMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned int key, unsigned int& arValue) const
    {
        RaceMapEntry* pEntry = find(key);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;      // 0c
    char unk10[0x8];
    RaceMapEntry* sentinel;     // 18
    char unk20[0x8];
    RaceMapEntry* entries;      // 28
};

// The robot workbench data: the list of robot forms and the selected one.
struct BuildABotData
{
    char unk00[0x20];
    BSTArrayHeapAllocator robots;   // 20 (BSTArray<TESForm*>)
    BSTArrayBase robotsSize;        // 30
    char unk34[0x14];
    unsigned int selected;      // 48
};

extern BuildABotData* DAT_145a5f8b0;
extern RaceMap DAT_143759a30;           // robot form ID -> race form ID
extern bool DAT_145a5f8db;
extern bool DAT_145a5f8a7;
extern void* DAT_145a5f988;             // scrap buffer
extern ScrapHeap* DAT_145a5f990;
extern unsigned int DAT_145a5f998;
extern unsigned __int64 DAT_145a5f9a0;

namespace BuildABot
{
// src: PC_PDB_2019 0x1409ea470
void ChangeRace(Actor& arRobot)
{
    BuildABotData* pData = DAT_145a5f8b0;
    if (pData && pData->selected < pData->robotsSize.size) {
        TESForm* pRobot = ((TESForm**)pData->robots.data)[pData->selected];
        if (pRobot) {
            unsigned int raceID;
            if (DAT_143759a30.GetAt(pRobot->formID, raceID)) {
                TESForm* pRace = TESForm::GetFormByNumericID(raceID);
                if (pRace && pRace->formType == 0x11) {
                    arRobot.DispelPermanentMagic(true, true, true, true, true);
                    arRobot.UpdateMagic(0.0f);
                    arRobot.SwitchRace((TESRace*)pRace, false, false);
                    arRobot.pCurrentProcess->Clear3DUpdateFlag(RESET_3D_SKIN);
                    arRobot.pExtraList->RemoveExtra(0xba);
                    arRobot.pExtraList->CreateInstanceData(arRobot.pObjectReference, true);
                    arRobot.SetScale(1.0f);
                    arRobot.Reset3D(false, 0, false, 4);
                    DAT_145a5f8db = true;
                    DAT_145a5f990->Deallocate(DAT_145a5f988);
                    DAT_145a5f988 = 0;
                    DAT_145a5f990 = 0;
                    DAT_145a5f998 = 0;
                    DAT_145a5f9a0 = 0;
                    DAT_145a5f8a7 = false;
                }
            }
        }
    }
}
}
}   // namespace f4m_1409ea470

// @f4 0x1409ea630
namespace f4m_1409ea630 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Actor;

struct Actor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void* vf119(int);
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x2d];
    unsigned char m48; // +0x48
    uint8_t pad49[0x2b7];
    void* m300; // +0x300
};

struct StackObj30_1409ea630
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj40_1409ea630
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x4];
    int m14; // +0x14
    uint8_t pad18[0x10];
    void* m28; // +0x28
};

extern int DAT_145a5f998;
extern unsigned char DAT_142c89888[];
extern unsigned char DAT_145a5f8d9;
extern unsigned char DAT_145a5f8db;
extern unsigned char DAT_145a5f980[];
extern unsigned char DAT_145a5f9cb;
extern void* DAT_145a5f988;
extern void* DAT_145a5f990;
extern void* DAT_145a5f9a0;
extern void* DAT_145a735c8;
void* FUN_140657d60(void*, void*, int);
void* FUN_14081d000(void*, void*, unsigned char);
unsigned char FUN_140ceea60(void*);
void* FUN_140d09300(void*);
void* FUN_140d09510(void*, int, int, int, unsigned char);
void* FUN_140d098d0(void*);
void* FUN_140e3c9c0(void*, Actor*, unsigned char);
void* FUN_140f8fc90(void*);
void* FUN_141b14580(void*, void*);

namespace BuildABot
{
// src: PC_PDB_2019 0x1409ea630
void UpdateRobot3D(Actor& arRobot)
{
    StackObj40_1409ea630 saveFormBuffer;
    StackObj30_1409ea630 saveStream;
    DAT_145a5f8d9 = 1;
    arRobot.vf119(0x33);
    if (arRobot.m300 != 0)
    {
        if (DAT_145a5f8db == 0)
        {
            FUN_141b14580(DAT_145a5f990, DAT_145a5f988);
            DAT_145a5f988 = 0;
            DAT_145a5f990 = 0;
            DAT_145a5f998 = 0;
            DAT_145a5f9a0 = 0;
            FUN_140d09300(&saveFormBuffer);
            int value4 = arRobot.m1a;
            int value5 = arRobot.m14;
            unsigned char result4 = FUN_140ceea60(DAT_145a735c8);
            FUN_140d09510(&saveFormBuffer, value5, 0x10000000, value4, result4);
            saveStream.m0 = DAT_142c89888;
            saveFormBuffer.m28 = &arRobot;
            saveStream.m8 = &saveFormBuffer;
            FUN_14081d000(&arRobot.m48, &saveStream, 1);
            FUN_140657d60(DAT_145a5f980, saveFormBuffer.m8, saveFormBuffer.m14);
            unsigned char result8 = FUN_140ceea60(DAT_145a735c8);
            DAT_145a5f9cb = result8;
            FUN_140f8fc90(&saveStream);
            FUN_140d098d0(&saveFormBuffer);
        }
        FUN_140e3c9c0(arRobot.m300, &arRobot, 1);
        DAT_145a5f8db = 1;
    }
}
}
}   // namespace f4m_1409ea630

// @f4 0x1409eaaf0
namespace f4m_1409eaaf0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();
extern BGSAction *FUN_140802c50() throw();
extern BGSAction *FUN_140802c30() throw();

namespace BuildABot {
// src: PC_PDB_2019 0x1409eaaf0
bool InitializeToIdleAnimation(Actor &arActor, bool abInstant) {
  BGSAction *pAction = abInstant ? FUN_140802c50() : FUN_140802c30();
  TESActionData instantActionData(ActionInput::Normal, &arActor, pAction, 0, ActionInput::Data(0));
  bool bResult = instantActionData.DoIt();
  BGSDefaultObjectManager &rTurnDefaults = FUN_14006b2a0();
  TESActionData turnStopActionData(ActionInput::Normal, &arActor, rTurnDefaults.objects[98], 0,
                                   ActionInput::Data(0));
  turnStopActionData.DoIt();
  BGSDefaultObjectManager &rMoveDefaults = FUN_14006b2a0();
  TESActionData moveStopActionData(ActionInput::Normal, &arActor, rMoveDefaults.objects[95], 0,
                                   ActionInput::Data(0));
  moveStopActionData.DoIt();
  return bResult;
}
} // namespace BuildABot
}   // namespace f4m_1409eaaf0

// @f4 0x1409eace0
namespace f4m_1409eace0 {
// The thread flag read into the lookup context.  src: reasoned name
extern "C" uint8_t DAT_145a5f8da;

// The sticky flag set when the step reports success.  src: reasoned name
extern "C" uint8_t DAT_145a5f8a7;

// The intrusively reference-counted object handed back by the query.
// src: reasoned name
class ResultObject {
public:
    virtual void Delete(uint32_t uiFree);   // +0x00
    virtual void Unknown08();               // +0x08

    long m_iRefCount;                       // +0x08
};

// Releases the object, deleting it when the count reaches zero.  src: reasoned name
inline void ReleaseResult(ResultObject* pObject)
{
    if (pObject != NULL && _InterlockedDecrement(&pObject->m_iRefCount) == 0)
        pObject->Delete(1);
}

// The local lookup context.  src: reasoned name
struct LookupContext {
    void* m_pSelf;      // +0x00
    uint8_t m_ucFlag;   // +0x08
};

// The query object at owner+0x48; its slot-0x20 virtual fills the result.
// src: reasoned name
class QueryObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Unknown18();   // +0x18
    virtual bool GetResult(ResultObject** ppResult);  // +0x20
};

// The step object: the query at +0x48.  src: reasoned name
struct StepOwner {
    char pad00[0x48];
    QueryObject m_kQuery;   // +0x48
};

// Applies the context to the result.  src: reasoned name
extern "C" void FUN_1409efb70(ResultObject* pResult, LookupContext** ppContext);

// Runs the step and returns whether it succeeded.  src: reasoned name
extern "C" bool FUN_1409eaaf0(StepOwner* pOwner, bool bArg);

// Queries the current result, forwards it, and records success.
// src: reasoned name
bool FUN_1409eace0(StepOwner* pOwner)
{
    LookupContext kContext;
    kContext.m_ucFlag = DAT_145a5f8da;
    kContext.m_pSelf = pOwner;

    ResultObject* pResult = NULL;
    LookupContext* pContext = &kContext;
    if (pOwner->m_kQuery.GetResult(&pResult))
        FUN_1409efb70(pResult, &pContext);

    ReleaseResult(pResult);

    bool bResult = FUN_1409eaaf0(pOwner, false);
    DAT_145a5f8a7 = bResult ? 1 : DAT_145a5f8a7;
    return bResult;
}
}   // namespace f4m_1409eace0

// @f4 0x1409ead80
namespace f4m_1409ead80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409ead80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Two form ids.  src: PC_PDB_2019 0x1409ead80 (BSTTuple<unsigned int, unsigned int>)
struct Unknown1409ead80Tuple {
    Unknown1409ead80Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409ead80Tuple(const Unknown1409ead80Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.  src: PC_PDB_2019 0x1409ead80
class Unknown1409ead80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409ead80Tuple& item)
    {
        Unknown1409ead80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409ead80Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409ead80Tuple*>(data) + index) Unknown1409ead80Tuple(item);
    }
};

// Adds (original mod, each mod of a replacement list) to the replacements.  src: PC_PDB_2019 0x1409f0530 (lambda)
struct Unknown1409ead80AddReplacement {
    Unknown1409ead80Array* replacements;
    const TESForm** original;
};

// A form list.  src: f4decomp_symbols.json (BGSListForm)
class BGSListForm : public TESForm {
public:
    // src: f4decomp_symbols.json (BGSListForm::QSizeOfArray)
    uint32_t QSizeOfArray() const;
    // src: f4decomp_symbols.json (BGSListForm::GetItemAtIndex)
    const TESForm* GetItemAtIndex(uint32_t auiIndex) const;
    // Calls arFunc for every form of the list.  src: PC_PDB_2019 0x1409f0530 (BGSListForm::ForEachInList)
    void FUN_1409f0530(Unknown1409ead80AddReplacement& arFunc) const;
};

namespace BuildABot {
    void FillModSwapData(Unknown1409ead80Array& arReplacementA, const BGSListForm& arOriginalModList, const BGSListForm& arReplacementModList);
}

// Pairs each object mod of arOriginalModList with the mod (or list of mods) at the same place in arReplacementModList.
// src: PC_PDB_2019 0x1409ead80
void BuildABot::FillModSwapData(Unknown1409ead80Array& arReplacementA, const BGSListForm& arOriginalModList, const BGSListForm& arReplacementModList)
{
    uint32_t count = arOriginalModList.QSizeOfArray();
    for (uint32_t i = 0; i < count; ++i) {
        const TESForm* original = arOriginalModList.GetItemAtIndex(i);
        const TESForm* replacement = arReplacementModList.GetItemAtIndex(i);
        if (original && original->cFormType == 0x90) {
            if (replacement) {
                if (replacement->cFormType == 0x5e) {
                    Unknown1409ead80AddReplacement addReplacement;
                    addReplacement.replacements = &arReplacementA;
                    addReplacement.original = &original;
                    static_cast<const BGSListForm*>(replacement)->FUN_1409f0530(addReplacement);
                } else if (replacement->cFormType == 0x90) {
                    arReplacementA.Add(Unknown1409ead80Tuple(original->iFormID, replacement->iFormID));
                }
            } else {
                arReplacementA.Add(Unknown1409ead80Tuple(original->iFormID, 0));
            }
        }
    }
}
}   // namespace f4m_1409ead80

// @f4 0x1409eaf40
namespace f4m_1409eaf40 {
struct Pair_1409eaf40
{
    uint32_t first;
    uint32_t second;
};

struct Array_1409eaf40 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct Form_1409eaf40
{
    char pad[0x14];
    uint32_t id;
    char pad2[2];
    uint8_t type;
};


struct Collector_1409eaf40
{
    Array_1409eaf40* array;
    Form_1409eaf40** source;
};

int FUN_1409eaf40(Collector_1409eaf40* self, Form_1409eaf40* form)
{
    if (form && form->type == 0x90) {
        uint32_t first = (*self->source)->id;
        uint32_t second = form->id;
        Array_1409eaf40* array = self->array;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Pair_1409eaf40));
        Pair_1409eaf40* slot = (Pair_1409eaf40*)array->data + index;
        if (slot) {
            slot->first = first;
            slot->second = second;
        }
    }
    return 1;
}
}   // namespace f4m_1409eaf40

// @f4 0x1409eaff0
namespace f4m_1409eaff0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t data, uint32_t seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize> struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits> struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(entry_type* entries, uint32_t hash, const key_type& key, const mapped_type& value, Functor& functor);

    uint32_t unk00;       // +0x00
    uint32_t size;        // +0x04
    uint32_t capacity;    // +0x08
    uint32_t free;        // +0x0C
    uint32_t lastFree;    // +0x10
    uint32_t unk14;       // +0x14
    entry_type* sentinel; // +0x18
    entry_type* entries;  // +0x20
};

template <class Traits> struct BSTScatterTableBase : BSTScatterTableKernel<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    // Adds or replaces the value for key, growing the table until it fits.
    bool Insert(const key_type& key, const mapped_type& value) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        uint32_t hash = crc;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(this->entries, hash, key, value, functor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage> >, 8> >
    FormIDMap;

extern FormIDMap DAT_143759a38;

class TESForm {
public:
    const void* const* vtable; // +0x00
    void* sourceFiles;         // +0x08
    uint32_t formFlags;        // +0x10
    uint32_t formID;           // +0x14
    uint16_t inGameFormFlags;  // +0x18
    uint8_t formType;          // +0x1A
};

// Visitor over the mod forms: records each object mod (form type 0x90) in the map with the captured value.
struct RecordModFormVisitor {
    int FUN_1409eaff0(TESForm* apModForm) const;

    const uint32_t& value;
};

int RecordModFormVisitor::FUN_1409eaff0(TESForm* apModForm) const
{
    if (apModForm && apModForm->formType == 0x90) {
        uint32_t formID = apModForm->formID;
        DAT_143759a38.Insert(formID, value);
    }
    return 1;
}
}   // namespace f4m_1409eaff0
