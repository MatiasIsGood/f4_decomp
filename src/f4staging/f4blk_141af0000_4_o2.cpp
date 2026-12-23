// src/f4staging/f4blk_141af0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xapo.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x141af41f0
namespace f4m_141af41f0 {
struct Obj {
    char m_pad[0x128];
    int m_value;
};

int FUN_141af41f0(Obj* self) { return self->m_value; }
}   // namespace f4m_141af41f0

// @f4 0x141af4200
namespace f4m_141af4200 {
struct UnkObject {
    uint32_t unk00;
    uint16_t unk04;
};

unsigned int FUN_141af4200(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_141af4200

// @f4 0x141af4210
namespace f4m_141af4210 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_141af4210(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141af4210

// @f4 0x141af4220
namespace f4m_141af4220 {
extern int32_t DAT_143842870;
extern void* DAT_143842878;
static __forceinline bool Cond_1(uint32_t sign)
{
    return sign == 0;
}

void* FUN_141af4220(uint32_t auiID)
{
    void* ret_p2;
    uint32_t sign = (uint32_t)DAT_143842870 >> 0x1f;
    void* monitor = DAT_143842878;
    void** table = &DAT_143842878;
    uint64_t index = auiID;

    void** current = table;
    if (sign == 0)
        current = (void**)monitor;
    if (((void**)current)[index + index] != 0)
    {
        current = table;
        if (sign == 0)
            current = (void**)monitor;
        if (((void**)current)[index + index + 1] != 0)
        {
            if (Cond_1(sign))
                table = (void**)monitor;
            { ret_p2 = (((void**)table))[index + index + 1]; goto exit_p2;
        }
    }
    return 0;
}
    ret_p2 = (void*)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141af4220

// @f4 0x141af4280
namespace f4m_141af4280 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_141af4280(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141af4280

// @f4 0x141af4290
namespace f4m_141af4290 {
struct Obj {
    char m_pad[0x12c];
    int m_value;
};

int FUN_141af4290(Obj* self) { return self->m_value; }
}   // namespace f4m_141af4290

// @f4 0x141af42a0
namespace f4m_141af42a0 {
int FUN_141af42a0()
{
    return -1;
}
}   // namespace f4m_141af42a0

// @f4 0x141af42b0
namespace f4m_141af42b0 {
// name: 0x88-byte entry table

// src: reasoned name (indexes a table of 0x88-byte entries by a small type code, clamping codes >= 2 to 0)
void* GetTypedTableEntry_141af42b0(void* base, uint8_t type)
{
    uint8_t index = type;
    if (type >= 2)
        index = 0;
    return *(void**)((char*)base + (static_cast<uint64_t>(index) + 1) * 0x88);
}
}   // namespace f4m_141af42b0

// @f4 0x141af42d0
namespace f4m_141af42d0 {
struct UnkObject {
    float unk00;
};

float FUN_141af42d0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_141af42d0

// @f4 0x141af42e0
namespace f4m_141af42e0 {
// Small stub that returns zero; purpose in this block not identified yet.
int FUN_141af42e0()
{
    return 0;
}
}   // namespace f4m_141af42e0

// @f4 0x141af42f0
namespace f4m_141af42f0 {
// movzx eax, byte ptr [rcx + 0x131]. // src: reasoned name

unsigned char FUN_141af42f0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x131);
}
}   // namespace f4m_141af42f0

// @f4 0x141af4300
namespace f4m_141af4300 {
// FUN_141af4300: returns zero.
int FUN_141af4300()
{
    return 0;
}
}   // namespace f4m_141af4300

// @f4 0x141af4310
namespace f4m_141af4310 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_141af4310(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141af4310

// @f4 0x141af4320
namespace f4m_141af4320 {
extern const GUID DAT_142e09948;
extern const GUID DAT_142e09918;

class CXAPOBase : public IXAPO {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppInterface);
    ULONG STDMETHODCALLTYPE AddRef();
};

// src: PC_PDB_2019 0x141af4320
HRESULT CXAPOBase::QueryInterface(REFIID riid, void** ppInterface)
{
    HRESULT result = S_OK;
    if (riid == DAT_142e09948) {
        *ppInterface = static_cast<IXAPO*>(this);
        AddRef();
    } else if (riid == DAT_142e09918) {
        *ppInterface = static_cast<IUnknown*>(this);
        AddRef();
    } else {
        *ppInterface = NULL;
        result = E_NOINTERFACE;
    }
    return result;
}
}   // namespace f4m_141af4320

// @f4 0x141af4390
namespace f4m_141af4390 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_141af4390(Arg* first, Arg* second);
};

void FUN_141af48f0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_141af4390(Arg* first, Arg* second)
{
    FUN_141af48f0(&member, first, &second);
    return true;
}
}   // namespace f4m_141af4390

// @f4 0x141af43b0
namespace f4m_141af43b0 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// One slot of the hash map; a slot is free while its chain link is null.
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    HashEntry inlineEntries[8];
    HashEntry* entries;

    void FUN_141af47a0(HashEntry* table, uint32_t hash, HashEntry* source);
    void FUN_141af43b0();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashMap::FUN_141af43b0()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = inlineEntries;
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_141af47a0(entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_141af43b0

// @f4 0x141af4480
namespace f4m_141af4480 {
class Counted_141af4480 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void DeletingDestructor(unsigned int flags);
    char unk08[0x24];
    volatile long refCount;  // 2c
};

// src: reasoned; drops a reference, deleting the object (slot 14) at zero; returns the new count. Name unknown.
long FUN_141af4480(Counted_141af4480* object)
{
    long count = _InterlockedDecrement(&object->refCount);
    if (count == 0 && object) {
        object->DeletingDestructor(1);
    }
    return count;
}
}   // namespace f4m_141af4480

// @f4 0x141af44b0
namespace f4m_141af44b0 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10_141af44b0(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x88);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}
}   // namespace f4m_141af44b0

// @f4 0x141af4520
namespace f4m_141af4520 {
class BSCXAPOWrapper;

void FUN_141af4520(BSCXAPOWrapper*)
{
}
}   // namespace f4m_141af4520

// @f4 0x141af4530
namespace f4m_141af4530 {
struct Fade_141af4530 {
    char unk00[0x30];
    void* unk30;     // 30
    unsigned int unk38; // 38
    float duration;  // 3c
};

// src: reasoned; resets the fade and stores its duration (at least 0.001). Name unknown.
void FUN_141af4530(Fade_141af4530* fade, float duration)
{
    fade->unk30 = 0;
    fade->unk38 = 0;
    fade->duration = duration > 0.001f ? duration : 0.001f;
}
}   // namespace f4m_141af4530

// @f4 0x141af4720
namespace f4m_141af4720 {
struct ScrapArray_141af4720 : public BSScrapArrayAllocator, public BSTArrayBase
{
    void FUN_141af4720(uint32_t newCapacity);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

void ScrapArray_141af4720::FUN_141af4720(uint32_t newCapacity)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, cap, newCapacity, 0xc);
}
}   // namespace f4m_141af4720

