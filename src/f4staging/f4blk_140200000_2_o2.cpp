// src/f4staging/f4blk_140200000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x140202050
namespace f4m_140202050 {
// One chained slot of the scatter table: a 32-bit key, a value pointer and the
// link to the next slot in the chain.
struct GridTableEntry {
    unsigned int key;            // +0x00
    unsigned int pad;            // +0x04
    void* value;                 // +0x08
    GridTableEntry* next;        // +0x10
};

// The kernel of the scatter table: the bucket count is a power of two, so the
// bucket index is the CRC masked with capacity-1.  src: modding community
struct GridTableKernel {
    unsigned int unk00;          // +0x00
    unsigned int capacity;       // +0x04
    unsigned int freeCount;      // +0x08
    unsigned int goodIndex;      // +0x0c
    void* sentinel;              // +0x10  end-of-chain marker
    unsigned long long unk18;    // +0x18
    GridTableEntry* buckets;     // +0x20

    bool Contains(unsigned int hash, unsigned int key) const
    {
        GridTableEntry* b = buckets;
        if (!b) return false;
        GridTableEntry* e = b + (hash & (capacity - 1));
        if (!e || !e->next) return false;
        do {
            if (e->key == key) return true;
            e = e->next;
        } while (e && e != sentinel);
        return false;
    }
};

// A holder with an eight byte prefix before the scatter table kernel.
struct GridTableHolder {
    void* unk00;                 // +0x00
    GridTableKernel table;       // +0x08
};

// A grid connection node as handed to the visitor.
struct GridConnectionNode {
    unsigned int id;             // +0x00
    unsigned int pad;            // +0x04
    void* gridSet;               // +0x08
};

struct GridVisitor {
    GridTableHolder* holder;     // +0x00
};

// The three shared functions, addressed by their bound placeholders.
void FUN_141b107a0(unsigned int& crc, unsigned int key, unsigned int seed);
bool FUN_14022a800(GridTableKernel* kernel, GridTableEntry* slot, unsigned int hash,
                   const unsigned int& key, void* const& value, unsigned int& previous);
void FUN_14024a140(GridTableKernel* kernel);

// src: PC_PDB_2019 0x140202050
int FUN_140202050(GridVisitor* self, GridConnectionNode* arNode)
{
    unsigned int id = arNode->id;
    GridTableHolder* holder = self->holder;

    unsigned int crc;
    FUN_141b107a0(crc, id, 0);

    if (holder->table.Contains(crc, id))
        return 1;

    void* value = arNode->gridSet;
    const unsigned int key = arNode->id;
    GridTableKernel* kernel = &self->holder->table;

    unsigned int hash;
    FUN_141b107a0(hash, key, 0);
    id = hash;

    GridTableEntry* freeSlot = kernel->buckets;

    if (!FUN_14022a800(kernel, freeSlot, id, key, value, crc)) {
        do {
            FUN_14024a140(kernel);
            freeSlot = kernel->buckets;
        } while (!FUN_14022a800(kernel, freeSlot, id, key, value, crc));
    }
    return 1;
}
}   // namespace f4m_140202050

// @f4 0x1402021c0
namespace f4m_1402021c0 {
// src: reasoned
struct Item_1402021c0
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

void FUN_14021ed80(void* list, const uint32_t* id);

// src: reasoned
struct Target_1402021c0
{
    bool FUN_140241910(Item_1402021c0* item);

    uint8_t unk00[0x50];
    uint8_t list[0x10]; // 0x50
};

// src: reasoned
struct Visitor_1402021c0
{
    int32_t FUN_1402021c0(Item_1402021c0* item);

    Target_1402021c0* target; // 0x00
};

// Adds the item's id to the target's list when the target accepts it. Always continues.
int32_t Visitor_1402021c0::FUN_1402021c0(Item_1402021c0* item)
{
    if (item && target->FUN_140241910(item))
    {
        uint32_t id = item->id;
        FUN_14021ed80(target->list, &id);
    }
    return 1;
}
}   // namespace f4m_1402021c0

// @f4 0x1402022e0
namespace f4m_1402022e0 {
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_1402022e0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Holder_1402022e0
{
    ScrapArray_1402022e0* array;
};

int FUN_1402022e0(Holder_1402022e0* holder, void** value)
{
    ScrapArray_1402022e0* array = holder->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
        new (array->data + index) void*(*value);
    return 1;
}
}   // namespace f4m_1402022e0

