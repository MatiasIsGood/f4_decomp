// src/f4staging/f4blk_140720000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14072b0d0
namespace f4m_14072b0d0 {
struct Node
{
    Node* next;
};

struct List
{
    Node* head;
};

void FUN_14072b0d0(List* list, uint32_t count)
{
    Node* node = list->head;
    if (!node)
        return;
    do
    {
        if (!count)
            return;
        node = node->next;
        --count;
    } while (node);
}
}   // namespace f4m_14072b0d0

// @f4 0x14072b0f0
namespace f4m_14072b0f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ListEntry {
    ListEntry* next;
};

void FUN_14072bd60(ListEntry* entry);

struct EntryList {
    void FUN_14072b0f0(int32_t index);

    ListEntry* head;
};

// Removes and frees the entry at index.
void EntryList::FUN_14072b0f0(int32_t index) {
    ListEntry* previous = reinterpret_cast<ListEntry*>(this);
    int32_t i = 0;
    for (ListEntry* entry = head; entry; entry = entry->next, ++i) {
        if (i == index) {
            previous->next = entry->next;
            FUN_14072bd60(entry);
            GetMemoryManager()->Deallocate(entry, false);
            return;
        }
        if (i >= index) {
            return;
        }
        previous = entry;
    }
}
}   // namespace f4m_14072b0f0

// @f4 0x14072b170
namespace f4m_14072b170 {
extern __declspec(thread) uint64_t DAT_146a8c850;
extern __declspec(thread) uint64_t DAT_146a8c888;
extern __declspec(thread) uint64_t DAT_146a8c880;
extern __declspec(thread) uint64_t DAT_146a8c870;

uint64_t FUN_14072b170(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value321 = DAT_146a8c850;
    DAT_146a8c850 = value231;
    *reinterpret_cast<uint64_t*>(arg1) = value321;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    const uint64_t value521 = DAT_146a8c888;
    DAT_146a8c888 = value481;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value521;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value741 = DAT_146a8c880;
    DAT_146a8c880 = value641;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value741;
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    const uint64_t value961 = DAT_146a8c870;
    DAT_146a8c870 = value921;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value961;
    return arg1;
}
}   // namespace f4m_14072b170

// @f4 0x14072b1f0
namespace f4m_14072b1f0 {
extern __declspec(thread) void* DAT_146a8c850; // the thread's current context values
extern __declspec(thread) void* DAT_146a8c888;
extern __declspec(thread) void* DAT_146a8c880;
extern __declspec(thread) void* DAT_146a8c870;

// src: reasoned (a saved thread context)
struct SavedContext_14072b1f0
{
    void FUN_14072b1f0() const;

    void* a; // 0x00
    void* b; // 0x08
    void* c; // 0x10
    void* d; // 0x18
};

// Restores the thread's context values.
void SavedContext_14072b1f0::FUN_14072b1f0() const
{
    DAT_146a8c850 = a;
    DAT_146a8c888 = b;
    DAT_146a8c880 = c;
    DAT_146a8c870 = d;
}
}   // namespace f4m_14072b1f0