// @f4 0x141af47a0
namespace f4m_141af47a0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141af39e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141af47a0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141af39e0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141af47a0

// @f4 0x141af48f0
namespace f4m_141af48f0 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void FUN_141b10830(Hash* out, void* value, int flag);
extern bool FUN_141af21e0(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void FUN_141af43b0(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool FUN_141af48f0(Container* self, void** key, void* extra)
{
    Hash hashed;
    Result result;
    FUN_141b10830(&hashed, *key, 0);
    unsigned int hash = hashed.value;
    bool found = FUN_141af21e0(self, self->field_d8, hash, key, extra, &result);
    while (!found) {
        FUN_141af43b0(self);
        found = FUN_141af21e0(self, self->field_d8, hash, key, extra, &result);
    }
    return found;
}
}   // namespace f4m_141af48f0

// @f4 0x141af4ad0
namespace f4m_141af4ad0 {
struct EffectRecord_141af4ad0
{
    void* object;         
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
};

struct Object_141af4ad0
{
    float x;              
    float y;              
    float z;              
    float w;              
};

struct Receiver_141af4ad0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80(void* object, uint32_t type, uint32_t count, const Object_141af4ad0& value, uint32_t flags) = 0;
};

void FUN_141af4ad0(EffectRecord_141af4ad0* table, Receiver_141af4ad0* receiver,
                   uint32_t type, float value, uint8_t index)
{
    uint8_t slot = index >= 2 ? 0 : index;
    void* object = table[slot + 1].object;

    if (receiver != 0 && object != 0 && type <= 2)
    {
        Object_141af4ad0 vec;
        vec.x = value;
        vec.y = value;
        vec.z = value;
        vec.w = value;
        receiver->unk80(object, type, 2, vec, 0);
    }
}
}   // namespace f4m_141af4ad0

// @f4 0x141af4e90
namespace f4m_141af4e90 {
// src: PC_PDB_2019 0x141af4e90
struct GUID_141af4e90 { unsigned int Data1; unsigned short Data2; unsigned short Data3; unsigned char Data4[8]; };
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID_141af4e90& rclsid, void* pUnkOuter, unsigned int dwClsContext, const GUID_141af4e90& riid, void** ppv);

extern const GUID_141af4e90 DAT_142e09708; // CLSID XAudio2_Debug
extern const GUID_141af4e90 DAT_142e09718; // CLSID XAudio2
extern const GUID_141af4e90 DAT_142e09728; // IID IXAudio2

enum XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER { XAUDIO2_DEFAULT_PROCESSOR = 1 };

struct IXAudio2
{
    virtual long __stdcall QueryInterface(const GUID_141af4e90& riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual unsigned int __stdcall GetDeviceCount(unsigned int* pCount);
    virtual long __stdcall GetDeviceDetails(unsigned int Index, void* pDeviceDetails);
    virtual long __stdcall Initialize(unsigned int Flags, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER XAudio2Processor);
};

long XAudio2Create(IXAudio2** ppXAudio2, unsigned int Flags, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER XAudio2Processor)
{
    IXAudio2* pXAudio2;
    long hr = CoCreateInstance((Flags & 1) ? DAT_142e09708 : DAT_142e09718, 0, 1, DAT_142e09728, (void**)&pXAudio2);
    if (hr >= 0)
    {
        hr = pXAudio2->Initialize(Flags, XAudio2Processor);
        if (hr >= 0)
            *ppXAudio2 = pXAudio2;
        else
            pXAudio2->Release();
    }
    return hr;
}
}   // namespace f4m_141af4e90

// @f4 0x141af4f30
namespace f4m_141af4f30 {
// src: Windows SDK (guiddef.h, objbase.h)
struct GUID_141af4f30
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};
extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID_141af4f30& rclsid, void* outer, unsigned long context, const GUID_141af4f30& riid, void** object);

extern const GUID_141af4f30 DAT_142e09928;
extern const GUID_141af4f30 DAT_142e09938;
extern const GUID_141af4f30 DAT_142e09918;

// Creates the COM object, picking the class by bit 0 of the flags.
long FUN_141af4f30(void** object, uint32_t flags)
{
    return CoCreateInstance((flags & 1) ? DAT_142e09928 : DAT_142e09938, NULL, 1 /* CLSCTX_INPROC_SERVER */, DAT_142e09918, object);
}
}   // namespace f4m_141af4f30
