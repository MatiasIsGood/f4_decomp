// src/f4staging/f4blk_140f60000_c_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <float.h>

// @f4 0x140f6c690
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140f6c690 {
#define NIPOINT3_SPECIAL_MEMBERS

enum TEMP_EFFECT_TYPE {};
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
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
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiAVObject;
class TESObjectCELL;
class BSTempEffect : public NiObject
{
public:
    virtual ~BSTempEffect();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject * Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * __formal);
    virtual bool GetStackableMatch(BSTempEffect * __formal) const;
    virtual void unresolved_vfunc_52();
    virtual bool GetStackable() const;
    virtual void Pop();
    virtual void Push();
    virtual void unresolved_vfunc_56();
protected:
    virtual void HandleDeferredDeleteImpl();
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

template<class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* p) {
        T* old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    void reset() {
        if (m_pObject) {
            NiPointer<T> previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    T* m_pObject;
};
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}
    unsigned iBits;
};
template<class T, class H> class BSPointerHandle : public H {};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    RefHandle GetHandle();
    void SetLocationOnReference(const NiPoint3&);
    void SetAngleOnReference(const NiPoint3&);
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class CFilter {
public:
    unsigned uiFilter;
    unsigned GetGroup() const { return uiFilter >> 16; }
};
class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
};
class NiAVObject : public NiObject {};
class NiNode : public NiAVObject {};
class BSPathingLocation { public: NiPoint3 Location; };
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float GetZAngle(const NiPoint3&, float) const;
    float GetZAngle() const { return GetZAngle(Location.Location, FLT_MAX); }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned GetType() const;
    volatile long refCount;
    unsigned char startData[0x48 - 12];
    BSPathingGoal Goal;
};
class PathingRequestFlyLand : public BSPathingRequest {
public:
    unsigned char flightData[0x160 - sizeof(BSPathingRequest)];
    RefHandle hLandingRef;
    NiPoint3 GroundLocation;
};
template<class T> struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && !_InterlockedDecrement(&object->refCount)) delete object;
    }
};
class BSTerrainEffect : public BSTempEffect {
public:
    BSTerrainEffect();
    virtual bool SetupTerrainEffect(const char*, RefHandle, unsigned);
    void SetFollowNode(NiAVObject*);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    unsigned char terrainData[0x88 - sizeof(BSTempEffect)];
    NiPointer<NiNode> spModel;
    unsigned char modelData[0x28];
};
class ProcessLists;
extern ProcessLists* DAT_1458cee98;
extern const char* DAT_14379b870;
extern bool FUN_140dae8e0(const Actor*, BSTSmartPointer<BSPathingRequest>&);
extern unsigned FUN_140795140();
extern bool FUN_1403f73d0(const TESObjectREFR*);
extern void FUN_1401547a0(TESForm*, unsigned short, bool);
extern BSFixedString* FUN_141b41d40(BSFixedString*, const char*);
extern void FUN_141b41e60(BSFixedString*);
extern void FUN_140f0d920(ProcessLists*, BSTempEffect*);
class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject*, const BSFixedString&, bool, bool);
};
template<class T, class Argument> class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
protected:
    virtual bool executeHandler(T&, const Argument&) = 0;
    unsigned int refCount;
};
class FlightCrashLandStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6c690
bool FlightCrashLandStartHandler::executeHandler(Actor& arActor, const BSFixedString&) {
    BSTSmartPointer<BSPathingRequest> sprequest;
    FUN_140dae8e0(&arActor, sprequest);
    if (sprequest.ptr && sprequest.ptr->GetType() == FUN_140795140()) {
        PathingRequestFlyLand* request = static_cast<PathingRequestFlyLand*>(sprequest.ptr);
        arActor.SetLocationOnReference(request->GroundLocation);
        arActor.SetAngleOnReference(NiPoint3(0, 0, request->Goal.GetZAngle()));
        const RefHandle landing = request->hLandingRef;
        NiPointer<TESObjectREFR> splandingRef;
        RefrHandles::GetSmartPointer(landing, splandingRef);
        if (splandingRef.m_pObject && FUN_1403f73d0(splandingRef.m_pObject))
            FUN_1401547a0(splandingRef.m_pObject, 0x10, true);
    }
    BSTerrainEffect* effect = new BSTerrainEffect;
    unsigned group = arActor.GetCollisionFilter().GetGroup();
    const char* fileName = DAT_14379b870;
    if (effect->SetupTerrainEffect(fileName, arActor.GetHandle(), group)) {
        NiPointer<NiAVObject> node;
        NiAVObject* model = effect->spModel.m_pObject;
        if (model) {
            BSFixedString name;
            node = BSUtilities::GetObjectByName(model, *FUN_141b41d40(&name, "dragonMoveBone"), true, true);
            FUN_141b41e60(&name);
            if (node.m_pObject) effect->SetFollowNode(node.m_pObject);
        }
        FUN_140f0d920(DAT_1458cee98, effect);
    } else {
        delete effect;
    }
    return true;
}
}   // namespace f4m_140f6c690
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
