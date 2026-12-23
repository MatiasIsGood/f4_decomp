// src/f4staging/f4blk_140d70000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d72380
namespace f4m_140d72380 {
class ActorValueInfo;
class ActorValue { public: ActorValueInfo* unk00; ActorValueInfo* unk08; };
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};
class BaseExtraList {
public:
    bool HasExtra(uint8_t type) const;
    void* pHead;
    void* pTail;
    void* pPresenceBitfield;
};
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class ExtraDataList {
public:
    bool HasType(uint8_t type) const
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return BaseExtraList_.HasExtra(type);
    }
    void* unk00;
    BaseExtraList BaseExtraList_;
    mutable BSReadWriteLock ExtraRWLock;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};
class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};
class TESObjectREFR : public TESObjectREFRBase, public ActorValueOwner {
public:
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8;
    uint64_t unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    ExtraDataList* extraList;
    uint64_t unk108, unk110, unk118, unk120;
};
class ActorState {
public:
    virtual ~ActorState();
protected:
    bool DoGetMoveModeBits(uint16_t bits) const;
};
class Actor;
class BGSEntryPoint {
public:
    enum ENTRY_POINT { ENTRY_POINT_ALLOW_RUNNING_WHILE_OVER_ENCUMBERED = 0x83 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* perkOwner, ...);
};
class BSInputEnableManager {
public:
    bool OtherEventEnabled(uint32_t flag) const;
};
class Actor : public TESObjectREFR, public ActorState {
public:
    bool CanRun() const;
    bool IsOverEncumbered() const;
    uint8_t GetMobilityCrippled() const;
};
struct PlayerControlState_FUN_140d72380 {
    uint8_t unk000[0xb48];
    int32_t unkb48;
    uint32_t unkb4c, unkb50, unkb54, unkb58, unkb5c;
    float unkb60;
};

extern Actor* DAT_1459d6fd0;
extern PlayerControlState_FUN_140d72380* DAT_145aa4388;
extern BSInputEnableManager* DAT_1458d0780;
extern const float DAT_14372c270;

// src: PC_PDB_2019 0x140d72380
bool Actor::CanRun() const
{
    bool result = true;
    if (DoGetMoveModeBits(0x400))
    {
        if (extraList->HasType(0xBB))
            result = false;
    }

    float foverEncumberedRunAllowed = 0.0f;
    ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    if (GetActorValue(*actorValues.unk08) != 0.0f)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_ALLOW_RUNNING_WHILE_OVER_ENCUMBERED,
                                        (Actor*)this, &foverEncumberedRunAllowed);

    if (result)
    {
        if ((IsOverEncumbered() && foverEncumberedRunAllowed == 0.0f) || (this == DAT_1459d6fd0 && DAT_145aa4388->unkb48 != 0 && DAT_14372c270 < DAT_145aa4388->unkb60))
            result = false;
    }
    if (result)
    {
        if (GetMobilityCrippled())
            result = false;
    }
    if (result)
    {
        if (this == DAT_1459d6fd0 && !DAT_1458d0780->OtherEventEnabled(0x100))
            result = false;
    }
    return result;
}
}   // namespace f4m_140d72380
