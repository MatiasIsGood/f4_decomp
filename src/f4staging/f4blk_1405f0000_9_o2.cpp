// src/f4staging/f4blk_1405f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1405f9010
namespace f4m_1405f9010 {
extern "C" void FUN_1405f9f10(void* self, void* arg2);

extern "C" void FUN_1405f9010(void* self, void* arg2)
{
    void* args[2];
    args[0] = self;
    args[1] = arg2;
    FUN_1405f9f10(self, args);
}
}   // namespace f4m_1405f9010

// @f4 0x1405f9050
namespace f4m_1405f9050 {
// Reference: saved FNV ReleaseObject/FindOrAdd wrapper. Target passes its copied node pointer parameter by reference.
struct Node;struct Object {void FUN_1405fa1f0(Node* const&);void FUN_1405f9050(Node*);};
void Object::FUN_1405f9050(Node* node){FUN_1405fa1f0(node);}
}   // namespace f4m_1405f9050

// @f4 0x1405f9070
namespace f4m_1405f9070 {
// The checked object: its flag byte sits at 0x16.  src: reasoned name
struct FlaggedObject {
    uint8_t pad00[0x16];
    uint8_t flag;  // 0x16
};

// The heap-backed array of object pointers.  src: reasoned name
struct ObjectArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Tells whether any stored object has the flag set.
// src: reasoned name
bool ObjectArray_AnyFlagged(ObjectArray* self)
{
    FlaggedObject** end = NULL;
    FlaggedObject** begin = NULL;

    if (self->base.size != 0)
        begin = (FlaggedObject**)self->allocator.data;
    if (self->base.size != 0)
        end = (FlaggedObject**)self->allocator.data + self->base.size;

    for (FlaggedObject** p = begin; p != end; ++p) {
        if ((*p)->flag != 0)
            return true;
    }

    return false;
}
}   // namespace f4m_1405f9070

// @f4 0x1405f90b0
namespace f4m_1405f90b0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }

    bool empty() const { return size == 0; }
};

// The part of a form every form type starts with.
class TESForm
{
public:
    void* pVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t cFormPad;
    uint32_t uiFormPad;
};

struct QUEST_DATA
{
    enum
    {
        kAllowRepeatedStagesBit = 3
    };

    float fQuestDelayTime;
    uint16_t usFlags;
    int8_t cPriority;
    int8_t cType;
};

class TESQuest : public TESForm
{
public:
    void SetKeepInstance(bool abKeep);

    bool QAllowRepeatedStages() const { return (static_cast<uint8_t>(data.usFlags >> QUEST_DATA::kAllowRepeatedStagesBit) & 1) != 0; }

    uint64_t uiLastVisitorIndex;
    void* pFullNameVtable;
    void* pFullName;
    BSTArray<void*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<void*> pAliasesA;
    void* pAliasedLocMap[6];
    BSTArray<void*> hAliasedHandlesA;
    uint64_t AliasAccessLock;
    void* pNonDormantLocation;
    void* pQuestCompleteXPGlobal;
    void* cSWFFile;
    QUEST_DATA data;
};

// One log entry of a quest stage.
class TESQuestStageItem
{
public:
    void Resolve(bool abAllItems);

    void* pConditions;
    void* pNextQuest;
    uint32_t uiLogEntryOffset;
    uint8_t cFlags;
    uint8_t cItemIndex;
};

class BGSStoryTeller
{
public:
    void AddWaitingStageForQuest(uint32_t auiQuestID, uint32_t auiStage, uint32_t auiItem);
};

// BGSStoryTeller::pinstanceS
extern BGSStoryTeller* DAT_1458d0778;

struct QUEST_STAGE_DATA
{
    uint16_t sIndex;
    uint8_t bDone : 1;
    uint8_t bStartUpStage : 1;
    uint8_t bShutDownStage : 1;
    uint8_t bKeepInstance : 1;

    bool IsDone() const { return bDone; }
    void SetDone(bool abDone) { bDone = abDone; }
};

class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abAllItems);

    BSTArray<TESQuestStageItem*> ListStageItemsA;
    QUEST_STAGE_DATA m_Data;
};

