// src/f4staging/f4blk_140cd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cdfab0
namespace f4m_140cdfab0 {
enum ENUM_FORM_ID { FORM_ID_WRLD = 0x4a };
enum INITIAL_DATA_TYPE { INITIAL_DATA_CREATED = 5, INITIAL_DATA_MOVED = 6 };

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

extern "C" float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;

class BGSChangeFlags {
public:
    BGSChangeFlags(unsigned int auiFlags) : iFlags(auiFlags) {}
    static BGSChangeFlags GetUnrevertibleChanges(BGSChangeFlags aOldFlags, BGSChangeFlags aNewFlags, unsigned int auiFormType, bool abReference);
    bool IsSet(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }

    unsigned int iFlags;
};

class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR;

class TESForm {
public:
    virtual void VirtualSlots00();
    virtual void VirtualSlots01();
    virtual void VirtualSlots02();
    virtual void VirtualSlots03();
    virtual void VirtualSlots04();
    virtual void VirtualSlots05();
    virtual void VirtualSlots06();
    virtual void VirtualSlots07();
    virtual void VirtualSlots08();
    virtual void VirtualSlots09();
    virtual void VirtualSlots10();
    virtual void VirtualSlots11();
    virtual void VirtualSlots12();
    virtual void VirtualSlots13();
    virtual void VirtualSlots14();
    virtual void VirtualSlots15();
    virtual void VirtualSlots16();
    virtual void VirtualSlots17();
    virtual void VirtualSlots18();
    virtual void VirtualSlots19();
    virtual void VirtualSlots20();
    virtual void VirtualSlots21();
    virtual void VirtualSlots22();
    virtual void VirtualSlots23();
    virtual void VirtualSlots24();
    virtual void VirtualSlots25();
    virtual void VirtualSlots26();
    virtual void VirtualSlots27();
    virtual void VirtualSlots28();
    virtual void VirtualSlots29();
    virtual void VirtualSlots30();
    virtual void VirtualSlots31();
    virtual void VirtualSlots32();
    virtual void VirtualSlots33();
    virtual void VirtualSlots34();
    virtual void VirtualSlots35();
    virtual void VirtualSlots36();
    virtual void VirtualSlots37();
    virtual void VirtualSlots38();
    virtual void VirtualSlots39();
    virtual void VirtualSlots40();
    virtual void VirtualSlots41();
    virtual void VirtualSlots42();
    virtual void VirtualSlots43();
    virtual void VirtualSlots44();
    virtual void VirtualSlots45();
    virtual void VirtualSlots46();
    virtual void VirtualSlots47();
    virtual void VirtualSlots48();
    virtual void VirtualSlots49();
    virtual void VirtualSlots50();
    virtual TESObjectREFR* AsReference();
    virtual void VirtualSlots52();
    virtual void VirtualSlots53();
    virtual void VirtualSlots54();
    virtual void VirtualSlots55();
    virtual void VirtualSlots56();
    virtual void VirtualSlots57();
    virtual void VirtualSlots58();
    virtual void VirtualSlots59();
    virtual void VirtualSlots60();
    virtual void VirtualSlots61();
    virtual void VirtualSlots62();
    virtual void VirtualSlots63();
    virtual void VirtualSlots64();
    virtual void SetFormID(unsigned int auiFormID, bool abUpdateFile);

    char pad08[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    bool IsFlagSet(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }

    char pad18[0x2];
    unsigned char cFormType;
    char pad1b[0x5];
};

class TESObjectCELL : public TESForm {
public:
    void RemoveReference(TESObjectREFR* apRef);

    char pad20[0x20];
    unsigned char cCellFlags;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPoint) const;
};

class TESObjectREFR : public TESForm {
public:
    virtual void VirtualSlots66();
    virtual void VirtualSlots67();
    virtual void VirtualSlots68();
    virtual void VirtualSlots69();
    virtual void VirtualSlots70();
    virtual void VirtualSlots71();
    virtual void VirtualSlots72();
    virtual void VirtualSlots73();
    virtual void VirtualSlots74();
    virtual void VirtualSlots75();
    virtual void VirtualSlots76();
    virtual bool GetEditorLocation(NiPoint3& arLocation, NiPoint3& arAngle, TESForm*& arpSpace, TESForm* apUnused);

    static bool IsReferenceFormType(ENUM_FORM_ID aeType);
    bool GetPermanentlyPersistent() const;

    char pad20[0x98];
    TESObjectCELL* pParentCell;
};

void* ResolveExtraOrBaseReferenceData(const void* apRef);

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIncludeBuffer);
};

class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned int auiFormID);
    static TESForm* CreateFormOfType(ENUM_FORM_ID aeType);
};

extern "C" TES* DAT_145aa4288;
extern "C" TESObjectREFR* DAT_145aa4388;
extern "C" TESDataHandler* DAT_1458cf080;
extern "C" const char DAT_142d36e60[];

void SaveGameWarning(const char* apFormat, ...);

