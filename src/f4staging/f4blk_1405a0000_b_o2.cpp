// src/f4staging/f4blk_1405a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"
#include <stdint.h>

// @f4 0x1405ab170
namespace f4m_1405ab170 {
// Scrap-heap allocator of a local array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    void** entries;
    uint32_t capacity;
};

// A scrap-heap array of pointers: the allocator followed by the element count.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct Form
{
    char unk00[0x1a];
    uint8_t formType;          // 0x1a
};

struct OwnerInfo
{
    char unk00[0x28];
    uint32_t unk28;            // 0x28
};

struct GlobalState
{
    char unk000[0x1c8];
    OwnerInfo* owner;          // 0x1c8
};

struct Entry
{
    char unk00[0x10];
    uint32_t flags;            // 0x10
};

struct Match
{
    char unk00[0x2a];
    uint8_t flags;             // 0x2a
};

struct QueryContext
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
};

GlobalState* FUN_14006b2a0();
void FUN_141b10d00(uint32_t* count);
bool FUN_141b10d50(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);
void FUN_141b10fc0(uint32_t* count);
void FUN_1405aad20(void* source, Form* form, ScrapPointerArray* list);
void* FUN_1405aabb0(void* source, Form* form);
void* FUN_140d714d0(Form* reference);
Entry* FUN_1401e21e0(void* item, uint32_t key);
QueryContext* FUN_14072a770(QueryContext* context, Form* form, void* target, void* extra);
Match* FUN_1405a92b0(Entry* entry, QueryContext* context, void* referenceData);
bool FUN_1405a9290(Match* match);

Match* FUN_1405ab170(void* source, Form* form, void* target, OwnerInfo* owner)
{
    Match* result = 0;
    if (owner == 0)
        owner = FUN_14006b2a0()->owner;
    if (form != 0 && owner != 0) {
        ScrapPointerArray list;
        list.scrapHeap = 0;
        list.entries = 0;
        list.capacity = 0;
        FUN_141b10d00(&list.size);
        FUN_141b10d50(&list.size, &BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&list), 17, 8);

        FUN_1405aad20(source, form, &list);
        void* extra = FUN_1405aabb0(source, form);
        if (extra) {
            int index = -1;
            for (int i = 0; (uint32_t)i < list.size && index == -1; ++i) {
                if (list.entries[i] == extra)
                    index = i;
            }
            if (index == -1) {
                uint32_t slot = list.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&list),
                                                      list.capacity, 8);
                if (slot != (uint32_t)-1) {
                    void** entry = &list.entries[slot];
                    if (entry)
                        *entry = extra;
                }
            }
        }

        Form* reference = form->formType == 0x41 ? form : 0;
        void* referenceData = 0;
        if (reference)
            referenceData = FUN_140d714d0(reference);

        for (uint32_t i = 0; i < list.size && !result; ++i) {
            void* item = list.entries[i];
            if (item) {
                uint32_t key = owner->unk28;
                Entry* entry = FUN_1401e21e0(item, key);
                if (entry && !((uint8_t)(entry->flags >> 5) & 1)) {
                    QueryContext context;
                    FUN_14072a770(&context, form, target, 0);
                    result = FUN_1405a92b0(entry, &context, referenceData);
                    if (result && !(result->flags & 2)) {
                        if (!FUN_1405a9290(result))
                            result = 0;
                    }
                }
            }
        }

        if (list.entries) {
            FUN_141b114b0(&list);
            list.size = 0;
        }
        FUN_141b10fc0(&list.size);
    }
    return result;
}
}   // namespace f4m_1405ab170

// @f4 0x1405ab4d0
namespace f4m_1405ab4d0 {
struct BGSActionData {
    void* vtable;
    void* spRef;
    void* spTargetRef;
    void* pAction;
};
struct IdleArray;
class TESIdleManager {
public:
    bool CollectIdles(BGSActionData& actionData, IdleArray& idleArray);
};
extern __declspec(thread) BGSActionData* DAT_146a8c8a0;
bool FUN_1405ab520(TESIdleManager* manager, void* actor, void* action, void* target, IdleArray& idleArray);

// src: PC_PDB_2019 0x1405ab4d0
bool TESIdleManager::CollectIdles(BGSActionData& actionData, IdleArray& idleArray)
{
    DAT_146a8c8a0 = &actionData;
    bool result = FUN_1405ab520(this, actionData.spRef, actionData.spTargetRef, actionData.pAction, idleArray);
    DAT_146a8c8a0 = 0;
    return result;
}
}   // namespace f4m_1405ab4d0

