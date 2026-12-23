// src/f4staging/f4blk_141bd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141bde020
namespace f4m_141bde020 {
class NiNode;
class NiAVObject;

class NiCollisionData
{
public:
    void* GetWorldVertices() const { return m_pkWorldVertex; }

    void FUN_141be04b0();   // NiCollisionData::UpdateWorldVertices
    void FUN_141be04c0();   // the second UpdateWorldVertices (named the same in the PDB)
    void CreateOBB(int iBinSize);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pkRoot1, NiAVObject* pkRoot2, NiAVObject* pkObj1, NiAVObject* pkObj2, int iMaxDepth1, int iMaxDepth2, bool& bCollision);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* m_pkWorldVertex;
};

class NiAVObject
{
public:
    uint64_t m_data[32];
    NiCollisionData* m_spCollisionObject;
};

class NiCollisionGroup
{
public:
    class Record
    {
    public:
        NiAVObject* GetRoot() const { return m_pkRoot; }
        NiAVObject* GetAVObject() const { return m_pkObject; }
        int GetMaxDepth() const { return m_iMaxDepth; }
        int GetBinSize() const { return m_iBinSize; }

        bool m_bLocked;
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

inline NiCollisionData* NiGetCollisionData(NiAVObject* pkObj)
{
    return pkObj->m_spCollisionObject;
}

namespace NiCollisionTraversals
{
    int Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision);
}

// src: PC_PDB_2019 0x141bde020
int NiCollisionTraversals::Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkObj2);

    if (!pkData1->GetWorldVertices())
        pkData1->FUN_141be04b0();
    if (!pkData2->GetWorldVertices())
        pkData2->FUN_141be04b0();
    pkData1->FUN_141be04c0();
    pkData2->FUN_141be04c0();

    pkData1->CreateOBB(kRecord0.GetBinSize());
    pkData2->CreateOBB(kRecord1.GetBinSize());

    return pkData1->FindOBBCollisions(fDeltaTime, pkData2, kRecord0.GetRoot(), kRecord1.GetRoot(), kRecord0.GetAVObject(), kRecord1.GetAVObject(), kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision);
}
}   // namespace f4m_141bde020

// @f4 0x141bde110
namespace f4m_141bde110 {
// src: PC_PDB_2019 0x141bde110 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiCollisionData;

// src: PDB 1.10.155 (member)
template <class Pointee>
class NiPointer
{
public:
    operator Pointee*() const { return m_pObject; }

private:
    Pointee* m_pObject;
};

// src: PDB 1.10.155 (class): only its size is known here
class NiCollisionObject
{
private:
    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (members, GetCollisionObject): only the collision object is used here
class NiAVObject
{
public:
    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown000[0x100];
    NiPointer<NiCollisionObject> m_spCollisionObject;
};

// src: PDB 1.10.155 (nested classes, members, the accessors used here)
class NiCollisionGroup
{
public:
    class Intersect;

    class Record
    {
    public:
        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

    private:
        bool m_bLocked;
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

// src: PDB 1.10.155 (base, members, GetWorldVertices, CreateOBB, FindOBBCollisions and its parameters)
class NiCollisionData : public NiCollisionObject
{
public:
    const NiPoint3* GetWorldVertices() const { return m_pkWorldVertex; }