// @f4 0x1402024d0
namespace f4m_1402024d0 {
struct FormProcessingContext {
  TESForm **cachedForm;
  bool *cachedResult;
  void *target;
};
extern bool FUN_1401fc360(TESForm *form);
extern void FUN_140202360(void *target, TESForm *form);
// src: reasoned — reuses the cached processing decision for the same form
// identifier.
void ProcessUncachedForm(FormProcessingContext *context, TESForm *form) {
  TESForm *cached = *context->cachedForm;
  bool processed;
  if (cached && cached->iFormID == form->iFormID)
    processed = *context->cachedResult;
  else
    processed = FUN_1401fc360(form);
  if (!processed)
    FUN_140202360(context->target, form);
}
}   // namespace f4m_1402024d0

// @f4 0x1402029c0
namespace f4m_1402029c0 {
struct ActorValue;
struct BSScrapArrayRefr;
struct BSTScrapSetRefr;

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* FUN_14006b1f0();
// src: PDB 1.10.155 TESForm::GetFormByNumericID
TESForm* FUN_140152c90(unsigned int auiFormID);
// src: PDB 1.10.155 PowerUtils::ItemIsPowerReceiver
bool FUN_1401fc140(TESObjectREFR* apRefr);
// src: PDB 1.10.155 PowerUtils::IsConnectedToOutput
bool FUN_140201290(TESObjectREFR* apSource, TESObjectREFR* apTarget);
// src: PDB 1.10.155 AddUnique<TESObjectREFR *, BSScrapArrayAllocator>
void FUN_14021ee80(BSScrapArrayRefr* pArray, TESObjectREFR** ppItem);

// src: PDB 1.10.155
struct ActorValue
{
    unsigned char pad0[0x408];
    ActorValueInfo* pLOGIC_OPERATION;
};

// src: PDB 1.10.155 the B-tree of BSTScrapSet<TESObjectREFR *>
struct BSTScrapSetRefr
{
    struct Node
    {
        TESObjectREFR* pEntries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    void* pArena;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

namespace PowerUtils
{
// src: PDB 1.10.155
struct GridConnection
{
    unsigned int uiConnection;
    unsigned int uiConnector;
};
}

// src: PDB 1.10.155 the lambda inside PowerUtils::PowerGrid::GatherPowered
struct lambda_5067e6c8fd51c7001eb0ce0bf29ff504
{
    __int64 operator()(const PowerUtils::GridConnection* apConnection);

    TESObjectREFR** prefr;
    BSTScrapSetRefr* processedNodeSet;
    BSScrapArrayRefr* nodeQueue;
};

// src: PC_PDB_2019 0x1402029c0
__int64 lambda_5067e6c8fd51c7001eb0ce0bf29ff504::operator()(const PowerUtils::GridConnection* apConnection)
{
    TESObjectREFR* pForm = (TESObjectREFR*)FUN_140152c90(apConnection->uiConnection);
    TESObjectREFR* pconnection = pForm;

    if (pconnection)
    {
        TESObjectREFR* prefr = *this->prefr;
        int iRefPower;
        if (prefr != nullptr)
        {
            ActorValue* pRefActorValues = FUN_14006b1f0();
            iRefPower = (int)prefr->GetActorValue(*pRefActorValues->pLOGIC_OPERATION);
        }
        else
        {
            iRefPower = 0;
        }

        bool bRefHasPower = iRefPower != 0;

        ActorValue* pActorValues = FUN_14006b1f0();
        int iPower = (int)pForm->GetActorValue(*pActorValues->pLOGIC_OPERATION);
        bool bHasPower = iPower != 0;

        bool bConnected;
        if (bRefHasPower)
            bConnected = FUN_140201290(*this->prefr, pForm);
        else if (bHasPower)
            bConnected = !FUN_140201290(pForm, *this->prefr);
        else
            bConnected = false;

        BSTScrapSetRefr::Node* pNode = this->processedNodeSet->pRoot;
        while (pNode != nullptr)
        {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLower = 0;
            unsigned int uiUpper = uiUsed;
            while (uiLower < uiUpper)
            {
                unsigned int uiMiddle = (uiLower + uiUpper) >> 1;
                if (pForm <= pNode->pEntries[uiMiddle])
                    uiUpper = uiMiddle;
                else
                    uiLower = uiMiddle + 1;
            }
            if (uiUpper < uiUsed && pNode->pEntries[uiUpper] == pForm)
                return 1;
            pNode = pNode->pNodes[uiUpper];
        }

        if ((bRefHasPower || bHasPower) && !bConnected)
            return 1;

        if (FUN_1401fc140(*this->prefr))
            return 1;

        FUN_14021ee80(this->nodeQueue, &pconnection);

        return 1;
    }
    return 1;
}
}   // namespace f4m_1402029c0

// @f4 0x140202d30
namespace f4m_140202d30 {
// src: PC_PDB_2019 0x140202d30 (Shared/misc/Workshop.cpp)
// <lambda>::operator(): looks up the reference with the given form ID; if it is within radiator range of the
// captured reference and its form ID is in the captured ID list, it becomes the result. Keeps going until a
// result is found.

// src: PC_PDB_2019 (TESForm, the fields used here)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pVtable;          // 00
    void* pSourceFiles;     // 08
    uint32_t iFormFlags;    // 10
    uint32_t iFormID;       // 14
};

class TESObjectREFR : public TESForm
{
};

namespace PowerUtils
{
    bool IsWithinRadiatorRange(TESObjectREFR& arRadiator, TESObjectREFR& arTarget);
}

// src: PC_PDB_2019 (BSTArray<uint32_t>, the parts used here)
struct RefIDArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* GetData() const { return (uint32_t*)data; }
    uint32_t GetSize() const { return size; }

