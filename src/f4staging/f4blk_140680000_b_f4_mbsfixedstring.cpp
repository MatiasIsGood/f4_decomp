// src/f4staging/f4blk_140680000_b_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x14068b6e0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14068b6e0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESModel : public BaseFormComponent {
public:
    virtual const char *GetModel() const;
    BSFixedString cModel;
    char resources[32];
};
class TESModelTri : public TESModel {};
class TESTexture : public BaseFormComponent {
public:
    BSFixedString TextureName;
};
class BSLightingShaderProperty;
class BSShaderData {
public:
    void ApplyWetnessMaterialData(BSLightingShaderProperty *);
};
class BGSTextureSet {
public:
    enum TexType { Diffuse = 0 };
    TESTexture *GetTESTexture(TexType);
    char formAndBounds[0x78];
    BSFixedString cMaterialName;
    char texturesAndFiles[0xf0];
    BSShaderData MaterialData;
};
class TESFullName : public BaseFormComponent {
public:
    BSFixedString cFullName;
};
class BGSModelMaterialSwap : public TESModel {
public:
    char materialSwap[16];
};
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    char cFlags;
    int eType;
    char ExtraParts[24];
    BGSTextureSet *pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    char colorRaceAndConditions[24];
    BSFixedString cFormEditorID;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned>(cFlags) >> bit) & 1; }
};
struct FaceRelatedData {
    char faceData[0x60];
    BSFixedString WrinkleMapPath;
};
class TESRace : public TESForm {
public:
    char raceData[0x678];
    FaceRelatedData *pFaceRelatedData[2];
};
struct HeadRelatedData {
    void *pHairColor;
    void *pFacialHairColor;
    BGSTextureSet *pFaceDetails;
};
enum SEX : int;
class TESActorBase : public TESForm {
public:
    SEX GetSex() const;
};
class TESNPC : public TESActorBase {
public:
    BGSTextureSet *GetBodyTextureSet() const;
    char actorData[0x198];
    TESRace *race;
    char npcData[0x88];
    HeadRelatedData *headRelatedData;
    BGSTextureSet *GetFaceDetails() const { return headRelatedData ? headRelatedData->pFaceDetails : 0; }
};
extern int BSsprintf(char *, size_t, const char *, ...);
class NiObject : public NiRefObject {
public:
    virtual const void *GetRTTI() const;
    NiObject *Clone();
};
class NiExtraData;
class NiObjectNET : public NiObject {
public:
    NiExtraData *GetExtraData(const BSFixedString &) const;
    bool AddExtraData(NiExtraData *);
};
class NiAVObject : public NiObjectNET {};
namespace BSClothUtils {
void CacheCurrentAVObjectName(NiAVObject &);
};
template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    void Release(T *p) {
        if (p)
            p->DecRefCount();
    }
    void Acquire(T *p) {
        if (p)
            p->IncRefCount();
    }
    T *operator->() const { return m_pObject; }
    operator T *() const { return m_pObject; }
    ~NiPointer() { Release(m_pObject); }
    NiPointer &operator=(T *rhs) {
        if (m_pObject != rhs) {
            T *old = m_pObject;
            Acquire(rhs);
            m_pObject = rhs;
            Release(old);
        }
        return *this;
    }
};
class BSTriShape : public NiAVObject {
public:
    // The two segment accessors follow the inherited virtual slots.
    virtual void ObjectSlot3();
    virtual void ObjectSlot4();
    virtual void ObjectSlot5();
    virtual void ObjectSlot6();
    virtual void ObjectSlot7();
    virtual void ObjectSlot8();
    virtual void ObjectSlot9();
    virtual void ObjectSlot10();
    virtual void ObjectSlot11();
    virtual void ObjectSlot12();
    virtual void ObjectSlot13();
    virtual void ObjectSlot14();
    virtual void ObjectSlot15();
    virtual void ObjectSlot16();
    virtual void ObjectSlot17();
    virtual void ObjectSlot18();
    virtual void ObjectSlot19();
    virtual void ObjectSlot20();
    virtual void ObjectSlot21();
    virtual void ObjectSlot22();
    virtual void ObjectSlot23();
    virtual void ObjectSlot24();
    virtual void ObjectSlot25();
    virtual void ObjectSlot26();
    virtual void ObjectSlot27();
    virtual void ObjectSlot28();
    virtual void ObjectSlot29();
    virtual void ObjectSlot30();
    virtual void ObjectSlot31();
    virtual void ObjectSlot32();
    virtual void ObjectSlot33();
    virtual void ObjectSlot34();
    virtual void ObjectSlot35();
    virtual void ObjectSlot36();
    virtual void ObjectSlot37();
    virtual void ObjectSlot38();
    virtual void ObjectSlot39();
    virtual void ObjectSlot40();
    virtual void ObjectSlot41();
    virtual void ObjectSlot42();
    virtual void ObjectSlot43();
    virtual void ObjectSlot44();
    virtual void ObjectSlot45();
    virtual void ObjectSlot46();
    virtual void ObjectSlot47();
    virtual void ObjectSlot48();
    virtual void ObjectSlot49();
    virtual void ObjectSlot50();
    virtual void ObjectSlot51();
    virtual void ObjectSlot52();
    virtual void ObjectSlot53();
    virtual void ObjectSlot54();
    virtual void ObjectSlot55();
    virtual void ObjectSlot56();
    virtual void ObjectSlot57();
    virtual void ObjectSlot58();
    virtual NiObject *GetSegmentData();
    virtual void SetSegmentData(NiObject *);
    char geometry[0x128];
    BSLightingShaderProperty *shaderProperty;
};
class NiTexture : public NiObject {};
class BSLightingShaderProperty : public NiObject {
public:
    void SetDiffuseTexture(NiTexture *);
};
class BSFaceGenNiNode;
struct NodeMethods {
    void *nodeMethods[58];
    void (*AttachChild)(BSFaceGenNiNode *, BSTriShape *, bool);
};
class BSFaceGenNiNode {
public:
    NodeMethods *methods;
};
class BSFaceGenModelMeshData {
public:
    unsigned refCount;
    NiObjectNET *spModelRoot;
};
class BSFaceGenModel : public NiRefObject {
public:
    BSFaceGenModelMeshData *spMeshData;
    bool ApplyMorphToNewMesh(const BSFixedString &, TESModelTri *, NiPointer<BSTriShape> &, float);
};
class BSFaceGenManager {
public:
    void GetFaceGenModel(const char *, const char *, NiPointer<BSFaceGenModel> &, bool, bool, bool, const char *);
};
extern BSFaceGenManager *DAT_1458d0880;
extern BSFixedString DAT_146544208;
extern const char DAT_146721908[];
class TES {
public:
    void CreateTextureImage(const char *, NiPointer<NiTexture> &, bool, bool, bool);
};
extern TES *DAT_145aa4288;
// The call passes the editor ID directly to the rvalue overload.
extern void FUN_141b97810(NiObjectNET *, BSFixedString &&);

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x14068b6e0
void PrepareHeadPart(BSFaceGenNiNode *apFaceNode, BGSHeadPart *apHeadPart, const TESNPC *apNPC, bool abChargen) {
    NiPointer<BSFaceGenModel> pmodelFG;
    NiPointer<NiTexture> sptexBase;
    NiPointer<BSTriShape> spshape;
    if (apHeadPart && apHeadPart->cModel.QLength() && apHeadPart->GetModel()) {
        TESModel &model = *apHeadPart;
        const char *wrinkle;
        bool face = apHeadPart->eType == 1;
        if (face) {
            TESRace *race = apNPC->race;
            FaceRelatedData *data = race->pFaceRelatedData[apNPC->GetSex()];
            if (data)
                wrinkle = data->WrinkleMapPath.QString();
            else
                wrinkle = 0;
        } else
            wrinkle = 0;
        if (abChargen) {
            TESModelTri *tri = &apHeadPart->MorphsA[1];
            const char *chargen = apHeadPart->ChargenModel.GetModel();
            BSFaceGenManager *manager = DAT_1458d0880;
            manager->GetFaceGenModel(chargen, tri->GetModel(), pmodelFG, true, false, face, wrinkle);
        }
        if (!pmodelFG) {
            BSFaceGenManager *manager = DAT_1458d0880;
            manager->GetFaceGenModel(model.GetModel(), apHeadPart->MorphsA[1].GetModel(), pmodelFG, true, false,
                                     face, wrinkle);
        }
        if (pmodelFG) {
            char sgenderMorphName[4096];
            TESRace *race = apNPC->race;
            const char *gender = apNPC->GetSex() == 0 ? "Male" : "Female";
            BSsprintf(sgenderMorphName, sizeof(sgenderMorphName), "%s%s", race->GetFormEditorID(), gender);
            BSFixedString strgenderMorph(sgenderMorphName);
            pmodelFG->ApplyMorphToNewMesh(strgenderMorph, &apHeadPart->MorphsA[2], spshape, 1.0f);
        }
        if (spshape) {
            NiObject *segment = spshape->GetSegmentData();
            if (segment) {
                spshape->SetSegmentData(segment->Clone());
            }
            BSFaceGenModelMeshData *data = pmodelFG->spMeshData;
            if (data && data->spModelRoot) {
                NiExtraData *extra = data->spModelRoot->GetExtraData(DAT_146544208);
                if (extra) {
                    BSClothUtils::CacheCurrentAVObjectName(*spshape);
                    spshape->AddExtraData(extra);
                }
            }
            FUN_141b97810(spshape, static_cast<BSFixedString &&>(apHeadPart->cFormEditorID));
            BSLightingShaderProperty *prop = spshape->shaderProperty;
            if (prop && prop->GetRTTI() == DAT_146721908) {
                BGSTextureSet *set = 0;
                TESTexture *tex = 0;
                if (apHeadPart->eType == 1 && apNPC) {
                    set = apNPC->GetFaceDetails();
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (apHeadPart->HasFlag(5) && apNPC) {
                    set = apNPC->GetBodyTextureSet();
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (!set || !tex) {
                    set = apHeadPart->pTextureSet;
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (set) {
                    if (tex && tex->TextureName.QLength()) {
                        const char *name = tex->TextureName.QString();
                        DAT_145aa4288->CreateTextureImage(name, sptexBase, false, false, true);
                        if (sptexBase)
                            prop->SetDiffuseTexture(sptexBase);
                    }
                    if (set->cMaterialName.QLength())
                        set->MaterialData.ApplyWetnessMaterialData(prop);
                }
            }
            apFaceNode->methods->AttachChild(apFaceNode, spshape, true);
            pmodelFG = 0;
            sptexBase = 0;
            spshape = 0;
        }
    }
}
} // namespace BSFaceGenUtils
}   // namespace f4m_14068b6e0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
