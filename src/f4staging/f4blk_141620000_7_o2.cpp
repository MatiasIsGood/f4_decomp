// src/f4staging/f4blk_141620000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141627180
namespace f4m_141627180 {
struct Obj {
    char m_pad_0x0[0x3b8];
    void* m_value;
};

void FUN_141627180(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141627180

// @f4 0x141627190
namespace f4m_141627190 {
struct Part;
void FUN_1416ff5a0(Part* part);

// An object with an optional part at +0x208.  src: reasoned name
struct Owner {
    char unknown000[0x208];
    Part* part;

    void FUN_141627190();
};

// Hands the part on when there is one.
void Owner::FUN_141627190()
{
    if (part)
        FUN_1416ff5a0(part);
}
}   // namespace f4m_141627190

// @f4 0x141627360
namespace f4m_141627360 {
class BShkbAnimationGraph;

void FUN_141627360(BShkbAnimationGraph*)
{
}
}   // namespace f4m_141627360

// @f4 0x1416277c0
namespace f4m_1416277c0 {
class BShkbAnimationGraph;

void FUN_1416277c0(BShkbAnimationGraph*)
{
}
}   // namespace f4m_1416277c0

// @f4 0x1416277d0
namespace f4m_1416277d0 {
struct hkbPhysicsInterface;
struct RagdollData;
struct RagdollDriver;
struct bhkWorld;

struct RagdollData
{
    uint8_t pad0[0x30];
    short NumBones;
};

struct RagdollDriver
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void* GetBone(int) = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual RagdollData* GetRagdollData() = 0;
};

struct hkbPhysicsInterface
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void RestoreOriginalMass(void*, int, void*) = 0;
};

struct bhkWorld
{
    uint8_t pad0[0x30];
    hkbPhysicsInterface* mPhysicsInterface;
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x1c8];
    uint8_t CharacterInstance[1];
    uint8_t pad1c9[0x47];
    RagdollDriver* pRagdollDriver;
    uint8_t pad218[0x1a0];
    bhkWorld* pPhysicsWorld;

    void FUN_1416277d0();
    __forceinline BShkbAnimationGraph(const BShkbAnimationGraph& rhs_) : pRagdollDriver((&rhs_.pRagdollDriver)[0]), pPhysicsWorld(rhs_.pPhysicsWorld) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(CharacterInstance, rhs_.CharacterInstance, sizeof(CharacterInstance)); memcpy(pad1c9, rhs_.pad1c9, sizeof(pad1c9)); memcpy(pad218, rhs_.pad218, sizeof(pad218)); }
    BShkbAnimationGraph() {}
};

extern "C" void* FUN_141720530(void*, void*, void*, void*) throw();
extern "C" hkbPhysicsInterface* FUN_141720620(void*) throw();
extern "C" void FUN_1417205b0(void*) throw();

void BShkbAnimationGraph::FUN_1416277d0()
{
    
    hkbPhysicsInterface* physicsFromWorld = pPhysicsWorld != 0 ? pPhysicsWorld->mPhysicsInterface : 0;
    int i = 0;
    uint8_t context[0x60];
    FUN_141720530(context, CharacterInstance, physicsFromWorld, 0);
    {
      hkbPhysicsInterface* physicsInterface = FUN_141720620(context);
      RagdollDriver* ragdoll = pRagdollDriver;
      if (physicsInterface != 0 && ragdoll != 0)
      {
          RagdollData* ragdollData = ragdoll->GetRagdollData();
          auto* fieldPtr1 = &ragdollData->NumBones;
          const int& numBones = (fieldPtr1)[0];
          if (numBones > 0)
          {
              for (; i < numBones; ++i)
              {
                  void* bone = ragdoll->GetBone(i);
                  physicsInterface->RestoreOriginalMass(bone, 1, ragdoll);
              }
          }
      }
      FUN_1417205b0(context);
    }
}
}   // namespace f4m_1416277d0

// @f4 0x1416278b0
namespace f4m_1416278b0 {
struct BodyId
{
    int32_t index;
};

struct CollisionBody
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint16_t flags;

    enum { Disabled = 0x80 };
};

