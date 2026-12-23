// src/f4staging/f4blk_1416f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416fd050
namespace f4m_1416fd050 {
void FUN_141897f80(void* self) throw();
void FUN_1418a5090(void* self) throw();
void FUN_14189b350(void* self, void* a, void* b, void* c) throw();
void FUN_1414b03b0(void* self, const char* name, int value) throw();

struct Machine_1416fd050
{
    char pad00[8];
    char graph[0x38];       // 0x08
    char name[8];           // 0x40
    uint16_t id;            // 0x48
    char pad4a[0xcf - 0x4a];
    uint8_t flag;           // 0xcf
    char padd0[0x150 - 0xd0];
    char state[8];          // 0x150
};

extern Machine_1416fd050* DAT_145b04548;

Machine_1416fd050* FUN_1416fd050(Machine_1416fd050* self)
{
    DAT_145b04548 = self;
    FUN_141897f80(self->graph);
    FUN_1418a5090(self->state);
    self->flag = 0;
    FUN_14189b350(self->graph, 0, self->state, 0);
    self->id = 0x7f;
    FUN_1414b03b0(self->name, "SwapTemplateState", -1);
    return self;
}
}   // namespace f4m_1416fd050

// @f4 0x1416fd130
namespace f4m_1416fd130 {
struct Object;

struct Member8_Object
{
	char data[0x148];
};

struct Member150_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member150_Object k150;
};

extern unsigned __int64 DAT_145b04548;
unsigned __int64 FUN_1418a4df0(void*);
unsigned __int64 FUN_1418986f0(void*);

void FUN_1416fd130(Object* apThis)
{
	unsigned __int64 r0 = FUN_1418a4df0(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_1418986f0(&apThis->k8);
	unsigned __int64 v1 = r1;
	DAT_145b04548 = 0;
}
}   // namespace f4m_1416fd130

// @f4 0x1416fd190
namespace f4m_1416fd190 {
struct BehaviorGraph;
struct BehaviorGraphManager;
struct BehaviorGraphContext;
struct BehaviorGraphInstance;

struct BehaviorGraphSwapInstanceInitializationFunctor
{
    const void* dispatch;
    BehaviorGraphInstance* instance;
    bool initialized;
};

struct GraphNode
{
    uint8_t nodeState[0x43];
    uint8_t type;
};

extern BehaviorGraphManager* DAT_145a58600;
BehaviorGraph* FUN_141627da0(BehaviorGraphContext* context);
void FUN_1416f3700(BehaviorGraphManager* manager, BehaviorGraph* graph,
                   BehaviorGraphInstance* instance, BehaviorGraphContext* context);

void FUN_1416fd190(BehaviorGraphSwapInstanceInitializationFunctor* functor,
                   BehaviorGraphContext* context, const GraphNode* node)
{
    if (!functor->initialized && node->type == 0x16) {
        functor->initialized = true;
        BehaviorGraph* graph = FUN_141627da0(context);
        if (graph)
            FUN_1416f3700(DAT_145a58600, graph, functor->instance, context);
    }
}
}   // namespace f4m_1416fd190

// @f4 0x1416fd1e0
namespace f4m_1416fd1e0 {
void FUN_1416fd1e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3 + 0x43);
    if (!(value1 != 0x16)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg3 + 0x90) = value2;
        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
    }
}
}   // namespace f4m_1416fd1e0

// @f4 0x1416fd200
namespace f4m_1416fd200 {
// Globals bound by address in the shared data map.
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* registry, void* state);
void FUN_141b0f2e0(void* registry, void* instance, uint32_t flags);

namespace BShkbUtils {

// Graph inspection callback functor.  src: RTTI (class key and vtable)
struct GraphInspectionFunctor {
    virtual void Inspect() = 0;

    GraphInspectionFunctor(uint32_t flags);
};

GraphInspectionFunctor::GraphInspectionFunctor(uint32_t flags) {
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}

} // namespace BShkbUtils
}   // namespace f4m_1416fd200