// @f4 0x1405ab7c0
namespace f4m_1405ab7c0 {
// src: PC_PDB_2019 0x1405ab7c0

class TESConditionItem;
class TESObjectREFR;
class TESIdleForm;
class BGSAction;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1
    };
}


class BGSAction : public TESForm {
public:
    BSFixedString kKeywordString;
    uint32_t uiIndex;
};

class NiFormArray {
public:
    virtual ~NiFormArray();
    TESForm* GetFormAt(uint32_t auiIndex) const;

    TESForm** m_pBase;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint32_t m_uiCount;
    bool GetAt(uint32_t auiIdx, TESForm*& arpOut) const { if (auiIdx >= m_uiCount) return false; arpOut = m_pBase[auiIdx]; return true; }
};

class IDLE_ANIM_ROOT {
public:
    NiFormArray ActionAnimA;
    NiFormArray LooseAnimA;
    BSFixedString BehaviorGraphName;
};

struct EVENT_COLLECT_FILTER {
    uint32_t AnimationFilter;
    bool bDefaultCheckConditions;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* pDefaultObjects[0x150];
};

class TESCondition {
public:
    TESConditionItem* pHead;
};

struct ObjectEventFinder;
extern "C" BSContainer::ForEachResult FUN_1405ad5a0(ObjectEventFinder* apThis, TESIdleForm* apIdle);
extern "C" void FUN_1405ac750(TESIdleForm* apThis, ObjectEventFinder& arFinder);

struct ObjectEventFinder {
    ObjectEventFinder(
        const TESObjectREFR* apActionRef,
        const TESObjectREFR* apActivatedRef,
        BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
        const EVENT_COLLECT_FILTER* apFilterData,
        bool abIgnoreConditions)
        : pActionRef(apActionRef),
          pActivatedRef(apActivatedRef),
          pOutArray(&arOutArray),
          pFilterData(apFilterData),
          bIgnoreConditions(abIgnoreConditions),
          bFound(false) {
        if (!pActionRef) pActionRef = apActivatedRef;
    }

    BSContainer::ForEachResult operator()(TESIdleForm* apIdle) {
        return FUN_1405ad5a0(this, apIdle);
    }

    const TESObjectREFR* pActionRef;
    const TESObjectREFR* pActivatedRef;
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>* pOutArray;
    const EVENT_COLLECT_FILTER* pFilterData;
    bool bIgnoreConditions;
    bool bFound;
};

class TESIdleForm : public TESForm {
public:
    template <class T>
    void ForEachIdle(T& arFunctor) {
        if (arFunctor(this) == BSContainer::kContinue && pChildArray) {
            TESForm* pChildForm = nullptr;
            for (uint32_t i = 0; pChildArray->GetAt(i, pChildForm); ++i) {
                if (pChildForm) {
                    FUN_1405ac750(static_cast<TESIdleForm*>(pChildForm), arFunctor);
                }
            }
        }
    }

    TESCondition kConditions;
    uint8_t aIdleData[0x08];
    NiFormArray* pChildArray;
};

class TESIdleManager {
public:
    static bool CollectActionIdlesForRoot(
        unsigned int auiAction,
        const IDLE_ANIM_ROOT& arRoot,
        const TESObjectREFR* apActionRef,
        const TESObjectREFR* apActivatedRef,
        BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
        const EVENT_COLLECT_FILTER* apFilterData,
        bool abIgnoreConditionsC);
};

