// src/f4staging/f4blk_140e80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140e8d8b0
namespace f4m_140e8d8b0 {
namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_NONE = 0
};
unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apData, ForceCaseMode aeMode, unsigned int auiLength);   // the map spells the pointer __restrict
}

class TESForm;

// src: PC_PDB_2019 (TBO_InstanceData: intrusively counted, count at +8, virtual destructor in slot 0)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data; the constructor is bound in the map)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSEquipIndex: one index, -1 when unset)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}

    unsigned int uiIndex;
};

class BGSEquipSlot;

// src: modding community, intrusive reference ownership
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (EquippedItemData: NiRefObject-counted, its type CRC in slot 4 (+0x20); slots 2-3 not used here)
class EquippedItemData : public NiRefObject
{
public:
    virtual void unknown_2();
    virtual void unknown_3();
    virtual unsigned int GetTypeCRC() const;
};

extern unsigned int DAT_145ac7a00;   // the EquippedWeaponData type CRC (function-local static, no map name)
extern unsigned int DAT_145ac7a04;   // its guard

// src: PC_PDB_2019 (EquippedWeaponData)
class EquippedWeaponData : public EquippedItemData
{
public:
    // src: the body of the kept copy 0x140e6f8b0 (?GetTypeCRC@EquippedWeaponData_140e6f8b0@@QEBAIXZ: the class's type
    // CRC of "EquippedWeaponData", computed once); reasoned name for the static form; its function-local static and guard
    // are written with the game's addresses
    static unsigned int GetStaticTypeCRC()
    {
        if (!(DAT_145ac7a04 & 1)) {
            DAT_145ac7a04 |= 1;
            unsigned int uiCRC;
            BSCRC32::GenerateCRC(uiCRC, "EquippedWeaponData", BSCRC32::FORCE_NONE, 0);
            DAT_145ac7a00 = uiCRC;
        }
        return DAT_145ac7a00;
    }
};

// src: PC_PDB_2019 (EquippedItem: the instance, its slot, the equip index, the item data)
class EquippedItem
{
public:
    EquippedItem() : kItem(0, 0), pEquipSlot(0) {}

    BGSObjectInstance kItem;            // 0x00
    const BGSEquipSlot* pEquipSlot;     // 0x10
    BGSEquipIndex kEquipIndex;          // 0x18
    NiPointer<EquippedItemData> spData; // 0x20
};

// src: PC_PDB_2019 (AIProcess; only the equipped-item query is used here)
class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;
    bool GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& aspData) const;
};

// src: PC_PDB_2019 0x140e8d8b0
bool AIProcess::GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& aspData) const
{
    EquippedItem item;
    // Q14: the result written as one conditional assignment (an if/else pair is 58 rows, a pData local 43)
    aspData = (GetEquippedItem(aEquipIndex, item) && item.spData && item.spData->GetTypeCRC() == EquippedWeaponData::GetStaticTypeCRC())
        ? static_cast<EquippedWeaponData*>(static_cast<EquippedItemData*>(item.spData)) : 0;
    return aspData != 0;
}
}   // namespace f4m_140e8d8b0
