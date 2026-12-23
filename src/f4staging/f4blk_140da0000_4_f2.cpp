// src/f4staging/f4blk_140da0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"

// @f4 0x140da4150
namespace f4m_140da4150 {
class TESNPC;
class BGSListForm;
class BGSOutfit;
struct GROUP_REACTION;

namespace PackageNS {
    enum CRIME_TYPE {
        CRIME_NONE = -1,
        CRIME_STEAL = 0,
        CRIME_PICKPOCKET = 1,
        CRIME_TRESPASS = 2,
        CRIME_ATTACK = 3,
        CRIME_MURDER = 4,
        CRIME_ESCAPE = 5
    };
}

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;   // 0x8
};

class TESReactionForm : public BaseFormComponent
{
public:
    BSSimpleList<GROUP_REACTION *> listReactions;   // 0x8
    unsigned char cGroupFormType;                   // 0x18
};

struct FACTION_DATA
{
    unsigned int iFactionFlags;   // 0x0
};

struct FACTION_CRIME_DATA_VALUES
{
    bool bArrest;                          // 0x0
    bool bAttackOnSight;                   // 0x1
    unsigned short usMurderCrimeGold;      // 0x2
    unsigned short usAssaultCrimeGold;     // 0x4
    unsigned short usTrespassCrimeGold;    // 0x6
    unsigned short usPickpocketCrimeGold;  // 0x8
    unsigned short usUnused;               // 0xa
    float fStealCrimeGoldMult;             // 0xc
    unsigned short usEscapeCrimeGold;      // 0x10
};

struct FACTION_CRIME_DATA
{
    TESObjectREFR * pFactionJailMarker;               // 0x0
    TESObjectREFR * pFactionWaitMarker;               // 0x8
    TESObjectREFR * pFactionStolenContainer;          // 0x10
    TESObjectREFR * pFactionPlayerInventoryContainer; // 0x18
    BGSListForm * pCrimeGroup;                        // 0x20
    BGSOutfit * pJailOutfit;                          // 0x28
    FACTION_CRIME_DATA_VALUES CrimeValues;            // 0x30
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
public:
    BSTHashMap<TESNPC const *, unsigned int, BSTDefaultScatterTable> * pCrimeGoldMap;   // 0x50
    FACTION_DATA Data;                                                                 // 0x58
    FACTION_CRIME_DATA CrimeData;                                                      // 0x60
};

class Actor
{
public:
    TESFaction * GetCrimeTrackingFaction() const;
    unsigned short CalculateCrimeGold(PackageNS::CRIME_TYPE eCrimeType, TESFaction * pFaction, unsigned int uiValue);
};

// src: PC_PDB_2019 0x140da4150
unsigned short Actor::CalculateCrimeGold(PackageNS::CRIME_TYPE eCrimeType, TESFaction * pFaction, unsigned int uiValue)
{
    TESFaction * pCrimeFaction = pFaction;
    if (!pCrimeFaction) {
        pCrimeFaction = GetCrimeTrackingFaction();
    }
    unsigned short usGold = 0;
    if (pCrimeFaction) {
        const FACTION_CRIME_DATA_VALUES & values = pCrimeFaction->CrimeData.CrimeValues;
        switch (eCrimeType) {
        case PackageNS::CRIME_STEAL: {
            float fMult = values.fStealCrimeGoldMult;
            float fGold = (float)uiValue * fMult;
            if (fGold < 1.0f && fMult != 0.0f) {
                usGold = 1;
            } else {
                usGold = (unsigned short)(unsigned int)fGold;
            }
            break;
        }
        case PackageNS::CRIME_PICKPOCKET:
            usGold = values.usPickpocketCrimeGold;
            break;
        case PackageNS::CRIME_ATTACK:
            usGold = values.usAssaultCrimeGold;
            break;
        case PackageNS::CRIME_MURDER:
            usGold = values.usMurderCrimeGold;
            break;
        case PackageNS::CRIME_TRESPASS:
            usGold = values.usTrespassCrimeGold;
            break;
        case PackageNS::CRIME_ESCAPE:
            usGold = values.usEscapeCrimeGold;
            break;
        }
    }
    return usGold;
}
}   // namespace f4m_140da4150
