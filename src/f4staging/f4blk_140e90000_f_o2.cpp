// src/f4staging/f4blk_140e90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140e9f180
namespace f4m_140e9f180 {
struct HitEvent {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Actor;
struct Weapon;
struct Projectile;
struct EventSource;
uint32_t FUN_140169b10(Actor* actor, void* unused);
void FUN_1407e7520(HitEvent* event, void* c, void* b, void* weapon, Actor* actor, uint32_t flags, uint32_t id);
EventSource* FUN_14038ad70();
void FUN_1407ed840(EventSource* source, uint32_t type, HitEvent* event);
extern uint32_t DAT_14374ab84;

struct HitSource;
void* FUN_14040eff0(HitSource* source);

struct HitSource {
    void FUN_140e9f180(Actor* actor, void* b, void* c, uint32_t flags);
};

// Builds a hit event for the actor and dispatches it.
void HitSource::FUN_140e9f180(Actor* actor, void* b, void* c, uint32_t flags) {
    uint32_t id = FUN_140169b10(actor, 0);
    HitEvent event;
    FUN_1407e7520(&event, c, b, FUN_14040eff0(this), actor, flags, id);
    FUN_1407ed840(FUN_14038ad70(), DAT_14374ab84, &event);
}
}   // namespace f4m_140e9f180

// @f4 0x140e9f370
namespace f4m_140e9f370 {
// FUN_140e9f370: reports a mismatch between the resolved identifiers of two
// arguments; when they match nothing is emitted.
extern void* FUN_140da4320(void* obj);
extern unsigned int FUN_140588c20(void* a, void* b);
extern void* FUN_1407e7840(void* out, void* a, void* b, int codeA, int codeB);
extern void* FUN_14038ad70();
extern void* FUN_1407ed840(void* sink, int level, void* msg);
extern void* FUN_140ec36e0();
extern void  FUN_140eea9f0(void* sink, void* info);

extern int DAT_143714428[];
extern int DAT_14374ab18;

struct MismatchInfo
{
    void* obj;       // +0x00
    int   expected;  // +0x08
    int   actual;    // +0x0c
};

void FUN_140e9f370(void* a1, void* a2, unsigned int expected)
{
    void* gotA = FUN_140da4320(a2);
    void* gotB = FUN_140da4320(a1);
    unsigned int actual = FUN_140588c20(gotB, gotA);
    if (actual == expected)
        return;

    MismatchInfo info;
    FUN_1407e7840(&info, a1, a2, DAT_143714428[expected], DAT_143714428[actual]);
    void* sink = FUN_14038ad70();
    FUN_1407ed840(sink, DAT_14374ab18, &info);

    MismatchInfo report;
    report.obj = gotA;
    report.expected = expected;
    report.actual = actual;
    FUN_140eea9f0(FUN_140ec36e0(), &report);
}
}   // namespace f4m_140e9f370

// @f4 0x140e9fd20
namespace f4m_140e9fd20 {
extern "C" void FUN_14124a600(void* a, void* b);
extern "C" void* DAT_1458ceb28;

struct Vtbl_140e9fd20 {
    uint8_t unk00[0x168];
    void* (__fastcall* fn168)(void* self, uint8_t flag);
};

struct Obj_140e9fd20 {
    Vtbl_140e9fd20* vtable;
};

extern "C" void FUN_140e9fd20(void* a, Obj_140e9fd20* obj, uint8_t flag)
{
    if (obj == nullptr) {
        return;
    }
    if (flag) {
        obj->vtable->fn168(obj, 1);
    }
    FUN_14124a600(DAT_1458ceb28, obj);
}
}   // namespace f4m_140e9fd20

// @f4 0x140e9fd60
namespace f4m_140e9fd60 {
class BSFixedString {
    const char* data;
};

class NiCollisionObject;
class NiNode;
struct NiRTTI;

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    const BSFixedString& GetName() const { return name; }

    uint32_t refCount;
    BSFixedString name;
    unsigned char sceneData[0xe8];
    NiPointer<NiCollisionObject> collisionObject;
    uint64_t flags;
    unsigned char updateData[0x10];
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

namespace BSContainer {
enum class ForEachResult {
    kStop,
    kContinue
};
}

class NiNode : public NiAVObject {
public:
    template <class Func>
    BSContainer::ForEachResult ForEachChild(const Func& visit) const {
        auto result = BSContainer::ForEachResult::kContinue;
        for (uint32_t index = 0; result == BSContainer::ForEachResult::kContinue && index < children.freeIndex; ++index) {
            NiAVObject* child = children.data[index].get();
            if (child) {
                result = visit(child);
            }
        }
        return result;
    }

    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeData[8];
};

class BSFlattenedBoneTree : public NiNode {
public:
    int GetBoneIndex(const BSFixedString& name) const;

