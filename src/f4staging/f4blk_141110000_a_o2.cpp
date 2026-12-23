// src/f4staging/f4blk_141110000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14111a040
namespace f4m_14111a040 {
struct Condition
{
    uint16_t conditionId;
    uint8_t type;
    uint8_t flags;
};

struct ConditionTarget
{
    uint16_t targetId;
    uint8_t type;
};

struct ConditionContext
{
    ConditionTarget* target;
};

typedef uint8_t (*EvaluateCondition)(Condition* condition, ConditionTarget* target);
extern EvaluateCondition** DAT_145a5cf50;

uint32_t FUN_14111a040(const ConditionContext& context, Condition& condition)
{
    if ((condition.flags & 0x80) == 0)
    {
        ConditionTarget* target = context.target;
        uint8_t evaluated = DAT_145a5cf50[condition.type][target->type](&condition, target);
        if (evaluated == (condition.flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_14111a040

// @f4 0x14111a0b0
namespace f4m_14111a0b0 {
struct Node_14111a0b0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_14111a0b0)(Node_14111a0b0*, Node_14111a0b0*);
extern PredFn_14111a0b0** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_14111a0b0(Node_14111a0b0** a, Node_14111a0b0* b) {
    if ((b->flags & 0x80) != 0) {
        Node_14111a0b0* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14111a0b0

// @f4 0x14111a110
namespace f4m_14111a110 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void FUN_141b11250(BSTArrayHeapAllocator*);
void FUN_141b10fc0(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);
void FUN_1410cb900(TreeNode*);
TreeBranch* FUN_1410c95a0(TreeBranch*, const char*, TreeNode*);
TreeBranch* FUN_1410c9430(TreeBranch*, TreeBranch*);
TreeBranch* FUN_1410c94c0(TreeBranch*, TreeBranch*);
TreeNode* FUN_1410c94f0(TreeBranch*);
void FUN_1410cb9e0(TreeNode*, TreeNode*);
void FUN_1410c96b0(BehaviorTree*, TreeNode*);
FixedString* FUN_141b41d40(FixedString*, const char*);
void FUN_141b41fc0(FixedString*, const FixedString*);
void FUN_141b41e60(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(T), 0, false));
}



struct WatchNode : TreeNode { float duration; };
struct FlankingContext;
struct ConditionalNode : TreeNode { bool (*test)(const FlankingContext*); bool inverted; };
bool FUN_1411175a0(const FlankingContext*);
bool FUN_141117180(const FlankingContext*);
extern const char DAT_142d6d988;
extern const char DAT_142d6d8c8;
extern const char DAT_142d6d808;
extern const char DAT_142d6d748;
extern const char DAT_142d0acd8;
extern const char DAT_142d6d688;
extern const char DAT_142d6d9e8;
extern const char DAT_142d6d5c8;
extern const char DAT_142d0ad98;
extern const char DAT_142d0ac18;
extern const char DAT_142d6d508;

void FUN_14111a110(BehaviorTree* tree)
{
    WatchNode* watch;
    if (WatchNode* storage = AllocateNode<WatchNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d988;
        storage->duration = 1.0f;
        watch = storage;
    } else {
        watch = 0;
    }
    TreeNode* distant;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d8c8;
        distant = storage;
    } else {
        distant = 0;
    }
    TreeNode* chase;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d808;
        chase = storage;
    } else {
        chase = 0;
    }
    TreeNode* flank;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d748;
        flank = storage;
    } else {
        flank = 0;
    }
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* distract;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d688;
        distract = storage;
    } else {
        distract = 0;
    }
    ConditionalNode* distractCondition;
    if (ConditionalNode* storage = AllocateNode<ConditionalNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d9e8;
        storage->test = FUN_1411175a0;
        storage->inverted = false;
        distractCondition = storage;
    } else {
        distractCondition = 0;
    }
    char distractConditionLabel[260];
    FormatTextBuffer(distractConditionLabel, sizeof(distractConditionLabel), "ConditionalNode - %s", "Distract");
    FixedString distractConditionText;
    FUN_141b41fc0(&distractCondition->name, FUN_141b41d40(&distractConditionText, distractConditionLabel));
    FUN_141b41e60(&distractConditionText);
    FUN_1410cb9e0(distractCondition, distract);
    TreeBranch distractBranch;
    FUN_1410c95a0(&distractBranch, "Distract", distract);
    TreeNode* stalk;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d5c8;
        stalk = storage;
    } else {
        stalk = 0;
    }
    ConditionalNode* stalkCondition;
    if (ConditionalNode* storage = AllocateNode<ConditionalNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d9e8;
        storage->test = FUN_141117180;
        storage->inverted = false;
        stalkCondition = storage;
    } else {
        stalkCondition = 0;
    }
    char stalkConditionLabel[260];
    FormatTextBuffer(stalkConditionLabel, sizeof(stalkConditionLabel), "ConditionalNode - %s", "Stalk");
    FixedString stalkConditionText;
    FUN_141b41fc0(&stalkCondition->name, FUN_141b41d40(&stalkConditionText, stalkConditionLabel));
    FUN_141b41e60(&stalkConditionText);
    FUN_1410cb9e0(stalkCondition, stalk);
    TreeBranch stalkBranch;
    FUN_1410c95a0(&stalkBranch, "Stalk", stalk);
    TreeNode* sequence;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ad98;
        sequence = storage;
    } else {
        sequence = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0ac18;
        repeat = storage;
    } else {
        repeat = 0;
    }
    TreeNode* context;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d6d508;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch watchBranch;
    TreeBranch* watchBranchResult = FUN_1410c95a0(&watchBranch, "Watch Target", watch);
    TreeBranch distantBranch;
    TreeBranch* distantBranchResult = FUN_1410c95a0(&distantBranch, "Flank Distant", distant);
    TreeBranch chaseBranch;
    TreeBranch* chaseBranchResult = FUN_1410c95a0(&chaseBranch, "Chase", chase);
    TreeBranch flankBranch;
    TreeBranch* flankBranchResult = FUN_1410c95a0(&flankBranch, "Flank", flank);
    TreeBranch* flankBranchChildren = FUN_1410c9430(flankBranchResult, chaseBranchResult);
    flankBranchChildren = FUN_1410c9430(flankBranchChildren, distantBranchResult);
    flankBranchChildren = FUN_1410c9430(flankBranchChildren, watchBranchResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchResult = FUN_1410c95a0(&selectorBranch, "Flank Selector", selector);
    TreeBranch* selectorBranchChildren = FUN_1410c94c0(selectorBranchResult, flankBranchChildren);
    TreeBranch* stalkBranchChildren = FUN_1410c9430(&stalkBranch, &distractBranch);
    stalkBranchChildren = FUN_1410c9430(stalkBranchChildren, selectorBranchChildren);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceBranchResult = FUN_1410c95a0(&sequenceBranch, "Flank Sequence", sequence);
    TreeBranch* sequenceBranchChildren = FUN_1410c94c0(sequenceBranchResult, stalkBranchChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchResult = FUN_1410c95a0(&repeatBranch, "Flank Repeat", repeat);
    TreeBranch* repeatBranchChildren = FUN_1410c94c0(repeatBranchResult, sequenceBranchChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchResult = FUN_1410c95a0(&contextBranch, "Flanking Movement Context", context);
    TreeBranch* contextBranchChildren = FUN_1410c94c0(contextBranchResult, repeatBranchChildren);
    TreeNode* root = FUN_1410c94f0(contextBranchChildren);
    FUN_1410c96b0(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    sequenceBranch.Release();
    stalkBranch.Release();
    distractBranch.Release();
    selectorBranch.Release();
    flankBranch.Release();
    chaseBranch.Release();
    distantBranch.Release();
    watchBranch.Release();
}
}   // namespace f4m_14111a110

// @f4 0x14111a8f0
namespace f4m_14111a8f0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}

    float x, y, z;
};

