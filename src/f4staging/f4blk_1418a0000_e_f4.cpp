// src/f4staging/f4blk_1418a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x1418ae0f0
namespace f4m_1418ae0f0 {
class hkbEventPayload;
class hkaAnimationBinding;
class hkbBehaviorGraph;
class hkbCharacter;

class hkbBindable : public hkReferencedObject
{
    char m_bindingData[0x20];
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState { CLONE_STATE_CLONE = 2 };

    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkUint8 m_nodeType;
    void* m_cloneInfo;
};

class hkbGenerator : public hkbNode
{
    char m_generatorData[0x28];
};

class hkbEventBase
{
public:
    hkbEventBase(int id, hkbEventPayload* payload) : m_id(id), m_payload(payload) {}

private:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
        : hkbEventBase(id, payload), m_sender(sender)
    {
    }

private:
    hkbNode* m_sender;
};

struct hkbEventProperty
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    struct Trigger
    {
        float m_time;
        hkbEventProperty m_event;
    };

    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger> m_triggers;
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;
};

class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
    char m_graphData[0x58];

public:
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

class hkbBehaviorGraph : public hkbGenerator
{
    char m_graphSetup[0x50];

public:
    hkRefPtr<hkbBehaviorGraphData> m_data;

private:
    char m_graphMappings[0x20];
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;

public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;

    int getInternalEventId(int externalId) const
    {
        if (!m_eventIdMap) {
            return externalId;
        }
        return m_eventIdMap->getInternal(externalId);
    }
};

class hkbCharacter : public hkReferencedObject
{
    char m_characterSetup[0x70];

public:
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

class hkbContext
{
public:
    __forceinline hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behavior.val();
    }
    hkbBehaviorGraph* getBehavior() const { return m_behavior; }

    __forceinline const hkbBehaviorGraphStringData* getRootStringData() const
    {
        const hkbBehaviorGraph* root = getRootBehavior();
        if (!root || !root->m_data) {
            return 0;
        }
        return root->m_data->m_stringData.val();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbClipGenerator : public hkbGenerator
{
    enum FlagBits { FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS = 16 };
    enum { USE_TEMPLATE_EVENT_IDS = 4 };

    char m_clipSetup[0x2c];
    float m_cropStartAmountLocalTime;
    char m_playbackSetup[0x17];
    hkFlags<FlagBits, hkUint8> m_flags;

    void addTriggersFromBindingSet(const hkbContext& context, hkbAnimationBindingWithTriggers* binding);

public:
    float getDurationLocalTime() const;
    void addTrigger(float time, const hkbEventBase& event, bool relativeToEndOfClip,
                    bool acyclic, bool isAnnotation);
};

extern hkError* DAT_145b03130;

// src: PC_PDB_2019 0x1418ae0f0
void hkbClipGenerator::addTriggersFromBindingSet(const hkbContext& context,
                                                hkbAnimationBindingWithTriggers* binding)
{
    if (!binding || m_flags.anyIsSet(FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS)) {
        return;
    }

    const int triggerCount = binding->m_triggers.getSize();
    if (triggerCount <= 0) {
        return;
    }

    const float duration = getDurationLocalTime();
    for (int i = 0; i < triggerCount; ++i) {
        const hkbAnimationBindingWithTriggers::Trigger* trigger = &binding->m_triggers[i];
        const float localTime = trigger->m_time - m_cropStartAmountLocalTime;
        if (!(localTime >= 0.0f) || localTime > duration) {
            continue;
        }

        const hkbEventProperty& eventProperty = trigger->m_event;
        const int externalId = eventProperty.m_id;
        hkbEventPayload* const payload = eventProperty.m_payload.val();
        const hkbBehaviorGraph* behavior = context.getBehavior();
        if (m_userData == USE_TEMPLATE_EVENT_IDS && behavior && behavior->m_cloneState == hkbNode::CLONE_STATE_CLONE) {
            if (context.getRootBehavior()) {
                behavior = static_cast<hkbBehaviorGraph*>(context.getRootBehavior()->getNodeTemplate(behavior));
            }
        }

        const int eventId = behavior ? behavior->getInternalEventId(externalId) : -1;
        if (eventId == -1) {
            hkStringBuf warning;
            const hkbBehaviorGraphStringData* stringData = context.getRootStringData();
            const int eventCount = stringData ? stringData->m_eventNames.getSize() : 0;
            warning.printf("%s: Could not find event %d (%s) in graph %s ", m_name.cString(), externalId,
                           externalId >= 0 && externalId < eventCount
                               ? stringData->m_eventNames[externalId].cString()
                               : "unknown",
                           context.getBehavior() ? context.getBehavior()->m_name.cString() : "null");
            DAT_145b03130->message(hkError::MESSAGE_WARNING, 0, warning.cString(),
                                  "Generator\\Clip\\hkbClipGenerator.cpp", 259);
        } else {
            const hkbEvent event(eventId, payload, 0);
            addTrigger(localTime, event, false, false, true);
        }
    }
}
}   // namespace f4m_1418ae0f0

// @f4 0x1418ae3c0
namespace f4m_1418ae3c0 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f);
    const char* m_stringAndFlag;
};
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(hkFinishLoadedObjectFlag) {}
    T* m_pntr;
};
template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t m_type;   // 43
    uint32_t unk44;
    uint64_t unk48;
};
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
    virtual ~hkbGenerator();
    hkbGeneratorPartitionInfo m_partitionInfo;   // 50
};
class hkbClipTriggerArray;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
struct hkaAnimationSampleOnlyJob { struct AnimationData { uint64_t a, b; }; };
class hkbClipGenerator : public hkbGenerator {
public:
    enum { HKB_NODE_TYPE_CLIP_GENERATOR = 4 };
    struct Echo { float a, b, c, d; };
    hkbClipGenerator(hkFinishLoadedObjectFlag flag);
    virtual ~hkbClipGenerator();
    hkStringPtr m_animationBundleName;                     // 88
    hkStringPtr m_animationName;                           // 90
    hkRefPtr<hkbClipTriggerArray> m_triggers;              // 98
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    hkArray<hkaAnimationSampleOnlyJob::AnimationData> m_animDatas;   // c0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;          // d0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;                 // d8
    hkaDefaultAnimationControlMapperData* m_mapperData;               // e0
    hkaAnimationBinding* m_binding;                                   // e8
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    hkArray<Echo> m_echos;                                            // 130
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
};

