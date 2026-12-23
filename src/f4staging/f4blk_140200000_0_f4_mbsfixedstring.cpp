// src/f4staging/f4blk_140200000_0_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x1402003e0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1402003e0 {
// src: PC_PDB_2019 0x1402003e0
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" int atexit(void (*)(void));
class ActorCause;
class BGSEquipSlot;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class DialogueResponse;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiPoint3;
class TESFile;
class TESForm;
struct FORM;
struct TESBoundObject;

class TESObjectREFR
{
public:
    virtual void FUN_140429260();
    virtual void FUN_140048e60();
    virtual void FUN_140152140();
    virtual void FUN_140152230();
    virtual void FUN_140046da0();
    virtual void FUN_140046dc0();
    virtual void FUN_140154550();
    virtual void InitializeData(void);
    virtual void ClearData(void);
    virtual bool Load(TESFile*);
    virtual void FUN_14006b0e0();
    virtual void FUN_14006b0d0();
    virtual void FUN_1403ec0c0();
    virtual void FUN_140152950();
    virtual void FUN_1401529b0();
    virtual void FUN_1401529e0();
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl(void);
    virtual void FUN_1401536c0();
    virtual void FUN_14006ad00();
    virtual void FUN_1403f3770();
    virtual void GetFormDetailedString(char*, unsigned int) const;
    virtual void FUN_14006adb0();
    virtual void FUN_140407d60();
    virtual void FUN_14006ae70();
    virtual void FUN_14006b010();
    virtual void FUN_14006b020();
    virtual void FUN_1403f3c90();
    virtual void FUN_14006b1e0();
    virtual bool GetObstacle(void) const;
    virtual void FUN_14006b350();
    virtual void FUN_1403f4a10();
    virtual void FUN_14042b390();
    virtual void SetOnLocalMap(bool);
    virtual void FUN_1403f4b40();
    virtual void SetDelete(bool);
    virtual void SetAltered(bool);
    virtual void FUN_14006b370();
    virtual void FUN_140071c60();
    virtual void FUN_14006b380();
    virtual void FUN_140071c70();
    virtual void FUN_140071bc0();
    virtual void FUN_140071c20();
    virtual void FUN_14006c370();
    virtual bool IsWater(void) const;
    virtual void FUN_14042bb50();
    virtual void FUN_14042bb40();
    virtual void FUN_140071b00();
    virtual void FUN_140154510();
    virtual void FUN_140154540();
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void FUN_1403edab0();
    virtual void FUN_14006ad30();
    virtual void FUN_14040b510();
    virtual void FUN_14006b420();
    virtual void FUN_140154780();
    virtual void FUN_140154790();
    virtual void FUN_14006b000();
    virtual void FUN_14006b0f0();
    virtual void FUN_140071840();
    virtual void FUN_140154800();
    virtual void FUN_14006ae30();
    virtual void FUN_14006b1a0();
    virtual void FUN_140071ad0();
    virtual void FUN_140071af0();
    virtual void FUN_140071b30();
    virtual void FUN_140154e40();
    virtual void FUN_140154e80();
    virtual void FUN_140154e90();
    virtual void Predestroy(void);
    virtual void FUN_1403ebd00();
    virtual BGSLocation* GetEditorLocation(void) const;
    virtual void FUN_1403edd80();
    virtual void FUN_1403ee040();
    virtual void FUN_1403ee070();
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual void FUN_1403ef150();
    virtual void FUN_140429ba0();
    virtual void FUN_1403f33f0();
    virtual void FUN_1403f3b80();
    virtual void FUN_1403f3bc0();
    virtual void FUN_1403f3ff0();
    virtual void FUN_14042ce50();
    virtual void FUN_1403f5240();
    virtual void FUN_1403f7400();
    virtual void FUN_14042a0b0();
    virtual void FUN_1403f7980();
    virtual void FUN_1403f79a0();
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual void FUN_1403f81c0();
    virtual void FUN_1403f81f0();
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue(void);
    virtual void FUN_1403f8480();
    virtual void FUN_1403f84e0();
    virtual void SetActorCause(ActorCause*);
    virtual void FUN_14047f740();
    virtual void FUN_14047faf0();
    virtual float GetActorHeightOrRefBound(void) const;
    virtual void FUN_1403f8760();
    virtual void FUN_1403f8790();
    virtual void SetStartingPosition(NiPoint3 const&);
    virtual void UpdateRefLight(float);
    virtual void FUN_1403f9830();
    virtual void FUN_1403faf60();
    virtual void FUN_1403faf70();
    virtual void FUN_1403fb0f0();
    virtual void FUN_1403fb0e0();
    virtual void FUN_1403fb720();
    virtual void SendContainerChangedEvent(TESObjectREFR const*, TESObjectREFR const*, TESBoundObject const*, int, unsigned int, unsigned short);
    virtual void FUN_1403fd140();
    virtual void RemoveAllObjectsWorn(void);
    virtual void PostRemoveWornObject(BGSObjectInstance const&, BGSEquipSlot const*);
    virtual void FUN_140400450();
    virtual void FUN_140400460();
    virtual void FUN_140400590();
    virtual void FUN_140401b90();
    virtual NiPoint3 GetLookingAtLocation(void) const;
    virtual MagicCaster* GetMagicCaster(int);
    virtual MagicTarget* GetMagicTarget(void);
    virtual void FUN_140402350();
    virtual void FUN_14042b6b0();
    virtual void FUN_14042f130();
    virtual void FUN_14042b280();
    virtual void FUN_14042b270();
    virtual void FUN_140402360();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok(void);
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData(void);
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone(void) const;
    virtual void FUN_140405c50();
    virtual NiAVObject* Get3D(void) const;
    virtual NiAVObject* Get3D(bool) const;
    void GetTransform(NiTransform& arTransform) const;
};

