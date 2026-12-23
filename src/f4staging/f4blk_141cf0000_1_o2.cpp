// src/f4staging/f4blk_141cf0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141cf1040
namespace f4m_141cf1040 {
struct Plane{float x,y,z,w;};struct Frustum{Plane planes[6];unsigned active,unk64;unsigned long long unk68;};struct Node{unsigned type,yes,no;};struct Point{float x,y,z;};
extern const char DAT_145c08da0[];
class BSOcclusionPlane{public:bool FUN_141cca4e0(Frustum*,int,const char*);bool FUN_141cca8a0(Frustum*);};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{};class BSCompoundFrustum{public:Array planes;Array nodes;Frustum view;Point pos;void* camera;void* features;int freePlane,count,root;bool skip,prethreaded;bool ProcessPlane(BSOcclusionPlane*);};
// src: PC_PDB_2019 0x141cf1040
bool BSCompoundFrustum::ProcessPlane(BSOcclusionPlane* query){Frustum* result=0;bool success=true;if(count>0){unsigned index=root;while(static_cast<Node*>(nodes.data)[index].type!=2&&static_cast<Node*>(nodes.data)[index].type!=3){bool passed=false;switch(static_cast<Node*>(nodes.data)[index].type){case 7:result=&static_cast<Frustum*>(planes.data)[static_cast<Node*>(nodes.data)[index+1].type];passed=query->FUN_141cca4e0(result,0,DAT_145c08da0);break;case 8:result=&static_cast<Frustum*>(planes.data)[static_cast<Node*>(nodes.data)[index+1].type];passed=!query->FUN_141cca8a0(result);break;}index=passed?static_cast<Node*>(nodes.data)[index].yes:static_cast<Node*>(nodes.data)[index].no;}success=static_cast<Node*>(nodes.data)[index].type==2;}return success;}
}   // namespace f4m_141cf1040

// @f4 0x141cf1150
namespace f4m_141cf1150 {
// One node of the condition tree: a type and the next node for each outcome.
struct TreeNode
{
	unsigned int type;   // 2 = pass leaf, 3 = fail leaf, 7/8 = test nodes
	unsigned int onTrue; // also the operand index when this is the node after a test
	unsigned int onFalse;
};

struct TreeOperand
{
	char data[0x70];
};

class TreeContext
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
	virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
	virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
	virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
	virtual bool TestA(TreeOperand* op);  // slot 0x160
	virtual bool TestB(TreeOperand* op);  // slot 0x168
};

struct ConditionTree
{
	TreeOperand* operands;   // 0x00
	char pad08[0x10];
	TreeNode* nodes;         // 0x18
	char pad20[0xa4];
	int nodeCount;           // 0xc4
	unsigned int rootIndex;  // 0xc8

	bool WalkToLeaf(TreeContext* context);
};

// Walks the tree from its root until a leaf; true when it ends on a pass leaf (an empty tree passes).
// src: reasoned name (walks typed test nodes down to a pass or fail leaf)
bool ConditionTree::WalkToLeaf(TreeContext* context)
{
	if (nodeCount > 0)
	{
		unsigned int index = rootIndex;
		while (nodes[index].type != 2 && nodes[index].type != 3)
		{
			bool result;
			switch (nodes[index].type)
			{
			case 7:
				{
					TreeOperand* operand = &operands[nodes[index + 1].type];
					result = context->TestA(operand);
				}
				break;
			case 8:
				{
					TreeOperand* operand = &operands[nodes[index + 1].type];
					result = !context->TestB(operand);
				}
				break;
			default:
				result = false;
				break;
			}
			if (result)
				index = nodes[index].onTrue;
			else
				index = nodes[index].onFalse;
		}
		return nodes[index].type == 2 ? true : false;
	}
	return true;
}
}   // namespace f4m_141cf1150

