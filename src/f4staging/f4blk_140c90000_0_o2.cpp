// src/f4staging/f4blk_140c90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140c90050
namespace f4m_140c90050 {
// src: RTTI (class key)
class BGSSoundCategory;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

namespace BGSAudio {
// BGSAudio::QPlayerVoiceSoundCategory: the category of the player's voice.  src: modding community (Buffout 4 PDB)
BGSSoundCategory* FUN_14082fb70();
}

// One slot of the set of sound categories that menus leave alone.  src: reasoned (key, next: 16 bytes)
struct SoundCategoryEntry {
    const BGSSoundCategory* key;
    SoundCategoryEntry* next;
};

// A set of sound categories.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end marker at +0x18,
// the entries at +0x28)
struct SoundCategorySet {
    SoundCategoryEntry* Find(const BGSSoundCategory* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SoundCategoryEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                return entry;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }

    bool Contains(const BGSSoundCategory* const& key) const { return Find(key) != 0; }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SoundCategoryEntry* sentinel;
    uint64_t pad20;
    SoundCategoryEntry* entries;
};

// The sound categories that are not sound effects for the menu mode.  src: reasoned (read below)
extern SoundCategorySet DAT_143787f40;

// `anonymous namespace'::MenuModeHandler::IsSFXCategory: whether a sound category counts as sound effects while a
// menu is open (not the player's voice and not in the excluded set).  src: modding community (Buffout 4 PDB); the
// placeholder name, because a name in an anonymous namespace cannot be written in another file
bool FUN_140c90050(BGSSoundCategory* category)
{
    return category != BGSAudio::FUN_14082fb70() && !DAT_143787f40.Contains(category);
}
}   // namespace f4m_140c90050

// @f4 0x140c900d0
namespace f4m_140c900d0 {
class BSISoundCategory;

extern void* DAT_1458cf080;
extern BSISoundCategory DAT_143787e60;
extern BSISoundCategory DAT_143787e80;

struct SoundCategoryConfig {
    uint64_t unk00[12];
    uint32_t uiFlags;

    bool IsBit3() const { return ((uiFlags >> 3) & 1) != 0; }
    bool IsBit4() const { return ((uiFlags >> 4) & 1) != 0; }
};

struct BSSoundCategoryHandle {
    void* pCategory;

    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeMS);
    void Unpause(bool abUnpause, unsigned short ausFadeMS);
};

struct PauseSFXFunctor {
    unsigned short* pFadeMS;
    bool* pPause;
};

void FUN_140c94010(void* apDataHandler, uint32_t auiFormType, PauseSFXFunctor* apFunctor);
SoundCategoryConfig* FUN_14082fbc0();

static inline void PauseOrUnpauseCategory(BSISoundCategory* apCategory, bool aPause, unsigned short aFadeMS)
{
    BSSoundCategoryHandle kHandle(apCategory);
    if (aPause) {
        kHandle.Pause(true, aFadeMS);
    } else {
        kHandle.Unpause(true, aFadeMS);
    }
}

namespace {

namespace MenuModeHandler {

// src: PC_PDB_2019 0x140c900d0
void PauseUnpauseSFXCategories(bool aPause, unsigned short aFadeMS)
{
    PauseSFXFunctor kFunctor;
    kFunctor.pFadeMS = &aFadeMS;
    kFunctor.pPause = &aPause;
    FUN_140c94010(DAT_1458cf080, 0x86, &kFunctor);

    SoundCategoryConfig* pConfig = FUN_14082fbc0();
    if (pConfig) {
        if (pConfig->IsBit3() || pConfig->IsBit4()) {
            unsigned short usFadeMS = pConfig->IsBit3() ? 0 : aFadeMS;
            PauseOrUnpauseCategory(&DAT_143787e60, aPause, usFadeMS);
            PauseOrUnpauseCategory(&DAT_143787e80, aPause, usFadeMS);
        }
    }
}

}
}
}   // namespace f4m_140c900d0

// @f4 0x140c901f0
namespace f4m_140c901f0 {
uint8_t FUN_140c8f540(uint8_t, int64_t, uint8_t, uint16_t);
char FUN_140c90050(int64_t);
inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }
inline bool bit_4(uint32_t f) { return (f >> 4) & 1; }

