// src/f4staging/f4blk_140b20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140b250a0
namespace f4m_140b250a0 {
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x140089600
    uint32_t GetModRank() const;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESObjectMISC : public TESForm
{
public:
    // src: PC_PDB_2019 0x140344dd0
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

struct BGSInventoryItem
{
    struct Stack
    {
        uint64_t unk00;
        uint64_t unk08;
        Stack* nextStack;
        ExtraDataList* extra;
    };

    TESForm* object;
    Stack* stackData;
};

struct ModSlot
{
    BGSMod::Attachment::Mod* mod;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t rank;
};

class UnkOwner
{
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual bool Unk41();
};

struct UnkOwnerRef
{
    UnkOwner** owner;
};


bool FUN_140b250a0(UnkOwnerRef* ref, ModSlot* slot, BGSInventoryItem* item)
{
    uint32_t rank = 0;
    BGSInventoryItem::Stack* stack = item->stackData;
    do
    {
        if (!stack)
            break;
        rank = stack->extra->GetModRank();
        stack = stack->nextStack;
    } while (rank == 0);
    TESForm* object = item->object;
    return object->cFormType == 0x23 && (static_cast<uint8_t>(object->iFormFlags >> 7) & 1)
        && slot->mod == static_cast<TESObjectMISC*>(object)->GetDefaultMod()
        && ((*ref->owner)->Unk41() || slot->rank == rank);
}
}   // namespace f4m_140b250a0

// @f4 0x140b25160
namespace f4m_140b25160 {
uint32_t FUN_140089600(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b25160(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140089600(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25160

// @f4 0x140b25200
namespace f4m_140b25200 {
uint32_t FUN_140089600(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b25200(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140089600(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25200

// @f4 0x140b25240
namespace f4m_140b25240 {
uint32_t FUN_140089600(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b25240(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140089600(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25240

// @f4 0x140b256e0
namespace f4m_140b256e0 {
// src: PC_PDB_2019 0x140b256e0 (<lambda_f844683a1127a03a96abebac2011ec45>::operator(), ExamineMenu.cpp; params arMod,
// __formal, acRank; local bfound). Lambdas get compiler-made names, so the closure is spelled out as a struct and the
// call operator keeps its address name. For each mod on the examined item that has a loose-mod item (and is not
// tagged with the default object keyword at 0xb18), gives the player that loose mod unless the item already
// carries the same mod at the same rank.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESForm;
class BSExtraData;
class TESBoundObject;
class TESObjectMISC;
class BGSKeyword;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (BGSTypedKeywordValueArray<4>::HasKeyword)
template <int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod::GetLooseMod)
        class Mod
        {
        public:
            TESObjectMISC* GetLooseMod() const;

            char unk00[0xb0];
            BGSTypedKeywordValueArray<4> kKeywords;   // b0
        };
    }
}

// src: PC_PDB_2019 (BGSDefaultObjectManager, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance)
class BGSDefaultObjectManager
{
public:
    char unk000[0xb18];
    BGSKeyword* pModNoLooseModKeyword;   // b18 (reasoned name)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraDataList();
    ~ExtraDataList();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    void SetModRank(unsigned int auiRank);

    volatile long iRefCount;        // 00
    BSExtraData* pHead;             // 08
    BSExtraData** ppTail;           // 10
    unsigned char* pPresence;       // 18
    unsigned int uiLockOwner;       // 20
    volatile long iLockCount;       // 24
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            T* pOld = pObject;
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESObjectREFR::AddInventoryItem)
class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

extern TESObjectREFR* DAT_145aa4388;   // the player

// Callback state of the mod walk: finds whether the item already has this mod at this rank.
struct HasModAtRankFunctor
{
    const BGSMod::Attachment::Mod& rMod;
    const unsigned char& rRank;
    bool& rbFound;
};

// Wrapper the mod walk builds around a callback (skip flag, callback).
struct ModIndexDataVisitor
{
    const bool& rbSkipDisabled;
    HasModAtRankFunctor& rFunctor;
};



struct ModIndexDataVisitorRef
{
    ModIndexDataVisitor& rVisitor;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>)
class BGSObjectInstanceExtra
{
public:
    void FUN_140b2cfd0(ModIndexDataVisitorRef& arVisitor) const;

    void ForEachModIndexData(ModIndexDataVisitor& arVisitor) const
    {
        ModIndexDataVisitorRef kRef = { arVisitor };
        FUN_140b2cfd0(kRef);
    }

    void ForEachMod(HasModAtRankFunctor& aFunctor, bool abSkipDisabled = false) const
    {
        ModIndexDataVisitor kVisitor = { abSkipDisabled, aFunctor };
        ForEachModIndexData(kVisitor);
    }
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct ExamineMenuAddLooseModFunctor
{
    BGSObjectInstanceExtra*& rpInstanceExtra;

    BSContainer::ForEachResult FUN_140b256e0(const BGSMod::Attachment::Mod& arMod, bool, unsigned char acRank) const throw();
};

BSContainer::ForEachResult ExamineMenuAddLooseModFunctor::FUN_140b256e0(const BGSMod::Attachment::Mod& arMod, bool, unsigned char acRank) const throw()
{
    bool bfound = false;
    TESObjectMISC* pLooseMod = arMod.GetLooseMod();
    if (pLooseMod && !arMod.kKeywords.HasKeyword(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pModNoLooseModKeyword))
    {
        HasModAtRankFunctor kFunctor = { arMod, acRank, bfound };
        rpInstanceExtra->ForEachMod(kFunctor);
        if (!bfound)
        {
            BSTSmartPointer<ExtraDataList> spExtra;
            spExtra = new ExtraDataList;
            spExtra->SetModRank(acRank);
            DAT_145aa4388->AddInventoryItem((TESBoundObject*)pLooseMod, spExtra, 1, 0, 0, 0);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b256e0

// @f4 0x140b258a0
namespace f4m_140b258a0 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace BGSMod { namespace Attachment { class Mod; } }

class ExtraDataList {
public:
    unsigned int GetModRank() const;
};

class TESForm {
public:
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned int uiFlags;
    unsigned short usUnknown14;      // meaning unknown
    unsigned short usUnknown16;      // meaning unknown
    unsigned short usUnknown18;      // meaning unknown
    unsigned char cFormType;

    bool IsFlagSet7() const { return (uiFlags >> 7) & 1; }  // flag name unknown
};

class TESBoundObject : public TESForm {};

class TESObjectMISC : public TESBoundObject {
public:
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned long long uiUnknown0;   // meaning unknown
        unsigned long long uiUnknown8;   // meaning unknown
        Stack* spNextStack;
        ExtraDataList* spExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Layout guessed from the one use site; names are guesses.
struct WorkshopEntry {
    BGSMod::Attachment::Mod* pMod;
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned char ucRank;
    unsigned char ucUnknown31;   // meaning unknown
    unsigned short usUnknown32;  // meaning unknown
    unsigned int uiUnknown34;    // meaning unknown
};

struct lambda_bbb8598a179371a9789aca7fa2c6737e;

class WorkbenchMenuBase {
    friend struct lambda_bbb8598a179371a9789aca7fa2c6737e;
public:
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned long long uiUnknown30;   // meaning unknown
    unsigned long long uiUnknown38;   // meaning unknown
    unsigned long long uiUnknown40;   // meaning unknown
    unsigned long long uiUnknown48;   // meaning unknown
    unsigned long long uiUnknown50;   // meaning unknown
    unsigned long long uiUnknown58;   // meaning unknown
    unsigned long long uiUnknown60;   // meaning unknown
    unsigned long long uiUnknown68;   // meaning unknown
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
    unsigned long long uiUnknown90;   // meaning unknown
    unsigned long long uiUnknown98;   // meaning unknown
    unsigned long long uiUnknownA0;   // meaning unknown
    unsigned long long uiUnknownA8;   // meaning unknown
    unsigned long long uiUnknownB0;   // meaning unknown
    unsigned long long uiUnknownB8;   // meaning unknown
    unsigned long long uiUnknownC0;   // meaning unknown
    unsigned long long uiUnknownC8;   // meaning unknown
    unsigned long long uiUnknownD0;   // meaning unknown
    unsigned long long uiUnknownD8;   // meaning unknown
    unsigned long long uiUnknownE0;   // meaning unknown
    unsigned long long uiUnknownE8;   // meaning unknown
    unsigned long long uiUnknownF0;   // meaning unknown
    unsigned long long uiUnknownF8;   // meaning unknown
    unsigned long long uiUnknown100;   // meaning unknown
    unsigned long long uiUnknown108;   // meaning unknown
    unsigned long long uiUnknown110;   // meaning unknown
    unsigned long long uiUnknown118;   // meaning unknown
    unsigned long long uiUnknown120;   // meaning unknown
    unsigned long long uiUnknown128;   // meaning unknown
    unsigned long long uiUnknown130;   // meaning unknown
    unsigned long long uiUnknown138;   // meaning unknown
    unsigned long long uiUnknown140;   // meaning unknown
    unsigned long long uiUnknown148;   // meaning unknown
    unsigned long long uiUnknown150;   // meaning unknown
    unsigned long long uiUnknown158;   // meaning unknown
    unsigned long long uiUnknown160;   // meaning unknown
    unsigned long long uiUnknown168;   // meaning unknown
    unsigned long long uiUnknown170;   // meaning unknown
    unsigned long long uiUnknown178;   // meaning unknown
    unsigned long long uiUnknown180;   // meaning unknown
    unsigned long long uiUnknown188;   // meaning unknown
    unsigned long long uiUnknown190;   // meaning unknown
    unsigned long long uiUnknown198;   // meaning unknown
    unsigned long long uiUnknown1A0;   // meaning unknown
    unsigned long long uiUnknown1A8;   // meaning unknown
    unsigned long long uiUnknown1B0;   // meaning unknown
    unsigned long long uiUnknown1B8;   // meaning unknown
    unsigned long long uiUnknown1C0;   // meaning unknown
    unsigned long long uiUnknown1C8;   // meaning unknown
    unsigned long long uiUnknown1D0;   // meaning unknown
    unsigned long long uiUnknown1D8;   // meaning unknown
    unsigned long long uiUnknown1E0;   // meaning unknown
    unsigned long long uiUnknown1E8;   // meaning unknown
    unsigned long long uiUnknown1F0;   // meaning unknown
    unsigned long long uiUnknown1F8;   // meaning unknown
    unsigned long long uiUnknown200;   // meaning unknown
    unsigned long long uiUnknown208;   // meaning unknown
    unsigned long long uiUnknown210;   // meaning unknown
    unsigned long long uiUnknown218;   // meaning unknown
    unsigned long long uiUnknown220;   // meaning unknown
    unsigned long long uiUnknown228;   // meaning unknown
    unsigned long long uiUnknown230;   // meaning unknown
    unsigned long long uiUnknown238;   // meaning unknown
    unsigned long long uiUnknown240;   // meaning unknown
    unsigned long long uiUnknown248;   // meaning unknown
    unsigned long long uiUnknown250;   // meaning unknown
    unsigned long long uiUnknown258;   // meaning unknown
    unsigned long long uiUnknown260;   // meaning unknown
    unsigned long long uiUnknown268;   // meaning unknown
    unsigned long long uiUnknown270;   // meaning unknown
    unsigned long long uiUnknown278;   // meaning unknown
    unsigned long long uiUnknown280;   // meaning unknown
    unsigned long long uiUnknown288;   // meaning unknown
    unsigned long long uiUnknown290;   // meaning unknown
    unsigned long long uiUnknown298;   // meaning unknown
    unsigned long long uiUnknown2A0;   // meaning unknown
    unsigned long long uiUnknown2A8;   // meaning unknown
    unsigned long long uiUnknown2B0;   // meaning unknown
    unsigned long long uiUnknown2B8;   // meaning unknown
    unsigned long long uiUnknown2C0;   // meaning unknown
    unsigned long long uiUnknown2C8;   // meaning unknown
    WorkshopEntry* pEntriesA;
    unsigned long long uiUnknown2D8;   // meaning unknown
    unsigned long long uiUnknown2E0;   // meaning unknown
    unsigned int uiSelectedIndex;
protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apItem, unsigned int auiRank);
};

struct lambda_bbb8598a179371a9789aca7fa2c6737e {
    WorkbenchMenuBase* pThis;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x140b258a0
BSContainer::ForEachResult lambda_bbb8598a179371a9789aca7fa2c6737e::operator()(const BGSInventoryItem& arItem) const
{
    TESBoundObject* pObject = arItem.pObject;
    BGSInventoryItem::Stack* pStack = arItem.pStackData;
    bool bRemoved = false;
    unsigned int uiRank = 0;

    while (uiRank == 0 && pStack) {
        uiRank = pStack->spExtra->GetModRank();
        pStack = pStack->spNextStack;
    }

    if (pObject->cFormType == 0x23 && pObject->IsFlagSet7()) {
        const WorkshopEntry& rEntry = pThis->pEntriesA[pThis->uiSelectedIndex];
        if (rEntry.pMod == static_cast<TESObjectMISC*>(pObject)->GetDefaultMod()
            && pThis->pEntriesA[pThis->uiSelectedIndex].ucRank == uiRank) {
            pThis->RemoveItemFromWorkshopContainers(pObject, 1);
            bRemoved = true;
        }
    }
    return bRemoved ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140b258a0

// @f4 0x140b25ac0
namespace f4m_140b25ac0 {
uint32_t FUN_140089600(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b25ac0(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140089600(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25ac0
