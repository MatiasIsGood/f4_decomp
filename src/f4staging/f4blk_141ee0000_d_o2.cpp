// src/f4staging/f4blk_141ee0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141eed0e0
namespace f4m_141eed0e0 {
class hkbContext
{
public:
    char m_state[0x60];
};

class hkbManualSelectorGenerator
{
public:
    virtual void activate(hkbContext const& context);

private:
    short getSelectedGeneratorIndex(hkbContext const& context);

    char  m_pad08[0xb0];               // 0x08: base class and array/reference fields
    short m_currentGeneratorIndex;     // 0xb8
    short m_generatorIndexAtActivate;  // 0xba
    char  m_padBC[4];
};

// src: PC_PDB_2019 0x141eed0e0
void hkbManualSelectorGenerator::activate(hkbContext const& context)
{
    m_currentGeneratorIndex = getSelectedGeneratorIndex(context);
    m_generatorIndexAtActivate = m_currentGeneratorIndex;
}
}   // namespace f4m_141eed0e0

// @f4 0x141eed440
namespace f4m_141eed440 {
// src: PC_PDB_2019 0x141eed440
// hkbManualSelectorGenerator::getMaxNumChildren

class hkbContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
protected:
    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
    int getSize() const
    {
        return m_size;
    }
};

class hkbGenerator
{
public:
    virtual ~hkbGenerator();

private:
    unsigned char m_state[0x80];    // 0x08, the generator's own state
};

class hkbManualSelectorGenerator : public hkbGenerator
{
public:
    virtual void reservedSlot();
    virtual int getMaxNumChildren(int flags);

private:
    hkArray<hkbGenerator*, hkbContainerHeapAllocator> m_generators;    // 0x88
};

int hkbManualSelectorGenerator::getMaxNumChildren(int flags)
{
    if (flags & 1)
        return 1;
    return m_generators.getSize();
}
}   // namespace f4m_141eed440

// @f4 0x141eed460
namespace f4m_141eed460 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbTransitionEffect : public hkbGenerator {};
class hkbManualSelectorGenerator : public hkbGenerator {
public:
  hkArray<hkbGenerator *> m_generators;
  short m_selectedGeneratorIndex;
  void *m_indexSelector;
  hkBool m_selectedIndexCanChangeAfterActivate;
  hkbTransitionEffect *m_generatorChangedTransitionEffect;
  short m_currentGeneratorIndex, m_generatorIndexAtActivate;
  struct ActiveTransitionInfo {
    hkbTransitionEffect *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    short m_transitionReferences[6];
    int m_fromStateId, m_toStateId;
    hkBool m_isReturnToPreviousState;
  };
  hkArray<ActiveTransitionInfo> m_activeTransitions;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};
// src: PC_PDB_2019 0x141eed460
void hkbManualSelectorGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_activeTransitions.getSize() > 0) {
    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = m_activeTransitions.back().m_transitionEffect;
    childrenInfo.m_childInfos[0].m_syncToParent = true;
  } else if (flags & 1) {
    if (m_selectedIndexCanChangeAfterActivate) {
      if (m_generators.getSize() > 0 && m_currentGeneratorIndex >= 0 &&
          m_currentGeneratorIndex < m_generators.getSize() &&
          m_generators[m_currentGeneratorIndex]) {
        childrenInfo.m_childInfos.setSize(1);
        childrenInfo.m_childInfos[0].m_node = m_generators[m_currentGeneratorIndex];
      }
    } else if (m_generators.getSize() > 0 && m_generatorIndexAtActivate >= 0 &&
               m_generatorIndexAtActivate < m_generators.getSize() &&
               m_generators[m_generatorIndexAtActivate]) {
      childrenInfo.m_childInfos.setSize(1);
      childrenInfo.m_childInfos[0].m_node = m_generators[m_generatorIndexAtActivate];
    }
  } else {
    int count = 0;
    for (int i = 0, n = m_generators.getSize(); i < n; ++i) {
      if (m_generators[i]) {
        childrenInfo.m_childInfos.setSize(count + 1);
        childrenInfo.m_childInfos[count++].m_node = m_generators[i];
      }
    }
  }
}
}   // namespace f4m_141eed460

