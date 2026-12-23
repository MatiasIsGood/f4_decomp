// src/f4staging/f4blk_1403a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1403af3f0
namespace f4m_1403af3f0 {
struct Ctx_1403af3f0 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x07];
    void* child;
};

extern char* DAT_1436e9b10;
extern char DAT_142c4bb83;

void* FUN_1400960c0(void* object);

char* FUN_1403af3f0(Ctx_1403af3f0* ctx)
{
    if (FUN_1400960c0(ctx->child) != 0)
        return (char*)FUN_1400960c0(ctx->child);

    if (!(ctx->flags & 1))
        return DAT_1436e9b10;
    return &DAT_142c4bb83;
}
}   // namespace f4m_1403af3f0

// @f4 0x1403af4a0
namespace f4m_1403af4a0 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t FUN_1403af4a0(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_1403af4a0

// @f4 0x1403af4b0
namespace f4m_1403af4b0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x400;
    } else {
        fields[4] &= ~0x400;
    }
}
}   // namespace f4m_1403af4b0

// @f4 0x1403af4d0
namespace f4m_1403af4d0 {
struct Target_1403af4d0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* field28;                   
};

struct Source_1403af4d0
{
    uint64_t unk00[0x3e];            
    Target_1403af4d0* field1F0;      
};

struct Owner_1403af4d0
{
    uint64_t unk00[8];               
    uint8_t flag40;                  
    uint8_t unk41[7];                
    void* field48;                   
    uint64_t unk50[15];              
    void* fieldC8;                   
    Source_1403af4d0* fieldD0;       
};

extern void* DAT_1459d6470;

Target_1403af4d0* FUN_1403b3420(Owner_1403af4d0* owner);
void* FUN_140090360(void* arg);
void* FUN_140493890(void* arg);

void* FUN_1403af4d0(Owner_1403af4d0* owner)
{
    Target_1403af4d0* target = owner->fieldD0 ? owner->fieldD0->field1F0 : FUN_1403b3420(owner);

    if (target != 0 && target != DAT_1459d6470 && target->field28 != 0)
        return target->field28;

    void* result = FUN_140090360(owner->field48);
    if (result == 0 && (owner->flag40 & 1) == 0) {
        void* other = owner->fieldC8;
        if (other != 0)
            return FUN_140493890(other);
    }
    return result;
}
}   // namespace f4m_1403af4d0

// @f4 0x1403af540
namespace f4m_1403af540 {
// src: modding community, reference-counted handle subobject
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long handleRefCount;
};

// src: RTTI and primary vtable
class TESForm {
public:
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual001();
    virtual void UnknownVirtual002();
    virtual void UnknownVirtual003();
    virtual void UnknownVirtual004();
    virtual void UnknownVirtual005();
    virtual void UnknownVirtual006();
    virtual void UnknownVirtual007();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual009();
    virtual void UnknownVirtual00A();
    virtual void UnknownVirtual00B();
    virtual void UnknownVirtual00C();
    virtual void UnknownVirtual00D();
    virtual void UnknownVirtual00E();
    virtual void UnknownVirtual00F();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual011();
    virtual void UnknownVirtual012();
    virtual void UnknownVirtual013();
    virtual void UnknownVirtual014();
    virtual void UnknownVirtual015();
    virtual void UnknownVirtual016();
    virtual void UnknownVirtual017();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual019();
    virtual void UnknownVirtual01A();
    virtual void UnknownVirtual01B();
    virtual void UnknownVirtual01C();
    virtual void UnknownVirtual01D();
    virtual void UnknownVirtual01E();
    virtual void UnknownVirtual01F();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual021();
    virtual void UnknownVirtual022();
    virtual void UnknownVirtual023();
    virtual void UnknownVirtual024();
    virtual void UnknownVirtual025();
    virtual void UnknownVirtual026();
    virtual void UnknownVirtual027();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual029();
    virtual void UnknownVirtual02A();
    virtual void UnknownVirtual02B();
    virtual void UnknownVirtual02C();
    virtual void UnknownVirtual02D();
    virtual void UnknownVirtual02E();
    virtual void UnknownVirtual02F();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual031();
    virtual void UnknownVirtual032();
    virtual void UnknownVirtual033();
    virtual void UnknownVirtual034();
    virtual void UnknownVirtual035();
    virtual void UnknownVirtual036();
    virtual void UnknownVirtual037();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual039();
    virtual void UnknownVirtual03A();
    virtual void UnknownVirtual03B();
    virtual void UnknownVirtual03C();
    virtual void UnknownVirtual03D();
    virtual void UnknownVirtual03E();
    virtual void UnknownVirtual03F();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual041();
    virtual void UnknownVirtual042();
    virtual void UnknownVirtual043();
    virtual void UnknownVirtual044();
    virtual void UnknownVirtual045();
    virtual void UnknownVirtual046();
    virtual void UnknownVirtual047();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual049();
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
};

