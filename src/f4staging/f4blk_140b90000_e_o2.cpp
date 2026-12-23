// src/f4staging/f4blk_140b90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140b9e150
namespace f4m_140b9e150 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9e150(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9e150

// @f4 0x140b9e1d0
namespace f4m_140b9e1d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9e1d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9e1d0

// @f4 0x140b9e260
namespace f4m_140b9e260 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b9e260(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9e260

// @f4 0x140b9e280
namespace f4m_140b9e280 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b9e280(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9e280

// @f4 0x140b9e2d0
namespace f4m_140b9e2d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9e2d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9e2d0

// @f4 0x140b9e320
namespace f4m_140b9e320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9e320(ManagedObject* const& object)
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
}   // namespace f4m_140b9e320

// @f4 0x140b9e380
namespace f4m_140b9e380 {
extern "C" uint32_t FUN_140c04260(const void* obj);
extern "C" void FUN_140b9dd50(void* self, void* item);

struct ObjectWithValue28_140b99190 {
    uint64_t unk00[20];
    void* unkA0;
};

struct SubObject_140b99190 {
    uint64_t unk00[3];
    void** unk18;
};

extern "C" void FUN_140b9e380(ObjectWithValue28_140b99190* self, void* param_rdx)
{
    uint32_t count = FUN_140c04260(self->unkA0);
    uint32_t i = 0;
    if (count != 0) {
        do {
            SubObject_140b99190* obj = static_cast<SubObject_140b99190*>(self->unkA0);
            void* item = obj->unk18[i];
            FUN_140b9dd50(param_rdx, item);
            ++i;
        } while (i < FUN_140c04260(self->unkA0));
    }
}
}   // namespace f4m_140b9e380

// @f4 0x140b9e3f0
namespace f4m_140b9e3f0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b9e3f0 { uint64_t key; void* value; ScatterEntry_140b9e3f0* next; };

struct ScatterTable_140b9e3f0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b9e3f0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b9e3f0* entries;

    __forceinline ScatterEntry_140b9e3f0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b9e3f0* result = 0;
        if (entries) {
            ScatterEntry_140b9e3f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b9e3f0 {
    uint8_t pad0[0x20];
    ScatterTable_140b9e3f0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b9e3f0(Owner_140b9e3f0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b9e3f0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b9e3f0

// @f4 0x140b9e480
namespace f4m_140b9e480 {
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

// src: RTTI (.?AVPipboySpecialMenu@@)
class PipboySpecialMenu : public PipboySubMenu {
public:
    virtual ~PipboySpecialMenu() {}
};

// src: RTTI (slot 0 of PipboySpecialMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboySpecialMenu* object, unsigned int flags)
{
    object->PipboySpecialMenu::~PipboySpecialMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9e480

// @f4 0x140b9e550
namespace f4m_140b9e550 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9e550(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9e550

// @f4 0x140b9e5a0
namespace f4m_140b9e5a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b9e5a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b9e5a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b9e5a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b9e5a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b9e5a0(void* context, Entry140b9e5a0** item)
{
    EntryManager140b9e5a0* manager = DAT_1458cd0a0;
    Entry140b9e5a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b9e5a0

// @f4 0x140b9e5f0
namespace f4m_140b9e5f0 {
struct PipboyStatsMenuVTable;

// src: RTTI for the menu name. The inherited state is opaque here.
struct PipboyStatsMenu
{
    const PipboyStatsMenuVTable* vtable;
    uintptr_t submenuState;
    uintptr_t submenuContext;
    int32_t selectedEntry;  // src: reasoned name for the signed selection sentinel.
    bool selectionChanged;  // src: reasoned name for the cleared selection state.
    bool refreshPending;    // src: reasoned name for the cleared refresh state.
};

extern const PipboyStatsMenuVTable DAT_142d23b88;
void FUN_140b9ff90(PipboyStatsMenu* menu);

// src: RTTI for the menu name and the initialization of a new instance.
PipboyStatsMenu* ConstructPipboyStatsMenu(PipboyStatsMenu* menu)
{
    FUN_140b9ff90(menu);
    menu->vtable = &DAT_142d23b88;
    menu->selectedEntry = -1;
    menu->selectionChanged = false;
    menu->refreshPending = false;
    return menu;
}
}   // namespace f4m_140b9e5f0

// @f4 0x140b9e630
namespace f4m_140b9e630 {
struct FixedString { const char* text; };
struct MovieInterface;
struct MovieValue;
void FUN_1420d05e0(MovieInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; } data;
    void* movieState;
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            FUN_1420b9c80(objectInterface, this, data.object);
    }
    void Set(const char* name, MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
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
            HashEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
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

struct PipDataManager { unsigned char dataGroups[0x168]; PipObject* stats; };
extern PipDataManager* DAT_1458d0af0;
extern FixedString DAT_145a69c30;
extern FixedString DAT_145a69c38;
extern FixedString DAT_145a69bf0;
extern FixedString DAT_145a69bf8;
extern FixedString DAT_145a69c00;
extern FixedString DAT_145a69c08;
extern FixedString DAT_145a69c10;
extern FixedString DAT_145a69c18;
extern FixedString DAT_145a69c28;
extern FixedString DAT_145a69c20;
struct StatsMenu {
    void* methods;
    MovieValue* display;
    void Set(const char* name, MovieValue& value) {
        display->Set(name, value);
        value.Release();
    }
};
void FUN_140b9ee10(StatsMenu*);
void FUN_140b9e630(StatsMenu* menu) {
    PipObject* stats = DAT_1458d0af0->stats;
    {
        MovieValue value(stats->Get(DAT_145a69c30)->data.integer);
        menu->Set("StimpakCount", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69c38)->data.integer);
        menu->Set("RadawayCount", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69bf0)->data.floating);
        menu->Set("HeadCondition", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69bf8)->data.floating);
        menu->Set("TorsoCondition", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69c00)->data.floating);
        menu->Set("LArmCondition", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69c08)->data.floating);
        menu->Set("RArmCondition", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69c10)->data.floating);
        menu->Set("LLegCondition", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69c18)->data.floating);
        menu->Set("RLegCondition", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69c28)->data.integer);
        menu->Set("HeadFlags", value);
    }
    {
        MovieValue value(stats->Get(DAT_145a69c20)->data.integer);
        menu->Set("BodyFlags", value);
    }
    FUN_140b9ee10(menu);
}
}   // namespace f4m_140b9e630

// @f4 0x140b9ee10
namespace f4m_140b9ee10 {
struct FixedString { const char* text; };
struct MovieInterface {void* methods; void* movie;};
struct MovieValue;
void FUN_1420d05e0(MovieInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, String = 6, Array = 9, UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; } data;
    void* movieState;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            FUN_1420b9c80(objectInterface, this, data.object);
    }
    void Clear() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Set(const char* name, MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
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
            HashEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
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


struct PipCollection { void* methods; uint64_t id, owner; PipObject** objects; };
struct PipDataManager { unsigned char otherGroups[0x170]; PipCollection* activeEffects; };
extern PipDataManager* DAT_1458d0af0;
struct StatsMenu { void* methods; MovieValue* display; };
struct BSString {
    char* text;
    uint16_t length, capacity;
    BSString() : text(0), length(0), capacity(0) {}
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*,uint32_t*);
void FUN_141b0f2e0(MemoryManager*,void*,bool);
void FUN_140044040(BSString*,const char*,uint32_t);
bool FUN_1420a8060(MovieInterface*, void*, const char*, MovieValue*, bool);
void FUN_1420c74f0(MovieInterface*, void*, uint32_t, int32_t);
void FUN_1420ff480(void*, MovieValue*, const char*, MovieValue*, uint32_t);
void FUN_1420ff050(void*, MovieValue*);
void FUN_1420c2970(MovieInterface*, void*, MovieValue*);
uint32_t FUN_140c04260(PipCollection*);
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern FixedString DAT_145a69c50, DAT_145a69c58, DAT_145a69c60, DAT_145a69c68, DAT_145a69c70, DAT_145a69c78, DAT_145a69c80, DAT_145a69c88, DAT_145a69c90;
template<class T> inline void SetProperty(MovieValue& object, const char* name, T input) {
    MovieValue value(input);
    object.Set(name, value);
    value.Release();
}
inline char* TakeText(BSString& text) {
    char* data = text.text;
    text.text = 0;
    text.length = text.capacity = 0;
    return data;
}
inline void FreeText(char* data) {
    if (data) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, data, false);
    }
}
struct AllocationContext {
    int32_t previous;
    void Enter(int32_t context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = previous; }
};
void FUN_140b9ee10(StatsMenu* menu) {
    AllocationContext allocation;
    allocation.Enter(0x44);
    MovieValue active;
    MovieValue* display = menu->display;
    FUN_1420a8060(display->objectInterface, display->data.object, "ActiveEffects", &active, (display->type & MovieValue::Mask) == MovieValue::Display);
    if ((active.type & MovieValue::Mask) == MovieValue::Array) {
        FUN_1420c74f0(active.objectInterface, active.data.object, 0, -1);
        void* movie = active.objectInterface->movie;
        PipCollection* groups = DAT_1458d0af0->activeEffects;
        MovieValue group;
        for (uint32_t i=0; i<FUN_140c04260(groups); ++i) {
            PipObject* record = groups->objects[i];
            uint32_t type = record->Get(DAT_145a69c58)->data.integer;
            if (type == 59) continue;
            PipCollection* children = reinterpret_cast<PipCollection*>(record->Get(DAT_145a69c60));
            MovieValue effects, effect;
            for (uint32_t j=0; j<FUN_140c04260(children); ++j) {
                PipObject* child = children->objects[j];
                if (!child->Get(DAT_145a69c80)->data.boolean) continue;
                FUN_1420ff480(movie,&effect,0,0,0);
                {
                    const char* label = child->Get(DAT_145a69c68)->data.string.text;
                    BSString text;
                    FUN_140044040(&text, label ? label : "", 0);
                    char* data = TakeText(text);
                    MovieValue name(data ? data : "");
                    effect.Set("text", name);
                    name.Clear();
                    FreeText(data);
                }
                {
                    MovieValue value(child->Get(DAT_145a69c70)->data.floating);
                    effect.Set("value", value);
                    value.Release();
                }
                if (child->Get(DAT_145a69c78)) {
                    MovieValue duration(child->Get(DAT_145a69c78)->data.floating);
                    effect.Set("duration", duration);
                    duration.Release();
                }
                SetProperty(effect,"showAsPercent",child->Get(DAT_145a69c90)->data.boolean);
                if (PipValue* custom = child->Get(DAT_145a69c88))
                    SetProperty(effect,"usesCustomDesc",custom->data.boolean);
                if (!(effects.type & MovieValue::Mask)) FUN_1420ff050(movie,&effects);
                FUN_1420c2970(effects.objectInterface,effects.data.object,&effect);
            }
            if (effects.type & MovieValue::Mask) {
                FUN_1420ff480(movie,&group,0,0,0);
                {
                    const char* label = record->Get(DAT_145a69c50)->data.string.text;
                    BSString text;
                    FUN_140044040(&text, label ? label : "", 0);
                    char* data = TakeText(text);
                    MovieValue name(data ? data : "");
                    group.Set("text", name);
                    name.Clear();
                    FreeText(data);
                }
                SetProperty(group,"type",type);
                group.Set("effects",effects);
                FUN_1420c2970(active.objectInterface,active.data.object,&group);
            }
            effect.Clear();
            effects.Clear();
        }
        group.Clear();
    }
    active.Clear();
    allocation.Leave();
}
}   // namespace f4m_140b9ee10
