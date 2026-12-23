// src/f4staging/f4blk_141000000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>

// @f4 0x141001010
namespace f4m_141001010 {
extern uint32_t DAT_145ad7394;
extern const char DAT_142d59d30[];
extern uint32_t DAT_145ad7390;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_141001010()
{
    if ((DAT_145ad7394 & 1) == 0) {
        DAT_145ad7394 |= 1;
        DAT_145ad7390 = FUN_14108a550(DAT_142d59d30);
    }
    return DAT_145ad7390;
}
}   // namespace f4m_141001010

// @f4 0x141001070
namespace f4m_141001070 {
// src: reasoned — constant 0x30
int FUN_141001070()
{
    return 0x30;
}
}   // namespace f4m_141001070

// @f4 0x141001080
namespace f4m_141001080 {
extern "C" void* DAT_145a5cf48;
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Cls_141001080 {
    uint8_t unk00[2];
    uint8_t unk02;
};

extern "C" bool FUN_141001080(Cls_141001080* self, float* out)
{
    uint8_t idx = self->unk02;
    if (idx < 0xFF) {
        uint64_t offset = static_cast<uint64_t>(idx) << 6;
        void (*fn)(Cls_141001080*, float*) = *reinterpret_cast<void (**)(Cls_141001080*, float*)>(
            reinterpret_cast<uint8_t*>(DAT_145a5cf48) + offset + 8);
        fn(self, out);
    } else {
        out[0] = DAT_145c08da0;
        out[1] = DAT_145c08da4;
        out[2] = DAT_145c08da8;
    }
    return self->unk02 < 0xFF;
}
}   // namespace f4m_141001080

// @f4 0x1410010f0
namespace f4m_1410010f0 {
void FUN_140ffeeb0(void*, void*, void*);

void FUN_1410010f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140ffeeb0(apArg2, apArg3, apArg3);
}
}   // namespace f4m_1410010f0

// @f4 0x141001100
namespace f4m_141001100 {
struct CombatBlackboardActorSet;

struct CombatBlackboardSetMember {
	void* vtable;
	CombatBlackboardActorSet* set;
};

extern void FUN_140ffe780(void* set, void* handleRef);

// Forwards the handle to the other member's actor set.
void FUN_141001100(CombatBlackboardSetMember* self, uint64_t value, CombatBlackboardSetMember* other)
{
	uint64_t handle = value;
	uint64_t* valuePtr = &handle;
	FUN_140ffe780(&other->set, &valuePtr);
}
}   // namespace f4m_141001100

// @f4 0x141001220
namespace f4m_141001220 {
struct BGSSaveGameBuffer;
struct SaveObjectSet;

extern "C" {
void FUN_140d09c70(BGSSaveGameBuffer* aBuffer, unsigned int aValue);
void FUN_140ffe890(void* aTable, void* aFunctor);
}

// Storage of the saved set: the entry bounds sit just past the table header. // src: PDB 1.10.155
struct SaveObjectSet {
    unsigned __int64 padding0;
    unsigned int padding8;
    unsigned int countEnd;
    unsigned int countBegin;
};

struct SaveFunctor {
    BGSSaveGameBuffer*** bufferRef;
};

// CombatBlackboardMember<...>::SaveObject // src: PDB 1.10.155
void FUN_141001220(void* /*aOwner*/, BGSSaveGameBuffer* apSaveGameBuffer, SaveObjectSet* apObject)
{
    BGSSaveGameBuffer* bufferCopy = apSaveGameBuffer;
    unsigned int count = apObject ? apObject->countEnd - apObject->countBegin : 0;
    FUN_140d09c70(apSaveGameBuffer, count);

    BGSSaveGameBuffer** savedBuffer = &bufferCopy;
    SaveFunctor functor;
    functor.bufferRef = &savedBuffer;
    FUN_140ffe890(&apObject->padding8, &functor);
}
}   // namespace f4m_141001220

// @f4 0x1410012b0
namespace f4m_1410012b0 {
namespace CombatAreaHoldPosition
{
    enum HOLD_AREA
    {
        HOLD_AREA_NONE = 0
    };

