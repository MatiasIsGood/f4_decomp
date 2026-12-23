// src/f4staging/f4blk_140eb0000_d_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "AIProcess.h"
#include "OBJ_REFR.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <intrin.h>

// @f4 0x140ebdd20
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140ebdd20 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ebdd20 (function name and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TObject, TUntyped, Manager, TFlagWord, TOwner) are ours; bytes no
// member names are gaps named by their offset)

class HandleManager;
class TESBoundObject;
struct LOADED_REF_DATA;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() throw() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject) throw()
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructors and their parameters)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// AIProcess::GetCurrentFurniture (src: PDB 1.10.155): the shared map bears only a placeholder-kind name at this address.
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apOutHandle) throw();

// UI's singleton instance pointer (src: PDB 1.10.155: the function-local static pinstanceS of
// BSTSingletonSDMBase<UI>::QInstancePtr), read through its placeholder
class UI
{
public:
    unsigned char unknown000[0x1e0];
    unsigned int uiMenuMode;
    unsigned char unknown1e4[0x250 - 0x1e4];
};
extern UI* DAT_1458d0898;

// BSInputEnableManager's singleton instance pointer (src: PDB 1.10.155), read through its placeholder
class BSInputEnableManager;
bool FUN_141b20ce0(const BSInputEnableManager* apThis, unsigned int auiUserEventFlags) throw();
extern BSInputEnableManager* DAT_1458d0780;

// src: PDB 1.10.155 (class, QCameraEquals; its private access and this call imply the friend line below)
class PlayerCamera;
bool FUN_14124e7f0(const PlayerCamera* apThis, unsigned int auiState) throw();
extern PlayerCamera* DAT_1458ceb28;

// TESObjectREFR::ActivateRef (src: PC_PDB_2019 0x14040c750): shared TESObjectREFR.h declares no methods, call by FUN name
bool FUN_14040c750(TESObjectREFR* apThis, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aiCount, bool abDefaultProcessingOnly, bool abFromScript, bool abLooping) throw();

// src: PDB 1.10.155 (base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    bool AIControlledActivate() throw();
    unsigned char unknown490[0xe10 - 0x490];
};

struct BGSAwakeSoundData;

// ExtraDataList::GetCreatureAwakeSound / SetCreatureAwakeSound (src: PC_PDB_2019 0x14008b4f0 / 0x1400875f0)
bool FUN_14008b4f0(const ExtraDataList* apThis, BGSAwakeSoundData& arData) throw();
void FUN_1400875f0(ExtraDataList* apThis, const BGSAwakeSoundData* apData) throw();

// src: PDB 1.10.155 (members, the default constructor)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
    bool Play() throw();
    bool IsPlaying() const throw();
    // BSSoundHandle::IsValid (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_141ac81f0() const throw();
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

extern const float DAT_142c48d60;

// src: PDB 1.10.155 (the nested enumeration State with its enumerators, the members and the default constructor)
struct BGSAwakeSoundData
{
    enum State
    {
        ASD_PLAYING = 0,
        ASD_PAUSED = 1,
        ASD_STOPPED = 2,
        ASD_COUNT = 3
    };
    BGSAwakeSoundData() : uiSoundFormID(0), fVolume(DAT_142c48d60), eState(ASD_PLAYING) {}
    BSSoundHandle hSound;
    unsigned int uiSoundFormID;
    float fVolume;
    State eState;
};

// src: PDB 1.10.155 (the sound descriptor interface, its nested resolution data)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
    virtual ~BSISoundDescriptor();
};

// src: PDB 1.10.155 (bases)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

class BSAudioManager;
BSAudioManager* FUN_141ac9a70() throw();
bool FUN_141aca5d0(BSAudioManager* apThis, BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData) throw();

namespace TESAudio
{
    // src: PC_PDB_2019 0x140c8e910
    BGSSoundDescriptorForm* GetNoActivationSound() throw();
}

// src: PC_PDB_2019 0x140ebdd20
bool PlayerCharacter::AIControlledActivate() throw()
{
    bool bCannotActivate = false;
    bool bActivateFailed = false;
    if (!(DAT_1458d0898->uiMenuMode > 0 || static_cast<bool>((reinterpret_cast<unsigned int&>(m_uFlags) >> 31) & 1)))
    {
    if (!FUN_141b20ce0(DAT_1458d0780, 4))
        bCannotActivate = true;
    if (FUN_14124e7f0(DAT_1458ceb28, 5))
        bCannotActivate = true;
    if (!bCannotActivate)
    {
        unsigned int uiFurnitureHandle;
        unsigned int* pFurnitureHandle = AIProcess_GetCurrentFurnitureHandle(pCurrentProcess, &uiFurnitureHandle);
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcurrentfur(*reinterpret_cast<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*>(pFurnitureHandle));
            if (spcurrentfur)
                bActivateFailed = !FUN_14040c750(spcurrentfur.getPtr(), this, 0, 1, false, false, false);
            else
                bActivateFailed = true;
        }
    }
    if (bCannotActivate || bActivateFailed)
    {
    BGSAwakeSoundData localData;
    FUN_14008b4f0(spExtraList.pPtr, localData);
    BGSSoundDescriptorForm* pNoActivationSound = TESAudio::GetNoActivationSound();
    if (pNoActivationSound && !localData.hSound.FUN_141ac81f0())
        FUN_141aca5d0(FUN_141ac9a70(), localData.hSound, *pNoActivationSound, 0.0f, 0x10, 0);
    if (!localData.hSound.IsPlaying())
        localData.hSound.Play();
    FUN_1400875f0(spExtraList.pPtr, &localData);
    }
    }
    return !bActivateFailed && !bCannotActivate;
}
}   // namespace f4m_140ebdd20
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
