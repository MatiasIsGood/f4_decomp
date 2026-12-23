// src/f4staging/f4blk_140cd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140cde0b0
namespace f4m_140cde0b0 {
extern "C" {
    void* FUN_140152c90(int32_t param_ecx, int32_t param_edx);
    void FUN_140cddf70(void* param_rcx, void* param_rdx);
}

void FUN_140cde0b0(void* param_rcx, int32_t param_edx) {
    void* result = FUN_140152c90(param_edx, param_edx);
    FUN_140cddf70(param_rcx, result);
}
}   // namespace f4m_140cde0b0

// @f4 0x140cde0e0
namespace f4m_140cde0e0 {
extern void* DAT_1458cf080;

void FUN_14010ec30(void* context);
bool FUN_1403f4db0(void* object);
bool FUN_1403f4dc0(void* object);
bool FUN_140153cc0(void* object);
void FUN_1403f4e00(void* object, int flags);
void FUN_1403b6420(void* field, void* object);
void* FUN_140411410(void* object, uint32_t* result);
void* FUN_140d241c0(void* value);

struct ArgObject_140cde0e0 {
    virtual void* unk00(int flags);
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
    virtual void* unka0();
    virtual void* unka8();
    virtual void* unkb0();
    virtual void* unkb8();
    virtual void* unkc0();
    virtual void* unkc8();
    virtual void* unkd0();
    virtual void* unkd8();
    virtual void* unke0();
    virtual void* unke8();
    virtual void* unkf0();
    virtual void* unkf8();
    virtual void* unk100();
    virtual void* unk108();
    virtual void* unk110();
    virtual void* unk118();
    virtual void* unk120();
    virtual void* unk128();
    virtual void* unk130();
    virtual void* unk138();
    virtual void* unk140();
    virtual void* unk148();
    virtual void* unk150();
    virtual void* unk158();
    virtual void* unk160();
    virtual void* unk168();
    virtual void* unk170();
    virtual void* unk178();
    virtual void* unk180();
    virtual void* unk188();
    virtual void* unk190();
    virtual void* unk198();
};

struct SubObject_140cde0e0 {
    uint8_t unk00[0xb8];             
    void* unkB8;                     
};

void* FUN_140cde0e0(void* unused, ArgObject_140cde0e0* arg)
{
    FUN_14010ec30(DAT_1458cf080);

    SubObject_140cde0e0* sub = (SubObject_140cde0e0*)arg->unk198();

    if (sub != 0) {
        if (FUN_1403f4db0(sub) && (FUN_1403f4dc0(sub) || FUN_140153cc0(sub)))
            FUN_1403f4e00(sub, 0);

        if (sub->unkB8)
            FUN_1403b6420(sub->unkB8, sub);

        uint32_t result;
        return FUN_140d241c0(FUN_140411410(sub, &result));
    }

    return arg->unk00(1);
}
}   // namespace f4m_140cde0e0

// @f4 0x140cde190
namespace f4m_140cde190 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

void SaveGameWarning(const char* apFormat, ...);

extern const char DAT_142d36f90[];

class BGSSaveLoadGame {
public:
    void AddChangedFormID(unsigned int aiOldFormID, unsigned int aiNewFormID);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ChangedFormIDMap;
};

// src: PC_PDB_2019 0x140cde190
void BGSSaveLoadGame::AddChangedFormID(unsigned int aiOldFormID, unsigned int aiNewFormID)
{
    unsigned int ipreviousID;
    if (ChangedFormIDMap.GetAt(aiOldFormID, ipreviousID))
        SaveGameWarning(DAT_142d36f90, aiNewFormID, aiOldFormID, ipreviousID);
    ChangedFormIDMap.SetAt(aiOldFormID, aiNewFormID);
}
}   // namespace f4m_140cde190

// @f4 0x140cde2a0
namespace f4m_140cde2a0 {
struct Object;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x178];
	HashTable0 k178;
};
#pragma pack(pop)



unsigned int FUN_140cde2a0(Object* apThis, unsigned int auiArg1)
{
	unsigned int hv0;
	bool r0 = Get(apThis->k178, (unsigned int)auiArg1, hv0);
	if (r0)
	{
	return hv0;
	}
	return 0;
}
}   // namespace f4m_140cde2a0

// @f4 0x140cde330
namespace f4m_140cde330 {
// src: PC_PDB_2019 0x140cde330
// BGSSaveLoadGame::HasLoadFormBuffer: whether a load-form buffer is queued for the form ID.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : (T*)this->data; }
    T* end() const { return !size ? 0 : (T*)this->data + size; }
};
struct BGSLoadFormData
{
    unsigned int iFormID;
};

