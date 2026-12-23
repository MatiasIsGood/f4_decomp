// src/f4staging/f4blk_141040000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x141042230
namespace f4m_141042230 {
class BGSEquipSlot;
class CombatController;
class HandleManager;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return FUN_140023870(arHandle, arSmartPointer);
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;   // 0x8
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }

    TESForm* pObject;                    // 0x0
    TBO_InstanceData* spInstanceData;    // 0x8
};

class BGSEquipType {
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* aapTorch, const TBO_InstanceData* apInstanceData);
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arInstance, TESForm* apAmmo);
};

class TESObjectLIGH : public TESForm {
};

class CombatInventoryItem {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pVtable;                   // 0x0
    unsigned int uiRefCount;         // 0x8
    unsigned int uiPad0C;            // 0xc
    void* pItemObject;               // 0x10
    void* pItemInstanceData;         // 0x18
    float fScore;                    // 0x20
    unsigned int uiFlags;            // 0x24
    void* pSlotEquipSlot;            // 0x28
    unsigned int uiSlotSlots;        // 0x30
};

class CombatInventoryItemTorch : public CombatInventoryItem {
public:
    CombatInventoryItemTorch(TESForm* aapTorch, float afScore, float afMaxRange);
    static float CalculateScore(CombatController* apCombatController, TESObjectLIGH* apTorch);

    float fMaxRange;                 // 0x38
};

extern ActorHandle DAT_1438cce04;

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, ActorHandle ahHandle) : pPtr(apPtr)
    {
        hHandle.iBits = (apPtr ? DAT_1438cce04 : ahHandle).iBits;
    }

    T* pPtr;                // 0x0
    ActorHandle hHandle;    // 0x8
};

template <class T>
class CombatHandleSmartPtr {
public:
    explicit CombatHandleSmartPtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    operator T*() const { return pPtr; }

    NiPointer<T> spPtr;     // 0x0
    T* pPtr;                // 0x8
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    unsigned int uiUnk6C;   // 0x6c
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    uint64_t uiUnkC0;   // 0xc0
    uint64_t uiUnkC8;   // 0xc8
    uint64_t uiUnkD0;   // 0xd0
    uint64_t uiUnkD8;   // 0xd8
    uint64_t uiUnkE0;   // 0xe0
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    uint64_t uiUnkF8;   // 0xf8
    uint64_t uiUnk100;   // 0x100
    uint64_t uiUnk108;   // 0x108
    uint64_t uiUnk110;   // 0x110
    uint64_t uiUnk118;   // 0x118
    uint64_t uiUnk120;   // 0x120
    uint64_t uiUnk128;   // 0x128
    uint64_t uiUnk130;   // 0x130
    uint64_t uiUnk138;   // 0x138
    uint64_t uiUnk140;   // 0x140
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    uint64_t uiUnk160;   // 0x160
    uint64_t uiUnk168;   // 0x168
    uint64_t uiUnk170;   // 0x170
    Actor* pCachedAttacker;   // 0x178
};


class CombatInventory {
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;
protected:
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
    bool AddTorch(TESObjectLIGH* apTorch);
public:
    CombatController* pCombatController;   // 0x0
};

// src: PC_PDB_2019 0x141042230
bool CombatInventory::AddTorch(TESObjectLIGH* apTorch)
{
    bool bResult = false;
    const BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlotForForm(apTorch, 0);
    if (CheckSlot(pSlot)) {
        CombatHandleSmartPtr<Actor> spAttacker(pCombatController->GetAttacker());
        Actor* pAttacker = spAttacker;
        const float fScore = CombatInventoryItemTorch::CalculateScore(pCombatController, apTorch);
        const float fMaxRange = CombatUtilities::CalculateItemMaxRange(pAttacker, apTorch, 0);
        bResult = AddItem(new CombatInventoryItemTorch(apTorch, fScore, fMaxRange), pSlot);
    }
    return bResult;
}
}   // namespace f4m_141042230

