// src/f4staging/f4blk_140690000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x14069b000
namespace f4m_14069b000 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14069b000(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14069b000

// @f4 0x14069b050
namespace f4m_14069b050 {
// The constructed object: two engine arrays, five pointers, then the arrays'
// helpers are initialised.  src: reasoned name
struct Constructed {
    char pad00[0x420];
    BSTArrayHeapAllocator firstAllocator;   // +0x420
    BSTArrayBase firstBase;                 // +0x430
    BSTArrayHeapAllocator secondAllocator;  // +0x438
    BSTArrayBase secondBase;                // +0x448
    void* field450;                         // +0x450
    void* field458;                         // +0x458
    void* field460;                         // +0x460
    void* field468;                         // +0x468
    void* field470;                         // +0x470
};

// The per-thread flag at TLS offset 0x9C0.  src: reasoned name
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// Initialises one allocator.  src: BSTArray
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

// Initialises one element count.  src: BSTArray
extern "C" void FUN_141b10d00(BSTArrayBase* base);

// Finishes the construction.  src: reasoned name
extern "C" void FUN_14069b460(Constructed* self);

// Builds the object with two empty arrays and five null pointers.
// src: reasoned name
Constructed* FUN_14069b050(Constructed* self)
{
    FUN_141b10fd0(&self->firstAllocator);
    FUN_141b10d00(&self->firstBase);
    FUN_141b10fd0(&self->secondAllocator);
    FUN_141b10d00(&self->secondBase);

    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x65;

    self->field450 = NULL;
    self->field458 = NULL;
    self->field460 = NULL;
    self->field468 = NULL;
    self->field470 = NULL;

    FUN_14069b460(self);

    DAT_146a8c9c0 = saved;
    return self;
}
}   // namespace f4m_14069b050

// @f4 0x14069b1b0
namespace f4m_14069b1b0 {
struct Form_14069b1b0 {
    uint8_t pad[0x16c];
    uint32_t flags;

    bool IsDisabled() const { return (flags >> 1) & 1; }
};

struct Manager_14069b1b0;

extern Manager_14069b1b0* DAT_1458cf080;
uint32_t FUN_140112890(Manager_14069b1b0* mgr, uint8_t type);
Form_14069b1b0* FUN_140112760(Manager_14069b1b0* mgr, uint8_t type, uint32_t index);
void FUN_140152bc0(Form_14069b1b0* form);

void FUN_14069b1b0()
{
    uint32_t count = FUN_140112890(DAT_1458cf080, 0x62);
    for (uint32_t i = 0; i < count; ++i) {
        Form_14069b1b0* form = FUN_140112760(DAT_1458cf080, 0x62, i);
        if (form && !form->IsDisabled())
            FUN_140152bc0(form);
    }
}
}   // namespace f4m_14069b1b0

// @f4 0x14069b220
namespace f4m_14069b220 {
// FUN_14069b220
struct Manager_14069b220;
extern Manager_14069b220* DAT_1458cf080;

struct Item_14069b220;

struct ItemArray_14069b220 {
    Item_14069b220** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Item_14069b220** begin() { return size == 0 ? 0 : data; }
    Item_14069b220** end() { return size == 0 ? 0 : data + size; }
};

struct Registry_14069b220 {
    char pad[0x420];
    ItemArray_14069b220 items;      // 0x420
};

Registry_14069b220* FUN_14006b1f0();
void FUN_14010e850(Manager_14069b220* manager, Item_14069b220* item);

void FUN_14069b220()
{
    ItemArray_14069b220& items = FUN_14006b1f0()->items;
    Item_14069b220** it = items.begin();
    Item_14069b220** last = items.end();
    for (; it != last; ++it)
        FUN_14010e850(DAT_1458cf080, *it);
}
}   // namespace f4m_14069b220

// @f4 0x14069b280
namespace f4m_14069b280 {
namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};
}

template <class T>
class InfoArray
{
public:
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (T* item = begin(), * const last = end(); item != last; ++item) {
            if (functor(*item) == BSContainer::kForEachStop)
                return BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    }

    T* data;
    uint64_t capacity;
    unsigned int size;   // 0x10
};

enum CACHED_VALUE_KIND
{
    CACHED_VALUE = 0x10,
    CACHED_PERMANENT_VALUE = 0x20
};

class ActorValueInfo
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160;
    unsigned int unk168;
    unsigned int flags;   // 0x16c
    bool IsUnused() const { return ((flags >> 1) & 1) != 0; }
    unsigned int GetIndex(CACHED_VALUE_KIND kind) const { return kind == CACHED_VALUE ? cachedIndex : cachedPermanentIndex; }
    uint64_t unk170;
    unsigned int unk178;
    unsigned int cachedIndex;   // 0x17c
    unsigned int cachedPermanentIndex;   // 0x180
};

class TESDataHandler
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990;
    InfoArray<ActorValueInfo*> actorValues;   // 0x998
};

extern TESDataHandler* DAT_1458cf080;   // the data handler

