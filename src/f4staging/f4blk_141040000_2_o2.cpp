// src/f4staging/f4blk_141040000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141042080
namespace f4m_141042080 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

public:
    void *Allocate(unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
    static MemoryManager *GetSingleton() throw() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
    }
};

class HandleManager;
class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void Release() throw() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() throw() : ptr(0) {}
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
    BGSObjectInstance(TESForm *apForm, TBO_InstanceData *apData) throw();
    ~BGSObjectInstance() throw() {
        TBO_InstanceData *pdata = spInstanceData;
        if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
            delete pdata;
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
    BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
enum BIPED_OBJECT {};
class TESRace {
public:
    char raceData[0x1c0];
    BIPED_OBJECT eShieldObject;
};
class Actor : public TESObjectREFR {
public:
    char actorData[0x418 - 0x30];
    TESRace *race;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                                NiPointer<T> &spSmartPointerOut) throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ~ActorRef() throw() {}
    explicit ActorRef(const ActorSource &source) throw() {
        if (source.handle.value) {
            ActorManager::GetSmartPointer(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class CombatController {
public:
    char state[0x68];
    unsigned hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
    ActorSource Attacker() throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

class BGSEquipSlot;
class BGSEquipType {
public:
    static BGSEquipSlot *GetEquipSlotForForm(TESForm *apForm, const TBO_InstanceData *apData) throw();
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor *apAttacker, const BGSObjectInstance &arItem,
                                       TESForm *apSecondaryItem) throw();
};

class CombatInventoryItem {
public:
    static void *operator new(size_t aSize) throw() {
        return MemoryManager::GetSingleton()->Allocate(aSize, 0, false);
    }
};

class TESObjectARMO : public TESForm {
public:
    bool GetShield(BIPED_OBJECT aeShieldObject) const throw();
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatInventoryItemShield : public CombatInventoryItem {
public:
    char data[0x40];
    CombatInventoryItemShield(const BGSObjectInstance &arItem, float afScore, float afMaxRange) throw();
    static float CalculateScore(CombatController *apCombatController, const BGSObjectInstanceT<TESObjectARMO> &arShield) throw();
};

class CombatInventory {
public:
    CombatController *pCombatController;
    bool CheckSlot(const BGSEquipSlot *apSlot) const throw();

protected:
    bool AddItem(CombatInventoryItem *apItem, const BGSEquipSlot *apSlot) throw();
    bool AddArmor(const BGSObjectInstanceT<TESObjectARMO> &arArmor);
};

// src: PC_PDB_2019 0x141042080
bool CombatInventory::AddArmor(const BGSObjectInstanceT<TESObjectARMO> &arArmor) {
    bool bresult = false;
    ActorRef spattacker(pCombatController->Attacker());
    Actor *pattacker = spattacker.actor;
    Actor *pheld = spattacker.held.ptr;
    if (static_cast<TESObjectARMO *>(arArmor.pObject)->GetShield(pattacker->race->eShieldObject)) {
        BGSEquipSlot *pslot = BGSEquipType::GetEquipSlotForForm(arArmor.pObject, arArmor.spInstanceData);
        if (CheckSlot(pslot)) {
            float fscore = CombatInventoryItemShield::CalculateScore(pCombatController, arArmor);
            float frange = CombatUtilities::CalculateItemMaxRange(pattacker, arArmor, 0);
            bresult = AddItem(new CombatInventoryItemShield(arArmor, fscore, frange), pslot);
        }
    }
    if (pheld)
        pheld->Release();
    return bresult;
}
}   // namespace f4m_141042080

// @f4 0x141042560
namespace f4m_141042560 {
struct Result0;

struct Result0
{
	char pad00[0xa8];
	unsigned __int64 ua8;
};

Result0* FUN_14006b2a0();
unsigned char FUN_14103f950(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_1410427d0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
unsigned char FUN_141041540(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned char FUN_141042560(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Result0* r0 = FUN_14006b2a0();
	unsigned __int64 v0 = r0->ua8;
	unsigned char r1 = FUN_14103f950(auiArg0, v0);
	if ((unsigned char)r1)
	{
	unsigned __int64 r2 = FUN_1410427d0(auiArg0, 7, auiArg1, auiArg1);
	return FUN_141041540(auiArg0, r2, v0);

	}
	return 0;
}
}   // namespace f4m_141042560

// @f4 0x141042750
namespace f4m_141042750 {
struct EvaluationContext;
struct SourceRecord;
struct ConditionList;
struct EvaluationEntry;

ConditionList* FUN_14013f630(SourceRecord* source, const char* name);
bool FUN_14103f950(EvaluationContext* context, ConditionList* conditions);
EvaluationEntry* FUN_1410427d0(EvaluationContext* context, uint32_t kind,
                                SourceRecord* subject, SourceRecord* source);
bool FUN_141041540(EvaluationContext* context, EvaluationEntry* entry, ConditionList* conditions);

bool FUN_141042750(EvaluationContext* context, SourceRecord* source)
{
    ConditionList* conditions = FUN_14013f630(source, 0);
    if (FUN_14103f950(context, conditions))
    {
        EvaluationEntry* entry = FUN_1410427d0(context, 8, source, source);
        return FUN_141041540(context, entry, conditions);
    }
    return false;
}
}   // namespace f4m_141042750
