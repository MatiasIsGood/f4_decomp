// src/f4staging/f4blk_140a00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140a0a140
namespace f4m_140a0a140 {
// src: reasoned name. The fields this function touches.
struct Record_140a0a140 {
    uint64_t word0;  // 0
    uint64_t word1;  // 8
    uint64_t word2;  // 10
    uint64_t word3;  // 18
};

// src: reasoned name. Whether any of the four words has a bit set.
bool FUN_140a0a140(const Record_140a0a140* record)
{
    return (record->word3 | record->word2 | record->word1 | record->word0) != 0;
}
}   // namespace f4m_140a0a140

// @f4 0x140a0a160
namespace f4m_140a0a160 {
// src: reasoned name. The fields this function touches.
struct Record_140a0a160 {
    uint64_t word0;  // 0
    uint64_t word1;  // 8
    uint64_t word2;  // 10
    uint64_t word3;  // 18
};

// src: reasoned name. Returns the four words or-ed together.
uint64_t FUN_140a0a160(const Record_140a0a160* record)
{
    return record->word3 | record->word2 | record->word1 | record->word0;
}
}   // namespace f4m_140a0a160

// @f4 0x140a0a180
namespace f4m_140a0a180 {
struct EndLoadGameEvent;
namespace PlayerActiveEffectChanged { struct Event; }

template <class Event>
class BSTEventSink {
public:
    virtual void ProcessEvent();
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

struct BSTGlobalEvent {
    template <class Event>
    struct EventSource {
        EventSource(void* owner) throw();
        char pad[0x10];
        BSTEventSource<Event> source;
    };
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct LockZero : BSSpinLock { LockZero() throw() { owningThread = 0; lockCount = 0; } };
struct SmallHead { uint32_t capacity; uint32_t pad; SmallHead() throw() : capacity(0x80000000) {} };
struct EventSource_140a0b9e0 { char pad[0x400]; };
void FUN_140a0b9e0(void*) throw();

namespace nsUIDebug { struct UIDebugLogger_NoOp {}; }

struct PlayerActiveEffectChangedUnreg;

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* DAT_145a60490;
extern char DAT_145a604a0[];

void FUN_141b10d00(void*) throw();
void FUN_140e96ec0(void*) throw();

class HUDActiveEffectsModel
    : public BSTEventSink<PlayerActiveEffectChanged::Event>,
      public BSTEventSink<EndLoadGameEvent>,
      public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDActiveEffectsModel() throw();
private:
    void PopulateActiveEffects() throw();
public:

    SmallHead head;
    void* effectsData;
    char effectsBuffer[0x3f8];
    BSTArrayBase_FUN_141b10d00 effectsSize;
    uint32_t sizePad;
    LockZero lock;
    EventSource_140a0b9e0 icons;
};

// src: PC_PDB_2019 0x140a0a180
HUDActiveEffectsModel::HUDActiveEffectsModel() throw()
{
    FUN_140a0b9e0(&icons);
    FUN_140e96ec0(this);
    if (!DAT_145a60490)
        DAT_145a60490 = new (DAT_145a604a0) BSTGlobalEvent::EventSource<EndLoadGameEvent>(DAT_1458cec18 + 0x10);
    DAT_145a60490->source.RegisterSink(this);
    PopulateActiveEffects();
}
}   // namespace f4m_140a0a180

// @f4 0x140a0a240
namespace f4m_140a0a240 {
uint64_t FUN_140e96ef0(uint64_t);
uint64_t FUN_140a0bdc0(uint64_t);
uint64_t FUN_140a0bbb0(uint64_t);
uint64_t FUN_140a0d510(uint64_t, uint64_t);

extern unsigned char DAT_142d13c28[];
extern unsigned char DAT_142d13c40[];
extern uint64_t DAT_145a60490;
extern unsigned char DAT_142d13be0[];
extern unsigned char DAT_142d13bc8[];

uint64_t FUN_140a0a240(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d13c28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d13c40);
    const uint64_t value3 = DAT_145a60490;
    if (value3 == 0) {
        const uint64_t callResult1 = FUN_140e96ef0(arg1);
        const uint64_t callResult2 = FUN_140a0bdc0(arg1 + 0x428);
        const uint64_t callResult3 = FUN_140a0bbb0(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d13be0);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d13bc8);
        return reinterpret_cast<uintptr_t>(DAT_142d13bc8);
    }
    const uint64_t callResult1 = FUN_140a0d510((value3 + 16), arg1 + 0x8);
    const uint64_t callResult2 = FUN_140e96ef0(arg1);
    const uint64_t callResult3 = FUN_140a0bdc0(arg1 + 0x428);
    FUN_140a0bbb0(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d13be0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d13bc8);
    return reinterpret_cast<uintptr_t>(DAT_142d13bc8);
}
}   // namespace f4m_140a0a240

