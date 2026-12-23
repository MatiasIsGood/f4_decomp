// src/f4staging/f4blk_140400000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>

// @f4 0x140401550
namespace f4m_140401550 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (BSAutoReadAndWriteLockPolicy: the read side)
template <class T>
struct BSAutoReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSet over a scatter table: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
template <class Key>
class BSTSet
{
public:
    struct Entry
    {
        Key kKey;
        Entry* pNext;
    };

    // Whether the key is in the set.
    __forceinline bool Contains(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == aKey)
                        return true;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return false;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
};

// src: PC_PDB_2019 (ExtraDataList: the list at 0x08, its lock at 0x20)
class ExtraDataList
{
public:
    char cData00[0x08];
    BaseExtraList kExtraData;       // 0x08
    char cData09[0x20 - 0x09];
    BSReadWriteLock kExtraRWLock;   // 0x20
};

// The cell extra (type 0x15) listing the form IDs of the references drawn with static visibility (names assumed).
class ExtraStaticVisibilityRefs
{
public:
    enum
    {
        EXTRA_TYPE = 0x15
    };

    char cData00[0x18];
    BSTSet<unsigned int> RefIDs;   // 0x18
};

// src: PC_PDB_2019 (TESObjectCELL: its extra data at 0x48)
class TESObjectCELL
{
public:
    char cData00[0x48];
    ExtraDataList* pExtraList;   // 0x48
};

// src: PC_PDB_2019 (TESForm: its form ID at 0x14)
class TESForm
{
public:
    bool IsCreated() const;

    char cData00[0x14];
    unsigned int uiFormID;   // 0x14
};

// src: PC_PDB_2019 (TESObjectREFR: its cell at 0xb8)
class TESObjectREFR : public TESForm
{
public:
    bool UsesStaticVisibility(bool* apbOutHasAnims) const;

    char cData18[0xb8 - 0x18];
    TESObjectCELL* pParentCell;   // 0xb8
};

// Whether the reference is one its cell draws with static visibility; references created at run time never are.
// (This build does not report animations through apbOutHasAnims.)
// src: PC_PDB_2019 0x140401550
bool TESObjectREFR::UsesStaticVisibility(bool* apbOutHasAnims) const
{
    bool bResult = false;
    if (!IsCreated())
    {
        const TESObjectCELL* pCell = pParentCell;
        if (pCell)
        {
            ExtraDataList* pExtraList = pCell->pExtraList;
            const ExtraStaticVisibilityRefs* pExtra;
            {
                BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kLock(pExtraList->kExtraRWLock);
                pExtra = reinterpret_cast<const ExtraStaticVisibilityRefs*>(pExtraList->kExtraData.GetExtraData(ExtraStaticVisibilityRefs::EXTRA_TYPE));
            }
            if (pExtra)
                bResult = pExtra->RefIDs.Contains(uiFormID);
        }
    }
    return bResult;
}
}   // namespace f4m_140401550

// @f4 0x140401640
namespace f4m_140401640 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject;
class TESObjectCELL;
struct BSExtraData;

// src: PC_PDB_2019 (NiLight, BSLight: reference counted)
class NiLight : public NiRefObject
{
};

class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (REFR_LIGHT: the light of a reference and its renderer light)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;       // 0x00
    NiPointer<BSLight> spBSLight;     // 0x08
    float fFade;                      // 0x10
};

// src: PC_PDB_2019 (BSTTuple<void (*)(void*, bool), void*>)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}

    T1 first;
    T2 second;
};

typedef void (*VisibilityCallback)(void* apData, bool abVisible);

bool TryCopyExtraDataValue(void* apExtraList, void* apValue);   // ExtraDataList::GetLight (the map files it under this name)

namespace
{
    void UpdateLightVisibility(void* apLight, bool abVisible);
}

namespace BSPrecomputedVisibility
{
    namespace DoorStateData
    {
        void SetDoorIDOpen(unsigned int auiFormID, bool abOpen);
    }

    // src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
    class MultiCellVisibilityData
    {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
}

namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObject, const BSTTuple<VisibilityCallback, void*>& arCallback);
    void UpdateIDto3DMap(unsigned int auiFormID, NiAVObject* apObject);
}

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType);
};

