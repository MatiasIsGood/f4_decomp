// src/f4staging/f4blk_141d60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>

// @f4 0x141d68130
namespace f4m_141d68130 {
// Takes a name unless it is null, empty or "0": hands the name and an empty BSFixedString to FUN_141d6a670, which
// fills and applies it. Real name unknown.

class BSFixedString;
void FUN_141b41ca0(BSFixedString* string) throw();   // BSFixedString()

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }
    ~BSFixedString();

    const char* data;
};

struct NameRequest
{
    const char** name;
    BSFixedString* string;
};

struct NamedObject;
void FUN_141d6a670(NamedObject* object, const NameRequest& request) throw();

struct NamedObject
{
    void FUN_141d68130(const char* name);
};

void NamedObject::FUN_141d68130(const char* name)
{
    if (name && name[0] && !(name[0] == '0' && name[1] == 0)) {
        BSFixedString string;
        NameRequest request = { &name, &string };
        FUN_141d6a670(this, request);
    }
}
}   // namespace f4m_141d68130

// @f4 0x141d681c0
namespace f4m_141d681c0 {
struct Object;
struct Type1_0;
struct Arg1;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

unsigned char FUN_141d68010(void*, unsigned __int64, unsigned __int64);
void FUN_141b97810(Arg1*, unsigned __int64);

unsigned int FUN_141d681c0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	unsigned char r0 = FUN_141d68010(&apArg1->k10, apThis->p0->u0, v0);
	if ((unsigned char)r0)
	{
	unsigned __int64 v1 = r0;
	FUN_141b97810(apArg1, apThis->u8);
	}
	return 0;
}
}   // namespace f4m_141d681c0

// @f4 0x141d68230
namespace f4m_141d68230 {
extern "C" void FUN_141d69fc0(void* a, void* b);

struct Cls_141d68230 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct Sub_141d68230 {
    uint8_t unk00[8];
    void* unk08;
};

struct Inner_141d68230 {
    void* unk00;
    int unk08;
};

struct Ctx_141d68230 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" int FUN_141d68230(Cls_141d68230* self, void* obj, Inner_141d68230* inner)
{
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* rbp = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
        if (rbp != nullptr && inner->unk08 < 0) {
            void* p = inner->unk00;
            void** vtbl2 = *reinterpret_cast<void***>(p);
            void* r = reinterpret_cast<void*(*)(void*)>(vtbl2[4])(p);
            if (r != nullptr) {
                Ctx_141d68230 ctx;
                ctx.unk00 = self;
                ctx.unk08 = &r;
                ctx.unk10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
                FUN_141d69fc0(rbp, &ctx);
            }
        }
        void* p28 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x28);
        if (p28 != nullptr) {
            void** vtbl3 = *reinterpret_cast<void***>(p28);
            reinterpret_cast<void(*)(void*, void*)>(vtbl3[0x3d])(p28, obj);
        }
    }
    return 1;
}
}   // namespace f4m_141d68230

// @f4 0x141d68300
namespace f4m_141d68300 {
extern uint32_t DAT_1436d8ca8;
extern uint32_t DAT_1436d8cac;
extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern uint32_t DAT_145c08ea0;
extern uint8_t DAT_1438488fc;

struct SubA {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t fc;
    void* f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;

    SubA() : f4(0), f8(0), fc(0), f10(&DAT_1436d8ca8), f20(0) {}
};

struct SubB {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t fc;
    void* f10;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint8_t f2c;
    uint8_t pad2d[0x3];
    float f30;
    float f34;
    float f38;

    SubB()
        : f4(0)
        , f8(0)
        , fc(0)
        , f10(&DAT_1436d8cac)
        , f20(0)
        , f28(DAT_145c08ea0)
        , f2c(DAT_1438488fc)
        , f30(DAT_1438487d0)
        , f34(DAT_1438487d4)
        , f38(DAT_1438487d8)
    {}
};

struct OuterParam {
    uint64_t f0;
    SubA a;
    SubB b;
};

struct ResultObj {
    uint8_t pad0[0x10];
    void** items;
    uint8_t pad18[0x8];
    uint32_t count;
    uint8_t pad24[0x24];
    void* f48;

