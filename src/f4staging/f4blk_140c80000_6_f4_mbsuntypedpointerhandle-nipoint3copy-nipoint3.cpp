// src/f4staging/f4blk_140c80000_6_f4_mbsuntypedpointerhandle-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTEventSink.h"
#include <intrin.h>

// @f4 0x140c86370
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140c86370 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140c86370 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class HandleManager;

struct BSAnimationGraphEvent;
class BGSLoadGameBuffer;
class BSDynamicTriShape;
enum BSEventNotifyControl;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTempEffect;
class BSTriShape;
class BSAnimationGraphManager;
class BShkbAnimationGraph;
class NiAVObject;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
enum TEMP_EFFECT_TYPE;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
template <class T0> class BSTEventSource;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template, member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own
// copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (class template, ObjectType, static GetSmartPointer with its parameters, both overloads);
// GetSmartPointer as the engine's header defines it, with the body of the game's own copy of this instance
// (0x140023740): the handle's entry gives the object, kept only while the entry is in use, of the handle's age,
// and still names that entry
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template, base over its interface, the constructors from a handle and from a const handle and
// their parameter name)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> > hHandle = ahHandle;
        TInterface::GetSmartPointer(hHandle, *this);
    }
};

// src: PDB 1.10.155 (bases over the shared header types; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (base, the virtual destructor and slots, ExpandBuffer, SaveDataEndian, SaveFormID and their parameters, the
// SaveData overloads with their bodies as the game's own copies of them have them, members at their offsets, the size, 0x18)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void ExpandBuffer(unsigned int auiMinSize);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
        {
            bool bValue = *apData;
            unsigned int uiNewPosition = iBufferPosition + auiSize;
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<bool*>(Buffer.pBuffer + iBufferPosition) = bValue;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
        }
    }

    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (member, the size, 0x10)
struct BGSSaveLoadFormHeader
{
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (base, the virtual slots, members at their offsets, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// src: PDB 1.10.155 (member at its offset, the size, 0x4)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

class MagicTarget;

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 26, parameter names, static member, the size, 0x98; untouched
// ranges are gaps named by their offset)
class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* apCaster, MagicTarget* apTarget);
    virtual void OnAdd(MagicTarget*);
    virtual void OnRemove();
    virtual TESObjectREFR* GetVisualsTarget() const;
    virtual void Update(float);
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3&);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual int Compare(ActiveEffect* apCompare);
    virtual void HandleEvent(const BSFixedString&);
    virtual void SwitchAttachedRoot(NiNode*, NiNode*);
    virtual void HandleQueuedStart();
    virtual bool ShouldDispelOnDeath() const;
    virtual bool GetAllowMultipleCastingSourceStacking() const;
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual bool CanFinish() const;
    virtual bool CheckCustomSkillUseConditions() const;
    virtual float GetCustomSkillUseMagnitudeMultiplier(float) const;

    static const unsigned int uiTypeID;

    unsigned char unknown00c[0x8c];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 2 to 39 (overload groups in descending slot order), static member, the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57, parameter names, static members, the size, 0x30, gaps named by their offset)
class BSTempEffect : public NiObject
{
public:
    virtual ~BSTempEffect();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer*);
    virtual bool IsInterfaceEffect() const;
    virtual void SetInterfaceEffect(bool);
    virtual bool GetStackable() const;
    virtual bool GetStackableMatch(BSTempEffect*) const;
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();

    static const NiRTTI ms_RTTI;
    static unsigned int uiNextID;

    unsigned char unknown010[0x20];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 58 to 67, static members, the size, 0x48, gaps named by their offset)
class ReferenceEffect : public BSTempEffect
{
public:
    virtual ~ReferenceEffect();
    virtual bool Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell(NiAVObject* apRoot);
    virtual void UpdatePosition();
    virtual NiAVObject* GetAttachRoot();
    virtual bool GetAttached() const;
    virtual void DetachImpl();

    static const NiRTTI ms_RTTI;
    static bool bUpdating;

    unsigned char unknown030[0x18];
};

// src: PDB 1.10.155 (base, the destructor, virtual slot 26, the overrides declared, the size, 0x18, gaps named by their offset)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual void BackgroundTaskFinishedLoading();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);

    unsigned char unknown008[0x10];
};

// src: PDB 1.10.155 (bases, the destructor, the override declared, static member, the size, 0xa0, gaps named by their offset)
class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~SummonPlacementEffect();
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEventC, BSTEventSource<BSAnimationGraphEvent>*);

    static const NiRTTI ms_RTTI;

    unsigned char unknown068[0x38];
};

// src: PDB 1.10.155 (base, the destructor, the overrides declared, members at their offsets, the size, 0xc8)
class SummonCreatureEffect : public ActiveEffect
{
public:
    virtual ~SummonCreatureEffect();
    virtual void Update(float);
    virtual void SetLocation(const NiPoint3&);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void HandleEvent(const BSFixedString&);
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual float GetCustomSkillUseMagnitudeMultiplier(float) const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QSummonedCreature() const;

    NiPoint3 AppearLocation;                                          // 98
    NiPoint3 AppearRotation;                                          // a4
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSummonedCreature;  // b0
    NiPointer<SummonPlacementEffect> spSummonVisual;                  // b8
    bool bPlacement;                                                  // c0
    bool bSummonStarted;                                              // c1
    bool bSummonVisualPlaced;                                         // c2
};

// src: PC_PDB_2019 0x140c86370
void SummonCreatureEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ActiveEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&bPlacement, sizeof(bPlacement), 0);
    apSaveGameBuffer->SaveData(&bSummonStarted, sizeof(bSummonStarted), 0);
    apSaveGameBuffer->SaveData(&bSummonVisualPlaced, sizeof(bSummonVisualPlaced), 0);
    apSaveGameBuffer->SaveData(&AppearLocation, sizeof(AppearLocation), 0);
    apSaveGameBuffer->SaveData(&AppearRotation, sizeof(AppearRotation), 0);
    apSaveGameBuffer->SaveFormID(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >(hSummonedCreature), 0);
    bool bvisualExists = spSummonVisual != 0;
    apSaveGameBuffer->SaveData(&bvisualExists, sizeof(bvisualExists), 0);
    if (spSummonVisual)
        spSummonVisual->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140c86370
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