    int boneCount;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A, class B>
    void emplace_back(const A& first, const B& second) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(first, second);
    }
};

class PlayerCharacter {
public:
    void Generate1stTo3rdBoneMap(NiAVObject* object, BSFlattenedBoneTree* firstPersonTree, BSFlattenedBoneTree* thirdPersonTree,
        NiAVObject* excludedObject);

private:
    struct BoneMapEntry {
        BoneMapEntry(const int& first, const int& third) : firstPersonIndex(first), thirdPersonIndex(third) {}

        int firstPersonIndex;
        int thirdPersonIndex;
    };

    unsigned char playerData[0xdc8];
    BSTArray<BoneMapEntry> firstToThirdBoneMap;
};

// src: PC_PDB_2019 (symbol name)
void PlayerCharacter::Generate1stTo3rdBoneMap(NiAVObject* object, BSFlattenedBoneTree* firstPersonTree,
    BSFlattenedBoneTree* thirdPersonTree, NiAVObject* excludedObject) {
    if (object->collisionObject.get() && object != excludedObject) {
        const int thirdPersonIndex = thirdPersonTree->GetBoneIndex(object->GetName());
        const int firstPersonIndex = firstPersonTree->GetBoneIndex(object->GetName());
        if (thirdPersonIndex >= 0 && thirdPersonIndex < thirdPersonTree->boneCount &&
            firstPersonIndex >= 0 && firstPersonIndex < firstPersonTree->boneCount) {
            firstToThirdBoneMap.emplace_back(firstPersonIndex, thirdPersonIndex);
        }
    }

    if (NiNode* node = object->IsNode()) {
        node->ForEachChild([&](NiAVObject* child) -> BSContainer::ForEachResult {
            Generate1stTo3rdBoneMap(child, firstPersonTree, thirdPersonTree, excludedObject);
            return BSContainer::ForEachResult::kContinue;
        });
    }
}
}   // namespace f4m_140e9fd60

// @f4 0x140e9fe90
namespace f4m_140e9fe90 {
struct PlayerCharacter;

// src: reasoned name — the object's virtual table.
struct PlayerVtbl
{
    void* pad[0x8e];
    bool (*fn)(PlayerCharacter*);
};

// src: RTTI (PlayerCharacter)
struct PlayerCharacter
{
    PlayerVtbl* m_vtable;                // 0x00
    uint8_t pad[0xb78 - 0x08];
    void* m_b78;                         // 0xb78
};

// src: reasoned name — resolves an actor's current 3D data.
extern "C" void* FUN_140405e50(void* self) throw();

void* FUN_140e9fe90(PlayerCharacter* self)
{
    if (!self->m_vtable->fn(self))
    {
        if (self->m_b78 != NULL)
            return self->m_b78;
    }
    return FUN_140405e50(self);
}
}   // namespace f4m_140e9fe90

// @f4 0x140e9fed0
namespace f4m_140e9fed0 {
// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x470];
    bool (*m_pfn470)(void* aSelf);  // 0x470
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
    char pad008[0xb70];
    void* m_pB78;       // 0xb78
};

// Returns the current input target.  src: reasoned name
extern "C" void* FUN_140405e50(void* aSelf);

// Returns the current target when the object is ready, otherwise the stored one.
// src: reasoned name
void* FUN_140e9fed0(Self* self)
{
    if (!self->m_pVtbl->m_pfn470(self))
        return self->m_pB78;

    return FUN_140405e50(self);
}
}   // namespace f4m_140e9fed0

// @f4 0x140e9ff10
namespace f4m_140e9ff10 {
// Reasoned: the cached object at 0xb78, or the computed one.
struct FUN_140e9ff10_Object
{
    void* FUN_140405e50();
    void* FUN_140e9ff10(bool cached);

    uint8_t unk000[0xb78];
    void*   cache; // 0xb78
};

void* FUN_140e9ff10_Object::FUN_140e9ff10(bool cached)
{
    if (cached)
        return cache;
    return FUN_140405e50();
}
}   // namespace f4m_140e9ff10

// @f4 0x140e9ff30
namespace f4m_140e9ff30 {
// src: PC_PDB_2019 0x140e9ff30
// PlayerCharacter::Set3D

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* manager, int32_t* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool alignedPool);

inline void DeallocateFromHeap(void* apMemory)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, apMemory, false);
}

class NiNode;

class NiAVObject
{
public:
	virtual ~NiAVObject();
	virtual void DeleteThis();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual NiAVObject* GetAsFadeNode();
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
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void DetachChildFromScene(NiAVObject* apChild);

	bool IsFadeNodeFlagSet() const { return ((m_uFlags >> 14) & 1) != 0; }

	volatile long m_uiRefCount;
	void* m_name;
	void* m_controllers;
	void* m_extra;
	NiNode* m_pkParent;
	uint8_t m_localTransform[0xd8];
	uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
	void FUN_140ec5aa0(NiAVObject* apThirdPerson3D);
	void FUN_140ec58c0(NiAVObject* apThirdPerson3D, const void* apPosition);
};

