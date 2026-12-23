#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "ActorValueOwner.h"

class Actor;
class ActorValueInfo;
class BGSKeyword;
class CreatureSounds;
class PlayerCharacter;
class TESFile;
class TESNPC;
class TESRace;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }
    void Clear() {
        if (this->QBuffer())
            size = 0;
    }
    void RemoveAt(unsigned int auiIndex) {
        if (size == 1) {
            Clear();
        } else {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class TESObjectARMO : public TESForm {};
class TESClass : public TESForm {};
class BGSTextureSet : public TESForm {};
class TESCombatStyle : public TESForm {};
class BGSListForm : public TESForm {};
class BGSHeadPart : public TESForm {};
class TESFurniture : public TESForm {};
class BGSOutfit : public TESForm {};
class TESFaction : public TESForm {};
class BGSColorForm : public TESForm {
public:
    char pad_0020[0x10];
    unsigned int uiColor;        // 0x30
    char pad_0034[0xc];
    unsigned int uiFlags;        // 0x40
    unsigned int GetColor() const { return (uiFlags & 2) ? 0 : uiColor; }
};

namespace BGSCharacterTint {
    namespace Template {
        class Groups;
        class Entry {
        public:
            char pad_0000[0x30];
        };
        class Palette : public Entry {
        public:
            struct ColorData {
                BGSColorForm* pColorForm;   // 0x0
                float fAlpha;               // 0x8
                unsigned int pad_000c;
                unsigned short usSwatchID;  // 0x10
                unsigned int GetColor() const { return pColorForm ? pColorForm->GetColor() : 0xffffffff; }
            };
            BSTArray<ColorData> SwatchesA;   // 0x30
        };
    }
    class Entry {
    public:
        virtual ~Entry();
        virtual bool GetIsIdentical(const Entry& arCompare) const;
        virtual void CopyData(const Entry& arCopy);
        virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);
        virtual bool GetMatchesTemplateDefault(const Template::Entry& arTemplate) const;
        virtual int GetType() const;
        Template::Entry* pTemplate;        // 0x8
        const unsigned short usIDLink;     // 0x10
        unsigned char cTintingValue;       // 0x12
    };
    class PaletteEntry : public Entry {
    public:
        unsigned int uiColor;              // 0x18
        unsigned short usSwatchID;         // 0x1c
    };
    class Entries {
    public:
        BSTArray<Entry*> EntriesA;         // 0x0
    };
}

class TESRace {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
    };
    char pad_0000[0x390];
    unsigned short* pAttachParentArray;      // 0x390
    unsigned int uiAttachParentCount;        // 0x398
    char pad_039c[0x2fc];
    FaceRelatedData* pFaceRelatedData[2];    // 0x698
};

class TESActorBaseData {
public:
    void* vtbl;
    unsigned int iActorBaseFlags;            // 0x8
    char pad_000c[0x5c];
    bool GetFlag2() const { return ((iActorBaseFlags >> 2) & 1) != 0; }
    bool GetFlag8() const { return ((iActorBaseFlags >> 8) & 1) != 0; }
};
inline bool IsFormInitialized(const TESForm* apForm) { return ((apForm->iFormFlags >> 3) & 1) != 0; }

class TESNPC : public TESForm {
public:
    struct HeadRelatedData {
        BGSColorForm* pHairColor;            // 0x0
        BGSColorForm* pFacialHairColor;      // 0x8
        BGSTextureSet* pFaceDetails;         // 0x10
    };
    virtual bool IsBoundAnimObject();        // slot 74
    virtual void* GetWaterType() const;      // slot 75
    virtual bool IsAutoCalc() const;         // slot 76 (+0x260)
    virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81();
    virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96();
    virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103();
    virtual TESCombatStyle* GetCombatStyle() const;          // slot 104 (+0x340)
    virtual void SetCombatStyle(TESCombatStyle* apStyle);    // slot 105 (+0x348)
    virtual void InitItemImpl();

