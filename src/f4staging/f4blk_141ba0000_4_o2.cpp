// src/f4staging/f4blk_141ba0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x141ba4010
namespace f4m_141ba4010 {
// FUN_141ba4010: NiAVObject's rigid downward update pass (slot 0x32 of its vtable; src: CommonLibF4 NiAVObject.h,
// UpdateRigidDownwardPass, the vtable from the f4decomp symbol map): its controllers run only when the object's flag
// bit 3 asks for it (the update's own bit 0 is restored after), then, unless the update's bit 1 is set, an object
// with flag bit 2 updates its world data and bound and, without flag bit 30, marks the update (bit 19).
// Stand-ins after the matched 0x141ba7af0 source and CommonLibF4 (NiObject.h, NiObjectNET.h, NiAVObject.h,
// NiTimeController.h); unnamed slots and fields by offset.


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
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
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    unsigned char unknown008[0x8];
};

class NiUpdateData
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown000[0x10];
    uint32_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    void FUN_141ba4010(NiUpdateData& data, uint32_t updateFlags);   // UpdateRigidDownwardPass (slot 0x32)
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0xE8];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

void NiAVObject::FUN_141ba4010(NiUpdateData& data, uint32_t updateFlags)
{
    bool controllersFlag = (data.flags & 1) != 0;
    if (TestFlag(3))
        data.flags |= 1;
    else
        data.flags &= ~1;
    if (data.flags & 1)
    {
        for (NiTimeController* controller = controllers; controller; controller = controller->next)
            controller->unknown150(data);
    }
    if (controllersFlag)
        data.flags |= 1;
    else
        data.flags &= ~1;
    if (!data.TestFlag(1) && TestFlag(2))
    {
        UpdateWorldData(&data);
        UpdateWorldBound();
        if (!TestFlag(30))
            data.flags |= 0x80000;
    }
}
}   // namespace f4m_141ba4010

// @f4 0x141ba40f0
namespace f4m_141ba40f0 {
struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    NiPoint4& operator=(const NiPoint4& rhs) {
        Set(rhs.x, rhs.y, rhs.z, rhs.w);
        return *this;
    }
};
struct NiMatrix3 { NiPoint4 entry[3]; };
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform FUN_1401a0d00(const NiTransform& rhs) const;
};

struct NiUpdateData {
    float time;
    void* camera;
    unsigned flags;
    bool skipsCollisionUpdate() const { return (flags & (1u << 11)) != 0; }
};
struct NiCollisionObject;
struct CollisionOperations {
    void* inherited[41];
    void (*updateWorldData)(NiCollisionObject*, NiUpdateData&);
};
struct NiCollisionObject { CollisionOperations* operations; };
struct NiAVObject {
    unsigned char objectNet[0x28];
    NiAVObject* parent;
    NiTransform local, world;
    float worldBound[4];
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    unsigned __int64 flags;
    bool inheritsParentTransform() const { return (flags & (1ull << 45)) != 0; }
    void UpdateWorldData(NiUpdateData* data);
};

// src: public NiAVObject and NiCollisionObject virtual interfaces
void NiAVObject::UpdateWorldData(NiUpdateData* data) {
    if (data && collisionObject) {
        if (!data->skipsCollisionUpdate())
            collisionObject->operations->updateWorldData(collisionObject, *data);
        return;
    }
    previousWorld = world;
    if (parent) {
        if (inheritsParentTransform())
            world = parent->world;
        else
            world = parent->world.FUN_1401a0d00(local);
    } else {
        world = local;
    }
}
}   // namespace f4m_141ba40f0

// @f4 0x141ba4470
namespace f4m_141ba4470 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraDataList;
};

class NiAVObject : public NiObjectNET
{
public:
    void CopyTransforms(const NiAVObject* pkSrc);

    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PC_PDB_2019 0x141ba4470
void NiAVObject::CopyTransforms(const NiAVObject* pkSrc)
{
    m_kLocal = pkSrc->m_kLocal;
    m_kWorld = pkSrc->m_kWorld;
}
}   // namespace f4m_141ba4470

