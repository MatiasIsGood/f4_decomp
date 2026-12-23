// src/f4staging/f4blk_1412b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"

// @f4 0x1412bc300
namespace f4m_1412bc300 {
namespace Scaleform {
    typedef size_t UPInt;

    namespace GFx {
        class Movie;

        // src: PC_PDB_2019 (class layout and member names)
        class Value {
        public:
            enum ValueType {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            // src: PC_PDB_2019 (class and member names)
            class ObjectInterface {
            public:
                bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, UPInt nargs, bool isdobj);
                void ObjectRelease(Value* val, void* pobj);
                bool PushBack(void* pdata, const Value& value);
                bool RemoveElements(void* pdata, unsigned idx, int count);
            };

            Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
            Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
            ~Value()
            {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                }
            }

            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
            bool IsArray() const { return GetType() == VT_Array; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            bool Invoke(const char* name, Value* presult, const Value* pargs, UPInt nargs)
            {
                return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
            }
            bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }
            bool ClearElements() { return pObjectInterface->RemoveElements(mValue.pData, 0, -1); }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                bool BValue;
                void* pData;
            } mValue;
            UPInt DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (bound in the shared symbol map)
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* pval, const char* className, const Scaleform::GFx::Value* pargs,
                   unsigned nargs);

// src: PC_PDB_2019 (class and member names).  Reasoned fields.
class BGSSaveLoadManager {
public:
    void BuildSaveGameList(unsigned __int64 auiPlayerID);
    void DeleteSaveGameList();
    void ChangeDisplayPlayerID(unsigned __int64 auiPlayerID);

    uint8_t unk00[0x18];
    unsigned int uiNumSaveGames;
    uint8_t unk1C[0x20 - 0x1c];
    bool bSaveGameListBuilt;
    uint8_t unk21[0x30 - 0x21];
    unsigned __int64 uiSaveGameListPlayerID;
    uint8_t unk38[0xd8 - 0x38];
    unsigned __int64 uiDisplayPlayerID;
};

extern BGSSaveLoadManager* DAT_145a735c8;   // the BGSSaveLoadManager singleton

// src: PC_PDB_2019 (class layout)
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();

    unsigned __int64 GetContinueCharacter() const;
    void StartSaveLoadListLoading(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value& arPanelObj, bool aSetRecentCharacter);

    uint8_t unk08[0x10 - 0x08];
    uint8_t ScreenshotTexture[0x18];
    Scaleform::GFx::Value SaveLoadEntryList;
    unsigned int uiCurrIndex;
    unsigned __int64 uiLastBatchUpdateTime;
    unsigned char byBatchSize;
    bool bLoadingSaves;
    bool bPlayWithoutSaving;
    bool bSaveLoadEntryListInitialized;
};

// src: PC_PDB_2019 0x1412bc300
void UISaveLoadManager::StartSaveLoadListLoading(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value& arPanelObj, bool aSetRecentCharacter)
{
    if (apMovie && !bSaveLoadEntryListInitialized && SaveLoadEntryList.IsArray() && byBatchSize > 0) {
        if (aSetRecentCharacter) {
            const unsigned __int64 uiPlayerID = GetContinueCharacter();
            if (uiPlayerID) {
                DAT_145a735c8->DeleteSaveGameList();
                DAT_145a735c8->ChangeDisplayPlayerID(uiPlayerID);
            }
        }
        BGSSaveLoadManager* pManager = DAT_145a735c8;
        if (!pManager->bSaveGameListBuilt || pManager->uiSaveGameListPlayerID != pManager->uiDisplayPlayerID) {
            pManager->BuildSaveGameList(pManager->uiDisplayPlayerID);
        }

        // One placeholder entry per save; the batches fill them in.
        SaveLoadEntryList.ClearElements();
        for (unsigned int ui = 0; ui < DAT_145a735c8->uiNumSaveGames; ++ui) {
            Scaleform::GFx::Value newObj;
            FUN_1420ff480(apMovie, &newObj, nullptr, nullptr, 0);
            SaveLoadEntryList.PushBack(newObj);
        }
        bLoadingSaves = true;
        bSaveLoadEntryListInitialized = true;
    } else {
        Scaleform::GFx::Value doInitialUpdate(true);
        arPanelObj.Invoke("onSaveLoadBatchComplete", nullptr, &doInitialUpdate, 1);
    }
}
}   // namespace f4m_1412bc300

