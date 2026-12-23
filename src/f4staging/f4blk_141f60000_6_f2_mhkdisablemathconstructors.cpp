// src/f4staging/f4blk_141f60000_6_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f66590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f66590 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf

extern "C" unsigned long DAT_145b02f18;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" char DAT_142c630d0[];

class hkbEventPayload;
class hkbNode;
class hkbBehaviorGraph;

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;
};

template <typename T>
class hkQueue
{
public:
    void enqueue(const T& element);
};

class hkbEventQueue
{
public:
    hkQueue<hkbEvent> m_queue;
};

class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap() {}
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual int getExternal(int internalId) const = 0;
};

class hkbBehaviorGraph
{
public:
    char pad00[0xf0];
    hkbSymbolIdMap* m_eventIdMap;
};

class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        char pad00[0x14];
        short m_worldFromModelOffset;
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbCharacter
{
public:
    char pad00[0x30];
    hkbGeneratorOutput* m_poseLocal;
    char pad38[0x80];
    hkbEventQueue* m_eventQueue;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
};

struct hkMonitorStreamLocal
{
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStreamLocal& getInstance()
    {
        return *static_cast<hkMonitorStreamLocal*>(TlsGetValue(DAT_145b02f18));
    }

    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    char* getEnd() const
    {
        return m_end;
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }
};

class hkbNode
{
public:
    virtual ~hkbNode() {}
};

class hkbModifier : public hkbNode
{
public:
    char pad08[0x58];
};

class BSDistTriggerModifier : public hkbModifier
{
public:
    hkVector4f m_targetPosition;
    float m_distance;
    float m_distanceTrigger;
    hkbEventProperty m_triggerEvent;

    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141f66590
void BSDistTriggerModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    (void)inOut;

    {
        hkMonitorStreamLocal& stream = hkMonitorStreamLocal::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStreamLocal::TimerCommand* h = reinterpret_cast<hkMonitorStreamLocal::TimerCommand*>(stream.getEnd());
            h->m_commandAndMonitor = "TtBSDistTriggerModifier";
            h->setTime();
            stream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    hkbGeneratorOutput::Tracks* tracks = context.m_character->m_poseLocal->m_tracks;
    const hkVector4f& pos = *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(tracks) + tracks->m_worldFromModelOffset);
    hkVector4f delta;
    delta.setSub(m_targetPosition, pos);
    hkSimdFloat32 dist = delta.length<3>();
    m_distance = dist.getReal();

    int eventId = m_triggerEvent.m_id;
    if (eventId != -1 && dist.getReal() <= m_distanceTrigger)
    {
        hkbEventQueue* eventQueue = context.m_eventQueue;
        hkbSymbolIdMap* eventIdMap = context.m_behavior->m_eventIdMap;
        if (!eventQueue)
        {
            eventQueue = context.m_character->m_eventQueue;
        }

        hkbEvent ev;
        ev.m_id = eventId;
        ev.m_payload = m_triggerEvent.m_payload;
        ev.m_sender = this;
        if (eventIdMap)
        {
            ev.m_id = eventIdMap->getExternal(eventId);
        }
        eventQueue->m_queue.enqueue(ev);
    }

    {
        hkMonitorStreamLocal& stream = hkMonitorStreamLocal::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStreamLocal::TimerCommand* h = reinterpret_cast<hkMonitorStreamLocal::TimerCommand*>(stream.getEnd());
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            stream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace f4m_141f66590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
