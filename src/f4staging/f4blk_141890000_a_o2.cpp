// src/f4staging/f4blk_141890000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14189a020
namespace f4m_14189a020 {
typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;
typedef unsigned short hkUint16;

class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dca50
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <typename KEY, typename VAL, typename ALLOCATOR>
class hkPointerMap
{
public:
    void insert(KEY key, VAL val) { m_map.insert(ALLOCATOR::get(), hkUlong(key), hkUlong(val)); }

    hkMapBase<hkUlong, hkUlong, hkMapOperations<hkUlong> > m_map;
};

class hkbStateMachine
{
public:
    class TransitionInfoArray;

    struct StateInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        hkUint64 unk30;
        hkUint64 unk38;
        hkUint64 unk40;
        hkUint64 unk48;
        TransitionInfoArray* m_transitions;
    };

    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const;

private:
    // src: PC_PDB_2019 0x1418a0830
    static void insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents);

public:
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0A0;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int unk0B8;
    int unk0BC;
    hkUint64 unk0C0;
    hkUint64 unk0C8;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkUint64 unk0E8;
    hkUint64 unk0F0;
    hkUint64 unk0F8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    unsigned int unk140;
    hkUint16 m_currentStateIndexAndEntered;
};

// src: PC_PDB_2019 0x14189a020
void hkbStateMachine::getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const
{
    insertActiveEvents(m_states.m_data[m_currentStateIndexAndEntered >> 1]->m_transitions, activeEvents);
    insertActiveEvents(m_wildcardTransitions, activeEvents);

    if (unk0AC >= 0)
    {
        activeEvents.insert(unk0AC, true);
    }
    if (unk0B0 >= 0)
    {
        activeEvents.insert(unk0B0, true);
    }
    if (unk0B4 >= 0)
    {
        activeEvents.insert(unk0B4, true);
    }
    if (unk0B8 >= 0)
    {
        activeEvents.insert(unk0B8, true);
    }
}
}   // namespace f4m_14189a020

// @f4 0x14189a100
namespace f4m_14189a100 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
template <class K> struct hkMapOperations {};
template <class K, class V, class Ops>
class hkMapBase {
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);
};
template <class K, class V, class Ops = hkMapOperations<K> >
class hkMap : public hkMapBase<K, V, Ops> {};
template <class K, class V, class Allocator>
class hkPointerMap {
public:
    void insert(K key, V val) { m_map.insert(Allocator::get(), static_cast<uint64_t>(key), static_cast<uint64_t>(val)); }
    hkMap<uint64_t, uint64_t> m_map;
};
class hkbGenerator { public: virtual ~hkbGenerator(); };
class hkbStateMachine : public hkbGenerator {
public:
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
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
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t unkb8;
    int m_syncVariableIndex;   // bc
};

// src: PC_PDB_2019 0x14189a100
void hkbStateMachine::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const {
    if (m_syncVariableIndex >= 0)
        activeVariables.insert(m_syncVariableIndex, true);
}
}   // namespace f4m_14189a100

// @f4 0x14189a130
namespace f4m_14189a130 {
// src: PC_PDB_2019 0x14189a130

class hkbContext
{
};

class hkbGeneratorOutput
{
public:
    void* m_tracks;    // 0x00
    bool m_deleteTracks;  // 0x08
};

class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& src, hkbGeneratorOutput& dst);
};

class hkbStateMachine
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
                          hkbGeneratorOutput& output, float timeOffset) const;

    unsigned char m_unk000[0xc0];  // 0x008
    bool m_hasStateToGenerate;     // 0x0c8
};

void hkbStateMachine::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
                               hkbGeneratorOutput& output, float timeOffset) const
{
    if (!m_hasStateToGenerate)
        return;

    const hkbGeneratorOutput* childrenOutput = *activeChildrenOutput;
    if (&output == childrenOutput)
        return;

    hkbGeneratorOutputUtils::copyGeneratorOutput(*childrenOutput, output);
}
}   // namespace f4m_14189a130

// @f4 0x14189a160
namespace f4m_14189a160 {
struct Obj_14189a160
{
    bool FUN_14189a160();
};

bool Obj_14189a160::FUN_14189a160()
{
    return true;
}
}   // namespace f4m_14189a160

// @f4 0x14189a220
namespace f4m_14189a220 {
struct Object;

struct Object
{
    uint8_t pad0[0x141];
    unsigned char m141; // +0x141
};


void FUN_14189a220(Object* apArg1)
{
    apArg1->m141 = 1;
}
}   // namespace f4m_14189a220

// @f4 0x14189a230
namespace f4m_14189a230 {
// addr: 0x14189a230
// src: reasoned

struct RefObject_14189a230 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void DeleteThis();

    union {
        struct {
            uint16_t refCount;
            uint16_t flags;
        };
        volatile long rawRefCount;
    };
};

struct Holder_14189a230 {
    void* unk00;
    RefObject_14189a230* value;
};

void FUN_14189a230(Holder_14189a230* holder)
{
    RefObject_14189a230* object = holder->value;
    if (!object || object->flags == 0) {
        return;
    }

    long count;
    long next;
    do {
        count = object->rawRefCount;
        next = (((count - 1) ^ count) & 0xFFFF) ^ count;
    } while (_InterlockedCompareExchange(&object->rawRefCount, next, count) != count);

    if ((uint16_t)next == 0) {
        object->DeleteThis();
    }
}
}   // namespace f4m_14189a230