// @f4 0x141eed820
namespace f4m_141eed820 {
// src: PC_PDB_2019 0x141eed820
class hkbCharacter;
class hkStringPtr {
public:
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};
class hkbGenerator { public: virtual ~hkbGenerator(); char pad[0x80]; };
class hkbManualSelectorGenerator : public hkbGenerator {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    hkbGenerator** m_generators_data;
    int m_generators_size;
    int m_generators_cap;
    short m_selectedGeneratorIndex;
};
bool hkbManualSelectorGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorString) const {
    int n = m_generators_size;
    if (n == 0) {
        errorString = "You must have at least one child generator.";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        if (m_generators_data[i] == 0) {
            errorString = "At least one of the child generators is null.";
            return false;
        }
    }
    if (m_selectedGeneratorIndex < 0 || m_selectedGeneratorIndex >= n) {
        errorString = "The selected generator is out of range.";
        return false;
    }
    return true;
}
}   // namespace f4m_141eed820

// @f4 0x141eed8c0
namespace f4m_141eed8c0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141eecd00(uint64_t, uint64_t);

void FUN_141eed8c0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  FUN_141eecd00((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eed8c0

// @f4 0x141eed910
namespace f4m_141eed910 {
class hkbBehaviorGraph;
class hkbGeneratorSyncInfo;

extern void FUN_1414b0100(void *self) throw();
extern void *FUN_1414b0210(void *self, const void *string);
extern void *FUN_1418bc4e0(void *self, const hkbGeneratorSyncInfo &syncInfo);
extern void FUN_14189a230(void *self);

struct StrPtr {
  void *m_stringAndFlag;
  StrPtr() throw() { FUN_1414b0100(this); }
  StrPtr &operator=(const StrPtr &string) {
    FUN_1414b0210(this, &string);
    return *this;
  }
};

struct hkbNodeInfo {
  char m_pad[0x3c];
  enum Flags {
    FLAG_NONE = 0,
    FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4,
    FLAG_IS_MODIFIER_ENABLED = 1 << 6
  };
  hkFlags<Flags, hkInt8> m_flags;
  bool hasActivateBeenCalled() const { return m_flags.anyIsSet(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  bool isModifierEnabled() const { return m_flags.anyIsSet(FLAG_IS_MODIFIER_ENABLED); }
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
  char m_syncInfo[0xb8 - 0x10];
};

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
  hkbNodeInternalStateInfo() : m_internalState(0) {}
  virtual ~hkbNodeInternalStateInfo();
  hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
  StrPtr m_name;
  hkRefPtr<hkReferencedObject> m_internalState;
  hkUint16 m_nodeId;
  hkBool m_hasActivateBeenCalled;
  hkBool m_isModifierEnabled;
};

class hkbNode : public hkReferencedObject {
public:
  char m_pad[0x28];
  StrPtr m_name;
  hkUint16 m_id;
  hkbNodeInfo *m_nodeInfo;
  char m_pad2[0x78 - 0x50];
  hkbGeneratorSyncInfo *m_syncInfo;
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual hkReferencedObject *createInternalState();
  virtual void getInternalState(hkReferencedObject &internalState) const;
};

class hkbBehaviorGraph {
public:
  hkbNode *getNodeClone(hkbNode *nodeTemplate) const;
};

class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    hkbNode *m_transitionEffect;
    hkbNodeInternalStateInfo *m_transitionEffectInternalStateInfo;
    short m_transitionReferences[6];
    int m_fromStateId, m_toStateId;
    hkBool m_isReturnToPreviousState;
  };
};

class hkbGenerator : public hkbNode {};

class hkbManualSelectorGeneratorInternalState : public hkReferencedObject {
public:
  hkInt8 m_currentGeneratorIndex, m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator : public hkbGenerator {
public:
  char m_pad4[0xc0 - 0x80];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
  virtual void getInternalStateUser(const hkbBehaviorGraph &rootBehavior, hkReferencedObject &internalState) const;
};

// src: PC_PDB_2019 0x141eed910
void hkbManualSelectorGenerator::getInternalStateUser(const hkbBehaviorGraph &rootBehavior,
                                                      hkReferencedObject &_internalState) const {
  hkbManualSelectorGeneratorInternalState &internalState =
      static_cast<hkbManualSelectorGeneratorInternalState &>(_internalState);
  for (int i = m_activeTransitions.getSize() - 1; i >= 0; i--) {
    hkbNode *te = m_activeTransitions[i].m_transitionEffect;
    hkbNode *clone = rootBehavior.getNodeClone(te);
    if (clone && clone->m_nodeInfo && clone->m_nodeInfo->hasActivateBeenCalled()) {
      hkReferencedObject *state = te->createInternalState();
      if (state) {
        te->getInternalState(*state);
        hkbNodeInternalStateInfo *info = new hkbNodeInternalStateInfo;
        info->m_internalState.setAndDontIncrementRefCount(state);
        hkbNodeInfo *nodeInfo = te->m_nodeInfo;
        hkbReferencedGeneratorSyncInfo *sync;
        void *mem = hkbReferencedGeneratorSyncInfo::operator new(sizeof(hkbReferencedGeneratorSyncInfo));
        if (mem)
          sync = (hkbReferencedGeneratorSyncInfo *)FUN_1418bc4e0(mem, *te->m_syncInfo);
        else
          sync = 0;
        info->m_syncInfo.setAndDontIncrementRefCount(sync);
        info->m_hasActivateBeenCalled = nodeInfo->hasActivateBeenCalled();
        info->m_isModifierEnabled = nodeInfo->isModifierEnabled();
        info->m_name = te->m_name;
        info->m_nodeId = te->m_id;
        internalState.m_activeTransitions[i].m_transitionEffectInternalStateInfo = info;
      }
    } else {
      internalState.m_activeTransitions.removeAtAndCopy(i);
    }
  }
}
}   // namespace f4m_141eed910

// @f4 0x141eedbb0
namespace f4m_141eedbb0 {
class hkbNodeInternalStateInfo;
class hkbBehaviorGraph {
public:
  hkUint16 getUniqueIdForTransitionEffect();
};
class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  __forceinline hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
class hkbNode : public hkReferencedObject {
public:
  char m_pad[0x30];
  hkUint16 m_id;
  char m_pad2[0x88 - 0x10 - 0x30 - 2];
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
  virtual void v14();
  virtual hkbNode *cloneNode(hkbBehaviorGraph &rootBehavior) const;
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void setInternalStateUser(const hkbContext &context, const hkReferencedObject &internalState,
                                    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> &nodeIdToInternalState);
};
class hkbGenerator : public hkbNode {
};
class hkbTransitionEffect : public hkbGenerator {};
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
  char m_blendState[0x10];
  hkbGenerator *m_fromGenerator;
  hkbGenerator *m_toGenerator;
};
class hkbManualSelectorGenerator : public hkbGenerator {
public:
  hkArray<hkbGenerator *> m_generators;
  short m_selectedGeneratorIndex;
  void *m_indexSelector;
  hkBool m_selectedIndexCanChangeAfterActivate;
  hkbTransitionEffect *m_generatorChangedTransitionEffect;
  short m_currentGeneratorIndex, m_generatorIndexAtActivate;
  struct ActiveTransitionInfo {
    hkbTransitionEffect *m_transitionEffect;
    const hkbNodeInternalStateInfo *m_transitionEffectInternalStateInfo;
    short m_transitionReferences[6];
    int m_fromStateId, m_toStateId;
    hkBool m_isReturnToPreviousState;
  };
  hkArray<ActiveTransitionInfo> m_activeTransitions;
  virtual void setInternalStateUser(const hkbContext &context, const hkReferencedObject &internalState,
                                    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> &nodeIdToInternalState);
};
class hkbManualSelectorGeneratorInternalState : public hkReferencedObject {
public:
  hkInt8 m_currentGeneratorIndex, m_generatorIndexAtActivate;
  hkArray<hkbManualSelectorGenerator::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141eedbb0
void hkbManualSelectorGenerator::setInternalStateUser(
    const hkbContext &context, const hkReferencedObject &internalStateIn,
    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> &nodeIdToInternalState) {
  const hkbManualSelectorGeneratorInternalState &state =
      static_cast<const hkbManualSelectorGeneratorInternalState &>(internalStateIn);
  const int numTransitions = m_activeTransitions.getSize();
  for (int i = 0; i < numTransitions; ++i) {
    ActiveTransitionInfo &active = m_activeTransitions[i];
    hkbBlendingTransitionEffect *te = static_cast<hkbBlendingTransitionEffect *>(
        m_generatorChangedTransitionEffect->cloneNode(*context.getRootBehavior()));
    te->m_id = context.getRootBehavior()->getUniqueIdForTransitionEffect();
    active.m_transitionEffect = te;
    const hkbNodeInternalStateInfo *info = state.m_activeTransitions[i].m_transitionEffectInternalStateInfo;
    if (info) {
      nodeIdToInternalState.insert(te->m_id, info);
      active.m_transitionEffectInternalStateInfo = 0;
    }
    te->m_toGenerator = m_generators[active.m_toStateId];
    te->m_fromGenerator = active.m_fromStateId < 0
                              ? m_activeTransitions[-(active.m_fromStateId + 1)].m_transitionEffect
                              : m_generators[active.m_fromStateId];
  }
}
}   // namespace f4m_141eedbb0

// @f4 0x141eedcf0
namespace f4m_141eedcf0 {
void FUN_14188b200(void* a, void* b);

void FUN_141eedcf0(void* unused1, void* unused2, void** slot, void* value)
{
    void* current = *slot;
    if (value != current)
        FUN_14188b200(current, value);
}
}   // namespace f4m_141eedcf0

// @f4 0x141eedd10
namespace f4m_141eedd10 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_141eedd10()
{
    return true;
}
}   // namespace f4m_141eedd10

// @f4 0x141eedd20
namespace f4m_141eedd20 {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbGeneratorSyncInfo;

class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo() throw();

    static void* operator new(hk_size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    static void operator delete(void*, hk_size_t) {}

    uint8_t pad00[0x8e];
    bool m_isSyncing;
    uint8_t pad8f[0x19];
};

void FUN_1416550a0(void* dst, const void* src, int size) throw();

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbCharacter {
public:
    uint8_t pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbNode : public hkReferencedObject {
public:
    virtual ~hkbNode();
    virtual void vf04() {}
    virtual void vf05() {}
    virtual void vf06() {}
    virtual void vf07() {}
    virtual void vf08() {}
    virtual void vf09() {}
    virtual void vf10() {}
    virtual void vf11() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void vf14() {}
    virtual void vf15() {}
    virtual void vf16() {}
    virtual void vf17() {}
    virtual void vf18() {}
    virtual void vf19() {}
    virtual void vf20() {}
    virtual void vf21() {}
    virtual void vf22() {}
    virtual void vf23() {}
    virtual void vf24() {}

    uint8_t pad10[0x68];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbBehaviorGraph : public hkbNode {
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();
};

class hkbGenerator : public hkbNode {
public:
    virtual void updateSync(const hkbContext& context);

    hkbGeneratorSyncInfo& accessSyncInfo()
    {
        if (!m_syncInfo) {
            m_syncInfo = new hkbGeneratorSyncInfo();
        }
        return *m_syncInfo;
    }
};

struct ActiveTransitionInfo {
    hkbNode* m_transitionEffect;
    uint8_t pad08[0x20];
};

class hkbManualSelectorGenerator : public hkbGenerator {
public:
    virtual void updateSync(const hkbContext& context);

    uint8_t pad80[8];
    hkArray<hkbNode*, hkContainerHeapAllocator> m_generators;
    short m_selectedGeneratorIndex;
    uint8_t pad9a[0x1e];
    short m_currentGeneratorIndex;
    uint8_t padba[6];
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;
};

// src: PC_PDB_2019 0x141eedd20
void hkbManualSelectorGenerator::updateSync(const hkbContext& context)
{
    if (m_activeTransitions.getSize() > 0) {
        hkbGeneratorSyncInfo* source = m_activeTransitions.back().m_transitionEffect->m_syncInfo;
        hkbGeneratorSyncInfo& dest = accessSyncInfo();
        FUN_1416550a0(&dest, source, sizeof(hkbGeneratorSyncInfo));
        dest.m_isSyncing = false;
    } else {
        hkbBehaviorGraph* graph = context.m_rootBehavior;
        if (!graph) {
            graph = context.m_character->m_behaviorGraph;
        }
        hkbGeneratorSyncInfo* source = graph->getNodeClone(m_generators[m_currentGeneratorIndex])->m_syncInfo;
        hkbGeneratorSyncInfo& dest = accessSyncInfo();
        FUN_1416550a0(&dest, source, sizeof(hkbGeneratorSyncInfo));
        dest.m_isSyncing = false;
    }
}
}   // namespace f4m_141eedd20

// @f4 0x141eeddf0
namespace f4m_141eeddf0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkReferencedObject
{
public:
    virtual void hkVirtual0() {}
    virtual void hkVirtual1() {}
    virtual void hkVirtual2() {}
    virtual void destroyIt() {}
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value - 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                const_cast<hkReferencedObject*>(this)->destroyIt();
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbGenerator : public hkReferencedObject
{
public:
};

template <class Element>
class hkArrayBase
{
public:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

template <>
__forceinline void hkArray<hkbGenerator*, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkbGenerator*));
    }
    int count = size - m_size;
    hkbGenerator** dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
        dest[i] = nullptr;
    m_size = size;
}

class hkbManualSelectorGenerator
{
public:
    void setGenerator(int index, hkbGenerator* generator);

private:
    unsigned char m_padding[0x88];
    hkArray<hkbGenerator*, hkContainerHeapAllocator> m_generators;
};

// src: PC_PDB_2019 0x141eeddf0
void hkbManualSelectorGenerator::setGenerator(int index, hkbGenerator* generator)
{
    if (m_generators.m_size <= index)
    {
        m_generators.setSize(index + 1);
    }
    else
    {
        hkbGenerator* old = m_generators.m_data[index];
        if (old)
            old->removeReference();
    }
    m_generators.m_data[index] = generator;
    generator->addReference();
}
}   // namespace f4m_141eeddf0