// @f4 0x141042400
namespace f4m_141042400 {
// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFile;

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A spell, enchantment or potion; the virtual functions before GetSpellType are not named here.  src: RTTI (MagicItem)
class MagicItem : public TESForm {
public:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    // src: SpellItem vtable slot 0x338
    virtual int GetSpellType() const;
};

// src: PC_PDB_2019 (SpellItem)
class SpellItem : public MagicItem {
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 BGSEquipType
class BGSEquipType {
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied as plain bit patterns.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

// The handle that names no object.
extern const BSPointerHandle<Actor> DAT_1438cce04;

class HandleManager;

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
struct BSPointerHandleManagerEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManagerEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A cached object pointer, or a handle when no pointer is cached.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T>& ahObject)
        : pObject(apObject)
        , hObject(apObject ? DAT_1438cce04 : ahObject) {}
};

// Holds the object of a proxy alive for its lifetime.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 CombatController
class CombatController {
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, GetAttackerHandle()); }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSPointerHandle<Actor> hAttacker;  // +0x68
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    Actor* pCachedAttacker;  // +0x178
};

// Walks the effects of a magic item.  src: RTTI (MagicItemTraversalFunctor)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// Checks whether an actor is skilled enough to use a magic item.  src: PC_PDB_2019 CombatMagicItemSkillChecker
class CombatMagicItemSkillChecker : public MagicItemTraversalFunctor {
public:
    CombatMagicItemSkillChecker(Actor* apActor, const MagicItem* apMagicItem);
    bool CheckValid();
};

// src: PC_PDB_2019 CombatInventoryItem
class CombatInventoryItem {
public:
    enum TYPE {};
};

// src: PC_PDB_2019 CombatInventoryItemMagic
class CombatInventoryItemMagic : public CombatInventoryItem {
};

// src: PC_PDB_2019 CombatInventory
class CombatInventory {
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;

protected:
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
    CombatInventoryItemMagic* CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apForm, MagicItem* apMagicItem) const;
    bool AddSpell(SpellItem* apSpell);

public:
    CombatController* pCombatController;  // +0x0
};

// Adds a spell the actor can cast; only spells and type 5 items are taken.
// src: PC_PDB_2019 0x141042400
bool CombatInventory::AddSpell(SpellItem* apSpell)
{
    bool bAdded = false;
    const int eType = apSpell->GetSpellType();
    if (eType == 0 || eType == 5) {
        const BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlotForForm(apSpell, nullptr);
        if (CheckSlot(pSlot)) {
            CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
            CombatMagicItemSkillChecker skillChecker(spattacker, apSpell);
            if (skillChecker.CheckValid()) {
                bAdded = AddItem(CreateMagicInventoryItem(static_cast<CombatInventoryItem::TYPE>(4), apSpell, apSpell), pSlot);
            }
        }
    }
    return bAdded;
}
}   // namespace f4m_141042400

// @f4 0x1410425e0
namespace f4m_1410425e0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A target given either directly or by its handle.
struct CombatTargetRef
{
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;                      // 0x00
    BSPointerHandle<Actor> hActor;      // 0x08
};

// The actor a target reference names, held while in use.
class CombatActorPtr
{
public:
    explicit CombatActorPtr(const CombatTargetRef& arTarget)
    {
        if (arTarget.hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arTarget.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arTarget.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;           // 0x00
    Actor* pActor;                      // 0x08
};

// src: PC_PDB_2019 (TBO_InstanceData: reference counted, the count after the virtual table)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance: a form and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                  // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class MagicItem;

// src: PC_PDB_2019 (TESObjectWEAP: its enchantment at 0xd0)
class TESObjectWEAP : public TESForm
{
public:
    char cData20[0xb0];
    MagicItem* pEnchantment;   // 0xd0 (name assumed)
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, bool abCheckEquipped) const;
};

class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipType)
class BGSEquipType
{
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

// src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem
{
public:
    enum TYPE
    {
        TYPE_STAFF = 6,
    };
};

class CombatInventoryItemMagic;

// src: PC_PDB_2019 (CombatController, 400 bytes: hAttacker 0x68, spCachedAttacker 0x178)
class CombatController
{
public:
    // The attacker: the cached one when there is one, else the attacker handle.
    CombatTargetRef GetAttackerRef() const { return CombatTargetRef(spCachedAttacker, hAttacker); }

    char cData00[0x68];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    char cData6C[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;          // 0x178
};

// src: PC_PDB_2019 (CombatInventory: pCombatController 0x00)
class CombatInventory
{
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;

protected:
    bool AddStaff(TESObjectWEAP* apStaff);
    CombatInventoryItemMagic* CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apForm, MagicItem* apMagicItem) const;
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);

public:
    CombatController* pCombatController;   // 0x00
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
};