uint64_t FUN_140c901f0(uint64_t *a1,int64_t a2)
{
    char v1;
    uint8_t v2;
    uint16_t v3;

    if (!bit_5(*(uint32_t *)(a2 + 0x10))) {
        v1 = FUN_140c90050(a2);
        if (v1 != '\0') {
            v2 = *(uint32_t *)(a2 + 0x60) >> 3;
            if (((v2 & 1) != 0) || (bit_4(*(uint32_t *)(a2 + 0x60)))) {
                if ((v2 & 1) != 0) {
                    v3 = 0;
                }
                else {
                    v3 = *(uint16_t *)*a1;
                }
                FUN_140c8f540(*(uint8_t *)a1[1],a2 + 0x30,1,v3);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c901f0

// @f4 0x140c90280
namespace f4m_140c90280 {
struct SceneOperationHandle {
  uintptr_t value;
};
extern void FUN_141aee0e0(SceneOperationHandle *handle, void *component);
extern void FUN_141aee0f0(SceneOperationHandle *handle, bool enabled,
                          void *context);
extern void FUN_141aee160(SceneOperationHandle *handle, bool enabled,
                          void *context);
// src: reasoned — chooses one of two scene operations from a captured boolean.
uint32_t ApplyCapturedSceneOperation(const bool *enabled, void *object) {
  void *component = object ? static_cast<uint8_t *>(object) + 0x30 : 0;
  bool state = *enabled;
  if (component) {
    SceneOperationHandle handle;
    FUN_141aee0e0(&handle, component);
    if (state)
      FUN_141aee0f0(&handle, true, 0);
    else
      FUN_141aee160(&handle, true, 0);
  }
  return 1;
}
}   // namespace f4m_140c90280

// @f4 0x140c902e0
namespace f4m_140c902e0 {
extern unsigned char DAT_1458cf080[];
extern unsigned char DAT_145a6b118[];
extern unsigned char DAT_145a6b128[];
void FUN_140c93e40(__int64, int, __int64);
void FUN_141b111f0(__int64);

void FUN_140c902e0()
{
    if (*(__int64*)DAT_145a6b118 != 0)
    {
        __int64 arrayPtr = (__int64)DAT_145a6b118;
        FUN_141b111f0(arrayPtr);
        *(int*)DAT_145a6b128 = 0;
    }
    __int64 manager = *(__int64*)DAT_1458cf080;
    __int64 cellAddr;
    {
        __int64 cell;
        cellAddr = (__int64)&cell;
    }
    return FUN_140c93e40(manager, 135, cellAddr);
}
}   // namespace f4m_140c902e0

// @f4 0x140c90330
namespace f4m_140c90330 {
uint64_t FUN_140c92ec0(uint64_t);

extern unsigned char DAT_145a6b118[];

uint32_t FUN_140c90330(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return 1;
    }
    FUN_140c92ec0(reinterpret_cast<uintptr_t>(DAT_145a6b118));
    return 1;
}
}   // namespace f4m_140c90330

// @f4 0x140c90370
namespace f4m_140c90370 {
uint64_t FUN_140c92ec0(uint64_t, uint64_t);

extern unsigned char DAT_145a6b118[];

uint32_t FUN_140c90370(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return 1;
    }
    FUN_140c92ec0(reinterpret_cast<uintptr_t>(DAT_145a6b118), arg1);
    return 1;
}
}   // namespace f4m_140c90370

// @f4 0x140c903c0
namespace f4m_140c903c0 {
struct AudioManager;
struct AudioSource;
struct AudioSourceList
{
    AudioSource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct AudioSourceIterator
{
    AudioSource** cursor;

    explicit AudioSourceIterator(AudioSource** cursor) : cursor(cursor) {}
    AudioSource* Get() const { return *cursor; }
    void Advance() { ++cursor; }
    bool operator!=(const AudioSourceIterator& other) const { return cursor != other.cursor; }
};

extern AudioSourceList DAT_145a6b118;

AudioManager* FUN_141ac9a70();
void FUN_141acad90(AudioManager* manager, AudioSource* source, float value);

void FUN_140c903c0(float value)
{
    AudioSource** entries = DAT_145a6b118.entries;
    const uint32_t count = DAT_145a6b118.count;
    AudioSource** end = 0;
    AudioSourceIterator current(count == 0 ? end : entries);
    if (count)
        end = entries + count;
    const AudioSourceIterator finish(end);
    for (; current != finish; current.Advance())
    {
        AudioSource* source = current.Get();
        FUN_141acad90(FUN_141ac9a70(), source, value);
    }
}
}   // namespace f4m_140c903c0

// @f4 0x140c90440
namespace f4m_140c90440 {
// One entry of the fixed eight-slot table; the id sits at +0x08.
// src: reasoned name
struct TableEntry {
    uint32_t m_hash;     // +0x00
    uint32_t m_pad04;
    uint32_t m_id;       // +0x08
    uint8_t m_pad0c[0x44];
};

// The engine's fixed table.  src: reasoned name
extern "C" TableEntry DAT_145a6b130[];

// Finds the entry for a key, or claims an empty slot for it.  src: reasoned name
bool InsertEntry(int32_t key, TableEntry** out)
{
    bool found = false;
    int32_t result = -1;
    *out = NULL;

    for (uint32_t i = 0; i < 8 && *out == NULL; ++i) {
        uint32_t id = DAT_145a6b130[i].m_id;
        if (result < 0 && id == 0) {
            result = i;
        } else if (id == key) {
            found = true;
            *out = &DAT_145a6b130[i];
        }
    }

    if (*out == NULL && result >= 0) {
        *out = &DAT_145a6b130[result];
        DAT_145a6b130[result].m_id = key;
    }

    return found;
}
}   // namespace f4m_140c90440

// @f4 0x140c90500
namespace f4m_140c90500 {
// Validates the eight global slots: any slot whose form is missing, not of type 0x86 or lacks flag bit 1 is reset to
// no form with a scale of 1.0.

struct SlotForm
{
	bool IsFlag1Set() const { return ((flags60 >> 1) & 1) != 0; }

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint16_t unk18;     // 18
	uint8_t formType;   // 1A
	uint8_t unk1B;      // 1B
	uint32_t unk1C;     // 1C
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint32_t flags60;   // 60
};

SlotForm* FUN_140152c90(uint32_t a_formID);  // looks up a form by id

struct GlobalSlot
{
	uint32_t formID;  // 00
	uint32_t unk04;   // 04
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	float scale;      // 18
	uint32_t unk1C;   // 1C
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint64_t unk38;   // 38
	uint64_t unk40;   // 40
	uint64_t unk48;   // 48
};

extern GlobalSlot DAT_145a6b138[8];

void FUN_140c90500()
{
	GlobalSlot* slot = DAT_145a6b138;
	for (int64_t i = 8; i != 0; --i) {
		SlotForm* form = FUN_140152c90(slot->formID);
		if (!form || form->formType != 0x86 || !form->IsFlag1Set()) {
			slot->formID = 0;
			slot->scale = 1.0f;
		}
		++slot;
	}
}
}   // namespace f4m_140c90500

// @f4 0x140c90570
namespace f4m_140c90570 {
extern unsigned char DAT_143788070[];
extern unsigned char DAT_143788088[];
extern unsigned char DAT_1437880a0[];
extern unsigned char DAT_1437880b8[];
void FUN_140c91960();
void FUN_140c91980();
void FUN_140c919c0();
void FUN_140c919f0();
void FUN_141c91bd0(void*, void (*)());

void FUN_140c90570()
{
    FUN_141c91bd0(DAT_143788070, FUN_140c91960);
    FUN_141c91bd0(DAT_143788088, FUN_140c91980);
    FUN_141c91bd0(DAT_1437880a0, FUN_140c919c0);
    FUN_141c91bd0(DAT_1437880b8, FUN_140c919f0);
}
}   // namespace f4m_140c90570

// @f4 0x140c905d0
namespace f4m_140c905d0 {
struct TableEntry
{
    char pad[0x20];
    float weight;           // 0x20
};

struct Notifier_140c905d0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetValue(float value);     // 0x18
};

struct Object_140c905d0
{
    char pad00[0x10];
    uint32_t flags10;                       // 0x10
    int tableKey;                           // 0x14
    char pad18[0x30 - 0x18];
    Notifier_140c905d0 notifier;            // 0x30
    char pad38[0x60 - 0x38];
    uint32_t flags60;                       // 0x60
    char pad64[0x74 - 0x64];
    uint16_t count;                         // 0x74

    bool IsX() const { return ((flags10 >> 5) & 1) == 1; }
    bool IsY() const { return ((flags60 >> 1) & 1) == 1; }
};

extern float DAT_142c92198;

bool InsertEntry(int key, TableEntry** out);
void FUN_1404bd8d0(Object_140c905d0* obj, float weight);

int FUN_140c905d0(void* unused, Object_140c905d0* obj)
{
    if (obj && !obj->IsX() && obj->IsY())
    {
        TableEntry* entry = 0;
        if (!InsertEntry(obj->tableKey, &entry))
        {
            obj->notifier.SetValue((float)obj->count * DAT_142c92198);
            return 1;
        }
        if (entry)
            FUN_1404bd8d0(obj, entry->weight);
    }
    return 1;
}
}   // namespace f4m_140c905d0

// @f4 0x140c90680
namespace f4m_140c90680 {
// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry;   // one active sound snapshot
    }
}

// The lambda that saves each snapshot to the buffer it captures.
struct SaveSnapshotFunctor
{
    explicit SaveSnapshotFunctor(BGSSaveGameBuffer*& arpSaveGameBuffer) : ppBuffer(&arpSaveGameBuffer) {}

    BGSSaveGameBuffer** ppBuffer;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void FUN_140c93ce0(const SaveSnapshotFunctor& arFunctor) throw();   // BSTArray<...>::ForEach<lambda>: saves each snapshot
};

extern BSSpinLock DAT_145a6b3c0;                        // the snapshot list's lock
extern BSTArray<TESAudio::SnapshotEntry> DAT_145a6b3c8;       // the active sound snapshots

// src: PC_PDB_2019 (TESAudio)
namespace TESAudio
{
    void SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Saves the active sound snapshots: their count, then each one.
// src: PC_PDB_2019 0x140c90680
void TESAudio::SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSAutoLock<BSSpinLock> kLock(DAT_145a6b3c0);
    const unsigned int uiCount = DAT_145a6b3c8.size;
    apSaveGameBuffer->SaveData(uiCount);
    DAT_145a6b3c8.FUN_140c93ce0(SaveSnapshotFunctor(apSaveGameBuffer));
}
}   // namespace f4m_140c90680