class NiExtraData
{
public:
    virtual ~NiExtraData();
    BSFixedString m_kName;       // 0x08
    NiExtraData* m_pkNext;       // 0x10
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAVObject : public NiObjectNET
{
};

namespace BSConnectPoint
{
    class Parents
    {
    public:
        virtual ~Parents();
    };
}

class BSConnectPointExtraData : public NiExtraData
{
public:
    BSConnectPoint::Parents ConnectPoints;   // 0x18
};

void FUN_140222060(BSConnectPoint::Parents* apParents, void* apVisitor);



namespace SplineUtils
{
    bool GetClosestConnectionType(TESObjectREFR* apRef, const NiPoint3& arContactPoint, unsigned int aPreviousLinkType, unsigned int& arLinkType, bool& arHasLinks);
}

// Stand-in for the closure of the connection visitor lambda (nine captures by reference).
// Q14: the closure of the original lambda sits 8-byte aligned in the frame; the explicit alignment keeps it there.
struct __declspec(align(8)) VisitClosure
{
    bool* pHasLinks;
    NiAVObject** pp3d;
    TESObjectREFR** ppRef;
    NiTransform* pTransf;
    const NiPoint3* pContact;
    float* pClosestDist;
    unsigned int* pPrevious;
    bool* pFound;
    unsigned int* pLinkType;
    void operator()(void* apParent) const {}
};

extern BSFixedString DAT_146542bc0;
extern unsigned int DAT_1458e0b48;      // guard of parentNameStr
extern BSFixedString DAT_1458e0b40;     // parentNameStr
extern void FUN_142b602c0();            // destructor of parentNameStr

bool SplineUtils::GetClosestConnectionType(TESObjectREFR* apRef, const NiPoint3& arContactPoint, unsigned int aPreviousLinkType, unsigned int& arLinkType, bool& arHasLinks)
{
    bool found = false;
    if (apRef)
    {
        NiAVObject* p3d = apRef->Get3D();
        if (p3d)
        {
            NiTransform transf;
            // Q14: the kit's NiTransform has no default constructor yet; the game's inline one sets the scale to 1.0f.
            transf.m_fScale = 1.0f;
            apRef->GetTransform(transf);
            float closestDist = 3.402823466e+38f;
            VisitClosure visit = { &arHasLinks, &p3d, &apRef, &transf, &arContactPoint, &closestDist, &aPreviousLinkType, &found, &arLinkType };
            const void* closest = NULL;
            if (apRef)
            {
                NiAVObject* node = apRef->Get3D();
                if (node)
                {
                    NiExtraData* extra = node->GetExtraData(DAT_146542bc0);
                    if (extra)
                    {
                        // Q14: the compiler's initialisation of the function-local static, written by hand.
                        unsigned int uiFlags = DAT_1458e0b48;
                        if ((uiFlags & 1) == 0)
                        {
                            uiFlags |= 1;
                            DAT_1458e0b48 = uiFlags;
                            new (&DAT_1458e0b40) BSFixedString("WorkshopConnectPoints");
                            atexit(FUN_142b602c0);
                        }
                        auto visitAll = [&](void* apParent) { const void* pkClosest = closest; visit(apParent); (void)pkClosest; };
                        FUN_140222060(&static_cast<BSConnectPointExtraData*>(extra)->ConnectPoints, &visitAll);
                    }
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_1402003e0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