// Adds an enchanted weapon the attacker can use as a staff in a free equip slot.
// src: PC_PDB_2019 0x1410425e0
bool CombatInventory::AddStaff(TESObjectWEAP* apStaff)
{
    bool bAdded = false;
    CombatActorPtr spAttacker(pCombatController->GetAttackerRef());
    const bool bUsable = spAttacker->CanUseWeapon(BGSObjectInstanceT<TESObjectWEAP>(apStaff, 0), true) && apStaff->pEnchantment;
    if (bUsable)
    {
        BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlotForForm(apStaff, 0);
        if (CheckSlot(pSlot))
            bAdded = AddItem(CreateMagicInventoryItem(CombatInventoryItem::TYPE_STAFF, apStaff, apStaff->pEnchantment), pSlot);
    }
    return bAdded;
}
}   // namespace f4m_1410425e0

// @f4 0x1410427d0
namespace f4m_1410427d0 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};


class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};


class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;

// Partial layout: the event map at +0x00 is not modelled.
class CombatEventSource
{
public:
    uint64_t uiUnknown00;  // Map (BSTHashMap), not used here
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    BSSpinLock Lock;                  // +0x30
    unsigned int uiRegisteredEvents;  // +0x38
    unsigned int uiModifiedCount;     // +0x3C
};

class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;

class CombatController : public CombatEventSource
{
public:
    enum COMBAT_STANCE : int {};

    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;                          // UpdateTimer (AITimer), not modelled
    float fLowMovementDelta;                       // +0x90
    uint64_t uiUnknown98;                          // AimControllerArray (BSTArray), not modelled
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    CombatAimController* pActiveAimController;     // +0xB0
    CombatAimController* pCurrentAimController;    // +0xB8
    uint64_t uiUnknownC0;                          // ViewControllerArray (BSTArray), not modelled
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    CombatViewController* pActiveViewController;   // +0xD8
    uint64_t uiUnknownE0;                          // CombatAreaArray (BSTArray), not modelled
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    CombatArea* pActiveCombatArea;                 // +0xF8
    uint64_t uiUnknown100;                         // TargetSelectorArray (BSTArray), not modelled
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;  // +0x118
    CombatTargetSelector* pActiveTargetSelector;   // +0x120
    uint64_t uiUnknown128;                         // CombatObjectArray (BSTArray), not modelled
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;                         // BehaviorTreeMap (BSTHashMap), not modelled
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    uint64_t uiUnknown168;
    unsigned int uiCacheCount;                     // +0x170
    NiPointer<Actor> spCachedAttacker;             // +0x178
    NiPointer<Actor> spCachedTarget;               // +0x180
    bool bFirstUpdate;                             // +0x188
    bool bStopCombat;                              // +0x189
    bool bStoppingCombat;                          // +0x18A
    bool bPaused;                                  // +0x18B
    bool bInactive;                                // +0x18C
};



namespace ActorValue
{
    enum AVType : int {};
}

// Partial layout (pdb field names); only the type field is used here.
class ActorValueInfo
{
public:
    uint64_t uiUnknown000;  // TESForm, TESFullName and TESDescription bases, not modelled
    uint64_t uiUnknown008;
    uint64_t uiUnknown010;
    uint64_t uiUnknown018;
    uint64_t uiUnknown020;
    uint64_t uiUnknown028;
    uint64_t uiUnknown030;
    uint64_t uiUnknown038;
    uint64_t uiUnknown040;
    uint64_t uiUnknown048;  // pModifiedCallback (std::function), not modelled
    uint64_t uiUnknown050;
    uint64_t uiUnknown058;
    uint64_t uiUnknown060;
    uint64_t uiUnknown068;  // cFormEditorID (BSStringT), not modelled
    uint64_t uiUnknown070;
    const ActorValueInfo* pDependentActorValues[15];  // +0x78 (a real array in the pdb)
    uint64_t uiUnknown0F0;  // pDerivationFunction (std::function), not modelled
    uint64_t uiUnknown0F8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    const char* sEnumNames[10];  // +0x110 (a real array in the pdb)
    uint64_t uiUnknown160;  // strAbbreviation (BGSLocalizedString), not modelled
    int iOldActorValue;          // +0x168
    unsigned int uFlags;         // +0x16C
    ActorValue::AVType eAVType;  // +0x170
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                  // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // +08
};