    void CreateOBB(int binSize);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pThisRoot, NiAVObject* pOtherRoot,
                          NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth,
                          bool& bCollision);

private:
    uint8_t unknown018[0x48];
    NiPoint3* m_pkWorldVertex;
    NiPoint3* m_pkWorldNormal;
    uint8_t unknown070[0x8];
};

// NiCollisionData::UpdateWorldVertices (src: PDB 1.10.155), which the shared map does not name: the collision data's
// world vertices brought up to its object's transform
void FUN_141be04c0(NiCollisionData* collisionData);

namespace NiCollisionUtils
{
    // src: PDB 1.10.155 (parameters)
    int TriToBndVolFindIntersect(float fTime, NiAVObject* pkTBG, NiAVObject* pkOther, bool bCalcNormals,
                                 NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

namespace NiCollisionTraversals
{
    // The contacts of pkObj1 and pkObj2: through their bounding-box trees, built just in time over their current world
    // vertices, when both have world vertices; otherwise through the triangles of the first against the bounding
    // volume of the second.
    int Find_OBBvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0,
                      NiCollisionGroup::Record& kRecord1, bool bNormals, NiCollisionGroup::Intersect& kIntr,
                      bool& bCollision)
    {
        NiCollisionData* firstData = static_cast<NiCollisionData*>(pkObj1->GetCollisionObject());
        NiCollisionData* secondData = static_cast<NiCollisionData*>(pkObj2->GetCollisionObject());

        if (firstData->GetWorldVertices() && secondData->GetWorldVertices())
        {
            FUN_141be04c0(firstData);
            FUN_141be04c0(secondData);

            firstData->CreateOBB(kRecord0.GetBinSize());
            secondData->CreateOBB(kRecord1.GetBinSize());

            return firstData->FindOBBCollisions(fDeltaTime, secondData, kRecord0.GetRoot(), kRecord1.GetRoot(),
                                                kRecord0.GetAVObject(), kRecord1.GetAVObject(),
                                                kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision);
        }

        return NiCollisionUtils::TriToBndVolFindIntersect(fDeltaTime, pkObj1, pkObj2, true, kIntr, bCollision);
    }
}
}   // namespace f4m_141bde110

// @f4 0x141bde230
namespace f4m_141bde230 {
struct NiAVObject;
struct Entry;
struct Node;
struct Item;

struct NiAVObject
{
    uint8_t unknown000[0x100];
    Node* unknown100;
};

struct Entry
{
    uint8_t unknown000[0x100];
    Item* unknown100;
};

struct Node
{
    uint8_t unknown000[0x60];
    int64_t unknown060;
};

struct Item
{
    uint8_t unknown000[0x60];
    int64_t unknown060;
};

void FUN_141be04b0(void*);  // NiCollisionData::CreateWorldVertices (src: PDB 1.10.155)
void FUN_141be04c0(void*);  // NiCollisionData::UpdateWorldVertices (src: PDB 1.10.155)
int FUN_141be16f0(float, NiAVObject*, Entry*, bool, void*, void*);  // NiCollisionUtils::TriTriFindIntersect (src: PDB 1.10.155)

namespace NiCollisionTraversals {
    int Find_TRIvsTRI(float, NiAVObject*, Entry*, bool, void*, void*);
}

// src: PDB 1.10.155 (function name, parameter names, class names)
int NiCollisionTraversals::Find_TRIvsTRI(float deltaTime, NiAVObject* obj1, Entry* obj2, bool normals, void* intr, void* collision)
{
    Node* node;
    Item* item;
    int value;

    node = obj1->unknown100;
    item = obj2->unknown100;
    if (node->unknown060 == 0)
    {
        FUN_141be04b0(node);
    }
    if (item->unknown060 == 0)
    {
        FUN_141be04b0(item);
    }
    FUN_141be04c0(node);
    FUN_141be04c0(item);
    value = FUN_141be16f0(deltaTime, obj1, obj2, true, intr, collision);
    return value;
}
}   // namespace f4m_141bde230

// @f4 0x141bde2d0
namespace f4m_141bde2d0 {
struct Arg1;
struct Arg2;
struct Arg4;
struct Arg5;
struct Type4_100;
struct Type5_100;

struct Arg1
{
	char pad00[0x100];
	Type5_100* p100;
};

struct Arg2
{
	char pad00[0x100];
	Type4_100* p100;
};

struct Member20_Arg4
{
	char data[0x4];
};

struct Member24_Arg4
{
	char data[0xc];
};

struct Member30_Arg4
{
	char data[0xc];
};

struct Member3c_Arg4
{
	char data[0x8];
};

struct Arg4
{
	char pad00[0x20];
	Member20_Arg4 k20;
	Member24_Arg4 k24;
	Member30_Arg4 k30;
	Member3c_Arg4 k3c;
};

struct Arg5
{
	unsigned char u0;
};

struct Type4_100
{
	char pad00[0x30];
	unsigned int u30;
};

struct Type5_100
{
	char pad00[0x30];
	unsigned int u30;
};

unsigned char FUN_141be1360(void*, Arg1*, Arg2*, void*, void*, unsigned char, void*, void*);
unsigned int FUN_141be0720(Type5_100*, Arg4*, unsigned int, unsigned int);

unsigned int FUN_141bde2d0(void*, Arg1* apArg1, Arg2* apArg2, unsigned char auiArg3, Arg4* apArg4, Arg5* apArg5)
{
	Type5_100* v0 = apArg1->p100;
	Type4_100* v1 = apArg2->p100;
	unsigned char r0 = FUN_141be1360(&apArg4->k30, apArg1, apArg2, &apArg4->k20, &apArg4->k24, (unsigned char)((unsigned char)auiArg3), &apArg4->k30, &apArg4->k3c);
	if ((unsigned char)r0)
	{
	apArg5->u0 = 1;
	return FUN_141be0720(v0, apArg4, v0->u30, v1->u30);

	}
	return 0;
}
}   // namespace f4m_141bde2d0

// @f4 0x141bde370
namespace f4m_141bde370 {
struct CollisionState {
    uint32_t GetLayer() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x30); }
    int FUN_141be0930(uint32_t layerA, uint32_t layerB);
};

struct CollisionBody {
    CollisionState* GetState() const {
        return *reinterpret_cast<CollisionState* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100);
    }
};

bool FUN_141be1240(float time, CollisionBody* bodyA, CollisionBody* bodyB);

// Tests the pair at the given time; reports a contact and whether the pair's layers collide.
int FUN_141bde370(float time, CollisionBody* bodyA, CollisionBody* bodyB, bool* contact) {
    if (FUN_141be1240(time, bodyA, bodyB)) {
        *contact = true;
        CollisionState* state = bodyA->GetState();
        if (state->FUN_141be0930(state->GetLayer(), bodyB->GetState()->GetLayer()) == 1)
            return 1;
    }
    return 0;
}
}   // namespace f4m_141bde370

