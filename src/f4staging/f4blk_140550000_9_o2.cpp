// src/f4staging/f4blk_140550000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140559020
namespace f4m_140559020 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140559020(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140559020

// @f4 0x140559040
namespace f4m_140559040 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140559040(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140559040

// @f4 0x140559070
namespace f4m_140559070 {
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

bool FUN_140559070(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140559070

// @f4 0x1405590c0
namespace f4m_1405590c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405590c0(ManagedObject* const& object)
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
}   // namespace f4m_1405590c0

// @f4 0x1405591b0
namespace f4m_1405591b0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140559230(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1405591b0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140559230(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405591b0

// @f4 0x140559230
namespace f4m_140559230 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140559230(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140559230(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140559230

// @f4 0x140559300
namespace f4m_140559300 {
// A record's raw bytes are slurped into a scratch buffer first, so the loader can
// pick the fields it knows out of the front of the record and still let the buffer
// release consume whatever the record actually held.

struct RecordStream
{
    uint8_t pad000[0x2b0];
    uint16_t field2b0;
    uint8_t pad2B2[0x6];
    uint32_t field2b8;
};

struct ScratchBuffer
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* pos;
    uint16_t field18;
};

struct RecordEntry
{
    uint64_t field00;
    uint64_t field08;
    uint8_t field10[4];
    uint8_t pad14[4];
};

extern "C" {
void FUN_141b47f50(ScratchBuffer* self);
void FUN_141b47fb0(ScratchBuffer* self);
bool FUN_1401317f0(RecordStream* stream, void* dest, uint32_t size);
}

static inline void ReadBytes(ScratchBuffer& self, void* dest, uint32_t size)
{
    uint8_t* out = static_cast<uint8_t*>(dest);
    for (uint32_t i = 0; i < size; ++i)
        out[i] = *self.pos++;
}

bool FUN_140559300(RecordStream* stream, RecordEntry* entry)
{
    ScratchBuffer scratch;
    scratch.size = stream->field2b8;
    FUN_141b47f50(&scratch);
    scratch.pos = scratch.buffer;
    scratch.field18 = stream->field2b0;

    bool result = FUN_1401317f0(stream, scratch.pos, scratch.size);
    if (result)
    {
        uint32_t first = 0;
        uint32_t second = 0;
        ReadBytes(scratch, &first, 4);
        ReadBytes(scratch, &second, 4);
        ReadBytes(scratch, entry->field10, 4);
        entry->field00 = first;
        entry->field08 = second;
    }

    FUN_141b47fb0(&scratch);
    return result;
}
}   // namespace f4m_140559300

// @f4 0x140559430
namespace f4m_140559430 {
class TESForm;
class TESShout;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESShout, 123>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(123, this);
}
}   // namespace f4m_140559430

// @f4 0x140559560
namespace f4m_140559560 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb15b8; // ConcreteFormFactory<TESShout, 123> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(TESShoutFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESShout,123> (scalar deleting destructor)
TESShoutFormFactory* TESShoutFormFactory_DeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb15b8;
    FUN_140151c30(0x7b);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140559560

// @f4 0x1405595d0
namespace f4m_1405595d0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb15b8; // ConcreteFormFactory<TESShout, 123> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(TESShoutFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESShout, 123, 79, 9> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESShoutFormFactory* ConcreteObjectFormFactory_TESShout_ScalarDeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb15b8;
    FUN_140151c30(0x7b);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1405595d0

// @f4 0x140559640
namespace f4m_140559640 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;

// Prepares the memory manager before its first use.  src: reasoned name
extern "C" void FUN_141b0f450(void* manager, void* state);

// The vtables the shout's subobjects point at.  src: RTTI
extern "C" char DAT_142cb1078[];  // ??_7TESShout@@6B@
extern "C" char DAT_142cb12d8[];  // ??_7TESShout@@6BTESFullName@@@
extern "C" char DAT_142cb1328[];  // ??_7TESShout@@6BBGSMenuDisplayObject@@@
extern "C" char DAT_142c4bf38[];  // ??_7BaseFormComponent@@6B@

// Destroys the menu-display part.  src: reasoned name
extern "C" void FUN_140142110(void* part);

// Destroys the component at 0x28.  src: reasoned name
extern "C" void FUN_141b427e0(void* part);

// Destroys the form part.  src: RTTI (TESForm)
extern "C" void FUN_140152030(void* self);

// A shout form with the four component subobjects this destructor touches.
// src: RTTI (TESShout)
struct TESShout {
    void** vtable;        // +0x00
    char pad08[0x18];
    void** fullNameVtbl;  // +0x20
    void* component28;    // +0x28
    void** menuVtbl;      // +0x30
    char pad38[8];
    void** component40;   // +0x40
    char pad48[8];
    void** component50;   // +0x50
};

// Destroys the shout and frees its storage when the deleting flag is set.
// src: RTTI (TESShout scalar deleting destructor)
void* FUN_140559640(TESShout* self, unsigned int flags)
{
    self->vtable = reinterpret_cast<void**>(DAT_142cb1078);
    self->fullNameVtbl = reinterpret_cast<void**>(DAT_142cb12d8);
    self->menuVtbl = reinterpret_cast<void**>(DAT_142cb1328);
    self->component50 = reinterpret_cast<void**>(DAT_142c4bf38);
    self->component40 = reinterpret_cast<void**>(DAT_142c4bf38);

    FUN_140142110(&self->menuVtbl);
    FUN_141b427e0(&self->component28);
    self->fullNameVtbl = reinterpret_cast<void**>(DAT_142c4bf38);

    FUN_140152030(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_140559640

// @f4 0x1405596f0
namespace f4m_1405596f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

class TESForm;

// TESShout: a form class (0xB0 bytes).
class TESShout {
public:
    // TESShout::TESShout  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_140558460();
};

// ConcreteFormFactory<TESShout, 123>: makes the forms of type 123.
class TESShoutFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESShout.
TESForm* TESShoutFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0xB0, 0, false);  // sizeof(TESShout)
    if (memory) {
        return static_cast<TESShout*>(memory)->FUN_140558460();
    }
    return nullptr;
}
}   // namespace f4m_1405596f0

// @f4 0x140559740
namespace f4m_140559740 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESShout;

const ENUM_FORM_ID kSHOU = static_cast<ENUM_FORM_ID>(0x7B);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESShout, kSHOU>*)
{
    return kSHOU;
}
}   // namespace f4m_140559740

// @f4 0x140559750
namespace f4m_140559750 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140559750(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140559750

// @f4 0x140559760
namespace f4m_140559760 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_CATEGORY_TYPE kTESShoutObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    static_cast<OBJECT_TYPE>(79), kTESShoutObjectCategory> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESShoutObjectFactory*)
{
    return kTESShoutObjectCategory;
}
}   // namespace f4m_140559760

// @f4 0x140559770
namespace f4m_140559770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140559770(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140559770

// @f4 0x140559780
namespace f4m_140559780 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_TYPE kTESShoutObjectType = static_cast<OBJECT_TYPE>(79);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    kTESShoutObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESShoutObjectFactory*)
{
    return kTESShoutObjectType;
}
}   // namespace f4m_140559780