    bool empty() const { return count == 0; }
    void** begin() const { return empty() ? 0 : items; }
    void** end() const { return empty() ? 0 : items + count; }
};

struct Visitor {
    void* f0;
    ResultObj** f8;
    uint32_t* f10;
    void* f18;
};

struct TargetObj {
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
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58(void*, bool);
};

struct TargetHolder {
    TargetObj* target;
};

class BSScrapArrayAllocator {
public:
    uint64_t f0;
    void** data;
    uint32_t capacity;
};

struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

struct SelfObj {
    TargetHolder* holder;
    uint64_t f8;
    ScrapPointerArray* arr;
};

struct InnerArg {
    uint8_t pad0[0x140];
    ResultObj* f140;
};

struct Arg2 {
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
    virtual InnerArg* vf10();
};

void FUN_140195230(SubA*);
void FUN_1401952f0(SubB*);
ResultObj* FUN_141bb33a0(void*, OuterParam*);
void FUN_141bb14c0(InnerArg*, ResultObj*);
int FUN_141d68690(Visitor*, void*);

int FUN_141d68300(SelfObj* self, Arg2* arg2)
{
    if (arg2) {
        InnerArg* inner = arg2->vf10();
        if (inner) {
            ResultObj* res = inner->f140;
            if (res) {
                OuterParam param;
                res = FUN_141bb33a0(res, &param);
                FUN_141bb14c0(inner, res);
                uint32_t localCount = 0;
                {
                    Visitor visitor;
                    visitor.f0 = self->holder;
                    visitor.f8 = &res;
                    visitor.f10 = &localCount;
                    visitor.f18 = &self->f8;
                    void** it = res->begin();
                    void** end = res->end();
                    while (it != end) {
                        if (FUN_141d68690(&visitor, *it) != 1)
                            break;
                        ++it;
                    }
                }
                {
                    ScrapPointerArray* arr = self->arr;
                    uint32_t idx = arr->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(arr), arr->capacity, 8);
                    if (idx != (uint32_t)-1) {
                        void** slot = arr->data + idx;
                        if (slot)
                            *slot = inner;
                    }
                }
                res->f48 = self->holder->target;
                self->holder->target->vf58(inner, true);
                FUN_1401952f0(&param.b);
                FUN_140195230(&param.a);
            }
        }
    }
    return 1;
}
}   // namespace f4m_141d68300

// @f4 0x141d68530
namespace f4m_141d68530 {
// src: PC_PDB_2019 0x141b10830
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed) throw();
}

// src: RTTI and modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

private:
    long refCount;
};

// src: RTTI and modding community
class NiAVObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriStrips();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLines();
    virtual void IsLight();
    virtual void IsCollisionObject();
    virtual void IsBlendCollisionObject();
    virtual void IsRigidBody();
    virtual void IsLimitedHingeConstraint();
    virtual void IsNPCollisionObject();
    virtual void IsPhysicsSystem();
    virtual void IsNPCollisionObjectWithPhysics();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void AsControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdate();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
};

// src: PC_PDB_2019 0x141b98a10
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
};

// src: modding community, intrusive smart pointer used for the bone map keys
template <class T>
class NiPointer {
public:
    NiPointer(T* object) : pointer(object)
    {
        if (pointer) {
            pointer->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }

    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSFlattenedBoneTree;

// src: modding community, a bone index and its owning tree
struct BSFlattenedBoneRef {
    BSFlattenedBoneTree* tree;
    uint32_t index;
};

// src: PC_PDB_2019 0x141d6bb60
struct BoneMapEntry {
    NiPointer<NiAVObject> key;
    BSFlattenedBoneRef value;
    const BoneMapEntry* next;
};

// src: PC_PDB_2019 0x141d6bbb0, static scatter table used by SkinAttach
struct BoneMapTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const BoneMapEntry* end;
    BoneMapEntry inlineEntries[256];
    const BoneMapEntry* entries;

    bool QContainsKey(const NiPointer<NiAVObject>& key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.get()), 0);
        if (entries) {
            const BoneMapEntry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.get() == key.get()) {
                        return true;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return false;
    }
};