struct PhysicsWorld;
struct BodyList
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    PhysicsWorld* world;
    BodyId* ids;
    int32_t count;

    BodyId* Begin() const { return ids; }
};

struct PhysicsCollection
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    BodyList* bodies;
};

PhysicsCollection* FUN_141734f80(PhysicsCollection* collection);
CollisionBody* FUN_141d7f280(PhysicsWorld* world, const BodyId& id);

inline CollisionBody* ResolveBody(PhysicsCollection* collection, const BodyId& source)
{
    BodyId id = source;
    BodyList* bodies = collection->bodies;
    PhysicsWorld* world = bodies->world;
    return FUN_141d7f280(world, id);
}

struct PhysicsOwner
{
    PhysicsCollection* GetCollection() const
    {
        const size_t collectionOffset = 0x210;
        return *reinterpret_cast<PhysicsCollection* const*>(reinterpret_cast<const char*>(this) + collectionOffset);
    }

    void FUN_1416278b0(bool enabled);
};

void PhysicsOwner::FUN_1416278b0(bool enabled)
{
    PhysicsCollection* collection = FUN_141734f80(GetCollection());
    if (collection && collection->bodies)
    {
        BodyList* bodies = collection->bodies;
        BodyId* body = bodies->Begin();
        BodyId* end = body + bodies->count;
        for (; body != end; ++body)
        {
            CollisionBody* entry = ResolveBody(collection, *body);
            if (entry)
            {
                if (!enabled)
                {
                    entry->flags |= CollisionBody::Disabled;
                }
                else
                {
                    entry->flags &= static_cast<uint16_t>(~CollisionBody::Disabled);
                }
            }
        }
    }
}
}   // namespace f4m_1416278b0

// @f4 0x141627970
namespace f4m_141627970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}

    int m_enum;
};

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject, reduced)
class hkReferencedObject
{
public:
    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    static void operator delete(void* p, size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes); }

    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkHandle)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpWorld
{
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

class hknpAction : public hkReferencedObject
{
};

// src: Havok (hknpActionManager)
class hknpActionManager
{
public:
    hkResult addAction(hknpAction* action);
};

// hknpBSWorld::getActionManager (src: PC_PDB_2019; not bound in the symbol map yet)
hknpActionManager* FUN_141d6d880(hknpBSWorld* apWorld) throw();

// src: Havok (hknpEaseConstraintsAction)
class hknpEaseConstraintsAction : public hknpAction
{
public:
    void loosenConstraints(const hknpWorld& world);
    void restoreConstraints(const hknpWorld& world, float duration);
};

// src: PC_PDB_2019 (hknpSafeEaseConstraintsAction)
class hknpSafeEaseConstraintsAction : public hknpEaseConstraintsAction
{
public:
    hknpSafeEaseConstraintsAction(hknpBSWorld* apWorld, const hknpConstraintId* apConstraintIds, int aiNumConstraints);

    char unk10[0x58 - 0x10];    // fields of the action, not used here (0x58 bytes in all)
};

// src: Havok (hknpRagdoll, reduced)
class hknpRagdoll
{
public:
    char unk00[0x18];
    hknpBSWorld* m_world;                       // 18
    char unk20[0x10];
    hknpConstraintId* m_constraintIds;          // 30 (hkArray data)
    int m_numConstraintIds;                     // 38 (hkArray size)
};

class hkbRagdollInterface;

// src: Havok (hkbnpRagdollInterface, reduced)
class hkbnpRagdollInterface
{
public:
    char unk00[0x18];
    hknpRagdoll* m_ragdoll;                     // 18
};

// src: PC_PDB_2019 (BSRagdollUtils)
namespace BSRagdollUtils
{
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apInterface);
}

// src: Havok (hkbCharacter, reduced)
class hkbCharacter
{
public:
    char unk00[0x48];
    hkbRagdollInterface* m_ragdollInterface;    // 48
};

// src: PC_PDB_2019 (BShkbAnimationGraph, reduced)
class BShkbAnimationGraph
{
private:
    virtual void EaseInConstraintsImpl(float afDuration) throw();

public:
    char unk08[0x1c8 - 0x08];
    hkbCharacter CharacterInstance;             // 1c8
};

