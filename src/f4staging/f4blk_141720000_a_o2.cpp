// src/f4staging/f4blk_141720000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14172a020
namespace f4m_14172a020 {
void FUN_14187f0a0(void* object, unsigned int* flags, void* extra);

struct Object_14172a020 {
    char unk00[0xd4];
    unsigned int flags;  // d4
};

// src: reasoned; true when all the mask bits are set in the flags FUN_14187f0a0 computes. Name unknown.
bool FUN_14172a020(Object_14172a020* object, unsigned int mask)
{
    unsigned int flags = object->flags;
    FUN_14187f0a0(object, &flags, 0);
    return (flags & mask) == mask;
}
}   // namespace f4m_14172a020

// @f4 0x14172a060
namespace f4m_14172a060 {
// src: PC_PDB_2019 0x14172a060; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	void makeAllChildrenLocalSpace(int boneIdx) const;
};

// src: Havok 2014.1.0 r1 hkaPose.inl:134
void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const
{
	const int numBones = m_skeleton->m_bones.getSize();
	setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		const hkInt16 parentId = m_skeleton->m_parentIndices[i];
		if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
		{
			getBoneLocalSpace(i);
			setFlag(i, F_BONE_INTERNAL_FLAG1);
			m_modelInSync = false;
		}
	}
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		hkaPoseFlag f = m_boneFlags[i];
		if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
		{
			setFlagExplicit(f, F_BONE_MODEL_DIRTY);
			clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
			m_boneFlags[i] = f;
		}
	}
}
}   // namespace f4m_14172a060

// @f4 0x14172a380
namespace f4m_14172a380 {
// src: PC_PDB_2019 0x14172a380; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;
	void setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal);

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:240 (HK_FORCE_INLINE), hkaPose.inl:134
	__forceinline void makeAllChildrenLocalSpace(int boneIdx) const
	{
		const int numBones = m_skeleton->m_bones.getSize();
		setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			const hkInt16 parentId = m_skeleton->m_parentIndices[i];
			if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
			{
				getBoneLocalSpace(i);
				setFlag(i, F_BONE_INTERNAL_FLAG1);
				m_modelInSync = false;
			}
		}
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			hkaPoseFlag f = m_boneFlags[i];
			if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
			{
				setFlagExplicit(f, F_BONE_MODEL_DIRTY);
				clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
				m_boneFlags[i] = f;
			}
		}
	}
};

// src: Havok 2014.1.0 r1 hkaPose.inl:189
void hkaPose::setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal)
{
	makeAllChildrenLocalSpace(boneIdx);
	m_localPose[boneIdx] = boneLocal;
	m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY;
	m_modelInSync = false;
}
}   // namespace f4m_14172a380

// @f4 0x14172a6f0
namespace f4m_14172a6f0 {
// Reference: saved FNV hkarrayutil.cpp _setSize. Target element construction inferred from two constant vector stores and zero scalar fields.
extern const __m128 DAT_143828470;
struct Vector {__m128 value;Vector():value(DAT_143828470){}};
struct Entry {Vector first,second;unsigned __int64 field20;unsigned field28;unsigned short field2c,field2e;Entry():field20(0),field28(0),field2c(0){}};
struct Heap;extern Heap DAT_14382a4d0;struct Array;extern void FUN_1414d7140(int*,Heap&,Array*,int,int);
struct Array {Entry* data;int count,capacity;void FUN_14172a6f0(int);};
void Array::FUN_14172a6f0(int total){int cap=capacity&0x3fffffff;if(cap<total){int twice=cap*2;int result;FUN_1414d7140(&result,DAT_14382a4d0,this,total<twice?twice:total,sizeof(Entry));}int added=total-count;Entry* p=data+count;for(int i=0;i<added;++i)::new(p+i)Entry();count=total;}
}   // namespace f4m_14172a6f0

// @f4 0x14172a7a0
namespace f4m_14172a7a0 {
// The array this routine grows: data, element count and capacity (the top two
// capacity bits are flags).
struct ResizeTarget {
    void* data;      // 0x00
    int size;        // 0x08
    int capacity;    // 0x0c
};

// A global allocator functor object; its first word is its vtable pointer.
struct AllocatorFunctor {
    void* vtable;
};

extern "C" {
extern AllocatorFunctor DAT_14382a4d0;
void FUN_1414d7140(bool* succeeded, AllocatorFunctor* functor, ResizeTarget* array, int newCapacity, int itemSize);
}

// Resizes the array, growing its storage geometrically when the requested
// element count exceeds the current capacity.
void FUN_14172a7a0(ResizeTarget* self, int newSize)
{
    int capacity = self->capacity & 0x3fffffff;
    if (capacity < newSize) {
        int grown = capacity + capacity;
        int newCapacity = newSize < grown ? grown : newSize;
        bool succeeded;
        FUN_1414d7140(&succeeded, &DAT_14382a4d0, self, newCapacity, 16);
        self->size = newSize;
    } else {
        self->size = newSize;
    }
}
}   // namespace f4m_14172a7a0