// src: PC_PDB_2019 (TESForm: the form flags at 0x10, the id at 0x14, the in-game flags at 0x18, the type at 0x1a)
class TESForm
{
public:
    virtual void unresolved_vfunc_form_000();
    virtual void unresolved_vfunc_form_001();
    virtual void unresolved_vfunc_form_002();
    virtual void unresolved_vfunc_form_003();
    virtual void unresolved_vfunc_form_004();
    virtual void unresolved_vfunc_form_005();
    virtual void unresolved_vfunc_form_006();
    virtual void unresolved_vfunc_form_007();
    virtual void unresolved_vfunc_form_008();
    virtual void unresolved_vfunc_form_009();
    virtual void unresolved_vfunc_form_010();
    virtual void unresolved_vfunc_form_011();
    virtual void unresolved_vfunc_form_012();
    virtual void unresolved_vfunc_form_013();
    virtual void unresolved_vfunc_form_014();
    virtual void unresolved_vfunc_form_015();
    virtual void unresolved_vfunc_form_016();
    virtual void unresolved_vfunc_form_017();
    virtual void unresolved_vfunc_form_018();
    virtual void unresolved_vfunc_form_019();
    virtual void unresolved_vfunc_form_020();
    virtual void unresolved_vfunc_form_021();
    virtual void unresolved_vfunc_form_022();
    virtual void unresolved_vfunc_form_023();
    virtual void unresolved_vfunc_form_024();
    virtual void unresolved_vfunc_form_025();
    virtual void unresolved_vfunc_form_026();
    virtual void unresolved_vfunc_form_027();
    virtual void unresolved_vfunc_form_028();
    virtual void unresolved_vfunc_form_029();
    virtual void unresolved_vfunc_form_030();
    virtual void unresolved_vfunc_form_031();
    virtual void unresolved_vfunc_form_032();
    virtual void unresolved_vfunc_form_033();
    virtual void unresolved_vfunc_form_034();
    virtual void unresolved_vfunc_form_035();
    virtual void unresolved_vfunc_form_036();
    virtual void unresolved_vfunc_form_037();
    virtual void unresolved_vfunc_form_038();
    virtual void unresolved_vfunc_form_039();
    virtual void unresolved_vfunc_form_040();
    virtual void unresolved_vfunc_form_041();
    virtual void unresolved_vfunc_form_042();
    virtual void unresolved_vfunc_form_043();
    virtual void unresolved_vfunc_form_044();
    virtual void unresolved_vfunc_form_045();
    virtual void unresolved_vfunc_form_046();
    virtual void unresolved_vfunc_form_047();
    virtual void unresolved_vfunc_form_048();
    virtual void unresolved_vfunc_form_049();
    virtual void unresolved_vfunc_form_050();
    virtual void unresolved_vfunc_form_051();
    virtual void unresolved_vfunc_form_052();
    virtual void unresolved_vfunc_form_053();
    virtual void unresolved_vfunc_form_054();
    virtual void unresolved_vfunc_form_055();
    virtual void unresolved_vfunc_form_056();
    virtual void unresolved_vfunc_form_057();
    virtual void unresolved_vfunc_form_058();
    virtual void unresolved_vfunc_form_059();
    virtual void unresolved_vfunc_form_060();
    virtual void unresolved_vfunc_form_061();
    virtual void unresolved_vfunc_form_062();
    virtual void unresolved_vfunc_form_063();
    virtual void unresolved_vfunc_form_064();
    virtual void unresolved_vfunc_form_065();
    virtual void unresolved_vfunc_form_066();
    virtual void unresolved_vfunc_form_067();
    virtual void unresolved_vfunc_form_068();
    virtual void unresolved_vfunc_form_069();
    virtual void unresolved_vfunc_form_070();
    virtual void unresolved_vfunc_form_071();
    virtual void unresolved_vfunc_form_072();
    virtual void unresolved_vfunc_form_073();
    virtual void unresolved_vfunc_form_074();
    virtual void unresolved_vfunc_form_075();
    virtual void unresolved_vfunc_form_076();
    virtual void unresolved_vfunc_form_077();
    virtual void unresolved_vfunc_form_078();
    virtual void unresolved_vfunc_form_079();
    virtual bool IsLightOn() const;   // slot 80 (+0x280): name assumed

    char cData08[0x10 - 0x08];
    unsigned int uiFormFlags;       // 0x10
    unsigned int uiFormID;          // 0x14
    unsigned short usInGameFlags;   // 0x18
    unsigned char ucFormType;       // 0x1a
};

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20

    bool IsHidden() const
    {
        const bool bResult = (usFlags >> 13) & 1;
        return bResult;
    }
};