// src: PC_PDB_2019 0x1418ae3c0
hkbClipGenerator::hkbClipGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag), m_animationBundleName(flag), m_animationName(flag), m_triggers(flag), m_binding(0) {
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_CLIP_GENERATOR;
}
}   // namespace f4m_1418ae3c0

// @f4 0x1418ae7c0
namespace f4m_1418ae7c0 {
// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject; 16-bit reference count in the low half of the word at +8, memory size and
// flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject : public hkBaseObject
{
public:
    virtual void unk01();
    virtual void unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;
        struct
        {
            short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() {}

    __forceinline hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }

    T* val() const { return m_pntr; }

    T* m_pntr;
};

// src: Havok (hkBool)
class hkBool
{
public:
    char m_bool;
};

// src: Havok (hkTrait::TraitBool)
namespace hkTrait
{
    template <int B>
    struct TraitBool
    {
    };
}

// src: Havok (hkbEventPayload)
class hkbEventPayload : public hkReferencedObject
{
};

// src: Havok (hkbEventBase)
class hkbEventBase
{
public:
    __forceinline hkbEventBase(const hkbEventBase& eb)
    {
        m_id = eb.m_id;
        m_payload.m_pntr = 0;
        hkbEventPayload* p = eb.m_payload.m_pntr;
        if (p)
            p->addReference();
        if (m_payload.m_pntr)
            m_payload.m_pntr->removeReference();
        m_payload.m_pntr = p;
    }

    int m_id;                               // 00
    hkRefPtr<hkbEventPayload> m_payload;    // 08
};

// src: Havok (hkbEventProperty)
class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty(const hkbEventProperty& ep) : hkbEventBase(ep) {}
};

// src: PC_PDB_2019 (hkbClipTrigger)
class hkbClipTrigger
{
public:
    float m_localTime;              // 00
    hkbEventProperty m_event;       // 08
    hkBool m_relativeToEndOfClip;   // 18
    hkBool m_acyclic;               // 19
    hkBool m_isAnnotation;          // 1a
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418ae7c0
template <typename T>
void hkArrayUtil::constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) T(tcopy);
}

template void hkArrayUtil::constructWithCopy<hkbClipTrigger>(hkbClipTrigger* t, int n, const hkbClipTrigger& tcopy,
                                                             hkTrait::TraitBool<0>);
}   // namespace f4m_1418ae7c0

// @f4 0x1418aeb90
namespace f4m_1418aeb90 {
// src: PC_PDB_2019 0x1418aeb90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkRefPtr_hkaAnimation
{
    hkRefPtr_hkaAnimation() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator_30
{
    hkArray_short_hkContainerHeapAllocator_30() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator_40
{
    hkArray_short_hkContainerHeapAllocator_40() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_hkaAnimationBinding_BlendHint_signed_bf5a
{
    hkEnum_enum_hkaAnimationBinding_BlendHint_signed_bf5a() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkaAnimationBinding();

    hkStringPtr m_originalSkeletonName;   // 10
    hkRefPtr_hkaAnimation m_animation;   // 18 hkRefPtr<hkaAnimation>
    hkArray_short_hkContainerHeapAllocator m_transformTrackToBoneIndices;   // 20 hkArray<short,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator_30 m_floatTrackToFloatSlotIndices;   // 30 hkArray<short,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator_40 m_partitionIndices;   // 40 hkArray<short,hkContainerHeapAllocator>
    hkEnum_enum_hkaAnimationBinding_BlendHint_signed_bf5a m_blendHint;   // 50 hkEnum<enum hkaAnimationBinding::BlendHint,signed char>
};

hkaAnimationBinding::hkaAnimationBinding()
    : m_originalSkeletonName(), m_animation(), m_transformTrackToBoneIndices(), m_floatTrackToFloatSlotIndices(), m_partitionIndices(), m_blendHint()
{
}
}   // namespace f4m_1418aeb90