// @f4 0x140c90730
namespace f4m_140c90730 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// A sound category snapshot form.  src: RTTI
class BGSSoundCategorySnapshot : public TESForm {
};

TESForm* FUN_140152c90(uint32_t formID);

// A save game buffer being read.
class Unknown140c90730Stream;

void FUN_140d06e20(Unknown140c90730Stream* stream, void* data, uint32_t size, uint32_t count);
void FUN_140d06bc0(Unknown140c90730Stream* stream, uint32_t* formID);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c90730Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An active snapshot and its value.
struct Unknown140c90730Entry {
    BGSSoundCategorySnapshot* snapshot;
    float value;
};

static const uint32_t kUnknown140c90730EntrySize = sizeof(Unknown140c90730Entry);

// The active snapshots, kept in order by FUN_140c9c830.
struct Unknown140c90730Queue {
    void FUN_140c9c830(uint32_t index);

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(const Unknown140c90730Entry& entry)
    {
        Unknown140c90730Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown140c90730EntrySize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140c90730Entry*>(allocator.data) + index) Unknown140c90730Entry(entry);
            FUN_140c9c830(index);
        }
    }

    bool Top(Unknown140c90730Entry& entry) const
    {
        if (base.size == 0) {
            return false;
        }
        entry = *static_cast<Unknown140c90730Entry*>(allocator.data);
        return true;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BSSpinLock DAT_145a6b3c0;
extern Unknown140c90730Queue DAT_145a6b3c8;
extern float DAT_143788000;

void FUN_140c91460(BGSSoundCategorySnapshot* snapshot, float fade);

// Reads the active sound category snapshots from the save and applies the first one.
void FUN_140c90730(Unknown140c90730Stream* stream)
{
    FUN_1400244d0(&DAT_145a6b3c0, nullptr);
    DAT_145a6b3c8.Clear();
    uint32_t count = 0;
    FUN_140d06e20(stream, &count, 4, 4);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        FUN_140d06bc0(stream, &formID);
        Unknown140c90730Entry entry;
        entry.snapshot = dynamic_cast<BGSSoundCategorySnapshot*>(FUN_140152c90(formID));
        FUN_140d06e20(stream, &entry.value, 4, 4);
        DAT_145a6b3c8.Push(entry);
    }
    Unknown140c90730Entry top;
    FUN_140c91460(!DAT_145a6b3c8.Top(top) ? nullptr : top.snapshot, DAT_143788000);
    uint32_t lockCount = DAT_145a6b3c0.lockCount;
    if (lockCount - 1 == 0) {
        DAT_145a6b3c0.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b3c0.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&DAT_145a6b3c0.lockCount);
    }
}
}   // namespace f4m_140c90730

// @f4 0x140c90920
namespace f4m_140c90920 {
extern BSSpinLock DAT_145a6b3c0;
extern BSTArrayHeapAllocator DAT_145a6b3c8;
extern uint32_t DAT_145a6b3d8;

void FUN_1400244d0(BSSpinLock* lock, int flags);

void FUN_140c90920()
{
    FUN_1400244d0(&DAT_145a6b3c0, 0);

    if (DAT_145a6b3c8.data != nullptr)
    {
        DAT_145a6b3c8.Deallocate();
        DAT_145a6b3d8 = 0;
    }

    uint32_t count = DAT_145a6b3c0.lockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        DAT_145a6b3c0.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b3c0.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a6b3c0.lockCount);
    }
}
}   // namespace f4m_140c90920
