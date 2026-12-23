// src/f4staging/f4blk_140480000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140484360
namespace f4m_140484360 {
uint64_t FUN_141d80cd0(uint64_t);

uint32_t FUN_140484360(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141d80cd0(arg2);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 0;
    }
    *reinterpret_cast<uint16_t*>(arg2 + 0x18) = (*reinterpret_cast<const uint16_t*>(arg2 + 0x18) | 8);
    return 0;
}
}   // namespace f4m_140484360

// @f4 0x140484390
namespace f4m_140484390 {
uint64_t FUN_141d80cd0();

uint32_t FUN_140484390(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_141d80cd0();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 0;
    }
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x18) | 8);
    return 0;
}
}   // namespace f4m_140484390

// @f4 0x1404843d0
namespace f4m_1404843d0 {
class NiRTTI;
class NiTimeController;
class NiExtraData;
class BSFadeNode;

class NiObject {
public:
    virtual ~NiObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual BSFadeNode* IsFadeNode() throw();

    char pad08[0x08];
};

class NiObjectNET : public NiObject {
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const throw();
    void RemoveController(NiTimeController* apController) throw();
    NiExtraData* GetExtraData(const BSFixedString& arName) const throw();

    char pad10[0x20];
};

class __declspec(align(16)) NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& src) { Set(src.x, src.y, src.z, src.w); return *this; }
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    float x, y, z, w;
};

class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

class NiAVObject : public NiObjectNET {
public:
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    char padB0[0x108 - 0xb0];
    uint64_t flags : 32;
};

struct LOADED_REF_DATA {
    char pad[0x20];
    uint16_t flags;
};

class NiExtraData {
public:
    char pad[0x18];
    uint32_t flags;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() throw();

    void CheckAnimsNeedTransformUpdates(BSFadeNode& arNode) const throw();

    char pad08[0xf0 - 8];
    LOADED_REF_DATA* pLoadedData;
};

extern NiRTTI DAT_1458d4be0;
extern BSFixedString DAT_145fff0f8;

namespace {

// src: PC_PDB_2019 0x1404843d0
void RemoveAttachedRefController(TESObjectREFR& arRef) throw()
{
    NiAVObject* node = arRef.Get3D();
    if (!node)
        return;
    NiTimeController* controller = node->GetController(&DAT_1458d4be0);
    if (!controller)
        return;
    node->RemoveController(controller);
    node->m_kLocal = node->m_kWorld;
    if (arRef.pLoadedData)
        arRef.pLoadedData->flags &= 0xdfff;
    NiExtraData* extra = node->GetExtraData(DAT_145fff0f8);
    if (extra)
        extra->flags &= 0xfffffeff;
    if ((uint8_t)(node->flags >> 14) & 1) {
        BSFadeNode* fade = node->IsFadeNode();
        if (fade)
            arRef.CheckAnimsNeedTransformUpdates(*fade);
    }
}

}
}   // namespace f4m_1404843d0

// @f4 0x140484550
namespace f4m_140484550 {
typedef uint64_t (*MemberCallback140484550_16)(uint64_t);
uint64_t FUN_1403f3790(uint64_t);

uint64_t FUN_140484550(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback140484550_16*>(value101 + 0x170))(arg2);
    if (!(static_cast<uint8_t>(callResult221) == 0)) {
        const uint64_t callResult351 = FUN_1403f3790(arg2);
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint32_t value441 = *reinterpret_cast<const uint32_t*>(value401);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(value461) = static_cast<uint8_t>(((value401 & 0xffffffffffffff00ULL) | static_cast<uint8_t>(static_cast<uint32_t>(callResult351) == value441)));
    } else {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(value561) = 0;
    }
    const uint64_t value621 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(value621);
    return static_cast<uint8_t>(value721 != static_cast<uint8_t>(0));
}
}   // namespace f4m_140484550