bool TESIdleManager::CollectActionIdlesForRoot(
    unsigned int auiAction,
    const IDLE_ANIM_ROOT& arRoot,
    const TESObjectREFR* apActionRef,
    const TESObjectREFR* apActivatedRef,
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
    const EVENT_COLLECT_FILTER* apFilterData,
    bool abIgnoreConditionsC)
{

    TESForm* pActionForm = BGSDefaultObjectManager::QInstance().pDefaultObjects[static_cast<int>(auiAction)];
    BGSAction* pAction = (pActionForm && pActionForm->cFormType == 6) ? static_cast<BGSAction*>(pActionForm) : nullptr;
    uint32_t uiIndex = pAction ? pAction->uiIndex : 0;
    TESIdleForm* pIdle = pAction ? static_cast<TESIdleForm*>(arRoot.ActionAnimA.GetFormAt(uiIndex)) : nullptr;

    bool bResult = false;
    if (pIdle) {
        ObjectEventFinder eventfinder(apActionRef, apActivatedRef, arOutArray, apFilterData, abIgnoreConditionsC);
        pIdle->ForEachIdle(eventfinder);
        bResult = eventfinder.bFound;
    }
    return bResult;
}
}   // namespace f4m_1405ab7c0

// @f4 0x1405ab8c0
namespace f4m_1405ab8c0 {
void* FUN_1401605e0(void* form);
void FUN_1405ab930(void* model, void* argA, void* argB);
void* FUN_141b41ed0(void* target, void* source);
bool FUN_1405b2fa0(void* npc, void* argA, void* argB);

// Dispatches a per-form request to the handler for the record's type tag.
void FUN_1405ab8c0(void* self, void* a2, void* a3)
{
    unsigned int formType = *((const unsigned char*)self + 0x1a);

    switch (formType) {
    case 0x2d:
        FUN_1405b2fa0(self, a2, a3);
        break;
    case 0x51:
        FUN_141b41ed0(a2, (char*)self + 0x48);
        break;
    default:
        FUN_1405ab930(FUN_1401605e0(self), a3, a2);
        break;
    }
}
}   // namespace f4m_1405ab8c0

// @f4 0x1405ab930
namespace f4m_1405ab930 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142c4bc48[];
void FUN_1400395c0(__int64, __int64);
unsigned char FUN_140802910(__int64, __int64, __int64);
void FUN_1408029f0(__int64, __int64, __int64);
void FUN_141b41ca0(__int64);
__int64 FUN_141b41d40(__int64, __int64);
__int64 FUN_141b41d40(__int64, int);
void FUN_141b41e60(__int64);
void FUN_141b41fc0(__int64, __int64);
__int64 FUN_141b41fe0(__int64);
void FUN_141b457e0(__int64, __int64, __int64);
void FUN_141b458a0(__int64, __int64, __int64);
void FUN_141b459d0(__int64, __int64, unsigned char);