// @f4 0x141ba45d0
namespace f4m_141ba45d0 {
struct NiUpdateData {
    char reserved[0x10];
    unsigned int flags;
};
class NiAVObject {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void UnusedSlot32();
    virtual void UnusedSlot33();
    virtual void UnusedSlot34();
    virtual void UnusedSlot35();
    virtual void UnusedSlot36();
    virtual void UnusedSlot37();
    virtual void UnusedSlot38();
    virtual void UnusedSlot39();
    virtual void UnusedSlot40();
    virtual void UnusedSlot41();
    virtual void UnusedSlot42();
    virtual void UnusedSlot43();
    virtual void UnusedSlot44();
    virtual void UnusedSlot45();
    virtual void UnusedSlot46();
    virtual void UnusedSlot47();
    virtual void UnusedSlot48();
    virtual void UnusedSlot49();
    virtual void UnusedSlot50();
    virtual void FinishUpdate();
    virtual void UpdateChildren(NiUpdateData& data);
    virtual void FUN_141ba45d0(NiUpdateData& data);
    char reserved[0x100];
    uint64_t flags;   // 0x108
    bool GetBit2() const { return (flags >> 2) & 1; }
    bool GetBit30() const { return (flags >> 30) & 1; }
};
void NiAVObject::FUN_141ba45d0(NiUpdateData& data)
{
    if (GetBit2())
    {
        UpdateChildren(data);
        FinishUpdate();
        if (!GetBit30())
            data.flags |= 0x80000;
    }
}
}   // namespace f4m_141ba45d0

// @f4 0x141ba4630
namespace f4m_141ba4630 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
};


void FUN_141ba4630(Object* apArg1)
{
    apArg1->vf52();
}
}   // namespace f4m_141ba4630

// @f4 0x141ba4640
namespace f4m_141ba4640 {
// Updates an object before it is attached: under its future parent for the update, then without a parent again.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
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
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    uint32_t refCount;   // 008
};

class NiNode;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: RTTI (NiAVObject); slots 28-30 and parent after CommonLibF4 NiAVObject.h
class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* prop);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);

    void FUN_141ba4640(NiNode* eventualParent, NiUpdateData& data);   // NiAVObject's PreAttachUpdate (src: CommonLibF4 NiAVObject.h, slot 37)

    NiNode* parent;   // 028
};

void NiAVObject::FUN_141ba4640(NiNode* eventualParent, NiUpdateData& data)
{
    parent = eventualParent;
    UpdateDownwardPass(data, 0);
    parent = NULL;
}
}   // namespace f4m_141ba4640

// @f4 0x141ba4680
namespace f4m_141ba4680 {
// Stand-in for the small parameter block assembled on the stack and handed to both
// virtual calls: a float, two pointer-sized fields and a dword status field.
struct DecalParam {
    float        value;   // 0x00
    void*        unk08;   // 0x08
    void*        unk10;   // 0x10
    unsigned int flags;   // 0x18
};

struct DecalManager;

// Stand-in for BGSDecalNode. src: RTTI (BGSDecalNode, virtual function slot 56).
// Only the virtual slots this function reaches and the manager pointer at +0x28 are
// known from its code; the other data members are unnamed.
struct BGSDecalNode {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53(DecalParam* param);  // 0x1A8: receives the parameter block
    unsigned __int64 unk08;                // 0x08
    unsigned __int64 unk10;                // 0x10
    unsigned __int64 unk18;                // 0x18
    unsigned __int64 unk20;                // 0x20
    DecalManager*    manager;              // 0x28: object driven by the second call
};

// Stand-in for the manager object: only the virtual slot reached here is known.
struct DecalManager {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53();
    virtual void vm54();
    virtual void vm55();
    virtual void vm56();
    virtual void vm57();
    virtual void vm58();
    virtual void vm59();
    virtual void vm60();
    virtual void vm61();
    virtual void vm62();
    virtual void vm63();
    virtual void vm64();
    virtual void vm65();
    virtual void vm66(DecalParam* param);  // 0x210: receives the parameter block
};

// Builds a zeroed parameter block, hands it to the node's own slot 53 and then to the
// manager held at node+0x28 through its slot 66.
void FUN_141ba4680(BGSDecalNode* node)
{
    DecalParam param = { 0.0f, 0, 0, 0 };
    node->vm53(&param);
    node->manager->vm66(&param);
}
}   // namespace f4m_141ba4680