// @f4 0x1412bc4d0
namespace f4m_1412bc4d0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };
    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Int           = 0x03,
        VT_UInt          = 0x04,
        VT_Number        = 0x05,
        VT_String        = 0x06,
        VT_StringW       = 0x07,
        VT_Object        = 0x08,
        VT_Array         = 0x09,
        VT_DisplayObject = 0x0a,
        VT_Closure       = 0x0b
    };
    union ValueUnion
    {
        int         IValue;
        unsigned    UIValue;
        double      NValue;
        bool        BValue;
        const char* pString;
        void*       pData;
    };

    class ObjectInterface
    {
    public:
        bool GetElement(void* pdata, unsigned idx, Value* pval) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    void ChangeType(ValueType t) { if (IsManagedValue()) ReleaseManagedValue(); Type = t; }
    void SetBoolean(bool v) { ChangeType(VT_Boolean); mValue.BValue = v; }
    bool IsManagedValue() const { return (((unsigned)Type >> 6) & 1) != 0; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); pObjectInterface = 0; }

    bool GetElement(unsigned idx, Value* pval) const { return pObjectInterface->GetElement(mValue.pData, idx, pval); }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* name, const Value* pargs, unsigned __int64 nargs) { return Invoke(name, 0, pargs, nargs); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

class Movie;

} // namespace GFx
} // namespace Scaleform

struct BGSSaveLoadFileEntry
{
    bool GetNeedsSync() const;
    char pad00[0x64];
    bool bLoaded64;
};

struct BGSSaveLoadManager_1412bc4d0
{
    void* vtable;
    BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator> SaveGameList;
};
extern BGSSaveLoadManager_1412bc4d0* DAT_145a735c8;
extern SettingT<INISettingCollection> uUISaveBatchLoadInterval;

void FUN_1412bd150(Scaleform::GFx::Value& arObj, BGSSaveLoadFileEntry* apEntry);
void FUN_1412bd280(Scaleform::GFx::Value& arObj, BGSSaveLoadFileEntry* apEntry);

class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();
    void UpdateSaveLoadListLoading(Scaleform::GFx::Movie&, Scaleform::GFx::Value& arPanelObj, bool abDoSaveEntryCheck);

    char pad08[0x20];
    Scaleform::GFx::Value SaveLoadEntryList;
    unsigned int uiCurrIndex;
    unsigned __int64 uiLastBatchUpdateTime;
    unsigned char byBatchSize;
    bool bLoadingSaves;
    bool bPlayWithoutSaving;
    bool bSaveLoadEntryListInitialized;
};

// src: PC_PDB_2019 0x1412bc4d0
void UISaveLoadManager::UpdateSaveLoadListLoading(Scaleform::GFx::Movie&, Scaleform::GFx::Value& arPanelObj, bool abDoSaveEntryCheck)
{
    if (!bLoadingSaves)
        return;
    if (uiLastBatchUpdateTime != 0)
    {
        unsigned __int64 uiNow = GetTickCount64();
        if (uiNow - uiLastBatchUpdateTime <= uUISaveBatchLoadInterval.uValue.u)
            return;
    }

    for (unsigned char i = 0; uiCurrIndex < DAT_145a735c8->SaveGameList.size && i < byBatchSize; ++i)
    {
        Scaleform::GFx::Value currObj;
        int iIndex = (int)uiCurrIndex;
        BGSSaveLoadFileEntry* pEntry = 0;
        if (iIndex >= 0 && iIndex < (int)DAT_145a735c8->SaveGameList.size)
            pEntry = ((BGSSaveLoadFileEntry**)DAT_145a735c8->SaveGameList.data)[DAT_145a735c8->SaveGameList.size - iIndex - 1];
        if (pEntry && SaveLoadEntryList.GetElement(uiCurrIndex, &currObj))
        {
            FUN_1412bd150(currObj, pEntry);
            currObj.SetMember("loaded", Scaleform::GFx::Value(pEntry->bLoaded64 || !pEntry->GetNeedsSync()));
            FUN_1412bd280(currObj, pEntry);
        }
        ++uiCurrIndex;
    }

    if (DAT_145a735c8->SaveGameList.size == 0)
    {
        uiCurrIndex = 0;
        uiLastBatchUpdateTime = 0;
    }
    if (uiCurrIndex == DAT_145a735c8->SaveGameList.size)
        bLoadingSaves = false;

    if (abDoSaveEntryCheck && uiLastBatchUpdateTime == 0)
    {
        Scaleform::GFx::Value isSaving;
        if (!arPanelObj.IsUndefined())
            arPanelObj.GetMember("isSaving", &isSaving);
        if (isSaving.IsBool() && isSaving.GetBool())
            ++uiCurrIndex;
    }

    Scaleform::GFx::Value doInitialUpdate;
    doInitialUpdate.SetBoolean(uiLastBatchUpdateTime == 0);
    arPanelObj.Invoke("onSaveLoadBatchComplete", &doInitialUpdate, 1);
    uiLastBatchUpdateTime = GetTickCount64();
}
}   // namespace f4m_1412bc4d0