void FUN_1405ab930(__int64 obj, __int64 value, __int64 value2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        int item35;
        int item36;
        __int64 item37;
        __int64 item38;
        __int64 item39;
        __int64 item40;
        __int64 item41;
        __int64 item42;
        __int64 item43;
        __int64 item44;
        __int64 item45;
        __int64 item46;
        __int64 item47;
        __int64 item48;
        __int64 item49;
        __int64 item50;
        __int64 item51;
        __int64 item52;
        __int64 item53;
        __int64 item54;
        __int64 item55;
        __int64 item56;
        __int64 item57;
        __int64 item58;
        __int64 item59;
        __int64 item60;
        __int64 item61;
        __int64 item62;
        __int64 item63;
        __int64 item64;
        __int64 item65;
        __int64 item66;
        __int64 item67;
        __int64 item68;
        __int64 item69;
        __int64 item70;
        __int64 item71;
        int item72;
        int item73;
        __int64 item74;
        __int64 item75;
        __int64 item76;
        __int64 item77;
        __int64 item78;
        __int64 item79;
        __int64 item80;
        __int64 item81;
        __int64 item82;
        __int64 item83;
        __int64 item84;
        __int64 item85;
        __int64 item86;
        __int64 item87;
        __int64 item88;
        __int64 item89;
        __int64 item90;
        __int64 item91;
        __int64 item92;
        __int64 item93;
        __int64 item94;
        __int64 item95;
        __int64 item96;
        __int64 item97;
        __int64 item98;
        __int64 item99;
        __int64 item100;
        __int64 item101;
        __int64 item102;
        __int64 item103;
        __int64 item104;
        __int64 item105;
        __int64 item106;
        __int64 item107;
        __int64 item108;
        int item109;
        int item110;
        __int64 item111;
        __int64 item112;
        __int64 item113;
        __int64 item114;
        __int64 item115;
        __int64 item116;
        __int64 item117;
        __int64 item118;
        __int64 item119;
        __int64 item120;
        __int64 item121;
        __int64 item122;
        __int64 item123;
        __int64 item124;
        __int64 item125;
        __int64 item126;
        __int64 item127;
        __int64 item128;
        __int64 item129;
        __int64 item130;
        __int64 item131;
        __int64 item132;
        __int64 item133;
        __int64 item134;
        __int64 item135;
        __int64 item136;
        __int64 item137;
        __int64 item138;
        __int64 item139;
        __int64 item140;
        __int64 item141;
        __int64 item142;
        __int64 item143;
        __int64 item144;
        __int64 item145;
        int item146;
        int item147;
    } locals;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    FUN_141b41fc0(value2, FUN_141b41d40((__int64)&value3, 0));
    FUN_141b41e60((__int64)&value3);
    if (obj != 0) {
        if (*(unsigned char*)obj != 0) {
            locals.item71 = 0;
            locals.item72 = (unsigned int)0;
            locals.item108 = 0;
            locals.item109 = (unsigned int)0;
            locals.item34 = 0;
            locals.item35 = (unsigned int)0;
            locals.item145 = 0;
            locals.item146 = (unsigned int)0;
            if (value != 0) {
                FUN_141b41ca0((__int64)&value3);
                FUN_1408029f0(value, obj, (__int64)&value3);
                FUN_141b457e0(FUN_141b41fe0((__int64)&value3), (__int64)&locals.item75, (__int64)&locals);
                FUN_141b41e60((__int64)&value3);
            } else {
                FUN_141b457e0(obj, (__int64)&locals.item75, (__int64)&locals);
                value4 = locals.item34;
                FUN_141b458a0(value4 != 0 ? value4 : (__int64)DAT_142c4bb83, (__int64)&locals, (__int64)&locals.item112);
                FUN_1400395c0((__int64)&locals, (__int64)DAT_142c4bc48);
            }
            value5 = locals.item34;
            value6 = (__int64)&locals.item38;
            value7 = value5 != 0 ? value5 : (__int64)DAT_142c4bb83;
            value8 = locals.item108;
            if (FUN_140802910(value8 != 0 ? value8 : (__int64)DAT_142c4bb83, value7, value6) != 0) {
                value9 = locals.item71;
                FUN_141b459d0(value9 != 0 ? value9 : (__int64)DAT_142c4bb83, (__int64)&locals.item38, 1);
                value10 = locals.item71;
                FUN_141b41fc0(value2, FUN_141b41d40((__int64)&value3, value10 != 0 ? value10 : (__int64)DAT_142c4bb83));
                FUN_141b41e60((__int64)&value3);
            }
        }
    }
}
}   // namespace f4m_1405ab930

// @f4 0x1405abb00
namespace f4m_1405abb00 {
class TESForm;
class TESObjectREFR;
struct IDLE_REPLAY_DELAY;
template <class T, int N> class BSTSmallArray;
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apSubject, TESObjectREFR* apTarget, const TESForm* apForm);
    uint64_t data[14];
};
class TESIdleForm {
public:
    TESIdleForm* GetChildIdleToPlay(ConditionCheckParams& arParams, BSTSmallArray<IDLE_REPLAY_DELAY, 1>* apDelays);
    uint32_t GetChildCount() const;
    TESIdleForm* FUN_1405a94e0(uint32_t auiIndex);   // GetChildByIndex
};
class BGSActionData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESIdleForm* pSequence;      // 40
    uint64_t unk48;
    uint32_t uiSequenceIndex;    // 50
};
class TESIdleManager {
    TESIdleForm* GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x1405abb00
TESIdleForm* TESIdleManager::GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget) {
    TESIdleForm* pResult = 0;
    TESIdleForm* pSequence = apActionData->pSequence;
    if (pSequence) {
        const uint32_t uiIndex = apActionData->uiSequenceIndex;
        const uint32_t uiCount = pSequence->GetChildCount();
        if (uiIndex < uiCount) {
            TESIdleForm* pIdle = pSequence->FUN_1405a94e0(uiIndex);
            if (pIdle) {
                ConditionCheckParams kParams(apRef, apTarget, 0);
                TESIdleForm* pChild = pIdle->GetChildIdleToPlay(kParams, 0);
                if (pChild)
                    pIdle = pChild;
            }
            ++apActionData->uiSequenceIndex;
            pResult = pIdle;
            if (apActionData->uiSequenceIndex >= uiCount) {
                apActionData->pSequence = 0;
                apActionData->uiSequenceIndex = 0;
            }
        }
    }
    return pResult;
}
}   // namespace f4m_1405abb00

