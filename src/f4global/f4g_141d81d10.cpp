#include "f4_common.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include "NiPoint3.h"
#include "NiTransform.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>


// src: PDB 1.10.155
class NiUpdateData;
// src: PDB 1.10.155
class bhkWorld;
// src: PDB 1.10.155
// src: PDB 1.10.155
class bhkNPCollisionObjectBase;
// src: PDB 1.10.155
class bhkNPCollisionObject;

// src: PDB 1.10.155
template <class T, class Owner>
struct NiTFlags {
	T Flags;
};

// src: PDB 1.10.155
template <class T>
struct NiPointer {
	T* m_pObject;
};


// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiBound;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);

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

// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155
class NiCollisionObject {
public:
	virtual void UpdateWorldData(NiUpdateData& updateData) = 0;
	unsigned char unknown008[8];
	NiAVObject* m_pkSceneObject;
};

// src: PDB 1.10.155
class bhkNPCollisionObjectBase : public NiCollisionObject {
protected:
	void SetSceneGraphTransformAndNotify(const NiTransform& kTransf);

public:
	NiTFlags<unsigned short, bhkNPCollisionObjectBase> m_uFlags;
};

// src: PDB 1.10.155
class bhkPhysicsSystem {
public:
	const bhkWorld* getBhkWorld() const;

	unsigned char unknown000[0x10];
	void* spSystemData;
	void* spSystemInstance;
	bool ActivateOnAdd;
};

// src: PDB 1.10.155
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
	bool IsBodyStaticOrKeyframed() const;

	NiPointer<bhkPhysicsSystem> spSystem;
	unsigned int uiSystemBodyIdx;
};

// src: PDB 1.10.155
class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {
public:
	NiPointer<bhkNPCollisionObject> spCollisionObject;
	unsigned char unknown028[8];
	__declspec(align(16)) NiTransform OffsetTransf;
	virtual void UpdateWorldData(NiUpdateData& __formal);
};

namespace DirectX {
// src: PC_PDB_2019 (the name the shared map gives this address)
	extern const XMVECTORI32 g_XMMask3;
// src: PC_PDB_2019 (the name the shared map gives this address)
	extern const XMVECTORI32 g_XMMaskW;
}

extern "C" {
	// bhkWorld::fPhysicsUpdateRemainderS (src: PDB 1.10.155): the shared map does not name this address
	extern float DAT_146542c24;
	// vHk2BSScaleSC (src: PDB 1.10.155): the shared map does not name this address
	extern __m128 DAT_146543d50;

	// hknpWorld::predictBodyTransform
	void FUN_1414beb80(void*, int, float, hkTransformf*);
	// bhkPhysicsSystem::GetBodyId
	unsigned int* FUN_141d83d10(bhkPhysicsSystem*, unsigned int*, unsigned int);
	// bhkPhysicsSystem::getWorld
	void* FUN_141d83de0(bhkPhysicsSystem*);
}

// src: PC_PDB_2019 0x141d81d10
void bhkNPCollisionProxyObject::UpdateWorldData(NiUpdateData& __formal)
{
	unsigned int flags; // Q14: the collision object's flag word, kept for the bytes (403 B with it, 398 B without; the PDB lists no such local)
	bhkNPCollisionObject* flaggedObject;

	bhkNPCollisionObject* collisionObject = spCollisionObject.m_pObject;
	bhkPhysicsSystem* physicsSystem = collisionObject->spSystem.m_pObject;
	if (physicsSystem == nullptr || physicsSystem->spSystemInstance == nullptr ||
		collisionObject->IsBodyStaticOrKeyframed() ||
		((flaggedObject = spCollisionObject.m_pObject),
			(flags = flaggedObject->m_uFlags.Flags),
			(static_cast<unsigned char>(flags >> 6) & 1) != 0)) {
		if (m_pkSceneObject != nullptr) {
			return m_pkSceneObject->UpdateWorldData(nullptr);
		}
	} else {
		NiTransform bodyWorldTransf;
		hkTransformf worldTransf;
		unsigned int bodyIdStorage;
		bhkPhysicsSystem* activeSystem = flaggedObject->spSystem.m_pObject;
		if (activeSystem->getBhkWorld() != nullptr) {
			bhkNPCollisionObject* currentObject = spCollisionObject.m_pObject;
			bhkPhysicsSystem* currentSystem = currentObject->spSystem.m_pObject;
			unsigned int* bodyIdAddress; // Q14: the body-id slot address, kept for the bytes (403 B with it, 389 B without; the PDB lists no such local)
			if (currentSystem != nullptr) {
				bodyIdAddress = FUN_141d83d10(currentSystem, &bodyIdStorage, currentObject->uiSystemBodyIdx);
			} else {
				bodyIdStorage = 0x7fffffff;
				bodyIdAddress = &bodyIdStorage;
			}
			const unsigned int bodyId = *bodyIdAddress;
			const float updateRemainder = DAT_146542c24;
			void* world = FUN_141d83de0(activeSystem);
			FUN_1414beb80(world, static_cast<int>(bodyId), updateRemainder, &worldTransf);

			bodyWorldTransf.m_fScale = 1.0f;
			_mm_store_ps(bodyWorldTransf.m_Rotate.m_pEntry[0].m_pt, DirectX::XMVectorAndInt(worldTransf.getRotation().getColumn(0).m_quad, DirectX::g_XMMask3));
			_mm_store_ps(bodyWorldTransf.m_Rotate.m_pEntry[1].m_pt, DirectX::XMVectorAndInt(worldTransf.getRotation().getColumn(1).m_quad, DirectX::g_XMMask3));
			_mm_store_ps(bodyWorldTransf.m_Rotate.m_pEntry[2].m_pt, DirectX::XMVectorAndInt(worldTransf.getRotation().getColumn(2).m_quad, DirectX::g_XMMask3));
			_mm_store_ps(&bodyWorldTransf.m_Translate.x, DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(_mm_load_ps(&bodyWorldTransf.m_Translate.x), DirectX::g_XMMaskW), DirectX::XMVectorMultiply(worldTransf.getTranslation().m_quad, DAT_146543d50)));

			NiTransform offsetTransf = bodyWorldTransf * OffsetTransf;
			SetSceneGraphTransformAndNotify(offsetTransf);
		}
	}
}