    char pad_0020[0x48];
    TESActorBaseData baseData;               // 0x68
    char pad_00d0[0x60];
    ActorValueOwner avOwner;                 // 0x130
    char pad_0138[0x80];
    TESRace* pRace;                          // 0x1b8
    char pad_01c0[0x68];
    char AttachParents[0x10];                // 0x228
    char pad_0238[0x8];
    TESClass* pCl;                           // 0x240
    HeadRelatedData* pHeadRelatedData;       // 0x248
    BGSListForm* pGiftFilter;                // 0x250
    TESCombatStyle* pCombatStyle;            // 0x258
    char pad_0260[0x24];
    float fHeight;                           // 0x284
    float fHeightMax;                        // 0x288
    union {
        TESNPC* pSoundCreature;              // 0x290
        CreatureSounds* pCreatureSounds;
    };
    void* ShortName;                         // 0x298
    TESObjectARMO* pFarSkin;                 // 0x2a0
    TESFurniture* pPowerArmorFurn;           // 0x2a8
    BGSOutfit* pDefOutfit;                   // 0x2b0
    BGSOutfit* pSleepOutfit;                 // 0x2b8
    BGSListForm* pDefaultPackList;           // 0x2c0
    TESFaction* pCrimeFaction;               // 0x2c8
    BGSHeadPart** pHeadPartsA;               // 0x2d0
    void* pMorphRegionSliderValuesA;         // 0x2d8
    void* pFacialBoneRegionSliderValues;     // 0x2e0
    unsigned char uiNumHeadParts;            // 0x2e8
    char pad_02e9[0x7];
    void* pRelationshipA;                    // 0x2f0
    void* pMorphSliderValues;                // 0x2f8
    BGSCharacterTint::Entries* pTintingData; // 0x300
};

class PlayerCharacter {
public:
    char pad_0000[0xd10];
    TESRace* pCharGenRace;                   // 0xd10
    void SetCharGenRace(TESRace* apRace) { pCharGenRace = apRace; }
};

class ActorValue {
public:
    char pad_0000[0x238];
    ActorValueInfo* pSPEED_MULT;             // 0x238
};

extern BGSKeyword* FUN_140569070(int aeType, unsigned short aIndex);
extern void FUN_1405ce410(void* self, BGSKeyword* apKeyword);
extern TESFile* FUN_140153690(const TESForm* self, int aiIndex);
extern void FUN_1401549f0(unsigned int& aiID, TESFile* apFile);
extern TESForm* FUN_140152c90(unsigned int aiSearchID);
extern void FUN_1405badf0(TESNPC* self);
extern TESCombatStyle* FUN_14030efa0();
extern bool FUN_140148a90(const TESActorBaseData* self);
extern void FUN_1405a1a60(CreatureSounds* self, TESNPC* apOwner);
extern void FUN_1405b9050(const TESNPC* self, BSScrapArray<BGSHeadPart*>& arScrapHeadPartA);
extern void FUN_1405b98c0(TESNPC* self, BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
                          BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts);
extern BGSCharacterTint::Template::Entry* FUN_140604140(const TESRace* self, unsigned short ausID);
extern unsigned int FUN_1402a6530(const BGSCharacterTint::Template::Palette* self, unsigned short usSwatchID);
extern int FUN_1405a2560(const TESNPC* self);
extern void FUN_1402a4bc0(BGSCharacterTint::Entries* self, const BGSCharacterTint::Template::Groups* apTemplate);
extern TESNPC* FUN_140da4320(const PlayerCharacter* self);
extern void FUN_140eb8a80(PlayerCharacter* self, BGSCharacterTint::Entries* apTintingData);
extern void FUN_140153d70(TESForm* self, bool abInit);
extern bool FUN_140148850(const TESActorBaseData* self, int aeFlag);
extern ActorValue& FUN_14006b1f0();

extern BSSimpleList<TESNPC*> DAT_1459daed0;
// The player global reads as a one-pointer class object: a plain pointer global gives other registers here.
struct PlayerSingleton {
    PlayerCharacter* pInstance;
    PlayerCharacter* operator->() const { return pInstance; }
    operator PlayerCharacter*() const { return pInstance; }
};
extern PlayerSingleton DAT_145aa4388;

struct NPCListNode : BSSimpleList<TESNPC*> {
    void* operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    NPCListNode(TESNPC* apItem) { m_item = apItem; m_pkNext = 0; }
};

