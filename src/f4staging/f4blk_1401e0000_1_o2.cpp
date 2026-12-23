// src/f4staging/f4blk_1401e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1401e1010
namespace f4m_1401e1010 {
struct Obj {
    char m_pad[0xb1];
    unsigned char m_value;
};

void FUN_1401e1010(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e1010

// @f4 0x1401e1020
namespace f4m_1401e1020 {
// FUN_1401e1020: float setter at offset 0x40.
// src: reasoned â€” movss setter shape.
struct Self1401e1020 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    float value;
};
void FUN_1401e1020(Self1401e1020* self, float v) { self->value = v; }
}   // namespace f4m_1401e1020

// @f4 0x1401e1030
namespace f4m_1401e1030 {
// FUN_1401e1030: virtual function slot 1 of BSInputEventUser (RTTI).
class BSInputEventUser {
public:
    virtual bool FUN_1401e1030();
};

bool BSInputEventUser::FUN_1401e1030()
{
    return false;
}
}   // namespace f4m_1401e1030

// @f4 0x1401e1040
namespace f4m_1401e1040 {
// name: solver name, address-suffixed

// src: reasoned name (swaps two elements of a pointer array held by a container)
void SwapArrayElements_1401e1040(void* container, uint32_t indexA, uint32_t indexB)
{
    void** items = *static_cast<void***>(container);
    void** slotA = &items[indexA];
    void** slotB = &items[indexB];
    void* a = *slotA;
    void* b = *slotB;
    *slotA = b;
    *slotB = a;
}
}   // namespace f4m_1401e1040

// @f4 0x1401e1060
namespace f4m_1401e1060 {
void FUN_1401e1060(void** a, void** b)
{
    void* temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace f4m_1401e1060

// @f4 0x1401e1070
namespace f4m_1401e1070 {
struct CameraState
{
    virtual ~CameraState();

    void* owningCamera;
    long referenceCount;
};

void FUN_1401e1070(CameraState*, CameraState** stateSlot)
{
    CameraState* state = *stateSlot;
    if (state)
    {
        *stateSlot = 0;
        if (_InterlockedDecrement(&state->referenceCount) == 0)
            delete state;
    }
}
}   // namespace f4m_1401e1070

// @f4 0x1401e10a0
namespace f4m_1401e10a0 {
// Returns the object itself.
void* FUN_1401e10a0(void* self) { return self; }
}   // namespace f4m_1401e10a0

// @f4 0x1401e10b0
namespace f4m_1401e10b0 {
void* FUN_1401e10b0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_1401e10b0

// @f4 0x1401e10c0
namespace f4m_1401e10c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401e10c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401e10c0

// @f4 0x1401e10e0
namespace f4m_1401e10e0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401e10e0(void **item);
};

bool HolderStub::FUN_1401e10e0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401e10e0

// @f4 0x1401e1120
namespace f4m_1401e1120 {
extern unsigned char DAT_1458de820;

void FUN_1401e1120()
{
    DAT_1458de820 = 1;
}
}   // namespace f4m_1401e1120

// @f4 0x1401e11e0
namespace f4m_1401e11e0 {
extern unsigned char DAT_1458de820;
extern unsigned __int64 DAT_1458de838;
extern unsigned DAT_1458de848;

// Sets the value of an existing misc statistic, returning the stored value.  // src: PDB 1.10.155
int MiscStatManager__SetVal(void* astrID, int aiVal)
{
    int foundValue = -1;

    if (DAT_1458de820)
    {
        unsigned int count = DAT_1458de848;
        unsigned int index = 0;

        if (count != 0)
        {
            char* pBuffer = reinterpret_cast<char*>(DAT_1458de838);

            do
            {
                unsigned __int64 offset = 32ULL * index;
                if (*reinterpret_cast<void**>(&pBuffer[offset]) == *reinterpret_cast<void**>(astrID))
                {
                    *reinterpret_cast<int*>(&pBuffer[offset + 0x10]) = aiVal;
                    pBuffer = reinterpret_cast<char*>(DAT_1458de838);
                    count = DAT_1458de848;
                    foundValue = *reinterpret_cast<int*>(&pBuffer[offset + 0x10]);
                    index = count;
                }
                ++index;
            } while (index < count);
        }
    }

    return foundValue;
}
}   // namespace f4m_1401e11e0

// @f4 0x1401e1260
namespace f4m_1401e1260 {
struct Key_1401e1260 { uint64_t id; };

struct Slot_1401e1260
{
    uint64_t key;
    uint64_t pad08;
    uint32_t count;
    uint32_t pad14;
    uint64_t pad18;
};

extern bool DAT_1458de820;
extern Slot_1401e1260* DAT_1458de838;
extern uint32_t DAT_1458de848;

void FUN_140437970(Key_1401e1260* key, uint32_t count);

int FUN_1401e1260(Key_1401e1260* key, uint32_t delta, bool notify)
{
    int result = -1;
    if (DAT_1458de820)
    {
        for (uint32_t i = 0; i < DAT_1458de848; i++)
        {
            if (DAT_1458de838[i].key == key->id)
            {
                DAT_1458de838[i].count += delta;
                result = DAT_1458de838[i].count;
                i = DAT_1458de848;
                if (notify && delta)
                    FUN_140437970(key, result);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401e1260

// @f4 0x1401e1320
namespace f4m_1401e1320 {
struct Object_1401e1320 {
    uint64_t key;      
    void* unk08;       
    uint32_t counter;  
    uint32_t unk14;    
    uint64_t unk18;    
};

extern uint8_t DAT_1458de820;
extern Object_1401e1320* DAT_1458de838;
extern uint32_t DAT_1458de848;

void FUN_140437970(uint64_t* key, int counter);

int FUN_1401e1320(uint64_t* key, bool notify)
{
    int result = -1;
    if (DAT_1458de820 != 0) {
        for (uint32_t index = 0; index < DAT_1458de848; ++index) {
            if (DAT_1458de838[index].key == *key) {
                ++DAT_1458de838[index].counter;
                result = DAT_1458de838[index].counter;
                index = DAT_1458de848;
                if (notify)
                    FUN_140437970(key, result);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401e1320

// @f4 0x1401e13e0
namespace f4m_1401e13e0 {
class MiscStatManager
{
public:
    static void SendStatUpdateEvent(BSFixedString const& astrID);
};

struct MiscStatEntry
{
    BSFixedString id;
    uint8_t pad08[0x8];
    int istatValue;
    uint8_t pad14[0xC];
};

extern bool DAT_1458de820;
extern uint32_t DAT_1458de848;
extern MiscStatEntry* DAT_1458de838;

extern "C" void FUN_140437970(BSFixedString const& astrID, int istatValue);

// src: PC_PDB_2019 0x1401e13e0
void MiscStatManager::SendStatUpdateEvent(BSFixedString const& astrID)
{
    bool found = false;
    if (!DAT_1458de820)
        return;

    uint32_t count = DAT_1458de848;
    uint32_t index = 0;
    if (!count)
        return;

    MiscStatEntry* entry = DAT_1458de838;
    int istatValue;
    do {
        if (found)
            break;
        void* id = astrID.pData;
        istatValue = entry->istatValue;
        found = entry->id.pData == id;
        ++index;
        entry = (MiscStatEntry*)((uint8_t*)entry + 0x20);
    } while (index < count);

    if (!found)
        return;

    FUN_140437970(astrID, istatValue);
}
}   // namespace f4m_1401e13e0

// @f4 0x1401e1440
namespace f4m_1401e1440 {
// One misc stat.  src: reasoned name
struct MiscStat
{
    BSFixedString m_id;   // 0x00
    char pad008[8];
    int m_value;          // 0x10
    char pad014[0xc];
};

// Whether the stats were initialized.  src: PC_PDB_2019 (bMiscStatsInitialized)
extern "C" bool DAT_1458de820;

// The stat array's block.  src: PC_PDB_2019 (MiscStatsA)
extern "C" MiscStat* DAT_1458de838;

// The stat count.  src: reasoned name
extern "C" unsigned int DAT_1458de848;

// The misc stat manager.  src: PC_PDB_2019
class MiscStatManager
{
public:
    static bool QueryStat(BSFixedString const& astrID, int& val);
};

// Looks the stat up and copies its value out.
// src: PC_PDB_2019 0x1401e1440
bool MiscStatManager::QueryStat(BSFixedString const& astrID, int& val)
{
    bool found = false;
    if (DAT_1458de820)
    {
        for (unsigned int i = 0; i < DAT_1458de848; ++i)
        {
            if (found)
                break;
            int v = DAT_1458de838[i].m_value;
            found = (DAT_1458de838[i].m_id.pData == astrID.pData);
            val = v;
        }
    }
    return found;
}
}   // namespace f4m_1401e1440

// @f4 0x1401e14a0
namespace f4m_1401e14a0 {
void FUN_1401e1660(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void FUN_1401e14a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	FUN_1401e1660(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), 0);
}
}   // namespace f4m_1401e14a0

// @f4 0x1401e14d0
namespace f4m_1401e14d0 {
void FUN_1401e1660(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void FUN_1401e14d0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	FUN_1401e1660(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), 1);
}
}   // namespace f4m_1401e14d0

// @f4 0x1401e1500
namespace f4m_1401e1500 {
// src: PC_PDB_2019 0x1401e1500
// MiscStatManager::VisitStats -- walk the global misc-stat array and forward
// each entry to the visitor until it stops.

namespace MiscStatManager
{
    struct BSFixedString { void* data; };
    struct IMiscStatVisitor {
        virtual int Visit(BSFixedString const&, BSFixedString const&, unsigned int, int, bool) = 0;
    };
    void VisitStats(IMiscStatVisitor& arVisitor);
}

struct MiscStatEntry
{
    MiscStatManager::BSFixedString name;        // +0
    MiscStatManager::BSFixedString displayName; // +8
    int value;                                  // +0x10
    unsigned int type;                          // +0x14
    bool flag;                                  // +0x18
    unsigned char pad[7];
};

extern "C" {
    extern MiscStatEntry* DAT_1458de838;
    extern unsigned int DAT_1458de848;
}

void MiscStatManager::VisitStats(IMiscStatVisitor& arVisitor)
{
    unsigned int count = DAT_1458de848;
    MiscStatEntry* base = DAT_1458de838;
    MiscStatEntry* p = (count == 0) ? 0 : base;
    MiscStatEntry* end = count ? base + count : 0;
    if (p == end) return;
    char* cur = (char*)&p->value;
    do
    {
        MiscStatEntry& e = *(MiscStatEntry*)(cur - 0x10);
        if (arVisitor.Visit(e.name, e.displayName, e.type, e.value, e.flag) != 1) break;
        cur += 0x20;
    } while ((char*)(cur - 0x10) != (char*)end);
}
}   // namespace f4m_1401e1500

// @f4 0x1401e1590
namespace f4m_1401e1590 {
struct Local8;
struct Object;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

unsigned __int64 FUN_141b41fe0(unsigned __int64);
void FUN_141b10470(void*, unsigned __int64, unsigned int, unsigned int);
void FUN_141b41ed0(void*, unsigned __int64);

unsigned int FUN_1401e1590(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.u0 = 0;
	unsigned __int64 r0 = FUN_141b41fe0(auiArg1);
	FUN_141b10470(&kLocal8, r0, 0, 0);
	if (kLocal8.u0 == apThis->u10)
	{
	FUN_141b41ed0(&apThis->k8, auiArg1);
	return 0;
	}
	return 1;
}
}   // namespace f4m_1401e1590

// @f4 0x1401e1600
namespace f4m_1401e1600 {
// One entry of the global table.  src: reasoned name
struct Entry
{
    void* m_p0;          // 0x00
    char pad008[8];
    int m_i10;           // 0x10
    char pad014[0x0c];
};

// The entry array's block.  src: reasoned name
extern "C" Entry* DAT_1458de838;

// The number of live entries.  src: reasoned name
extern "C" unsigned int DAT_1458de848;

// The object being looked up.  src: reasoned name
struct Self
{
    void* m_p0;   // 0x00
};

// Finds the entry whose pointer matches and copies its value out.
// src: reasoned name
bool FUN_1401e1600(Self* self, int* a2)
{
    bool found = false;
    for (unsigned int i = 0; i < DAT_1458de848; ++i)
    {
        if (found)
            break;

        found = (DAT_1458de838[i].m_p0 == self->m_p0);
        if (found)
            *a2 = DAT_1458de838[i].m_i10;
    }
    return found;
}
}   // namespace f4m_1401e1600

// @f4 0x1401e1650
namespace f4m_1401e1650 {
extern "C" int DAT_1458de848;

// src: reasoned - reads a global dword
int FUN_1401e1650()
{
    return DAT_1458de848;
}
}   // namespace f4m_1401e1650

// @f4 0x1401e1840
namespace f4m_1401e1840 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e1840(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e1840

// @f4 0x1401e18c0
namespace f4m_1401e18c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e18c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e18c0

// @f4 0x1401e1950
namespace f4m_1401e1950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e1950(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e1950

// @f4 0x1401e19a0
namespace f4m_1401e19a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e19a0(ManagedObject* const& object)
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
}   // namespace f4m_1401e19a0

// @f4 0x1401e1a20
namespace f4m_1401e1a20 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401e1a20(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e1a20

// @f4 0x1401e1a40
namespace f4m_1401e1a40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401e1a40(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e1a40

// @f4 0x1401e1a70
namespace f4m_1401e1a70 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
private:
    const char* data;
};

namespace {
struct MiscStat {
    BSFixedString name;
    BSFixedString displayName;
    int value;
    unsigned index;
    unsigned char flags;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1401e1a70
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<MiscStat, BSTArrayHeapAllocator>::ConstructItems<const MiscStat&>(
    unsigned, unsigned, const MiscStat&);
}   // namespace f4m_1401e1a70

// @f4 0x1401e1ae0
namespace f4m_1401e1ae0 {
struct Visitor {
    virtual int Visit(void* a, void* b, uint32_t c, uint32_t d, uint8_t e);
};

struct Entry {
    uint64_t first;
    uint64_t second;
    uint32_t d;
    uint32_t c;
    uint8_t e;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

int FUN_1401e1ae0(EntryArray* arr, Visitor** holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        result = (*holder)->Visit(&it->first, &it->second, it->c, it->d, it->e);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1401e1ae0

// @f4 0x1401e1b70
namespace f4m_1401e1b70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401e1b70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401e1b70

// @f4 0x1401e1bc0
namespace f4m_1401e1bc0 {
struct BSFixedString;

void FUN_141b41d70(BSFixedString* string, const BSFixedString* other) throw();

// Interned engine string.
struct BSFixedString
{
    const char* data;

    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, &other); }
};

// Two names with two values and a flag.
struct NamedEntry
{
    BSFixedString first;   // 0x00
    BSFixedString second;  // 0x08
    uint32_t valueA;       // 0x10
    uint32_t valueB;       // 0x14
    bool flag;             // 0x18

    NamedEntry* FUN_1401e1bc0(const NamedEntry& other);
};

// Copy constructor.
NamedEntry* NamedEntry::FUN_1401e1bc0(const NamedEntry& other)
{
    this->NamedEntry::NamedEntry(other);
    return this;
}
}   // namespace f4m_1401e1bc0

// @f4 0x1401e1c10
namespace f4m_1401e1c10 {
// FUN_1401e1c10: runs FUN_141b41ca0 on itself and FUN_141b41ca0 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_1401e1c10 {
    uint64_t unk00;  // 00

    void FUN_141b41ca0();
};

struct Object_1401e1c10 {
    uint64_t unk00;  // 00
    Part_1401e1c10 part;  // 08

    void FUN_141b41ca0();
    Object_1401e1c10* FUN_1401e1c10();
};

Object_1401e1c10* Object_1401e1c10::FUN_1401e1c10()
{
    FUN_141b41ca0();
    part.FUN_141b41ca0();
    return this;
}
}   // namespace f4m_1401e1c10

// @f4 0x1401e1c30
namespace f4m_1401e1c30 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_1401e1c30(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1401e1c30

// @f4 0x1401e1cc0
namespace f4m_1401e1cc0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_1401e1cc0(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1401e1cc0

// @f4 0x1401e1d20
namespace f4m_1401e1d20 {
struct Arg1;
struct Object;
class Type2_0;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u10;
	unsigned int u14;
	unsigned char u18;
};

struct Object
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0(Arg1*, void*, unsigned int, unsigned int, unsigned char);
};



void FUN_1401e1d20(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u10;
	apThis->p0->V0(apArg1, &apArg1->k8, apArg1->u14, v0, (unsigned char)apArg1->u18);
}
}   // namespace f4m_1401e1d20

// @f4 0x1401e1d50
namespace f4m_1401e1d50 {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// A pair of interned strings.
struct StringPair
{
	BSFixedString first;   // 00
	BSFixedString second;  // 08

	StringPair* FUN_1401e1d50(unsigned int a_flags);
};

// The pair's deleting destructor: both strings are released (the second first), and with bit 0 of the flags the
// object goes back to the game's memory manager, set up first if needed.
StringPair* StringPair::FUN_1401e1d50(unsigned int a_flags)
{
	second.~BSFixedString();
	first.~BSFixedString();
	if (a_flags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_1401e1d50

// @f4 0x1401e1dc0
namespace f4m_1401e1dc0 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// BSFixedString copy constructor  // src: PDB 1.10.155
void FUN_141b41d70(BSFixedString* destination, const BSFixedString* source);

// An entry of the misc stats table.  // src: PDB 1.10.155
struct MiscStat {  // src: PDB 1.10.155
    BSFixedString strID;
    BSFixedString strDisplayName;
    int iValue;
    int eType;
    bool bShowIfZero;
};

// BSTArray<MiscStat, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct MiscStatArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation functor for the heap-backed array.  // src: PDB 1.10.155
struct HeapAllocatorFunctor {
    const unsigned char* vftable;
    MiscStatArray* allocator;

    HeapAllocatorFunctor(MiscStatArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_1401e1dc0(MiscStatArray* aArray, const MiscStat* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x20);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFF) {
        MiscStat* slot = static_cast<MiscStat*>(aArray->allocator.data) + index;
        if (slot != nullptr) {
            FUN_141b41d70(&slot->strID, &aValue->strID);
            FUN_141b41d70(&slot->strDisplayName, &aValue->strDisplayName);
            slot->iValue = aValue->iValue;
            slot->eType = aValue->eType;
            slot->bShowIfZero = aValue->bShowIfZero;
        }
    }
    return index;
}
}   // namespace f4m_1401e1dc0

// @f4 0x1401e1e80
namespace f4m_1401e1e80 {
struct Anonymous_namespace_MiscStat;  // `anonymous_namespace'::MiscStat

// BSTArray<`anonymous_namespace'::MiscStat, BSTArrayHeapAllocator>
struct Anonymous_namespace_MiscStatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_MiscStatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(`anonymous_namespace'::MiscStat) */);
}
}   // namespace f4m_1401e1e80

// @f4 0x1401e1ec0
namespace f4m_1401e1ec0 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_1401e1ec0(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1401e1ec0

// @f4 0x1401e1f40
namespace f4m_1401e1f40 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Entry_1401e1f40
{
    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
    uint64_t pad10[2];
};

struct EntryArray_1401e1f40
{
    Entry_1401e1f40* data;
};

// Destroys count entries starting at index start.
void FUN_1401e1f40(EntryArray_1401e1f40* array, uint32_t start, uint32_t count)
{
    Entry_1401e1f40* entries = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
        entries[i].~Entry_1401e1f40();
}
}   // namespace f4m_1401e1f40

// @f4 0x1401e1fd0
namespace f4m_1401e1fd0 {
class TESForm;

// Allocation policy of a Gamebryo array using malloc/free.  src: PC_PDB_2019 (class name)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo growable array with a 32-bit size.  src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    // src: PC_PDB_2019 0x1401e2210
    void Compact();
    // src: PC_PDB_2019 0x1401e2400
    void SetSize(unsigned int maxSize);

    void SetAt(unsigned int index, const T& element)
    {
        if (index >= m_uiSize) {
            m_uiSize = index + 1;
            if (element != T(0)) {
                m_uiESize++;
            }
        } else {
            if (element != T(0)) {
                if (m_pBase[index] == T(0)) {
                    m_uiESize++;
                }
            } else {
                if (m_pBase[index] != T(0)) {
                    m_uiESize--;
                }
            }
        }
        m_pBase[index] = element;
    }

    unsigned int SetAtGrow(unsigned int index, const T& element)
    {
        if (index >= m_uiMaxSize) {
            SetSize(index + m_uiGrowBy);
        }
        SetAt(index, element);
        return index;
    }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// Array of forms kept by the engine's form lists.  src: PC_PDB_2019 (class name)
class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
    void InsertFormAt(unsigned int index, TESForm* form);
};

// Inserts a form at the index, shifting the following forms up; past the end it grows the array instead.
// src: PC_PDB_2019 0x1401e1fd0
void NiFormArray::InsertFormAt(unsigned int index, TESForm* form)
{
    Compact();
    if (index > m_uiSize) {
        SetAtGrow(index, form);
    } else {
        unsigned int newSize = m_uiSize + 1;
        if (m_uiMaxSize < newSize) {
            SetSize(newSize + m_uiGrowBy);
        }
        memmove(&m_pBase[index + 1], &m_pBase[index], (m_uiSize - index) * sizeof(TESForm*));
        m_uiSize++;
        m_uiESize = m_uiSize;
        m_pBase[index] = form;
    }
}
}   // namespace f4m_1401e1fd0
