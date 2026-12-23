// src/f4staging/f4blk_1403d0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1403de740
namespace f4m_1403de740 {
class NiRTTI;
class NiTimeController;
class BSFadeNode;

class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const;
};

class BSFadeNode : public NiObjectNET
{
public:
    struct FadeUpdateData
    {
        NiPoint3 kPos;
        float fUnk0C;
    };

    unsigned char pad00[0xbc];
    unsigned int uiUnkBC;         // +0xbc
    unsigned char padC0[0x48];
    unsigned long long ullFlags;  // +0x108
    unsigned char pad110[0x8];
    float fUnk118;                // +0x118
    unsigned char ucFadeType;     // +0x11c
    unsigned char pad11D[0x83];
    float fCurrentFade;           // +0x1a0

    bool GetFlag(unsigned int auiBit) const { return ((unsigned char)(ullFlags >> auiBit) & 1) != 0; }
    bool GetNotFlag(unsigned int auiBit) const { return ((unsigned char)(~(ullFlags >> auiBit)) & 1) != 0; }
    bool UpdateFadeAmount(float afUnk, const FadeUpdateData& arData);
};

class TESObjectCELL
{
public:
    unsigned char pad00[0x20];
    unsigned short usFlags;       // +0x20

    bool GetFlag(unsigned int auiBit) const { return (((unsigned short)(usFlags >> auiBit)) & 1) == 1; }
};

class TESObjectREFR
{
public:
    virtual void vfn000(); virtual void vfn001(); virtual void vfn002(); virtual void vfn003();
    virtual void vfn004(); virtual void vfn005(); virtual void vfn006(); virtual void vfn007();
    virtual void vfn008(); virtual void vfn009(); virtual void vfn010(); virtual void vfn011();
    virtual void vfn012(); virtual void vfn013(); virtual void vfn014(); virtual void vfn015();
    virtual void vfn016(); virtual void vfn017(); virtual void vfn018(); virtual void vfn019();
    virtual void vfn020(); virtual void vfn021(); virtual void vfn022(); virtual void vfn023();
    virtual void vfn024(); virtual void vfn025(); virtual void vfn026(); virtual void vfn027();
    virtual void vfn028(); virtual void vfn029(); virtual void vfn030(); virtual void vfn031();
    virtual void vfn032(); virtual void vfn033(); virtual void vfn034(); virtual void vfn035();
    virtual void vfn036(); virtual void vfn037(); virtual void vfn038(); virtual void vfn039();
    virtual void vfn040(); virtual void vfn041(); virtual void vfn042(); virtual void vfn043();
    virtual void vfn044(); virtual void vfn045(); virtual void vfn046(); virtual void vfn047();
    virtual void vfn048(); virtual void vfn049(); virtual void vfn050(); virtual void vfn051();
    virtual void vfn052(); virtual void vfn053(); virtual void vfn054(); virtual void vfn055();
    virtual void vfn056(); virtual void vfn057(); virtual void vfn058(); virtual void vfn059();
    virtual void vfn060(); virtual void vfn061(); virtual void vfn062(); virtual void vfn063();
    virtual void vfn064(); virtual void vfn065(); virtual void vfn066(); virtual void vfn067();
    virtual void vfn068(); virtual void vfn069(); virtual void vfn070(); virtual void vfn071();
    virtual void vfn072(); virtual void vfn073(); virtual void vfn074(); virtual void vfn075();
    virtual void vfn076(); virtual void vfn077(); virtual void vfn078(); virtual void vfn079();
    virtual void vfn080(); virtual void vfn081(); virtual void vfn082(); virtual void vfn083();
    virtual void vfn084(); virtual void vfn085(); virtual void vfn086(); virtual void vfn087();
    virtual void vfn088(); virtual void vfn089(); virtual void vfn090(); virtual void vfn091();
    virtual void vfn092(); virtual void vfn093(); virtual void vfn094(); virtual void vfn095();
    virtual void vfn096(); virtual void vfn097(); virtual void vfn098(); virtual void vfn099();
    virtual void vfn100(); virtual void vfn101(); virtual void vfn102(); virtual void vfn103();
    virtual void vfn104(); virtual void vfn105(); virtual void vfn106(); virtual void vfn107();
    virtual void vfn108(); virtual void vfn109(); virtual void vfn110(); virtual void vfn111();
    virtual void vfn112(); virtual void vfn113(); virtual void vfn114(); virtual void vfn115();
    virtual void vfn116(); virtual void vfn117(); virtual void vfn118(); virtual void vfn119();
    virtual void vfn120(); virtual void vfn121(); virtual void vfn122(); virtual void vfn123();
    virtual void vfn124(); virtual void vfn125(); virtual void vfn126(); virtual void vfn127();
    virtual void vfn128(); virtual void vfn129(); virtual void vfn130(); virtual void vfn131();
    virtual void vfn132(); virtual void vfn133(); virtual void vfn134(); virtual void vfn135();
    virtual void vfn136(); virtual void vfn137(); virtual void vfn138(); virtual void vfn139();
    virtual BSFadeNode* Get3D() const; // +0x460 (slot 140)

    unsigned char pad08[0xe8];
    TESObjectCELL* pParentCell; // +0xf0
};

class NiTimeController
{
public:
    unsigned char pad00[0x90];
    TESObjectREFR* pRef; // +0x90
};

struct CameraData
{
    unsigned char pad00[0xa0];
    NiPoint3 kPos;          // +0xa0
    unsigned char padAC[0xe8];
    float fUnk194;          // +0x194
};

extern "C" CameraData* FUN_140d3c6b0();
extern "C" float DAT_146721974;
extern "C" unsigned char DAT_1436d9990;
extern "C" NiRTTI DAT_1458d4be0;

namespace {
// src: PC_PDB_2019 0x1403de740
bool ShouldUpdateAnimatedRef(const TESObjectREFR& arRef, BSFadeNode& arNode)
{
    bool bResult = false;

    if (arNode.GetFlag(28) || arNode.GetFlag(25))
    {
        bResult = true;
    }
    else
    {
        if (arNode.GetFlag(42))
        {
            bResult = arNode.fCurrentFade > 0.0f;
        }
        else if (arNode.GetNotFlag(40))
        {
            if (arNode.uiUnkBC == 0)
            {
                bResult = true;
            }
            else
            {
                if (arNode.ucFadeType != 6 || DAT_146721974 != -1.0f)
                {
                    CameraData* pCam = FUN_140d3c6b0();
                    BSFadeNode::FadeUpdateData kData;
                    kData.kPos.x = pCam->kPos.x;
                    kData.kPos.y = pCam->kPos.y;
                    kData.kPos.z = pCam->kPos.z;
                    kData.fUnk0C = pCam->fUnk194;
                    arNode.UpdateFadeAmount(arNode.fUnk118, kData);
                }
                bResult = arNode.fCurrentFade > 0.0f;
            }
        }
        else if (arNode.uiUnkBC == 0)
        {
            bResult = true;
        }

        if (!bResult)
        {
            TESObjectCELL* pCell = arRef.pParentCell;
            if ((pCell ? pCell->GetFlag(13) : false) && DAT_1436d9990)
            {
                NiTimeController* pCtrl = arNode.GetController(&DAT_1458d4be0);
                if (pCtrl)
                {
                    BSFadeNode* pParent3D = pCtrl->pRef->Get3D();
                    if (pParent3D)
                        bResult = ShouldUpdateAnimatedRef(*pCtrl->pRef, *pParent3D);
                }
            }
        }
    }

    return bResult;
}
}
}   // namespace f4m_1403de740
