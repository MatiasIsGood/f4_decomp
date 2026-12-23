// src/f4staging/f4blk_140b90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140b9c020
namespace f4m_140b9c020 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyRadioMenu@@)
class PipboyRadioMenu : public PipboySubMenu {
public:
    virtual ~PipboyRadioMenu() {}
};

// src: RTTI (slot 0 of PipboyRadioMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyRadioMenu* object, unsigned int flags)
{
    object->PipboyRadioMenu::~PipboyRadioMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9c020

// @f4 0x140b9c0e0
namespace f4m_140b9c0e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9c0e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9c0e0

// @f4 0x140b9c130
namespace f4m_140b9c130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b9c130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b9c130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b9c130* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b9c130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b9c130(void* context, Entry140b9c130** item)
{
    EntryManager140b9c130* manager = DAT_1458cd0a0;
    Entry140b9c130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b9c130

// @f4 0x140b9c180
namespace f4m_140b9c180 {
// The base sub-menu constructor (PipboySubMenu).  src: vtable/RTTI in the executable
extern "C" void FUN_140b9ff90(void* self, void* arg1, void* arg2);

// PipboyPlayerInfoMenu's vftable.  src: RTTI vtable ??_7PipboyPlayerInfoMenu@@6B@
extern "C" unsigned char DAT_142d237c8;

// Constructs a PipboyPlayerInfoMenu over its PipboySubMenu base and installs the
// derived vftable, returning the object.  src: RTTI (class key), reasoned name
void* ConstructPipboyPlayerInfoMenu(void* self, void* arg1, void* arg2) {
    FUN_140b9ff90(self, arg1, arg2);
    *(void**)self = &DAT_142d237c8;
    return self;
}
}   // namespace f4m_140b9c180

// @f4 0x140b9c1b0
namespace f4m_140b9c1b0 {
struct FixedString { const char* text; };
struct MovieValue;
struct MovieInterface { void* dispatch; void* movie; };
struct MovieValue {
    MovieInterface* objectInterface;
    enum Kind { Undefined, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; double number; uint32_t integer; } data;
    void* auxiliary;
    MovieValue() : objectInterface(0), type(Undefined) {}
    MovieValue(double number) : objectInterface(0), type(Number) { data.number = number; }
    MovieValue(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(FixedString& name, MovieValue& input);
    void Read(const char* name, MovieValue& output);
    void ClearElements();
    void Append(MovieValue& item);
    void CreateObject(MovieValue& item);
};
const char* FUN_141b42900(FixedString*);
const char* FUN_141b41fe0(FixedString*);
void FUN_1420d05e0(MovieInterface*, void*, const char*, MovieValue*, bool);
void FUN_1420a8060(MovieInterface*, void*, const char*, MovieValue*, bool);
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*);
void FUN_1420c74f0(MovieInterface*, void*, unsigned, int);
void FUN_1420c2970(MovieInterface*, void*, MovieValue*);
void FUN_1420ff480(void*, MovieValue*, const char*, MovieValue*, unsigned);
void FUN_1420ff050(void*, MovieValue*);

inline void MovieValue::Release() {
    if (IsManaged()) {
        FUN_1420b9c80(objectInterface, this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void MovieValue::Set(FixedString& name, MovieValue& input) {
    const char* text = FUN_141b42900(&name);
    FUN_1420d05e0(objectInterface, data.object, text, &input, IsDisplay());
}
inline void MovieValue::Read(const char* name, MovieValue& output) {
    FUN_1420a8060(objectInterface, data.object, name, &output, IsDisplay());
}
inline void MovieValue::ClearElements() { FUN_1420c74f0(objectInterface, data.object, 0, -1); }
inline void MovieValue::Append(MovieValue& item) { FUN_1420c2970(objectInterface, data.object, &item); }
inline void MovieValue::CreateObject(MovieValue& item) { FUN_1420ff480(objectInterface->movie, &item, 0, 0, 0); }

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; int8_t day; } data;
};
struct PipCollection;
struct PipObject;
struct HashEntry { FixedString key; PipValue* value; HashEntry* next; };
void FUN_141b10830(uint32_t*, const char*, unsigned);
struct PipObject {
    PipValue base;
    uint32_t freeCount, capacity;
    uint32_t count, freeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    HashEntry* Find(const FixedString& key) const {
        uint32_t hash;
        FUN_141b10830(&hash, key.text, 0);
        HashEntry* found = 0;
        if (entries) {
            HashEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry) break;
                } while (entry != sentinel);
            }
        }
        return found;
    }
    PipValue* Get(const FixedString& key) const {
        PipValue* value = 0;
        HashEntry* entry = Find(key);
        if (entry) value = entry->value;
        return value;
    }
};
struct PipCollection {
    void* dispatch;
    uint64_t id, owner;
    union { PipObject** objects; PipCollection** groups; } children;
};
struct PlayerInfoGroup;
struct PipboyManager {
    PlayerInfoGroup* PlayerInfo() { return reinterpret_cast<PlayerInfoGroup*>(reinterpret_cast<char*>(this) + 0xad8); }
};
extern PipboyManager* DAT_1458d0af0;
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct AllocationContext {
    int32_t previous;
    void Enter(int32_t id) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = id; }
    void Leave() { DAT_146a8c9c0 = previous; }
};
PipObject* FUN_140c3bd00(PlayerInfoGroup*);
void FUN_140b92cf0(PipObject*, FixedString*, FixedString*, MovieValue*);
PipCollection* FUN_140b85640(PipObject*, FixedString*);
PipValue* FUN_140b8ad80(PipObject*, FixedString*);
PipValue* FUN_1409fc280(PipObject*, FixedString*);
uint32_t FUN_140c04260(PipCollection*);

