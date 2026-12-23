// src/f4staging/f4blk_140c40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c44370
namespace f4m_140c44370 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct PipboyObject;
// Pipboy value base (constructor not named in the symbols).
class PipboyValue_FUN_140c47ac0 {
public:
    PipboyValue_FUN_140c47ac0(PipboyObject* parent);
    virtual ~PipboyValue_FUN_140c47ac0();
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    uint32_t id;
    uint16_t flags;
    PipboyObject* parentObject;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue_FUN_140c47ac0 {
public:
    PipboyPrimitiveValue(PipboyObject* parent, T initial) : PipboyValue_FUN_140c47ac0(parent), value(initial) {}
    virtual ~PipboyPrimitiveValue();
    T value;
};

// Pipboy array (constructor not named in the symbols).
class PipboyArray_FUN_140c04160 {
public:
    PipboyArray_FUN_140c04160(PipboyObject* parent);
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    char data[0x80];
};
void FUN_140c46630(PipboyArray_FUN_140c04160* array, float value);
void FUN_140c31a60(PipboyObject* object, const BSFixedString& name, void* value);

struct PipboyDataGroupArg_FUN_140c05010;
class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct PlayerLifeStateChanged { struct Event; };
struct PlayerInDialogueChanged { struct Event; };
class MenuOpenCloseEvent;
struct BGSInventoryListEvent { struct Event; };
struct LoadingStatusChanged { struct Event; };
struct VATSEvents { struct ModeChange; };
class UserEventEnabledEvent;

extern BSFixedString DAT_145a69ce0, DAT_145a69cf0, DAT_145a69cf8, DAT_145a69d00, DAT_145a69d08, DAT_145a69ce8,
    DAT_145a69d10, DAT_145a69d18, DAT_145a69d20, DAT_145a69d28, DAT_145a69d30, DAT_145a69d38, DAT_145a69d40;
extern float DAT_1438ca440, DAT_1438ca458, DAT_1438ca470;

// src: RTTI (PipboyStatusData and its event sink vtables)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
public:
    PipboyStatusData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyStatusData();
    PipboyObject* statusObject;
    PipboyArray_FUN_140c04160* colorArray;
};

PipboyStatusData::PipboyStatusData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), statusObject(parent)
{
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69ce0, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69cf0, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69cf8, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d00, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d08, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69ce8, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d10, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d18, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d20, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d28, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d30, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        FUN_140c31a60(object, DAT_145a69d38, new PipboyPrimitiveValue<bool>(object, false));
    }
    PipboyObject* object = statusObject;
    PipboyArray_FUN_140c04160* color = new PipboyArray_FUN_140c04160(object);
    FUN_140c31a60(object, DAT_145a69d40, color);
    colorArray = color;
    FUN_140c46630(colorArray, DAT_1438ca440);
    FUN_140c46630(colorArray, DAT_1438ca458);
    FUN_140c46630(colorArray, DAT_1438ca470);
}
}   // namespace f4m_140c44370