struct ReferenceInitialData {
    bool GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);
    bool GetOriginalLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

    unsigned int iLocationFormID;
    unsigned int iBaseFormID;
    unsigned int uiUnk08;
    int iCellX;
    int iCellY;
    NiPoint3 Location;
    NiPoint3 Angle;
    unsigned char cFlags;
};

class BGSUnloadedFormBuffer {
public:
    BGSUnloadedFormBuffer(const BGSUnloadedFormBuffer& arRhs) : pBuffer(arRhs.pBuffer) {}
    void* pBuffer;
};

class BGSSaveLoadFile;

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int auiFormID, ENUM_FORM_ID aeType, BGSChangeFlags aChangeFlags);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer& arBuffer, INITIAL_DATA_TYPE aeType, void* apData);
    static unsigned int LoadInitialDataStruct(BGSSaveLoadFile* apFile, unsigned int auiSize, INITIAL_DATA_TYPE aeType, void* apData);
    static TESForm* CreateReference(unsigned int auiFormID, ReferenceInitialData* apData, TESForm* apForm);
};

class BGSSaveLoadFormInfo {
public:
    ENUM_FORM_ID GetFormType();

    unsigned char cInfo;
};

class BGSLoadFormData {
public:
    TESForm* GetForm();

    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned short usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

class BGSSaveLoadFormIDMap {
public:
    void Swap(BGSSaveLoadFormIDMap& arMap);

    char pad00[0x68];
};

class BGSSaveLoadChangesMap {
public:
    BGSUnloadedFormBuffer GetChangeBuffer(unsigned int auiFormID) const;
};

class BGSConstructFormsInAllFilesMap {
public:
    void AddReference(TESObjectCELL* apCell, unsigned int auiFormID, unsigned int auiFlags);
    void AddReference(TESWorldSpace* apWorld, int aiX, int aiY, unsigned int auiFormID, unsigned int auiFlags);

    char pad00[0x80];
};

class BGSSaveLoadReferencesMap {
public:
    void AddReference(unsigned int auiCellFormID, unsigned int auiFormID);
    void AddReference(unsigned int auiWorldFormID, unsigned int auiFormID, const NiPoint3& arLocation);
    void AddMovedReference(unsigned int auiFormID);

    char pad00[0x98];
};

class BGSSaveLoadGame {
public:
    void ClearForm(TESForm* apForm);
    void DeleteForm(TESForm* apForm);

protected:
    unsigned int CheckInitialData(BGSSaveLoadFile* apFile, BGSLoadFormData* apLoadFormData, BGSSaveLoadFormIDMap* apOldFormIDMap);