class BGSSaveLoadGame
{
public:
    bool HasLoadFormBuffer(unsigned int aiFormID) const;

    char pad000[0x338];
    BSTArray<BGSLoadFormData*, BSTArrayHeapAllocator> FormDataArray;
};

bool BGSSaveLoadGame::HasLoadFormBuffer(unsigned int aiFormID) const
{
    for (BGSLoadFormData* pData : FormDataArray)
    {
        if (pData && pData->iFormID == aiFormID)
            return true;
    }
    return false;
}
}   // namespace f4m_140cde330

// @f4 0x140cde380
namespace f4m_140cde380 {
// FUN_140cde380: passes the call on to the object held at +0x350.
// src: reasoned (name unknown)
struct Inner_140cde380 {
    uint64_t unk00;  // 00

    void FUN_140cd80c0();
};

struct Object_140cde380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    Inner_140cde380* inner;  // 350

    void FUN_140cde380();
};

void Object_140cde380::FUN_140cde380()
{
    inner->FUN_140cd80c0();
}
}   // namespace f4m_140cde380

// @f4 0x140cde3a0
namespace f4m_140cde3a0 {
char* FUN_140cd8360(char*, uint64_t*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140cde3a0(char* arg0, uint32_t arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x350));
    char* result2 = FUN_140cd8360(value1, &out1, arg1);
    char* value3 = *reinterpret_cast<char**>(result2);
    bool value4 = value3 != 0;
    return value4;
}
}   // namespace f4m_140cde3a0

// @f4 0x140cde3d0
namespace f4m_140cde3d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x320];
    unsigned char m8; // +0x8
};

void FUN_140ce9c70(void*);

void FUN_140cde3d0(Object* apArg1)
{
    FUN_140ce9c70(&apArg1->m8);
}
}   // namespace f4m_140cde3d0

// @f4 0x140cde3f0
namespace f4m_140cde3f0 {
void FUN_140cde3f0(void* self)
{
}
}   // namespace f4m_140cde3f0

// @f4 0x140cde400
namespace f4m_140cde400 {
// Does nothing (an empty override or callback).
void FUN_140cde400()
{
}
}   // namespace f4m_140cde400

// @f4 0x140cde410
namespace f4m_140cde410 {
// Resolves a form id through the two-level table.  src: reasoned name
void FUN_140131fa0(void* entry, uint32_t* value);

// Two-level lookup table keyed by form id.  src: reasoned name
struct FormTable {
    void** direct;          // +0: indexed by the top byte
    char pad008[8];
    uint32_t directCount;   // +0x10
    char pad014[4];
    void** indirect;        // +0x18: indexed by bits 12..23
    char pad020[8];
    uint32_t indirectCount; // +0x28
};

// Looks a form id up and resolves the stored entry.  src: reasoned name
uint32_t FUN_140cde410(FormTable* self, uint32_t key)
{
    uint32_t result = 0;
    uint32_t high = key >> 24;
    void* entry;

    if (high == 0xfe) {
        uint32_t index = (key >> 12) & 0xfff;
        if (index >= self->indirectCount)
            goto fail;
        entry = self->indirect[index];
    } else {
        if (high >= self->directCount)
            goto fail;
        entry = self->direct[high];
    }

    if (!entry)
        goto fail;

    result = key;
    FUN_140131fa0(entry, &result);
    return result;

fail:
    return 0;
}
}   // namespace f4m_140cde410

// @f4 0x140cde480
namespace f4m_140cde480 {
// movzx eax, byte ptr [rcx + 0x364]. // src: reasoned name

unsigned char FUN_140cde480(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x364);
}
}   // namespace f4m_140cde480

// @f4 0x140cde490
namespace f4m_140cde490 {
struct Object;

struct Object
{
    uint8_t pad0[0x228];
    unsigned char m228; // +0x228
};

void FUN_140d07d30(void*);

void FUN_140cde490(Object* apArg1)
{
    FUN_140d07d30(&apArg1->m228);
}
}   // namespace f4m_140cde490

// @f4 0x140cde4b0
namespace f4m_140cde4b0 {
char* FUN_140411410(char*, uint64_t*);
void FUN_14021f080(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cde4b0(char* arg0, char* arg1)
{
    uint64_t out1;
    char* result1 = FUN_140411410(arg1, &out1);
    FUN_14021f080((arg0 + 0xC8), result1);
}
}   // namespace f4m_140cde4b0
