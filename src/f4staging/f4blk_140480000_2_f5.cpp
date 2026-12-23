// src/f4staging/f4blk_140480000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"

// @f4 0x1404824f0
namespace f4m_1404824f0 {
// src: PC_PDB_2019 0x1404824f0

template<class T> class NiPointer
{
public:
    NiPointer(T* p = nullptr) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* p)
    {
        if (m_pObject != p) {
            T* pOld = m_pObject;
            if (p) p->IncRefCount();
            m_pObject = p;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};


struct NiMatrixRow
{
    NiMatrixRow& operator=(const NiMatrixRow& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
    float x, y, z, w;
};
class NiMatrix3 { public: NiMatrixRow m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

class NiNode;
class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x18];
    NiNode* m_pkParent;          // 28
    NiTransform m_kLocal;        // 30
    unsigned char pad70[0x98];
    unsigned __int64 m_uFlags;   // 108
};

class NiNode : public NiAVObject
{
public:
    virtual void N002();
    virtual void N003();
    virtual void N004();
    virtual void N005();
    virtual void N006();
    virtual void N007();
    virtual void N008();
    virtual void N009();
    virtual void N010();
    virtual void N011();
    virtual void N012();
    virtual void N013();
    virtual void N014();
    virtual void N015();
    virtual void N016();
    virtual void N017();
    virtual void N018();
    virtual void N019();
    virtual void N020();
    virtual void N021();
    virtual void N022();
    virtual void N023();
    virtual void N024();
    virtual void N025();
    virtual void N026();
    virtual void N027();
    virtual void N028();
    virtual void N029();
    virtual void N030();
    virtual void N031();
    virtual void N032();
    virtual void N033();
    virtual void N034();
    virtual void N035();
    virtual void N036();
    virtual void N037();
    virtual void N038();
    virtual void N039();
    virtual void N040();
    virtual void N041();
    virtual void N042();
    virtual void N043();
    virtual void N044();
    virtual void N045();
    virtual void N046();
    virtual void N047();
    virtual void N048();
    virtual void N049();
    virtual void N050();
    virtual void N051();
    virtual void N052();
    virtual void N053();
    virtual void N054();
    virtual void N055();
    virtual void N056();
    virtual void N057();
    virtual void N058();
    virtual void N059();
    virtual void N060();
    virtual void DetachChild(NiAVObject* pkChild);  // 0x1e8
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* pkObject);
};

class TESObjectREFR;
class TESObjectCELL
{
public:
    void AttachReference3D(TESObjectREFR* pRef, bool a, bool b);
};
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* pCell, bool b);
};
extern TES* DAT_145aa4288;
extern bool DAT_1436d9990;

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& rspRef) const;
};

struct LOADED_REF_DATA
{
    unsigned char pad00[0x20];
    unsigned short usFlags;  // 20
};

class TESForm
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual NiAVObject* Get3D() const;  // 0x460
    unsigned char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void DetachFromParentRef3D();
    NiMatrix3& GetOrientation(NiMatrix3& kRot) const;
    float GetScale() const;
    void RegisterWithPrecomputedVisibility() const;

    unsigned char pad30[0x88];
    TESObjectCELL* pParentCell;      // b8
    NiPoint3 kAngle;                 // c0
    float padcc;
    NiPoint3 kLocation;              // d0
    unsigned char paddc[0x14];
    LOADED_REF_DATA* pLoadedData;    // f0
    void* pInventoryList;            // f8
    ExtraDataList* pExtraList;       // 100
};

void FUN_1404843d0(TESObjectREFR& rRef);  // (anonymous)::RemoveAttachedRefController

void TESObjectREFR::DetachFromParentRef3D()
{
    if (DAT_1436d9990) {
        FUN_1404843d0(*this);
    } else {
        NiPointer<TESObjectREFR> spAttachRef;
        pExtraList->GetAttachRef(spAttachRef);
        NiPointer<NiAVObject> sp3D = Get3D();
        if (spAttachRef && spAttachRef->Get3D() && sp3D) {
            NiPointer<BSFadeNode> spFadeNode = BSFadeNode::FindParentFadeNode(spAttachRef->Get3D());
            while (spFadeNode) {
                spFadeNode->m_uFlags &= ~0x40000000ull;
                spFadeNode = BSFadeNode::FindParentFadeNode(spFadeNode->m_pkParent);
            }
            NiPointer<NiNode> spParent = sp3D->m_pkParent;
            if (spParent) {
                spParent->DetachChild(sp3D);
            }
            NiMatrix3 kRot;
            GetOrientation(kRot);
            sp3D->m_kLocal.m_Rotate = kRot;
            sp3D->m_kLocal.m_Translate = kLocation;
            sp3D->m_kLocal.m_fScale = fabsf(GetScale());
            if (pParentCell && DAT_145aa4288->IsCellLoaded(pParentCell, false)) {
                pParentCell->AttachReference3D(this, false, false);
            }
            if (pLoadedData) {
                pLoadedData->usFlags &= ~0x2000;
            }
            RegisterWithPrecomputedVisibility();
        }
    }
}
}   // namespace f4m_1404824f0