extern long DAT_145c08e70;          // live NiRefObject count
extern NiPoint3 DAT_145c08da0;      // NiPoint3 zero

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual void* DeleteThis(uint32_t flags);

    uint32_t refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    CombatObjectBase() {}
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    CombatObjectT() {}
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    CombatObject() {}
};

class CombatFlankingSearchData : public CombatObject {
public:
    CombatFlankingSearchData(float afFlankDistance, float afRange);
    virtual void* DeleteThis(uint32_t flags);

    NiPoint3 StartLocation;     // 0x10
    NiPoint3 GoalLocation;      // 0x1c
    NiPoint3 StartDirection;    // 0x28
    NiPoint3 ChosenLocation;    // 0x34
    float fStartAngle;          // 0x40
    float fGoalAngle;           // 0x44
    float fCurrentAngle;        // 0x48
    float fStartDistance;       // 0x4c
    float fFlankDistance;       // 0x50
    float fRange;               // 0x54
    uint32_t uiDirection;       // 0x58
};

// src: PC_PDB_2019 0x14111a8f0
CombatFlankingSearchData::CombatFlankingSearchData(float afFlankDistance, float afRange)
    : StartLocation(DAT_145c08da0),
      GoalLocation(DAT_145c08da0),
      StartDirection(DAT_145c08da0),
      ChosenLocation(DAT_145c08da0),
      fStartAngle(0.0f),
      fGoalAngle(0.0f),
      fCurrentAngle(0.0f),
      fStartDistance(0.0f),
      fFlankDistance(afFlankDistance),
      fRange(afRange),
      uiDirection(0)
{
}
}   // namespace f4m_14111a8f0

// @f4 0x14111aae0
namespace f4m_14111aae0 {
struct SaveBuffer;
void FUN_140d0a110(SaveBuffer* buffer, uint32_t requiredSize);

struct SearchPoint {
    float x, y, z;
    SearchPoint& operator=(const SearchPoint& source) {
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }

};

struct SaveBuffer {
    void* unknown00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    template<class T>
    void Write(T value) {
        const uint32_t end = size + sizeof(value);
        if (end > capacity)
            FUN_140d0a110(this, end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }
};

struct CombatFlankingSearchData {
    uint8_t unknown00[0x10];
    SearchPoint points[4];
    float values[6];
    uint32_t state;

