// src/f4staging/f4blk_140e90000_6_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e96f70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140e96f70 {
// PLAYER_TARGET_LOC::SaveData: writes where the player is being sent (world, position, rotation, references, options) to a save.
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (TESForm, the base of every game object)
class TESForm
{
public:
    char cFormData[0x20];
};
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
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

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR: a handle-reachable reference, its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    // Appends a value straight into the buffer, growing it first when the value would not fit.
    template <class T>
    __forceinline void SaveData(T aValue)
    {
        if (!SwapsBytes())
        {
            const unsigned int uiNewPosition = uiPosition + sizeof(T);
            if (uiNewPosition > uiCapacity)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<T*>(&pData[uiPosition]) = aValue;
            uiPosition = uiNewPosition;
        }
    }

    // Always false on this platform, so the test folds away. Inferred from the game's stack layout: every function that
    // writes through this template keeps the buffer parameter's home slot out of its locals, which MSVC 2012 does when
    // the parameter's inlined uses sit behind a condition.
    static bool SwapsBytes() { return false; }

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags) throw();

    // Saves the form ID of the reference a handle points to (zero when it is gone).
    __forceinline void SaveFormID(BSPointerHandle<TESObjectREFR> ahRef, unsigned int auiFlags)
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
        SaveFormID(spRef, auiFlags);
    }

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: the form header at 0x18, the form being saved at 0x28)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class TESWorldSpace;
class TESObjectCELL;
class DoorTeleportData;

// src: PC_PDB_2019 (PLAYER_TARGET_LOC, 96 bytes: where a door, fast travel or a script sends the player)
struct PLAYER_TARGET_LOC
{
    void SaveData(BGSSaveFormBuffer* apSaveGameBuffer) const;

    const TESForm* pWorld;                                 // 0x00 (TESWorldSpace)
    TESObjectCELL* pInterior;                              // 0x08
    DoorTeleportData* pTransitionTel;                      // 0x10
    NiPoint3 Location;                                     // 0x18
    NiPoint3 Angle;                                        // 0x24
    TESObjectREFR* pWalkThroughDoor;                       // 0x30
    void (*pfnArrivalFunc)(void*);                         // 0x38
    __int64 iArrivalFuncData;                              // 0x40
    BSPointerHandle<TESObjectREFR> hFurnitureRef;          // 0x48
    BSPointerHandle<TESObjectREFR> hFastTravelMarker;      // 0x4c
    float fFastTravelDist;                                 // 0x50
    bool bResetWeather;                                    // 0x54
    bool bAllowAutoSave;                                   // 0x55
    bool bPreventLoadMenu;                                 // 0x56
    bool bSkyTransition;                                   // 0x57
    bool bIsValid;                                         // 0x58
};

// src: PC_PDB_2019 0x140e96f70
void PLAYER_TARGET_LOC::SaveData(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(bIsValid);
    if (bIsValid)
    {
        apSaveGameBuffer->SaveFormID(pWorld, 0);
        apSaveGameBuffer->SaveData(Location);
        apSaveGameBuffer->SaveData(Angle);
        apSaveGameBuffer->SaveFormID(hFurnitureRef, 0);
        apSaveGameBuffer->SaveFormID(hFastTravelMarker, 0);
        apSaveGameBuffer->SaveData(bResetWeather);
        apSaveGameBuffer->SaveData(bAllowAutoSave);
        apSaveGameBuffer->SaveData(bPreventLoadMenu);
        apSaveGameBuffer->SaveData(bSkyTransition);
    }
}
}   // namespace f4m_140e96f70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