// @f4 0x1405abbd0
namespace f4m_1405abbd0 {
uint64_t FUN_140152bc0(uint64_t);

uint32_t FUN_1405abbd0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 3)) & 1) != 0)) {
            FUN_140152bc0(value1);
            return 1;
        }
        *reinterpret_cast<uint8_t*>(arg3) = 1;
        return 1;
    }
    *reinterpret_cast<uint8_t*>(arg3) = 1;
    return 1;
}
}   // namespace f4m_1405abbd0

// @f4 0x1405abc10
namespace f4m_1405abc10 {
extern "C" void FUN_140152bc0(void* self);

struct FUN_1405abc10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" int FUN_1405abc10(FUN_1405abc10_Struct** self, uint8_t* out)
{
    FUN_1405abc10_Struct* obj = *self;
    if (obj != nullptr) {
        uint32_t flags = obj->unk10;
        uint8_t bit = (uint8_t)((flags >> 3) & 1);
        if (bit == 0) {
            FUN_140152bc0(obj);
            return 1;
        }
    }
    *out = 1;
    return 1;
}
}   // namespace f4m_1405abc10

// @f4 0x1405abc60
namespace f4m_1405abc60 {
struct Object_1405abc60
{
};

bool FUN_1405a8de0(Object_1405abc60* object, void* arg) throw();

int FUN_1405abc60(void* self, Object_1405abc60** object, bool* result)
{
    Object_1405abc60* o = *object;
    if (o && FUN_1405a8de0(o, 0))
    {
        *result = true;
        return 1;
    }
    *result = false;
    return 1;
}
}   // namespace f4m_1405abc60

// @f4 0x1405abca0
namespace f4m_1405abca0 {
extern "C" bool FUN_1405a8de0(void* self, uint32_t flags);

extern "C" int FUN_1405abca0(void** self, uint8_t* out)
{
    void* obj = *self;
    if (obj != nullptr && FUN_1405a8de0(obj, 0)) {
        *out = 1;
        return 1;
    }
    *out = 0;
    return 1;
}
}   // namespace f4m_1405abca0

// @f4 0x1405abd10
namespace f4m_1405abd10 {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void** data;
    uint32_t capacity;
};
struct ItemArray { BSScrapArrayAllocator allocator; BSTArrayBase base; };
struct Filter {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
};
struct Input { void* field00; void* field08; void* field10; void* field18; void* value; };
struct Context { void* first; void** second; ItemArray* array; };
void FUN_14072a770(Filter*, void*, void*, int);
bool FUN_14072afe0(void*, Filter*);
bool FUN_1405a9290(Input*);
int FUN_1405abd10(Context* context, Input* item)
{
    Filter filter;
    FUN_14072a770(&filter, context->first, *context->second, 0);
    int result = FUN_14072afe0(&item->value, &filter) != 0;
    if (result == 1 && FUN_1405a9290(item)) {
        ItemArray* array = context->array;

        uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), array->allocator.capacity, 8);
        if (index != 0xffffffff) {
            void** slot = &array->allocator.data[index];
            if (slot)
                *slot = item;
        }
    }
    return result;
}
}   // namespace f4m_1405abd10

// @f4 0x1405abed0
namespace f4m_1405abed0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405abed0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405abed0

// @f4 0x1405abf50
namespace f4m_1405abf50 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405abf50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405abf50

// @f4 0x1405abfe0
namespace f4m_1405abfe0 {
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

bool FUN_1405abfe0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405abfe0