// @f4 0x141eedf00
namespace f4m_141eedf00 {
struct Data_141eedf00
{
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
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint64_t unk70;                      
    uint64_t unk78;                      
    uint64_t unk80;                      
    uint64_t unk88;                      
    uint32_t count;                      
    uint32_t unk94;                      
    uint16_t word;                       
    uint16_t unk9a;                      
    uint32_t unk9c;                      
    void* target;                        
};

void FUN_141eee000(void* target, void* arg2, void* owner, int flags, uint16_t word, uint32_t index);

void FUN_141eedf00(Data_141eedf00* owner, void* arg2)
{
    FUN_141eee000(owner->target, arg2, owner, -1, owner->word, owner->count - 1);
}
}   // namespace f4m_141eedf00

// @f4 0x141eedf40
namespace f4m_141eedf40 {
// src: PC_PDB_2019 0x141eedf40

extern char DAT_142dc2218[];
extern char DAT_142e9faf8[];

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
    unsigned char tail[0x0c];
};

struct hkbGeneratorPartitionInfo
{
    unsigned char data[0x38];
};

extern void FUN_1418bb890(hkbNode* node, hkFinishLoadedObjectFlag flag);
extern void FUN_141872490(void* partitionInfo);

struct hkbManualSelectorGenerator
{
    hkbNode base;
    hkbGeneratorPartitionInfo partitionInfo;
    unsigned char tail[0x48];

    hkbManualSelectorGenerator(hkFinishLoadedObjectFlag flag);
};

hkbManualSelectorGenerator::hkbManualSelectorGenerator(hkFinishLoadedObjectFlag flag)
{
    FUN_1418bb890(&base, flag);
    base.vtable = DAT_142dc2218;
    FUN_141872490(&partitionInfo);
    base.vtable = DAT_142e9faf8;
    if (flag.m_finishing != 0)
        base.flags = 5;
}
}   // namespace f4m_141eedf40

// @f4 0x141eedfb0
namespace f4m_141eedfb0 {
struct Allocator_141eedfb0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141eedfb0(Allocator_141eedfb0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141eedfb0
