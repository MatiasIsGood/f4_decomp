// src/f4staging/f4blk_140c70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140c75940
namespace f4m_140c75940 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    bool LoadFormID(unsigned int& aiFormID);
    template <class T> bool LoadFormID(T*& form);
    template <class T> void LoadData(T* value, unsigned int size);
};
class TESForm;
class BGSArtObject;
extern void FUN_140d06e20(BGSLoadGameBuffer*, void*, unsigned int, unsigned int);
template <class T> inline void BGSLoadGameBuffer::LoadData(T* value, unsigned int size) {
    FUN_140d06e20(this, value, size, sizeof(T));
}
class BGSLoadGameSubBuffer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char subBufferData[8];
};

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
};
template <class T> inline bool BGSLoadGameBuffer::LoadFormID(T*& form) {
    unsigned int id = 0;
    bool result = LoadFormID(id);
    form = dynamic_cast<T*>(TESForm::GetFormByNumericID(id));
    return result;
}
class TESModel {
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual const char* GetModel();
};
class BGSArtObject : public TESForm {
public:
    char pad_0008[0x88 - 0x8];
    TESModel model;   // 0x88
};

class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual BGSArtObject* unresolved_vfunc_12();
};
class ReferenceEffect {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char pad_0008[0x30 - 0x8];
    ReferenceEffectController* pController;   // 0x30
    char pad_0038[0x48 - 0x38];
};

struct ModelEntry {
    char entryState[0x20];
    void* model;
};
struct ModelQueue {
    unsigned lock;
    ModelEntry *head, **tail;
};
extern void FUN_14000e6f0(void*, void*);
struct ReleaseQueue {
    ModelQueue buckets[512];
    volatile unsigned step;
    void PushAbsolute(ModelEntry* entry, unsigned n) {
        FUN_14000e6f0(&buckets[n % 512], entry);
    }
    void Push(ModelEntry* entry, unsigned delay) {
        PushAbsolute(entry, step + delay);
    }
};
struct ModelDatabase {
    char cacheAndStreamer[0x88700];
    ReleaseQueue queue;
};
extern ModelDatabase* DAT_1458cd0a0;
extern bool FUN_141b6e100(void*);

struct ModelHandle {
    ModelEntry* entry;
    ModelHandle() : entry(0) {}
    ~ModelHandle() {
        ModelEntry* current = entry;
        if (current) {
            ModelDatabase* db = DAT_1458cd0a0;
            if (FUN_141b6e100(current))
                db->queue.Push(current, 511);
        }
    }
};
struct ModelArgs {
    unsigned lod, priority;
    unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
        background : 1, postProcess : 1;
    ModelArgs() : lod(0), priority(0) {
        useLOD = 1;
        forceLoad = 0;
        loadTextures = 1;
        loadCollision = 1;
        background = 0;
        postProcess = 1;
    }
};
extern int FUN_141c8de20(const char* apNameText, void* arResult, void* arArgs, unsigned int auiPriority);

class ModelReferenceEffect : public ReferenceEffect {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad_0048[0xb0 - 0x48];
    BGSLoadGameSubBuffer LoadedDataSubBuffer;   // 0xb0
    BGSArtObject* pArtObject;   // 0xb8
    char pad_00c0[0xd0 - 0xc0];
    unsigned int uiFlags;   // 0xd0
    char pad_00d4[4];
};

// src: PC_PDB_2019 0x140c75940
void ModelReferenceEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    ReferenceEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(pArtObject);
    LoadedDataSubBuffer.LoadGame(apLoadGameBuffer);
    if (pController) {
        BGSArtObject* pArt = pController->unresolved_vfunc_12();
        if (pArt && pArt->model.GetModel()) {
            ModelHandle handle;
            ModelArgs args;
            FUN_141c8de20(pArt->model.GetModel(), &handle, &args, 1);
        }
    }
    apLoadGameBuffer->LoadData(&uiFlags, 4);
}
}   // namespace f4m_140c75940