// @f4 0x141ba46d0
namespace f4m_141ba46d0 {
struct FUN_141ba46d0_Sub {
    virtual void FUN_141ba46d0_v000();
    virtual void FUN_141ba46d0_v008();
    virtual void FUN_141ba46d0_v010();
    virtual void FUN_141ba46d0_v018();
    virtual void FUN_141ba46d0_v020();
    virtual void FUN_141ba46d0_v028();
    virtual void FUN_141ba46d0_v030();
    virtual void FUN_141ba46d0_v038();
    virtual void FUN_141ba46d0_v040();
    virtual void FUN_141ba46d0_v048();
    virtual void FUN_141ba46d0_v050();
    virtual void FUN_141ba46d0_v058();
    virtual void FUN_141ba46d0_v060();
    virtual void FUN_141ba46d0_v068();
    virtual void FUN_141ba46d0_v070();
    virtual void FUN_141ba46d0_v078();
    virtual void FUN_141ba46d0_v080();
    virtual void FUN_141ba46d0_v088();
    virtual void FUN_141ba46d0_v090();
    virtual void FUN_141ba46d0_v098();
    virtual void FUN_141ba46d0_v0a0();
    virtual void FUN_141ba46d0_v0a8();
    virtual void FUN_141ba46d0_v0b0();
    virtual void FUN_141ba46d0_v0b8();
    virtual void FUN_141ba46d0_v0c0();
    virtual void FUN_141ba46d0_v0c8();
    virtual void FUN_141ba46d0_v0d0();
    virtual void FUN_141ba46d0_v0d8();
    virtual void FUN_141ba46d0_v0e0();
    virtual void FUN_141ba46d0_v0e8();
    virtual void FUN_141ba46d0_v0f0();
    virtual void FUN_141ba46d0_v0f8();
    virtual void FUN_141ba46d0_v100();
    virtual void FUN_141ba46d0_v108();
    virtual void FUN_141ba46d0_v110();
    virtual void FUN_141ba46d0_v118();
    virtual void FUN_141ba46d0_v120();
    virtual void FUN_141ba46d0_v128();
    virtual void FUN_141ba46d0_v130();
    virtual void FUN_141ba46d0_v138();
    virtual void FUN_141ba46d0_v140();
    virtual void FUN_141ba46d0_v148();
    virtual void FUN_141ba46d0_v150();
    virtual void FUN_141ba46d0_v158();
    virtual void FUN_141ba46d0_v160();
    virtual void FUN_141ba46d0_v168();
    virtual void FUN_141ba46d0_v170();
    virtual void FUN_141ba46d0_v178();
    virtual void FUN_141ba46d0_v180();
    virtual void FUN_141ba46d0_v188();
    virtual void FUN_141ba46d0_v190();
    virtual void FUN_141ba46d0_v198();
    virtual void FUN_141ba46d0_v1a0();
    virtual void FUN_141ba46d0_v1a8();
    virtual void FUN_141ba46d0_v1b0();
    virtual void FUN_141ba46d0_v1b8();
    virtual void FUN_141ba46d0_v1c0();
    virtual void FUN_141ba46d0_v1c8();
    virtual void FUN_141ba46d0_v1d0();
    virtual void FUN_141ba46d0_v1d8();
    virtual void FUN_141ba46d0_v1e0();
    virtual void FUN_141ba46d0_v1e8(void* obj);
};

struct FUN_141ba46d0_Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    FUN_141ba46d0_Sub* unk28;
};

extern "C" void FUN_141ba46d0(FUN_141ba46d0_Obj* self, void* value)
{
    FUN_141ba46d0_Sub* sub = self->unk28;
    if (sub != nullptr) {
        sub->FUN_141ba46d0_v1e8(self);
    }
    self->unk28 = static_cast<FUN_141ba46d0_Sub*>(value);
}
}   // namespace f4m_141ba46d0

// @f4 0x141ba4720
namespace f4m_141ba4720 {
class Owner_141ba4720 {
public:
    virtual void Slot00();
};

class Listener_141ba4720 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61(void* object);
};

