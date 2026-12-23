// src/f4staging/f4blk_140df0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140dfe140
namespace f4m_140dfe140 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsInCombatantFaction() const;
};

// src: PC_PDB_2019 0x140dfe140
bool Actor::IsInCombatantFaction() const
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(27)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsInCombatantFaction = 0x788 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsInCombatantFaction](this);
    } else {
        result = cache->Value(3);
    }
    return result;
}
}   // namespace f4m_140dfe140

// @f4 0x140dfe470
namespace f4m_140dfe470 {
void FUN_14102b400(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dfe470(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[242](arg0);
    if (result2 != 0) {
        FUN_14102b400(result2);
    }
}
}   // namespace f4m_140dfe470

// @f4 0x140dfe4a0
namespace f4m_140dfe4a0 {
// The part's value at +0x40.  src: reasoned name
struct Part {
    char unknown000[0x40];
    void* value;
};

// An object with an optional part at +0x328.  src: reasoned name
struct Owner {
    char unknown000[0x328];
    Part* part;

    void* FUN_140dfe4a0() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140dfe4a0() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140dfe4a0

// @f4 0x140dfe4c0
namespace f4m_140dfe4c0 {
// The part's setting at +0x40.  src: reasoned name
struct Part {
    char unknown000[0x40];
    void* setting;
};

// An object with an optional part at +0x328.  src: reasoned name
struct Owner {
    char unknown000[0x328];
    Part* part;

