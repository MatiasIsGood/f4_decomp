// src/f4staging/f4blk_141410000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14141bc40
namespace f4m_14141bc40 {
class ActorValueInfo;

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    char pad000[0x58];
    ActorValueOwner kActorValueOwner;
};

// Adds the ref to the result list.  src: reasoned (lambda in BGSTESObjectREFRBindings.cpp)
struct AddResourceObjectFunctor
{
    void* pResults;
};

namespace GameScript
{
// Visits linked-ref children of a workshop and keeps the resource objects.  src: PC_PDB_2019 (`anonymous namespace'::GetWorkshopResourceObjectsLinkedRefChildVisitor)
class GetWorkshopResourceObjectsLinkedRefChildVisitor
{
public:
    enum RESOURCE_FILTER
    {
        kAll = 0,
        kDamaged = 1,
        kUndamaged = 2
    };

    template <class F> bool CheckItem(TESObjectREFR& arItem, const ActorValueInfo& arInfo, const F& arFunctor);

    void* pVTable;
    void* pUnknown08;
    RESOURCE_FILTER eFilter;
};

// src: PC_PDB_2019 0x14141bc40
template <>
bool GetWorkshopResourceObjectsLinkedRefChildVisitor::CheckItem<AddResourceObjectFunctor>(TESObjectREFR& arItem, const ActorValueInfo& arInfo, const AddResourceObjectFunctor& arFunctor)
{
    bool bResult = false;
    ActorValueOwner& rOwner = arItem.kActorValueOwner;
    float fBaseValue = rOwner.GetBaseActorValue(arInfo);
    if (fBaseValue != 0.0f)
    {
        bResult = true;
        if (eFilter != kAll)
        {
            float fDamage = rOwner.GetActorValue(arInfo) - fBaseValue;
            if (eFilter == kDamaged)
                bResult = fDamage != 0.0f;
            else
                bResult = fDamage == 0.0f;
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_14141bc40

// @f4 0x14141bcd0
namespace f4m_14141bcd0 {
class ActorValueInfo;

struct ActorValueOwner
{
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};

struct ReferenceActorValues
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    const void* handleRefVtable;
    uint32_t refCount;
    const void* activeGraphEventSink;
    const void* animationEventSink;
    const void* inventoryEventSink;
    const void* animationManagerHolder;
    const void* keywordInterface;
    ActorValueOwner values;
};

struct ActorValueFilter
{
    uintptr_t unk00;
    uintptr_t unk08;
    uint32_t mode;

    bool FUN_14141bcd0(const ReferenceActorValues& ref, const ActorValueInfo& info,
                       uint32_t* const& count) const;
};

bool ActorValueFilter::FUN_14141bcd0(const ReferenceActorValues& ref, const ActorValueInfo& info,
                                     uint32_t* const& count) const
{
    const float base = ref.values.GetBaseActorValue(info);
    bool matches = base != 0.0f;
    if (matches) {
        ++*count;
        if (mode) {
            const float change = ref.values.GetActorValue(info) - base;
            matches = mode == 1 ? change != 0.0f : change == 0.0f;
        }
    }
    return matches;
}
}   // namespace f4m_14141bcd0