// @f4 0x1416fd250
namespace f4m_1416fd250 {
// `anonymous namespace'::BehaviorGraphSwapSetupFunctor::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char DAT_142d447b0[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b0f450(void* param1, void* param2);
extern "C" void FUN_141b0f2e0(void* param1, void* param2, bool param3);

struct BehaviorGraphSwapSetupFunctor {
  const unsigned char* vftable;
};

BehaviorGraphSwapSetupFunctor* FUN_1416fd250(BehaviorGraphSwapSetupFunctor* thisObj, char deleteFlag) {
  thisObj->vftable = DAT_142d447b0;
  if ((deleteFlag & 1) != 0) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, thisObj, false);
  }
  return thisObj;
}
}   // namespace f4m_1416fd250

// @f4 0x1416fd2a0
namespace f4m_1416fd2a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (slot 0 of BShkbUtils::SearchAllStateMachineChildrenFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BShkbUtils::SearchAllStateMachineChildrenFunctor* object, unsigned int flags)
{
    object->BShkbUtils::SearchAllStateMachineChildrenFunctor::~SearchAllStateMachineChildrenFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1416fd2a0

// @f4 0x1416fd2f0
namespace f4m_1416fd2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x147];
    unsigned char m150; // +0x150
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b04548;
void* FUN_1418986f0(void*);
void* FUN_1418a4df0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1416fd2f0(Object* apArg1, int apArg2)
{
    FUN_1418a4df0(&apArg1->m150, apArg2);
    FUN_1418986f0(&apArg1->m8);
    DAT_145b04548 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416fd2f0

// @f4 0x1416fd370
namespace f4m_1416fd370 {
struct Object;

struct Member8_Object
{
	char data[0x148];
};

struct Member150_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member150_Object k150;
};

extern unsigned __int64 DAT_145b04548;
unsigned __int64 FUN_1418a4df0(void*);
unsigned __int64 FUN_1418986f0(void*);

void FUN_1416fd370(Object* apThis)
{
	unsigned __int64 r0 = FUN_1418a4df0(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_1418986f0(&apThis->k8);
	unsigned __int64 v1 = r1;
	DAT_145b04548 = 0;
}
}   // namespace f4m_1416fd370

// @f4 0x1416fd3a0
namespace f4m_1416fd3a0 {
extern unsigned char DAT_145b04550[];
extern void* DAT_145b04548;
void* FUN_1416fd050(void*);

void FUN_1416fd3a0()
{
    if (DAT_145b04548 == 0)
    {
        DAT_145b04548 = FUN_1416fd050(DAT_145b04550);
    }
}
}   // namespace f4m_1416fd3a0

// @f4 0x1416fd3d0
namespace f4m_1416fd3d0 {
extern unsigned char DAT_145b04550[];
extern void* DAT_145b04548;
void* FUN_1416fd050(void*);

void FUN_1416fd3d0()
{
    if (DAT_145b04548 == 0)
    {
        DAT_145b04548 = FUN_1416fd050(DAT_145b04550);
    }
}
}   // namespace f4m_1416fd3d0

// @f4 0x1416fd400
namespace f4m_1416fd400 {
uint64_t FUN_1418a4df0(uint64_t);
uint64_t FUN_1418986f0(uint64_t);

extern uint64_t DAT_145b04548;

void FUN_1416fd400()
{
    const uint64_t value1 = DAT_145b04548;
    if (value1 == 0) {
        return;
    }
    FUN_1418a4df0(value1 + 0x150);
    FUN_1418986f0(value1 + 0x8);
    DAT_145b04548 = 0;
    return;
}
}   // namespace f4m_1416fd400

// @f4 0x1416fd440
namespace f4m_1416fd440 {
uint64_t FUN_1418a4df0(uint64_t);
uint64_t FUN_1418986f0(uint64_t);

extern uint64_t DAT_145b04548;

void FUN_1416fd440()
{
    const uint64_t value1 = DAT_145b04548;
    if (value1 == 0) {
        return;
    }
    FUN_1418a4df0(value1 + 0x150);
    FUN_1418986f0(value1 + 0x8);
    DAT_145b04548 = 0;
    return;
}
}   // namespace f4m_1416fd440

// @f4 0x1416fd500
namespace f4m_1416fd500 {
// BSiStateTaggingListenerSingleton::BSiStateTaggingListenerSingleton  // src: PDB 1.10.155
// Singleton constructor: when self == -8 (static init sentinel), clears the instance pointer;
// otherwise stores self as the instance. Both paths set the vtable.

struct BSiStateTaggingListenerSingleton {  // src: PDB 1.10.155
    void* vftable;
};

extern "C" unsigned __int64 DAT_145a58608;
extern "C" const unsigned __int8 DAT_142dc1a60[];

BSiStateTaggingListenerSingleton* FUN_1416fd500(BSiStateTaggingListenerSingleton* self)
{
    __int64 base = (__int64)self + 8;
    if (base != 0) {
        DAT_145a58608 = (unsigned __int64)(base - 8);
        self->vftable = (void*)DAT_142dc1a60;
        return self;
    }
    DAT_145a58608 = 0;
    self->vftable = (void*)DAT_142dc1a60;
    return self;
}
}   // namespace f4m_1416fd500

// @f4 0x1416fd550
namespace f4m_1416fd550 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58608;
extern void* DAT_142dc1a60[];
unsigned __int64 FUN_14171ca50();

void FUN_1416fd550(Object* apThis)
{
	apThis->pVtable = DAT_142dc1a60;
	unsigned __int64 r0 = FUN_14171ca50();
	unsigned __int64 v0 = r0;
	DAT_145a58608 = 0;
}
}   // namespace f4m_1416fd550