// @f4 0x14189a280
namespace f4m_14189a280 {
// src: PC_PDB_2019 0x14189a280 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkArray_hkbStateMachine_TransitionInfo_hkContain_e898
{
    hkArray_hkbStateMachine_TransitionInfo_hkContain_e898() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_21
{
    hkBool_21() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x6];
};

namespace hkbStateMachine {
class TransitionInfoArray : public hkReferencedObject
{
public:
    TransitionInfoArray();

    hkArray_hkbStateMachine_TransitionInfo_hkContain_e898 m_transitions;   // 10 hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator>
    hkBool m_hasEventlessTransitions;   // 20 hkBool
    hkBool_21 m_hasTimeBoundedTransitions;   // 21 hkBool
};
}


hkbStateMachine::TransitionInfoArray::TransitionInfoArray()
    : m_transitions(), m_hasEventlessTransitions(), m_hasTimeBoundedTransitions()
{
}
}   // namespace f4m_14189a280

// @f4 0x14189a2c0
namespace f4m_14189a2c0 {
struct Item_14189a2c0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    int32_t flag;     
    uint32_t unk34;   
    uint32_t unk38;   
    uint32_t unk3c;   
    uint32_t unk40;   
    uint32_t unk44;   
};

struct Owner_14189a2c0
{
    uint64_t unk00;            
    uint64_t unk08;            
    Item_14189a2c0* items;     
    int32_t count;             
};

bool FUN_14189a2c0(Owner_14189a2c0* owner)
{
    bool result = false;
    int32_t count = owner->count;
    for (int32_t i = 0; i < count; ++i)
    {
        result |= (owner->items[i].flag == -1);
    }
    return result;
}
}   // namespace f4m_14189a2c0

// @f4 0x14189a430
namespace f4m_14189a430 {
class hkbCondition;
class hkbTransitionEffect;

class hkbStateMachine
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        hkReal m_enterTime;
        hkReal m_exitTime;
    };

    struct TransitionInfo
    {
        enum FlagBits
        {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        explicit TransitionInfoArray(hkFinishLoadedObjectFlag flag);
        virtual ~TransitionInfoArray();

        hkArray<TransitionInfo> m_transitions;
        hkBool m_hasEventlessTransitions;
        hkBool m_hasTimeBoundedTransitions;
    };
};

// src: PC_PDB_2019 0x14189a430
hkbStateMachine::TransitionInfoArray::TransitionInfoArray(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_transitions(flag)
{
    if (flag.m_finishing) {
        m_hasEventlessTransitions = false;
        m_hasTimeBoundedTransitions = false;
        const hkLong numTransitions = m_transitions.getSize();
        for (hkLong i = 0; i < numTransitions; ++i) {
            const TransitionInfo& transition = m_transitions.begin()[i];
            m_hasEventlessTransitions = m_hasEventlessTransitions || transition.m_eventId == -1;
            m_hasTimeBoundedTransitions =
                m_hasTimeBoundedTransitions ||
                ((transition.m_flags & TransitionInfo::FLAG_USE_INITIATE_INTERVAL) != 0 &&
                 transition.m_initiateInterval.m_enterEventId == -1 && transition.m_initiateInterval.m_exitEventId == -1) ||
                ((transition.m_flags & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) != 0 &&
                 transition.m_triggerInterval.m_enterEventId == -1 && transition.m_triggerInterval.m_exitEventId == -1);
        }
    }
}
}   // namespace f4m_14189a430

// @f4 0x14189a9e0
namespace f4m_14189a9e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14189a9e0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = apArg2;
}
}   // namespace f4m_14189a9e0

// @f4 0x14189aa70
namespace f4m_14189aa70 {
// src: PC_PDB_2019 0x14189aa70
class hkMemoryAllocator;
class hkContainerHeapAllocator_x;
struct hkArrayUtil { static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize); };
extern hkMemoryAllocator DAT_14382a4d0;
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    long m_refDword;
    void addReference() {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
};
class hkbStateListener : public hkReferencedObject {};
struct hkArrayL {
    hkbStateListener** data;
    int size;
    int capAndFlags;
};
class hkbStateMachine_StateInfo {
public:
    void addListener(hkbStateListener* listener);
    char pad[0x30];
    hkArrayL m_listeners;
};
void FUN_14189aa70(hkbStateMachine_StateInfo* self, hkbStateListener* listener)
{
    listener->addReference();
    hkArrayL* a = &self->m_listeners;
    if (a->size == (a->capAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, a, 8);
    a->data[a->size++] = listener;
}
}   // namespace f4m_14189aa70

// @f4 0x14189af80
namespace f4m_14189af80 {
struct ListenerBase_14189af80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* arg2, float value, void* arg4);
};

struct Container_14189af80 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListenerBase_14189af80** listeners;
    int32_t listenerCount;
};

void FUN_14189af80(Container_14189af80* container, void* arg2, float value, void* arg4)
{
    for (int32_t i = 0; i < container->listenerCount; ++i) {
        ListenerBase_14189af80* listener = container->listeners[i];
        listener->unk28(arg2, value, arg4);
    }
}
}   // namespace f4m_14189af80