// @f4 0x140c75c20
namespace f4m_140c75c20 {

class NiNode;
class TESRace;
class bhkWorld;
class BGSArtObject;
class BGSArtObjectCloneTask;
class TESObjectCELL;
class Actor;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* pObject = 0) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs) {
        if (m_pObject != rhs.m_pObject) {
            T* pOld = m_pObject;
            if (rhs.m_pObject) {
                rhs.m_pObject->IncRefCount();
            }
            m_pObject = rhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class NiObject : public NiRefObject {
public:
    virtual void* GetRTTI() const;          // +0x10 (slot 2)
    virtual void* IsNode_pad();             // +0x18 (slot 3)
    virtual NiNode* IsNode();       // +0x20 (slot 4)
};

class NiObjectNET : public NiObject {
public:
    unsigned char pad_0010[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* pParent;                        // +0x28
};

class NiNode : public NiAVObject {
public:
};

class BSXFlags {
public:
    unsigned char pad_0000[0x18];
    int m_uiFlags;                          // +0x18

    static BSXFlags* Find(NiObjectNET* pObject);
};

class bhkWorld {
public:
    static bool EnableCollision(NiAVObject* pObject, bool bEnable, bool bRecurse, bool bUpdate);
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    union {
        uint32_t uiFilter;
        struct {
            uint16_t usLayer;
            uint16_t usSystemGroup;
        };
    };
};

struct LOADED_REF_DATA {
    unsigned char pad_0000[0x20];
    uint16_t usFlags;                       // +0x20
};

class TESObjectREFR {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void Update3D(); // slot 160 (+0x500)
    virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168();
    virtual void v169(); virtual void v170(); virtual void v171(); virtual void v172();
    virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176();
    virtual void v177();
    virtual NiAVObject* Get3D(); // slot 178 (+0x590)

    void AddLight();

    unsigned char pad_0008[0xb0];
    TESObjectCELL* pParentCell;             // +0xb8
    unsigned char pad_00c0[0x30];
    LOADED_REF_DATA* pLoadedData;           // +0xf0
    unsigned char pad_00f8[0x18];
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;

    unsigned char pad_0110[0x308];
    TESRace* pRace;                         // +0x418
};

class ReferenceEffectController {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual NiAVObject* GetAttachRoot();    // slot 15 (+0x78)
};

class ReferenceEffect {
public:
    Actor* GetTargetActor();

    unsigned char pad_0000[0x30];
    ReferenceEffectController* pController; // +0x30
    unsigned char pad_0038[0x10];           // total 0x48
};

struct RefAttachTechniqueInput {
    void* pVftable;                         // +0x00 (0x68)
    NiPointer<NiNode> spAttachRoot;         // +0x08 (0x70)
    NiPointer<NiNode> spAttachedObject;     // +0x10 (0x78)
    unsigned char pad_0018[0x10];           // +0x18 (0x80..0x90)
    TESRace* pRace;                         // +0x28 (0x90)
    bhkWorld* pHavokWorld;                  // +0x30 (0x98)
    uint32_t uiCollisionGroup;              // +0x38 (0xa0)
    unsigned char pad_003c[0xc];            // total 0x48 (0x68..0xb0)
};

class BGSAttachTechniques {
public:
    static bool AttachItem(RefAttachTechniqueInput& rInput);
};

class ModelReferenceEffect : public ReferenceEffect {
protected:
    bool AttachHitEffectArt();

    unsigned char pad_0048[0x20];           // SimpleAnimationGraphManagerHolder + BSTEventSink (0x48..0x68)
    RefAttachTechniqueInput HitEffectArtData; // +0x68
    unsigned char pad_00b0[0x18];           // LoadedDataSubBuffer, pArtObject, spCloneTask
    NiPointer<NiAVObject> spArtObject3D;    // +0xc8
    unsigned int uiFlags;                   // +0xd0
};

// src: PC_PDB_2019 0x140c75c20
bool ModelReferenceEffect::AttachHitEffectArt() {
    // Q14: separate actor and result aggregates preserve register allocation at GetAttachRoot.
    struct ActorValue { Actor* value; };
    ActorValue actor;
    actor.value = GetTargetActor();
    NiAVObject* pAttachRoot = 0;
    if (pController) {
        pAttachRoot = pController->GetAttachRoot();
    }
    if (!pAttachRoot && actor.value) {
        pAttachRoot = actor.value->Get3D();
    }
    if (!pAttachRoot) {
        return false;
    }

    HitEffectArtData.pRace = actor.value ? actor.value->pRace : 0;
    NiNode* pChild = spArtObject3D->IsNode();
    if (pChild) {
        pChild->IncRefCount();
    }
    NiNode* pOldChild = HitEffectArtData.spAttachedObject.m_pObject;
    if (pOldChild != pChild) {
        if (pChild) {
            pChild->IncRefCount();
        }
        HitEffectArtData.spAttachedObject.m_pObject = pChild;
        if (pOldChild) {
            pOldChild->DecRefCount();
        }
    }
    if (pChild) {
        pChild->DecRefCount();
    }

    NiNode* pTargetNode = pAttachRoot->IsNode();
    if (!pTargetNode) {
        pTargetNode = pAttachRoot->pParent;
    }
    HitEffectArtData.spAttachRoot = NiPointer<NiNode>(pTargetNode);

    HitEffectArtData.pHavokWorld = (actor.value && actor.value->pParentCell) ? actor.value->pParentCell->GetHavokWorld() : 0;
    if (actor.value) {
        HitEffectArtData.uiCollisionGroup = actor.value->GetCollisionFilter().usSystemGroup;
    }

    // Q14: retain the attachment result through collision and lighting updates.
    struct ResultValue { bool value; };
    ResultValue attached;
    attached.value = BGSAttachTechniques::AttachItem(HitEffectArtData);
    if (HitEffectArtData.pHavokWorld) {
        bhkWorld::EnableCollision(HitEffectArtData.spAttachedObject, true, true, false);
    }

    if (!actor.value) {
        return attached.value;
    }
    {
        actor.value->Update3D();
        if (spArtObject3D) {
            BSXFlags* pFlags = BSXFlags::Find(spArtObject3D);
            if (pFlags ? (pFlags->m_uiFlags & 0x800) : 0) {
                if (actor.value->pLoadedData) {
                    actor.value->pLoadedData->usFlags |= 0x4000;
                }
                actor.value->AddLight();
            }
        }
    }

    return attached.value;
}



}   // namespace f4m_140c75c20