// src: RTTI and primary vtable, with a reasoned name for the cell callback
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void UnknownVirtual04A();
    virtual void UnknownVirtual04B();
    virtual void UnknownVirtual04C();
    virtual void UnknownVirtual04D();
    virtual void UnknownVirtual04E();
    virtual void UnknownVirtual04F();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual051();
    virtual void UnknownVirtual052();
    virtual void UnknownVirtual053();
    virtual void UnknownVirtual054();
    virtual void UnknownVirtual055();
    virtual void UnknownVirtual056();
    virtual void UnknownVirtual057();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual059();
    virtual void UnknownVirtual05A();
    virtual void UnknownVirtual05B();
    virtual void UnknownVirtual05C();
    virtual void UnknownVirtual05D();
    virtual void UnknownVirtual05E();
    virtual void UnknownVirtual05F();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual061();
    virtual void UnknownVirtual062();
    virtual void UnknownVirtual063();
    virtual void UnknownVirtual064();
    virtual void UnknownVirtual065();
    virtual void UnknownVirtual066();
    virtual void UnknownVirtual067();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual069();
    virtual void UnknownVirtual06A();
    virtual void UnknownVirtual06B();
    virtual void UnknownVirtual06C();
    virtual void UnknownVirtual06D();
    virtual void UnknownVirtual06E();
    virtual void UnknownVirtual06F();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual071();
    virtual void UnknownVirtual072();
    virtual void UnknownVirtual073();
    virtual void UnknownVirtual074();
    virtual void UnknownVirtual075();
    virtual void UnknownVirtual076();
    virtual void UnknownVirtual077();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual079();
    virtual void UnknownVirtual07A();
    virtual void UnknownVirtual07B();
    virtual void UnknownVirtual07C();
    virtual void UnknownVirtual07D();
    virtual void UnknownVirtual07E();
    virtual void UnknownVirtual07F();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual081();
    virtual void UnknownVirtual082();
    virtual void UnknownVirtual083();
    virtual void UnknownVirtual084();
    virtual void UnknownVirtual085();
    virtual void UnknownVirtual086();
    virtual void UnknownVirtual087();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual089();
    virtual void UnknownVirtual08A();
    virtual void UnknownVirtual08B();
    virtual void UnknownVirtual08C();
    virtual void UnknownVirtual08D();
    virtual void UnknownVirtual08E();
    virtual void UnknownVirtual08F();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual091();
    virtual void UnknownVirtual092();
    virtual void UnknownVirtual093();
    virtual void UnknownVirtual094();
    virtual void UnknownVirtual095();
    virtual void UnknownVirtual096();
    virtual void UnknownVirtual097();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual099();
    virtual void UnknownVirtual09A();
    virtual void UnknownVirtual09B();
    virtual void UnknownVirtual09C();
    virtual void UnknownVirtual09D();
    virtual void UnknownVirtual09E();
    virtual void UnknownVirtual09F();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A1();
    virtual void UnknownVirtual0A2();
    virtual void UnknownVirtual0A3();
    virtual void UnknownVirtual0A4();
    virtual void UnknownVirtual0A5();
    virtual void UnknownVirtual0A6();
    virtual void UnknownVirtual0A7();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0A9();
    virtual void UnknownVirtual0AA();
    virtual void UnknownVirtual0AB();
    virtual void UnknownVirtual0AC();
    virtual void UnknownVirtual0AD();
    virtual void UnknownVirtual0AE();
    virtual void UnknownVirtual0AF();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B1();
    virtual void UnknownVirtual0B2();
    virtual void UnknownVirtual0B3();
    virtual void UnknownVirtual0B4();
    virtual void UnknownVirtual0B5();
    virtual void UnknownVirtual0B6();
    virtual void UnknownVirtual0B7();
    virtual void UnknownVirtual0B8();
    virtual void UpdateCellState();
};