class BipedAnim
{
public:
	~BipedAnim();

	uint32_t DecRef()
	{
		uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
		if (uiCount == 0)
		{
			this->~BipedAnim();
			DeallocateFromHeap(this);
		}
		return uiCount;
	}

	volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
	void Release()
	{
		if (pObject)
		{
			T* pOld = pObject;
			pObject = 0;
			pOld->DecRef();
		}
	}

	T* pObject;
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
				pOld->DeleteThis();
		}
		return *this;
	}

	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

struct Main
{
	uint8_t unk00[0x100d];
	bool bQuitGame;
};

struct MiscSettings
{
	uint8_t unk00[0x360];
	uint32_t uiFlags;
};

class TESObjectCELL
{
public:
	uint8_t unk00[0x44];
	uint8_t cCellState;
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData
{
public:
	void UnregisterDynamicObject(NiAVObject* apObject);
};
}

class PlayerCamera
{
public:
	void Clear1stPersonCamera3D();
};

class TaskQueueInterface
{
public:
	void QueueNodeDetach(NiAVObject* __restrict apNode);
};

void UpdateManagedByteProperty(void* apOwner, unsigned char aucValue);
void FUN_1428108a0(void* apScene, NiAVObject* apObject, bool abFirst, bool abSecond);

extern Main* DAT_1458cf080;
extern void* DAT_146721b70;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern PlayerCamera* DAT_1458ceb28;
extern MiscSettings* DAT_145a73360;
extern TaskQueueInterface* DAT_145ac64f0;

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();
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
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual NiAVObject* Get3D(bool abFirstPerson) const;
	virtual NiAVObject* Get3D() const;

	uint8_t unk08[0xb0];
	TESObjectCELL* parentCell;
	uint8_t unkC0[0x10];
	float position[3];
};

class Actor : public TESObjectREFR
{
public:
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
};

struct CellArray
{
	void Clear()
	{
		if (kAllocator.data)
		{
			kAllocator.Deallocate();
			kBase.size = 0;
		}
	}

	BSTArrayHeapAllocator kAllocator;
	BSTArrayBase kBase;
};

class PlayerCharacter : public Actor
{
public:
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

	uint8_t unkE0[0x348];
	BSTSmartPointer<BipedAnim> spBiped;
	uint8_t unk430[0x740];
	BSTSmartPointer<BipedAnim> sp1stPersonBipedAnim;
	NiPointer<NiNode> sp1stPerson3D;
	NiAVObject* p1stPersonTorso;
	NiAVObject* p1stPersonEye;
	uint8_t unkB90[0x238];
	CellArray kCells;
};

void PlayerCharacter::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
	if (!apObject)
	{
		if (!DAT_1458cf080->bQuitGame)
		{
			if (sp1stPerson3D)
				FUN_1428108a0(DAT_146721b70, sp1stPerson3D->IsFadeNodeFlagSet() ? sp1stPerson3D->GetAsFadeNode() : 0, true, true);
			if (Get3D(false))
			{
				NiAVObject* p3D = Get3D(false);
				FUN_1428108a0(DAT_146721b70, p3D->IsFadeNodeFlagSet() ? p3D->GetAsFadeNode() : 0, true, true);
			}
		}

		sp1stPersonBipedAnim.Release();
		spBiped.Release();

		if (Get3D(true))
		{
			BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = DAT_1458d0aa8;
			pVisibility->UnregisterDynamicObject(Get3D(true));
		}
		if (Get3D(false))
		{
			BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = DAT_1458d0aa8;
			pVisibility->UnregisterDynamicObject(Get3D(false));
		}

		sp1stPerson3D->FUN_140ec5aa0(TESObjectREFR::Get3D());
	}

	Actor::Set3D(apObject, abQueue3DTasks);

	if (!apObject)
	{
		DAT_1458ceb28->Clear1stPersonCamera3D();
		if (!(static_cast<uint8_t>(DAT_145a73360->uiFlags >> 1) & 1))
			UpdateManagedByteProperty(DAT_1458ceb28, 0);

		if (sp1stPerson3D)
		{
			if (sp1stPerson3D->m_pkParent)
			{
				if (parentCell && parentCell->cCellState == 8 && abQueue3DTasks)
					DAT_145ac64f0->QueueNodeDetach(sp1stPerson3D);
				else
					sp1stPerson3D->m_pkParent->DetachChildFromScene(sp1stPerson3D);
			}
			sp1stPerson3D = 0;
			p1stPersonTorso = 0;
			p1stPersonEye = 0;
		}

		kCells.Clear();
	}
	else
	{
		sp1stPerson3D->FUN_140ec58c0(TESObjectREFR::Get3D(), position);
	}
}
}   // namespace f4m_140e9ff30