    uint32_t Find(uint32_t auiID) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if (GetData()[i] == auiID)
                uiIndex = i;
        }
        return uiIndex;
    }

};

// src: PC_PDB_2019 (the captured object: a list of reference form IDs at +0x50)
struct WorkshopRefIDList
{
    TESForm* pOwner;          // 00
    char cHeader[0x48];       // 08
    RefIDArray IDs;           // 50
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: PC_PDB_2019 (the lambda's captures)
struct RadiatorTargetCaptures
{
    TESObjectREFR* pRadiator;        // 00 (captured by reference)
    WorkshopRefIDList* pIDList;      // 08 (captured by reference)
    TESObjectREFR** ppResult;        // 10 (captured by reference)
};

// src: PC_PDB_2019 0x140202d30
ForEachResult FUN_140202d30(const RadiatorTargetCaptures* apCaptures, const uint32_t& auiFormID)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(auiFormID));
    if (pRef && PowerUtils::IsWithinRadiatorRange(*pRef, *apCaptures->pRadiator))
    {
        uint32_t uiID = pRef->iFormID;
        const WorkshopRefIDList& rList = *apCaptures->pIDList;
        bool bInList = rList.IDs.GetSize() ? rList.IDs.Find(uiID) < (uint32_t)-1 : false;
        if (bInList)
            *apCaptures->ppResult = pRef;
    }
    return *apCaptures->ppResult == 0 ? kContinue : kStop;
}
}   // namespace f4m_140202d30

// @f4 0x140202de0
namespace f4m_140202de0 {
uint64_t FUN_140152c90(uint32_t);

bool FUN_140202de0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = FUN_140152c90(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value3) = callResult1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    return value6 == static_cast<uint64_t>(0);
}
}   // namespace f4m_140202de0

// @f4 0x140202e30
namespace f4m_140202e30 {
class ActorValueInfo;

struct ActorValueBlock64
{
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

class ActorValue
{
public:
    ActorValueBlock64 b000, b040, b080, b0C0;
    ActorValueBlock64 b100, b140, b180, b1C0;
    ActorValueBlock64 b200, b240, b280, b2C0;
    ActorValueBlock64 b300;
    ActorValueInfo* pPowerGenerated;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arAV);
    virtual float GetPermanentActorValue(const ActorValueInfo& arAV);
    virtual float GetBaseActorValue(const ActorValueInfo& arAV);
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class TESObjectREFR : public TESForm, public ActorValueOwner
{
public:
};

namespace PowerUtils
{
    bool ItemInterruptsPower(TESObjectREFR& arRef);
}

struct PowerNode
{
    uint32_t uiFormID;
};

struct PowerAccumLambda
{
    TESForm* pSourceForm;
    float* pfTotalPower;
};

// Accumulates base generated power from connected workshop references that do not interrupt power.
// src: PC_PDB_2019 0x140202e30
int FUN_140202e30(PowerAccumLambda* apThis, const PowerNode& arNode)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(arNode.uiFormID));
    if (pRef)
    {
        if (pRef->iFormID != apThis->pSourceForm->iFormID)
        {
            ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
            if (!(pRef->GetBaseActorValue(*pPowerAV) > 0.0f))
                return 1;
            if (PowerUtils::ItemInterruptsPower(*pRef))
                return 1;
        }
        ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
        *apThis->pfTotalPower += pRef->GetBaseActorValue(*pPowerAV);
    }
    return 1;
}
}   // namespace f4m_140202e30