// @f4 0x141cf1260
namespace f4m_141cf1260 {
class DispatchInterface141cf1260_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141cc7d70(uint64_t);
uint64_t FUN_141cf1150(uint64_t, uint64_t);
uint64_t FUN_141cf1040(uint64_t, uint64_t);

uint64_t FUN_141cf1260(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141cf1260_16*>(arg2)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        return FUN_141cf1040(arg1, arg2);
    }
    FUN_141cc7d70(arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x1d0);
    return FUN_141cf1150(arg1, value4);
}
}   // namespace f4m_141cf1260

// @f4 0x141cf12c0
namespace f4m_141cf12c0 {
struct Arg1;
struct Object;

struct Member70_Arg1
{
	char data[0x30];
};

struct Member160_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x70];
	Member70_Arg1 k70;
	unsigned int ua0;
	unsigned int ua4;
	unsigned int ua8;
	char padac[0xb4];
	Member160_Arg1 k160;
};

struct Member30_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	unsigned int ua0;
	unsigned int ua4;
	unsigned int ua8;
	char padac[0x4];
	Arg1* pb0;
	char padb8[0x8];
	unsigned __int64 uc0;
	unsigned int uc8;
	unsigned short ucc;
};

void FUN_141bab570(void*, void*, void*);

void FUN_141cf12c0(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	FUN_141bab570(&apThis->k30, &apArg1->k160, &apArg1->k70);
	apThis->ua0 = apArg1->ua0;
	apThis->ua4 = apArg1->ua4;
	unsigned int v0 = apArg1->ua8;
	apThis->ua8 = v0;
	}
	apThis->pb0 = apArg1;
	apThis->uc0 = 0;
	apThis->ucc = 0;
	apThis->uc8 = 0;
}
}   // namespace f4m_141cf12c0

// @f4 0x141cf1340
namespace f4m_141cf1340 {
extern "C" void FUN_141cf3330(void* self, int count);

struct FUN_141cf1340_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    int unk28;
    uint32_t unk2c;
    uint8_t unk30[0x94];
    int unkC4;
};

extern "C" void FUN_141cf1340(FUN_141cf1340_Struct* self)
{
    int count = self->unkC4 + 1;
    if (count < self->unk28) {
    } else {
        FUN_141cf3330(reinterpret_cast<uint8_t*>(self) + 0x18, self->unk28 + 0xA);
    }
    uint32_t index = static_cast<uint32_t>(self->unkC4);
    uint64_t offset = static_cast<uint64_t>(index) * 3;
    int* data = reinterpret_cast<int*>(self->unk18);
    data[offset] = 4;
    ++self->unkC4;
}
}   // namespace f4m_141cf1340

// @f4 0x141cf1390
namespace f4m_141cf1390 {
extern "C" void FUN_141cf3330(void* self, int count);

struct Cls_141cf1390 {
    uint8_t unk00[0x18];
    int* data;
    uint8_t unk20[0x8];
    int capacity;
    uint8_t unk2c[0x98];
    int count;
    uint8_t unkc8[0x5];
    uint8_t flagcd;
};

extern "C" void FUN_141cf1390(Cls_141cf1390* self)
{
    int next = self->count + 1;
    if (next < self->capacity) {
        goto skip;
    }
    FUN_141cf3330(&self->data, self->capacity + 10);
skip:
    uint64_t idx = static_cast<uint32_t>(self->count);
    self->flagcd = 0;
    self->data[idx * 3] = 5;
    self->count = self->count + 1;
}
}   // namespace f4m_141cf1390

// @f4 0x141cf13f0
namespace f4m_141cf13f0 {
// A 12-byte record whose first dword is its kind.
struct Record {
    uint32_t kind;
    uint32_t unk04;
    uint32_t unk08;
};

// BSTArray<Record> with its resize member.
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    Record& operator[](uint32_t index) { return static_cast<Record*>(data)[index]; }
    bool FUN_141cf3330(uint32_t newSize);
};

struct RecordList {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordArray records;   // +0x18
    uint8_t unk30[0x94];
    int32_t count;         // +0xc4
    uint32_t unkc8;
    uint8_t unkcc;
    uint8_t pending;       // +0xcd