    void Save(SaveBuffer& buffer) const;
};

// src: RTTI identifies the owner. The routine serializes four points, six floats and a state word.
void CombatFlankingSearchData::Save(SaveBuffer& buffer) const {
    buffer.Write(points[0]);
    buffer.Write(points[1]);
    buffer.Write(points[2]);
    buffer.Write(points[3]);
    buffer.Write(values[0]);
    buffer.Write(values[1]);
    buffer.Write(values[2]);
    buffer.Write(values[3]);
    buffer.Write(values[4]);
    buffer.Write(values[5]);
    buffer.Write(state);
}
}   // namespace f4m_14111aae0

// @f4 0x14111ad20
namespace f4m_14111ad20 {
struct LoadSource;

void FUN_140d06e20(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// Four points and seven floats, read from the source one after another (each point as three 4-byte elements).
struct PointSetRecord
{
	void*    unk00;      // 00
	void*    unk08;      // 08
	NiPoint3 m_point10;  // 10
	NiPoint3 m_point1C;  // 1C
	NiPoint3 m_point28;  // 28
	NiPoint3 m_point34;  // 34
	float    m_value40;  // 40
	float    m_value44;  // 44
	float    m_value48;  // 48
	float    m_value4C;  // 4C
	float    m_value50;  // 50
	float    m_value54;  // 54
	float    m_value58;  // 58

	void FUN_14111ad20(LoadSource* a_source);
};

void PointSetRecord::FUN_14111ad20(LoadSource* a_source)
{
	FUN_140d06e20(a_source, &m_point10, 12, 4);
	FUN_140d06e20(a_source, &m_point1C, 12, 4);
	FUN_140d06e20(a_source, &m_point28, 12, 4);
	FUN_140d06e20(a_source, &m_point34, 12, 4);
	FUN_140d06e20(a_source, &m_value40, 4, 4);
	FUN_140d06e20(a_source, &m_value44, 4, 4);
	FUN_140d06e20(a_source, &m_value48, 4, 4);
	FUN_140d06e20(a_source, &m_value4C, 4, 4);
	FUN_140d06e20(a_source, &m_value50, 4, 4);
	FUN_140d06e20(a_source, &m_value54, 4, 4);
	FUN_140d06e20(a_source, &m_value58, 4, 4);
}
}   // namespace f4m_14111ad20

// @f4 0x14111ae90
namespace f4m_14111ae90 {
extern "C" {
    void FUN_141096310(void* param);
    void FUN_14108bbf0(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[6];
    void* field_0x30;
};

void FUN_14111ae90(TargetObject* self, void* param_rdx) {
    void* param_rdi = param_rdx;
    TargetObject* param_rbx = self;

    FUN_141096310(self);

    void* arg_rdx = param_rbx->field_0x30;
    FUN_14108bbf0(param_rdi, arg_rdx);
}
}   // namespace f4m_14111ae90

// @f4 0x14111aed0
namespace f4m_14111aed0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObject;

void FUN_141096330(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through FUN_141096330, then the object pointer at +0x30 from the source.
class LoadedObject
{
public:
	void FUN_14111aed0(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
};

void LoadedObject::FUN_14111aed0(LoadSource* a_source)
{
	FUN_141096330(this, a_source);
	m_object = FUN_14108b190(a_source);
}
}   // namespace f4m_14111aed0

// @f4 0x14111af30
namespace f4m_14111af30 {
struct Inner_14111af30
{
    char pad000[0x30];
    void* ptr30;            // 0x30
    uint16_t id38;          // 0x38
    char pad03a[0x48 - 0x3a];
    uint32_t flags48;       // 0x48
    char pad04c[0x50 - 0x4c];
    void* ptr50;            // 0x50
};

struct Holder_14111af30
{
    char pad000[0x58];
    uint32_t fallback58;    // 0x58
};

struct Owner_14111af30
{
    char pad000[0x118];
    Inner_14111af30* inner; // 0x118
};

struct Context_14111af30
{
    Owner_14111af30* owner;     // 0x00
    char pad008[0x10];
    Holder_14111af30* holder;   // 0x18
};

struct Position_14111af30
{
    char pad000[0x10];
    float x;                // 0x10
    float y;                // 0x14
};

uint32_t FUN_14111af30(Context_14111af30* context, const Position_14111af30* pos)
{
    Inner_14111af30* inner = context->owner->inner;
    uint32_t low;
    if (inner)
    {
        if (inner->ptr50 && !inner->ptr30 && inner->id38 == 0xffff)
            low = 0xf;
        else
            low = inner->flags48 & 0xf;
    }
    else
        low = context->holder->fallback58;
    int y = (int)pos->y;
    int x = (int)pos->x;
    return ((uint32_t)(x << 18) & 0xfffc0000) | (((uint32_t)y & 0x3fff) << 4) | low;
}
}   // namespace f4m_14111af30