// src: PC_PDB_2019 0x1405f90b0
// Marks the stage done and resolves its log entries; a stage already done runs again only when the quest allows it.
bool TESQuestStage::SetDone(TESQuest* apQuest, bool abAllItems)
{
    bool bResult = false;
    if (!m_Data.IsDone() || (apQuest && apQuest->QAllowRepeatedStages()))
    {
        m_Data.SetDone(true);
        const bool bNotifyStoryTeller = m_Data.bStartUpStage || m_Data.bShutDownStage;
        if (m_Data.bKeepInstance)
        {
            apQuest->SetKeepInstance(true);
        }

        for (TESQuestStageItem* pItem : ListStageItemsA)
        {
            if (bNotifyStoryTeller)
            {
                DAT_1458d0778->AddWaitingStageForQuest(apQuest->uiFormID, m_Data.sIndex, pItem->cItemIndex);
            }
            pItem->Resolve(abAllItems);
        }
        bResult = ListStageItemsA.size ? true : false;
    }
    return bResult;
}
}   // namespace f4m_1405f90b0

// @f4 0x1405f91b0
namespace f4m_1405f91b0 {
struct TESQuestStageItem
{
    uint64_t objConditions;
    void* m_pNextQuest;
    uint32_t LogEntry;
    uint8_t m_Data;
    uint8_t ucIndex;
    bool m_bHasLogEntry;
    void* __restrict m_pOwner;
    void* pOwningStage;
    void* FUN_1405f91b0() throw();
};

struct ZeroByte
{
    uint8_t value; // +0x0
};

void FUN_14072aa00(void*);
void FUN_1401b3370(void*);

void* TESQuestStageItem::FUN_1405f91b0()
{
    FUN_14072aa00(this);
    this->m_pNextQuest = 0;
    FUN_1401b3370((uint8_t*)this + 0x10);
    this->ucIndex = 0;
    this->m_bHasLogEntry = false;
    this->m_pOwner = 0;
    this->pOwningStage = 0;
    ZeroByte zero = {};
    (&this->m_Data)[0] = zero.value;
    return this;
}
}   // namespace f4m_1405f91b0

// @f4 0x1405f9210
namespace f4m_1405f9210 {
struct Object;
struct Local10;

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x4];
	Member14_Object k14;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int FUN_1401316e0(unsigned __int64);
void FUN_1401317f0(unsigned __int64, void*, unsigned int);
unsigned char FUN_140131730(unsigned __int64);

unsigned char FUN_1405f9210(Object* apThis, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (!auiArg1)
	{
	return 0;
	}
	unsigned int r0 = FUN_1401316e0(auiArg1);
	if ((unsigned int)r0 == 0x54445351)
	{
	FUN_1401317f0(auiArg1, &apThis->k14, 1);
	}
	unsigned char r2 = FUN_140131730(auiArg1);
	if (!(unsigned char)r2)
	{
	return 0;
	}
	unsigned int r3 = FUN_1401316e0(auiArg1);
	unsigned __int64 v0;
	v0 = r3;
	if ((unsigned int)r3 == 0x304d414e)
	{
	FUN_1401317f0(auiArg1, &kLocal10, 4);
	apThis->u8 = (unsigned __int64)kLocal10.u0;
	unsigned char r5 = FUN_140131730(auiArg1);
	if (!(unsigned char)r5)
	{
	return 0;
	}
	v0 = r5;
	}
	return 1;
}
}   // namespace f4m_1405f9210

// @f4 0x1405f92b0
namespace f4m_1405f92b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1401b3380(void*);

void FUN_1405f92b0(Object* apArg1)
{
    FUN_1401b3380(&apArg1->m10);
}
}   // namespace f4m_1405f92b0