    void FUN_141cf13f0();
};

// Appends a record of kind 6, growing the array by ten when it is full.
void RecordList::FUN_141cf13f0()
{
    if (count + 1 >= static_cast<int32_t>(records.size))
        records.FUN_141cf3330(records.size + 10);
    pending = 0;
    records[count].kind = 6;
    ++count;
}
}   // namespace f4m_141cf13f0

// @f4 0x141cf15a0
namespace f4m_141cf15a0 {
// src: reasoned (an object with a ready check in virtual slot 40)
class Object_141cf15a0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();

    virtual bool IsReady(); // slot 40

    uint8_t  unk008[0x48];
    int32_t  state;   // 0x50: 1 accepted, 2 rejected
    uint8_t  unk054[0x17C];
    void*    owner;   // 0x1D0
};

// src: reasoned
struct Filter_141cf15a0
{
    bool FUN_141cf1040(Object_141cf15a0* object);
    bool FUN_141cf1150(void* owner);
};

void FUN_141cc7d70(Object_141cf15a0* object);

// src: reasoned
struct Manager_141cf15a0
{
    void FUN_141cf15a0(Object_141cf15a0* object, Filter_141cf15a0* filter);
    void FUN_141cf1780(Object_141cf15a0* object);
    bool FUN_141cf1d60(Object_141cf15a0* object);
};

// Handles an object: a ready, accepted object that passes the filter is processed; otherwise it is prepared and
// its state set to accepted (1) or rejected (2).
void Manager_141cf15a0::FUN_141cf15a0(Object_141cf15a0* object, Filter_141cf15a0* filter)
{
    if (object->IsReady())
    {
        if (object->state == 1 && (!filter || filter->FUN_141cf1040(object)))
        {
            FUN_141cf1780(object);
        }
        return;
    }
    bool accepted = false;
    FUN_141cc7d70(object);
    if (!filter || filter->FUN_141cf1150(object->owner))
    {
        accepted = FUN_141cf1d60(object);
    }
    object->state = accepted ? 1 : 2;
}
}   // namespace f4m_141cf15a0