// @f4 0x140559790
namespace f4m_140559790 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1401b2e10(void*);

void FUN_140559790(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m30);
}
}   // namespace f4m_140559790

// @f4 0x1405597a0
namespace f4m_1405597a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

extern "C" uint32_t FUN_1401b2eb0(void*);

void FUN_1405597a0(Object* apArg1)
{
    FUN_1401b2eb0(&apArg1->m30);
}
}   // namespace f4m_1405597a0

// @f4 0x1405597b0
namespace f4m_1405597b0 {
struct Record_1405597b0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    bool flag : 1;
};
bool FUN_1405597b0(const Record_1405597b0* record)
{
    return record->flag;
}
}   // namespace f4m_1405597b0

// @f4 0x1405597c0
namespace f4m_1405597c0 {
// True when both pointers of the pair are set.

struct PointerPair
{
	bool FUN_1405597c0() const;

	void* first;   // 00
	void* second;  // 08
};

bool PointerPair::FUN_1405597c0() const
{
	return first && second;
}
}   // namespace f4m_1405597c0

// @f4 0x1405597e0
namespace f4m_1405597e0 {
// src: reasoned - reads a 64-bit slot from records spaced three slots apart after fourteen leading slots.
unsigned __int64 GetStridedRecordValue(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) * 3 + 14];
}
}   // namespace f4m_1405597e0