// @f4 0x140a0a550
namespace f4m_140a0a550 {
class EffectSetting {
public:
    char formData[0x70];
    unsigned flags;
    char effectData[0x54];
    float taperDuration;
    float GetTaperDuration() const { return !(flags & 0x600) ? taperDuration : 0.0f; }
};
class EffectItem {
public:
    char data[16];
    EffectSetting* pEffectSetting;
    int GetDuration() const throw();
};
class ActiveEffect {
public:
    virtual ~ActiveEffect() throw();
    void DeleteThis() throw() { delete this; }
    long refCount;
    char activeEffectData[0x40];
    EffectItem* pEffect;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(const BSTSmartPointer& rhs) throw() : ptr(rhs.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    T* get() const { return ptr; }
};

class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
namespace nsPipboyStatsData {
    PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect>& arspEffect) throw();
    bool ShouldStoreEffectData(const BSTSmartPointer<ActiveEffect>& arspEffect, PipboyInventoryData::ITEM_ICON_ID aeEffectID) throw();
    bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect>& arspEffect, float aDuration) throw();
}
namespace nsHUDActiveEffects {
    EffectIconColor CalculateIconColor(const BSTSmartPointer<ActiveEffect>& arspEffect) throw();
}

struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

struct PlayerActiveEffectChanged {
    struct Event {
        BSTSmartPointer<ActiveEffect> spEffect;
        int eChangeType;
    };
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
template<class T> class BSTEventSource;
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};
struct EndLoadGameEvent;

static inline float GetTotalDuration(const BSTSmartPointer<ActiveEffect>& arspEffect) {
    float fDuration = 0.0f;
    if (arspEffect.get() && arspEffect.get()->pEffect) {
        EffectItem* item = arspEffect.get()->pEffect;
        float taper = item->pEffectSetting->GetTaperDuration();
        fDuration = item->GetDuration() + taper;
    }
    return fDuration;
}

class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>* __formal);
private:
    void RemoveActiveEffect(const PlayerActiveEffectData& arEffectData) throw();
    void AddActiveEffect(const PlayerActiveEffectData& arEffectData) throw();
};