// @f4 0x141bde3e0
namespace f4m_141bde3e0 {
class NiAVObject;

class NiCollisionData
{
public:
	void FUN_141be04b0();  // builds the model data
	void FUN_141be04c0();  // updates the world data
	void CreateOBB(int iBinaryOBBLevel);
	bool TestOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pkRoot0, NiAVObject* pkRoot1, int iMaxDepth0, int iMaxDepth1);

	uint8_t unk00[0x60];
	void* m_pkModelData;  // 60
};

class NiAVObject
{
public:
	uint8_t unk00[0x100];
	NiCollisionData* m_spCollisionObject;  // 100
};

namespace NiCollisionGroup
{
	struct Record
	{
		uint64_t unk00;          // 00
		uint64_t unk08;          // 08
		NiAVObject* m_pkRoot;    // 10
		int m_iMaxDepth;         // 18
		int m_iBinaryOBBLevel;   // 1C
	};
}

namespace NiCollisionTraversals
{
	bool Test_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);

	// src: PC_PDB_2019 0x141bde3e0
	bool Test_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
	{
		NiCollisionData* pkData0 = pkObj1->m_spCollisionObject;
		NiCollisionData* pkData1 = pkObj2->m_spCollisionObject;
		if (!pkData0->m_pkModelData)
			pkData0->FUN_141be04b0();
		if (!pkData1->m_pkModelData)
			pkData1->FUN_141be04b0();
		pkData0->FUN_141be04c0();
		pkData1->FUN_141be04c0();
		pkData0->CreateOBB(kRecord0.m_iBinaryOBBLevel);
		pkData1->CreateOBB(kRecord1.m_iBinaryOBBLevel);
		NiAVObject* pkRoot0 = kRecord0.m_pkRoot;
		NiAVObject* pkRoot1 = kRecord1.m_pkRoot;
		const int iDepth0 = kRecord0.m_iMaxDepth;
		const int iDepth1 = kRecord1.m_iMaxDepth;
		return pkData0->TestOBBCollisions(fDeltaTime, pkData1, pkRoot0, pkRoot1, iDepth0, iDepth1);
	}
}
}   // namespace f4m_141bde3e0