// src: PC_PDB_2019 (TESNPC::InitItemImpl, unit TESNPC.obj)
void TESNPC::InitItemImpl()
{
    if (IsFormInitialized(this))
        return;


    TESRace* pkRace = pRace;
    if (pkRace) {
        for (unsigned int i = 0; i < pkRace->uiAttachParentCount; ++i)
            FUN_1405ce410(AttachParents, FUN_140569070(2, pkRace->pAttachParentArray[i]));
    }

    if (baseData.GetFlag2()) {
        if (DAT_1459daed0.m_item) {
            NPCListNode* pNode = new NPCListNode(DAT_1459daed0.m_item);
            pNode->m_pkNext = DAT_1459daed0.m_pkNext;
            DAT_1459daed0.m_pkNext = pNode;
        }
        DAT_1459daed0.m_item = this;
    }

    if (pFarSkin) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pFarSkin));
        FUN_1401549f0(uiID, FUN_140153690(this, -1));
        pFarSkin = dynamic_cast<TESObjectARMO*>(FUN_140152c90(uiID));
    }
    if (pCl) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pCl));
        FUN_1401549f0(uiID, FUN_140153690(this, -1));
        pCl = dynamic_cast<TESClass*>(FUN_140152c90(uiID));
    }

    unsigned int tempID = 0;
    if (pHeadRelatedData) {
        BGSColorForm*& rpHair = pHeadRelatedData->pHairColor;
        tempID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpHair));
        if (tempID) {
            FUN_1401549f0(tempID, FUN_140153690(this, -1));
            rpHair = dynamic_cast<BGSColorForm*>(FUN_140152c90(tempID));
        }
        BGSColorForm*& rpFacial = pHeadRelatedData->pFacialHairColor;
        tempID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpFacial));
        if (tempID) {
            FUN_1401549f0(tempID, FUN_140153690(this, -1));
            rpFacial = dynamic_cast<BGSColorForm*>(FUN_140152c90(tempID));
        }
        BGSTextureSet*& rpFace = pHeadRelatedData->pFaceDetails;
        tempID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpFace));
        if (tempID) {
            FUN_1401549f0(tempID, FUN_140153690(this, -1));
            rpFace = dynamic_cast<BGSTextureSet*>(FUN_140152c90(tempID));
        }
    }

    if (IsAutoCalc() && pRace && pCl) {
        if (IsAutoCalc())
            FUN_1405badf0(this);
        AddChange(0x208);
    }

    if (pCombatStyle) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(GetCombatStyle()));
        if (uiID) {
            FUN_1401549f0(uiID, FUN_140153690(this, -1));
            pCombatStyle = dynamic_cast<TESCombatStyle*>(FUN_140152c90(uiID));
        }
    }
    if (!GetCombatStyle())
        SetCombatStyle(FUN_14030efa0());

    if (pGiftFilter) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pGiftFilter));
        if (uiID) {
            FUN_1401549f0(uiID, FUN_140153690(this, -1));
            pGiftFilter = dynamic_cast<BGSListForm*>(FUN_140152c90(uiID));
        }
    }

    for (unsigned int i = 0; i < uiNumHeadParts; ++i) {
        BGSHeadPart*& rpPart = pHeadPartsA[i];
        unsigned int uiID = 0;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpPart));
        if (uiID) {
            FUN_1401549f0(uiID, FUN_140153690(this, -1));
            rpPart = dynamic_cast<BGSHeadPart*>(FUN_140152c90(uiID));
            if (!rpPart) {
                for (int j = i; j < uiNumHeadParts - 1; ++j)
                    pHeadPartsA[j] = pHeadPartsA[j + 1];
                --uiNumHeadParts;
                --i;
            }
        }
    }

    if (fHeight == 0.0f)
        fHeight = 1.0f;
    if (fHeightMax == 0.0f)
        fHeightMax = 1.0f;

    if (!baseData.GetFlag8()) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pSoundCreature));
        if (uiID) {
            FUN_1401549f0(uiID, FUN_140153690(this, -1));
            pSoundCreature = dynamic_cast<TESNPC*>(FUN_140152c90(uiID));
            if (!pSoundCreature)
                goto soundDone;
        }
        if (pSoundCreature) {
            if (pSoundCreature == this || FUN_140148a90(&pSoundCreature->baseData))
                pSoundCreature = 0;
        }