    char pad00[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    char pad178[0x30];
    BGSConstructFormsInAllFilesMap ReconstructForms;
    char pad228[0x90];
    BGSSaveLoadFormIDMap FormIDMap;
    char pad320[0x30];
    BGSSaveLoadChangesMap* pChangesMap;
};

// src: PC_PDB_2019 0x140cdfab0
unsigned int BGSSaveLoadGame::CheckInitialData(BGSSaveLoadFile* apFile, BGSLoadFormData* apLoadFormData, BGSSaveLoadFormIDMap* apOldFormIDMap)
{
    unsigned int uiResult = 0;
    ENUM_FORM_ID eFormType = apLoadFormData->FormInfo.GetFormType();
    BGSChangeFlags iChangeFlags = apLoadFormData->iChangeFlags;
    BGSChangeFlags iOldChangeFlags = apLoadFormData->iOldChangeFlags;
    unsigned int iFormID = apLoadFormData->iFormID;
    TESForm* pForm = apLoadFormData->GetForm();
    if (TESObjectREFR::IsReferenceFormType(eFormType)) {
        INITIAL_DATA_TYPE eDataType = BGSSaveLoadInitialData::GetInitialDataType(iFormID, eFormType, iChangeFlags);
        if (eDataType == INITIAL_DATA_CREATED || eDataType == INITIAL_DATA_MOVED) {
            ReferenceInitialData refData;
            uiResult = BGSSaveLoadInitialData::LoadInitialDataStruct(apFile, apLoadFormData->uiUncompressedSize ? apLoadFormData->uiDataSize : 0, eDataType, &refData);
            TESObjectREFR* pRef = 0;
            if (pForm) {
                pRef = pForm->AsReference();
                if (eDataType == INITIAL_DATA_CREATED
                    && (!pRef || pRef->IsFlagSet(5) || static_cast<TESForm*>(ResolveExtraOrBaseReferenceData(pRef))->iFormID != refData.iBaseFormID)) {
                    ClearForm(pForm);
                    apLoadFormData->pForm = 0;
                    apLoadFormData->iOldChangeFlags = 0;
                    pForm = 0;
                    pRef = 0;
                }
            }
            TESObjectCELL* pcell = 0;
            TESWorldSpace* pworld = 0;
            refData.GetLocationCellAndWorld(pcell, pworld);
            bool bHasLocation = pcell || pworld;
            bool bPersistent = (refData.cFlags & 2) || apLoadFormData->iChangeFlags.IsSet(25) || (pRef && pRef->GetPermanentlyPersistent());
            if (bHasLocation && ((pcell && DAT_145aa4288->IsCellLoaded(pcell, false)) || bPersistent)) {
                if (eDataType == INITIAL_DATA_CREATED) {
                    if (pForm) {
                        BGSChangeFlags iunrevertibleChanges = BGSChangeFlags::GetUnrevertibleChanges(iOldChangeFlags, iChangeFlags, eFormType, true);
                        if (iunrevertibleChanges.iFlags) {
                            DeleteForm(pForm);
                            pForm = 0;
                            apLoadFormData->iOldChangeFlags = 0;
                        }
                    }
                    TESForm* pNewForm = BGSSaveLoadInitialData::CreateReference(iFormID, &refData, pForm);
                    if (pNewForm)
                        apLoadFormData->pForm = pNewForm;
                    else
                        apLoadFormData->usFlags |= 1;
                } else if (eDataType == INITIAL_DATA_MOVED && !pForm) {
                    refData.GetOriginalLocationCellAndWorld(pcell, pworld);
                    if (pcell) {
                        ReconstructForms.AddReference(pcell, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    } else {
                        ReconstructForms.AddReference(pworld, refData.iCellX, refData.iCellY, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    }
                }
            } else if (!pRef || (!bPersistent && pRef != DAT_145aa4388)) {
                if (pcell && ((pcell->cCellFlags & 1) || pcell->IsFlagSet(13))) {
                    ReferencesMap.AddReference(refData.iLocationFormID, iFormID);
                    if (eDataType == INITIAL_DATA_MOVED)
                        ReferencesMap.AddMovedReference(iFormID);
                } else if (pworld) {
                    ReferencesMap.AddReference(refData.iLocationFormID, iFormID, refData.Location);
                    if (eDataType == INITIAL_DATA_MOVED)
                        ReferencesMap.AddMovedReference(iFormID);
                } else {
                    SaveGameWarning(DAT_142d36e60, refData.iLocationFormID, eDataType == INITIAL_DATA_CREATED ? "created" : "moved");
                    apLoadFormData->usFlags |= 1;
                }
                if (pRef) {
                    if (pRef->pParentCell)
                        pRef->pParentCell->RemoveReference(pRef);
                    DeleteForm(pForm);
                    apLoadFormData->pForm = 0;
                }
            }
        } else if (BGSSaveLoadInitialData::GetInitialDataType(iFormID, eFormType, iOldChangeFlags) == INITIAL_DATA_MOVED) {
            if (!pForm) {
                BGSUnloadedFormBuffer unloadedFormBuffer = pChangesMap->GetChangeBuffer(iFormID);
                if (unloadedFormBuffer.pBuffer) {
                    apOldFormIDMap->Swap(FormIDMap);
                    ReferenceInitialData refData;
                    BGSSaveLoadInitialData::LoadInitialDataStruct(unloadedFormBuffer, INITIAL_DATA_MOVED, &refData);
                    TESObjectCELL* pcell = 0;
                    TESWorldSpace* pworld = 0;
                    refData.GetOriginalLocationCellAndWorld(pcell, pworld);
                    if (pcell && DAT_145aa4288->IsCellLoaded(pcell, false)) {
                        ReconstructForms.AddReference(pcell, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    }
                    apOldFormIDMap->Swap(FormIDMap);
                }
            } else {
                TESObjectREFR* pRef = pForm->AsReference();
                if (pRef && !apLoadFormData->iChangeFlags.IsSet(25) && !pRef->GetPermanentlyPersistent()) {
                    NiPoint3 loc(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
                    NiPoint3 angle(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
                    TESForm* pspace = 0;
                    TESObjectCELL* pcell = 0;
                    if (pRef->GetEditorLocation(loc, angle, pspace, 0)) {
                        pcell = static_cast<TESObjectCELL*>(pspace);
                        if (pspace->cFormType == FORM_ID_WRLD)
                            pcell = static_cast<TESWorldSpace*>(pspace)->GetCellFromWorldCoord(loc);
                    }
                    if (!pcell || !DAT_145aa4288->IsCellLoaded(pcell, false)) {
                        DeleteForm(pForm);
                        apLoadFormData->pForm = 0;
                        apLoadFormData->iOldChangeFlags = 0;
                    }
                }
            }
        }
    } else if (DAT_1458cf080->IsFormIDCreated(iFormID)) {
        if (!pForm || pForm->cFormType != eFormType) {
            if (pForm) {
                ClearForm(pForm);
                apLoadFormData->pForm = 0;
                apLoadFormData->iOldChangeFlags = 0;
            }
            if (eFormType != 0x3f) {
                TESForm* pNewForm = TESDataHandler::CreateFormOfType(eFormType);
                pNewForm->SetFormID(iFormID, true);
                apLoadFormData->pForm = pNewForm;
            }
        }
    }
    return uiResult;
}
}   // namespace f4m_140cdfab0