// src: RTTI for the base and reasoned name for the count-bearing extra data
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint64_t unknown10;
};

struct CellLoadExtra : BSExtraData {
    uint32_t loadCount;
};

// src: unlock symbol and matching read and write lock operations
class BSReadWriteLock {
public:
    void UnlockWrite() throw();

    uint32_t writerThread;
    uint32_t lockState;
};

// src: reasoned names for the extra data and its lock
struct CellExtraDataList {
    uint64_t unknown00;
    BSExtraData* head;
    uint64_t unknown10;
    uint64_t unknown18;
    BSReadWriteLock lock;
};

// src: reasoned name for the cell's array of reference pointers
struct CellReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
    TESObjectREFR* operator[](int64_t index) const
    {
        return static_cast<TESObjectREFR**>(data)[index];
    }
};

// src: reasoned name from the cell's extra data and reference array
class TESObjectCELL : public TESForm {
public:
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    CellExtraDataList* extraData;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    CellReferenceArray references;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    BSSpinLock referenceLock;

    void FUN_1403af540(bool acquire);
    void FUN_1403c4720();
};

extern BSSpinLock DAT_1459d6d40;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// src: reasoned name for the per-thread allocation context
struct ThreadAllocationState {
    uint32_t context;
};
extern __declspec(thread) ThreadAllocationState DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);
CellLoadExtra* FUN_14007f230(void* storage);
void FUN_140080410(BSExtraData** head, BSExtraData* entry) throw();
void FUN_140080480(BSExtraData** head, BSExtraData* entry, bool destroy) throw();
BSExtraData* FUN_140080680(BSExtraData** head, uint8_t type) throw();
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b10930(BSReadWriteLock* lock) throw();
void FUN_141b109b0(BSReadWriteLock* lock) throw();
void FUN_141b10bf0(BSReadWriteLock* lock) throw();

struct CellExtraDataReadGuard {
    explicit CellExtraDataReadGuard(BSReadWriteLock* readLock) : lock(readLock)
    {
        FUN_141b10930(lock);
    }

    ~CellExtraDataReadGuard()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock* lock;
};

struct CellExtraDataWriteGuard {
    explicit CellExtraDataWriteGuard(BSReadWriteLock* writeLock) : lock(writeLock)
    {
        FUN_141b109b0(lock);
    }