soundDone:;
    } else if (pCreatureSounds) {
        FUN_1405a1a60(pCreatureSounds, this);
    }

    if (pPowerArmorFurn) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pPowerArmorFurn));
        if (uiID) {
            FUN_1401549f0(uiID, FUN_140153690(this, -1));
            pPowerArmorFurn = dynamic_cast<TESFurniture*>(FUN_140152c90(uiID));
        }
    }
    if (pDefOutfit) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pDefOutfit));
        FUN_1401549f0(uiID, FUN_140153690(this, -1));
        TESForm* pForm = FUN_140152c90(uiID);
        if (pForm && pForm->cFormType == 0x80)
            pDefOutfit = static_cast<BGSOutfit*>(pForm);
        else
            pDefOutfit = 0;
    }
    if (pSleepOutfit) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pSleepOutfit));
        FUN_1401549f0(uiID, FUN_140153690(this, -1));
        TESForm* pForm = FUN_140152c90(uiID);
        if (pForm && pForm->cFormType == 0x80)
            pSleepOutfit = static_cast<BGSOutfit*>(pForm);
        else
            pSleepOutfit = 0;
    }
    if (pCrimeFaction) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pCrimeFaction));
        FUN_1401549f0(uiID, FUN_140153690(this, -1));
        TESForm* pForm = FUN_140152c90(uiID);
        if (pForm && pForm->cFormType == 0xe)
            pCrimeFaction = static_cast<TESFaction*>(pForm);
        else
            pCrimeFaction = 0;
    }
    if (pDefaultPackList) {
        unsigned int uiID;
        uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pDefaultPackList));
        FUN_1401549f0(uiID, FUN_140153690(this, -1));
        TESForm* pForm = FUN_140152c90(uiID);
        if (pForm && pForm->cFormType == 0x5e)
            pDefaultPackList = static_cast<BGSListForm*>(pForm);
        else
            pDefaultPackList = 0;
    }

    BSScrapArray<BGSHeadPart*> flattenedHeadPartsA;
    FUN_1405b9050(this, flattenedHeadPartsA);
    BGSHeadPart** ppOldParts = pHeadPartsA;
    unsigned int ucNumParts = uiNumHeadParts;
    if (ppOldParts) {
        MemoryManager::Instance().Deallocate(ppOldParts, false);
        pHeadPartsA = 0;
        ucNumParts = 0;
    }
    uiNumHeadParts = static_cast<unsigned char>(ucNumParts);
    if (flattenedHeadPartsA.QSize()) {
        unsigned int uitempint = static_cast<unsigned char>(ucNumParts);
        FUN_1405b98c0(this, static_cast<BGSHeadPart**>(flattenedHeadPartsA.QBuffer()), flattenedHeadPartsA.QSize(),
                      pHeadPartsA, uitempint);
        uiNumHeadParts = static_cast<unsigned char>(uitempint);
    }

    TESRace* pkTintRace = pRace;
    if (pTintingData && pkTintRace) {
        for (int i = 0; i < static_cast<int>(pTintingData->EntriesA.QSize()); ++i) {
            BGSCharacterTint::Entry* pEntry = pTintingData->EntriesA[i];
            BGSCharacterTint::Template::Entry* pTemplate = FUN_140604140(pkTintRace, pEntry->usIDLink);
            if (pTemplate) {
                if (pEntry->GetType() == 1) {
                    BGSCharacterTint::PaletteEntry* pPalEntry = static_cast<BGSCharacterTint::PaletteEntry*>(pEntry);
                    BGSCharacterTint::Template::Palette* pPalette =
                        static_cast<BGSCharacterTint::Template::Palette*>(pTemplate);
                    unsigned int uiSwatch = FUN_1402a6530(pPalette, pPalEntry->usSwatchID);
                    if (uiSwatch < 0xffffffff) {
                        if (uiSwatch >= pPalette->SwatchesA.QSize())
                            pPalEntry->usSwatchID = 0xffff;
                        else
                            pPalEntry->uiColor = pPalette->SwatchesA[uiSwatch].GetColor();
                    } else {
                        unsigned int uiCount = pPalette->SwatchesA.QSize();
                        unsigned int uiFound = 0xffffffff;
                        for (unsigned int j = 0; uiFound == 0xffffffff && j < uiCount; ++j) {
                            BGSColorForm* pColor = pPalette->SwatchesA[j].pColorForm;
                            if (pColor && pColor->GetColor() == pPalEntry->uiColor)
                                uiFound = j;
                        }
                        if (uiFound < uiCount)
                            pPalEntry->usSwatchID = pPalette->SwatchesA[uiFound].usSwatchID;
                    }
                }
            } else {
                pTintingData->EntriesA.RemoveAt(i);
                --i;
            }
        }
    }

    if (iFormID == 7) {
        if (DAT_145aa4388)
            DAT_145aa4388->SetCharGenRace(pRace);
    }

    if (pTintingData) {
        TESRace* pkSortRace = pRace;
        const BGSCharacterTint::Template::Groups* pGroups;
        TESRace::FaceRelatedData* pFace;
        if (pkSortRace && (pFace = pkSortRace->pFaceRelatedData[FUN_1405a2560(this)]) != 0)
            pGroups = pFace->pTintingTemplate;
        else
            pGroups = 0;
        FUN_1402a4bc0(pTintingData, pGroups);
        if (this == FUN_140da4320(DAT_145aa4388))
            FUN_140eb8a80(DAT_145aa4388, pTintingData);
    }

    FUN_140153d70(this, true);
    if (!FUN_140148850(&baseData, 1)) {
        ActorValue& rAV = FUN_14006b1f0();
        avOwner.GetActorValue(*rAV.pSPEED_MULT);
    }
}