// @f4 0x141bde4b0
namespace f4m_141bde4b0 {
// src: PC_PDB_2019 0x141bde4b0 (declaration types; members are read and written at byte offsets)

bool FUN_141be0b90(uint8_t*, float, uint8_t*, uint8_t*, uint8_t*, int32_t, int32_t);
void FUN_141be04b0(uint64_t);
void FUN_141be04c0(uint64_t);
void FUN_141be0b50(uint8_t*, int32_t);

bool FUN_141bde4b0(float a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t t0;
    uint64_t t1;
    uint32_t t2;
    uint32_t t3;
    uint64_t t4;
    uint64_t t5;
    bool r6;
    t0 = *(uint64_t*)(a1 + 0x100);
    t1 = *(uint64_t*)(a2 + 0x100);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x60) == (uint64_t)0)) {
        FUN_141be04b0(t0);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x60) == (uint64_t)0)) {
        FUN_141be04b0(t1);
    }
    FUN_141be04c0(t0);
    FUN_141be04c0(t1);
    FUN_141be0b50((uint8_t*)t0, (int32_t)*(uint32_t*)(a3 + 0x1c));
    FUN_141be0b50((uint8_t*)t1, (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x1c));
    t2 = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x18);
    t3 = *(uint32_t*)(a3 + 0x18);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)a4 + 0x10);
    t5 = *(uint64_t*)(a3 + 0x10);
    r6 = FUN_141be0b90((uint8_t*)t0, a0, (uint8_t*)t1, (uint8_t*)t5, (uint8_t*)t4, (int32_t)t3, (int32_t)t2);
    return r6;
}
}   // namespace f4m_141bde4b0

// @f4 0x141bde580
namespace f4m_141bde580 {
// The collision object reached through each source.  src: reasoned name
struct CollisionObject { uint8_t m_pad00[0x60]; void* m_field60; };
// A collision source: its object pointer sits at +0x100.  src: reasoned name
struct CollisionSource { uint8_t m_pad00[0x100]; CollisionObject* m_object; };
// The per-source transform parameters.  src: reasoned name
struct TransformParams { uint8_t m_pad00[0x10]; void* m_field10; uint32_t m_field18; uint32_t m_field1c; };
// The extra argument used by the general intersection routine.  src: reasoned name
struct ExtraParams { uint8_t m_pad00[0x10]; };

// Updates the object before the intersection test.  src: traced callee
extern "C" void FUN_141be04c0(CollisionObject* object);
// Stores a per-object value used by the test.  src: traced callee
extern "C" void FUN_141be0b50(CollisionObject* object, uint32_t value);
// Runs the narrow-phase intersection test.  src: traced callee
extern "C" bool FUN_141be0b90(CollisionObject* first, float distance,
                              CollisionObject* second, void* firstData,
                              void* secondData, uint32_t firstExtra,
                              uint32_t secondExtra);
// Runs the general intersection test.  src: traced callee
extern "C" bool FUN_141be18d0(float distance, CollisionSource* first,
                              CollisionSource* second, ExtraParams* extra);

// Tests two collision sources against each other, using the quick path when
// both objects have their bounding data.  src: reasoned name
int TestIntersection(float distance, CollisionSource* first,
                      CollisionSource* second, TransformParams* firstParams,
                      TransformParams* secondParams, ExtraParams* extra)
{
    CollisionObject* objectA = first->m_object;
    CollisionObject* objectB = second->m_object;

    if (objectA->m_field60 == 0 || objectB->m_field60 == 0)
        return FUN_141be18d0(distance, first, second, extra);

    FUN_141be04c0(objectA);
    FUN_141be04c0(objectB);
    FUN_141be0b50(objectA, firstParams->m_field1c);
    FUN_141be0b50(objectB, secondParams->m_field1c);

    void* firstData = firstParams->m_field10;
    void* secondData = secondParams->m_field10;
    uint32_t firstExtra = firstParams->m_field18;
    uint32_t secondExtra = secondParams->m_field18;
    return FUN_141be0b90(objectA, distance, objectB, firstData, secondData,
                         firstExtra, secondExtra);
}
}   // namespace f4m_141bde580