    ~CellExtraDataWriteGuard()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

// src: reasoned name from the ownership and recursion count checks
inline void ReleaseCellSpinLock(BSSpinLock& lock)
{
    lock.Unlock();
}

// src: reasoned name from the cell load entry's acquisition and release
void TESObjectCELL::FUN_1403af540(bool acquire)
{
    FUN_1400244d0(&DAT_1459d6d40, 0);
    ThreadAllocationState savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0.context = 94;

    CellLoadExtra* entry;
    {
        CellExtraDataList* extraData = this->extraData;
        CellExtraDataReadGuard readLock(&extraData->lock);
        entry = static_cast<CellLoadExtra*>(FUN_140080680(&extraData->head, 9));
    }

    if (!entry) {
        if (!acquire)
            goto restoreContext;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = DAT_1438cc980.Allocate(sizeof(CellLoadExtra), 0, false);
        entry = storage ? FUN_14007f230(storage) : nullptr;

        {
            CellExtraDataList* extraData = this->extraData;
            CellExtraDataWriteGuard writeLock(&extraData->lock);
            FUN_140080410(&extraData->head, entry);
        }

        FUN_1403c4720();
        int32_t index = static_cast<int32_t>(references.size) - 1;
        while (index >= 0) {
            TESObjectREFR* reference = references[index];
            if (reference) {
                _InterlockedIncrement(&reference->handleRefCount);
                reference->UpdateCellState();
                BSHandleRefObject* handle = reference;
                if ((_InterlockedDecrement(&handle->handleRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            --index;
        }

        ReleaseCellSpinLock(referenceLock);
    }

    if (entry) {
        if (acquire)
            ++entry->loadCount;
        else
            --entry->loadCount;
        if (entry->loadCount == 0) {
            CellExtraDataList* extraData = this->extraData;
            CellExtraDataWriteGuard writeLock(&extraData->lock);
            FUN_140080480(&extraData->head, entry, true);
        }
    }

restoreContext:
    DAT_146a8c9c0 = savedContext;
    ReleaseCellSpinLock(DAT_1459d6d40);
}
}   // namespace f4m_1403af540

// @f4 0x1403af760
namespace f4m_1403af760 {
extern void FUN_141b10930(void* lock);
extern void FUN_141b10bf0(void* lock);
extern void* FUN_140080680(void* list, unsigned char type);
struct ExtraDataLockGuard
{
    void* lock;
    ExtraDataLockGuard(void* value) : lock(value) { FUN_141b10930(lock); }
    ~ExtraDataLockGuard() throw() { if (lock) FUN_141b10bf0(lock); }
};
// src: reasoned name; checks for extra-data type 9 while holding the list lock.
bool HasLockedExtraDataType9(void* object) throw()
{
    char* data = *reinterpret_cast<char**>(static_cast<char*>(object) + 0x48);
    void* result;
    {
        ExtraDataLockGuard guard(data + 0x20);
        result = FUN_140080680(data + 8, 9);
    }
    return result != 0;
}
}   // namespace f4m_1403af760

// @f4 0x1403af7b0
namespace f4m_1403af7b0 {
// addr: 0x1403af7b0
// src: public symbol PC_PDB_2019 0x1403af7b0
// TESObjectCELL::IsActorCellOwner(apActor): true when the acting reference, its owner, or its base owns the cell.

class TESActorBase_1403af7b0;

class TESForm_1403af7b0
{
public:
    uint64_t unk00;             // 0x00
    uint64_t unk08;             // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;    // 0x1A
};

struct OBJ_REFR_1403af7b0
{
    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    TESForm_1403af7b0* pObject; // 0x20
    uint64_t unk28; // 0x28
};

class TESObjectREFR_1403af7b0
{
public:
    TESForm_1403af7b0* FUN_14047ed20() const;

    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint64_t unk28; // 0x28
    uint64_t unk30; // 0x30
    uint64_t unk38; // 0x38
    uint64_t unk40; // 0x40
    uint64_t unk48; // 0x48
    uint64_t unk50; // 0x50
    uint64_t unk58; // 0x58
    uint64_t unk60; // 0x60
    uint64_t unk68; // 0x68
    uint64_t unk70; // 0x70
    uint64_t unk78; // 0x78
    uint64_t unk80; // 0x80
    uint64_t unk88; // 0x88
    uint64_t unk90; // 0x90
    uint64_t unk98; // 0x98
    uint64_t unkA0; // 0xA0
    uint64_t unkA8; // 0xA8
    uint64_t unkB0; // 0xB0
    uint64_t unkB8; // 0xB8
    OBJ_REFR_1403af7b0 data;  // 0xC0
};

class TESObjectCELL_1403af7b0
{
public:
    TESForm_1403af7b0* FUN_1403b3220() const;
    bool FUN_1403af8e0(TESActorBase_1403af7b0* apActorBase);
    bool FUN_1403af7b0(TESObjectREFR_1403af7b0* apActor);
};

class TESActorBase_1403af7b0 : public TESForm_1403af7b0
{
};

bool TESObjectCELL_1403af7b0::FUN_1403af7b0(TESObjectREFR_1403af7b0* apActor)
{
    bool bResult = false;

    if (apActor && apActor->data.pObject->cFormType == 0x2D)
    {
        TESForm_1403af7b0* pOwner = apActor->FUN_14047ed20();
        if (!pOwner || pOwner->cFormType != 0x2D)
        {
            if (pOwner && FUN_1403b3220() == pOwner)
                bResult = true;
            pOwner = apActor->data.pObject;
        }
        if (!bResult)
            bResult = FUN_1403af8e0(static_cast<TESActorBase_1403af7b0*>(pOwner));
    }

    return bResult;
}
}   // namespace f4m_1403af7b0

// @f4 0x1403af860
namespace f4m_1403af860 {
class TESForm;
class PlayerCharacter : public Actor {
public:
    bool ReportsCrime() const {
        return (*reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(this) + 0xdff) & 0x20) != 0;
    }
};
extern "C" PlayerCharacter* DAT_1459d6fd0;
extern "C" PlayerCharacter* DAT_145aa4388;
class TESObjectCELL {
public:
    TESForm* GetOwner() const;
    bool IsActorCellOwner(TESObjectREFR*);
    bool IsActorTrespassing(TESObjectREFR* actor);
    uint16_t Flags() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x40); }
    bool IsPublicArea() const { return (Flags() & 0x20) != 0; }
    bool IsHandChanged() const { return (Flags() & 0x40) != 0; }
};

// src: PC_PDB_2019 0x1403af860
bool TESObjectCELL::IsActorTrespassing(TESObjectREFR* actor)
{
    bool trespassing = false;
    if ((actor != DAT_1459d6fd0 || DAT_145aa4388->ReportsCrime()) &&
        GetOwner() && !IsPublicArea() && !IsHandChanged())
        trespassing = !IsActorCellOwner(actor);
    return trespassing;
}
}   // namespace f4m_1403af860

// @f4 0x1403af8e0
namespace f4m_1403af8e0 {
extern "C" int FUN_14008b190(void* self);
extern "C" void* FUN_1403b3220(void* self);
extern "C" void FUN_1403af940(void* a, void* b, uint32_t c);

struct Cls_1403af8e0 {
    uint8_t unk00[0x48];
    void* ptr48;
};

extern "C" void FUN_1403af8e0(Cls_1403af8e0* self, void* arg)
{
    int idx = FUN_14008b190(self->ptr48);
    if (idx == -1) {
        idx = 0;
    }
    void* p = FUN_1403b3220(self);
    FUN_1403af940(arg, p, static_cast<uint32_t>(idx));
}
}   // namespace f4m_1403af8e0

// @f4 0x1403af940
namespace f4m_1403af940 {
struct Form
{
    void* virtualFunctions;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t revision;
    uint8_t formType;
};

struct Faction;
struct FactionRanks
{
    void* virtualFunctions;
};

struct ActorBase : Form
{
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    FactionRanks ranks;
};

struct CharacterState;
struct PlayerData;

extern PlayerData* DAT_145aa4388;
ActorBase* FUN_140d702a0(PlayerData* data);
CharacterState* FUN_140da4320(PlayerData* data);
int32_t FUN_140588ca0(CharacterState* state, Form* actorBase);
int8_t FUN_140149a80(FactionRanks* ranks, Faction* faction, bool usePlayerRules);
int32_t FUN_140eb7540(PlayerData* data, Faction* faction);

bool FUN_1403af940(ActorBase* actor, Form* criterion, int32_t minimumRank)
{
    bool qualifies = false;
    if (criterion && actor)
    {
        if (criterion->formType == 0x2d)
        {
            if (criterion == actor ||
                (actor == FUN_140d702a0(DAT_145aa4388) &&
                    FUN_140588ca0(FUN_140da4320(DAT_145aa4388), criterion) > 0))
            {
                qualifies = true;
            }
        }
        else if (criterion->formType == 0x0e)
        {
            Faction* faction = reinterpret_cast<Faction*>(criterion);
            if (FUN_140149a80(&actor->ranks, faction, actor->formId == 7) >= minimumRank)
            {
                qualifies = true;
            }
            else if (actor == FUN_140d702a0(DAT_145aa4388) && FUN_140eb7540(DAT_145aa4388, faction) > 0)
            {
                qualifies = true;
            }
        }
    }
    return qualifies;
}
}   // namespace f4m_1403af940

// @f4 0x1403afa20
namespace f4m_1403afa20 {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESWorldSpace : public TESForm {};

struct ExteriorCellData {
    int gridX;
    int gridY;
};

class TESObjectCELL : public TESForm {
public:
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;

private:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    bool IsPersistent() const { return (formFlags >> 10) & 1; }
    int GetGridX() const { return exteriorData ? exteriorData->gridX : 0; }
    int GetGridY() const { return exteriorData ? exteriorData->gridY : 0; }