    struct Area
    {
        unsigned char m_padding[0xb4];
    };
}

template <typename A, typename B>
struct BSTTuple
{
    A m_first;
    B m_second;
};

extern "C" bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                              uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void FUN_141000c60(void* array, uint32_t start, uint32_t count);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x1410012b0
template <>
bool BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>,
              BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    typedef BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> T;
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            success = true;
        }
        else
        {
            if (aiNewSize > capacity)
            {
                if (capacity == 0)
                    success = FUN_141b10ff0(this, aiNewSize, sizeof(T));
                else
                    success = FUN_141b11070(this, aiNewSize, oldSize, 0, 0, sizeof(T));
                if (success)
                {
                    const uint32_t reloadSize = size;
                    FUN_141000c60(this, reloadSize, aiNewSize - reloadSize);
                }
            }
            else if (aiNewSize >= oldSize)
            {
                FUN_141000c60(this, oldSize, aiNewSize - oldSize);
            }
        }
    }
    return CommitSize(aiNewSize, success);
}
}   // namespace f4m_1410012b0

// @f4 0x141001360
namespace f4m_141001360 {
uint64_t FUN_141b41d40(uint64_t);

extern unsigned char DAT_142d5a0a8[];

uint64_t FUN_141001360(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d5a0a8);
    FUN_141b41d40((arg1 + 8));
    return arg1;
}
}   // namespace f4m_141001360

// @f4 0x141001390
namespace f4m_141001390 {
uint64_t FUN_141b41e60(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142d5a0a8[];

uint64_t FUN_141001390(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d5a0a8);
    return FUN_141b41e60((arg1 + 8), arg2, arg3, arg4);
}
}   // namespace f4m_141001390

// @f4 0x141001430
namespace f4m_141001430 {
// The vtable.  src: reasoned name
extern "C" char DAT_1437b5038[];

// Initializes the spin lock and returns it.  src: reasoned name
extern "C" volatile BSSpinLock* FUN_141b10910(BSSpinLock* a1);

// The object.  src: reasoned name
#pragma pack(push, 4)
struct Self
{
    char pad000[0x0c];
    void* m_qC;           // 0x0c
    int m_i14;            // 0x14
    void* m_pVtable18;    // 0x18
    char pad020[8];
    void* m_q28;          // 0x28
    void* m_q30;          // 0x30
    void* m_q38;          // 0x38
    BSSpinLock m_lock40;  // 0x40
    int m_i48;            // 0x48
};
#pragma pack(pop)

// Constructs the object.
// src: reasoned name
Self* FUN_141001430(Self* self)
{
    self->m_pVtable18 = DAT_1437b5038;
    self->m_qC = NULL;
    self->m_i14 = 0;
    self->m_q28 = NULL;
    self->m_q30 = NULL;
    self->m_q38 = NULL;
    *FUN_141b10910(&self->m_lock40);
    self->m_i48 = 0;
    return self;
}
}   // namespace f4m_141001430

// @f4 0x1410015c0
namespace f4m_1410015c0 {
struct Entry_1410015c0 {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry_1410015c0* next;
};

struct Iter_1410015c0 {
    Entry_1410015c0* cur;
    Entry_1410015c0* end;

