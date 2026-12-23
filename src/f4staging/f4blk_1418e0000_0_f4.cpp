// src/f4staging/f4blk_1418e0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418e03a0
namespace f4m_1418e03a0 {
// src: PC_PDB_2019 0x1418e03a0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkaDefaultAnimationControlMapperData : public hkReferencedObject {
public:
    virtual ~hkaDefaultAnimationControlMapperData();
    hkReferencedObject* m_unk10;          // +0x10
    hkPodArray<uint16_t> m_unk18;         // +0x18
    hkPodArray<uint16_t> m_unk28;         // +0x28
    hkPodArray<uint16_t> m_unk38;         // +0x38
};

hkaDefaultAnimationControlMapperData::~hkaDefaultAnimationControlMapperData() {
    m_unk10->removeReference();
}
}   // namespace f4m_1418e03a0

// @f4 0x1418e0c40
namespace f4m_1418e0c40 {
class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkbNode;
class hkbBehaviorGraph
{
public:
    char pad[0x1ae];
    bool m_flag;
};

class hkbCharacter
{
public:
    char pad[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbEventBase
{
public:
    hkbEventBase() {}
    hkbEventBase(const hkbEventBase& o) : m_id(o.m_id), m_payload(o.m_payload) {}
    int m_id;
    void* m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent& o) : hkbEventBase(o), m_sender(o.m_sender) {}
    hkbNode* m_sender;
};

class hkbNode
{
public:
    virtual ~hkbNode();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    char pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    bool m_enable;
};

class hkbModifierUtils
{
public:
    static void handleEvent(const hkbContext& context, hkbModifier& modifier, hkbEvent e);
private:
    static void enableModifier(const hkbContext& context, hkbModifier& modifier);
    static bool disableModifier(const hkbContext& context, hkbModifier& modifier);
};

// src: PC_PDB_2019 0x1418e0c40
void hkbModifierUtils::handleEvent(const hkbContext& context, hkbModifier& modifier, hkbEvent e)
{
    hkStringPtr errorString;
    hkbBehaviorGraph* root = context.m_rootBehavior;
    if (!root)
        root = context.m_character->m_behaviorGraph;
    if (!root->m_flag || modifier.isValid(context.m_character, errorString))
    {
        if (modifier.m_enable)
        {
            enableModifier(context, modifier);
            modifier.handleEvent(context, e);
        }
        else
        {
            disableModifier(context, modifier);
        }
    }
}
}   // namespace f4m_1418e0c40

// @f4 0x1418e0d00
namespace f4m_1418e0d00 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142dba830[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  void beginList(const char *label, const char *first) {
    struct ListCommand : TimerCommand {
      const char *m_first;
    };
    if (m_end < m_capacityMinus16) {
      ListCommand *command = reinterpret_cast<ListCommand *>(m_end);
      command->m_command = label;
      command->m_first = first;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hkbSyncVariableSetup;
class hkbBehaviorGraph {
public:
  char m_graphState[430];
  bool m_checkNodeValidity;
};
class hkbCharacter {
public:
  char m_drivers[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
class hkbBindableCollector;
class hkbEvent;
class hkbNodeInfo;
class hkbModifier : public hkReferencedObject {
public:
  virtual void collectBindables(hkbBindableCollector &);
  virtual unsigned copyVariablesToMembers(hkbSyncVariableSetup &,
                                          hkbBehaviorGraph &, bool);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &, float);
  virtual void handleEvent(const hkbContext &, hkbEvent);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  struct ChildrenInfo;
  virtual void getChildren(int, ChildrenInfo &);
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
  char m_nodeData[64];
  bool m_enable;
};
class hkbModifierUtils {
  static void enableModifier(const hkbContext &, hkbModifier &);
  static bool disableModifier(const hkbContext &, hkbModifier &);

public:
  static void update(const hkbContext &, hkbModifier &, float,
                     hkbSyncVariableSetup &);
};

// src: PC_PDB_2019 0x1418e0d00
void hkbModifierUtils::update(const hkbContext &context, hkbModifier &modifier,
                              float timestep,
                              hkbSyncVariableSetup &syncVariableSetup) {
  hkMonitorStream::getInstance().beginList("LthkbModifierUtils::update",
                                           "StcopyVariablesToMembers");
  unsigned bindings = modifier.copyVariablesToMembers(syncVariableSetup,
                                                      *context.root(), false);
  hkStringPtr errorString;
  if (!context.root()->m_checkNodeValidity ||
      modifier.isValid(context.m_character, errorString)) {
    if (modifier.m_enable) {
      hkMonitorStream::getInstance().timer("StactivateModifier");
      enableModifier(context, modifier);
      hkMonitorStream::getInstance().timer("Stmodifier.update");
      modifier.update(context, timestep);
    } else {
      hkMonitorStream::getInstance().timer("StdeactivateModifier");
      bindings = bindings && disableModifier(context, modifier);
    }
    if (bindings) {
      hkMonitorStream::getInstance().timer("StcopyVariablesToMembers OUTPUT");
      modifier.copyVariablesToMembers(syncVariableSetup, *context.root(), true);
    }
  }
  hkMonitorStream::getInstance().timer(DAT_142dba830);
}
}   // namespace f4m_1418e0d00