// The game passes a derived temporary here (its address is used, not the constructor's return value);
// the template argument is a guess.
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESBoundObject : public TESForm
{
};

class MagicItem : public TESBoundObject
{
};

namespace MagicSystem
{
    enum CastingSource : int {};
}

namespace MagicUtilities
{
    const ActorValueInfo* GetAssociatedResource(const MagicItem* apMagicItem, MagicSystem::CastingSource aeSource);  // parameter names are guesses
}

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;  // +00
    float fMaxRange;  // +04
};

class CombatUtilities
{
public:
    static void CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange& arRange, TESForm* apAmmo);  // parameter names are guesses
};

class BGSEquipSlot;

class CombatInventoryItemSlot
{
public:
    const BGSEquipSlot* pEquipSlot;
    unsigned short uiUnknown08;  // meaning unknown
    unsigned short uiUnknown0A;  // meaning unknown
};

class CombatInventoryItem : public NiRefObject
{
public:
    enum TYPE : int {};

    BGSObjectInstance object;      // +10
    float fUnknown20;              // meaning unknown
    unsigned int uiFlags;          // +24
    CombatInventoryItemSlot slot;  // +28
};

class EffectItem;

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    static float CalculateScoreMult(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afRange);  // parameter names are guesses

    EffectItem* pEffect;  // +38
    float fDuration;      // +40
    float fMagnitude;     // +44
    float fCost;          // +48
    CombatRange Range;    // +4C
};

namespace BSContainer
{
    enum ForEachResult : int {};
}

class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect) = 0;

    uint64_t uiUnknown08;  // meaning unknown
};

// Layout from the constructor at 0x141053b10 and the destructor at 0x14104a6b0.
class CombatMagicItemData : public MagicItemTraversalFunctor
{
public:
    CombatMagicItemData(const MagicItem* apMagicItem, CombatController* apCombatController);  // parameter names are guesses

    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);
    bool GatherData();
    float CalculateCost() const;
    CombatInventoryItemMagic* CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm* apItem, float afScore) const;  // parameter names are guesses

    const MagicItem* pMagicItem;            // +10
    CombatController* pCombatController;    // +18
    NiPointer<Actor> spUnknown20;           // meaning unknown
    NiPointer<Actor> spUnknown28;           // meaning unknown
    uint64_t uiUnknown30;                   // meaning unknown
    float fUnknown38;                       // meaning unknown (starts at -1)
    uint64_t uiUnknown40;                   // meaning unknown
    float fScoreMult;                       // +48 (name is a guess: scales the item score)
    bool bUnknown4C;                        // meaning unknown
    bool bUnknown4D;                        // meaning unknown
};

class CombatInventory
{
protected:
    CombatInventoryItemMagic* CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apItem, MagicItem* apMagic) const;

public:
    CombatController* pCombatController;  // +00
};

// src: PC_PDB_2019 0x1410427d0
CombatInventoryItemMagic* CombatInventory::CreateMagicInventoryItem(CombatInventoryItem::TYPE aeType, TESForm* apItem, MagicItem* apMagic) const
{
    CombatInventoryItemMagic* pItem = 0;
    CombatMagicItemData itemData(apMagic, pCombatController);
    if (itemData.GatherData())
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker));
        const ActorValueInfo* pResource = MagicUtilities::GetAssociatedResource(apMagic, MagicSystem::CastingSource(0));
        float fCost = itemData.CalculateCost();
        // Resource type 6: meaning unknown.
        bool bNeedsResource = fCost > 0.0f && pResource && pResource->eAVType != 6;
        if (!bNeedsResource || spattacker.pPointer->GetPermanentActorValue(*pResource) >= fCost)
        {
            float fScoreMult = itemData.fScoreMult;
            CombatRange range;
            CombatUtilities::CalculateItemRanges(spattacker.pPointer, BGSObjectInstanceT<TESBoundObject>(apMagic, 0), range, 0);
            float fScore = CombatInventoryItemMagic::CalculateScoreMult(pCombatController, apMagic, aeType, range.fMaxRange) * fScoreMult;
            pItem = itemData.CreateMagicItem(aeType, apItem, fScore);
            pItem->fCost = fCost;
            pItem->Range = range;
        }
    }
    return pItem;
}
}   // namespace f4m_1410427d0