// @f4 0x1405597f0
namespace f4m_1405597f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1405597f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1405597f0

// @f4 0x140559810
namespace f4m_140559810 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140559810(void **item);
};

bool HolderStub::FUN_140559810(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140559810

// @f4 0x140559850
namespace f4m_140559850 {
namespace BSStreamer
{
    class ScrapAllocator
    {
    };

    // Read cursor over a byte buffer; the cursor advances even through a const streamer.
    template <class Allocator>
    class BaseT
    {
    public:
        template <class T>
        void Read(T& arValue) const
        {
            uint8_t* pDest = reinterpret_cast<uint8_t*>(&arValue);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                pDest[i] = *pCurrent;
                ++pCurrent;
            }
        }

        uint16_t GetVersion() const { return usVersion; }

        void* pAllocator;                  // 0x00
        uint8_t* pBuffer;                  // 0x08
        mutable const uint8_t* pCurrent;   // 0x10
        uint16_t usVersion;                // 0x18
    };

    class ScrapStreamer : public BaseT<ScrapAllocator>
    {
    };
}

namespace TESSoundDefs
{
    struct RepeaterData
    {
        void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

        float MinDelay;    // 0x00
        float MaxDelay;    // 0x04
        bool Stackable;    // 0x08
    };

    // Reads the repeat delays and, from version 0x71 on, the stackable flag.
    // src: PC_PDB_2019 0x140559850
    void RepeaterData::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
    {
        arStreamer.Read(MinDelay);
        arStreamer.Read(MaxDelay);
        if (arStreamer.GetVersion() >= 0x71)
            arStreamer.Read(Stackable);
    }
}
}   // namespace f4m_140559850

// @f4 0x1405598f0
namespace f4m_1405598f0 {
// src: PC_PDB_2019 (NiPoint3A base and alignment)
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(__m128 value) { Store(value); }

    NiPoint3A& operator=(const NiPoint3A& point) {
        Store(point.Load());
        return *this;
    }

    NiPoint3A& operator+=(const NiPoint3A& point) {
        Store(_mm_add_ps(point.Load(), Load()));
        return *this;
    }

    NiPoint3A& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    __m128 Load() const { return _mm_load_ps(&x); }
    void Store(__m128 value) { _mm_store_ps(&x, value); }
};

extern const __m128 DAT_142c48f50;

// src: PC_PDB_2019 (GetOrientation signature)
class NiMatrix3 {
public:
    NiPoint3A operator*(const NiPoint3A& point) const {
        const __m128 value = point.Load();
        const NiMatrix3 columns = Transpose();
        const __m128 columnX = _mm_load_ps(columns.entries[0]);
        const __m128 columnY = _mm_load_ps(columns.entries[1]);
        const __m128 columnZ = _mm_load_ps(columns.entries[2]);
        const __m128 x = _mm_shuffle_ps(value, value, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2));
        return NiPoint3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(y, columnY), _mm_mul_ps(x, columnX)),
                                     _mm_mul_ps(z, columnZ)));
    }

