#define NIPOINT4_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "Actor.h"
#include "NiTransform.h"

class NiAVObject;
class PlayerCharacter;
enum BIPED_OBJECT : int
{
    BIPED_OBJECT_QUIVER = 40
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct ReferenceSlots
{
    void* formAndSceneMethods[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

extern void FUN_1401952f0(void* self);
extern void FUN_140195230(void* self);
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;
struct CloneMap
{
    unsigned pad0;
    unsigned size;
    unsigned free;
    unsigned good;
    void* sentinel;
    void* allocator;
    void* entries;
    CloneMap() : size(0), free(0), good(0), sentinel(&DAT_1436d8ca8), entries(0) {}
    ~CloneMap() { FUN_140195230(this); }
};
struct ProcessedMap
{
    unsigned pad0;
    unsigned size;
    unsigned free;
    unsigned good;
    void* sentinel;
    void* allocator;
    void* entries;
    ProcessedMap() : size(0), free(0), good(0), sentinel(&DAT_1436d8cac), entries(0) {}
    ~ProcessedMap() { FUN_1401952f0(this); }
};
class NiCloningProcess
{
  public:
    void* pad;
    CloneMap cloneMap;
    void* pad2;
    ProcessedMap processMap;
    unsigned copyType;
    unsigned char appendChar;
    NiPoint3 scale;
    NiCloningProcess() : copyType(DAT_145c08ea0), appendChar(DAT_1438488fc)
    {
        scale.x = scale.y = scale.z = 1.0f;
    }
};

class BGSModelMaterialSwap;
class BGSMaterialSwap;
class BGSObjectInstanceExtra;
class TESModel : public BaseFormComponent
{
  public:
    virtual const char* GetModel() const;
    virtual void SetModel(const char*);
    virtual BGSModelMaterialSwap* GetMaterialSwap();
};
class TBO_InstanceData : public BSIntrusiveRefCounted
{
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance
{
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data)
        {
            if (!data->DecRef())
                delete data;
        }
    }
};
static inline void SetTransform(NiTransform& dest, const NiTransform& src)
{
    for (unsigned i = 0; i < 3; ++i)
    {
        const NiPoint4& row = src.m_Rotate.m_pEntry[i];
        dest.m_Rotate.m_pEntry[i] = row;
    }
    dest.m_Translate.x = src.m_Translate.x;
    dest.m_Translate.y = src.m_Translate.y;
    dest.m_Translate.z = src.m_Translate.z;
    dest.m_fScale = src.m_fScale;
}
class NiNode;
class BSFadeNode;
class NiAVObject : public NiRefObject
{
  public:
    virtual void GetRTTI() const;
    virtual void* IsKindOf();
    virtual NiNode* AsNode();
    virtual void* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    char netFields[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    char worldBounds[0x108 - 0x70];
    unsigned __int64 m_uFlags;
};
class NiNode : public NiAVObject
{
};
class BSFadeNode : public NiNode
{
};
struct NodeMethods
{
    void* nodeOps[58];
    void (*AttachChild)(NiNode*, NiAVObject*, bool);
};
struct HandleEntry
{
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];
template <class T>
static __forceinline bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                          NiPointer<T>& out)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        out = static_cast<T*>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (static_cast<unsigned>(out->m_uiRefCount) >> 11) != index)
        {
            handle.iBits = 0;
            out = static_cast<T*>(0);
        }
    }
    else
        out = static_cast<T*>(0);
    return out != 0;
}

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle& handle, NiPointer<TESObjectREFR>& out)
{
    return GetSmartPointer(handle, out);
}
extern PlayerCharacter* DAT_145aa4388;
extern const NiTransform DAT_145c08db0;
class BipedAnim;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;
struct BIPOBJECT
{
    BGSObjectInstance Parent;
    void *pModExtra, *pArmorAddon, *pPart, *pSkinTexture, *spPartClone;
    void *HandleList, *spObjectGraphManager, *spHitEffect;
    bool bSkinned;
};
class BipedAnim : public BSIntrusiveRefCounted
{
  public:
    NiNode* pRoot;
    BIPOBJECT object[44], bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hActorRef;
    static NiAVObject* LoadAndAttachAddOn(TESModel*, BIPED_OBJECT, TESObjectREFR*, BipedPointer&,
                                          NiAVObject*);
};
struct Entry
{
    char resourceState[32];
    NiPointer<NiNode> node;
};
struct EntryQueue
{
    void* links[3];
};
// The queue accepts the same entry pointer that the release test receives.
extern void FUN_14000e6f0(EntryQueue*, Entry*);
struct ModelDB
{
    char resources[0x88700];
    struct Queue
    {
        EntryQueue Buckets[512];
        volatile unsigned uiStep;
        void PushAbsolute(Entry* entry, unsigned step) { FUN_14000e6f0(&Buckets[step % 512], entry); }
        void Push(Entry* entry, unsigned delay) { PushAbsolute(entry, uiStep + delay); }
    } ReleaseQueue;
};
extern ModelDB* DAT_1458cd0a0;
// The release test takes the entry without a base adjustment.
extern bool FUN_141b6e100(Entry*);
struct ModelHandle
{
    Entry* entry;
    ModelHandle() : entry(0) {}
    ~ModelHandle()
    {
        if (entry)
        {
            Entry* released = entry;
            ModelDB* db = DAT_1458cd0a0;
            if (FUN_141b6e100(released))
                db->ReleaseQueue.Push(released, 511);
        }
    }
};
struct ModelArgs
{
    int lod;
    unsigned loadLevel;
    unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
        createFadeNode : 1, loadTextures : 1;
    ModelArgs(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
              bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
        : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
          useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade),
          loadTextures(aTextures)
    {
    }
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext
{
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
// The load checks the 32-bit error code for zero and passes the handle and arguments by address.
extern int FUN_141c8df60(const char*, ModelHandle&, const ModelArgs&);
// The list takes the address of the existing handle without making a copy.
extern void FUN_1401c81a0(void*, const ModelHandle&);
// The controller check and clone operate on the same node without a base adjustment.
extern bool FUN_141c944d0(NiNode*);
extern NiNode* FUN_141b94be0(NiNode*, NiCloningProcess&);
extern bool FUN_140ea0ca0(PlayerCharacter*, const BipedPointer&);
// The attachment call passes the address of the part's handle list or null.
extern const BGSObjectInstanceExtra* FUN_1401c4cd0(BIPED_OBJECT, Actor&, NiNode*, const ModelArgs&, bool,
                                                   const BGSObjectInstance&, void*);
extern void FUN_1401bd8b0(BIPOBJECT*, const BGSObjectInstanceExtra*);
// The last argument is a null task pointer.
extern void FUN_140053080(NiAVObject*, const BGSModelMaterialSwap*, const BGSMaterialSwap*,
                          const TBO_InstanceData*, void*);
extern void FUN_1401c2420(NiNode*, NiNode*, BIPED_OBJECT, TESObjectREFR*, BipedPointer&);
extern bool FUN_1403f62f0(NiNode*, bool);
// The fade update passes the LOD enum as a 32-bit integer.
extern void FUN_1427d1d40(BSFadeNode*, int);
extern void FUN_1401c26e0(NiNode*, NiNode*, NiNode*, BipedPointer&, BIPED_OBJECT);

// src: PC_PDB_2019 0x1401c1e60
NiAVObject* BipedAnim::LoadAndAttachAddOn(TESModel* apModel, BIPED_OBJECT aeAttachmentType,
                                          TESObjectREFR* apRequester, BipedPointer& apBiped,
                                          NiAVObject* apObj3D)
{
    MemoryContext context;
    if (!apModel || !apRequester)
        return 0;
    const char* path = apModel->GetModel();
    if (!path || !*path)
        return 0;
    if (!apObj3D)
        apObj3D = (*reinterpret_cast<const ReferenceSlots* const*>(apRequester))->Get3D(apRequester);
    if (!apObj3D)
        return 0;
    NiNode* root = static_cast<NiNode*>(apObj3D);
    NiNode* result = 0;
    NiPointer<NiNode> source;
    BIPOBJECT* part =
        apBiped.pPtr ? (aeAttachmentType != -1 ? &apBiped.pPtr->object[aeAttachmentType] : 0) : 0;
    BGSObjectInstance instance(part ? BGSObjectInstance(part->Parent) : BGSObjectInstance(0, 0));
    ModelArgs argstype(3, 0, true, false, true, true, instance.pObject && instance.pObject->cFormType == 0x2b,
                       true);
    ModelHandle handle;
    if (!FUN_141c8df60(path, handle, argstype))
    {
        NiCloningProcess cloneData;
        source = handle.entry->node;
        if (part)
            FUN_1401c81a0(&part->HandleList, handle);
        NiPointer<NiNode> clone;
        if (!FUN_141c944d0(source))
            clone = FUN_141b94be0(source, cloneData);
        result = clone;
        NiPointer<TESObjectREFR> spactorRef;
        FUN_14000ab60(apBiped.pPtr->hActorRef, spactorRef);
        TESObjectREFR* ref = spactorRef;
        if (ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0)
        {
            Actor* actor = ref && ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
            const BGSObjectInstanceExtra* extra =
                FUN_1401c4cd0(aeAttachmentType, *actor, clone, argstype,
                              FUN_140ea0ca0(DAT_145aa4388, apBiped), instance, part ? &part->HandleList : 0);
            if (part)
                FUN_1401bd8b0(part, extra);
        }
        const BGSModelMaterialSwap* swap = apModel->GetMaterialSwap();
        FUN_140053080(clone, swap, 0, part ? part->Parent.spInstanceData : 0, 0);
        FUN_1401c2420(source, clone, aeAttachmentType, apRequester, apBiped);
        FUN_1403f62f0(clone, false);
        if (clone)
        {
            BSFadeNode* fade = clone->AsFadeNode();
            if (fade)
                FUN_1427d1d40(fade, 7);
            SetTransform(clone->m_kLocal, DAT_145c08db0);
            FUN_1401c26e0(root, clone, source, apBiped, aeAttachmentType);
            if (clone->AsNode() && !clone->m_pkParent)
                (*reinterpret_cast<NodeMethods**>(root))->AttachChild(root, clone, true);
            if (static_cast<unsigned char>(root->m_uFlags >> 14) & 1)
            {
                BSFadeNode* parentFade = root->AsFadeNode();
                if (parentFade)
                    parentFade->m_uFlags |= 0x20000000;
            }
        }
    }
    return result;
}