extern FixedString DAT_145a69990, DAT_145a68420; // CurrHP
extern FixedString DAT_145a69998, DAT_145a68428; // MaxHP
extern FixedString DAT_145a699c0, DAT_145a68460; // CurrAP
extern FixedString DAT_145a699c8, DAT_145a68468; // MaxAP
extern FixedString DAT_145a699a0, DAT_145a68430; // CurrWeight
extern FixedString DAT_145a699a8, DAT_145a68438; // MaxWeight
extern FixedString DAT_145a699b0, DAT_145a68440; // Caps
extern FixedString DAT_145a699b8, DAT_145a68448; // PerkPoints
extern FixedString DAT_145a699d0, DAT_145a68470; // XPLevel
extern FixedString DAT_145a699d8, DAT_145a68480; // XPProgressPct
extern FixedString DAT_145a699e8, DAT_145a68490; // DateMonth
extern FixedString DAT_145a699f0, DAT_145a68498; // DateDay
extern FixedString DAT_145a699f8, DAT_145a684a0; // DateYear
extern FixedString DAT_145a69a00, DAT_145a684a8; // TimeHour
extern FixedString DAT_145a69a30, DAT_145a684d8; // CurrentHPGain
extern FixedString DAT_145a699e0, DAT_145a68488; // PlayerName
extern FixedString DAT_145a69a08; // TotalDamages
extern FixedString DAT_145a69a10; // TotalResists
extern FixedString DAT_145a69a18; // SlotResists
extern FixedString DAT_145a69a20, DAT_145a684c8; // type
extern FixedString DAT_145a69a28, DAT_145a684d0; // value

inline void SetUInt(MovieValue& item, FixedString& name, const PipValue* source) {
    MovieValue value(source->data.integer);
    item.Set(name, value);
    value.Release();
}
inline void SetFloat(MovieValue& item, FixedString& name, const PipValue* source) {
    MovieValue value(static_cast<double>(source->data.floating));
    item.Set(name, value);
    value.Release();
}

struct PlayerInfoView { void* dispatch; MovieValue* root; };