// @f4 0x141cf1660
namespace f4m_141cf1660 {
class NiRTTI;
class NiCloningProcess;
class NiStream;
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* AsNode();
    virtual const void* AsNode() const;
    virtual void* AsSwitchNode();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual void* AsGeometry();
    virtual void* AsTriStrips();
    virtual void* AsTriShape();
    virtual void* AsDynamicTriShape();
    virtual void* AsMeshLODTriShape();
    virtual void* QueryType13();
    virtual void* AsSubIndexTriShape();
    virtual void* QueryType15();
    virtual void* QueryType16();
    virtual void* QueryType17();
    virtual void* QueryType18();
    virtual void* QueryType19();
    virtual void* QueryType20();
    virtual void* QueryType21();
    virtual void* QueryType22();
    virtual void* QueryType23();
    virtual void* QueryType24();
    virtual void* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

class NiCamera {
    unsigned char spatialState[0xa0];
public:
    NiPoint3 worldTranslation;
};

class NiPlane {
    __m128 equation;
};

class NiFrustumPlanes {
    NiPlane planes[6];
    unsigned int activePlanes;
    unsigned int planeMask;
};

class BSOcclusionShape : public NiObject {
    unsigned char shapeState[0x50 - sizeof(NiObject)];

public:
    enum Visibility { Untested, Visible, Hidden };
    virtual bool IsPlane() const = 0;
    Visibility visibility;
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
    bool WithinFrustumDistFirst(const NiFrustumPlanes& planes, const NiPoint3& position);
};

class BSOcclusionBox : public BSOcclusionShape {
public:
    bool WithinFrustum(const NiCamera& camera, const NiFrustumPlanes& planes);
};

namespace BSCoreUtils { struct BSCPUFeatures; }

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

class BSCompoundFrustum {
public:
    void AddOcclusionShapeIfBaseVisible(BSOcclusionShape* shape, const NiFrustumPlanes& baseFrustum, bool& startGroup);
    void StartGroupIntersection();
    void AddOcclusionPlane(BSOcclusionPlane* plane);
    bool AddOcclusionBox(BSOcclusionBox* box);

private:
    struct FunctionOp;
    BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator> planeSets;
    BSTArray<FunctionOp, BSTArrayHeapAllocator> operations;
    NiFrustumPlanes cameraPlanes;
    NiPoint3 cameraPosition;
    const NiCamera* camera;
    const BSCoreUtils::BSCPUFeatures* cpuFeatures;
    unsigned int planeSetCount;
    unsigned int operationCount;
};

// src: PC_PDB_2019 0x141cf1660
void BSCompoundFrustum::AddOcclusionShapeIfBaseVisible(BSOcclusionShape* shape, const NiFrustumPlanes& baseFrustum, bool& startGroup)
{
    if (shape->IsPlane()) {
        BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(shape);
        if (plane->visibility == BSOcclusionShape::Visible ||
            (plane->visibility == BSOcclusionShape::Untested && plane->WithinFrustumDistFirst(baseFrustum, camera->worldTranslation))) {
            if (startGroup) {
                StartGroupIntersection();
                startGroup = false;
            }
            AddOcclusionPlane(plane);
        }
    } else {
        BSOcclusionBox* box = static_cast<BSOcclusionBox*>(shape);
        bool visible = false;
        if (box->visibility == BSOcclusionShape::Visible ||
            (box->visibility == BSOcclusionShape::Untested && box->WithinFrustum(*camera, baseFrustum))) {
            if (startGroup)
                StartGroupIntersection();
            const unsigned int operationsBeforeBox = operationCount;
            visible = AddOcclusionBox(box);
            if (startGroup) {
                if (operationsBeforeBox == operationCount)
                    --operationCount;
                else
                    startGroup = false;
            }
        }
        box->visibility = visible ? BSOcclusionShape::Visible : BSOcclusionShape::Hidden;
    }
}
}   // namespace f4m_141cf1660