// @f4 0x14072b240
namespace f4m_14072b240 {
void* FUN_14072b240(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14072b240

// @f4 0x14072b250
namespace f4m_14072b250 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14072b250(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14072b250

// @f4 0x14072b280
namespace f4m_14072b280 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14072b280(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14072b280

// @f4 0x14072b2a0
namespace f4m_14072b2a0 {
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
int FUN_14072b2a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14072b2a0

// @f4 0x14072b2d0
namespace f4m_14072b2d0 {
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
int FUN_14072b2d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14072b2d0

// @f4 0x14072b310
namespace f4m_14072b310 {
// The object holding the 16-bit id at +0x18.  src: reasoned name
struct Object
{
    uint8_t  pad000[0x18];
    uint16_t field18;   // +0x18
};

// Tests the object against the value.  src: reasoned name
extern "C" bool FUN_14072c530(Object* b, void* c);

// Matches the id directly or falls back to the test.  src: reasoned name
bool FUN_14072b310(uint32_t* a, Object* b, void* c)
{
    return (b->field18 == *a) || FUN_14072c530(b, c);
}
}   // namespace f4m_14072b310

// @f4 0x14072b350
namespace f4m_14072b350 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072b350(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072b350

// @f4 0x14072b3d0
namespace f4m_14072b3d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072b3d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072b3d0

// @f4 0x14072b480
namespace f4m_14072b480 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14072b480 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14072b480 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14072b480* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14072b480* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14072b480(void* context, Entry14072b480** item)
{
    EntryManager14072b480* manager = DAT_1438ccfd0;
    Entry14072b480* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14072b480

// @f4 0x14072b4d0
namespace f4m_14072b4d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072b4d0(ManagedObject* const& object)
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
}   // namespace f4m_14072b4d0

// @f4 0x14072b550
namespace f4m_14072b550 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14072b550(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072b550

// @f4 0x14072b570
namespace f4m_14072b570 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14072b570(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072b570

// @f4 0x14072b600
namespace f4m_14072b600 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14072b600(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072b600

// @f4 0x14072b640
namespace f4m_14072b640 {
void FUN_1400115b0(void* apArg1);

int FUN_14072b640(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14072b640

// @f4 0x14072b680
namespace f4m_14072b680 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14072b680(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072b680

// @f4 0x14072b6b0
namespace f4m_14072b6b0 {
class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* DAT_146a8c850;
extern __declspec(thread) const BGSStoryEvent* DAT_146a8c888;
extern __declspec(thread) Actor* DAT_146a8c880;
extern __declspec(thread) const BGSPackageDataList* DAT_146a8c870;

// src: modding community
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// src: PC_PDB_2019
class TESCondition {
public:
    template <class T>
    bool IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b6b0
template <class T>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = DAT_146a8c850;
        DAT_146a8c850 = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = DAT_146a8c888;
        DAT_146a8c888 = aParamData.pScopeEvent;
        Actor* pOldActor = DAT_146a8c880;
        DAT_146a8c880 = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = DAT_146a8c870;
        DAT_146a8c870 = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        DAT_146a8c850 = pOldQuest;
        DAT_146a8c888 = pOldEvent;
        DAT_146a8c880 = pOldActor;
        DAT_146a8c870 = pOldPackageData;
    }
    return bResult;
}

template bool TESCondition::IsTrue<ConditionItemIsTrue>(ConditionCheckParams& aParamData, const ConditionItemIsTrue& arIsTrueFunc) const;
}   // namespace f4m_14072b6b0

// @f4 0x14072b810
namespace f4m_14072b810 {
class TESObjectREFR;
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
class TESForm;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* DAT_146a8c850;
extern __declspec(thread) const BGSStoryEvent* DAT_146a8c888;
extern __declspec(thread) Actor* DAT_146a8c880;
extern __declspec(thread) const BGSPackageDataList* DAT_146a8c870;

// src: modding community
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// The condition test of TESCondition::IsTrueForAllButFunction (a lambda in the original): the excluded function
// counts as true.  src: reasoned name
struct ConditionItemIsTrueForAllButFunction {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const
    {
        return arItem.Data.functionData.iFunction == uiFunction || arItem.IsTrue(aParamData);
    }

    uint32_t uiFunction;
};

// src: PC_PDB_2019
class TESCondition {
public:
    // TESCondition::IsTrue instantiated for the IsTrueForAllButFunction lambda.
    bool FUN_14072b810(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b810
bool TESCondition::FUN_14072b810(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = DAT_146a8c850;
        DAT_146a8c850 = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = DAT_146a8c888;
        DAT_146a8c888 = aParamData.pScopeEvent;
        Actor* pOldActor = DAT_146a8c880;
        DAT_146a8c880 = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = DAT_146a8c870;
        DAT_146a8c870 = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        DAT_146a8c850 = pOldQuest;
        DAT_146a8c888 = pOldEvent;
        DAT_146a8c880 = pOldActor;
        DAT_146a8c870 = pOldPackageData;
    }
    return bResult;
}
}   // namespace f4m_14072b810

// @f4 0x14072b9a0
namespace f4m_14072b9a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14072bd60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14072b9a0(void* apArg1, int apArg2)
{
    FUN_14072bd60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14072b9a0

// @f4 0x14072bac0
namespace f4m_14072bac0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072bac0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072bac0

// @f4 0x14072bb10
namespace f4m_14072bb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072bb10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14072bb10

// @f4 0x14072bb60
namespace f4m_14072bb60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* pool, int* initFlag) throw();
void FUN_141b0f2e0(void* pool, void* ptr, int flags) throw();

struct BSFixedString
{
    ~BSFixedString() throw();
};

struct TESParameters
{
    static unsigned int GetParamCount(const struct FUNCTION_DATA& data) throw();
    static bool GetParamIsString(const struct FUNCTION_DATA& data, unsigned int index) throw();
};

struct FUNCTION_DATA
{
    uint16_t iFunction;
    char pad02[6];
    void* pParam[2];

    ~FUNCTION_DATA() throw();
};

// src: PC_PDB_2019 0x14072bb60
FUNCTION_DATA::~FUNCTION_DATA() throw()
{
    unsigned int count = TESParameters::GetParamCount(*this);
    if (count > 2)
        count = 2;
    unsigned int index = 0;
    if (count != 0) {
        void** param = pParam;
        do {
            if (*param && TESParameters::GetParamIsString(*this, index)) {
                BSFixedString* value = (BSFixedString*)*param;
                if (value) {
                    value->~BSFixedString();
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, value, 0);
                }
                *param = nullptr;
            }
            ++index;
            ++param;
        } while (index < count);
    }
}
}   // namespace f4m_14072bb60

// @f4 0x14072bc20
namespace f4m_14072bc20 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x18];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned char u28;
	unsigned char u29;
};

struct Member10_Object
{
	char data[0x18];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned char u28;
	unsigned char u29;
};

void FUN_14072d830(void*, void*);

void FUN_14072bc20(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	FUN_14072d830(&apArg1->k10, &apThis->k10);
	apThis->u28 = (unsigned char)apArg1->u28;
	unsigned char v0 = apArg1->u29;
	apThis->u29 = (unsigned char)v0;
}
}   // namespace f4m_14072bc20

// @f4 0x14072bc70
namespace f4m_14072bc70 {
struct FUNCTION_DATA
{
    uint32_t function;
    void* argument1;
    void* argument2;
};

class TESGlobal;
struct CONDITION_ITEM_DATA
{
    union { TESGlobal* pGlobal; float fValue; };
    uint32_t hRunOnRef;
    uint32_t uiDataID;
    FUNCTION_DATA FunctionData;
    char iFlags;
    uint8_t eObject;

    bool Compare(const CONDITION_ITEM_DATA& arCompare) const;
};

class TESParameters { public: static bool Compare(const FUNCTION_DATA&, const FUNCTION_DATA&); };

// src: PC_PDB_2019 0x14072bc70
bool CONDITION_ITEM_DATA::Compare(const CONDITION_ITEM_DATA& arCompare) const
{
    bool different = false;
    if (iFlags != arCompare.iFlags ||
        pGlobal != arCompare.pGlobal ||
        eObject != arCompare.eObject ||
        hRunOnRef != arCompare.hRunOnRef ||
        uiDataID != arCompare.uiDataID ||
        TESParameters::Compare(arCompare.FunctionData, FunctionData))
    {
        different = true;
    }
    return different;
}
}   // namespace f4m_14072bc70

// @f4 0x14072bcd0
namespace f4m_14072bcd0 {
extern "C" void* FUN_140152c90(uint32_t id);

// src: reasoned name
struct Result
{
    uint8_t m_auGap00[0x1a];
    uint8_t m_byte1a;  // 0x1a
};

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0xc];
    uint32_t m_uField0c;  // 0x0c
    uint8_t  m_auGap10[0x19];
    uint8_t  m_byte29;    // 0x29
};

// src: reasoned name
Result* FUN_14072bcd0(Self* self)
{
    Result* result = NULL;
    if (self->m_byte29 == 4)
    {
        Result* candidate = (Result*)FUN_140152c90(self->m_uField0c);
        if (candidate && candidate->m_byte1a == 4)
            result = candidate;
    }
    return result;
}
}   // namespace f4m_14072bcd0

// @f4 0x14072bd10
namespace f4m_14072bd10 {
void FUN_14072c140(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_14072bd10(uint64_t *argument1)

{
  *argument1 = 0;
  argument1[1] = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x14) = 0xffffffff;
  *(uint16_t *)(argument1 + 3) = 0;
  argument1[4] = 0;
  argument1[5] = 0;
  *(uint16_t *)(argument1 + 6) = 0;
  FUN_14072c140((uint64_t)(argument1),(uint64_t)(0x1048),(uint64_t)(0));
  return argument1;
}
}   // namespace f4m_14072bd10

// @f4 0x14072bd60
namespace f4m_14072bd60 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_14072bb60(void*);

void FUN_14072bd60(Object* apArg1)
{
    FUN_14072bb60(&apArg1->m18);
}
}   // namespace f4m_14072bd60

// @f4 0x14072bd70
namespace f4m_14072bd70 {
// src: PC_PDB_2019 (TESFile::m_currentform)
struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

// The chunk ids this function reads.  src: chunk names in the plugin format
enum CHUNK_ID {
    CHUNK_CTDA = 0x41445443,
    CHUNK_CIS1 = 0x31534943,
    CHUNK_CIS2 = 0x32534943
};

// src: PC_PDB_2019 (field names and offsets)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    char pad000[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: modding community (script parameter layout)
struct SCRIPT_PARAMETER {
    const char* pParamName;
    uint32_t eParamType;
    bool bOptional;
};

// One 0x50-byte entry of the script function table.  src: modding community
struct SCRIPT_FUNCTION {
    const char* pFunctionName;
    const char* pShortName;
    uint32_t eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    uint16_t sParamCount;
    SCRIPT_PARAMETER* pParameters;
    void* pExecuteFunction;
    void* pCompileFunction;
    void* pConditionFunction;
    bool bEditorFilter;
    bool bInvalidatesCellList;
};

// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION DAT_1436f6dd0[];

class ActorValueInfo {
public:
    char pad00[0x14];
    uint32_t formID;
};

class ActorValue {
public:
    static const ActorValueInfo* RemapActorValueIndex(int aiIndex);
};

// src: modding community
struct FUNCTION_DATA {
    uint16_t function;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

class TESParameters {
public:
    static bool GetParamIsString(const FUNCTION_DATA& arData, uint32_t auiIndex);
    static void SetParameter(FUNCTION_DATA& arData, uint32_t auiIndex, void* apValue);
};

// The CTDA chunk as stored in the file.  src: reasoned name
struct CONDITION_ITEM_SAVE_DATA {
    // src: reasoned name
    struct FunctionData {
        FunctionData() : function(0) { param[0] = 0; param[1] = 0; }
        uint16_t function;
        uint32_t param[2];
    };
    // src: reasoned name
    struct RefHandle {
        RefHandle() : handle(0) {}
        uint32_t handle;
    };

    uint8_t condFlags;
    float fComparisonValue;
    FunctionData functionData;
    uint8_t object;
    RefHandle runOnRef;
    uint32_t dataID;
};

class TESConditionItem {
public:
    void Load(TESFile* apFile);

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019 0x14072bd70
void TESConditionItem::Load(TESFile* apFile)
{
    if (!apFile) return;
    if (apFile->GetTESChunk() != CHUNK_CTDA) return;

    CONDITION_ITEM_SAVE_DATA saveData;
    apFile->GetChunkData(&saveData, sizeof(saveData));
    Data.functionData.function = saveData.functionData.function;
    Data.functionData.pParam[0] = (void*)(uintptr_t)saveData.functionData.param[0];
    Data.functionData.pParam[1] = (void*)(uintptr_t)saveData.functionData.param[1];
    Data.object = saveData.object;
    Data.fComparisonValue = saveData.fComparisonValue;
    Data.condFlags = saveData.condFlags;
    Data.runOnRef = saveData.runOnRef.handle;
    Data.dataID = saveData.dataID;

    if (apFile->m_currentform.sFormVersion < 0x4e) {
        const SCRIPT_PARAMETER* pParams = DAT_1436f6dd0[Data.functionData.function].pParameters;
        if (pParams && pParams[0].eParamType == 5) {
            const ActorValueInfo* pInfo = ActorValue::RemapActorValueIndex((int)(uintptr_t)Data.functionData.pParam[0]);
            Data.functionData.pParam[0] = (void*)(uintptr_t)(pInfo ? pInfo->formID : 0);
        }
    }

    if (TESParameters::GetParamIsString(Data.functionData, 0)) {
        Data.functionData.pParam[0] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS1 && apFile->m_actualChunkSize) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 0, pstring);
        }
    }
    if (TESParameters::GetParamIsString(Data.functionData, 1)) {
        Data.functionData.pParam[1] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS2 && apFile->m_actualChunkSize > 1) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 1, pstring);
        }
    }
}
}   // namespace f4m_14072bd70

// @f4 0x14072bf40
namespace f4m_14072bf40 {
class BF40Loader;

// A reference handle.
struct BF40Handle {
    uint32_t value;   // 00