    char cellComponents[0x20];
    uint16_t cellFlags;
    char cellEditorData[0xE];
    ExteriorCellData* exteriorData;
    char cellRuntimeData[0x70];
    TESWorldSpace* worldSpace;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: PC_PDB_2019 0x1403afa20
void TESObjectCELL::GetFormDetailedString(char* buffer, unsigned int capacity) const
{
    if (IsInterior()) {
        const unsigned int cellID = formID;
        FormatTextBuffer(buffer, capacity, "'%s' (%08X)", GetFormEditorID(), cellID);
    } else if (TESWorldSpace* world = worldSpace) {
        const unsigned int worldID = world->formID;
        const int gridY = GetGridY();
        const int gridX = GetGridX();
        const bool persistent = IsPersistent();
        const unsigned int cellID = formID;
        FormatTextBuffer(buffer, capacity, "%s'%s' (%08X) (%i, %i) in WorldSpace '%s' (%08X)",
                         persistent ? "Persistent cell " : "", GetFormEditorID(), cellID, gridX, gridY,
                         world->GetFormEditorID(), worldID);
    } else {
        const unsigned int cellID = formID;
        FormatTextBuffer(buffer, capacity, "'%s' (%08X) Invalid WorldSpace", GetFormEditorID(), cellID);
    }
}
}   // namespace f4m_1403afa20

// @f4 0x1403afeb0
namespace f4m_1403afeb0 {
uint64_t FUN_1403afeb0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (!((value1 & 1) == 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    return value2;
}
}   // namespace f4m_1403afeb0

// @f4 0x1403afed0
namespace f4m_1403afed0 {
class TESFileArray;
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* fullName;
};

struct CellSpinLock
{
    uint32_t owningThread;
    uint32_t lockCount;
};

class ExtraDataList;
struct InteriorCellData;
struct TESObjectCELL : TESForm, TESFullName
{
    CellSpinLock grassCreateLock;
    CellSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraList;
    union
    {
        void* cellData;
        InteriorCellData* interiorData;
    };
    InteriorCellData* FUN_1403afed0() const;
};

InteriorCellData* TESObjectCELL::FUN_1403afed0() const
{
    if ((cellFlags & 1) == 0)
        return nullptr;
    return interiorData;
}
}   // namespace f4m_1403afed0

// @f4 0x1403afef0
namespace f4m_1403afef0 {
// Reasoned: the object at 0x50, or NULL while flag 1 (at 0x40) is set.
struct FUN_1403afef0_Object
{
    void* FUN_1403afef0() const;

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[0xf];
    void*   object; // 0x50
};

void* FUN_1403afef0_Object::FUN_1403afef0() const
{
    if (flags & 1)
        return NULL;
    return object;
}
}   // namespace f4m_1403afef0

// @f4 0x1403aff10
namespace f4m_1403aff10 {
class TESFileArray;
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* fullName;
};

struct CellSpinLock
{
    uint32_t owningThread;
    uint32_t lockCount;
};

class ExtraDataList;
struct InteriorCellData;
struct TESObjectCELL : TESForm, TESFullName
{
    CellSpinLock grassCreateLock;
    CellSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraList;
    union
    {
        void* cellData;
        InteriorCellData* interiorData;
    };
    InteriorCellData* FUN_1403aff10() const;
};

InteriorCellData* TESObjectCELL::FUN_1403aff10() const
{
    if ((cellFlags & 1) == 0)
        return nullptr;
    return interiorData;
}
}   // namespace f4m_1403aff10