// @f4 0x141bde650
namespace f4m_141bde650 {
struct Arg1;
struct Type1_100;
struct Arg2;
struct Type3_100;

struct Arg1
{
	char pad00[0x100];
	Type1_100* p100;
};

struct Type1_100
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg2
{
	char pad00[0x100];
	Type3_100* p100;
};

struct Type3_100
{
	char pad00[0x60];
	unsigned __int64 u60;
};

void FUN_141be04b0(void*);
void FUN_141be04c0(void*);
void FUN_141be1580(float, Arg1*, Arg2*, unsigned __int64);

void FUN_141bde650(float afArg0, Arg1* apArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Type1_100* v0 = (Type1_100*)apArg1->p100;
	Type3_100* v1 = (Type3_100*)apArg2->p100;
	if (!apArg1->p100->u60)
	{
	FUN_141be04b0(v0);
	}
	if (!v1->u60)
	{
	FUN_141be04b0(v1);
	}
	FUN_141be04c0(v0);
	FUN_141be04c0(v1);
	FUN_141be1580(afArg0, apArg1, apArg2, auiArg3);
}
}   // namespace f4m_141bde650

// @f4 0x141bde6f0
namespace f4m_141bde6f0 {
uint8_t FUN_141be18d0();

int FUN_141bde6f0() { return FUN_141be18d0(); }
}   // namespace f4m_141bde6f0