// src: PC_PDB_2019 0x141627970
// Eases the ragdoll's constraints back in over the given time through a one-shot physics action.
void BShkbAnimationGraph::EaseInConstraintsImpl(float afDuration) throw()
{
    hkbnpRagdollInterface* pInterface = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (pInterface)
    {
        hknpRagdoll* pRagdoll = pInterface->m_ragdoll;
        if (pRagdoll)
        {
            hknpBSWorld* pWorld = pRagdoll->m_world;
            if (pWorld)
            {
                hknpSafeEaseConstraintsAction* pAction =
                    new hknpSafeEaseConstraintsAction(pWorld, pRagdoll->m_constraintIds, pRagdoll->m_numConstraintIds);
                pAction->loosenConstraints(*pWorld);
                pAction->restoreConstraints(*pWorld, afDuration);
                FUN_141d6d880(pWorld)->addAction(pAction);
                pAction->removeReference();
            }
        }
    }
}
}   // namespace f4m_141627970

// @f4 0x141627a70
namespace f4m_141627a70 {
class BShkbAnimationGraph;

void FUN_141627a70(BShkbAnimationGraph*)
{
}
}   // namespace f4m_141627a70

// @f4 0x141627a80
namespace f4m_141627a80 {
class BShkbAnimationGraph;

void FUN_141627a80(BShkbAnimationGraph*)
{
}
}   // namespace f4m_141627a80

// @f4 0x141627a90
namespace f4m_141627a90 {
// src: RTTI / symbols in the executable
extern "C" void* FUN_141734f80(void* ragdoll);
extern "C" void FUN_1414b2d30(void* world, uint32_t bodyId, void* aabb);

struct Aabb
{
    __m128 min;
    __m128 max;
};
struct RagdollData
{
    char        pad[0x18];
    void*       world;
    uint32_t*   bodyIds;
    int32_t     count;
};
struct Interface
{
    char pad[0x18];
    RagdollData* data;
};
struct Graph
{
    char pad[0x210];
    void* ragdoll;
};

void FUN_141627a90(Graph* self, Aabb& out)
{
    void* iface = FUN_141734f80(self->ragdoll);
    if (!iface)
        return;
    RagdollData* data = ((Interface*)iface)->data;
    if (!data)
        return;
    uint32_t* begin = data->bodyIds;
    void* world = data->world;
    uint32_t* end = begin + data->count;
    for (; begin != end; ++begin) {
        Aabb body;
        FUN_1414b2d30(world, *begin, &body);
        out.min = _mm_min_ps(out.min, body.min);
        out.max = _mm_max_ps(out.max, body.max);
    }
}
}   // namespace f4m_141627a90

// @f4 0x141627b30
namespace f4m_141627b30 {
extern "C" void* FUN_141734f80(void*);
void FUN_141627b30(const void* self, void** outWorld, void** outBh) {
    void* rag = *(void**)((const char*)self + 0x210);
    void* iface = FUN_141734f80(rag);
    if (iface && *(void**)((char*)iface + 0x18)) {
        void* vt = *(void**)iface;
        void** v2 = (void**)vt;
        if (((bool(__fastcall*)(void*))v2[4])(iface)) {
            void* p = *(void**)((char*)iface + 0x18);
            *outWorld = *(void**)((char*)p + 0x18);
        }
    }
    *outBh = *(void**)((const char*)self + 0x3b8);
}
}   // namespace f4m_141627b30

// @f4 0x141627bb0
namespace f4m_141627bb0 {
// src: reasoned layout from this function's three offsets
struct Owner_141627bb0 {
    char unk000[0x1c8];
    char first[0xd8];    // 1c8
    char second[0xe8];   // 2a0
    void* value;         // 388
};

void* FUN_141628a00(void* first, void* value, void* second);

// src: reasoned; FUN_141628a00 on the +0x1c8 part with the +0x388 pointer and the +0x2a0 part. Name unknown.
void* FUN_141627bb0(Owner_141627bb0* owner)
{
    return FUN_141628a00(owner->first, owner->value, owner->second);
}
}   // namespace f4m_141627bb0

