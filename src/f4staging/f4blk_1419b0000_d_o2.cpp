// src/f4staging/f4blk_1419b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include "havok_base.h"

// @f4 0x1419bd640
namespace f4m_1419bd640 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419bd640(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_1419bd640

// @f4 0x1419bd670
namespace f4m_1419bd670 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419bd670(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419bd670

// @f4 0x1419bd6a0
namespace f4m_1419bd6a0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419bd6a0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_1419bd6a0

// @f4 0x1419bd6f0
namespace f4m_1419bd6f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_1419bd6f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1419bd6f0

// @f4 0x1419bd780
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419bd780 {
// The SDK's constant tables have no names in the symbol map; bind them to their address placeholders.
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
// The table is declared inside namespace hkMath; give it C linkage so the placeholder name resolves.
namespace hkMath { extern "C" __declspec(align(16)) const int DAT_142db9e90[4]; }

class hkaSkeleton;
class hkbPhysicsInterface;

// src: Havok (class name)
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const;                                                 // 20
    virtual hkbRagdollInterface* clone() const;                                     // 28
    virtual void scaleBy(float scale);                                              // 30
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;            // 38
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const;           // 40
    virtual void updateConstraints();                                               // 48
    virtual const hkaSkeleton* getSkeleton() const = 0;                             // 50
    virtual void setSkeleton(hkaSkeleton* skeleton);                                // 58
    virtual void getPoseWorldSpace(hkQsTransformf* poseWorldSpaceOut) const = 0;    // 60

    hkInt16 getNumBones() const;
    void getPoseModelSpace(hkQsTransformf* poseModelSpaceOut, const hkQsTransformf& worldFromModel) const;
};

// src: Havok (class name)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<int> m_bones;   // element type not needed here
};

// The game inlines getNumBones here (it is also emitted out of line).
inline hkInt16 hkbRagdollInterface::getNumBones() const
{
    return (hkInt16)getSkeleton()->m_bones.getSize();
}

// src: PC_PDB_2019 0x1419bd780
void hkbRagdollInterface::getPoseModelSpace(hkQsTransformf* poseModelSpaceOut, const hkQsTransformf& worldFromModel) const
{
    getPoseWorldSpace(poseModelSpaceOut);
    const int numBones = getNumBones();

    hkQsTransformf modelFromWorld;
    modelFromWorld.setInverse(worldFromModel);

    for (int i = 0; i < numBones; i++)
    {
        poseModelSpaceOut[i].setMul(modelFromWorld, poseModelSpaceOut[i]);
    }
}
}   // namespace f4m_1419bd780
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419bd960
namespace f4m_1419bd960 {
extern uint32_t DAT_145b02960;
extern void* DAT_142dc27e0;

struct ThreadContext_1419bd960
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable_1419bd960
{
    void* unk00;
    void* (*unk08)(void* allocator, uint32_t size);
};

struct State_1419bd960
{
    void* vtable;
    uint32_t flags;
};

void* FUN_1419bd960()
{
    void* tls = TlsGetValue(DAT_145b02960);
    ThreadContext_1419bd960* context = (ThreadContext_1419bd960*)tls;
    AllocatorVtable_1419bd960* vtable = *(AllocatorVtable_1419bd960**)context->allocator;
    State_1419bd960* state = (State_1419bd960*)vtable->unk08(context->allocator, 0x28);
    if (state != 0)
    {
        state->flags = 0xffff0001;
        state->vtable = &DAT_142dc27e0;
        return state;
    }
    return 0;
}
}   // namespace f4m_1419bd960

// @f4 0x1419bd9b0
namespace f4m_1419bd9b0 {
void FUN_1419bd9b0(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0x114);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0x118);
  *(uint32_t *)(argument2 + 0x18) = *(uint32_t *)(argument1 + 0x11c);
  *(uint32_t *)(argument2 + 0x1c) = *(uint32_t *)(argument1 + 0x120);
  *(uint8_t *)(argument2 + 0x20) = *(uint8_t *)(argument1 + 0x124);
  return;
}
}   // namespace f4m_1419bd9b0

// @f4 0x1419bd9f0
namespace f4m_1419bd9f0 {
void FUN_1419bd9f0(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0x114) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0x118) = *(uint32_t *)(argument2 + 0x14);
  *(uint32_t *)(argument1 + 0x11c) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)(argument1 + 0x120) = *(uint32_t *)(argument2 + 0x1c);
  *(uint8_t *)(argument1 + 0x124) = *(uint8_t *)(argument2 + 0x20);
  return;
}
}   // namespace f4m_1419bd9f0