// @f4 0x141bde710
namespace f4m_141bde710 {
struct NiAVObject;
struct Entry;
struct Node;
struct Item;

struct NiAVObject
{
    uint8_t unknown000[0x100];
    Entry* unknown100;
};

struct Entry
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

struct Node
{
    uint8_t unknown000[0x100];
    Item* unknown100;
};

struct Item
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

int FUN_141be0930(Entry*, uint32_t, uint32_t);
bool FUN_141be1240(float, NiAVObject*, Node*);  // NiCollisionUtils::BoundingVolumeTestIntersect (src: PDB 1.10.155)

namespace NiCollisionTraversals {
    int Test_ABVvsABV(float, NiAVObject*, Node*, uint8_t*);
}

// src: PDB 1.10.155 (function name, parameter names, class names)
int NiCollisionTraversals::Test_ABVvsABV(float deltaTime, NiAVObject* obj1, Node* obj2, uint8_t* collision)
{
    bool flag;
    int value;

    flag = FUN_141be1240(deltaTime, obj1, obj2);
    if (flag)
    {
        *collision = 1;
        value = FUN_141be0930(obj1->unknown100, obj1->unknown100->unknown030, obj2->unknown100->unknown030);
        if (value == 1)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141bde710

// @f4 0x141bde790
namespace f4m_141bde790 {
class NiAVObject;

class NiCollisionGroup
{
public:
    class Record
    {
    public:
        enum IntersectCacheMode
        {
        };

        bool m_bLocked;                        // +0x0
        IntersectCacheMode m_eIntersectCache;  // +0x4
        NiAVObject* m_pkRoot;                  // +0x8
        NiAVObject* m_pkObject;                // +0x10
        int32_t m_iMaxDepth;                   // +0x18
        int32_t m_iBinSize;                    // +0x1c
    };

    class Intersect
    {
    public:
        NiAVObject* pkRoot0;            // +0x0
        NiAVObject* pkRoot1;            // +0x8
        NiAVObject* pkObj0;             // +0x10
        NiAVObject* pkObj1;             // +0x18
        float fTime;                    // +0x20
        NiPoint3 kPoint;                // +0x24
        NiPoint3 kNormal0;              // +0x30
        NiPoint3 kNormal1;              // +0x3c
        const NiPoint3** appkTri1;      // +0x48
        const NiPoint3** appkTri2;      // +0x50
    };
};

class NiCollisionData
{
public:
    enum CollisionTest
    {
        OBB_OBB,
        OBB_TRI,
        OBB_ABV,
        OBB_NIBOUND,
        TRI_TRI,
        TRI_ABV,
        TRI_NIBOUND,
        ABV_ABV,
        ABV_NIBOUND,
        NIBOUND_NIBOUND
    };

    static CollisionTest GetCollisionTestType(NiAVObject* pkObj0, NiAVObject* pkObj1);
};

namespace NiCollisionUtils
{
    int TriToBndVolFindIntersect(float fTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

namespace NiCollisionTraversals
{
    int Find_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    int Find_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, NiCollisionGroup::Record& kRecord0,
        NiCollisionGroup::Record& kRecord1, bool& bCollision);
    int Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, NiCollisionGroup::Record& kRecord0,
        NiCollisionGroup::Record& kRecord1, bool& bCollision);
    int Find_OBBvsABV(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, NiCollisionGroup::Record& kRecord0,
        NiCollisionGroup::Record& kRecord1, bool bCalcNormals, NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    int Find_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    int Find_ABVvsABV(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);

    int HandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

// src: PC_PDB_2019 0x141bde790
int NiCollisionTraversals::HandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, NiCollisionGroup::Intersect& kIntr, bool& bCollision)
{
    bCollision = false;

    NiAVObject* pkObj0 = kRecord0.m_pkObject;
    NiAVObject* pkObj1 = kRecord1.m_pkObject;

    kIntr.pkRoot0 = kRecord0.m_pkRoot;
    kIntr.pkObj0 = kRecord0.m_pkObject;
    kIntr.pkRoot1 = kRecord1.m_pkRoot;
    kIntr.pkObj1 = kRecord1.m_pkObject;

    switch (NiCollisionData::GetCollisionTestType(pkObj0, pkObj1))
    {
    case NiCollisionData::OBB_NIBOUND:
    case NiCollisionData::ABV_NIBOUND:
    case NiCollisionData::NIBOUND_NIBOUND:
        return Find_NIBOUNDvsNIBOUND(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    case NiCollisionData::OBB_OBB:
        return Find_OBBvsOBB(fDeltaTime, pkObj0, pkObj1, kRecord0, kRecord1, bCollision);
    case NiCollisionData::OBB_TRI:
        return Find_OBBvsTRI(fDeltaTime, pkObj0, pkObj1, kRecord0, kRecord1, bCollision);
    case NiCollisionData::OBB_ABV:
        return Find_OBBvsABV(fDeltaTime, pkObj0, pkObj1, kRecord0, kRecord1, true, kIntr, bCollision);
    case NiCollisionData::TRI_TRI:
        return Find_TRIvsTRI(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    case NiCollisionData::TRI_ABV:
    case NiCollisionData::TRI_NIBOUND:
        return NiCollisionUtils::TriToBndVolFindIntersect(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    case NiCollisionData::ABV_ABV:
        return Find_ABVvsABV(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    }

    return 0;
}
}   // namespace f4m_141bde790

// @f4 0x141bde960
namespace f4m_141bde960 {
struct NiAVObject;  // src: PC_PDB_2019 0x141bde960

struct NiPick  // src: PC_PDB_2019 0x141bde960
{
    enum PickType
    {
        FIND_ALL = 0,
        FIND_FIRST = 1,
        FIND_LAST = 2
    };

    enum SortType
    {
        SORT = 0,
        NO_SORT = 1
    };

    PickType m_ePickType;          // 0x00
    SortType m_eSortType;          // 0x04
    int m_eIntersectType;          // 0x08
    int m_eCoordinateType;         // 0x0C
    bool m_bFrontOnly;             // 0x10
    bool m_bObserveAppCullFlag;    // 0x11
    char pad0[6];                  // 0x12
    void* m_spRoot;                // 0x18

    struct Results                 // 0x20
    {
        char pad0[0x18];
        unsigned int m_uiValidResults;  // 0x18
    } m_pickResults;

    void* m_pLastAddedRecord;      // 0x40
    bool m_bReturnTexture;         // 0x48
    bool m_bReturnNormal;          // 0x49
    bool m_bReturnSmoothNormal;    // 0x4A
    bool m_bReturnColor;           // 0x4B
};

struct NiSwitchNode  // src: PC_PDB_2019 0x141bde960
{
    char pad0[0x144];
    int m_iIndex;                  // 0x144
};

NiAVObject* FUN_140163e80(NiSwitchNode* pkSwitch);  // NiSwitchNode::GetActiveChild

bool FUN_141bdc900(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick,
                   NiAVObject* pkObject);  // NiCollisionTraversals::FindIntersections

struct NiCollisionTraversals  // src: PC_PDB_2019 0x141bde960
{
    static bool FindIntersectionsSwitchNode(const NiPoint3& kOrigin, const NiPoint3& kDir,
                                            NiPick& kPick, NiSwitchNode* pkSwitch);
};

// Collects the first hit below the active child of a switch node.
bool NiCollisionTraversals::FindIntersectionsSwitchNode(const NiPoint3& kOrigin, const NiPoint3& kDir,
                                                        NiPick& kPick, NiSwitchNode* pkSwitch)
{
    bool found = false;

    if (pkSwitch->m_iIndex >= 0)
    {
        if (kPick.m_ePickType == NiPick::FIND_FIRST && kPick.m_eSortType == NiPick::NO_SORT &&
            kPick.m_pickResults.m_uiValidResults != 0)
            return true;

        NiAVObject* pkActiveChild = FUN_140163e80(pkSwitch);
        if (pkActiveChild != nullptr)
        {
            if (FUN_141bdc900(kOrigin, kDir, kPick, pkActiveChild) != 0)
                found = true;
        }
    }

    return found;
}
}   // namespace f4m_141bde960

// @f4 0x141bdea40
namespace f4m_141bdea40 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141bdea40(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141bdea40

// @f4 0x141bdea90
namespace f4m_141bdea90 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    int32_t FUN_141bdea90(void* const& key) const;
};

int32_t PointerArray::FUN_141bdea90(void* const& key) const
{
    int32_t result = -1;
    uint32_t index = 0;
    while (index < count && result == -1)
    {
        if (entries[index] == key)
            result = static_cast<int32_t>(index);
        ++index;
    }
    return result;
}
}   // namespace f4m_141bdea90

// @f4 0x141bdeae0
namespace f4m_141bdeae0 {
struct Key;
struct Entry
{
    virtual ~Entry();
    virtual bool Matches(const Key* key);
    long references;
};
struct EntryArray
{
    Entry** data;
    uint64_t capacity;
    uint32_t count;
};
struct Search
{
    const Key* key;
    Entry* selected;

    void Select(Entry* entry)
    {
        Entry* previous = selected;
        if (entry != previous)
        {
            if (entry)
                _InterlockedIncrement(&entry->references);
            selected = entry;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
                delete previous;
        }
    }

    uint32_t Visit(Entry* const& slot)
    {
        uint32_t result = 1;
        if (slot->Matches(key))
        {
            Select(slot);
            result = 0;
        }
        return result;
    }
};

struct EntryIterator
{
    Entry** position;

    explicit EntryIterator(Entry** start) : position(start) {}
    Entry*& operator*() const { return *position; }
    void operator++() { ++position; }
    bool operator!=(const EntryIterator& end) const { return position != end.position; }
};

uint32_t FUN_141bdeae0(const EntryArray* entries, Search* search)
{
    EntryIterator current(entries->count == 0 ? 0 : entries->data);
    EntryIterator end(entries->count == 0 ? 0 : entries->data + entries->count);
    uint32_t result = 1;
    for (; current != end; ++current)
    {
        EntryIterator& cursor = current;
        result = search->Visit(*cursor);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141bdeae0

// @f4 0x141bdebb0
namespace f4m_141bdebb0 {
// Private type for FUN_141bdebb0 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_141bdebb0(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_141bdebb0

// @f4 0x141bdec10
namespace f4m_141bdec10 {
namespace NiCollisionTraversals
{
// Interface for collision intersection testing traversals.  src: PDB 1.10.155
struct IFindIntersections
{
};
}

// Smart pointer wrapping intrusive reference counting.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

typedef BSTSmartPointer<NiCollisionTraversals::IFindIntersections> IntersectionTestPtr;

// Heap-backed array of collision intersection test pointers; the shared base supplies the element count.
struct IntersectionTestArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// IsInArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount> >  // src: PDB 1.10.155
bool FUN_141bdec10(const IntersectionTestArray* arArray, const IntersectionTestPtr* arValue)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(NiCollisionTraversals::IFindIntersections**)((char*)arArray->data + byteOffset) == arValue->pPtr)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(IntersectionTestPtr);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace f4m_141bdec10

// @f4 0x141bdec70
namespace f4m_141bdec70 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141bdec70(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141bdec70

// @f4 0x141bdecf0
namespace f4m_141bdecf0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141bdecf0: construct the array allocator and base, then return it.
void* FUN_141bdecf0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141bdecf0

// @f4 0x141bdede0
namespace f4m_141bdede0 {
// src: PC_PDB_2019 0x141bdede0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (base)
class NiAVObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class NiNode : public NiRefObject
{
};

// src: PDB 1.10.155 (member); the assignment takes the new object, stores it, then releases the old one, as the game
// does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* pObject)
    {
        T* previous = m_pObject;
        if (previous != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members)
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PDB 1.10.155 (members, the constructor over four components)
class NiColorA
{
public:
    NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f, float alpha = 0.0f)
        : r(red), g(green), b(blue), a(alpha)
    {
    }

    float r;
    float g;
    float b;
    float a;
};

// NiPoint3::ZERO, NiPoint2::ZERO and NiColorA::BLACK (src: PDB 1.10.155), static members the shared map does not name
extern const NiPoint3 DAT_145c08da0;
extern const NiPoint2 DAT_145c08fd8;
extern const NiColorA DAT_143848cb0;

// src: PDB 1.10.155 (nested class, members, the constructor, Initialize and their parameters)
class NiPick
{
public:
    class Record
    {
    public:
        Record(NiAVObject* pObject);

        // Fallout 4's form, as its out-of-line copy reads: the object taken, the proxy parent dropped
        void Initialize(NiAVObject* pObject)
        {
            m_spObject = pObject;
            m_spProxyParent = 0;
        }

    private:
        NiPointer<NiAVObject> m_spObject;
        NiPoint3 m_intersect;
        NiPoint3 m_normal;
        float m_fDistance;
        NiPoint2 m_texture;
        NiPointer<NiNode> m_spProxyParent;
        unsigned short m_usTriangleIndex;
        unsigned short m_usVertexIndex[3];
        NiColorA m_color;
    };
};

// A pick record of pObject: no intersection, normal or texture point yet, no vertices, black.
NiPick::Record::Record(NiAVObject* pObject)
    : m_intersect(DAT_145c08da0), m_normal(DAT_145c08da0), m_fDistance(0.0f), m_texture(DAT_145c08fd8),
      m_usTriangleIndex(0)
{
    Initialize(pObject);
    memset(m_usVertexIndex, 0, sizeof(m_usVertexIndex));
    m_color = DAT_143848cb0;
}
}   // namespace f4m_141bdede0

// @f4 0x141bdeef0
namespace f4m_141bdeef0 {
// A reference-counted object stored in the array.  src: reasoned name
struct ScrapObject {
    void** vtable;     // +0x00
    volatile long refCount; // +0x08
};

typedef void (*DeleteObject)(ScrapObject* object, uint32_t flags);

// An array of scrap objects.  src: reasoned name
struct ScrapObjectArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    uint32_t size;                    // +0x10
};

void FUN_141b10fc0(void* member);
void FUN_141b11250(void* self);

// Releases every object in the array and frees its storage.  src: reasoned name
void FUN_141bdeef0(ScrapObjectArray* self, void* unused)
{
    ScrapObject** data = (ScrapObject**)self->allocator.data;
    if (data != NULL) {
        uint32_t count = self->size;
        if (count != 0) {
            ScrapObject** p = data;
            uint64_t remaining = count;
            do {
                ScrapObject* object = *p;
                if (object != NULL) {
                    if (_InterlockedDecrement(&object->refCount) == 0)
                        ((DeleteObject)object->vtable[0])(object, 1);
                }
                ++p;
            } while (--remaining);
        }

        self->allocator.Deallocate();
        self->size = 0;
    }

    FUN_141b10fc0(&self->size);
    FUN_141b11250(self);
}
}   // namespace f4m_141bdeef0

// @f4 0x141bdefe0
namespace f4m_141bdefe0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted141bdefe0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer141bdefe0 {
    RefCounted141bdefe0* object;

    SmartPointer141bdefe0* FUN_141bdefe0(const SmartPointer141bdefe0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer141bdefe0* SmartPointer141bdefe0::FUN_141bdefe0(const SmartPointer141bdefe0& other)
{
    RefCounted141bdefe0* newObject = other.object;
    RefCounted141bdefe0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_141bdefe0