struct Object_141ba4720 {
    char unk00[0x28];
    Listener_141ba4720* listener;  // 28
};

// src: reasoned; tells the listener (slot 61) about this object, when there is one. Name unknown.
void FUN_141ba4720(Object_141ba4720* object)
{
    Listener_141ba4720* listener = object->listener;
    if (listener) {
        listener->Slot61(object);
    }
}
}   // namespace f4m_141ba4720

// @f4 0x141ba4740
namespace f4m_141ba4740 {
class FUN_141ba4740_Listener
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();    virtual void Notify(void* source); // 0xc8
};

// Reasoned: notifies the listener unless flag bit 0 (0x108) is set.
struct FUN_141ba4740_Object
{
    void FUN_141ba4740(FUN_141ba4740_Listener* listener);

    uint8_t unk00[0x108];
    uint8_t flags; // 0x108
};

void FUN_141ba4740_Object::FUN_141ba4740(FUN_141ba4740_Listener* listener)
{
    if ((flags & 1) == 0)
        listener->Notify(this);
}
}   // namespace f4m_141ba4740

// @f4 0x141ba4770
namespace f4m_141ba4770 {
class NiAVObject;

void FUN_141ba4770(NiAVObject*)
{
}
}   // namespace f4m_141ba4770

// @f4 0x141ba4780
namespace f4m_141ba4780 {
struct CloningProcess;

class SceneCloneComponent {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void ProcessClone(CloningProcess* cloning);
};

struct SceneObject {
    char reserved[0x100];
    SceneCloneComponent* component;
};

void FUN_141b97e70(SceneObject* object, CloningProcess* cloning);

void FUN_141ba4780(SceneObject* object, CloningProcess* cloning) {
    FUN_141b97e70(object, cloning);
    if (object->component) {
        object->component->ProcessClone(cloning);
    }
}
}   // namespace f4m_141ba4780

// @f4 0x141ba47c0
namespace f4m_141ba47c0 {
// A scene graph object: parent node at 0x28, 64-bit flags at 0x108 (bit 29: scene graph changed).  src: modding community (F4SE NiAVObject)
class NiAVObject {
public:
    void SetScenegraphChange();

    NiAVObject* GetParent() const { return *reinterpret_cast<NiAVObject* const*>(reinterpret_cast<const char*>(this) + 0x28); }
    uint64_t& Flags() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x108); }
    bool GetFlag(uint32_t bit) { return ((Flags() >> bit) & 1) != 0; }
};

// Marks this object and its parents as changed, up to the first parent already marked.  src: modding community (F4SE 0.6.23)
void NiAVObject::SetScenegraphChange()
{
    Flags() |= 0x20000000;
    for (NiAVObject* node = GetParent(); node; node = node->GetParent()) {
        if (node->GetFlag(29)) {
            break;
        }
        node->Flags() |= 0x20000000;
    }
}
}   // namespace f4m_141ba47c0

// @f4 0x141ba4810
namespace f4m_141ba4810 {
// Only the fields this function reads.
class NiTimeController
{
public:
    void* vtable;                    // 00
    uint32_t refCount;               // 08
    uint32_t pad0C;                  // 0C
    uint16_t flags;                  // 10
    uint16_t pad12;                  // 12
    float frequency;                 // 14
    float phase;                     // 18
    float loKeyTime;                 // 1C
    float hiKeyTime;                 // 20
    float startTime;                 // 24
    float lastTime;                  // 28
    float weightedLastTime;          // 2C
    float scaledTime;                // 30
    uint32_t pad34;                  // 34
    void* target;                    // 38
    NiTimeController* next;          // 40
};

class NiObjectNET
{
public:
    bool HasControllerWithFlag100() const;

    void* vtable;                    // 00
    uint32_t refCount;               // 08
    uint32_t pad0C;                  // 0C
    const char* name;                // 10
    NiTimeController* controllers;   // 18
};

// src: reasoned name (NiObjectNET walks its NiTimeController chain at +0x18 via next +0x40 and reports
// whether any controller has flag 0x100 set).
bool NiObjectNET::HasControllerWithFlag100() const
{
    bool found = false;
    for (NiTimeController* controller = controllers; controller && !found; controller = controller->next) {
        found = (controller->flags & 0x100) != 0;
    }
    return found;
}
}   // namespace f4m_141ba4810