// @f4 0x1416fd580
namespace f4m_1416fd580 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void FUN_14161bf20(Node* node, uint32_t value, uint32_t index, void* data);

void FUN_1416fd580(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    FUN_14161bf20(current, saved, index, data);
}
}   // namespace f4m_1416fd580

// @f4 0x1416fd5c0
namespace f4m_1416fd5c0 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void FUN_14161c070(Node* node, uint32_t value, uint32_t index, void* data);

void FUN_1416fd5c0(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    FUN_14161c070(current, saved, index, data);
}
}   // namespace f4m_1416fd5c0

// @f4 0x1416fd600
namespace f4m_1416fd600 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1416fd600(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1416fd600

// @f4 0x1416fd610
namespace f4m_1416fd610 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1416fd610(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1416fd610

// @f4 0x1416fd6a0
namespace f4m_1416fd6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416fd6a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416fd6a0

// @f4 0x1416fd6f0
namespace f4m_1416fd6f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416fd6f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416fd6f0

// @f4 0x1416fd800
namespace f4m_1416fd800 {
// The singleton's virtual interface.  src: reasoned name
struct BSiStateTaggingListenerSingletonVtable {
    void* slot0;
};

// The singleton object.  src: RTTI (BSiStateTaggingListenerSingleton)
struct BSiStateTaggingListenerSingleton {
    BSiStateTaggingListenerSingletonVtable* vtable;  // +0x00
};

// The BSiStateTaggingListenerSingleton vtable.  src: RTTI
extern "C" char DAT_142dc1a60[];

// Restores the base interface's vtable.  src: reasoned name
extern "C" void FUN_14171ca50(void* self);

// Clears the process-wide singleton pointer.  src: reasoned name
extern "C" void* DAT_145a58608;

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int32_t* state);

// Releases a block through the manager.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void FUN_141b0f2e0(void* manager, void* block, bool aligned);

// Destroys the singleton and frees it when the scalar-deleting flag is set.
// src: reasoned name (BSiStateTaggingListenerSingleton, virtual slot 0)
BSiStateTaggingListenerSingleton* DestroySingleton(BSiStateTaggingListenerSingleton* self,
                                                   uint32_t flags)
{
    *(void**)self = DAT_142dc1a60;
    FUN_14171ca50(self);
    DAT_145a58608 = NULL;

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1416fd800

// @f4 0x1416fd870
namespace f4m_1416fd870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14171ca50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416fd870(void* apArg1, int apArg2)
{
    FUN_14171ca50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416fd870

// @f4 0x1416fd900
namespace f4m_1416fd900 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hkbRagdollDriver@@QEAA@PEAVhkbCharacter@@_N@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Driver/Ragdoll/hkbRagdollDriver.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0, class T1> class hkCachedHashMap;
template<class T0> class hkQueue;
template<class T0, class T1> class hkStorageStringMap;
template<class T0, class T1> class hkStringMap;
class hkBitField;
class hkCriticalSection;
class hkPseudoRandomGenerator;
struct hkStringMapOperations;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaRaycastInterface;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
class hkbAssetLoader;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbCharacter;
class hkbCharacterController;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbDockingTarget;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollController;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSceneModifier;
class hkbScriptAssetLoader;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbTransitionEffect;
class hkbUnloadedAnimationListener;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkbWorld;
struct hkbWorldEnums;
struct hkbWorldFromModelModeData;
class hkbWorldListener;
enum hkbNodeType {};
struct hkbWorldFromModelModeData
{
	enum WorldFromModelMode {};
	short m_poseMatchingBone0;
	short m_poseMatchingBone1;
	short m_poseMatchingBone2;
	hkEnum<hkbWorldFromModelModeData::WorldFromModelMode,signed char> m_mode;
};
class hkbRagdollDriver : public hkReferencedObject
{
public:
	hkbRagdollDriver(hkbCharacter * owner, bool autoAddRemoveRagdoll);
	float m_ragdollBlendOutTime;
	hkbWorldFromModelModeData m_worldFromModelModeData;
	hkBool m_autoAddRemoveRagdollToWorld;
	hkBool m_useAsynchronousStepping;
	hkBool m_wroteTransformToCharacter;
	hkQsTransformf m_lastWorldFromModel;
	hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
	hkPointerMap<hkReferencedObject *,unsigned int,hkContainerHeapAllocator> m_attachedRigidBodyToIndexMap;
	hkbCharacter* m_character;
	hkbRagdollInterface* m_ragdollInterface;
	hkQsTransformf* m_ragdollPoseWS;
	hkbRagdollController* m_ragdollPoweredController;
	hkbRagdollController* m_ragdollRigidBodyController;
	hkQsTransformf* m_ragdollPoseHiResLocal;
	hkQsTransformf* m_lastPoseLocal;
	int m_lastNumPoseLocal;
	float m_lastFrameRigidBodyOnFraction;
	float m_lastFramePoweredOnFraction;
	float m_timeRigidBodyControllerActive;
	float m_ragdollBlendOutTimeElapsed;
	hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
	hkBool m_firstGenerateAfterRigidBodyControllerActive;
	hkBool m_firstGenerateAfterPoweredControllerActive;
	hkBool m_isEnabled;
	hkBool m_isPoweredControllerEnabled;
	hkBool m_isRigidBodyControllerEnabled;
	hkBool m_ragdollPoseWasUsed;
	hkBool m_allBonesKeyframed;
	hkBool m_lastDriveHadPoweredRagdoll;
};
class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
	hkStringPtr m_name;
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;
	hkRefPtr<hkbDockingDriver> m_dockingDriver;
	hkRefPtr<hkReferencedObject> m_aiControlDriver;
	hkRefPtr<hkbCharacterSetup> m_setup;
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
	hkRefPtr<hkbProjectData> m_projectData;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;
};
class hkbRagdollInterface : public hkReferencedObject
{
public:
};
class hkbRagdollController : public hkReferencedObject
{
public:
};
hkbRagdollDriver::hkbRagdollDriver(hkbCharacter * owner, bool autoAddRemoveRagdoll) throw()
    : hkReferencedObject(),
      m_ragdollBlendOutTime(0.0f),
      m_autoAddRemoveRagdollToWorld(autoAddRemoveRagdoll),
      m_useAsynchronousStepping(false),
      m_wroteTransformToCharacter(false),
      m_lastWorldFromModel(hkQsTransformf::IDENTITY),
      m_attachedRigidBodyToIndexMap(),
      m_character(owner),
      m_ragdollInterface(0),
      m_ragdollPoseWS(0),
      m_ragdollPoweredController(0),
      m_ragdollRigidBodyController(0),
      m_ragdollPoseHiResLocal(0),
      m_lastPoseLocal(0),
      m_lastNumPoseLocal(0),
      m_lastFrameRigidBodyOnFraction(0.0f),
      m_lastFramePoweredOnFraction(0.0f),
      m_timeRigidBodyControllerActive(0.0f),
      m_firstGenerateAfterRagdollIsAddedToWorld(true),
      m_firstGenerateAfterRigidBodyControllerActive(false),
      m_firstGenerateAfterPoweredControllerActive(false),
      m_isEnabled(true),
      m_isPoweredControllerEnabled(false),
      m_isRigidBodyControllerEnabled(false),
      m_ragdollPoseWasUsed(false),
      m_allBonesKeyframed(false),
      m_lastDriveHadPoweredRagdoll(false)
{
    m_ragdollBlendOutTimeElapsed = m_ragdollBlendOutTime;
    m_worldFromModelModeData.m_poseMatchingBone0 = -1;
    m_worldFromModelModeData.m_poseMatchingBone1 = -1;
    m_worldFromModelModeData.m_poseMatchingBone2 = -1;
    m_worldFromModelModeData.m_mode = (hkbWorldFromModelModeData::WorldFromModelMode)0;
    m_worldFromModelModeDataInternal = m_worldFromModelModeData;
}
}   // namespace f4m_1416fd900

// @f4 0x1416fd9c0
namespace f4m_1416fd9c0 {
struct Object;
struct Result1;
class Type2_58;
struct Result3;

struct Member58_Object
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	Member58_Object k58;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned int ua0;
};

struct Result1
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

struct Result3
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern unsigned int DAT_145b02960;
extern char DAT_14382a4d0[];
extern void* DAT_142dc1a88[];
extern void* DAT_142c4a7c0[];
void FUN_1416fda90(Object*, unsigned int);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void FUN_1414aea50(unsigned __int64, unsigned __int64);
void FUN_1416dc710(void*, void*);
void FUN_1416dc570(void*);

void FUN_1416fd9c0(Object* apThis)
{
	apThis->pVtable = DAT_142dc1a88;
	FUN_1416fda90(apThis, 0);
	unsigned __int64 v0 = apThis->u98;
	if (v0)
	{
	unsigned int v1 = apThis->ua0;
	Result1* r1 = (Result1*)TlsGetValue(DAT_145b02960);
	r1->p58->V2(v0, (v1 * 3) << 4);
	apThis->u98 = 0;
	}
	unsigned __int64 v2 = apThis->u90;
	if (v2)
	{
	Result3* r3 = (Result3*)TlsGetValue(DAT_145b02960);
	FUN_1414aea50(r3->u58, v2);
	apThis->u90 = 0;
	}
	FUN_1416dc710(&apThis->k58, DAT_14382a4d0);
	FUN_1416dc570(&apThis->k58);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_1416fd9c0

// @f4 0x1416fda90
namespace f4m_1416fda90 {
class hkbRagdollController : public hkReferencedObject
{
};

struct hkbRagdollSkeleton
{
    char m_pad[0x30];
    unsigned short m_numBones;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const;
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual const hkbRagdollSkeleton* getSkeleton() const;
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void removeFromWorld();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void setNumBones(int numBones);
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);

protected:
    void discardRagdollPoseWS();

    float m_ragdollBlendOutTime;
    char m_worldFromModelModeData[8];
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    char m_worldFromModelModeDataInternal[8];
    char m_attachedRigidBodyToIndexMap[16];
    void* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
    hkBool m_firstGenerateAfterRigidBodyControllerActive;
    hkBool m_firstGenerateAfterPoweredControllerActive;
};

extern void FUN_1416dc6e0(void* self);

// src: PC_PDB_2019 0x1416fda90
void hkbRagdollDriver::setRagdollInterface(hkbRagdollInterface* ragdollInterface)
{
    if (ragdollInterface)
    {
        ragdollInterface->addReference();
    }
    if (m_ragdollPoweredController)
    {
        m_ragdollPoweredController->removeReference();
        m_ragdollPoweredController = 0;
    }
    if (m_ragdollRigidBodyController)
    {
        m_ragdollRigidBodyController->removeReference();
        m_ragdollRigidBodyController = 0;
    }
    m_firstGenerateAfterRigidBodyControllerActive = true;
    m_firstGenerateAfterPoweredControllerActive = true;

    if (m_ragdollInterface)
    {
        if (m_autoAddRemoveRagdollToWorld && m_ragdollInterface->isInWorld())
        {
            m_ragdollInterface->removeFromWorld();
        }
        discardRagdollPoseWS();
        m_ragdollInterface->removeReference();
        m_ragdollInterface = 0;
    }

    if (ragdollInterface)
    {
        const bool changed = ragdollInterface != m_ragdollInterface;
        m_ragdollInterface = ragdollInterface;
        m_firstGenerateAfterRagdollIsAddedToWorld = true;
        if (changed)
        {
            FUN_1416dc6e0(m_attachedRigidBodyToIndexMap);
            const hkbRagdollSkeleton* skeleton = m_ragdollInterface->getSkeleton();
            m_ragdollInterface->setNumBones(skeleton->m_numBones);
        }
    }
}
}   // namespace f4m_1416fda90

// @f4 0x1416fdc30
namespace f4m_1416fdc30 {
class hkbRagdollController;

struct hkbWorldFromModelModeData
{
    short m_poseMatchingBone0;
    short m_poseMatchingBone1;
    short m_poseMatchingBone2;
    char m_mode;
};

struct hkbCharacterScaleData
{
    char m_pad[0x20];
    float m_scale;
};

struct hkbCharacterScaleHeader
{
    char m_pad[0x14];
    short m_dataOffset;
};

class hkbCharacter
{
public:
    char m_pad[0x30];
    hkbCharacterScaleHeader** m_header;
};

class hkbRagdollInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void setPoseWorldSpace(const hkQsTransformf* poseWS);
};

class hkaSampleAndCombineUtils
{
public:
    static void scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms);
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    void setRagdollPoseFromHighResLocal(const hkQsTransformf* highResPoseLocal, int numTransforms);
    static void scalePose(bool abToPhysics, int aiNumTransf, const hkQsTransformf* apUnscaledTransfAC, hkQsTransformf* apScaleTransfA, float afCharacterScale);

protected:
    void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf* highResPoseLocal, const hkQsTransformf& worldFromModel, hkQsTransformf* lowResPoseWorld) const;

    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    char m_attachedRigidBodyToIndexMap[16];
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
};