private:
    NiMatrix3 Transpose() const {
        const __m128 rowX = _mm_load_ps(entries[0]);
        const __m128 rowY = _mm_load_ps(entries[1]);
        const __m128 rowZ = _mm_load_ps(entries[2]);
        const __m128 firstPairXY = _mm_shuffle_ps(rowX, rowY, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 lastPairXY = _mm_shuffle_ps(rowZ, DAT_142c48f50, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 firstPairZ = _mm_shuffle_ps(rowX, rowY, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 lastPairZ = _mm_shuffle_ps(rowZ, DAT_142c48f50, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 columnX = _mm_shuffle_ps(firstPairXY, lastPairXY, _MM_SHUFFLE(2, 0, 2, 0));
        const __m128 columnY = _mm_shuffle_ps(firstPairXY, lastPairXY, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 columnZ = _mm_shuffle_ps(firstPairZ, lastPairZ, _MM_SHUFFLE(2, 0, 2, 0));
        NiMatrix3 transposed;
        _mm_store_ps(transposed.entries[0], columnX);
        _mm_store_ps(transposed.entries[1], columnY);
        _mm_store_ps(transposed.entries[2], columnZ);
        return transposed;
    }

    __declspec(align(16)) float entries[3][4];
};

class TESFile;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

// src: modding community (form type and common form fields)
enum FormType : uint8_t {
    kFormType_Sound = 0x12
};

class TESForm {
public:
    virtual ~TESForm();

    const TESFile* const* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};

// src: PC_PDB_2019 (TESObjectREFR base classes)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community (array-backed event source with deferred registration)
template <class Event>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 (reference data), reasoned field names from its position and base object
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* baseObject;
};

// src: RTTI (BGSPrimitive), reasoned name for its dimensions
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();

    uint32_t primitiveType;
    NiPoint3 bounds;
};

// src: PC_PDB_2019 (CalcBeamData callees)
class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    NiMatrix3& GetOrientation(NiMatrix3& rotation) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

class TESSound {
public:
    static bool CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arBeamLoc, NiPoint3A& arOffset);
};

// src: PC_PDB_2019 0x1405598f0
bool TESSound::CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arBeamLoc, NiPoint3A& arOffset) {
    if (!arRef.data.baseObject || arRef.data.baseObject->formType != kFormType_Sound) {
        return false;
    }

    const BGSPrimitive* primitive = arRef.spExtraList->GetPrimitive();
    if (primitive) {
        NiMatrix3 rot;
        arRef.GetOrientation(rot);

        arOffset = primitive->bounds * -1.0f;
        arOffset = rot * arOffset;
        arOffset += arRef.data.location;

        arBeamLoc = primitive->bounds;
        arBeamLoc = rot * arBeamLoc;
        arBeamLoc += arRef.data.location;

        const float offsetY = arOffset.y;
        arOffset.y = arBeamLoc.y;
        arBeamLoc.y = offsetY;
        return true;
    }
    return false;
}
}   // namespace f4m_1405598f0

// @f4 0x140559ae0
namespace f4m_140559ae0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x4d];
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char u78;
};
extern void* DAT_142cb1658[];
void FUN_140326c70(Object* apThis);

Object* FUN_140559ae0(Object* apThis)
{
	FUN_140326c70(apThis);
	apThis->pVtable = DAT_142cb1658;
	apThis->u1a = 0x12;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_140559ae0

// @f4 0x140559b40
namespace f4m_140559b40 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_SDSC = 0x43534453,
    CHUNK_REPT = 0x54504552,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);    // reads a versioned struct

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


class BGSSoundDescriptorForm;

// src: symbol map (TESSoundDefs::RepeaterData, read with TESFile::GetChunkDataStructStream)
namespace TESSoundDefs
{
    struct RepeaterData
    {
        float m_minDelay;       // 00
        float m_maxDelay;       // 04
        bool m_stackable;       // 08
    };
}

// src: RTTI (TESSound)
class TESSound : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad20[0x68 - 0x20];
    BGSSoundDescriptorForm* m_descriptor;   // 68 SDSC
    TESSoundDefs::RepeaterData m_repeater;  // 70 REPT
};

// src: symbol map (TESSound::Load)
bool TESSound::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x12)
        return false;
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_SDSC: {
            uint32_t formID = 0;
            if (file->FUN_1401317f0(&formID, sizeof(formID)))
                m_descriptor = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_REPT:
            file->GetChunkDataStructStream(m_repeater);
            break;
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_140559b40

// @f4 0x140559d60
namespace f4m_140559d60 {
uint64_t FUN_140153d70(uint64_t, uint8_t);
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e0428[];
extern unsigned char DAT_1436cb140[];

void FUN_140559d60(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult331 = FUN_140153690(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult331);
            const uint32_t value511 = outputValue1;
            const uint64_t callResult551 = FUN_140152c90(value511);
            const uint64_t callResult871 = FUN_142936c62(callResult551, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e0428), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x68) = callResult871;
        }
        FUN_140153d70(arg1, 1);
    }
}
}   // namespace f4m_140559d60

