#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Actor.h"

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESObjectWEAP;

// src: PC_PDB_2019 (NiAVObject; only the flags and the app-culled setter are used here)
class NiAVObject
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
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45 (+0x168), NiAVObject::SetAppCulled 0x141ba3d30

    bool GetAppCulled() const { return (uiFlags & 1) != 0; }   // src: reasoned (flag bit 0, the one SetAppCulled sets)

    void* unk008[32];        // 0x008-0x107, not read here
    unsigned __int64 uiFlags;   // 0x108
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// BSTArray over the scrap allocator (BSTArray_inst.h defines the generic class without members)
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int index;
};

template <class T>
class BGSObjectInstanceT   // src: PDB 1.10.155
{
public:
    T* object;            // 0x00
    void* instanceData;   // 0x08 BSTSmartPointer<TBO_InstanceData>, not read here
};

class EquippedItem   // src: PDB 1.10.155
{
public:
    BGSObjectInstanceT<TESObjectWEAP> item;   // 0x00
    void* pEquipSlot;                         // 0x10
    BGSEquipIndex equipIndex;                 // 0x18
    void* spData;                             // 0x20
};

namespace ActorUtils
{
const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abA, bool abB);
};

// src: PC_PDB_2019 (<lambda_98c64b435ef062dc6877ba5f1b28b06c>, AIProcess_MiddleHigh.cpp: shows or hides the weapon bone in each root)
struct lambda_98c64b435ef062dc6877ba5f1b28b06c
{
    BSScrapArray<NiAVObject*>& rRoots;   // 0x00
    Actor& rActor;                       // 0x08
    const bool& rbHide;                  // 0x10
    bool& rbChanged;                     // 0x18

    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedWeapon) const;
};

// src: PC_PDB_2019 0x140e87890
BSContainer::ForEachResult lambda_98c64b435ef062dc6877ba5f1b28b06c::operator()(const EquippedItem& arEquippedWeapon) const
{
    for (NiAVObject* pRoot : rRoots)
    {
        if (pRoot)
        {
            const TESRace* pRace = rActor.pRace;   // Q14: the race read into a local (an inline Actor::GetRace() gives the same bytes; reading rActor.pRace in the call puts it in rcx, 2 rows)
            NiAVObject* pBone = BSUtilities::GetObjectByName(pRoot, ActorUtils::GetWeaponBoneName(*pRace, arEquippedWeapon.equipIndex), true, true);
            if (pBone && pBone->GetAppCulled() != rbHide)
            {
                pBone->SetAppCulled(rbHide);
                rbChanged = true;
            }
        }
    }
    return BSContainer::kContinue;
}
