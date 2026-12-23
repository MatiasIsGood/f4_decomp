// src/f4staging/f4blk_140dc0000_7_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"

// @f4 0x140dc74e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140dc74e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;
class BipedAnim;
class ExtraDataList;
class BGSEquipSlot;
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = arOther.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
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

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; copied through a temporary, as in the game)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Manager> class BSPointerHandleManagerInterface;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}

    // src: reasoned name (the object the handle stands for, or null)
    NiPointer<T> get() const
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
        return spObject;
    }
};

struct HandleEntry
{
    unsigned int iBits;             // 00
    BSHandleRefObject* pObject;     // 08
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // 0x14000ac90 for TESObjectREFR: kept out of line
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject)
    {
        unsigned int iBits = arHandle.iBits;
        if (iBits) {
            unsigned int iIndex = iBits & 0x1fffff;
            HandleEntry& rEntry = DAT_1438cd030[iIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != (iBits & 0x3e00000) ||
                (arspObject->m_uiRefCount >> 11) != iIndex)
                arspObject = 0;
        } else {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;                 // 08
    unsigned int iFormFlags;            // 10
    unsigned int iFormID;               // 14
    unsigned short sInGameFormFlags;    // 18
    unsigned char cFormType;            // 1a
};

// src: reasoned layout (the weapon type byte at 2cf: 10 grenade, 11 mine)
class TESObjectWEAP : public TESForm
{
public:
    unsigned char pad020[0x2cf - 0x20];
    unsigned char eWeaponType;          // 2cf
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int iIndex;
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    TESForm* pObject;                   // 00
    void* spInstanceData;               // 08
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    BGSObjectInstance item;             // 00
    const BGSEquipSlot* pEquipSlot;     // 10
    BGSEquipIndex equipIndex;           // 18
    void* spData;                       // 20
};

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiMatrix3)
class NiMatrix3
{
public:
    bool ToEulerAnglesXYZ(float& arfXAngle, float& arfYAngle, float& arfZAngle) const;   // 0x141b906a0

    float m_pEntry[3][4];
};

// src: Gamebryo NiTArray layout (vtable, m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                         // 08
    unsigned short m_usMaxSize;         // 10
    unsigned short m_usSize;            // 12
    unsigned short m_usESize;           // 14
    unsigned short m_usGrowBy;          // 16
};

// src: reasoned layout (world rotation at 70, world translation at a0, the children at 120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

    unsigned char pad010[0x70 - 0x10];
    NiMatrix3 kWorldRotate;             // 70
    NiPoint3 kWorldTranslate;           // a0
    unsigned char pad0ac[0x120 - 0xac];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;     // 120
};

class Actor;

class AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor& arActor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped,
                          BGSEquipIndex aEquipIndex);                                                 // 0x140e70ef0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SetDroppedItemData(TESObjectREFR* apDropper, TESObjectREFR* apDropped);              // 0x140482d70
    void DropAddOn3DReplacement(NiAVObject* apAddOn3D);                                             // 0x140401970

    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
    virtual void UnresolvedSlot40();
    virtual void UnresolvedSlot41();
    virtual void UnresolvedSlot42();
    virtual void UnresolvedSlot43();
    virtual void UnresolvedSlot44();
    virtual void UnresolvedSlot45();
    virtual void UnresolvedSlot46();
    virtual void UnresolvedSlot47();
    virtual void UnresolvedSlot48();
    virtual void UnresolvedSlot49();
    virtual void UnresolvedSlot50();
    virtual void UnresolvedSlot51();
    virtual void UnresolvedSlot52();
    virtual void UnresolvedSlot53();
    virtual void UnresolvedSlot54();
    virtual void UnresolvedSlot55();
    virtual void UnresolvedSlot56();
    virtual void UnresolvedSlot57();
    virtual void UnresolvedSlot58();
    virtual void UnresolvedSlot59();
    virtual void UnresolvedSlot60();
    virtual void UnresolvedSlot61();
    virtual void UnresolvedSlot62();
    virtual void UnresolvedSlot63();
    virtual void UnresolvedSlot64();
    virtual void UnresolvedSlot65();
    virtual void UnresolvedSlot66();
    virtual void UnresolvedSlot67();
    virtual void UnresolvedSlot68();
    virtual void UnresolvedSlot69();
    virtual void UnresolvedSlot70();
    virtual void UnresolvedSlot71();
    virtual void UnresolvedSlot72();
    virtual void UnresolvedSlot73();
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual void UnresolvedSlot140();
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;   // slot 161 (+0x508), reasoned name
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual void UnresolvedSlot192();
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();
    virtual void UnresolvedSlot198();
    virtual void UnresolvedSlot199();
    virtual void UnresolvedSlot200();
    virtual void UnresolvedSlot201();
    virtual void UnresolvedSlot202();
    virtual void UnresolvedSlot203();
    virtual void UnresolvedSlot204();
    virtual void UnresolvedSlot205();
    virtual void UnresolvedSlot206();
    virtual void UnresolvedSlot207();
    virtual void UnresolvedSlot208();
    virtual void UnresolvedSlot209();
    virtual void UnresolvedSlot210();
    virtual void UnresolvedSlot211();
    virtual void UnresolvedSlot212();
    virtual void UnresolvedSlot213();
    virtual void UnresolvedSlot214();
    virtual void UnresolvedSlot215();
    virtual void UnresolvedSlot216();
    virtual void UnresolvedSlot217();
    virtual void UnresolvedSlot218();
    virtual void UnresolvedSlot219();
    virtual void UnresolvedSlot220();
    virtual void UnresolvedSlot221();
    virtual void UnresolvedSlot222();
    virtual void UnresolvedSlot223();
    virtual void UnresolvedSlot224();
    virtual void UnresolvedSlot225();
    virtual void UnresolvedSlot226();
    virtual void UnresolvedSlot227();
    virtual void UnresolvedSlot228();
    virtual void UnresolvedSlot229();
    virtual void UnresolvedSlot230();
    virtual void UnresolvedSlot231();
    virtual void UnresolvedSlot232();
    virtual void UnresolvedSlot233();
    virtual void UnresolvedSlot234();
    virtual BSPointerHandle<TESObjectREFR> DropObject(const BGSObjectInstance& arObject, ExtraDataList* apExtra, int aiCount,
                                                      const NiPoint3* apLocation, const NiPoint3* apRotation);   // slot 235 (+0x758), reasoned name

    unsigned char pad030[0xd0 - 0x30];
    NiPoint3 kLocation;                 // d0
    unsigned char pad0dc[0xe0 - 0xdc];
};

// src: RTTI (Actor; its process at 300)
class Actor : public TESObjectREFR
{
public:
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;                                         // 0x140e00b50

    unsigned char pad0e0[0x300 - 0xe0];
    AIProcess* pCurrentProcess;         // 300
};

extern const NiPoint3 DAT_145c08da0;    // NiPoint3::ZERO

// src: the closure of the lambda in Actor.cpp that drops each equipped weapon (captures the actor and a dropped flag)
struct lambda_31ff2ca609117dfbcd029adba8696161
{
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

    Actor* pThis;
    bool& rbDropped;
};

// src: PC_PDB_2019 0x140dc74e0
BSContainer::ForEachResult lambda_31ff2ca609117dfbcd029adba8696161::operator()(const EquippedItem& arEquippedItem) const
{
    if (arEquippedItem.item.pObject->cFormType == 0x2b) {
        const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(arEquippedItem.item.pObject);
        if ((pWeapon->eWeaponType != 10 && pWeapon->eWeaponType != 11) || pThis->IsStartingAttack(arEquippedItem.equipIndex)) {
            // Q14: the index is read into a local before the biped call (the game loads it there; written in the
            // argument list it is read after the call)
            const BGSEquipIndex equipIndex = arEquippedItem.equipIndex;
            NiNode* pBone = pThis->pCurrentProcess->GetWeaponBone(*pThis, pThis->GetBiped(false), equipIndex);
            NiPoint3 point(pBone ? pBone->kWorldTranslate : pThis->kLocation);
            NiPoint3 rotate(DAT_145c08da0);
            NiPointer<NiAVObject> spAddOn3D;
            if (pBone) {
                pBone->kWorldRotate.ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
                if (pBone->GetArrayCount() > 0)
                    spAddOn3D = pBone->GetAt(0);
            }
            NiPointer<TESObjectREFR> spdropref = pThis->DropObject(arEquippedItem.item, 0, 1, &point, &rotate).get();
            if (spdropref) {
                TESObjectREFR::SetDroppedItemData(pThis, spdropref);
                spdropref->DropAddOn3DReplacement(spAddOn3D);
                rbDropped = true;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140dc74e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