// @f4 0x140559de0
namespace f4m_140559de0 {
// src: RTTI .?AVTESSound@@; slot 7 of its vtable resets the sound's runtime state. Its real name is not known yet.
class TESSound {
public:
    virtual void FUN_140559de0();  // vtable slot 7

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
    void* unk68;  // 68
    void* unk70;  // 70
    bool unk78;   // 78
};

// Clears the two pointers and the flag that hold the sound's runtime state.
void TESSound::FUN_140559de0()
{
    unk68 = NULL;
    unk70 = NULL;
    unk78 = false;
}
}   // namespace f4m_140559de0

// @f4 0x140559e00
namespace f4m_140559e00 {
// src: reasoned name

void FUN_14082f750(void*, void*);

bool FUN_140559e00(char* rcx, char* rdx)
{
    FUN_14082f750(rdx, rcx);
    return 1;
}
}   // namespace f4m_140559e00

// @f4 0x140559e20
namespace f4m_140559e20 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct NiPointer {
    __int64 ptr;
};
typedef __int64 (*Callback)(void*);

extern float DAT_142c48d60;
extern unsigned char DAT_14378f110;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern "C" void FUN_1403252b0(void*, TESObjectREFR*, NiPointer&, __int64, __int64, float);
float FUN_1403f8540(TESObjectREFR*);
__int64 FUN_141b0efd0(__int64, unsigned int, unsigned int, bool);
void FUN_141b0f450(__int64, __int64);
__int64 FUN_141b41d40(__int64, __int64);
unsigned int FUN_141b41e60(__int64);
extern "C" void FUN_141b97820(__int64, __int64);
__int64 FUN_1427d04c0(__int64);

class TESSound {
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer& arsp3d);
};

void TESSound::Clone3D(TESObjectREFR* apRequester, NiPointer& arsp3d)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    float f;
    __int64 ptr = arsp3d.ptr;
    if (ptr != 0) {
        arsp3d.ptr = 0;
        long count0 = _InterlockedDecrement((long*)((unsigned char*)ptr + 8));
        if (count0 == 0) {
            *(__int64*)ptr;
            ((VObject*)ptr)->Unk_01();
        }
    }
    if (DAT_14378f110 != 0) {
        __int64 value3;
        f = (float)((apRequester != 0 ? FUN_1403f8540(apRequester) : DAT_142c48d60));
        FUN_1403252b0(this, apRequester, arsp3d, FUN_141b41d40((__int64)&value3, (__int64)"Sound Marker"), (__int64)"marker_soundtint.nif", f);
        FUN_141b41e60((__int64)&value3);
        return;
    }
    if (*(int*)DAT_1438cce00 != 2) {
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    __int64 value2 = (__int64)(FUN_141b0efd0((__int64)DAT_1438cc980, 448, 16, 1));
    __int64 ptr2 = 0;
    if (value2 != 0) {
        ptr2 = FUN_1427d04c0(value2);
    }
    __int64 ptr3 = arsp3d.ptr;
    if (ptr3 != ptr2) {
        if (ptr2 != 0) {
            _InterlockedIncrement((long*)((signed char*)ptr2 + 8u));
        }
        arsp3d.ptr = ptr2;
        if (ptr3 != 0) {
            long count1 = _InterlockedDecrement((long*)((char*)ptr3 + 8));
            if (count1 == 0) {
                *(__int64*)ptr3;
                ((VObject2*)ptr3)->Unk_01();
            }
        }
    }
    auto t2 = *(__int64*)this;
    auto t4 = arsp3d.ptr;
    __int64 name = ((Callback)*(__int64*)((char*)t2 + 464))(this);
    __int64 s = FUN_141b41d40((__int64)&locals, name);
    FUN_141b97820(t4, s);
    FUN_141b41e60((__int64)&locals);
}
}   // namespace f4m_140559e20

// @f4 0x140559f80
namespace f4m_140559f80 {
void FUN_140323630();

void FUN_140559f80(void)
{
    FUN_140323630();
    return;
}
}   // namespace f4m_140559f80

// @f4 0x140559f90
namespace f4m_140559f90 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140559f90(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140559f90

// @f4 0x140559fa0
namespace f4m_140559fa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140559fa0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140559fa0