// Copies player statistics, damage totals and per-slot resistances into the Pip-Boy movie.
void FUN_140b9c1b0(PlayerInfoView* view)
{
    AllocationContext context;
    context.Enter(0x44);
    PipObject* player = FUN_140c3bd00(DAT_1458d0af0->PlayerInfo());
    FUN_140b92cf0(player, &DAT_145a699e0, &DAT_145a68488, view->root);
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a69990)->data.floating));
        root->Set(DAT_145a68420, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a69998)->data.floating));
        root->Set(DAT_145a68428, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a699c0)->data.floating));
        root->Set(DAT_145a68460, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a699c8)->data.floating));
        root->Set(DAT_145a68468, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a699a0)->data.floating));
        root->Set(DAT_145a68430, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a699a8)->data.floating));
        root->Set(DAT_145a68438, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(DAT_145a699b0)->data.integer));
        root->Set(DAT_145a68440, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(DAT_145a699b8)->data.integer));
        root->Set(DAT_145a68448, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(DAT_145a699d0)->data.integer));
        root->Set(DAT_145a68470, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a699d8)->data.floating));
        root->Set(DAT_145a68480, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(DAT_145a699e8)->data.integer));
        root->Set(DAT_145a68490, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(DAT_145a699f0)->data.day));
        root->Set(DAT_145a68498, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(DAT_145a699f8)->data.integer));
        root->Set(DAT_145a684a0, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a69a00)->data.floating));
        root->Set(DAT_145a684a8, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(DAT_145a69a30)->data.floating));
        root->Set(DAT_145a684d8, value);
        value.Release();
    }
    MovieValue damages;
    view->root->Read(FUN_141b41fe0(&DAT_145a69a08), damages);
    damages.ClearElements();
    PipCollection* damageData = FUN_140b85640(player, &DAT_145a69a08);
    for (uint32_t i = 0; i < FUN_140c04260(damageData); ++i) {
        MovieValue item;
        PipObject* record = damageData->children.objects[i];
        damages.CreateObject(item);
        SetUInt(item, DAT_145a684c8, FUN_140b8ad80(record, &DAT_145a69a20));
        SetFloat(item, DAT_145a684d0, FUN_1409fc280(record, &DAT_145a69a28));
        damages.Append(item);
        item.Release();
    }
    MovieValue resistances;
    MovieValue slots;
    view->root->Read(FUN_141b41fe0(&DAT_145a69a10), resistances);
    view->root->Read(FUN_141b41fe0(&DAT_145a69a18), slots);
    resistances.ClearElements();
    slots.ClearElements();
    PipCollection* resistanceData = FUN_140b85640(player, &DAT_145a69a10);
    PipCollection* slotData = FUN_140b85640(player, &DAT_145a69a18);
    for (uint32_t i = 0; i < FUN_140c04260(resistanceData); ++i) {
        PipObject* record = resistanceData->children.objects[i];
        MovieValue item;
        resistances.CreateObject(item);
        SetUInt(item, DAT_145a684c8, FUN_140b8ad80(record, &DAT_145a69a20));
        SetFloat(item, DAT_145a684d0, FUN_1409fc280(record, &DAT_145a69a28));
        resistances.Append(item);
        item.Release();
    }
    MovieValue group, item;
    for (uint32_t i = 0; i < FUN_140c04260(slotData); ++i) {
        PipCollection* members = slotData->children.groups[i];
        FUN_1420ff050(slots.objectInterface->movie, &group);
        for (uint32_t j = 0; j < FUN_140c04260(members); ++j) {
            PipObject* record = members->children.objects[j];
            slots.CreateObject(item);
            SetUInt(item, DAT_145a684c8, FUN_140b8ad80(record, &DAT_145a69a20));
            SetFloat(item, DAT_145a684d0, FUN_1409fc280(record, &DAT_145a69a28));
            group.Append(item);
        }
        slots.Append(group);
    }
    item.Release();
    group.Release();
    slots.Release();
    resistances.Release();
    damages.Release();
    context.Leave();
}
}   // namespace f4m_140b9c1b0