// @f4 0x141ba4840
namespace f4m_141ba4840 {
void FUN_141ba4840(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x28) = 0;
}
}   // namespace f4m_141ba4840

// @f4 0x141ba4990
namespace f4m_141ba4990 {
struct Node_141ba4990 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node_141ba4990* next;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node_141ba4990* child;
};

extern "C" bool FUN_141ba4990(Node_141ba4990* self)
{
    Node_141ba4990* node = self->next;
    if (node != nullptr) {
        do {
            if (reinterpret_cast<bool (*)(Node_141ba4990*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node->vtable) + 0x160))(node)) {
                return true;
            }
            node = node->child;
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_141ba4990

// @f4 0x141ba4a10
namespace f4m_141ba4a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141ba3b50(void*, int);

void* FUN_141ba4a10(void* apArg1, int apArg2)
{
    FUN_141ba3b50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141ba4a10

// @f4 0x141ba4a70
namespace f4m_141ba4a70 {
class NiAVObject;

void FUN_141ba4a70(NiAVObject*)
{
}
}   // namespace f4m_141ba4a70

// @f4 0x141ba4a80
namespace f4m_141ba4a80 {
struct Obj {
    char m_pad[0x200];
    int m_value;
};

int FUN_141ba4a80(Obj* self) { return self->m_value; }
}   // namespace f4m_141ba4a80

// @f4 0x141ba4a90
namespace f4m_141ba4a90 {
struct NiRTTI;
extern const NiRTTI DAT_145c08f38;

class NiAVObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAVObject::GetRTTI() const
{
    return &DAT_145c08f38;
}
}   // namespace f4m_141ba4a90

// @f4 0x141ba4aa0
namespace f4m_141ba4aa0 {
int FUN_141ba4aa0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t value = *reinterpret_cast<const uint32_t *>(bytes + 0x108);
  return (value >> 30) & 1;
}
}   // namespace f4m_141ba4aa0

// @f4 0x141ba4ab0
namespace f4m_141ba4ab0 {
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    uint32_t FUN_141ba4ab0() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::FUN_141ba4ab0() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_141ba4ab0

// @f4 0x141ba4ac0
namespace f4m_141ba4ac0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields12And14(uint8_t* fields) {
    *reinterpret_cast<uint16_t*>(fields + 18) = 0;
    *reinterpret_cast<uint32_t*>(fields + 20) = 0;
}
}   // namespace f4m_141ba4ac0

// @f4 0x141ba4ad0
namespace f4m_141ba4ad0 {
class NiAVObject;

void FUN_141ba4ad0(NiAVObject*)
{
}
}   // namespace f4m_141ba4ad0

// @f4 0x141ba4ae0
namespace f4m_141ba4ae0 {
__int64 FUN_141ba4ae0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141ba4ae0

// @f4 0x141ba4af0
namespace f4m_141ba4af0 {
extern "C" void FUN_141ba57a0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142e152c8;
extern "C" void* DAT_142c4cc38;
extern "C" void* DAT_145c08f08;
extern "C" volatile long DAT_145c08e70;

struct Cls_141ba4af0 {
    void* vtable;
    uint8_t unk08[8];
    uint8_t unk10[0x20];
    void* unk30;
    void* unk38;
};

struct RefCounted_141ba4af0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" void FUN_141ba4af0(Cls_141ba4af0* self)
{
    void* rdx = self->unk38;
    self->vtable = &DAT_142e152c8;
    if (rdx != nullptr) {
        void* rcx = DAT_145c08f08;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x21])(rcx, rdx);
        self->unk38 = nullptr;
    }
    FUN_141ba57a0(self);
    void* rcx = self->unk30;
    if (rcx != nullptr) {
        RefCounted_141ba4af0* rc = reinterpret_cast<RefCounted_141ba4af0*>(rcx);
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    FUN_141b41e60(&self->unk10);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141ba4af0