    void FUN_140dfe4c0(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140dfe4c0(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140dfe4c0

// @f4 0x140dfe4e0
namespace f4m_140dfe4e0 {
class Object;
struct Result1;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual void V210();
	virtual void V211();
	virtual void V212();
	virtual void V213();
	virtual void V214();
	virtual void V215();
	virtual void V216();
	virtual void V217();
	virtual void V218();
	virtual void V219();
	virtual void V220();
	virtual void V221();
	virtual void V222();
	virtual void V223();
	virtual void V224();
	virtual void V225();
	virtual void V226();
	virtual void V227();
	virtual void V228();
	virtual void V229();
	virtual void V230();
	virtual void V231();
	virtual void V232();
	virtual void V233();
	virtual void V234();
	virtual void V235();
	virtual void V236();
	virtual void V237();
	virtual void V238();
	virtual void V239();
	virtual void V240();
	virtual void V241();
	virtual Result1* V242();
	virtual void V243();
	virtual void V244();
	virtual void V245();
	virtual void V246();
	virtual void V247();
	virtual void V248();
	virtual void V249();
	virtual void V250();
	virtual void V251();
	virtual void V252();
	virtual void V253();
	virtual unsigned char V254();
};

struct Result1
{
	char pad00[0x98];
	unsigned int u98;
};



unsigned int FUN_140dfe4e0(Object* apThis)
{
	unsigned char r0 = apThis->V254();
	if ((unsigned char)r0)
	{
	Result1* r1 = apThis->V242();
	if (r1)
	{
	if (r1->u98 > 0)
	{
	return 2;
	}
	}
	return 1;
	}
	return 0;
}
}   // namespace f4m_140dfe4e0

// @f4 0x140dfe6f0
namespace f4m_140dfe6f0 {
// src: PC_PDB_2019 0x140dfe6f0   Actor::CalculateDamagePerSecond(apTarget), local fresult
// unit Actor_Combat.obj (Game/AI/Actor_Combat.cpp)

class Actor;
class TESForm;
class TESRace;
class AIProcess;
class CombatController;
class CombatInventory;
class TBO_InstanceData;

// src: PC_PDB_2019 (class TBO_InstanceData, 16 bytes: vtable, BSIntrusiveRefCounted at 8)
class TBO_InstanceData {
public:
    virtual void DeleteThis(unsigned int auiFreeMemory);
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointerIntrusiveRefCount {
public:
    static void Attach(T* apObject);
    static void Detach(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            apObject->DeleteThis(1);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

// src: PC_PDB_2019 (class BGSObjectInstance, 16 bytes)
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (class EquippedItem, 40 bytes, game/ai/aiprocess.h)
class EquippedItem {
public:
    BGSObjectInstance Item;
    const void* pEquipSlot;
    uint32_t EquipIndex;
    uint32_t uiPad1c;
    void* spData;
};

// src: PC_PDB_2019 (class BSTArray<EquippedItem,BSTArrayHeapAllocator>, 24 bytes)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* QBegin() const { return static_cast<const T*>(this->data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
    const T* end() const { return size != 0 ? static_cast<const T*>(this->data) + size : 0; }
};

template <class T>
class BSTArrayIterator {
public:
    __forceinline BSTArrayIterator(const BSTArray<T>& arArray, uint32_t auiCount)
    {
        pCurrent = 0;
        if (auiCount != 0)
            pCurrent = arArray.QBegin();
    }

    const T* pCurrent;
};

template <class T, class Functor>
__forceinline void ForEachEquippedItem(const BSTArray<T>& arArray, Functor& arFunctor)
{
    const uint32_t uiCount = arArray.size;
    BSTArrayIterator<T> kIt(arArray, uiCount);
    const T* pEnd = arArray.QEnd();
    while (kIt.pCurrent != pEnd)
    {
        arFunctor(kIt.pCurrent->Item);
        ++kIt.pCurrent;
    }
}

class CombatInventory {
public:
    float CalculateMaximumDPS(Actor* apTarget) const;                          // 0x14103efd0
};

// src: PC_PDB_2019 (class CombatController, pCombatInventory at 0x50)
class CombatController {
public:
    unsigned char unk000[0x50];
    CombatInventory* pCombatInventory;
};

class CombatUtilities {
public:
    static float CalculateItemDPS(Actor* apAttacker, const BGSObjectInstance& arItem,
                                  TESForm* apSecondaryItem, Actor* apTarget);  // 0x1410b7f70
    static bool IsActorUsingUnarmed(Actor* apActor);                           // 0x1410b1da0
};

// src: PC_PDB_2019 (TESRace, the unarmed weapon at 0x5f8)
class TESRace {
public:
    unsigned char unk000[0x5f8];
    TESForm* pUnarmedWeapon;
};

class ActorVtbl {
public:
    uint64_t unk000[0x91];
    TESRace* (*GetRace)(Actor*);            // 0x488
};

extern TESForm* DAT_1459d6f70;

// AIProcess::GetEquippedItemArray and its lock twin share one decorated name in the
// symbol facts, so both stay FUN_ placeholders (0x140e7ace0 -> +0x280, 0x140e7ad00 -> +0x288).
BSSpinLock* FUN_140e7ace0(const AIProcess* apProcess);
const BSTArray<EquippedItem>* FUN_140e7ad00(const AIProcess* apProcess);

// The equipped-item lock, held the way the sibling walks hold theirs: an inline
// acquire and a null-checked inline release.
class EquippedItemsLock {
public:
    __forceinline EquippedItemsLock(const AIProcess* apProcess)
    {
        pLock = FUN_140e7ace0(apProcess);
        if (pLock)
            pLock->Lock();
    }

    __forceinline void Unlock() const
    {
        if (pLock)
            pLock->Unlock();
    }

    BSSpinLock* pLock;
};

// src: PC_PDB_2019 (class Actor, 1168 bytes: pCurrentProcess at 0x300, pCombatController at 0x328)
class Actor {
public:
    float CalculateDamagePerSecond(Actor* apTarget);
    BGSObjectInstance GetUnarmedWeapon();                                      // 0x140dffd80

    ActorVtbl* vtbl;
    unsigned char unk008[0x2f8];
    AIProcess* pCurrentProcess;
    unsigned char unk308[0x20];
    CombatController* pCombatController;
};

__forceinline BGSObjectInstance Actor::GetUnarmedWeapon()
{
    TESRace* pRace = vtbl->GetRace(this);
    TESForm* pForm = DAT_1459d6f70;
    if (pRace->pUnarmedWeapon)
        pForm = pRace->pUnarmedWeapon;
    return BGSObjectInstance(pForm, 0);
}


// A hand-written closure: the accumulator holds the result and the target by address,
// the way the item walk's functor does.
class DPSAccumulator {
public:
    __forceinline DPSAccumulator(Actor* apAttacker, float& arResult, Actor*& arpTarget)
        : pAttacker(apAttacker), pResult(&arResult), ppTarget(&arpTarget) { }

    __forceinline void operator()(const BGSObjectInstance& arItem) const
    {
        *pResult += CombatUtilities::CalculateItemDPS(pAttacker, arItem, 0, *ppTarget);
    }

    Actor* pAttacker;
    float* pResult;
    Actor** ppTarget;
};

__forceinline void ReleaseInstanceData(BGSObjectInstance& arInstance)
{
    TBO_InstanceData* pData = arInstance.spInstanceData.pObject;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
        pData->DeleteThis(1);
}

// src: PC_PDB_2019 0x140dfe6f0
float Actor::CalculateDamagePerSecond(Actor* apTarget)
{
    float fresult = 0.0f;

    AIProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        EquippedItemsLock kLock(pProcess);

        const BSTArray<EquippedItem>* pArray = FUN_140e7ad00(pProcess);
        if (pArray)
        {
            DPSAccumulator kAccumulate(this, fresult, apTarget);
            ForEachEquippedItem(*pArray, kAccumulate);
        }

        kLock.Unlock();

        if (CombatUtilities::IsActorUsingUnarmed(this))
        {
            BGSObjectInstance kUnarmed = GetUnarmedWeapon();
            fresult += CombatUtilities::CalculateItemDPS(this, kUnarmed, 0, apTarget);
            ReleaseInstanceData(kUnarmed);
        }

        if (pCombatController)
        {
            const float fmaximum = pCombatController->pCombatInventory->CalculateMaximumDPS(apTarget);
            float fbest = fmaximum;
            if (fresult > fmaximum)
                fbest = fresult;
            return fbest;
        }

        return fresult;
    }

    {
        BGSObjectInstance kUnarmed = GetUnarmedWeapon();
        fresult = CombatUtilities::CalculateItemDPS(this, kUnarmed, 0, apTarget);
        TBO_InstanceData* pData = kUnarmed.spInstanceData.pObject;
        if (!pData)
            return fresult;
        if (_InterlockedDecrement(&pData->uiRefCount) == 0)
            pData->DeleteThis(1);
    }
    return fresult;
}
}   // namespace f4m_140dfe6f0

// @f4 0x140dfe930
namespace f4m_140dfe930 {
// addr: 0x140dfe930
// src: public symbol PC_PDB_2019 0x140dfe930
// Actor::ResetDamagePerSecond(apTarget)

class Actor_140dfe930;
class ActorKnowledge_140dfe930;
class BSReadWriteLock_140dfe930;
class AIProcess_140dfe930;
struct KnowledgeArray_140dfe930;

// Actor::GetActorKnowledge, BSReadWriteLock::LockForRead, BSReadWriteLock::UnlockRead
extern ActorKnowledge_140dfe930* FUN_140daa2c0(Actor_140dfe930* self, Actor_140dfe930* apTarget);
extern void FUN_141b10930(BSReadWriteLock_140dfe930* self);
extern void FUN_141b10bf0(BSReadWriteLock_140dfe930* self);
extern BSReadWriteLock_140dfe930* FUN_140e4ba40(AIProcess_140dfe930* process);
extern KnowledgeArray_140dfe930* FUN_140e4ba60(AIProcess_140dfe930* process);

class BSReadWriteLock_140dfe930 {
public:
    void LockForRead() { FUN_141b10930(this); }
    void UnlockRead() { FUN_141b10bf0(this); }
};

struct KnowledgeReadLocker_140dfe930 {
    BSReadWriteLock_140dfe930* lock;
    void Lock(BSReadWriteLock_140dfe930* l) { lock = l; lock->LockForRead(); }
    void Unlock() { if (lock) lock->UnlockRead(); }
};

class ActorKnowledge_140dfe930 {
public:
    uint8_t pad00[0x20];
    float fDamagePerSecond;
};

struct KnowledgeEntry_140dfe930 {
    void* key;
    ActorKnowledge_140dfe930* value;
};

struct KnowledgeArray_140dfe930 {
    KnowledgeEntry_140dfe930* data;
    uint64_t capacity;
    uint32_t size;
};

struct KnowledgeRange_140dfe930 {
    KnowledgeEntry_140dfe930* last;
    KnowledgeEntry_140dfe930* first;
    KnowledgeRange_140dfe930(const KnowledgeArray_140dfe930& a) : last(0), first(0) {
        if (a.size) {
            first = a.data;
            last = a.data + a.size;
        }
    }
};

struct CombatTarget_140dfe930 {
    uint8_t pad00[0x2c];
    uint32_t flags;
};

class AIProcess_140dfe930 {
public:
    uint8_t pad00[0x10];
    void* middleHigh;
    uint8_t pad18[0x40];
    CombatTarget_140dfe930* unk58;
};

class Actor_140dfe930 {
public:
    ActorKnowledge_140dfe930* GetActorKnowledge(Actor_140dfe930* apTarget) { return FUN_140daa2c0(this, apTarget); }
    void FUN_140dfe930(Actor_140dfe930* apTarget);

    uint8_t pad000[0x300];
    AIProcess_140dfe930* currentProcess;
};

void Actor_140dfe930::FUN_140dfe930(Actor_140dfe930* apTarget)
{
    AIProcess_140dfe930* process = currentProcess;
    if (!process)
        return;
    if (apTarget) {
        ActorKnowledge_140dfe930* knowledge = GetActorKnowledge(apTarget);
        if (knowledge)
            knowledge->fDamagePerSecond = -3.402823466e38f;
        return;
    }
    if (process->middleHigh) {
        KnowledgeReadLocker_140dfe930 locker;
        locker.Lock(FUN_140e4ba40(process));
        KnowledgeArray_140dfe930* array = FUN_140e4ba60(process);
        KnowledgeEntry_140dfe930* it;
        KnowledgeEntry_140dfe930* end;
        KnowledgeRange_140dfe930 range(*array);
        for (it = range.first, end = range.last; it != end; ++it)
            it->value->fDamagePerSecond = -3.402823466e38f;
        locker.Unlock();
    }
    AIProcess_140dfe930* current = currentProcess;
    if (current->unk58) {
        CombatTarget_140dfe930*& target = current->unk58;
        if (target)
            target->flags &= ~8u;
    }
}
}   // namespace f4m_140dfe930

// @f4 0x140dfed00
namespace f4m_140dfed00 {
uint8_t FUN_140e29f70(char*);
bool FUN_14089df70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140dfed00(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[254](arg0);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value3 != 0) {
            uint8_t result4 = FUN_140e29f70(value3);
            if (result4 == 0) {
                char* value5 = *reinterpret_cast<char**>((arg0 + 0x328));
                return FUN_14089df70(value5, arg1);
            }
            return true;
        }
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x328));
        return FUN_14089df70(value6, arg1);
    }
    return true;
}
}   // namespace f4m_140dfed00