// src: PC_PDB_2019 0x140a0a550
BSEventNotifyControl HUDActiveEffectsModel::ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    PlayerActiveEffectData effectData = { arEvent.spEffect, nsPipboyStatsData::GetEffectIconID(effectData.spEffect), nsHUDActiveEffects::CalculateIconColor(arEvent.spEffect) };
    if (nsPipboyStatsData::ShouldStoreEffectData(effectData.spEffect, effectData.eEffectID)) {
        switch (arEvent.eChangeType) {
        case 0:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                AddActiveEffect(effectData);
            break;
        case 1:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                RemoveActiveEffect(effectData);
            break;
        case 2:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                AddActiveEffect(effectData);
            else
                RemoveActiveEffect(effectData);
            break;
        }
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a0a550

// @f4 0x140a0a720
namespace f4m_140a0a720 {
// FUN_140a0a720: 20 bytes.
// Adjustor forwarder on HUDActiveEffectsModel (src: RTTI): the incoming
// pointer addresses a subobject 8 bytes into the object, so it is stepped
// back to the object start before the call. Always returns 0.

struct HUDActiveEffectsModel;

void FUN_140a0a740(HUDActiveEffectsModel* object);

int FUN_140a0a720(HUDActiveEffectsModel* object)
{
    FUN_140a0a740(reinterpret_cast<HUDActiveEffectsModel*>(reinterpret_cast<char*>(object) - 8));
    return 0;
}
}   // namespace f4m_140a0a720

// @f4 0x140a0a7e0
namespace f4m_140a0a7e0 {
struct EntryKey;

struct KeyedEntry
{
    EntryKey* key;
    void* value;
};

struct EntryList
{
    uint32_t capacityAndStorage;
    union
    {
        KeyedEntry inlineEntries[64];
        KeyedEntry* heapEntries;
    };
    uint32_t count;

    __forceinline const KeyedEntry* Entries() const
    {
        return (capacityAndStorage & 0x80000000u) ? inlineEntries : heapEntries;
    }

    __forceinline int32_t Find(EntryKey* const& key) const
    {
        const uint32_t size = count;
        int32_t found = -1;
        uint32_t index = 0;
        if (size)
        {
            do
            {
                if (found != -1)
                {
                    break;
                }
                const KeyedEntry* entry = &Entries()[index];
                if (entry->key == key)
                {
                    found = index;
                }
                ++index;
            }
            while (index < size);
        }
        return found;
    }
};

struct EntryLock
{
    uint32_t ownerThread;
    long depth;
};

void FUN_1400244d0(EntryLock* lock, uint32_t spinCount);
void FUN_140a0c2f0(EntryList* entries, EntryKey* const& key);

struct EntryLockScope
{
    EntryLock* lock;

    void Enter(EntryLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->ownerThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct EntryRegistry
{
    void* dispatch;
    void* allocator;
    EntryList entries;
    EntryLock lock;
};

void FUN_140a0a7e0(EntryRegistry* registry, EntryKey* const& key)
{
    EntryLockScope scope;
    scope.Enter(&registry->lock);
    if (registry->entries.Find(key) == -1)
    {
        FUN_140a0c2f0(&registry->entries, key);
    }
    scope.Leave();
}
}   // namespace f4m_140a0a7e0

// @f4 0x140a0a980
namespace f4m_140a0a980 {
class BGSKeyword;
extern BGSKeyword* DAT_1459dca60;
extern BGSKeyword* DAT_1459dca98;
extern BGSKeyword* DAT_1459dcad0;

class BGSKeywordForm
{
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* a_keyword, const void* a_data) const;
};

class TESForm
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual int32_t GetMagicType() const;
    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;
};

class MagicItemForm : public TESForm
{
public:
    uint8_t unk20[0x80 - 0x20];
    BGSKeywordForm keywords;
};

class ActiveEffect
{
public:
    uint8_t unk00[0x48];
    TESForm* source;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
};

enum EffectIconColor
{
    kNone = 0,
    kColor1 = 1,
    kColor2 = 2,
    kColor3 = 3
};

namespace nsHUDActiveEffects
{
EffectIconColor CalculateIconColor(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> const& arspEffect)
{
    EffectIconColor color = kNone;
    TESForm* source = arspEffect.pPtr->source;
    if (source && source->formType == 0x30)
    {
        BGSKeywordForm& keywords = static_cast<MagicItemForm*>(source)->keywords;
        if (keywords.HasKeyword(DAT_1459dca60, 0))
            color = kColor3;
        else if (keywords.HasKeyword(DAT_1459dca98, 0))
            color = kColor2;
        else if (keywords.HasKeyword(DAT_1459dcad0, 0))
            color = kColor1;
    }
    else if (arspEffect->source && arspEffect->source->GetMagicType() == 10)
    {
        color = kColor3;
    }
    return color;
}
}
}   // namespace f4m_140a0a980

// @f4 0x140a0ad00
namespace f4m_140a0ad00 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0ad00(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0ad00

// @f4 0x140a0ad80
namespace f4m_140a0ad80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0ad80(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0ad80

// @f4 0x140a0ae00
namespace f4m_140a0ae00 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a0ae00(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0ae00

// @f4 0x140a0ae90
namespace f4m_140a0ae90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a0ae90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a0ae90

// @f4 0x140a0aee0
namespace f4m_140a0aee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a0aee0(ManagedObject* const& object)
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
}   // namespace f4m_140a0aee0

// @f4 0x140a0af60
namespace f4m_140a0af60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a0af60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a0af60

// @f4 0x140a0af80
namespace f4m_140a0af80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a0af80(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a0af80

// @f4 0x140a0afb0
namespace f4m_140a0afb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a0afb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a0afb0