    BF40Handle() {}
    explicit BF40Handle(uint32_t value) : value(value) {}
    BF40Handle(const BF40Handle& other) : value(other.value) {}

    BF40Handle& operator=(const BF40Handle& other)
    {
        value = other.value;
        return *this;
    }
};

// A form as this fixup reads it: its type at +0x1A; slot 51 (vtable offset 0x198) gives its reference.
class BF40Form {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void* GetReference();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// The data fixed up after loading.
struct BF40Data {
    char unk00[0x08];        // 00
    BF40Form* form;          // 08 (a form id until fixed up)
    BF40Handle target;       // 10 (a form id, then a handle)
    uint32_t extraID;        // 14
    char unk18[0x18];        // 18
    int8_t flags;            // 30 (bit 1, bit 2: has a form, bit 3)
    uint8_t kind;            // 31
};

extern uint32_t DAT_1438cce04;  // the invalid handle

void FUN_14072d4a0(BF40Loader* loader, void* part, uint32_t mode);   // fixes up the part at +0x18
void* FUN_140153690(BF40Loader* loader, int32_t unk);                 // the loader's id map
void FUN_1401549f0(uint32_t* formID, void* map);                      // remaps a form id
BF40Form* FUN_140152c90(uint32_t formID);                             // looks a form up
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

T93F0Handle* FUN_140411410(void* reference, T93F0Handle* handle);                 // a reference's handle

inline bool BF40Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (fixes up loaded data; the real name is not known yet).
// After loading: fixes up the part at +0x18, turns the target id into a handle (invalid when it does not name a
// reference), remaps the extra id for kind 4 and resolves the form id (kept only for type 0x0B forms).
void FUN_14072bf40(BF40Data* data, BF40Loader* loader)
{
    uint32_t mode = 0;
    if (BF40Bit(data->flags, 1)) {
        mode = 1;
    } else if (BF40Bit(data->flags, 3)) {
        mode = 2;
    }
    FUN_14072d4a0(loader, data->unk18, mode);
    uint32_t targetID = data->target.value;
    if (targetID) {
        FUN_1401549f0(&targetID, FUN_140153690(loader, -1));
        BF40Form* form = FUN_140152c90(targetID);
        void* reference;
        BF40Handle found;
        const BF40Handle handle = form && (reference = form->GetReference()) != NULL
                                      ? *reinterpret_cast<BF40Handle*>(
                                            FUN_140411410(reference, reinterpret_cast<T93F0Handle*>(&found)))
                                      : BF40Handle(DAT_1438cce04);
        data->target = handle;
    }
    if (data->kind == 4 && data->extraID - 1 <= 0xFFFFFFFD) {
        FUN_1401549f0(&data->extraID, FUN_140153690(loader, -1));
    }
    if (BF40Bit(data->flags, 2) && data->form) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data->form));
        FUN_1401549f0(&formID, FUN_140153690(loader, -1));
        BF40Form* form = FUN_140152c90(formID);
        data->form = form && form->formType == 0x0B ? form : NULL;
    }
}
}   // namespace f4m_14072bf40
