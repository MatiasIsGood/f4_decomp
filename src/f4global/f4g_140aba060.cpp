#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <new>

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
class BGSKeyword;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
class TBO_InstanceData;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// Stand-in for IKeywordFormBase: IKeywordFormBase.h leaves slot 1 as unresolved_vfunc_1.
class RolloverKeywordFormBase
{
public:
    virtual ~RolloverKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// Stand-in for TESObjectREFR using RolloverKeywordFormBase at +0x50 and inline GetInstanceData.
class RolloverTargetRef
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public RolloverKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;

    TBO_InstanceData* GetInstanceData() const
    {
        return spExtraList.pPtr->GetInstanceData();
    }
};

extern const BGSKeyword* DAT_1459d74b8;

// Stand-in for BSTCachedCalculation<lambda> holding BSTOptional<const BGSKeyword*>.
class RolloverKeywordCalc
{
    unsigned char m_Buffer[sizeof(const BGSKeyword*)];
    bool m_bInitialized;

public:
    const BGSKeyword*& operator()()
    {
        if (!m_bInitialized)
        {
            new (m_Buffer) const BGSKeyword*(DAT_1459d74b8);
            m_bInitialized = true;
        }
        return *reinterpret_cast<const BGSKeyword**>(m_Buffer);
    }
};

class RolloverTargetRefCalc;
RolloverTargetRef*& FUN_140ac6420(RolloverTargetRefCalc* apCalc);

struct lambda_3e3c1b40f4889abd1319cced6052d502
{
    RolloverKeywordCalc* pKeywordCalc;
    RolloverTargetRefCalc* pTargetRefCalc;

    bool operator()() const;
};

// src: PC_PDB_2019 0x140aba060
bool lambda_3e3c1b40f4889abd1319cced6052d502::operator()() const
{
    return (*pKeywordCalc)() &&
           FUN_140ac6420(pTargetRefCalc)->HasKeyword((*pKeywordCalc)(), FUN_140ac6420(pTargetRefCalc)->GetInstanceData());
}