// @f4 0x1419bda20
namespace f4m_1419bda20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419bda20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419bda20

// @f4 0x1419bda70
namespace f4m_1419bda70 {
void FUN_1419bda70()
{
}
}   // namespace f4m_1419bda70

// @f4 0x1419bda80
namespace f4m_1419bda80 {
void FUN_1419bda80()
{
}
}   // namespace f4m_1419bda80

// @f4 0x1419bda90
namespace f4m_1419bda90 {
void FUN_1418cd540(void* object);

void FUN_1419bda90(void* object)
{
    if (object != 0)
        FUN_1418cd540(object);
}
}   // namespace f4m_1419bda90

// @f4 0x1419bdab0
namespace f4m_1419bdab0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419bdab0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419bdab0

// @f4 0x1419bdac0
namespace f4m_1419bdac0 {
// src: PC_PDB_2019 0x1419bdac0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbBlenderGenerator
{
public:
    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbBlenderGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbBlenderGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_1419bdac0

// @f4 0x1419bdc10
namespace f4m_1419bdc10 {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup {
  char m_data[0x50];
};

class hkbVariableBindingSet : public hkReferencedObject {
public:
  struct Binding {
    char m_data[0x28];
  };
  __forceinline hkBool32 hasOutputBinding() { return m_hasOutputBinding; }
  __forceinline void initMemberOffsets(hkbBindable *bindable) {
    if (!m_initializedOffsets) {
      const int count = m_bindings.getSize();
      for (int i = 0; i < count; i++) {
        initMemberOffsetsInternal(m_bindings[i], bindable);
      }
      m_initializedOffsets = true;
    }
  }
  void copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                              bool reverse, hkbBindable *bindable,
                              hkbBehaviorGraph *rootBehavior);

private:
  void initMemberOffsetsInternal(Binding &binding, hkbBindable *bindable);
public:
  hkArray<Binding> m_bindings;
  hkInt32 m_indexOfBindingToEnable;
  hkBool m_hasOutputBinding;
  hkBool m_initializedOffsets;
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *collector);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &setup,
                                          hkbBehaviorGraph &graph,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &setup,
                                    hkbBehaviorGraph &graph);
  static __forceinline hkBool32
  copyVariablesToMembersInternal(hkbBindable *bindable,
                                 hkbSyncVariableSetup &syncVariableSetup,
                                 hkbVariableBindingSet &variableBindingSet,
                                 hkbBehaviorGraph &rootBehavior, bool reverse) {
    variableBindingSet.initMemberOffsets(bindable);
    hkBool32 hasOutputBindings = variableBindingSet.hasOutputBinding();
    if (!reverse || hasOutputBindings) {
      variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse,
                                                bindable, &rootBehavior);
    }
    return hasOutputBindings;
  }

  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached;
  hkBool m_hasEnableChanged;
};

struct hkbSyncVariableSetup;
extern void FUN_1419be4c0(void *self, const hkbSyncVariableSetup &currentVariableSetup);
struct BindingInfo : public hkReferencedObject {
  hkbSyncVariableSetup m_variableSetup;
  hkbVariableBindingSet m_bindingSet;
};

class hkbTransitionEffect : public hkbBindable {
public:
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                                          hkbBehaviorGraph &rootBehavior,
                                          bool reverse);
  char m_pad[0x90 - sizeof(hkbBindable)];
  hkRefPtr<BindingInfo> m_patchedBindingInfo;
};

// src: PC_PDB_2019 0x1419bdc10
hkBool32 hkbTransitionEffect::copyVariablesToMembers(
    hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior,
    bool reverse) {
  BindingInfo *info = m_patchedBindingInfo;
  if (info) {
    FUN_1419be4c0(info, syncVariableSetup);
    return copyVariablesToMembersInternal(this, info->m_variableSetup,
                                          info->m_bindingSet, rootBehavior,
                                          reverse);
  }
  if (m_variableBindingSet) {
    return copyVariablesToMembersInternal(this, syncVariableSetup,
                                          *m_variableBindingSet, rootBehavior,
                                          reverse);
  }
  return 0;
}
}   // namespace f4m_1419bdc10

// @f4 0x1419bdd70
namespace f4m_1419bdd70 {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup { char m_pad[0x50]; };

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding { char m_pad[0x28]; };