// Looks through all actor values for the one with the given place in the list of cached values.
inline const ActorValueInfo* FindActorValueInfo(CACHED_VALUE_KIND kind, unsigned int index)
{
    const ActorValueInfo* found = 0;
    auto checkInfo = [&index, &kind, &found](const ActorValueInfo* info) -> BSContainer::ForEachResult {
        if (info && !info->IsUnused()) {
            if (info->GetIndex(kind) == index)
                found = info;
            return found == 0 ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    };
    auto visit = [&checkInfo](const ActorValueInfo* info) -> BSContainer::ForEachResult { return checkInfo(info); };
    DAT_1458cf080->actorValues.ForEach(visit);
    return found;
}

// src: reasoned name (CachedValues::SaveGame uses it to turn a place in its list into the actor value)
// Returns the actor value that belongs to a cached value, or null.
const ActorValueInfo* GetInfoOfCachedValue(unsigned int index)
{
    return FindActorValueInfo(CACHED_VALUE, index);
}
}   // namespace f4m_14069b280

// @f4 0x14069b310
namespace f4m_14069b310 {
namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};
}

template <class T>
class InfoArray
{
public:
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (T* item = begin(), * const last = end(); item != last; ++item) {
            if (functor(*item) == BSContainer::kForEachStop)
                return BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    }

    T* data;
    uint64_t capacity;
    unsigned int size;   // 0x10
};

enum CACHED_VALUE_KIND
{
    CACHED_VALUE = 0x10,
    CACHED_PERMANENT_VALUE = 0x20
};

class ActorValueInfo
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160;
    unsigned int unk168;
    unsigned int flags;   // 0x16c
    bool IsUnused() const { return ((flags >> 1) & 1) != 0; }
    unsigned int GetIndex(CACHED_VALUE_KIND kind) const { return kind == CACHED_VALUE ? cachedIndex : cachedPermanentIndex; }
    uint64_t unk170;
    unsigned int unk178;
    unsigned int cachedIndex;   // 0x17c
    unsigned int cachedPermanentIndex;   // 0x180
};

class TESDataHandler
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990;
    InfoArray<ActorValueInfo*> actorValues;   // 0x998
};

extern TESDataHandler* DAT_1458cf080;   // the data handler

// Looks through all actor values for the one with the given place in the list of cached values.
inline const ActorValueInfo* FindActorValueInfo(CACHED_VALUE_KIND kind, unsigned int index)
{
    const ActorValueInfo* found = 0;
    auto checkInfo = [&index, &kind, &found](const ActorValueInfo* info) -> BSContainer::ForEachResult {
        if (info && !info->IsUnused()) {
            if (info->GetIndex(kind) == index)
                found = info;
            return found == 0 ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    };
    auto visit = [&checkInfo](const ActorValueInfo* info) -> BSContainer::ForEachResult { return checkInfo(info); };
    DAT_1458cf080->actorValues.ForEach(visit);
    return found;
}

// src: reasoned name (CachedValues::SaveGame uses it to turn a place in its list into the actor value)
// Returns the actor value that belongs to a cached permanent value, or null.
const ActorValueInfo* GetInfoOfCachedPermanentValue(unsigned int index)
{
    return FindActorValueInfo(CACHED_PERMANENT_VALUE, index);
}
}   // namespace f4m_14069b310

// @f4 0x14069b3a0
namespace f4m_14069b3a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x168];
    int iOldActorValue;
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiFlags2 : 29;
    unsigned int bHasOldActorValue : 1;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
    bool HasOldActorValue() const { return bHasOldActorValue; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };

    template <class F>
    static void ForEachActorValue(const F& arFunctor, AVType aeType);
    static const ActorValueInfo* RemapActorValueIndex(int aiOldActorValue);

    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 (ActorValue::ForEachActorValue)
template <class F>
void ActorValue::ForEachActorValue(const F& arFunctor, AVType aeType)
{
    if (aeType == AVT_SPECIAL)
    {
        const ActorValueVisitor<F> kVisitor = { arFunctor };
        QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<F> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = DAT_1458cf080->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}

// The lambda in ActorValue.cpp: keeps the actor value that had the old index.
class RemapActorValueFunctor
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo->HasOldActorValue() && apInfo->iOldActorValue == iOldActorValue)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const ActorValueInfo*& rpResult;
    int iOldActorValue;
};

// The actor value that had an old (pre-1.0 save) index.
// src: PC_PDB_2019 0x14069b3a0
const ActorValueInfo* ActorValue::RemapActorValueIndex(int aiOldActorValue)
{
    const ActorValueInfo* presult = 0;
    if (aiOldActorValue >= 0)
    {
        const RemapActorValueFunctor func = { presult, aiOldActorValue };
        ForEachActorValue(func, AVT_ALL);
    }
    return presult;
}
}   // namespace f4m_14069b3a0

// @f4 0x14069b440
namespace f4m_14069b440 {
// src: reasoned name
struct Settings {
    char unknown000[0x450];
    uint32_t values[1];
};

Settings* FUN_14006b1f0();

// The current settings' value at the index.
uint32_t FUN_14069b440(uint32_t index)
{
    return FUN_14006b1f0()->values[index];
}
}   // namespace f4m_14069b440

// @f4 0x14069b460
namespace f4m_14069b460 {
struct Actor;
struct ActorValueOwner;
struct ActorValueInfo;
struct CallbackStorage;

typedef void (*ChangeCallback)(Actor*, const ActorValueInfo&, float, float, Actor*);
typedef float (*DerivationCallback)(const ActorValueOwner*, const ActorValueInfo&);

struct CallbackDispatch {
    void* clone;
    void* move;
    void* invoke;
    void* targetType;
    void (*destroy)(CallbackStorage* callable, bool releaseStorage);
};

extern const CallbackDispatch DAT_142cedc58;
extern const CallbackDispatch DAT_142cedc98;

struct CallbackStorage {
    const CallbackDispatch* dispatch;
    union {
        DerivationCallback derive;
        ChangeCallback change;
    };
    void* externalState;
    CallbackStorage* implementation;