// @f4 0x1405f92c0
namespace f4m_1405f92c0 {
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d1598[];
extern uint64_t FUN_140152c90(uint32_t);
extern uint64_t FUN_140153690(uint64_t, uint32_t);
extern void FUN_1401549f0(uint64_t, uint64_t);
extern void FUN_14072aae0(void);

void FUN_1405f92c0(int64_t argument1,int64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int buffer8 [2];

  if (argument1 != 0) {
    FUN_14072aae0();
  }
  buffer8[0] = *(int *)(argument1 + 8);
  *(int64_t *)(argument1 + 0x18) = argument2;
  *(uint64_t *)(argument1 + 0x20) = argument3;
  if ((buffer8[0] != 0) && (argument2 != 0)) {
    value1 = FUN_140153690((uint64_t)(argument2), (uint32_t)(0xffffffff));
    FUN_1401549f0((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = FUN_140152c90((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d1598), (int)(0));
    *(uint64_t *)(argument1 + 8) = value1;
  }
  return;
}
}   // namespace f4m_1405f92c0

// @f4 0x1405f9360
namespace f4m_1405f9360 {
// Initializes the value.  src: reasoned name
extern "C" void FUN_14072aa00(void* aOut);

// Assigns the value.  src: reasoned name
extern "C" void FUN_14072ac20(void* aOut, const void* aIn, int aFlags);

// Releases the value.  src: reasoned name
extern "C" void FUN_14072aa20(void* aValue);

// The 8-byte value.  src: reasoned name
struct Local
{
    void* m_p0;   // 0x00
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x50];
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void FUN_1405f9360(Self* self, const Local* a2)
{
    if (a2 != NULL)
    {
        FUN_14072ac20(self, a2, 0);
    }
    else
    {
        Local local;
        FUN_14072aa00(&local);
        FUN_14072ac20(self, &local, 0);
        FUN_14072aa20(&local);
    }
}
}   // namespace f4m_1405f9360

// @f4 0x1405f96b0
namespace f4m_1405f96b0 {
// src: PC_PDB_2019 0x1405f96b0

class TESObjectREFR;
class TESForm;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
struct ConditionCheckParams;

extern "C" {
extern void* DAT_145aa4388;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_1405f97d7[];
extern char DAT_142cbbcf0[];
}

struct BSTSmartPointerIntrusiveRefCount {};
namespace REFREventCallbacks {
class IEventCallback {
public:
    void* m_vtable;
    volatile long m_uiRefCount;
};
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer() throw() : m_pObject(0) {}
    BSTSmartPointer(T* p) throw() : m_pObject(p) { if (p) _InterlockedIncrement(&p->m_uiRefCount); }
    ~BSTSmartPointer() throw() {
        T* p = m_pObject;
        if (p && !_InterlockedDecrement(&p->m_uiRefCount))
            ((void (*)(T*, int))*(void**)p->m_vtable)(p, 1);
    }
};

class TESCondition {
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
    char pad[8];
};

class TESQuest {
public:
    char pad[0x14];
    void SetCompleted(bool abSet) throw();
    void SetFailed(bool abSet) throw();
    void SetCurrentJournalText(unsigned short auiText, unsigned char aucIndex) throw();
    unsigned int uiStage;   // +0x14
};

namespace TESObjectREFR_Events {
void SendQuestStage(unsigned int auiStage, unsigned short auiText, unsigned char aucIndex,
                    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> const& arCallback) throw();
void SendQuestStageItemDone(unsigned int auiStage, unsigned short auiText, unsigned char aucIndex) throw();
}

class PlayerCharacter {
public:
    bool AddQuestStageItem(TESQuestStageItem* apItem) throw();
    void RemoveQuestTargets(TESQuest* apQuest) throw();
};

class MemoryManager {
public:
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bDebug) throw();
protected:
    static void UpdateInitState(char* pData, unsigned int* pState) throw();
    friend class TESQuestStageItem;
};

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);
    char pad[0x68];
};

namespace {
class StageItemFinishedCallback {
public:
    void* m_vtable;              // +0
    volatile long m_uiRefCount;  // +8
    char pad[4];                 // +0x0c
    unsigned int uiQuestStage;   // +0x10
    unsigned short usLogText;    // +0x14
    unsigned char ucIndex;       // +0x16
};
}

class TESQuestStageItem {
public:
    void Resolve(bool abAlwaysPass); // src: PC_PDB_2019 0x1405f96b0
    TESCondition objConditions;
    TESQuest* m_pNextQuest;
    unsigned int LogEntry;
    unsigned char m_Data;
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    TESQuest* m_pOwner;
    TESQuestStage* pOwningStage;
};