// @f4 0x140202ec0
namespace f4m_140202ec0 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void* FUN_14006b1f0();
extern "C" float DAT_142c4b1f0;

extern "C" int32_t FUN_140202ec0(void* self, uint32_t* idPtr)
{
    void* obj = FUN_140152c90(*idPtr);
    if (obj != nullptr) {
        void* mgr = FUN_14006b1f0();
        uint64_t* vtable = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
        float result = reinterpret_cast<float(*)(void*, void*)>(vtable[1])(
            reinterpret_cast<uint8_t*>(obj) + 0x58,
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x408));
        if (static_cast<int32_t>(result) != 0) {
            void* mgr2 = FUN_14006b1f0();
            uint64_t* vtable2 = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
            reinterpret_cast<void(*)(void*, void*, float)>(vtable2[9])(
                reinterpret_cast<uint8_t*>(obj) + 0x58,
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr2) + 0x410),
                DAT_142c4b1f0);
        }
    }
    return 1;
}
}   // namespace f4m_140202ec0

// @f4 0x140202f30
namespace f4m_140202f30 {
// src: RTTI (class name)
class ActorValueOwner
{
public:
    virtual void Unknown00();
    virtual float GetValue(void* actorValue);                 // 0x08
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void ModValue(void* actorValue, float value);     // 0x48
};

struct Actor_140202f30
{
    char pad00[0x58];
    ActorValueOwner owner;      // 0x58
};

struct ActorValues_140202f30
{
    char pad00[0x408];
    void* first;                // 0x408
    void* second;               // 0x410
};

extern float DAT_142c4b1f0;

Actor_140202f30* FUN_140152c90(uint32_t handle);
ActorValues_140202f30* FUN_14006b1f0();

int FUN_140202f30(uint32_t* handle)
{
    Actor_140202f30* actor = FUN_140152c90(*handle);
    if (actor)
    {
        void* first = FUN_14006b1f0()->first;
        if ((int)actor->owner.GetValue(first) != 0)
        {
            void* second = FUN_14006b1f0()->second;
            actor->owner.ModValue(second, DAT_142c4b1f0);
        }
    }
    return true;
}
}   // namespace f4m_140202f30

// @f4 0x140202fc0
namespace f4m_140202fc0 {
struct SettingKey;

struct SettingCatalog
{
    enum Index
    {
        PrimaryValue = 0x68,
        SecondaryValue = 0x6a
    };

    SettingKey* keys[0x6b];
};

struct SettingReader
{
    virtual ~SettingReader();
    virtual bool HasSetting(const SettingKey* key) const;
    virtual void ClearSetting(const SettingKey* key);
    virtual float ReadSetting(const SettingKey* key) const;
};

struct SettingProvider
{
    std::aligned_storage<0x58, 8>::type providerState;
    SettingReader reader;
};

struct Totals
{
    std::aligned_storage<0x68, 8>::type aggregateState;
    float primaryTotal;
    float secondaryTotal;
};

struct TotalsVisitor
{
    Totals* totals;
    uint32_t FUN_140202fc0(const uint32_t& providerId);
};

SettingProvider* FUN_140152c90(uint32_t providerId);
bool FUN_1401fc360(SettingProvider* provider);
SettingCatalog* FUN_14006b1f0();
bool FUN_140201150(SettingProvider* provider);

uint32_t TotalsVisitor::FUN_140202fc0(const uint32_t& providerId)
{
    SettingProvider* provider = FUN_140152c90(providerId);
    if (provider && !FUN_1401fc360(provider))
    {
        const SettingKey* primary = FUN_14006b1f0()->keys[SettingCatalog::PrimaryValue];
        totals->primaryTotal += provider->reader.ReadSetting(primary);

        if (FUN_140201150(provider))
        {
            const SettingKey* secondary = FUN_14006b1f0()->keys[SettingCatalog::SecondaryValue];
            totals->secondaryTotal += provider->reader.ReadSetting(secondary);
        }
    }
    return 1;
}
}   // namespace f4m_140202fc0