// @f4 0x14172a880
namespace f4m_14172a880 {
struct hkbBlendCurveUtils {
	enum BlendCurve { BLEND_CURVE_SMOOTH, BLEND_CURVE_LINEAR, BLEND_CURVE_LINEAR_TO_SMOOTH, BLEND_CURVE_SMOOTH_TO_LINEAR };
	static float evaluateBlendCurve(int blendCurve, float t);
};
// src: PC_PDB_2019 0x14172a880
float hkbBlendCurveUtils::evaluateBlendCurve(int blendCurve, float t)
{
	float t2 = t * t;
	float t3 = t2 * t;
	float result;
	switch (blendCurve) {
	case BLEND_CURVE_SMOOTH:
		result = 3.0f * t2 - 2.0f * t3;
		break;
	case BLEND_CURVE_LINEAR_TO_SMOOTH:
		result = -t3 + t2 + t;
		break;
	case BLEND_CURVE_SMOOTH_TO_LINEAR:
		result = -t3 + 2.0f * t2;
		break;
	default:
		result = t;
		break;
	}
	return hkMath::clamp<float, float, float>(result, 0.0f, 1.0f);
}
}   // namespace f4m_14172a880

// @f4 0x14172a910
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14172a910 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkbBlendCurveUtils {
public:
    static float evaluateBlendCurve(int curve, float t);
    static float computeFractionOfRemaining(int curve, float tPrevious, float t);
};

// src: PC_PDB_2019 0x14172a910
float hkbBlendCurveUtils::computeFractionOfRemaining(int curve, float tPrevious, float t) {
    const float previous = evaluateBlendCurve(curve, tPrevious);
    if (!hkMath::equal(previous, 1.0f))
        return (evaluateBlendCurve(curve, t) - previous) / (1.0f - previous);
    return 1.0f;
}
}   // namespace f4m_14172a910
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14172a9b0
namespace f4m_14172a9b0 {
// Always false (a trivial override).
bool FUN_14172a9b0()
{
    return false;
}
}   // namespace f4m_14172a9b0

// @f4 0x14172a9c0
namespace f4m_14172a9c0 {
// Always true (a trivial override).
bool FUN_14172a9c0()
{
    return true;
}
}   // namespace f4m_14172a9c0

// @f4 0x14172a9d0
namespace f4m_14172a9d0 {
// Always true (a trivial override).
bool FUN_14172a9d0()
{
    return true;
}
}   // namespace f4m_14172a9d0

// @f4 0x14172a9e0
namespace f4m_14172a9e0 {
// Does nothing (an empty override or callback).
void FUN_14172a9e0()
{
}
}   // namespace f4m_14172a9e0

// @f4 0x14172a9f0
namespace f4m_14172a9f0 {
// Does nothing (an empty override or callback).
void FUN_14172a9f0()
{
}
}   // namespace f4m_14172a9f0