void TESQuestStageItem::Resolve(bool abAlwaysPass)
{
    if (!abAlwaysPass) {
        ConditionCheckParams paramdata((TESObjectREFR*)DAT_145aa4388, 0, (const TESForm*)m_pOwner);
        if (!objConditions.IsTrue(paramdata))
            goto done;
    }

    if ((m_Data & 1) != 0 && m_pOwner) {
        m_pOwner->SetCompleted(true);
        ((PlayerCharacter*)DAT_145aa4388)->RemoveQuestTargets(m_pOwner);
    }
    if ((m_Data & 2) != 0 && m_pOwner) {
        m_pOwner->SetFailed(true);
        ((PlayerCharacter*)DAT_145aa4388)->RemoveQuestTargets(m_pOwner);
    }
    if (m_bHasLogEntry) {
        ((PlayerCharacter*)DAT_145aa4388)->AddQuestStageItem(this);
        m_pOwner->SetCurrentJournalText(*(unsigned short*)((char*)pOwningStage + 0x18), ucIndex);
    }

    if (m_pOwner && pOwningStage) {
        unsigned int stage = m_pOwner->uiStage;
        unsigned short text = *(unsigned short*)((char*)pOwningStage + 0x18);
        unsigned char index = ucIndex;

        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        StageItemFinishedCallback* raw = (StageItemFinishedCallback*)((MemoryManager*)DAT_1438cc980)->Allocate(0x18, 0, false);
        if (raw) {
            void* vt = (void*)DAT_142cbbcf0;
            long* prc = (long*)&raw->m_uiRefCount;
            *prc = 0;
            raw->uiQuestStage = stage;
            raw->usLogText = text;
            raw->ucIndex = index;
            raw->m_vtable = vt;
        }
        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pcallback((REFREventCallbacks::IEventCallback*)raw);
        TESObjectREFR_Events::SendQuestStage(stage, text, index, pcallback);
    } else {
done:
        if (m_pOwner && pOwningStage)
            TESObjectREFR_Events::SendQuestStageItemDone(m_pOwner->uiStage,
                *(unsigned short*)((char*)pOwningStage + 0x18), ucIndex);
    }
}
}   // namespace f4m_1405f96b0

// @f4 0x1405f9880
namespace f4m_1405f9880 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1405f9880(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405f9880

// @f4 0x1405f98b0
namespace f4m_1405f98b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1405f98b0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405f98b0

// @f4 0x1405f9930
namespace f4m_1405f9930 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1405f92c0(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_1405f9930(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1405f92c0(auiArg1, apThis->u8, apThis->u0);
	return 1;
}
}   // namespace f4m_1405f9930

// @f4 0x1405f99c0
namespace f4m_1405f99c0 {
extern "C" void FUN_1407faac0(void* a, uint32_t b, uint32_t c, uint32_t d);
extern "C" void FUN_1405f96b0(void* self, uint32_t value);
extern "C" void* DAT_1458d0778;

struct Cls_1405f99c0 {
    void* ptr00;
    void* ptr08;
    uint8_t unk10;
    uint8_t unk11;
};

struct Cls_1405f99c0_arg {
    uint8_t unk00[0x15];
    uint8_t unk15;
};

extern "C" int FUN_1405f99c0(Cls_1405f99c0* self, Cls_1405f99c0_arg* arg)
{
    if (self->unk10 != 0) {
        void* p = self->ptr00;
        uint32_t r9 = arg->unk15;
        uint32_t r8 = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
        void* p2 = self->ptr08;
        uint32_t edx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p2) + 0x14);
        FUN_1407faac0(DAT_1458d0778, edx, r8, r9);
    }
    FUN_1405f96b0(arg, self->unk11);
    return 1;
}
}   // namespace f4m_1405f99c0

// @f4 0x1405f9a30
namespace f4m_1405f9a30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405f9a30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405f9a30

// @f4 0x1405f9ab0
namespace f4m_1405f9ab0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405f9ab0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405f9ab0

// @f4 0x1405f9b40
namespace f4m_1405f9b40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1405f9b40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405f9b40

// @f4 0x1405f9b90
namespace f4m_1405f9b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405f9b90(ManagedObject* const& object)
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
}   // namespace f4m_1405f9b90