enum
{
    FORM_TYPE_LIGH = 0x22,
    EXTRA_DOOR_STATE = 0x6d   // name assumed
};

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slots 139/140; the parent cell at 0xb8, the base object at 0xe0, the
// loaded data at 0xf0, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D() const;                     // slot 140 (+0x460): overloads are laid out in reverse
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    bool UsesStaticVisibility(bool* apbDoor = 0) const;
    bool IsInitiallyDisabled() const
    {
        const bool bResult = (usInGameFlags >> 2) & 1;
        return bResult;
    }
    bool Is3DHidden() const
    {
        if (pLoadedData)
            return (pLoadedData->usFlags >> 13) & 1;
        return false;
    }
    bool IsFormFlag14Set() const
    {
        const bool bResult = (uiFormFlags >> 14) & 1;
        return bResult;
    }
    bool IsMarker() const;
    void RegisterWithPrecomputedVisibility() const;

    char cData08[0x10 - 0x08];
    unsigned int uiFormFlags;       // 0x10
    unsigned int uiFormID;          // 0x14
    unsigned short usInGameFlags;   // 0x18
    char cData1A[0xb8 - 0x1a];
    TESObjectCELL* pParentCell;     // 0xb8
    char cDataC0[0xe0 - 0xc0];
    TESForm* pObjectReference;      // 0xe0
    char cDataE8[0xf0 - 0xe8];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    char cDataF8[0x100 - 0xf8];
    ExtraDataList* pExtraList;      // 0x100
};

extern TES* DAT_145aa4288;                                                  // the TES singleton
extern TESObjectREFR* DAT_145aa4388;                                        // the player
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;     // the multi-cell visibility data
extern bool DAT_1436d9990;

// Registers the reference's 3D with the precomputed visibility system, once its cell is loaded.
// src: PC_PDB_2019 0x140401640
void TESObjectREFR::RegisterWithPrecomputedVisibility() const
{
    if (!Get3D() || !pParentCell || !DAT_145aa4288->IsCellLoaded(pParentCell, true))
        return;
    if (UsesStaticVisibility())
    {
        if (pExtraList->GetByType(EXTRA_DOOR_STATE))
            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, false);
        return;
    }
    if (IsInitiallyDisabled() && Is3DHidden() && !DAT_1436d9990)
        return;
    NiAVObject* p3D = Get3D();
    if (pObjectReference->ucFormType == FORM_TYPE_LIGH)
    {
        if (pObjectReference->IsLightOn())
        {
            REFR_LIGHT light;
            TryCopyExtraDataValue(pExtraList, &light);
            if (light.spLight)
            {
                DAT_1458d0aa8->RegisterDynamicObject(reinterpret_cast<NiAVObject*>(static_cast<NiLight*>(light.spLight)));
                if (light.spBSLight && !IsFormFlag14Set())
                {
                    const BSTTuple<VisibilityCallback, void*> callback(UpdateLightVisibility, light.spBSLight);
                    BSPreCulledObjects::AddVisibilityCallBackForObj(reinterpret_cast<NiAVObject*>(static_cast<NiLight*>(light.spLight)), callback);
                }
            }
        }
        else
            DAT_1458d0aa8->RegisterDynamicObject(p3D);
    }
    else if (p3D != DAT_145aa4388->Get3D(true) && !IsMarker())
        DAT_1458d0aa8->RegisterDynamicObject(p3D);
    BSPreCulledObjects::UpdateIDto3DMap(uiFormID, 0);
}
}   // namespace f4m_140401640

// @f4 0x140401810
namespace f4m_140401810 {
// src: PC_PDB_2019 0x140401810
// TESObjectREFR::UnregisterFromPrecomputedVisibility (Shared/TESForms/World/TESObjectREFR.cpp): takes the reference
// out of the precomputed-visibility data. A marker light unregisters its light node; a reference with static
// visibility that has door-state extra data first marks its door as open; everything else unregisters its 3D.

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            uint32_t newRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (newRefCount == 0)
                pObject->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class NiLight : public NiAVObject
{
};

class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (REFR_LIGHT)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;       // 00
    NiPointer<BSLight> spBSLight;     // 08
    float fWantDimmer;                // 10
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList, reduced)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;               // 00
    BSExtraData** ppTail;             // 08
    unsigned char* pFlags;            // 10
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;      // 00
    unsigned int uiLockCount;         // 04
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    enum
    {
        EXTRA_DOOR_STATE = 0x6D       // the extra data that ties a door to its precomputed-visibility door state
    };

    bool GetLight(REFR_LIGHT& aLight) const;

    __forceinline BSExtraData* GetByType(unsigned char aeType) const
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    volatile long uiRefCount;                 // 00
    BaseExtraList ExtraData;                  // 08
    mutable BSReadWriteLock ExtraRWLock;      // 20
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
    class MultiCellVisibilityData
    {
    public:
        void UnregisterDynamicObject(NiAVObject* apObject);
    };

    namespace DoorStateData
    {
        void SetDoorIDOpen(unsigned int auiDoorID, bool abOpen);
    }
}

extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;   // MultiCellVisibilityData::pinstance

// src: PC_PDB_2019 (TESForm, reduced: virtual slots listed up to TESObject::IsMarker)
class TESForm
{
public:
    enum
    {
        kLIGH = 0x22
    };

    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();

    void* pSourceFiles;               // 08
    unsigned int uiFormFlags;         // 10
    unsigned int uiFormID;            // 14
    unsigned short usInGameFormFlags; // 18
    unsigned char cFormType;          // 1a
};

// src: PC_PDB_2019 (TESObject)
class TESObject : public TESForm
{
public:
    virtual bool IsMarker();
};

class TESBoundObject : public TESObject
{
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;

    bool UsesStaticVisibility(bool* apbIsDoor = 0) const;
    void UnregisterFromPrecomputedVisibility() const;

    char cBaseData20[0xc0];                        // 20 the other bases and fields up to OBJ_REFR's base object
    TESBoundObject* pObjectReference;              // e0 data.objectReference
    char cData28[0x18];
    BSTSmartPointer<ExtraDataList> spExtraList;    // 100
};

void TESObjectREFR::UnregisterFromPrecomputedVisibility() const
{
    TESBoundObject* pBase = pObjectReference;
    if (pBase->cFormType == kLIGH)
    {
        if (pBase->IsMarker())
        {
            REFR_LIGHT light;
            spExtraList->GetLight(light);
            if (light.spLight)
                DAT_1458d0aa8->UnregisterDynamicObject(light.spLight);
            return;
        }
    }
    else if (UsesStaticVisibility())
    {
        if (spExtraList->GetByType(ExtraDataList::EXTRA_DOOR_STATE))
            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, true);
    }
    BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = DAT_1458d0aa8;
    pVisibility->UnregisterDynamicObject(Get3D());
}
}   // namespace f4m_140401810