// @f4 0x14172aa00
namespace f4m_14172aa00 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14172aa00Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown14172aa00Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }

    void Reserve(uint32_t count)
    {
        Unknown14172aa00Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10f40(this, functor, this->capacity, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown14172aa00Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class hkbVariableBindingSet;
class hkbBindable;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbAttachmentManager;
class hkbStateListener;
class hkbNode;

// src: PC_PDB_2019 hkReferencedObject (layout)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

// src: PC_PDB_2019 hkbBindable (layout)
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;
    hkbBindable** m_cachedBindablesData;
    int m_cachedBindablesSize;
    int m_cachedBindablesCapacity;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

// src: PC_PDB_2019 hkbNode (layout)
class hkbNode : public hkbBindable {
public:
    uint64_t m_userData;
    const char* m_name;
    uint16_t m_id;
    int8_t m_cloneState;
    uint8_t m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PC_PDB_2019 hkbGeneratorPartitionInfo (layout)
struct hkbGeneratorPartitionInfo {
    uint32_t m_boneMask[8];
    uint32_t m_partitionMask[1];
    int16_t m_numBones;
    int16_t m_numMaxPartitions;
};

// src: PC_PDB_2019 hkbGenerator (layout)
class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];  // declared so in the game's class
};

// src: PC_PDB_2019 hkbEvent (layout)
struct hkbEvent {
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

// src: PC_PDB_2019 hkbStateMachine (layout, up to the states)
class hkbStateMachine : public hkbGenerator {
public:
    // src: PC_PDB_2019 hkbStateMachine::StateInfo (layout)
    class StateInfo : public hkbBindable {
    public:
        hkbStateListener** m_listenersData;
        int m_listenersSize;
        int m_listenersCapacity;
        void* m_enterNotifyEvents;
        void* m_exitNotifyEvents;
        void* m_transitions;
        hkbGenerator* m_generator;
        const char* m_name;
        int m_stateId;
        float m_probability;
        bool m_enable;
        bool m_hasEventlessTransitions;
    };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbCustomIdSelector* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    bool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    int8_t m_startStateMode;
    int8_t m_selfTransitionMode;
    bool m_isActive;
    StateInfo** m_statesData;
    int m_statesSize;
    int m_statesCapacity;
};

// src: PC_PDB_2019 hkbContext (layout, up to the behavior)
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

namespace BShkbUtils {

// src: PC_PDB_2019 BShkbUtils::RecursionParameters (layout)
struct RecursionParameters {
    float fBlendWeight;
    float fMotionWeight;
    uint16_t usUserData;
    uint8_t InactiveAndDepth;
    bool bUseNodeMap;
};

// src: PC_PDB_2019 BShkbUtils::StateRecursionData (layout)
struct StateRecursionData {
    StateRecursionData() {}
    StateRecursionData(const StateRecursionData& other)
        : pStateGenerator(other.pStateGenerator), pLocalBehavior(other.pLocalBehavior), iStateIDToActivate(other.iStateIDToActivate), usUserData(other.usUserData)
    {
    }

    hkbGenerator* pStateGenerator;
    hkbBehaviorGraph* pLocalBehavior;
    int iStateIDToActivate;
    uint16_t usUserData;
};

// Visits the nodes of a behavior graph.  src: PC_PDB_2019 (vtable at 0x142d447b0)
class GraphInspectionFunctor {
public:
    virtual ~GraphInspectionFunctor();
    virtual void FUN_14172a9e0();
    virtual void FUN_14172a9d0();
    virtual void FUN_14172a9c0();
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);
    virtual void FUN_14172a9f0();

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// src: PC_PDB_2019 BShkbUtils::SearchAllStateMachineChildrenFunctor
class SearchAllStateMachineChildrenFunctor : public GraphInspectionFunctor {
public:
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// Queues every state of the state machine whose generator CheckStateInfo accepts.
// src: PC_PDB_2019 0x14172aa00
bool SearchAllStateMachineChildrenFunctor::operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse)
{
    int numStates = arStateMachine.m_statesSize;
    hkbBehaviorGraph* behavior = arContext.m_behavior;
    if (arNodesToRecurse.size + numStates > arNodesToRecurse.capacity) {
        arNodesToRecurse.Reserve(arNodesToRecurse.size + numStates);
    }
    for (int i = 0; i < numStates; ++i) {
        hkbStateMachine::StateInfo* state = arStateMachine.m_statesData[i];
        hkbGenerator* generator = CheckStateInfo(arStateMachine, i);
        if (generator) {
            StateRecursionData data;
            data.pStateGenerator = generator;
            data.pLocalBehavior = behavior;
            data.iStateIDToActivate = state->m_stateId;
            data.usUserData = arRecursionParams.usUserData;
            arNodesToRecurse.Add(data);
        }
    }
    return true;
}

}
}   // namespace f4m_14172aa00

// @f4 0x14172ab60
namespace f4m_14172ab60 {
uint64_t FUN_14172ab60(uint64_t argument1,int64_t argument2,int argument3)
{
  uint64_t result = 0;
  if ((argument3 >= 0) && (argument3 < *(int *)(argument2 + 0xd8))) {
    result = *(uint64_t *)(*(int64_t *)(*(int64_t *)(argument2 + 0xd0) + (int64_t)argument3 * 8) + 0x58);
  }
  return result;
}
}   // namespace f4m_14172ab60

// @f4 0x14172ab90
namespace f4m_14172ab90 {
template <typename T> static __forceinline T *allocateStack(int n) throw() {
  return hkAllocateStack<T>(n);
}
template <typename T>
static __forceinline void deallocateStack(T *p, int n) throw() {
  hkDeallocateStack<T>(p, n);
}

template <typename T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) throw()
      : m_initialCapacity(capacity) {
    this->m_data = capacity ? allocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data)
      this->clear();
    deallocateStack(m_localMemory, m_initialCapacity);
  }
  __forceinline void pushBack(const T &e) throw() { hkArray<T>::pushBack(e); }

  __forceinline hkResult reserve(int n) throw() {
    return hkArray<T>::reserve(n);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class hkbSymbolIdMap {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual int internalToExternal(int) const;
  virtual int externalToInternal(int) const;
  static __forceinline int translate(const hkbSymbolIdMap *from,
                                     const hkbSymbolIdMap *to,
                                     int index) throw() {
    if (from == to)
      return index;
    int external = !from ? index : from->internalToExternal(index);
    return !to ? external : to->externalToInternal(external);
  }
};
class hkbVariableInfo;
class hkbBehaviorGraphData {
public:
  char m_header[0x20];
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
};
class hkbBehaviorGraph {
public:
  char m_nodeAndState[0xc8];
  hkbBehaviorGraphData *m_data;
  char m_graphState[0x30];
  hkbSymbolIdMap *m_variableIdMap, *m_characterPropertyIdMap;
};
class hkbCharacterSetup;
class hkbCharacter {
public:
  char m_configuration[0x30];
  void *m_generatorOutput;
  char m_runtime[0x40];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbSyncVariableSetup {
public:
  __declspec(align(16)) class hkbVariableValueSet *m_variableValues;
  hkbVariableValueSet *m_characterPropertyValues;
  const int *m_variableIdMap, *m_characterPropertyIdMap;
  class hkbVariableInfo *m_variableInfos, *m_characterPropertyInfos;
  class hkbVariableBounds *m_variableBounds;
  int m_numVariableInfos, m_numCharacterPropertyInfos,
      m_numMinMaxVariableValues;
  bool m_hasEnableChanged;
  void setRootBehavior(hkbBehaviorGraph &);
  void setCurrentBehavior(hkbBehaviorGraph &);
  void setCharacterSetup(const hkbCharacterSetup &);
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbNode {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &,
                                     bool);
  __forceinline void sync(hkbSyncVariableSetup &s,
                          hkbBehaviorGraph &g) throw() {
    copyVariablesToMembers(s, g, false);
  }
};
namespace BShkbUtils {
void CopyVariablesToMembersToNode(hkbNode &, const hkbContext &) throw();
}
// src: PC_PDB_2019 0x14172ab90
void BShkbUtils::CopyVariablesToMembersToNode(
    hkbNode &arNode, const hkbContext &arContextC) throw() {
  if (!arContextC.root() || !arContextC.m_character->m_setup ||
      !arContextC.m_behavior)
    return;
  hkbSyncVariableSetup syncVariableSetup;
  syncVariableSetup.setRootBehavior(*arContextC.root());
  syncVariableSetup.setCharacterSetup(*arContextC.m_character->m_setup);
  syncVariableSetup.setCurrentBehavior(*arContextC.m_behavior);
  hkLocalArray<int> variableBindingA(0), characterBindingA(0);
  if (!syncVariableSetup.m_variableIdMap &&
      !syncVariableSetup.m_characterPropertyIdMap &&
      arContextC.m_behavior->m_data &&
      arContextC.m_behavior->m_data->m_variableInfos.getSize() &&
      arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize()) {
    variableBindingA.reserve(
        arContextC.m_behavior->m_data->m_variableInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_variableInfos.getSize(); ++i) {
      int mapped =
          hkbSymbolIdMap::translate(arContextC.m_behavior->m_variableIdMap,
                                    arContextC.root()->m_variableIdMap, i);
      variableBindingA.pushBack(mapped);
    }
    characterBindingA.reserve(
        arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize();
         ++i) {
      int mapped = hkbSymbolIdMap::translate(
          arContextC.m_behavior->m_characterPropertyIdMap,
          arContextC.root()->m_characterPropertyIdMap, i);
      characterBindingA.pushBack(mapped);
    }
    syncVariableSetup.m_variableIdMap = variableBindingA.begin();
    syncVariableSetup.m_characterPropertyIdMap = characterBindingA.begin();
  }
  arNode.sync(syncVariableSetup, *arContextC.root());
}
}   // namespace f4m_14172ab90

// @f4 0x14172aff0
namespace f4m_14172aff0 {
struct CollisionWorld;
struct CollisionConfig;
struct CollisionFilter;
struct Query;
struct QueryResult;

struct WorldObject
{
    std::aligned_storage<0x80, 8>::type objectState;
    CollisionWorld* world;
};

struct QueryContext
{
    WorldObject* object;
    CollisionWorld* world;
    std::aligned_storage<0x40, 8>::type queryState;
    CollisionFilter* filter;
    CollisionConfig* config;
};

QueryContext* FUN_141720530(QueryContext* context, WorldObject* object, CollisionFilter* filter, CollisionConfig* config);
void FUN_1417205b0(QueryContext* context);
bool FUN_14172b070(const Query* query, QueryResult* result, QueryContext* context, CollisionWorld* world);

bool FUN_14172aff0(const Query* query, WorldObject* object, QueryResult* result)
{
    QueryContext context;
    FUN_141720530(&context, object, 0, 0);
    CollisionWorld* world = object->world;
    const bool hit = world && FUN_14172b070(query, result, &context, world);
    FUN_1417205b0(&context);
    return hit;
}
}   // namespace f4m_14172aff0