// src: PC_PDB_2019 0x141d6bb50 and 0x141d6acd0
struct BoneMap {
    void* allocatorContext;
    BoneMapTable table;
};

class ScrapHeap;

// src: modding community, array of children retained for processing
class AttachedChildren : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(NiAVObject* const& child)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(child));
        if (index != UINT32_MAX) {
            new (static_cast<NiAVObject**>(data) + index) NiAVObject*(child);
        }
    }
};

// src: modding community, visitor control result
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// src: reasoned name, captures used when moving children to the replacement node
struct AttachNewChild {
    BoneMap* const& oldBones;
    NiNode* const& target;
    AttachedChildren& attachedChildren;

    BSContainer::ForEachResult FUN_141d68530(NiAVObject* apChild) const;
};

// src: PC_PDB_2019 0x141d68530
BSContainer::ForEachResult AttachNewChild::FUN_141d68530(NiAVObject* apChild) const
{
    if (apChild && !oldBones->table.QContainsKey(apChild)) {
        target->AttachChild(apChild, true);
        attachedChildren.Add(apChild);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141d68530

// @f4 0x141d68690
namespace f4m_141d68690 {
extern "C" unsigned char DAT_145c08db0[];

class NiNode;
class NiTimeController;
class NiCollisionObject;
class NiRTTI;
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
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;

// src: PDB 1.10.155
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155
class NiTimeController : public NiObject
{
};

// src: PDB 1.10.155
class NiCollisionObject : public NiObject
{
};

// src: PDB 1.10.155
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    void* pExtra;
};

// src: PDB 1.10.155
struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155
template <class T, class Owner>
struct NiTFlags
{
    T Flags;
};

// src: PDB 1.10.155
template <class T>
struct BSTAtomicValue
{
    T Value;
};

// src: PDB 1.10.155
class NiAVObject : public NiObjectNET
{
public:
    virtual const NiRTTI* GetRTTI();
    virtual const NiNode* IsNode();
    virtual NiNode* IsNode_2();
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
    virtual NiObject* CreateClone(NiCloningProcess*);
    virtual void LoadBinary(NiStream*);
    virtual void LinkObject(NiStream*);
    virtual bool RegisterStreamables(NiStream*);
    virtual void SaveBinary(NiStream*);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess*);
    virtual void PostLinkObject(NiStream*);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual unsigned int GetBlockAllocationSize();
    virtual NiObjectGroup* GetGroup();
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
    virtual void UpdateControllers(NiUpdateData*);
    virtual void PerformOp(PerformOpFunc*);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool) throw();
    virtual NiAVObject* GetObjectByName(const BSFixedString*);
    virtual void SetSelectiveUpdateFlags(bool*, bool, bool*);
    virtual void UpdateDownwardPass(NiUpdateData*, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData*, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData*, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData*);
    virtual void UpdateTransforms(NiUpdateData*);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData*);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess*);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PDB 1.10.155
template <class T>
struct NiTObjectArray
{
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject*, bool) throw();

    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

// src: PDB 1.10.155
struct BSFlattenedBoneRef
{
    NiAVObject* spBaseObj;
    int iBone;
};

extern "C" bool FUN_141ba1420(NiAVObject*, const BSFixedString*, BSFlattenedBoneRef*) throw(); // Q14: engine lookup has no unwind state.
extern "C" void FUN_141b10830(unsigned int*, unsigned __int64, unsigned int) throw(); // Q14: engine hash helper has no unwind state.