// @f4 0x141cf1d60
namespace f4m_141cf1d60 {
// src: PC_PDB_2019 0x141cf1d60

struct FrustumPlane {
    uint8_t unk00[0x70];
};

struct FrustumOp {
    int op;
    uint32_t unk04;
    uint32_t unk08;
};

struct FrustumOpArray {
    FrustumOp* data; // +0x00 (+0x18)
    uint64_t unk08;  // +0x08 (+0x20)
    int capacity;    // +0x10 (+0x28)
    int unk14;       // +0x14 (+0x2c)
};

struct BSOcclusionBox;

struct BSCompoundFrustum {
    FrustumPlane* planes;   // +0x00
    uint64_t unk08;         // +0x08
    int planesCapacity;     // +0x10
    uint32_t unk14;         // +0x14
    FrustumOpArray ops;     // +0x18
    uint8_t unk30[0x80];    // +0x30..+0xaf
    void* unkB0;            // +0xb0
    uint64_t unkB8;         // +0xb8
    uint32_t numPlanes;     // +0xc0
    uint32_t numOps;        // +0xc4
    bool FUN_141cf1d60(BSOcclusionBox* box);
};

extern "C" {
    __declspec(thread) extern uint32_t DAT_146a8c9c0;
    void FUN_141cf33c0(BSCompoundFrustum* self, int newCap);
    bool FUN_141cc8820(BSOcclusionBox* box, void* arg2, FrustumPlane* p0, FrustumPlane* p1);
    void FUN_141cf3330(FrustumOpArray* ops, int newCap);
}

struct ScopedMemTag {
    uint32_t old;
    ScopedMemTag(uint32_t tag) {
        old = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~ScopedMemTag() {
        DAT_146a8c9c0 = old;
    }
};

bool BSCompoundFrustum::FUN_141cf1d60(BSOcclusionBox* box) {
    ScopedMemTag memTag(0x18);

    if ((int)numPlanes + 2 >= planesCapacity) {
        FUN_141cf33c0(this, planesCapacity + 4);
    }
    bool ok = FUN_141cc8820(box, unkB0, &planes[numPlanes], &planes[numPlanes + 1]);
    if (ok) {
        if ((int)numOps + 6 >= ops.capacity) {
            FUN_141cf3330(&ops, ops.capacity + 10);
        }
        ops.data[numOps++].op = 5;
        ops.data[numOps++].op = 8;
        ops.data[numOps++].op = numPlanes;
        ops.data[numOps++].op = 8;
        ops.data[numOps++].op = numPlanes + 1;
        ops.data[numOps++].op = 6;
        numPlanes += 2;
    }

    return ok;
}
}   // namespace f4m_141cf1d60

// @f4 0x141cf1ee0
namespace f4m_141cf1ee0 {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint& operator=(const FrustumPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct FrustumPlane {
    FrustumPoint normal;
    float constant;
};
struct FrustumPlaneSet {
    FrustumPlane planes[6];
    unsigned activePlanes, state[3];
    FrustumPlaneSet& operator=(const FrustumPlaneSet& other) {
        for (unsigned i = 0; i < 6; ++i) planes[i] = other.planes[i];
        activePlanes = other.activePlanes;
        for (unsigned i = 0; i < 3; ++i) state[i] = other.state[i];
        return *this;
    }
};
struct FrustumOp {
    int operation, onPass, onFail;
};
template<class T> struct FrustumArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};
typedef FrustumArray<FrustumPlaneSet> FrustumPlaneArray;
typedef FrustumArray<FrustumOp> FrustumOpArray;
struct BSCompoundFrustum {
    enum { Portal = 7, Occlusion = 8 };
    void Append(const BSCompoundFrustum* src);
    FrustumPlaneArray planeSets;
    FrustumOpArray ops;
    FrustumPlaneSet viewPlanes;
    FrustumPoint viewPosition;
    const struct NiCamera* camera;
    const struct BSCPUFeatures* cpuFeatures;
    int freePlane, freeOp, initialOp;
    bool viewEnabled, prethreaded;
};
extern void FUN_141cf3330(FrustumOpArray*, unsigned);
extern void FUN_141cf33c0(FrustumPlaneArray*, unsigned);

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    void restore() { DAT_146a8c9c0 = previous; }
};
// src: reasoned from the compound frustum plane and operator arrays
void BSCompoundFrustum::Append(const BSCompoundFrustum* src) {
    MemoryContext context(24);
    if (freeOp + src->freeOp + 1 >= static_cast<int>(ops.size)) {
        int needed = src->freeOp + 1;
        FUN_141cf3330(&ops, ops.size + (needed > 10 ? needed : 10));
    }
    if (freePlane + src->freePlane + 1 >= static_cast<int>(planeSets.size)) {
        int needed = src->freePlane + 1;
        FUN_141cf33c0(&planeSets, planeSets.size + (needed > 4 ? needed : 4));
    }
    prethreaded = false;
    for (int i = 0; i < src->freeOp; ++i)
        ops[static_cast<unsigned>(freeOp + i)].operation = src->ops[static_cast<unsigned>(i)].operation;
    for (int i = 0; i < src->freePlane; ++i)
        planeSets[static_cast<unsigned>(freePlane + i)] = src->planeSets[static_cast<unsigned>(i)];
    if (freePlane) {
        for (int i = freeOp; i < freeOp + src->freeOp; ++i) {
            int op = ops[static_cast<unsigned>(i)].operation;
            if (op == Portal || op == Occlusion) {
                ops[static_cast<unsigned>(i + 1)].operation += freePlane;
                ++i;
            }
        }
    }
    freeOp += src->freeOp;
    freePlane += src->freePlane;
    context.restore();
}
}   // namespace f4m_141cf1ee0
