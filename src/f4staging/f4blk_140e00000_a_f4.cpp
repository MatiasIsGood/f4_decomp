// src/f4staging/f4blk_140e00000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140e0ab30
namespace f4m_140e0ab30 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct TBO_InstanceData { virtual ~TBO_InstanceData(); mutable long lRefCount; };
struct TESForm;
struct BGSObjectInstance {
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->lRefCount) == 0) delete pData;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
struct EquippedItem;
struct EquippedItemArray;
struct AIProcess { char kPad[1]; };
BSSpinLock* FUN_140e7ace0(AIProcess* apProcess);
EquippedItemArray* FUN_140e7ad00(const AIProcess* apProcess);
struct AttackStateFunctor { char kPad[1]; };
struct AttackStateCheck { bool* pFoundMeleeAttackState; const AttackStateFunctor* pFunctor; };
struct EquippedItemVisitor { char* pAttackState; AttackStateCheck** ppCheck; };
struct Actor {
    char kPad0[0x130];
    unsigned int uiActorStateFlags;
    char kPad1[0x300 - 0x134];
    AIProcess* pCurrentProcess;
    BSContainer::ForEachResult ForEachAttackState(const AttackStateFunctor& arFunctor) const;
};
BSContainer::ForEachResult FUN_140e0a160(EquippedItemArray* apArray, EquippedItemVisitor& arVisitor);
void FUN_1402f7b50(BGSObjectInstance* apThis, TESForm* apObject, TBO_InstanceData* apInstanceData);

// src: PC_PDB_2019 0x140e0ab30
BSContainer::ForEachResult Actor::ForEachAttackState(const AttackStateFunctor& arFunctor) const {
    bool bfoundMeleeAttackState = false;
    AIProcess* pProcess = pCurrentProcess;
    AttackStateCheck kCheck = { &bfoundMeleeAttackState, &arFunctor };
    AttackStateCheck* pCheck = &kCheck;
    char cState = 0x2b;
    BSContainer::ForEachResult eResult;
    {
        BSSpinLock* pLock = FUN_140e7ace0(pProcess);
        if (pLock) pLock->Lock();
        EquippedItemArray* pArray = FUN_140e7ad00(pProcess);
        if (pArray) {
            EquippedItemVisitor kVisitor = { &cState, &pCheck };
            eResult = FUN_140e0a160(pArray, kVisitor);
        } else
            eResult = BSContainer::kContinue;
        if (pLock) pLock->Unlock();
    }
    if (eResult == BSContainer::kContinue && !bfoundMeleeAttackState && (uiActorStateFlags & 0xE000000)) {
        BGSObjectInstance kInstance;
        FUN_1402f7b50(&kInstance, 0, 0);
        unsigned int uiState = (uiActorStateFlags >> 25) & 7;
        bool bAttack = false;
        if (uiState - 1 <= 1) bAttack = true;
        else if (uiState == 6) bAttack = true;
        else if (uiState - 8 <= 3) bAttack = true;
        else if (uiState == 15) bAttack = true;
        return bAttack ? BSContainer::kStop : BSContainer::kContinue;
    }
    return eResult;
}
}   // namespace f4m_140e0ab30

// @f4 0x140e0add0
namespace f4m_140e0add0 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct TypeHandle_FUN_1402f7b50 {
    TypeHandle_FUN_1402f7b50(void* owner, RefCountedObject* type);   // 0x1402f7b50
    ~TypeHandle_FUN_1402f7b50()
    {
        RefCountedObject* object = type;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis(1);
        }
    }
    void* owner;
    RefCountedObject* type;
};

struct EntryFilter {
    bool* found;
    void* target;
};

struct EntryVisitor {
    uint8_t* kind;
    EntryFilter** filter;
};

struct EntryList;
BSSpinLock* FUN_140e7ace0(void* table);
EntryList* FUN_140e7ad00(void* table);
uint32_t FUN_140e0a8d0(EntryList* list, EntryVisitor* visitor);

struct Owner {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t flags;
    uint32_t unk134;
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
    void* table;
};

uint32_t FUN_140e0add0(Owner* self, void* target)
{
    void* table = self->table;
    bool found = false;
    EntryFilter filter = { &found, target };
    uint8_t kind = 0x2b;
    EntryFilter* filterRef = &filter;
    BSSpinLock* lock = FUN_140e7ace0(table);
    if (lock) {
        lock->Lock();
    }
    EntryList* list = FUN_140e7ad00(table);
    uint32_t result;
    if (list) {
        EntryVisitor visitor = { &kind, &filterRef };
        result = FUN_140e0a8d0(list, &visitor);
    } else {
        result = 1;
    }
    if (lock) {
        lock->Unlock();
    }
    if (result == 1 && !found && (self->flags & 0xe000000)) {
        TypeHandle_FUN_1402f7b50 handle(0, 0);
        switch ((self->flags >> 25) & 7) {
        case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15: case 16: case 17:
            return 0;
        default:
            return 1;
        }
    }
    return result;
}
}   // namespace f4m_140e0add0