// src: PDB 1.10.155
class BSFlattenedBoneTree : public NiNode
{
public:
    // src: PDB 1.10.155
    struct FlattenedBone
    {
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
};

// src: PDB 1.10.155
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSSkin
{
    // src: PDB 1.10.155
    class Instance : public NiObject
    {
    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
    };
}

// src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
    NiPointer<NiAVObject> Key;
    BSFlattenedBoneRef Value;
    BSTScatterTableEntry* pNext;
};

extern "C" bool FUN_141d6a420(void*, void*, unsigned int, const void*,
                                BSFlattenedBoneRef*, NoOpPreviousValueFunctor*) throw(); // Q14: scatter insertion has no unwind state.
extern "C" void FUN_141d6bcc0(void*) throw(); // Q14: rehash has no unwind state.

// src: PDB 1.10.155
struct BSTScatterTableKernel
{
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    char Buffer[8192];
    BSTScatterTableEntry* pTable;
};

// src: PDB 1.10.155
struct BSTStaticHashMap
{
    unsigned __int64 gap0;
    BSTScatterTableKernel table;
};

namespace BSConnectPoint
{
    // src: PDB 1.10.155
    class ChildOrigin : public NiObject
    {
    };

    // src: PDB 1.10.155
    struct SkinAttach
    {
        BSTStaticHashMap KillMap;
        NiPointer<ChildOrigin> spOriginData;
    };
}

// src: PDB 1.10.155
struct lambda_41e9f0a51d718a593bea3a839c7dfa1d
{
    NiNode** apParent;
    BSSkin::Instance** pskin;
    unsigned int* m;
    BSConnectPoint::SkinAttach* const* __this;

    BSContainer::ForEachResult operator()(const NiAVObject* apBone) const;
};

// src: PC_PDB_2019 0x141d68690
BSContainer::ForEachResult lambda_41e9f0a51d718a593bea3a839c7dfa1d::operator()(
    const NiAVObject* apBone) const
{
    BSFlattenedBoneRef foundBone;
    foundBone.iBone = -1;
    NiAVObject* sporiginalBone = const_cast<NiAVObject*>(apBone);
    foundBone.spBaseObj = nullptr;
    if (apBone)
        const_cast<NiAVObject*>(apBone)->IncRefCount();
    NiTransform* pWorld = nullptr;
    NiNode** pParent = this->apParent;

    if (FUN_141ba1420(*pParent, &apBone->m_kName, &foundBone)) {
        if (foundBone.iBone < 0) {
            NiAVObject* pFound = foundBone.spBaseObj;
            if (pFound != apBone) {
                unsigned int uiIndex = *this->m;
                BSSkin::Instance* pSkin = *this->pskin;

                static_cast<const NiAVObject**>(pSkin->BoneA.data)[uiIndex] = pFound;
                if (pFound)
                    pWorld = &pFound->m_kWorld;
                static_cast<const NiTransform**>(pSkin->BoneTransA.data)[uiIndex] = pWorld;

                BSTScatterTableKernel* pKernel = &(*this->__this)->KillMap.table;
                unsigned int aiCRC;
                FUN_141b10830(&aiCRC, reinterpret_cast<unsigned __int64>(apBone), 0);
                unsigned int uiHashValue = aiCRC;
                NoOpPreviousValueFunctor previousValue;
                while (!FUN_141d6a420(pKernel, pKernel->pTable, uiHashValue, &sporiginalBone, &foundBone,
                                      &previousValue))
                    FUN_141d6bcc0(pKernel);
            } else {
                const_cast<NiAVObject*>(apBone)->SetAppCulled(false);
            }
        } else {
            unsigned int* pIndex = this->m;
            NiTransform* p_m_kWorld = reinterpret_cast<NiTransform*>(DAT_145c08db0);
            unsigned int uiIndex = *pIndex;
            BSSkin::Instance* pSkin = *this->pskin;

            static_cast<const NiAVObject**>(pSkin->BoneA.data)[uiIndex] = nullptr;
            static_cast<const NiTransform**>(pSkin->BoneTransA.data)[uiIndex] = nullptr;
            NiAVObject* pBase = foundBone.spBaseObj;
            if (pBase) {
                if (foundBone.iBone >= 0) {
                    BSFlattenedBoneTree::FlattenedBone* pBone =
                        &static_cast<BSFlattenedBoneTree*>(pBase)->pBoneA[foundBone.iBone];
                    NiNode* pBoneNode = pBone->spGBNode;
                    if (pBoneNode)
                        p_m_kWorld = &pBoneNode->m_kWorld;
                    else
                        p_m_kWorld = &pBone->World;
                } else {
                    p_m_kWorld = &pBase->m_kWorld;
                }
            }
            static_cast<const NiTransform**>((*this->pskin)->BoneTransA.data)[*this->m] = p_m_kWorld;

            BSTScatterTableKernel* pKernel = &(*this->__this)->KillMap.table;
            unsigned int auiHashValue;
            FUN_141b10830(&auiHashValue, reinterpret_cast<unsigned __int64>(apBone), 0);
            unsigned int uiHashValue = auiHashValue;
            NoOpPreviousValueFunctor nextValue;
            while (!FUN_141d6a420(pKernel, pKernel->pTable, uiHashValue, &sporiginalBone, &foundBone,
                                  &nextValue))
                FUN_141d6bcc0(pKernel);
        }
    } else {
        (*this->apParent)->AttachChild(const_cast<NiAVObject*>(apBone), true);
    }

    ++*this->m;

    if (apBone)
        const_cast<NiAVObject*>(apBone)->DecRefCount();

    NiAVObject* pFoundBone = foundBone.spBaseObj;
    if (pFoundBone)
        pFoundBone->DecRefCount();

    return BSContainer::Continue;
}
}   // namespace f4m_141d68690