// @f4 0x1412bccb0
namespace f4m_1412bccb0 {
// src: PC_PDB_2019 0x1412bccb0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Movie)
        class Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Null = 1,
                VT_Boolean = 2,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsNull() const { return GetType() == VT_Null; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base, and its GetAt)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& GetAt(unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 0x140cdab70 (enum UI_SCREENSHOT_TYPE); src: PDB 1.10.155 (its enumerators)
enum UI_SCREENSHOT_TYPE
{
    UIST_SCENE = 0,
    UIS_COUNT = 1
};

// src: PC_PDB_2019 0x140cdaaa0 (enum BSGraphics::Usage); src: PDB 1.10.155 (its enumerators)
namespace BSGraphics
{
    enum Usage
    {
        USAGE_DEFAULT = 0,
        USAGE_IMMUTABLE = 1,
        USAGE_DYNAMIC = 2,
        USAGE_STAGING = 3
    };
}

// src: PC_PDB_2019 0x140cdaaa0 (class NiTexture)
class NiTexture : public NiRefObject
{
};

// src: PC_PDB_2019 0x140cdaaa0 (class template NiPointer); src: PDB 1.10.155 (its member)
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

protected:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140cdaa90 (class BGSSaveLoadFileEntry and the members the function calls); src: PDB 1.10.155 (the
// members it reads, QVersion, GetPlayerLevelProgress and IsLoaded)
class BGSSaveLoadFileEntry
{
public:
    const char* GetPlayerName();                         // 0x140cdaa00
    unsigned int GetPlayerLevel();                       // 0x140cdaa30
    void GetPlayerLevelProgress(float& arProgress, float& arThreshold)
    {
        LoadData();
        arProgress = fLevelProgress;
        arThreshold = fLevelThreshold;
    }
    unsigned int GetScreenshotHeight(UI_SCREENSHOT_TYPE);   // 0x140cdab70
    bool GetNeedsSync() const;                           // 0x140cdaa90
    void GetScreenshot(UI_SCREENSHOT_TYPE, NiPointer<NiTexture>&, BSGraphics::Usage);   // 0x140cdaaa0
    int QVersion() const { return iVersion; }
    bool IsCorrupt();                                    // 0x140cdad50
    bool IsLoaded() { return bLoaded; }

protected:
    void LoadData();                                     // 0x140cdad80

public:
    unsigned char unknown00[0x30];
    int iVersion;             // +0x30
    unsigned char unknown34[0x8];
    float fLevelProgress;     // +0x3c
    float fLevelThreshold;    // +0x40
    unsigned char unknown44[0x20];
    bool bLoaded;             // +0x64
};

// src: PC_PDB_2019 0x142114450 (class BSScaleformExternalTexture and SetTexture); src: PDB 1.10.155 (its size)
class BSScaleformExternalTexture
{
public:
    bool SetTexture(NiTexture*);   // 0x142114450

    unsigned char unknown00[0x18];
};

// BGSSaveLoadHeader::LAST_COMPATIBLE_MAJOR_VERSION (src: PDB 1.10.155): the oldest save version the game still reads
// without the obsolete mark; the shared map has no name at this address.
extern const int DAT_142d37664;

// src: PC_PDB_2019 0x140cef370 (class BGSSaveLoadManager); src: PDB 1.10.155 (SaveGameListA)
class BGSSaveLoadManager
{
public:
    unsigned char unknown00[0x8];
    BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator> SaveGameListA;   // +0x08
};

// pSaveLoadManager (src: PDB 1.10.155): the save-load manager; the shared map has no name at this address.
extern BGSSaveLoadManager* DAT_145a735c8;

// `anonymous namespace'::SetLocationName (src: PDB 1.10.155): file-static in the original, which the shared map does
// not name; declared under its placeholder with external linkage.
void FUN_1412bd150(Scaleform::GFx::Value&, BGSSaveLoadFileEntry*);

// `anonymous namespace'::SetPlayTime (src: PDB 1.10.155): file-static in the original, which the shared map does not
// name; declared under its placeholder with external linkage.
void FUN_1412bd280(Scaleform::GFx::Value&, BGSSaveLoadFileEntry*);

// `anonymous namespace'::GetSaveGame and its parameter (src: PDB 1.10.155): file-static in the original, defined beside
// this function, which the compiler inlines here. The index counts from the end of the manager's list.
static BGSSaveLoadFileEntry* GetSaveGame(int aiSaveIndex)
{
    if (aiSaveIndex >= 0 && aiSaveIndex < static_cast<int>(DAT_145a735c8->SaveGameListA.size))
        return DAT_145a735c8->SaveGameListA.GetAt(DAT_145a735c8->SaveGameListA.size - aiSaveIndex - 1);
    return 0;
}

// src: PC_PDB_2019 0x1412bccb0 (class UISaveLoadManager); src: PDB 1.10.155 (members and layout)
class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();

    bool PrepSaveGameScreenshot(int aiSaveIndex, Scaleform::GFx::Value& arSaveEntry, UI_SCREENSHOT_TYPE aShotType);

    unsigned char unknown08[0x8];
    BSScaleformExternalTexture ScreenshotTexture[UIS_COUNT];   // +0x10
    Scaleform::GFx::Value SaveLoadEntryList;                   // +0x28
    unsigned int uiCurrIndex;                                  // +0x48
    unsigned __int64 uiLastBatchUpdateTime;                    // +0x50
    unsigned char byBatchSize;                                 // +0x58
    bool bLoadingSaves;                                        // +0x59
    bool bPlayWithoutSaving;                                   // +0x5a
    bool bSaveLoadEntryListInitialized;                        // +0x5b
};

// src: PC_PDB_2019 0x1412bccb0
bool UISaveLoadManager::PrepSaveGameScreenshot(int aiSaveIndex, Scaleform::GFx::Value& arSaveEntry, UI_SCREENSHOT_TYPE aShotType)
{
    BGSSaveLoadFileEntry* pEntry = GetSaveGame(aiSaveIndex);
    bool bPrepared = false;
    if (pEntry && !arSaveEntry.IsNull())
    {
        NiPointer<NiTexture> spscreenShot;
        if (pEntry->GetScreenshotHeight(aShotType) != 0)
            pEntry->GetScreenshot(aShotType, spscreenShot, BSGraphics::USAGE_DEFAULT);
        ScreenshotTexture[static_cast<unsigned int>(aShotType)].SetTexture(spscreenShot);

        arSaveEntry.SetMember("corrupt", pEntry->IsCorrupt() || pEntry->GetNeedsSync());
        arSaveEntry.SetMember("obsolete", pEntry->QVersion() < DAT_142d37664 && !pEntry->GetNeedsSync());
        arSaveEntry.SetMember("name", pEntry->GetPlayerName());
        arSaveEntry.SetMember("level", static_cast<unsigned long>(pEntry->GetPlayerLevel()));

        float fProgress;
        float fThreshold;
        pEntry->GetPlayerLevelProgress(fProgress, fThreshold);
        arSaveEntry.SetMember("progress", fProgress / fThreshold);
        arSaveEntry.SetMember("loaded", pEntry->IsLoaded() || !pEntry->GetNeedsSync());

        FUN_1412bd150(arSaveEntry, pEntry);
        FUN_1412bd280(arSaveEntry, pEntry);
        bPrepared = true;
    }
    return bPrepared;
}
}   // namespace f4m_1412bccb0