    Iter_1410015c0(Entry_1410015c0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1410015c0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1410015c0* entries;

    Iter_1410015c0 Begin() const {
        return Iter_1410015c0(entries, cap);
    }

    Entry_1410015c0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Wrap_1410015c0 {
    uint64_t pad00;
    Table_1410015c0 table;
};
struct Ctx_1410015c0 {
    void* a;
    Wrap_1410015c0* wrap;
};
extern "C" uint32_t __fastcall FUN_141001d50(Ctx_1410015c0* ctx, uint64_t key, uint32_t val);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1410015c0
void Traverse_1410015c0(void* arg0, Wrap_1410015c0* wrap) {
    Ctx_1410015c0 ctx;
    ctx.a = arg0;
    ctx.wrap = wrap;
    Iter_1410015c0 it = wrap->table.Begin();
    Entry_1410015c0* end = wrap->table.End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_141001d50(&ctx, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1410015c0

// @f4 0x141001670
namespace f4m_141001670 {
struct BGSSaveGameBuffer
{
    void* vtable;                 // +0
    char* pBuffer;                // +8
    unsigned int iBufferSize;     // +0x10
    unsigned int iBufferPosition; // +0x14
};

void FUN_140d09b30(BGSSaveGameBuffer* buffer, const char* str, unsigned int arg);
unsigned int FUN_140d09c10(BGSSaveGameBuffer* buffer);
void FUN_140d09c70(BGSSaveGameBuffer* buffer, unsigned int value);
void FUN_140d09d80(BGSSaveGameBuffer* buffer, unsigned int value, unsigned int started);
void FUN_140d0a110(BGSSaveGameBuffer* buffer, unsigned int newSize);

const char* FUN_141b41fe0(const BSFixedString* name);

struct CombatBlackboardMemberBase
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void SaveObject(BGSSaveGameBuffer* buffer, void* data) const {}
    BSFixedString name; // +8
};

struct MapEntry
{
    const CombatBlackboardMemberBase* key; // +0
    unsigned int value;                    // +8
    unsigned char reserved[4];             // +0xc
    MapEntry* pNext;                       // +0x10
};

static inline bool IsEmpty(const MapEntry* cur, const MapEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

struct CombatBlackboard
{
    unsigned char reserved0[0xc]; // +0
    unsigned int uiSize;          // +0xc
    unsigned int uiFree;          // +0x10
    unsigned char reserved1[0x14]; // +0x14
    MapEntry* pTable;             // +0x28
    unsigned char* pStackBuffer;  // +0x30
    unsigned char reserved2[0x10]; // +0x38
    unsigned int uiFlags;          // +0x48

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const; // src: PC_PDB_2019 0x141001670
};

void CombatBlackboard::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    FUN_140d09c70(apSaveGameBuffer, uiSize - uiFree);

    MapEntry* end = nullptr;
    MapEntry* pTable = this->pTable;
    MapEntry* cur = nullptr;
    MapEntry* tableEnd = nullptr;
    if (pTable != nullptr)
    {
        cur = pTable;
        tableEnd = &pTable[this->uiSize];
        while (cur < tableEnd ? cur->pNext == end : false)
            ++cur;
    }
    if (this->pTable != nullptr)
    {
        end = &pTable[this->uiSize];
    }
    while (cur != end)
    {
        if ((cur->value & 0xF0000000u) == 0)
        {
            const char* name = FUN_141b41fe0(&cur->key->name);
            FUN_140d09b30(apSaveGameBuffer, name, 0);
            unsigned int started = FUN_140d09c10(apSaveGameBuffer);
            unsigned int pos = apSaveGameBuffer->iBufferPosition;
            cur->key->SaveObject(apSaveGameBuffer, &pStackBuffer[cur->value]);
            FUN_140d09d80(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - pos, started);
        }
        else
        {
            FUN_140d09b30(apSaveGameBuffer, nullptr, 0);
            FUN_140d09c70(apSaveGameBuffer, 0);
        }
        do
            ++cur;
        while (cur < tableEnd && cur->pNext == nullptr);
    }

    unsigned int flags = uiFlags;
    unsigned int newPos = apSaveGameBuffer->iBufferPosition + 4;
    if (newPos > apSaveGameBuffer->iBufferSize)
        FUN_140d0a110(apSaveGameBuffer, newPos);
    *(unsigned int*)(&apSaveGameBuffer->pBuffer[apSaveGameBuffer->iBufferPosition]) = flags;
    apSaveGameBuffer->iBufferPosition = newPos;
}
}   // namespace f4m_141001670

// @f4 0x141001ae0
namespace f4m_141001ae0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_141001ae0 { uint64_t key; void* value; Entry_141001ae0* next; };

struct Table_141001ae0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_141001ae0* sentinel;
    uint8_t pad18[0x8];
    Entry_141001ae0* entries;

    __forceinline Entry_141001ae0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_141001ae0* result = 0;
        if (entries) {
            Entry_141001ae0* e = &entries[hash & (capacity - 1)];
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

struct Owner_141001ae0 {
    uint8_t pad0[0x8];
    Table_141001ae0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_141001ae0(Owner_141001ae0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_141001ae0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_141001ae0

// @f4 0x141001b70
namespace f4m_141001b70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    uint64_t m8;
};

struct Object2
{
    uint8_t pad0[0x8];
    uint64_t m8;
};

struct Object3
{
    uint64_t m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20;
};

unsigned char FUN_141002450(Object4*, void*, int, Object3*, void*, void*);
void FUN_141003390(Object4*);
void FUN_141b10830(void*, uint64_t, int);

void FUN_141001b70(Object2* apArg1, Object* apArg2)
{
    int tmp;
    char tmp2;
    Object3* sub = (Object3*)&apArg2->m8;
    Object4* sub2 = (Object4*)&apArg1->m8;
    FUN_141b10830(&tmp, sub->m0, 0);
    int value3 = tmp;
    if ((FUN_141002450(sub2, sub2->m20, tmp, sub, &apArg2, &tmp2)) == 0)
    {
        do
        {
            FUN_141003390(sub2);
        } while (0 == (FUN_141002450(sub2, sub2->m20, value3, sub, &apArg2, &tmp2)));
    }
}
}   // namespace f4m_141001b70

// @f4 0x141001c10
namespace f4m_141001c10 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_141001c10 { uint32_t key; void* value; Entry_141001c10* next; };

struct Table_141001c10 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_141001c10* sentinel;
    uint8_t pad18[0x8];
    Entry_141001c10* entries;

    __forceinline Entry_141001c10* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_141001c10* result = 0;
        if (entries) {
            Entry_141001c10* e = &entries[hash & (capacity - 1)];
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

struct Owner_141001c10 {
    uint8_t pad0[0x38];
    Table_141001c10 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_141001c10(Owner_141001c10* table, uint32_t key)
{
    void* value = 0;
    Entry_141001c10* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_141001c10

// @f4 0x141001c90
namespace f4m_141001c90 {
// src: PDB 1.10.155
class CombatBlackboardFlag
{
public:
    char Name[8];
    unsigned int uiFlag;
};

class FlagScatterTable
{
public:
    char pad[0x20];
    void* pTable;
};

class CombatBlackboardManager  // src: PDB 1.10.155
{
public:
    char pad[0x38];
    FlagScatterTable FlagMap;

    void AddFlag(const CombatBlackboardFlag* apFlag);
};

class NoOpPreviousValueFunctor
{
};

void __cdecl FUN_141b107a0(int* crcOut, int key, int zero);
bool __cdecl FUN_1410022e0(FlagScatterTable* table, void* buckets, unsigned int hash, unsigned int* key, const CombatBlackboardFlag** value, NoOpPreviousValueFunctor* previous);
void __cdecl FUN_141003280(FlagScatterTable* table);

void CombatBlackboardManager::AddFlag(const CombatBlackboardFlag* apFlag)  // src: PC_PDB_2019 0x141001c90
{
    FlagScatterTable* table = &FlagMap;
    unsigned int aKey = apFlag->uiFlag;
    int aiCRC;
    FUN_141b107a0(&aiCRC, aKey, 0);
    unsigned int hash = aiCRC;
    NoOpPreviousValueFunctor previous;
    while (!FUN_1410022e0(table, table->pTable, hash, &aKey, &apFlag, &previous))
    {
        FUN_141003280(table);
    }
}
}   // namespace f4m_141001c90

// @f4 0x141001d50
namespace f4m_141001d50 {
// FUN_141001d50: copies one blackboard member's value from a source blackboard into this one, giving the member a
// slot in the destination's buffer first if it has none.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

// One value kept on a combat blackboard; it knows its size and how to copy itself.
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual unsigned int GetSize() const;                                       // 08
    virtual void CopyConstruct(void* apDest, const void* apSource) const;       // 10
    virtual void V18();
    virtual void V20();
    virtual void Copy(void* apDest, const void* apSource) const;                // 28
};

class CombatBehaviorStack
{
public:
    void CheckBuffer(unsigned int auiSize);

    // Reserves room for a value at the end of the buffer and returns its offset.
    unsigned int Allocate(unsigned int auiSize)
    {
        const unsigned int uiNewSize = ((auiSize + 3) & ~3u) + uiSize;
        CheckBuffer(uiNewSize);
        const unsigned int uiOffset = uiSize;
        uiSize = uiNewSize;
        return uiOffset;
    }

    char* pBuffer;              // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiSize;        // 0c
};

class CombatBlackboard
{
public:
    BSTHashMap<const CombatBlackboardMemberBase*, unsigned int> MemberOffsets;   // 00
    CombatBehaviorStack Buffer;                                                 // 30
};

// Copies the members of one blackboard into another.
struct CopyBlackboardMemberFunctor
{
    BSContainer::ForEachResult FUN_141001d50(const CombatBlackboardMemberBase* apMember, unsigned int auiSourceOffset);

    CombatBlackboard* pDest;    // 00
    CombatBlackboard* pSource;  // 08
};

BSContainer::ForEachResult CopyBlackboardMemberFunctor::FUN_141001d50(const CombatBlackboardMemberBase* apMember, unsigned int auiSourceOffset)
{
    unsigned int uiOffset;
    if (pDest->MemberOffsets.GetValue(apMember, uiOffset))
    {
        apMember->Copy(pDest->Buffer.pBuffer + uiOffset, pSource->Buffer.pBuffer + auiSourceOffset);
    }
    else
    {
        uiOffset = pDest->Buffer.Allocate(apMember->GetSize());
        apMember->CopyConstruct(pDest->Buffer.pBuffer + uiOffset, pSource->Buffer.pBuffer + auiSourceOffset);
        pDest->MemberOffsets.SetAt(apMember, uiOffset);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141001d50

// @f4 0x141001f10
namespace f4m_141001f10 {
struct FixedString
{
    const char* text;
};

struct SaveBuffer
{
    void* context;
    char* bytes;
    uint32_t capacity;
    uint32_t position;
};

struct StateArena
{
    std::aligned_storage<0x30, 8>::type arenaState;
    const char* data;
};

struct StateOffset
{
    uint32_t value;
};

struct Procedure;
struct ProcedureDispatch
{
    void (*operations[6])();
    void (*saveState)(Procedure* procedure, SaveBuffer* buffer, const void* state);
};

struct Procedure
{
    const ProcedureDispatch* dispatch;
    FixedString name;
};

struct ProcedureSaveContext
{
    const StateArena* arena;
    SaveBuffer* const* writer;
};

const char* FUN_141b41fe0(const FixedString* value);
void FUN_140d09b30(SaveBuffer* writer, const char* text, bool force);
uint32_t FUN_140d09c10(SaveBuffer* writer);
void FUN_140d09d80(SaveBuffer* writer, uint32_t length, uint32_t sizePosition);
void FUN_140d09c70(SaveBuffer* writer, uint32_t value);

int FUN_141001f10(ProcedureSaveContext* context, Procedure* const& procedure, const StateOffset& offset)
{
    const uint32_t offsetFlags = 0xf0000000;
    if (!(offset.value & offsetFlags))
    {
        FUN_140d09b30(*context->writer, FUN_141b41fe0(&procedure->name), false);
        const uint32_t sizePosition = FUN_140d09c10(*context->writer);
        SaveBuffer* writer = *context->writer;
        const uint32_t previousPosition = writer->position;
        procedure->dispatch->saveState(procedure, writer, context->arena->data + offset.value);
        writer = *context->writer;
        FUN_140d09d80(writer, writer->position - previousPosition, sizePosition);
    }
    else
    {
        FUN_140d09b30(*context->writer, 0, false);
        FUN_140d09c70(*context->writer, 0);
    }
    return 1;
}
}   // namespace f4m_141001f10