// @f4 0x141d68940
namespace f4m_141d68940 {
class NodeVTable
{
public:
    virtual void* unknown000() = 0;
    virtual void* unknown008() = 0;
    virtual void* unknown010() = 0;
    virtual void* unknown018() = 0;
    virtual void* unknown020() = 0;
    virtual void* unknown028() = 0;
    virtual void* unknown030() = 0;
};

class Node : public NodeVTable
{
public:
    uint8_t unknown008[0x20];
    Node* next;
};

void* FUN_141d68940(Node* object)
{
    void* result = 0;
    while (object != 0)
    {
        result = object->unknown030();
        if (result != 0)
            break;
        Node* next = object->next;
        if (next != 0)
        {
            object = next;
            continue;
        }
        result = object->unknown020();
        if (result == 0)
            continue;
        break;
    }
    return result;
}
}   // namespace f4m_141d68940

// @f4 0x141d68a50
namespace f4m_141d68a50 {
class DispatchInterface141d68a50_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141b97a60(uint64_t, uint64_t);

extern unsigned char DAT_146542bd8[];

uint32_t FUN_141d68a50(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141d68a50_14*>(arg2)->Invoke();
    if (callResult1 == 0) {
        return 1;
    }
    FUN_141b97a60(arg2, reinterpret_cast<uintptr_t>(DAT_146542bd8));
    return 1;
}
}   // namespace f4m_141d68a50

// @f4 0x141d68a90
namespace f4m_141d68a90 {
extern "C" void* DAT_146542bd8;
extern "C" void FUN_141b97a60(void* self, void* arg);

struct Vtbl_141d68a90 {
    uint8_t unk00[0x40];
    void* (__fastcall* fn40)(void* self);
};

struct Obj_141d68a90 {
    Vtbl_141d68a90* vtable;
};

extern "C" int FUN_141d68a90(Obj_141d68a90* self)
{
    if (self != nullptr) {
        void* r = self->vtable->fn40(self);
        if (r != nullptr) {
            FUN_141b97a60(self, &DAT_146542bd8);
        }
    }
    return 1;
}
}   // namespace f4m_141d68a90
