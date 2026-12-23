// src/f4staging/f4blk_140c30000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x140c3c330
namespace f4m_140c3c330 {
enum BSEventNotifyControl { kContinue, kStop };
namespace HourPassed { struct Event; }
template<class T> class BSTEventSource;
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame();
    virtual void Serialize(void*);
    virtual void SerializeChanges(void*, bool);
    virtual unsigned char GetType();
    virtual void ValueChanged();
    unsigned uiId;
    bool IsDirtyToGame, IsDirtyToCompanion;
    PipboyValue* pParentValue;
};
template<class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
    void Set(T newValue) {
        if (value != newValue) {
            value = newValue;
            ValueChanged();
        }
    }
};
extern const float DAT_142d2c208;
namespace BSCRC32 { void GenerateCRC(unsigned&, uint64_t, unsigned); }
struct MemberEntry {
    BSFixedString key;
    PipboyValue* value;
    MemberEntry* next;
};
struct MemberTable {
    void* tableState;
    unsigned flags, capacity, freeCount, freeIndex;
    MemberEntry* sentinel;
    void* allocator;
    MemberEntry* entries;
    MemberEntry* Find(const BSFixedString& key) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        MemberEntry* match = 0;
        if (entries) {
            MemberEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }
};
class PipboyObject : public PipboyValue {
public:
    MemberTable MemberMap;
    template<class T> T* GetMember(const BSFixedString&);
    PipboyPrimitiveValue<float>* FindHour(const BSFixedString& name) {
        PipboyValue* member = 0;
        MemberEntry* entry = MemberMap.Find(name);
        if (entry)
            member = entry->value;
        return static_cast<PipboyPrimitiveValue<float>*>(member);
    }
};
enum CALENDAR_MONTH : int;
class Calendar {
public:
    CALENDAR_MONTH GetMonth() const;
    unsigned GetYear() const;
};
extern float FUN_140d1dae0(const Calendar*);
extern char FUN_140d1dac0(const Calendar*);
extern Calendar* DAT_1458d0ac0;
extern BSFixedString DAT_145a699e8, DAT_145a699f0, DAT_145a699f8, DAT_145a69a00;
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    char groupState[0x90];
};
extern void FUN_140c05110(PipboyDataGroup*);
extern void FUN_140c05130(PipboyDataGroup*);
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
class PipboyPlayerInfoData : public PipboyDataGroup,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<ActorEquipManagerEvent::Event>,
    public BSTEventSink<LevelIncrease::Event>,
    public BSTEventSink<PerkPointIncreaseEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSink<HourPassed::Event> {
    char otherEventSinks[0x30];
    PipboyObject& rPlayerInfoObject;
protected:
    virtual BSEventNotifyControl ProcessEvent(const HourPassed::Event&, BSTEventSource<HourPassed::Event>*);
};
static inline int MinuteOfHour(float hour) {
    float minutes = (hour - floorf(hour)) * DAT_142d2c208;
    float truncated = static_cast<float>(static_cast<int>(minutes));
    return static_cast<int>(minutes - truncated >= 0.0f ? truncated : truncated - 1.0f);
}

// src: PC_PDB_2019 0x140c3c330
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const HourPassed::Event&, BSTEventSource<HourPassed::Event>*)
{
    FUN_140c05110(this);
    float hour = FUN_140d1dae0(DAT_1458d0ac0);
    float storedHour = rPlayerInfoObject.FindHour(DAT_145a69a00)->value;
    int minute = MinuteOfHour(hour);
    int previousMinute = MinuteOfHour(storedHour);
    if (minute != previousMinute) {
        unsigned month = DAT_1458d0ac0->GetMonth();
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<unsigned> >(DAT_145a699e8)->Set(month);
        char day = FUN_140d1dac0(DAT_1458d0ac0);
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<char> >(DAT_145a699f0)->Set(day);
        unsigned year = DAT_1458d0ac0->GetYear();
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<unsigned> >(DAT_145a699f8)->Set(year);
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<float> >(DAT_145a69a00)->Set(hour);
    }
    FUN_140c05130(this);
    return kContinue;
}
}   // namespace f4m_140c3c330
