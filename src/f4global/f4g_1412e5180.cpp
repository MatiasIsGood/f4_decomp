#include "f4_common.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <intrin.h>

template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1> class BSTSmartPointer;

namespace BSScript
{
// How the script VM turns game objects into handles and back. Only the slot used here is named, after the override
// in the shared symbol map (?GetObjectForHandle@HandlePolicy@GameScript@@UEBAPEAXI_K@Z, slot 0x60).
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const;   // 0x60
};

// The script VM (reference counted); only the slot used here is named (by use, as in the other script files).
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;   // 0x198

    volatile long iRefCount;   // 0x08
};
}

// The VM's smart pointer (only what this function uses).
template<> class BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        if (arOther.pPtr)
        {
            pPtr = arOther.pPtr;
            _InterlockedIncrement(&pPtr->iRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }
    BSScript::IVirtualMachine* operator->() const { return pPtr; }

    BSScript::IVirtualMachine* pPtr;
};

// The game's script VM owner (singleton); only the VM member is modelled.
class GameVM
{
public:
    char unk00[0xB0];
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> impVM;   // 0xB0
};

extern GameVM* DAT_1458d3308;   // the GameVM singleton

// A layer of input disabling made by a script (only its ID is modelled).
class BSInputEnableLayer
{
public:
    unsigned int uiLayerID;   // 0x0
};

template<> class BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSInputEnableLayer* pPtr;
};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputLayerPointer;

// The layers scripts hold, in this file's anonymous namespace in the game.
extern BSTArray<InputLayerPointer, BSTArrayHeapAllocator> DAT_145adcab0;

class BGSDynamicPersistenceManager
{
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apForm, bool abFlag);   // the bool's meaning is not known
};

extern BGSDynamicPersistenceManager* DAT_1458d0888;   // the persistence manager singleton

// TESForm::GetFormByNumericID (a static member of the shared TESForm, which does not declare it yet).
TESForm* FUN_140152c90(unsigned int auiFormID);

// BSTArray<BSTSmartPointer<BSInputEnableLayer>>::Remove (the shared array template does not declare it yet).
void FUN_1412e8060(BSTArray<InputLayerPointer, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex, unsigned int auiCount);

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, K), K aKey)
{
    bool (*pFunc)(const T&, K) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.data)[i], aKey))
            uiIndex = i;
    }
    return uiIndex;
}

// GameScript::`anonymous namespace'::FindInputLayerByID: whether the layer has the given ID. Carried under its
// address because ReleaseObject's code depends on its body being known (the array stays in registers across calls).
bool FUN_1412e4f40(const InputLayerPointer& arspLayer, unsigned int auiID)
{
    return arspLayer.pPtr && arspLayer.pPtr->uiLayerID == auiID;
}

// Bit 21 of a reference's form flags (the flag's name is not known; the accessor is reasoned from the code).
inline bool QFormFlag21(const TESForm* apForm)
{
    return (apForm->iFormFlags >> 21) & 1;
}

namespace GameScript
{
// In the game this sits in the file's anonymous namespace (an unreferenced function there would not be compiled).
// src: PC_PDB_2019 0x1412e5180
bool ReleaseObject(unsigned __int64 auiHandle)
{
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM(DAT_1458d3308->impVM);
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(spVM->GetObjectHandlePolicy().GetObjectForHandle(0x40, auiHandle));   // 0x40: the reference form type
    bool bReleased = pRef != 0;
    if (bReleased)
    {
        if (!QFormFlag21(pRef))
            DAT_1458d0888->DemoteReference(pRef, FUN_140152c90(0x28A), false);
        else
            bReleased = false;
    }
    else
    {
        BSInputEnableLayer* pLayer = static_cast<BSInputEnableLayer*>(spVM->GetObjectHandlePolicy().GetObjectForHandle(0xA4, auiHandle));   // 0xA4: the input layer handle type
        bReleased = true;
        if (pLayer)
        {
            const unsigned int uiIndex = FindIndexInArray(DAT_145adcab0, &FUN_1412e4f40, pLayer->uiLayerID);
            if (uiIndex < DAT_145adcab0.size)
                FUN_1412e8060(DAT_145adcab0, uiIndex, 1);
        }
    }
    return bReleased;
}
}