// @f4 0x140401970
namespace f4m_140401970 {
class __declspec(align(16)) NiPoint4 {
public:
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float m_pt[4];
  };
  void Set(float a, float b, float c, float d) {
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.v.x, other.v.y, other.v.z, other.v.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class BSFadeNode;
class NiAVObject;
class TESObjectREFR;
class NiNode;
class NiCollisionObject;
struct NiBound {
  NiPoint3 center;
  float radius;
};
template <class T> struct NiTFlags {
  T bits;
  bool IsSet(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
};
struct SceneMethods {
  void *objectMethods[6];
  BSFadeNode *(*IsFadeNode)(NiAVObject *);
};
class NiAVObject {
public:
  SceneMethods *methods;
  char objectNet[0x20];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  NiBound m_kWorldBound;
  NiTransform m_kPreviousWorld;
  NiCollisionObject *m_spCollisionObject;
  NiTFlags<unsigned __int64> m_uFlags;
  TESObjectREFR *pUserData;
  bool HasFlag(unsigned bit) const { return m_uFlags.IsSet(bit); }
};
class BSFadeNode : public NiAVObject {};
class hknpBSWorld;
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(hknpBSWorld const *);
extern void FUN_141d6d8f0(hknpBSWorld const *);
extern void FUN_141d6d8b0(hknpBSWorld const *);
struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!DAT_146a8d539) {
      world = owner ? owner->world : 0;
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
class TESObjectCELL;
struct ReferenceMethods {
  void *formAndReferenceMethods[133];
  void (*InitHavok)(TESObjectREFR *);
  void *sceneMethods[2];
  void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
};
class TESObjectREFR : public TESForm {
public:
  char referenceComponents[0x98];
  TESObjectCELL *pParentCell;
  void DropAddOn3DReplacement(NiAVObject *);
  void CheckAnimsNeedTransformUpdates(BSFadeNode &) const;
  void Set3DSimple(NiAVObject *, bool);
};
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *);
extern bool FUN_141d70d60(NiAVObject *, bool, bool);
extern void FUN_1403e0090(TESObjectCELL *, TESObjectREFR *, bool, bool);
extern void FUN_141d8e900(NiAVObject &, NiAVObject *);
extern bool FUN_141d70e90(NiAVObject *, int, bool, bool, bool);
extern void FUN_141d8da30(NiAVObject *, int);
// src: PC_PDB_2019 0x140401970
void TESObjectREFR::DropAddOn3DReplacement(NiAVObject *ap3d) {
  if (!ap3d || !ap3d->HasFlag(14))
    return;
  BSFadeNode *fade = ap3d->methods->IsFadeNode(ap3d);
  if (!fade || !pParentCell)
    return;
  CheckAnimsNeedTransformUpdates(*fade);
  WorldLock lock(FUN_1403b49a0(pParentCell));
  ap3d->m_kLocal.translate = ap3d->m_kWorld.translate;
  for (int row = 0; row < 2; ++row)
    ap3d->m_kLocal.rotate.m_pEntry[row] = ap3d->m_kWorld.rotate.m_pEntry[row];
  const NiPoint4 &src = ap3d->m_kWorld.rotate.m_pEntry[2];
  NiPoint4 &dst = ap3d->m_kLocal.rotate.m_pEntry[2];
  const float x = src.v.x;
  const float w = src.v.w;
  const float z = src.v.z;
  const float y = src.v.y;
  dst.v.x = x;
  ReferenceMethods *methods = *reinterpret_cast<ReferenceMethods **>(this);
  dst.v.y = y;
  dst.v.z = z;
  dst.v.w = w;
  methods->Set3D(this, 0, true);
  Set3DSimple(ap3d, true);
  FUN_141d70d60(ap3d, true, false);
  fade->pUserData = this;
  FUN_1403e0090(pParentCell, this, false, false);
  FUN_141d8e900(*ap3d, 0);
  FUN_141d70e90(ap3d, 1, true, true, true);
  (*reinterpret_cast<ReferenceMethods **>(this))->InitHavok(this);
  FUN_141d8da30(ap3d, 5);
}
}   // namespace f4m_140401970

// @f4 0x140401f90
namespace f4m_140401f90 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    static void* operator new(size_t auiSize) throw() { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
    virtual ~BSExtraData();
    BSExtraData* pNext;   // 08
    uint64_t unk10;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aeType) const {
        BSAutoReadLock kLocker(&kExtraRWLock);
        return kExtraList.GetExtraData(aeType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoWriteLock kLocker(&kExtraRWLock);
        return kExtraList.AddExtra(apExtra);
    }
    uint64_t unk00;
    BaseExtraList kExtraList;                  // 08
    mutable BSReadWriteLock kExtraRWLock;      // 20
};

class MagicCaster {
public:
    virtual ~MagicCaster();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class ExtraMagicCaster : public BSExtraData, public MagicCaster {
public:
    ExtraMagicCaster();
};

class TESObjectREFR;

class NonActorMagicCaster : public ExtraMagicCaster {
public:
    NonActorMagicCaster(TESObjectREFR* apRef) : pCasterReference(apRef), kState() {}
    virtual ~NonActorMagicCaster();
    TESObjectREFR* pCasterReference;   // 60
    struct State { State() : uiFlags(0) {} uint32_t uiFlags; } kState;   // 68
};

namespace MagicSystem {
enum CastingSource { kLeftHand = 0, kRightHand = 1, kOther = 2, kInstant = 3 };
}

class TESObjectREFR {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void AddChange(uint32_t auiChangeFlags);

    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
    uint64_t unk08;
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
    uint64_t unk68;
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
    ExtraDataList* spExtraList;   // 100
};

// src: PC_PDB_2019 0x140401f90
MagicCaster* TESObjectREFR::GetMagicCaster(MagicSystem::CastingSource) {
    BSAutoWriteLock kLocker(&spExtraList->kExtraRWLock);
    NonActorMagicCaster* pCaster = dynamic_cast<NonActorMagicCaster*>(spExtraList->GetByType(0x31));
    if (!pCaster) {
        pCaster = new NonActorMagicCaster(this);
        spExtraList->AddExtra(pCaster);
        AddChange(0x80000000);
    }
    return pCaster;
}
}   // namespace f4m_140401f90