extern void FUN_1416550a0(void* dst, const void* src, int numBytes);
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x1416fdc30
void hkbRagdollDriver::setRagdollPoseFromHighResLocal(const hkQsTransformf* highResPoseLocal, int numTransforms)
{
    if (m_ragdollInterface)
    {
        hkQsTransformf* scaledPose = hkAllocateStack<hkQsTransformf>(numTransforms);
        const hkbCharacterScaleHeader* header = *m_character->m_header;
        const hkbCharacterScaleData* data = reinterpret_cast<const hkbCharacterScaleData*>(reinterpret_cast<const char*>(header) + header->m_dataOffset);
        FUN_1416550a0(scaledPose, highResPoseLocal, numTransforms * sizeof(hkQsTransformf));
        hkaSampleAndCombineUtils::scaleTranslations(data->m_scale, scaledPose, numTransforms);

        hkQsTransformf* lowResPoseWorld = hkAllocateStack<hkQsTransformf>(numTransforms);
        mapHighResPoseLocalToLowResPoseWorld(highResPoseLocal, m_lastWorldFromModel, lowResPoseWorld);

        hkQsTransformf* ragdollPose = hkAllocateStack<hkQsTransformf>(numTransforms);
        scalePose(true, numTransforms, lowResPoseWorld, ragdollPose, DAT_142c48d60);

        m_ragdollInterface->setPoseWorldSpace(ragdollPose);

        hkDeallocateStack(ragdollPose, numTransforms);
        hkDeallocateStack(lowResPoseWorld, numTransforms);
        hkDeallocateStack(scaledPose, numTransforms);
    }
}
}   // namespace f4m_1416fdc30

// @f4 0x1416fde60
namespace f4m_1416fde60 {
struct Obj {
    char m_pad_0x0[0x70];
    void* m_guard;
    char m_pad_0x78[0x40];
    int m_value;
};

void FUN_1416fde60(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace f4m_1416fde60