// @f4 0x1404845c0
namespace f4m_1404845c0 {
struct EventTarget;

// Global manager; its event queue sits at 0x200.
struct EventManager
{
    uint8_t headerData[0x200];
    uint8_t queue[0x40];  // 0x200
};

extern EventManager* DAT_1438ccfd0;

void FUN_140006a20(void* queue, EventTarget* target, uint32_t event);

// Queues the event for the target when there is one; never stops the enumeration.
bool FUN_1404845c0(const uint32_t* event, EventTarget* const* target)
{
    if (*target)
        FUN_140006a20(DAT_1438ccfd0->queue, *target, *event);
    return false;
}
}   // namespace f4m_1404845c0

// @f4 0x140484640
namespace f4m_140484640 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140484640(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140484640

// @f4 0x140484710
namespace f4m_140484710 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140484710(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140484710

// @f4 0x140484760
namespace f4m_140484760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140484760(ManagedObject* const& object)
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
}   // namespace f4m_140484760

// @f4 0x1404847e0
namespace f4m_1404847e0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404847e0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404847e0

// @f4 0x140484800
namespace f4m_140484800 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140484800(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140484800

// @f4 0x140484870
namespace f4m_140484870 {
class TESForm;
class FormEntryArray;

struct FormEntry140484870 {
    TESForm* form;
};

struct FormTypeCollector140484870 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140484870* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140484870(FormTypeCollector140484870* collector, const FormEntry140484870& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140484870

// @f4 0x1404848b0
namespace f4m_1404848b0 {
void FUN_1400115b0(void* apArg1);

int FUN_1404848b0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1404848b0

// @f4 0x1404848d0
namespace f4m_1404848d0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_1404848d0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404848d0

// @f4 0x140484930
namespace f4m_140484930 {
struct MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSXFlags* FUN_141cade40(void* storage);

BSXFlags* FUN_140484930()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t flagsSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, flagsSize, 0, false);
    return storage ? FUN_141cade40(storage) : 0;
}
}   // namespace f4m_140484930

// @f4 0x1404849c0
namespace f4m_1404849c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1404849c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1404849c0

// @f4 0x1404849f0
namespace f4m_1404849f0 {
struct ScatterTableEntry1404849f0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1404849f0* next;
};

extern void FUN_1400ab6e0(ScatterTableEntry1404849f0* entry);   // entry destructor

struct ScatterTable1404849f0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1404849f0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1404849f0(ScatterTable1404849f0* table, ScatterTableEntry1404849f0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1404849f0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1404849f0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1404849f0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        FUN_1400ab6e0(entry);
                    } else {
                        FUN_1400ab6e0(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1404849f0

// @f4 0x140484f50
namespace f4m_140484f50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

// A reference in the world.  src: RTTI
class TESObjectREFR;

// The extra data of a reference's animation sounds.  src: modding community (Buffout 4 PDB, name)
class ExtraAnimSounds {
public:
    // One saved sound.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its count, then the sound
    // name at +8 and a value at +0x10)
    struct SoundData {
        uint32_t refCount;
        BSFixedString sound;
        uint32_t value;
    };
};

// Plays the sounds of animation states.  src: modding community (Buffout 4 PDB, name)
class BGSAnimSoundStateManager {
public:
    // BGSAnimSoundStateManager::StartSavedSound  // src: modding community (Buffout 4 PDB)
    static void FUN_14016ca60(TESObjectREFR& ref, BSFixedString& name, BSFixedString& sound, uint32_t value);
};

// A hash table: names to saved animation sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<ExtraAnimSounds::SoundData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_22e5717ae323e4562b8d33e92ee5c8ae_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140484f50(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_22e5717ae323e4562b8d33e92ee5c8ae_: starts each saved sound on the reference (its type has no name in C++).
struct StartSounds {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSTSmartPointer<ExtraAnimSounds::SoundData>& data)
    {
        BGSAnimSoundStateManager::FUN_14016ca60(ref, name, data->sound, data->value);
        return BSContainer::kContinue;
    }

    TESObjectREFR& ref;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundTable::FUN_140484f50<StartSounds>(StartSounds& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140484f50