    CallbackStorage* Empty()
    {
        implementation = nullptr;
        return this;
    }

    CallbackStorage* BindDerivation(DerivationCallback callback)
    {
        dispatch = &DAT_142cedc58;
        derive = callback;
        implementation = this;
        return this;
    }

    void BindChange(ChangeCallback callback)
    {
        dispatch = &DAT_142cedc98;
        change = callback;
        implementation = this;
    }

    void Destroy()
    {
        if (implementation)
            implementation->dispatch->destroy(implementation, implementation != this);
    }
};

struct ActorValueInfo {
    std::aligned_storage<0x48, 8>::type formComponents;
    CallbackStorage modified;
    const char* editorId;
    uint64_t editorIdState;
    ActorValueInfo* dependentValues[15];
    CallbackStorage derivation;
    const char* enumNames[10];
    const char* abbreviation;
    int32_t legacyId;
    uint32_t flags;
    uint32_t category;
    uint32_t dependentCount;
    uint32_t enumCount;

    void AddEnumName(const char* name)
    {
        if (enumCount + 1 < 10) {
            enumNames[enumCount] = name;
            ++enumCount;
        }
    }
};

struct ActorValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum class ActorValueKind : uint32_t {
    DerivedAttribute = 0,
    Attribute = 1,
    Skill = 2,
    AiAttribute = 3,
    Resistance = 4,
    Condition = 5,
    Charge = 6,
    Integer = 7,
    Variable = 8,
    Resource = 9
};

struct ActorValues {
    ActorValueInfo* absorbChance;
    ActorValueInfo* actionPoints;
    ActorValueInfo* aggression;
    ActorValueInfo* agility;
    ActorValueInfo* aimStability;
    ActorValueInfo* alchemy;
    ActorValueInfo* animationMult;
    ActorValueInfo* armorPerks;
    ActorValueInfo* assistance;
    ActorValueInfo* attackDamageMult;
    ActorValueInfo* blindness;
    ActorValueInfo* block;
    ActorValueInfo* bloodyMess;
    ActorValueInfo* bowSpeedBonus;
    ActorValueInfo* bowStaggerBonus;
    ActorValueInfo* brainCondition;
    ActorValueInfo* carryWeight;
    ActorValueInfo* charisma;
    ActorValueInfo* combatHealthRegenMult;
    ActorValueInfo* confidence;
    ActorValueInfo* critChance;
    ActorValueInfo* damageResist;
    ActorValueInfo* deafness;
    ActorValueInfo* enchanting;
    ActorValueInfo* endurance;
    ActorValueInfo* enduranceCondition;
    ActorValueInfo* experience;
    ActorValueInfo* health;
    ActorValueInfo* healRateMult;
    ActorValueInfo* idleChatterTimeMin;
    ActorValueInfo* idleChatterTimeMax;
    ActorValueInfo* ignoreCrippledLimbs;
    ActorValueInfo* intelligence;
    ActorValueInfo* invisibility;
    ActorValueInfo* kARMA;
    ActorValueInfo* leftAttackCondition;
    ActorValueInfo* leftItemCharge;
    ActorValueInfo* leftMobilityCondition;
    ActorValueInfo* leftWeaponSpeedMult;
    ActorValueInfo* lockpicking;
    ActorValueInfo* luck;
    ActorValueInfo* mass;
    ActorValueInfo* meleeDamage;
    ActorValueInfo* morality;
    ActorValueInfo* movementNoiseMult;
    ActorValueInfo* nightEye;
    ActorValueInfo* perception;
    ActorValueInfo* perceptionCondition;
    ActorValueInfo* pickpocket;
    ActorValueInfo* poisonResist;
    ActorValueInfo* powerArmorBattery;
    ActorValueInfo* powerArmorHeadCondition;
    ActorValueInfo* powerArmorTorsoCondition;
    ActorValueInfo* powerArmorLeftArmCondition;
    ActorValueInfo* powerArmorRightArmCondition;
    ActorValueInfo* powerArmorLeftLegCondition;
    ActorValueInfo* powerArmorRightLegCondition;
    ActorValueInfo* radHealthMax;
    ActorValueInfo* rads;
    ActorValueInfo* fatigueAPMax;
    ActorValueInfo* fatigue;
    ActorValueInfo* reflectDamage;
    ActorValueInfo* conditionRate;
    ActorValueInfo* rightAttackCondition;
    ActorValueInfo* rightItemCharge;
    ActorValueInfo* rightMobilityCondition;
    ActorValueInfo* rotationSpeedCondition;
    ActorValueInfo* shieldPerks;
    ActorValueInfo* shoutRecoveryMult;
    ActorValueInfo* sneak;
    ActorValueInfo* speechcraft;
    ActorValueInfo* speedMult;
    ActorValueInfo* unusedStamina;
    ActorValueInfo* strength;
    ActorValueInfo* suspicious;
    ActorValueInfo* telekinesis;
    ActorValueInfo* unarmedDamage;
    ActorValueInfo* vANSPerk;
    ActorValueInfo* wardPower;
    ActorValueInfo* waitingForPlayer;
    ActorValueInfo* waterBreathing;
    ActorValueInfo* waterWalking;
    ActorValueInfo* weaponSpeedMult;
    ActorValueInfo* weapReloadSpeedMult;
    ActorValueInfo* healRate;
    ActorValueInfo* actionPointsRate;
    ActorValueInfo* actionPointsRateMult;
    ActorValueInfo* radsRate;
    ActorValueInfo* radsRateMult;
    ActorValueInfo* fatigueRate;
    ActorValueInfo* fatigueRateMult;
    ActorValueInfo* conditionRateMult;
    ActorValueInfo* fireResist;
    ActorValueInfo* electricResist;
    ActorValueInfo* frostResist;
    ActorValueInfo* magicResist;
    ActorValueInfo* radResistIngestion;
    ActorValueInfo* radResistExposure;
    ActorValueInfo* energy;
    ActorValueInfo* energyResist;
    ActorValueInfo* paralysis;
    ActorValueInfo* attackConditionAlt1;
    ActorValueInfo* attackConditionAlt2;
    ActorValueInfo* attackConditionAlt3;
    ActorValueInfo* powerGenerated;
    ActorValueInfo* powerRadiation;
    ActorValueInfo* powerRequired;
    ActorValueInfo* food;
    ActorValueInfo* water;
    ActorValueInfo* safety;
    ActorValueInfo* resourceBed;
    ActorValueInfo* happiness;
    ActorValueInfo* artillery;
    ActorValueInfo* workshopItemOverlap;
    ActorValueInfo* workshopItemClampDirection;
    ActorValueInfo* workshopItemZOffset;
    ActorValueInfo* workshopPlayerOwned;
    ActorValueInfo* workshopActorWounded;
    ActorValueInfo* workshopStackableItem;
    ActorValueInfo* workshopSnapPointRadius;
    ActorValueInfo* workshopAnythingIsGround;
    ActorValueInfo* workshopMaxTriangles;
    ActorValueInfo* workshopMaxDraws;
    ActorValueInfo* workshopCurrentTriangles;
    ActorValueInfo* workshopCurrentDraws;
    ActorValueInfo* workshopIgnoreSimpleIntersections;
    ActorValueInfo* workshopAllowUnsupportedStacking;
    ActorValueInfo* workshopSnapTransmitsPower;
    ActorValueInfo* workshopPowerConnection;
    ActorValueInfo* logicOperation;
    ActorValueInfo* logicOutput;
    ActorValueInfo* ignorePlayerWhileFrenzied;
    ActorValueArray builtIn;
};

struct ConditionCallbackVisitor {};

extern bool DAT_145a01630;
extern const char* const DAT_143734760[];
extern const char* const DAT_143734788[];
extern const char* const DAT_1437347b8[];
extern const char* const DAT_1437347e0[];
extern const char* const DAT_143734800[];
float FUN_14065dbe0(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065dcc0(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065daf0(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065da30(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065da90(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065d720(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065d6d0(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065d7e0(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_140dff900(const ActorValueOwner* owner, const ActorValueInfo& value);
float FUN_14065d7f0(const ActorValueOwner* owner, const ActorValueInfo& value);
void FUN_140df7c40(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df7d80(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df7cb0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df7d50(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df8010(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df7e70(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df7fc0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df81e0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df8220(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df8260(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df82b0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df82e0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df8180(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df79c0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df8900(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df8330(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df8360(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_1409cfa50(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df78f0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df79a0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void FUN_140df7ac0(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);

ActorValueInfo* FUN_14069f050(ActorValues* values, int32_t legacyId, const char* name, ActorValueKind kind,
                             uint32_t sortIndex, uint32_t flags, CallbackStorage* derive, uint32_t dependentCount, ...);
CallbackStorage* FUN_1406a03f0(CallbackStorage* storage, ChangeCallback callback);
void FUN_1406a1320(CallbackStorage* current, CallbackStorage* incoming);
void FUN_1406a18f0(ActorValueInfo* value, CallbackStorage* callback);
void FUN_1406a0700(ActorValueArray* values, ConditionCallbackVisitor* visitor);

inline void LoadEnumNames(ActorValueInfo*& value, const char* const* names)
{
    for (uint32_t index = 0; names[index]; ++index)
        value->AddEnumName(names[index]);
}

inline void SetInlineCallback(ActorValueInfo* value, CallbackStorage& storage, ChangeCallback callback)
{
    storage.BindChange(callback);
    FUN_1406a1320(&value->modified, &storage);
    storage.Destroy();
}

void FUN_14069b460(ActorValues* values)
{
    if (DAT_145a01630)
        return;

    DAT_145a01630 = true;
    const uint32_t Unsorted = 99;
    CallbackStorage scratch;
    values->aggression = FUN_14069f050(values, 0, "Aggression", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(values->aggression, DAT_143734760);
    values->confidence = FUN_14069f050(values, 1, "Confidence", ActorValueKind::AiAttribute, Unsorted,
        0xc, scratch.Empty(), 0);
    LoadEnumNames(values->confidence, DAT_143734788);
    values->energy = FUN_14069f050(values, 2, "Energy", ActorValueKind::AiAttribute, Unsorted,
        0x0, scratch.Empty(), 0);
    values->morality = FUN_14069f050(values, 3, "Morality", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(values->morality, DAT_1437347b8);
    values->assistance = FUN_14069f050(values, 5, "Assistance", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(values->assistance, DAT_1437347e0);
    values->fatigueAPMax = FUN_14069f050(values, 148, "FatigueAPMax", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(FUN_14065dbe0), 0);
    values->radHealthMax = FUN_14069f050(values, 50, "RadHealthMax", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(FUN_14065dcc0), 0);
    values->health = FUN_14069f050(values, 24, "Health", ActorValueKind::DerivedAttribute, 7,
        0x8018030, scratch.BindDerivation(FUN_14065daf0), 1, values->radHealthMax);
    values->actionPoints = FUN_14069f050(values, 25, "ActionPoints", ActorValueKind::DerivedAttribute, Unsorted,
        0xa018030, scratch.BindDerivation(FUN_14065da30), 1, values->fatigueAPMax);
    values->unusedStamina = FUN_14069f050(values, 26, "UnusedStamina", ActorValueKind::DerivedAttribute, Unsorted,
        0x2, scratch.Empty(), 0);
    values->healRate = FUN_14069f050(values, 27, "HealRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->actionPointsRate = FUN_14069f050(values, 28, "ActionPointsRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->conditionRate = FUN_14069f050(values, 29, "ConditionRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->radsRate = FUN_14069f050(values, 31, "RadsRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->fatigueRate = FUN_14069f050(values, 149, "FatigueRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->speedMult = FUN_14069f050(values, 30, "SpeedMult", ActorValueKind::DerivedAttribute, Unsorted,
        0x10, scratch.Empty(), 0);
    values->carryWeight = FUN_14069f050(values, 32, "CarryWeight", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.BindDerivation(FUN_14065da90), 0);
    values->critChance = FUN_14069f050(values, 33, "CritChance", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.Empty(), 0);
    values->meleeDamage = FUN_14069f050(values, 34, "MeleeDamage", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(FUN_14065d720), 0);
    values->unarmedDamage = FUN_14069f050(values, 35, "UnarmedDamage", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(FUN_14065d6d0), 0);
    values->mass = FUN_14069f050(values, 36, "Mass", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.Empty(), 0);
    values->fatigue = FUN_14069f050(values, 147, "Fatigue", ActorValueKind::DerivedAttribute, Unsorted,
        0x4000030, scratch.Empty(), 1, values->fatigueAPMax);
    values->rads = FUN_14069f050(values, 37, "Rads", ActorValueKind::DerivedAttribute, Unsorted,
        0x4000030, scratch.Empty(), 1, values->radHealthMax);
    FUN_14069f050(values, 38, "VoiceRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.BindDerivation(FUN_14065d7e0), 0);
    values->strength = FUN_14069f050(values, 6, "Strength", ActorValueKind::Attribute, 0,
        0x2100040, scratch.Empty(), 3, values->carryWeight, values->meleeDamage, values->unarmedDamage);
    values->perception = FUN_14069f050(values, 7, "Perception", ActorValueKind::Attribute, 1,
        0x2100040, scratch.Empty(), 0);
    values->endurance = FUN_14069f050(values, 8, "Endurance", ActorValueKind::Attribute, 2,
        0x2100040, scratch.Empty(), 2, values->health, values->radHealthMax);
    values->charisma = FUN_14069f050(values, 9, "Charisma", ActorValueKind::Attribute, 3,
        0x2100040, scratch.Empty(), 0);
    values->intelligence = FUN_14069f050(values, 10, "Intelligence", ActorValueKind::Attribute, 4,
        0x2100040, scratch.Empty(), 0);
    values->agility = FUN_14069f050(values, 11, "Agility", ActorValueKind::Attribute, 5,
        0x2100040, scratch.Empty(), 2, values->actionPoints, values->fatigueAPMax);
    values->luck = FUN_14069f050(values, 12, "Luck", ActorValueKind::Attribute, 6,
        0x2100040, scratch.Empty(), 0);
    values->damageResist = FUN_14069f050(values, 39, "DamageResist", ActorValueKind::Resistance, 9,
        0x8000, scratch.BindDerivation(FUN_140dff900), 0);
    values->poisonResist = FUN_14069f050(values, 40, "PoisonResist", ActorValueKind::Resistance, 10,
        0x430, scratch.Empty(), 0);
    values->fireResist = FUN_14069f050(values, 41, "FireResist", ActorValueKind::Resistance, 11,
        0x430, scratch.Empty(), 0);
    values->electricResist = FUN_14069f050(values, 42, "ElectricResist", ActorValueKind::Resistance, 12,
        0x430, scratch.Empty(), 0);
    values->frostResist = FUN_14069f050(values, 43, "FrostResist", ActorValueKind::Resistance, 13,
        0x430, scratch.Empty(), 0);
    values->magicResist = FUN_14069f050(values, 44, "MagicResist", ActorValueKind::Resistance, Unsorted,
        0x1000430, scratch.Empty(), 0);
    values->radResistIngestion = FUN_14069f050(values, 45, "RadResistIngestion", ActorValueKind::Resistance, 14,
        0x430, scratch.Empty(), 0);
    values->radResistExposure = FUN_14069f050(values, 46, "RadResistExposure", ActorValueKind::Resistance, 15,
        0x430, scratch.Empty(), 0);
    values->energyResist = FUN_14069f050(values, 47, "EnergyResist", ActorValueKind::Resistance, 16,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 186, "One Handed Weapons", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 187, "Two Handed Weapons", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 188, "Marksman", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 193, "PickPocket", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->lockpicking = FUN_14069f050(values, 194, "Lockpicking", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->sneak = FUN_14069f050(values, 195, "Sneak", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 190, "Smithing", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 191, "Heavy Armor", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 192, "Light Armor", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->block = FUN_14069f050(values, 189, "Block", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->alchemy = FUN_14069f050(values, 196, "Alchemy", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 197, "Speechcraft", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 198, "Alteration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 199, "Conjuration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 200, "Destruction", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 201, "Illusion", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 202, "Restoration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    FUN_14069f050(values, 203, "Enchanting", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->experience = FUN_14069f050(values, 13, "Experience", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->bloodyMess = FUN_14069f050(values, 49, "BloodyMess", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->paralysis = FUN_14069f050(values, 54, "Paralysis", ActorValueKind::Integer, Unsorted,
        0x410, scratch.Empty(), 0);
    values->invisibility = FUN_14069f050(values, 55, "Invisibility", ActorValueKind::Integer, Unsorted,
        0x410, scratch.Empty(), 0);
    values->nightEye = FUN_14069f050(values, 56, "NightEye", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 57, "DetectLifeRange", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->waterBreathing = FUN_14069f050(values, 58, "WaterBreathing", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->waterWalking = FUN_14069f050(values, 59, "WaterWalking", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->idleChatterTimeMin = FUN_14069f050(values, 16, "IdleChatterTimeMin", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->idleChatterTimeMax = FUN_14069f050(values, 17, "IdleChatterTimeMax", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->ignoreCrippledLimbs = FUN_14069f050(values, 60, "IgnoreCrippledLimbs", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->telekinesis = FUN_14069f050(values, 89, "Telekinesis", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 61, "Fame", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 62, "Infamy", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 63, "JumpingBonus", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->wardPower = FUN_14069f050(values, 64, "WardPower", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    FUN_14069f050(values, 68, "WardDeflection", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->rightItemCharge = FUN_14069f050(values, 65, "RightItemCharge", ActorValueKind::Variable, Unsorted,
        0x8000010, scratch.Empty(), 0);
    values->leftItemCharge = FUN_14069f050(values, 83, "LeftItemCharge", ActorValueKind::Variable, Unsorted,
        0x8000010, scratch.Empty(), 0);
    values->armorPerks = FUN_14069f050(values, 66, "ArmorPerks", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->shieldPerks = FUN_14069f050(values, 67, "ShieldPerks", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->bowSpeedBonus = FUN_14069f050(values, 79, "BowSpeedBonus", ActorValueKind::Variable, Unsorted,
        0x8000, scratch.BindDerivation(FUN_14065d7f0), 0);
    values->bowStaggerBonus = FUN_14069f050(values, 88, "BowStaggerBonus", ActorValueKind::Variable, Unsorted,
        0x420, scratch.Empty(), 0);
    FUN_14069f050(values, 80, "FavorActive", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 81, "FavorsPerDay", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 82, "FavorsPerDayTimer", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->absorbChance = FUN_14069f050(values, 84, "AbsorbChance", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->blindness = FUN_14069f050(values, 85, "Blindness", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->deafness = FUN_14069f050(values, 113, "Deafness", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->weaponSpeedMult = FUN_14069f050(values, 86, "WeaponSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->weapReloadSpeedMult = FUN_14069f050(values, 23, "WeapReloadSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->leftWeaponSpeedMult = FUN_14069f050(values, 133, "LeftWeaponSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->shoutRecoveryMult = FUN_14069f050(values, 87, "ShoutRecoveryMult", ActorValueKind::Variable, Unsorted,
        0x4000800, scratch.Empty(), 0);
    FUN_14069f050(values, 90, "FavorPointsBonus", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 91, "LastBribedIntimidated", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 92, "LastFlattered", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->movementNoiseMult = FUN_14069f050(values, 93, "MovementNoiseMult", ActorValueKind::Variable, Unsorted,
        0x4000800, scratch.Empty(), 0);
    FUN_14069f050(values, 94, "BypassVendorStolenCheck", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 95, "BypassVendorKeywordCheck", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->waitingForPlayer = FUN_14069f050(values, 96, "WaitingForPlayer", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->suspicious = FUN_14069f050(values, 48, "Suspicious", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 69, "Variable01", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 70, "Variable02", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 71, "Variable03", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 72, "Variable04", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 73, "Variable05", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 74, "Variable06", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 75, "Variable07", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 76, "Variable08", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 77, "Variable09", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 78, "Variable10", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    FUN_14069f050(values, 97, "SkillMagAV01", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 98, "SkillMagAV02", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 99, "SkillMagAV03", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 100, "SkillMagAV04", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 101, "SkillMagAV05", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 102, "SkillMagAV06", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 103, "SkillMagAV07", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 104, "SkillMagAV08", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 105, "SkillMagAV09", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 106, "SkillMagAV10", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 107, "SkillMagAV11", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 108, "SkillMagAV12", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 109, "SkillMagAV13", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 110, "SkillMagAV14", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 111, "SkillMagAV15", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValueInfo* dragonSouls = FUN_14069f050(values, 134, "DragonSouls", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    values->combatHealthRegenMult = FUN_14069f050(values, 135, "CombatHealthRegenMult", ActorValueKind::Variable, Unsorted,
        0x800410, scratch.Empty(), 0);
    ActorValueInfo* dragonRend = FUN_14069f050(values, 154, "DragonRend", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    FUN_14069f050(values, 136, "FollowerState", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    FUN_14069f050(values, 137, "FollowerDistance", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    FUN_14069f050(values, 138, "FollowerStance", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 139, "FollowerStanceAllowCombatOverride", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->attackDamageMult = FUN_14069f050(values, 155, "AttackDamageMult", ActorValueKind::Variable, Unsorted,
        0x810, scratch.Empty(), 0);
    values->healRateMult = FUN_14069f050(values, 156, "HealRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->actionPointsRateMult = FUN_14069f050(values, 157, "ActionPointsRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->conditionRateMult = FUN_14069f050(values, 158, "ConditionRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->fatigueRateMult = FUN_14069f050(values, 150, "FatigueRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->radsRateMult = FUN_14069f050(values, 153, "RadsRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->aimStability = FUN_14069f050(values, 159, "AimStability", ActorValueKind::Variable, Unsorted,
        0x2000, scratch.Empty(), 0);
    values->powerArmorBattery = FUN_14069f050(values, 160, "PowerArmorBattery", ActorValueKind::Variable, Unsorted,
        0x2000030, scratch.Empty(), 0);
    values->reflectDamage = FUN_14069f050(values, 163, "ReflectDamage", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->powerArmorHeadCondition = FUN_14069f050(values, 51, "PowerArmorHeadCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorTorsoCondition = FUN_14069f050(values, 52, "PowerArmorTorsoCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorLeftArmCondition = FUN_14069f050(values, 53, "PowerArmorLeftArmCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorRightArmCondition = FUN_14069f050(values, 161, "PowerArmorRightArmCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorLeftLegCondition = FUN_14069f050(values, 162, "PowerArmorLeftLegCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorRightLegCondition = FUN_14069f050(values, 204, "PowerArmorRightLegCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    FUN_14069f050(values, 164, "CraftingAbilityGeneral", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 165, "CraftingAbilityExplosives", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 166, "CraftingAbilityGuns", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 167, "CraftingAbilityMechanics", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 168, "CraftingAbilityMedicine", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 169, "CraftingAbilityMelee", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 170, "CraftingAbilityScience", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 171, "CraftingAbilitySurvival", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    FUN_14069f050(values, 172, "ComponentUsageMultChemical", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    FUN_14069f050(values, 173, "ComponentUsageMultMetallic", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    FUN_14069f050(values, 174, "ComponentUsageMultOrganic", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    FUN_14069f050(values, 175, "ComponentUsageMultTechnical", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    values->perceptionCondition = FUN_14069f050(values, 176, "PerceptionCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->enduranceCondition = FUN_14069f050(values, 177, "EnduranceCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->leftAttackCondition = FUN_14069f050(values, 178, "LeftAttackCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->rightAttackCondition = FUN_14069f050(values, 179, "RightAttackCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->leftMobilityCondition = FUN_14069f050(values, 180, "LeftMobilityCondition", ActorValueKind::Condition, Unsorted,
        0xa009010, scratch.Empty(), 0);
    values->rightMobilityCondition = FUN_14069f050(values, 181, "RightMobilityCondition", ActorValueKind::Condition, Unsorted,
        0xa009010, scratch.Empty(), 0);
    values->rotationSpeedCondition = FUN_14069f050(values, 18, "RotationSpeedCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->brainCondition = FUN_14069f050(values, 182, "BrainCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    FUN_14069f050(values, 183, "AvailableCondition1", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    FUN_14069f050(values, 184, "AvailableCondition2", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    FUN_14069f050(values, 185, "AvailableCondition3", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    values->attackConditionAlt1 = FUN_14069f050(values, 14, "AttackConditionAlt1", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    values->attackConditionAlt2 = FUN_14069f050(values, 15, "AttackConditionAlt2", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    values->attackConditionAlt3 = FUN_14069f050(values, 19, "AttackConditionAlt3", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    FUN_14069f050(values, 21, "WorkshopID", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->animationMult = FUN_14069f050(values, 22, "AnimationMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->vANSPerk = FUN_14069f050(values, 205, "VANSPerk", ActorValueKind::Variable, Unsorted,
        0x10, scratch.Empty(), 0);
    values->kARMA = FUN_14069f050(values, 112, "KARMA", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    values->powerRadiation = FUN_14069f050(values, 115, "PowerRadiation", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->powerGenerated = FUN_14069f050(values, 114, "PowerGenerated", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->powerRequired = FUN_14069f050(values, 116, "PowerRequired", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->food = FUN_14069f050(values, 117, "Food", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->water = FUN_14069f050(values, 118, "Water", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->safety = FUN_14069f050(values, 119, "Safety", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->resourceBed = FUN_14069f050(values, 120, "Bed", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->happiness = FUN_14069f050(values, 121, "Happiness", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->artillery = FUN_14069f050(values, 122, "Artillery", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopItemOverlap = FUN_14069f050(values, 123, "WorkshopItemOverlap", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopItemClampDirection = FUN_14069f050(values, 125, "WorkshopItemClampDirection", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopItemZOffset = FUN_14069f050(values, 126, "WorkshopItemZOffset", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopActorWounded = FUN_14069f050(values, 127, "WorkshopActorWounded", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopPlayerOwned = FUN_14069f050(values, 128, "WorkshopPlayerOwned", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopStackableItem = FUN_14069f050(values, 129, "WorkshopStackableItem", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopSnapPointRadius = FUN_14069f050(values, 130, "WorkshopSnapPointRadius", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopAnythingIsGround = FUN_14069f050(values, 131, "WorkshopAnythingIsGround", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopMaxTriangles = FUN_14069f050(values, 141, "WorkshopMaxTriangles", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopMaxDraws = FUN_14069f050(values, 143, "WorkshopMaxDraws", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopCurrentTriangles = FUN_14069f050(values, 140, "WorkshopCurrentTriangles", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopCurrentDraws = FUN_14069f050(values, 142, "WorkshopCurrentDraws", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopIgnoreSimpleIntersections = FUN_14069f050(values, 145, "WorkshopIgnoreSimpleIntersections", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopAllowUnsupportedStacking = FUN_14069f050(values, 146, "WorkshopAllowUnsupportedStacking", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopSnapTransmitsPower = FUN_14069f050(values, 152, "WorkshopSnapTransmitsPower", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopPowerConnection = FUN_14069f050(values, 20, "WorkshopPowerConnection", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->logicOperation = FUN_14069f050(values, 124, "LogicOperation", ActorValueKind::Integer, Unsorted,
        0xc, scratch.Empty(), 0);
    LoadEnumNames(values->logicOperation, DAT_143734800);
    values->logicOutput = FUN_14069f050(values, 151, "LogicOutput", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->ignorePlayerWhileFrenzied = FUN_14069f050(values, 132, "IgnorePlayerWhileFrenzied", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);

    SetInlineCallback(values->carryWeight, scratch, FUN_140df78f0);
    SetInlineCallback(values->speedMult, scratch, FUN_140df79a0);
    SetInlineCallback(values->health, scratch, FUN_140df7ac0);
    FUN_1406a18f0(values->actionPoints, FUN_1406a03f0(&scratch, FUN_140df7c40));
    FUN_1406a18f0(values->fatigue, FUN_1406a03f0(&scratch, FUN_140df7d80));
    FUN_1406a18f0(values->leftItemCharge, FUN_1406a03f0(&scratch, FUN_140df7cb0));
    FUN_1406a18f0(values->rightItemCharge, FUN_1406a03f0(&scratch, FUN_140df7cb0));
    CallbackStorage unusedStaminaChange;
    FUN_1406a18f0(values->unusedStamina, FUN_1406a03f0(&unusedStaminaChange, FUN_140df7d50));
    CallbackStorage wardPowerChange;
    FUN_1406a18f0(values->wardPower, FUN_1406a03f0(&wardPowerChange, FUN_140df8010));
    CallbackStorage radsChange;
    FUN_1406a18f0(values->rads, FUN_1406a03f0(&radsChange, FUN_140df7e70));
    CallbackStorage experienceChange;
    FUN_1406a18f0(values->experience, FUN_1406a03f0(&experienceChange, FUN_140df7fc0));
    CallbackStorage invisibilityChange;
    FUN_1406a18f0(values->invisibility, FUN_1406a03f0(&invisibilityChange, FUN_140df81e0));
    CallbackStorage confidenceChange;
    FUN_1406a18f0(values->confidence, FUN_1406a03f0(&confidenceChange, FUN_140df8220));
    CallbackStorage damageResistChange;
    FUN_1406a18f0(values->damageResist, FUN_1406a03f0(&damageResistChange, FUN_140df8260));
    CallbackStorage telekinesisChange;
    FUN_1406a18f0(values->telekinesis, FUN_1406a03f0(&telekinesisChange, FUN_140df82b0));
    CallbackStorage combatHealthRegenMultChange;
    FUN_1406a18f0(values->combatHealthRegenMult, FUN_1406a03f0(&combatHealthRegenMultChange, FUN_140df82e0));
    CallbackStorage paralysisChange;
    FUN_1406a18f0(values->paralysis, FUN_1406a03f0(&paralysisChange, FUN_140df8180));
    CallbackStorage weapReloadSpeedMultChange;
    FUN_1406a18f0(values->weapReloadSpeedMult, FUN_1406a03f0(&weapReloadSpeedMultChange, FUN_140df79c0));
    CallbackStorage strengthChange;
    FUN_1406a18f0(values->strength, FUN_1406a03f0(&strengthChange, FUN_140df8900));
    CallbackStorage perceptionChange;
    FUN_1406a18f0(values->perception, FUN_1406a03f0(&perceptionChange, FUN_140df8900));
    CallbackStorage enduranceChange;
    FUN_1406a18f0(values->endurance, FUN_1406a03f0(&enduranceChange, FUN_140df8900));
    CallbackStorage charismaChange;
    FUN_1406a18f0(values->charisma, FUN_1406a03f0(&charismaChange, FUN_140df8900));
    CallbackStorage intelligenceChange;
    FUN_1406a18f0(values->intelligence, FUN_1406a03f0(&intelligenceChange, FUN_140df8900));
    CallbackStorage agilityChange;
    FUN_1406a18f0(values->agility, FUN_1406a03f0(&agilityChange, FUN_140df8900));
    CallbackStorage luckChange;
    FUN_1406a18f0(values->luck, FUN_1406a03f0(&luckChange, FUN_140df8900));
    CallbackStorage dragonSoulsChange;
    FUN_1406a18f0(dragonSouls, FUN_1406a03f0(&dragonSoulsChange, FUN_140df8330));
    CallbackStorage dragonRendChange;
    FUN_1406a18f0(dragonRend, FUN_1406a03f0(&dragonRendChange, FUN_140df8360));
    CallbackStorage powerArmorBatteryChange;
    ConditionCallbackVisitor conditionVisitor;
    FUN_1406a0700(&values->builtIn, &conditionVisitor);
    FUN_1406a18f0(values->powerArmorBattery, FUN_1406a03f0(&powerArmorBatteryChange, FUN_1409cfa50));
}
}   // namespace f4m_14069b460