// @f4 0x141627bd0
namespace f4m_141627bd0 {
struct Object;
class Type1_210;

struct Object
{
	char pad00[0x210];
	Type1_210* p210;
	char pad218[0x1a0];
	unsigned __int64 u3b8;
};

class Type1_210
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned char V4();
};

unsigned __int64 FUN_141734f80(Type1_210*);

unsigned char FUN_141627bd0(Object* apThis)
{
	if (apThis->u3b8)
	{
	unsigned __int64 r0 = FUN_141734f80(apThis->p210);
	if (r0)
	{
	unsigned char r1 = apThis->p210->V4();
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141627bd0

// @f4 0x141627c20
namespace f4m_141627c20 {
// src: PC_PDB_2019 0x141627c20

extern "C" __declspec(thread) char DAT_146a8d539;
extern "C" unsigned long DAT_145b02960; // hkMemoryRouter::s_memoryRouter slot

class hkbRagdollInterface;
class hknpRagdollData;
class hkbnpRagdollInterface;

extern "C" {
hkbnpRagdollInterface* __cdecl FUN_141734f80(void* p);
hknpRagdollData* __cdecl FUN_141736e70(hkbnpRagdollInterface* p);
void __cdecl FUN_141d6d890(void* p);
void __cdecl FUN_141d6d8b0(void* p);
void __cdecl FUN_141d6d8f0(void* p);
void __cdecl FUN_14187efe0(void* character, hkbRagdollInterface* iface);
}

struct PhysicsInterface
{
    char m_pad00[0x18];
    void* m_world;
};

class hkbnpRagdollInterface
{
public:
    char m_pad00[0x18];
    PhysicsInterface* m_physicsInterface;
};

class hkbnpSerializedRagdollInterface : public hkReferencedObject
{
};
extern "C" hkbnpSerializedRagdollInterface* __cdecl FUN_141734ad0(void* mem, hknpRagdollData* data);

struct Character
{
    char m_pad00[0x48];
    void* m_physicsWorld;
};

class BShkbAnimationGraph
{
    char m_pad00[0x1c0];
public:
    Character m_character;
private:
    virtual void ReleaseRagdollImpl();
};

// src: PC_PDB_2019 0x141627c20
void BShkbAnimationGraph::ReleaseRagdollImpl()
{
    hkbnpRagdollInterface* iface = FUN_141734f80(m_character.m_physicsWorld);
    if (!iface || !iface->m_physicsInterface)
        return;

    hknpRagdollData* data = FUN_141736e70(iface);

    void* worldForLock = iface->m_physicsInterface->m_world;
    int mode = 1;

    if (!DAT_146a8d539)
    {
        if (worldForLock)
            FUN_141d6d890(worldForLock);
    }
    else
    {
        worldForLock = 0;
        mode = 2;
    }

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    hkMemoryAllocator& allocator = router->heap();
    void* mem = 0;
    void* newIface = 0;
    if ((mem = allocator.blockAlloc(0x18)) != 0)
        newIface = FUN_141734ad0(mem, data);

    FUN_14187efe0(&m_character, (hkbRagdollInterface*)newIface);

    hkbnpSerializedRagdollInterface* ser = (hkbnpSerializedRagdollInterface*)newIface;
    if (ser->getMemorySizeAndFlags() != 0)
        ser->removeReference();

    if (worldForLock)
    {
        if (mode == 0)
            FUN_141d6d8f0(worldForLock);
        else
            FUN_141d6d8b0(worldForLock);
    }
}
}   // namespace f4m_141627c20

// @f4 0x141627d60
namespace f4m_141627d60 {
void* FUN_141734f80(void* source);
void FUN_1417374e0(void* item, bool flag);

struct Object_141627d60 {
    char unk000[0x210];
    void* source;  // 210
};

// src: reasoned; FUN_1417374e0 with the flag on what FUN_141734f80 finds for the +0x210 source. Name unknown.
void FUN_141627d60(const Object_141627d60* object, bool flag)
{
    void* item = FUN_141734f80(object->source);
    if (item) {
        FUN_1417374e0(item, flag);
    }
}
}   // namespace f4m_141627d60

// @f4 0x141627da0
namespace f4m_141627da0 {
class BShkbAnimationGraph;
class hkbBehaviorGraph { public: uint8_t pad[0x30]; BShkbAnimationGraph* m_userData; };
class hkbCharacter { public: uint8_t pad[0x80]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext { public: hkbCharacter* m_character; hkbBehaviorGraph* m_behavior; };
namespace BShkbAnimationGraphHelpers {
// src: PC_PDB_2019 0x141627da0
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext) {
hkbBehaviorGraph* p = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph; return p ? p->m_userData : 0;
}
}
}   // namespace f4m_141627da0

// @f4 0x141627dd0
namespace f4m_141627dd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_141627dd0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_141627dd0

// @f4 0x141627de0
namespace f4m_141627de0 {
extern float DAT_14382b518;

float FUN_141627de0()
{
    return DAT_14382b518;
}
}   // namespace f4m_141627de0

// @f4 0x141627df0
namespace f4m_141627df0 {
void* FUN_141627df0(void* value)
{
    return value;
}
}   // namespace f4m_141627df0

// @f4 0x141627ef0
namespace f4m_141627ef0 {
// Layout of the Havok 2014 skeleton and skeleton mapper (only the used fields are named).
class hkaSkeleton
{
public:
    char pad00[0x18];
    hkArray<short, hkContainerHeapAllocator> m_parentIndices; // 0x18
};

struct hkaSkeletonMapperData
{
    struct SimpleMapping
    {
        short m_boneA;
        short m_boneB;
        __m128 m_aFromBTransform[3];
    };

    const hkaSkeleton* m_skeletonA;                                      // 0x00
    const hkaSkeleton* m_skeletonB;                                      // 0x08
    char pad10[0x30];
    hkArray<SimpleMapping, hkContainerHeapAllocator> m_simpleMappings;   // 0x40
};

class hkaSkeletonMapper
{
public:
    char pad00[0x10];
    hkaSkeletonMapperData m_mapping; // 0x10
};

namespace BShkbUtils
{
    bool GetRootIndex(const hkaSkeleton& arSkeleton, short& arRootIdx);
}

class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& arSkeleton, short asStart, short asEnd,
                               hkArray<short, hkContainerHeapAllocator>& arBoneChain);
};

// Returns the bone that the first matching simple mapping assigns to asBone, or -1.
static inline short FindMappedBone(const hkaSkeletonMapperData& arData, short asBone)
{
    short sResult = -1;
    for (int i = 0; i < arData.m_simpleMappings.getSize() && sResult == -1; ++i)
    {
        if (arData.m_simpleMappings[i].m_boneA == asBone)
            sResult = arData.m_simpleMappings[i].m_boneB;
    }
    return sResult;
}

namespace
{
    // src: PC_PDB_2019 0x141627ef0
    bool FindRootRagdollBoneChain(const hkaSkeletonMapper& arRagdollToAnimMapper,
                                  hkArray<short, hkContainerHeapAllocator>& arBoneChainOutA)
    {
        short sragdollRootIdx = -1;
        short sAnimBone = -1;
        const hkaSkeletonMapperData& data = arRagdollToAnimMapper.m_mapping;
        if (!data.m_skeletonA || !data.m_skeletonB)
            return false;
        if (!BShkbUtils::GetRootIndex(*data.m_skeletonA, sragdollRootIdx) || sragdollRootIdx == -1)
            return false;
        sAnimBone = FindMappedBone(data, sragdollRootIdx);
        if (sAnimBone == -1)
            return false;
        const hkaSkeleton* pAnim = data.m_skeletonB;
        short sRoot = sAnimBone;
        for (short sParent = pAnim->m_parentIndices[sAnimBone]; sParent != -1; sParent = pAnim->m_parentIndices[sParent])
        {
            sRoot = sParent;
        }
        // Q14: explicit true/false returns instead of returning the hkBool conversion directly.
        if (hkaSkeletonUtils::getBoneChain(*pAnim, sRoot, sAnimBone, arBoneChainOutA))
            return true;
        return false;
    }
}
}   // namespace f4m_141627ef0