// @f4 0x1405f9c10
namespace f4m_1405f9c10 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405f9c10(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405f9c10

// @f4 0x1405f9c30
namespace f4m_1405f9c30 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405f9c30(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405f9c30

// @f4 0x1405f9c80
namespace f4m_1405f9c80 {
struct Record;
struct RecordArray;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_14072aa20(Record* record);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b111f0(RecordArray* array);

struct RecordArray
{
    Record** records;
    uint32_t capacity;
    uint32_t allocationState;
    uint32_t count;

    Record** Begin()
    {
        Record** iterator;
        if (count == 0)
            iterator = 0;
        else
            iterator = records;
        return iterator;
    }

    Record** End()
    {
        Record** iterator;
        if (count == 0)
            iterator = 0;
        else
            iterator = records + count;
        return iterator;
    }

    void FUN_1405f9c80(bool releaseStorage);
};

void RecordArray::FUN_1405f9c80(bool releaseStorage)
{
    Record** entry = Begin();
    Record** end = End();
    for (; entry != end; ++entry)
    {
        Record* record = *entry;
        if (record)
        {
            FUN_14072aa20(record);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, record, false);
        }
    }

    if (records)
    {
        if (releaseStorage)
            FUN_141b111f0(this);
        count = 0;
    }
}
}   // namespace f4m_1405f9c80

// @f4 0x1405f9d80
namespace f4m_1405f9d80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405f9d80(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405f9d80

// @f4 0x1405f9dd0
namespace f4m_1405f9dd0 {
struct Entry
{
    uint8_t unknown000[0x15];
    uint8_t unknown015;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int FUN_1405f9dd0(SearchArray* object, const uint8_t* key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries[index];
        if (entry->unknown015 == *key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1405f9dd0

// @f4 0x1405f9e20
namespace f4m_1405f9e20 {
// FUN_1405f9e20: destroys every item an array points to with FUN_14072aa20 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_14072aa20(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1405f9e20(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_14072aa20(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1405f9e20

// @f4 0x1405f9f10
namespace f4m_1405f9f10 {
class TESFile;

// src: PC_PDB_2019 0x140153690
class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// src: RTTI
class TESQuest : public TESForm {};

class TESQuestStage;

// src: PC_PDB_2019 0x14072aae0
class TESCondition {
public:
    void InitItem(TESForm* owner);

    struct Item;
    Item* head;
};

// src: reasoned from the traversal result
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 0x1405f92c0
class TESQuestStageItem {
public:
    void InitItem(TESForm* parent, TESQuestStage* parentStage)
    {
        if (TESCondition* condition = &conditions) {
            condition->InitItem(parent);
        }
        owner = parent;
        stage = parentStage;
        uint32_t formID = target.formID;
        if (formID && parent) {
            TESForm::AddCompileIndex(formID, parent->GetFile(-1));
            target.quest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
        }
    }

    TESCondition conditions;
    union {
        uint32_t formID;
        TESQuest* quest;
    } target;
    const char* logEntry;
    TESForm* owner;
    TESQuestStage* stage;
};

// src: reasoned from the references captured during stage item initialization
struct StageItemInitializer {
    TESQuestStage* stage;
    TESForm* owner;

    BSContainer::ForEachResult operator()(TESQuestStageItem* item) const
    {
        item->InitItem(owner, stage);
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1405f9f10
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSContainer::ForEachResult FUN_1405f9f10(const StageItemInitializer& functor) const;

    // src: PC_PDB_2019 0x140026fa0
    class const_iterator {
    public:
        const_iterator() : current(nullptr) {}
        explicit const_iterator(const T* value) : current(value) {}

        const T& operator*() const { return *current; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }

    private:
        const T* current;
    };

    const_iterator begin() const
    {
        if (!size) { return const_iterator(); }
        return const_iterator(static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? nullptr : static_cast<const T*>(this->data) + size);
    }
};

// src: PC_PDB_2019 0x1405f9f10
template <>
BSContainer::ForEachResult BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>::FUN_1405f9f10(
    const StageItemInitializer& functor) const
{
    for (auto item : *this) {
        if (functor(item) == BSContainer::Stop) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1405f9f10