    void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior);

    int getIndexOfBindingToEnable() const { return m_indexOfBindingToEnable; }

    __forceinline void initMemberOffsets(hkbBindable* bindable)
    {
        if (!m_memberOffsetsInitialized)
        {
            const int n = m_bindings.getSize();
            for (int i = 0; i < n; ++i)
            {
                initMemberOffsetsInternal(m_bindings[i], bindable);
            }
            m_memberOffsetsInitialized = true;
        }
    }

    hkArray<Binding> m_bindings;
    int m_indexOfBindingToEnable;
    hkBool m_hasOutputBinding;
    hkBool m_memberOffsetsInitialized;

private:
    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);
};

struct BindingInfo;
extern void FUN_1419be4c0(BindingInfo* self, const hkbSyncVariableSetup& currentVariableSetup);

struct BindingInfo
{
    void prepare(const hkbSyncVariableSetup& currentVariableSetup) { FUN_1419be4c0(this, currentVariableSetup); }
    char m_pad0[0x10];
    hkbSyncVariableSetup m_setup;
    hkbVariableBindingSet m_bindings;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);
    hkbVariableBindingSet* m_variableBindingSet;
};

class hkbTransitionEffect : public hkbBindable
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);
    char m_pad[0x90 - 0x18];
    BindingInfo* m_bindingInfo;
};

static __forceinline void copyVariableToEnableInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior)
{
    if (variableBindingSet.getIndexOfBindingToEnable() != -1)
    {
        variableBindingSet.initMemberOffsets(bindable);
        variableBindingSet.copyVariableToEnable(syncVariableSetup, bindable, &rootBehavior);
    }
}

// src: PC_PDB_2019 0x1419bdd70
void hkbTransitionEffect::copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior)
{
    BindingInfo* info = m_bindingInfo;
    if (info)
    {
        info->prepare(syncVariableSetup);
        copyVariableToEnableInternal(this, info->m_setup, info->m_bindings, rootBehavior);
    }
    else if (m_variableBindingSet)
    {
        copyVariableToEnableInternal(this, syncVariableSetup, *m_variableBindingSet, rootBehavior);
    }
}
}   // namespace f4m_1419bdd70

// @f4 0x1419bde80
namespace f4m_1419bde80 {
// src: PC_PDB_2019 0x1419bde80

class hkbGeneratorSyncInfo {
public:
    uint8_t m_unk00[0x8d];
    uint8_t m_isCyclic;
};

class hkbNode {
public:
    uint8_t m_unk00[0x43];
    uint8_t m_type;
    uint8_t m_unk44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t m_unk80[0x10];
    hkbNode* m_child;
};

class hkbGenerator : public hkbNode {};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbCharacter {
public:
    uint8_t m_unk00[0x80];
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbContext {
public:
    bool isActive(hkbNode* node) const;

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbTransitionEffect {
public:
    enum SelfTransitionMode {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0,
        SELF_TRANSITION_MODE_CONTINUE = 1
    };

protected:
    SelfTransitionMode computeSelfTransitionMode(const hkbContext& context, hkbGenerator* generator);

public:
    uint8_t m_unk00[0x88];
    int8_t m_selfTransitionMode;
};

hkbTransitionEffect::SelfTransitionMode hkbTransitionEffect::computeSelfTransitionMode(const hkbContext& context, hkbGenerator* generator) {
    while (true) {
        int type = generator->m_type;
        if (type == 6) {
            generator = (hkbGenerator*)generator->m_child;
        } else if (type == 2) {
            generator = (hkbGenerator*)generator->m_child;
        } else {
            break;
        }
    }
    if (context.isActive(generator)) {
        hkbBehaviorGraph* rootBeh = context.m_behavior ? context.m_behavior : context.m_character->m_rootBehavior;
        if (rootBeh->getNodeClone(generator)->m_syncInfo) {
            if (m_selfTransitionMode == 0) {
                hkbBehaviorGraph* beh = context.m_behavior ? context.m_behavior : context.m_character->m_rootBehavior;
                hkbGeneratorSyncInfo* sync = (generator->m_type >= 0x30 && generator->m_type <= 0x3f)
                    ? generator->m_syncInfo
                    : beh->getNodeClone(generator)->m_syncInfo;
                return sync->m_isCyclic ? (SelfTransitionMode)0x81 : (SelfTransitionMode)3;
            }
            if (m_selfTransitionMode == 1) {
                return (SelfTransitionMode)0x81;
            }
            return (SelfTransitionMode)m_selfTransitionMode;
        }
    }
    return (SelfTransitionMode)1;
}
}   // namespace f4m_1419bde80

// @f4 0x1419bdfa0
namespace f4m_1419bdfa0 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNodeInternalStateInfo;
class hkbVariableBindingSet;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject {
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    struct ChildrenInfo;
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, float);
    virtual void handleEvent(const hkbContext&, hkbEvent);
    virtual void deactivate(const hkbContext&);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, ChildrenInfo&);
    virtual bool isValid(const hkbCharacter*, hkStringPtr&) const;
    virtual void precompute(const hkbContext&);
    virtual hkbNode* cloneNode(hkbBehaviorGraph&) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject&) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph&, hkReferencedObject&) const;
    virtual void setInternalState(const hkReferencedObject&);
    virtual void setInternalStateUser(const hkbContext&, const hkReferencedObject&,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*>&);
    virtual void getActiveEvents(hkPointerMap<int, bool>&) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>&) const;

    bool isTransitionEffect() const
    {
        const hkUint8 firstTransitionType = 0x30;
        const hkUint8 lastTransitionType = 0x3f;
        return m_type >= firstTransitionType && m_type <= lastTransitionType;
    }

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo {
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
    virtual void generate(const hkbContext&, const hkbGeneratorOutput**, hkbGeneratorOutput&, float) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext&);
    virtual void setLocalTime(const hkbContext&, float);
    virtual void startEcho(float);
    virtual void preUpdate(const hkbContext&, float);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>&, const hkbContext&);

private:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    bool startEchoOnSubgraph(float duration, hkbGenerator* root);
    bool startEchoOnSubStateMachines(float duration, hkbGenerator* root, hkbGenerator* exclude);
};

class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbCharacter : public hkReferencedObject {
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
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
};

class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
extern const hkUint8 DAT_142dc26c2;

class hkbContext {
public:
    hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->getBehaviorGraph();
    }

    void setEchoStarted() const { reinterpret_cast<hkUint8&>(m_eventTriggeredTransition) |= DAT_142dc26c2; }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    mutable hkBool m_eventTriggeredTransition;
};

class hkbTransitionEffect : public hkbGenerator {
public:
    virtual bool isDone() = 0;
    virtual float getBlendInDuration() const = 0;
    virtual float getBlendOutDuration() const = 0;

protected:
    enum SelfTransitionMode {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC,
        SELF_TRANSITION_MODE_CONTINUE,
        SELF_TRANSITION_MODE_RESET,
        SELF_TRANSITION_MODE_BLEND,
        SELF_TRANSITION_MODE_MASK = 0x7f,
        SELF_TRANSITION_MODE_ECHO_SUB_STATE_MACHINES = 0x80
    };

    void applySelfTransitionMode(const hkbContext& context, hkbGenerator* generator, SelfTransitionMode mode);

private:
    enum EventMode { EVENT_MODE_DEFAULT };
    hkEnum<SelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkEnum<EventMode, hkInt8> m_eventMode;
    hkEnum<EventMode, hkInt8> m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

// src: PC_PDB_2019 0x1419bdfa0
void hkbTransitionEffect::applySelfTransitionMode(const hkbContext& context, hkbGenerator* generator,
                                                  SelfTransitionMode mode)
{
    bool startedEcho;
    switch (mode & SELF_TRANSITION_MODE_MASK) {
        case SELF_TRANSITION_MODE_RESET:
            startedEcho = context.getRootBehavior()->startEchoOnSubgraph(0.0f, generator);
            break;
        case SELF_TRANSITION_MODE_BLEND:
            startedEcho = context.getRootBehavior()->startEchoOnSubgraph(getBlendOutDuration(), generator);
            break;
        default:
            if ((mode & SELF_TRANSITION_MODE_ECHO_SUB_STATE_MACHINES) > 0) {
                hkbGenerator* exclude = m_fromGenerator;
                if (exclude && exclude->isTransitionEffect())
                    exclude = static_cast<hkbTransitionEffect*>(exclude)->m_toGenerator;
                startedEcho =
                    context.getRootBehavior()->startEchoOnSubStateMachines(getBlendOutDuration(), generator, exclude);
                break;
            }
            return;
    }
    if (startedEcho)
        context.setEchoStarted();
}
}   // namespace f4m_1419bdfa0
