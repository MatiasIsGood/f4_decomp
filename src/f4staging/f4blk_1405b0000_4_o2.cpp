// src/f4staging/f4blk_1405b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <new>
#include <type_traits>
#include <stddef.h>

// @f4 0x1405b40b0
namespace f4m_1405b40b0 {
uint64_t FUN_1401b2e10(uint64_t);
class DispatchInterface1405b40b0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1405b40b0(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_1401b2e10((arg1 + 0x298));
    if (callResult1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x120);
        return reinterpret_cast<DispatchInterface1405b40b0_2e*>(arg1 + 0x120)->Invoke();
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1);
    if (value2 != 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface1405b40b0_2e*>(arg1 + 0x120)->Invoke();
}
}   // namespace f4m_1405b40b0

// @f4 0x1405b40f0
namespace f4m_1405b40f0 {
extern unsigned char DAT_143715828[];
__int64 FUN_1400030d0(int);
void FUN_1405c7220(__int64, __int64);
unsigned char FUN_1405c9a50(__int64, __int64, int, __int64, __int64, __int64);
void FUN_1405d1450(__int64);
__int64 FUN_140604da0(__int64, int);
__int64 FUN_140606590(__int64);
void FUN_141b107a0(__int64, int, int);

unsigned char FUN_1405b40f0(__int64 a0, int a1, float a2)
{
    struct { __int64 q[5]; } lframe;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v_lh0;
    __int64 v1011;
    __int64 v1020;
    unsigned int v1021;
    __int64 v1026;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1053;
    unsigned int v1054;
    __int64 v1059;
    __int64 v1068;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    unsigned int v1072;
    unsigned int v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    __int64 v1094;
    unsigned char v1099;
    __int64 v1108;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    __int64 v1125;
    unsigned int v1126;
    __int64 v1127;
    unsigned char v1132;
    unsigned int v1141;
    __int64 v_lh3;
    a2 = (float)((float)(a2));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 440));
    v1006 = (unsigned int)((unsigned int)(a1));
    v_lh0 = (unsigned char)((unsigned char)0);
    if (v1005 != (__int64)0) {
        v1011 = (__int64)FUN_140606590((__int64)(v1005));
        if (v1011 != (__int64)0) {
            v1020 = (__int64)(*(__int64*)((char*)(v1004) + 440));
            v1021 = (unsigned int)(v1006);
            v1026 = (__int64)FUN_140604da0((__int64)(v1020), (int)((int)(v1021)));
            v1035 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1026);
            if (v1035 != (__int64)0) {
                v1036 = (__int64)((__int64)&lframe + (__int64)8);
                v1037 = (__int64)((__int64)&lframe + (__int64)16);
                v1038 = (__int64)(v1035 + (__int64)8);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1036);
                v1039 = (__int64)((__int64)&v_lh0);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1004);
                *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1039);
                FUN_1405c7220((__int64)(v1038), (__int64)(v1037));
            }
            v1053 = (unsigned int)(v_lh0);
            if ((unsigned char)(v1053) == (unsigned char)0) {
                return (unsigned char)(v1053 & 0xff);
            }
            if ((__int64)*(__int64*)((char*)(v1004) + 760) == (__int64)0) {
                v1054 = (unsigned int)((int)48);
                v1059 = (__int64)FUN_1400030d0((int)((int)(v1054)));
                v1068 = (unsigned int)((unsigned int)0);
                if (v1059 != (__int64)0) {
                    v1069 = (__int64)((__int64)DAT_143715828);
                    *(__int64*)((char*)(v1059) + 12) = (__int64)(v1068);
                    *(int*)((char*)(v1059) + 20) = (int)((unsigned int)(v1068));
                    *(__int64*)((char*)(v1059) + 24) = (__int64)(v1069);
                    *(__int64*)((char*)(v1059) + 40) = (__int64)(v1068);
                } else {
                    v1059 = (__int64)(v1068);
                }
                *(__int64*)((char*)(v1004) + 760) = (__int64)(v1059);
            }
            v1070 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            v1071 = (__int64)((__int64)&lframe);
            v1072 = (unsigned int)((unsigned int)0);
            v1073 = (unsigned int)(v1006);
            v1074 = (__int64)(v1070 + (__int64)8);
            FUN_141b107a0((__int64)(v1071), (int)((int)(v1073)), (int)((int)(v1072)));
            v1088 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1089 = (__int64)(*(__int64*)((char*)(v1074) + 32));
            v1090 = (__int64)((__int64)&v_lh3);
            v1091 = (__int64)((__int64)&a1);
            v1092 = (unsigned int)(v1088);
            v1093 = (__int64)((__int64)&a2);
            v1094 = (__int64)(v1074);
            v1099 = (unsigned char)FUN_1405c9a50((__int64)(v1094), (__int64)(v1089), (int)((int)(v1092)), (__int64)(v1091), (__int64)(v1093), (__int64)(v1090));
            if (v1099 == (unsigned char)0) {
                do {
                    v1108 = (__int64)(v1074);
                    FUN_1405d1450((__int64)(v1108));
                    v1122 = (__int64)(*(__int64*)((char*)(v1074) + 32));
                    v1123 = (__int64)((__int64)&v_lh3);
                    v1124 = (__int64)((__int64)&a2);
                    v1125 = (__int64)((__int64)&a1);
                    v1126 = (unsigned int)(v1088);
                    v1127 = (__int64)(v1074);
                    v1132 = (unsigned char)FUN_1405c9a50((__int64)(v1127), (__int64)(v1122), (int)((int)(v1126)), (__int64)(v1125), (__int64)(v1124), (__int64)(v1123));
                } while (v1132 == (unsigned char)0);
            }
        }
        v1141 = (unsigned int)(v_lh0);
        return (unsigned char)(v1141);
    }
    v1053 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1053);
}
}   // namespace f4m_1405b40f0

// @f4 0x1405b4270
namespace f4m_1405b4270 {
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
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

enum SEX {
    SEX_MALE,
    SEX_FEMALE
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        iterator(const iterator& o) : item(o.item) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }
        T* operator->() const { return item; }
        operator T*() const { return item; }

        T* item;
    };

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
    bool IsEmpty() const { return size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class BGSCharacterMorph {
public:
    struct Preset {
        uint64_t Name;
        uint64_t cMorph;
        void* pTextureSet;
        uint8_t cFlags;
        unsigned int uiID;

        unsigned int GetID() const { return uiID; }
    };
    struct Group {
        uint64_t Name;
        BSTArray<Preset, BSTArrayHeapAllocator> Presets;
    };
};

class TESRace {
public:
    BGSCharacterMorph::Group* GetMorphGroup(SEX aeSex, const BSFixedString& arcGroupName, bool abCreate);
};

class TESActorBase {
public:
    SEX GetSex() const;
};

class TESNPC : public TESActorBase {
public:

    BGSCharacterMorph::Preset* GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const;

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
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    TESRace* pFormRace;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pMorphMap;
};

// src: PC_PDB_2019 0x1405b4270
BGSCharacterMorph::Preset* TESNPC::GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const
{
    BGSCharacterMorph::Preset* ppreset = 0;
    TESRace* prace = pFormRace;
    if (prace) {
        BGSCharacterMorph::Group* pgroup = prace->GetMorphGroup(GetSex(), arcGroupName, false);
        if (pgroup) {
            if (pMorphMap) {
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iter = pgroup->Presets.begin();
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iterEnd = pgroup->Presets.end();
                for (; iter != iterEnd; ++iter) {
                    float fvalue;
                    if (pMorphMap->GetAt(iter->GetID(), fvalue) && fvalue > 0.0f) {
                        ppreset = &*iter;
                        break;
                    }
                }
            }
            if (abUseDefaultIfNone && !ppreset && !pgroup->Presets.IsEmpty())
                ppreset = &pgroup->Presets[0];
        }
    }
    return ppreset;
}
}   // namespace f4m_1405b4270

// @f4 0x1405b43e0
namespace f4m_1405b43e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1405cc030(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1405b43e0(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[95]);
    if (ptr != nullptr) {
        FUN_1405cc030(ptr + 8);
        HeapFree(ptr);
        self[95] = nullptr;
        return;
    }
    self[95] = nullptr;
}
}   // namespace f4m_1405b43e0

// @f4 0x1405b4470
namespace f4m_1405b4470 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Bucket_1405b4470
{
    uint32_t key;                          
    float value;                           
    Bucket_1405b4470* next;                
};

struct Table_1405b4470
{
    uint64_t unk00;                        
    uint32_t unk08;                        
    uint32_t mask;                         
    uint64_t unk10;                        
    Bucket_1405b4470* end;                 
    uint64_t unk20;                        
    Bucket_1405b4470* buckets;             
};

struct Object_1405b4470
{
    uint64_t unk00;                        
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
    uint64_t unk88;                        
    uint64_t unk90;                        
    uint64_t unk98;                        
    uint64_t unka0;                        
    uint64_t unka8;                        
    uint64_t unkb0;                        
    uint64_t unkb8;                        
    uint64_t unkc0;                        
    uint64_t unkc8;                        
    uint64_t unkd0;                        
    uint64_t unkd8;                        
    uint64_t unke0;                        
    uint64_t unke8;                        
    uint64_t unkf0;                        
    uint64_t unkf8;                        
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
    uint64_t unk178;                       
    uint64_t unk180;                       
    uint64_t unk188;                       
    uint64_t unk190;                       
    uint64_t unk198;                       
    uint64_t unk1a0;                       
    uint64_t unk1a8;                       
    uint64_t unk1b0;                       
    uint64_t unk1b8;                       
    uint64_t unk1c0;                       
    uint64_t unk1c8;                       
    uint64_t unk1d0;                       
    uint64_t unk1d8;                       
    uint64_t unk1e0;                       
    uint64_t unk1e8;                       
    uint64_t unk1f0;                       
    uint64_t unk1f8;                       
    uint64_t unk200;                       
    uint64_t unk208;                       
    uint64_t unk210;                       
    uint64_t unk218;                       
    uint64_t unk220;                       
    uint64_t unk228;                       
    uint64_t unk230;                       
    uint64_t unk238;                       
    uint64_t unk240;                       
    uint64_t unk248;                       
    uint64_t unk250;                       
    uint64_t unk258;                       
    uint64_t unk260;                       
    uint64_t unk268;                       
    uint64_t unk270;                       
    uint64_t unk278;                       
    uint64_t unk280;                       
    uint64_t unk288;                       
    uint64_t unk290;                       
    uint64_t unk298;                       
    uint64_t unk2a0;                       
    uint64_t unk2a8;                       
    uint64_t unk2b0;                       
    uint64_t unk2b8;                       
    uint64_t unk2c0;                       
    uint64_t unk2c8;                       
    uint64_t unk2d0;                       
    uint64_t unk2d8;                       
    uint64_t unk2e0;                       
    uint64_t unk2e8;                       
    uint64_t unk2f0;                       
    Table_1405b4470* table;                
};

float FUN_1405b4470(Object_1405b4470* object, uint32_t key)
{
    Table_1405b4470* table = object->table;
    if (table == nullptr)
        return 0.0f;

    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Bucket_1405b4470* buckets = table->buckets;
    if (buckets == nullptr)
        return 0.0f;

    Bucket_1405b4470* found = nullptr;
    Bucket_1405b4470* bucket = &buckets[hash & (table->mask - 1)];
    if (bucket != nullptr && bucket->next != nullptr)
    {
        do
        {
            if (bucket->key == key)
            {
                found = bucket;
                break;
            }
            bucket = bucket->next;
        } while (bucket != nullptr && bucket != table->end);
    }

    uintptr_t foundBits = (uintptr_t)found;
    if (foundBits != 0)
        return reinterpret_cast<Bucket_1405b4470*>(foundBits)->value;
    return 0.0f;
}
}   // namespace f4m_1405b4470

// @f4 0x1405b4790
namespace f4m_1405b4790 {
extern unsigned char DAT_145c08da0[];
extern unsigned char DAT_145c08da4[];
extern unsigned char DAT_145c08da8[];
__declspec(noalias) void FUN_1402a2c30(__int64, __int64);
unsigned char FUN_1405cf910(__int64, __int64);
__int64 FUN_140604930(__int64, int);

void FUN_1405b4790(__int64 a0, int a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned char v1014;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1039;
    float v1043;
    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    float v1051;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 736));
    v1006 = (__int64)((__int64)(a2));
    v1007 = (unsigned int)((unsigned int)(a1));
    if (v1005 != (__int64)0) {
        v1008 = (__int64)((__int64)&a1);
        v1009 = (__int64)(v1005 + (__int64)8);
        v1014 = (unsigned char)FUN_1405cf910((__int64)(v1009), (__int64)(v1008));
        if (v1014 != (unsigned char)0) goto L1405b4873;
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 440));
    if (v1023 != (__int64)0) {
        v1024 = (unsigned int)(v1007);
        v1029 = (__int64)FUN_140604930((__int64)(v1023), (int)((int)(v1024)));
        if (v1029 != (__int64)0) {
            v1038 = (__int64)(v1029);
            v1039 = (__int64)(v1006);
            FUN_1402a2c30((__int64)(v1039), (__int64)(v1038));
            return;
        }
    }
    v1043 = (float)((float)(*(float*)DAT_145c08da0));
    *(float*)((char*)(v1006)) = (float)(v1043);
    v1044 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1006) + 4) = (float)(v1044);
    v1045 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1006) + 8) = (float)(v1045);
    v1046 = (float)((float)(*(float*)DAT_145c08da0));
    *(float*)((char*)(v1006) + 12) = (float)(v1046);
    v1047 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1006) + 16) = (float)(v1047);
    v1048 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1006) + 20) = (float)(v1048);
    v1049 = (float)((float)(*(float*)DAT_145c08da0));
    *(float*)((char*)(v1006) + 24) = (float)(v1049);
    v1050 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1006) + 28) = (float)(v1050);
    v1051 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1006) + 32) = (float)(v1051);
    L1405b4873:;
    return;
}
}   // namespace f4m_1405b4790

// @f4 0x1405b4890
namespace f4m_1405b4890 {
namespace BGSCharacterMorph {
    // src: PC_PDB_2019 0x1405b4890
    struct Transform {
        NiPoint3 kPosition;
        NiPoint3 kRotation;
        NiPoint3 kScale;

        bool operator==(const Transform& other) const;
    };

    // src: PC_PDB_2019 0x140604930
    class FacialBoneRegion {
    public:
        Transform defaultTransform; // src: reasoned from the comparison with the race default
    };
}

// src: PC_PDB_2019 0x140604930
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int regionID) const;
};

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    friend class TESNPC;
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x1405c9bc0
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

typedef BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>
    FacialBoneRegionEntry;
extern FacialBoneRegionEntry DAT_143715824;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Entry Entry;

    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_143715824), entries(0)
    {
    }

    unsigned int Size() const { return capacity - freeCount; }

    __forceinline void SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value, typename Traits::KeyType hashKey)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = Traits::Hash::Hash(hashKey);
        while (!this->SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    std::aligned_storage<8, 8>::type allocatorStorage;
    Entry* entries;

protected:
    ~BSTScatterTableBase();

private:
    friend class TESNPC;
    void Rehash();
};

// src: PC_PDB_2019 0x1405b4890
template <class Key, class Value>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>>, 8>> {
};

template <class Key, class Value, class ScatterTable = BSTDefaultScatterTable<Key, Value>>
class BSTHashMap {
public:
    bool Empty() const { return table.Size() == 0; }

    std::aligned_storage<8, 8>::type mapStorage;
    ScatterTable table;
};

// src: PC_PDB_2019 0x1405b4890
class TESNPC {
public:
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform);

private:
    std::aligned_storage<432, 8>::type actorBaseStorage;
    const void* raceFormVtable;
    TESRace* pRace; // src: PC_PDB_2019 0x140164ce0
    std::aligned_storage<56, 8>::type overridePackCollectionStorage;
    std::aligned_storage<16, 8>::type forcedLocRefTypeStorage;
    std::aligned_storage<16, 8>::type nativeTerminalFormStorage;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSinkStorage;
    std::aligned_storage<24, 8>::type attachParentsStorage;
    std::aligned_storage<8, 8>::type npcDataStorage;
    class TESClass* pCl;
    struct HeadRelatedData* pHeadRelatedData;
    class BGSListForm* pGiftFilter;
    class TESCombatStyle* pCombatStyle;
    unsigned int iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    union {
        TESNPC* pSoundCreature;
        struct CreatureSounds* pCreatureSounds;
    };
    const char* ShortName;
    class TESObjectARMO* pFarSkin;
    class TESFurniture* pPowerArmorFurn;
    class BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    class BGSListForm* pDefaultPackList;
    class TESFaction* pCrimeFaction;
    class BGSHeadPart** pHeadPartsA;
    class MorphRegionSliderArray* pMorphRegionSliderValuesA;
    typedef BSTHashMap<unsigned int, BGSCharacterMorph::Transform> FacialBoneRegionMap;
    FacialBoneRegionMap* pFacialBoneRegionSliderValues;
};

// src: PC_PDB_2019 0x1405b4890
void TESNPC::SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform)
{
    const unsigned int regionID = auiRegionID;
    if (!pRace)
        return;
    BGSCharacterMorph::FacialBoneRegion* region = pRace->GetFacialBoneRegion(regionID);
    if (!region)
        return;

    typedef BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Transform> Table;
    typedef BSTScatterTableDefaultHashPolicy<unsigned int> HashPolicy;
    typedef Table::Entry Entry;
    if (arTransform == region->defaultTransform) {
        FacialBoneRegionMap* overrides = pFacialBoneRegionSliderValues;
        if (!overrides)
            return;

        Table& table = overrides->table;
        const unsigned int hash = HashPolicy::Hash(regionID);
        Entry* entries = table.entries;
        if (entries) {
            Entry* entry = &entries[(table.capacity - 1) & hash];
            if (entry->next) {
                Entry* previous = 0;
                do {
                    if (entry->key == regionID) {
                        Entry* next = entry->next;
                        Entry* sentinel = table.sentinel;
                        if (next == sentinel) {
                            if (previous)
                                previous->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++table.freeCount;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
            }
        }

        if (pFacialBoneRegionSliderValues->Empty()) {
            overrides = pFacialBoneRegionSliderValues;
            if (overrides) {
                overrides->~FacialBoneRegionMap();
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(overrides, false);
            }
            pFacialBoneRegionSliderValues = 0;
        }
        return;
    }

    if (!pFacialBoneRegionSliderValues) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* memory = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(FacialBoneRegionMap), 0, false);
        pFacialBoneRegionSliderValues = memory ? new (memory) FacialBoneRegionMap : 0;
    }

    Table& table = pFacialBoneRegionSliderValues->table;
    table.SetAtImpl(auiRegionID, arTransform, regionID);
}
}   // namespace f4m_1405b4890

// @f4 0x1405b4ad0
namespace f4m_1405b4ad0 {
struct Pt3_1405b4ad0 {
    float x, y, z;
    Pt3_1405b4ad0() {}
    Pt3_1405b4ad0(const Pt3_1405b4ad0& o) : x(o.x), y(o.y), z(o.z) {}
    Pt3_1405b4ad0& operator=(const Pt3_1405b4ad0& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

extern Pt3_1405b4ad0 DAT_145c08da0;

struct MorphXform_1405b4ad0 {
    Pt3_1405b4ad0 pos;
    Pt3_1405b4ad0 rot;
    Pt3_1405b4ad0 scale;

    MorphXform_1405b4ad0() : pos(DAT_145c08da0), rot(DAT_145c08da0), scale(DAT_145c08da0) {}
};

struct MorphMap_1405b4ad0 {
    uint64_t unk00;
    uint8_t mapData[8]; // +0x08
};

struct NPC_1405b4ad0 {
    uint8_t pad000[0x1B8];
    void* race;                  // +0x1B8
    uint8_t pad1C0[0x120];
    MorphMap_1405b4ad0* morphs;  // +0x2E0

    void CalcFacialBoneTransform(MorphXform_1405b4ad0& outXform, const void* boneName) const;
};

struct Capture_1405b4ad0 {
    void** race;
    MorphXform_1405b4ad0* localXform;
    const void* boneName;
    float* weight;
    int32_t* count;
    MorphXform_1405b4ad0* outXform;
};

float FUN_1405b4da0(const NPC_1405b4ad0* npc);
void FUN_1405c73b0(void* map, Capture_1405b4ad0* cap);

void NPC_1405b4ad0::CalcFacialBoneTransform(MorphXform_1405b4ad0& outXform, const void* boneName) const
{
    int32_t count = 0;
    MorphXform_1405b4ad0 localXform;
    outXform.pos = DAT_145c08da0;
    outXform.rot = DAT_145c08da0;
    outXform.scale = DAT_145c08da0;

    void* r = race;
    if (r && morphs) {
        float w = FUN_1405b4da0(this);
        Capture_1405b4ad0 cap;
        cap.race = &r;
        cap.localXform = &localXform;
        cap.boneName = boneName;
        cap.weight = &w;
        cap.count = &count;
        cap.outXform = &outXform;
        FUN_1405c73b0(&morphs->mapData, &cap);
    }
}
}   // namespace f4m_1405b4ad0

// @f4 0x1405b4da0
namespace f4m_1405b4da0 {
// src: RTTI (class key)
class TESNPC;


// The value returned when the table has no entry.  src: reasoned (a constant the game keeps in its data)
extern const float DAT_142c48d60;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the facial-bone-morph-intensity hash table.  src: reasoned (key, value, next: 24 bytes)
struct FacialBoneMorphIntensityEntry {
    const TESNPC* key;
    float value;
    FacialBoneMorphIntensityEntry* next;
};

// A hash table from n p c to facial bone morph intensity.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct FacialBoneMorphIntensityMap {
    FacialBoneMorphIntensityEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        FacialBoneMorphIntensityEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FacialBoneMorphIntensityEntry* sentinel;
    uint64_t pad20;
    FacialBoneMorphIntensityEntry* entries;
};

// The facial bone morph intensity of each n p c.  src: reasoned (read by GetFacialBoneMorphIntensity)
extern FacialBoneMorphIntensityMap DAT_143715368;

// src: RTTI
class TESNPC {
public:
    float GetFacialBoneMorphIntensity() const;
};

// How strongly the facial bone morphs of this actor base apply, or the default.  src: modding community (Buffout 4 PDB)
float TESNPC::GetFacialBoneMorphIntensity() const
{
    float result = DAT_142c48d60;
    FacialBoneMorphIntensityEntry* entry = DAT_143715368.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1405b4da0

// @f4 0x1405b4e40
namespace f4m_1405b4e40 {
struct Entry { uint32_t field00; uint32_t key; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; void* object; };
struct Table { void* field00; uint32_t field08; uint32_t count; uint32_t size; uint32_t occupied; void* field18; void* field20; Entry* entries; };
struct Owner {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1A0;
    void* field1A8;
    void* field1B0;
    void* field1B8;
    void* field1C0;
    void* field1C8;
    void* field1D0;
    void* field1D8;
    void* field1E0;
    void* field1E8;
    void* field1F0;
    void* field1F8;
    void* field200;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2A0;
    void* field2A8;
    void* field2B0;
    void* field2B8;
    void* field2C0;
    void* field2C8;
    void* field2D0;
    void* field2D8;
    Table* table;
};
void FUN_1405d0a30(Entry*, uint32_t*);
void FUN_1405b4e40(Owner* owner)
{
    Table* table = owner->table;
    if (table) {
        Entry* entry = table->entries;
        if (entry) {
            uint32_t count = table->count;
            while (count) {
                --count;
                if (entry->object) {
                    FUN_1405d0a30(entry, &entry->key);
                    entry->object = 0;
                }
                ++entry;
            }
        } else {
            table->count = 0;
        }
        table->size = table->count;
        table->occupied = table->count;
    }
}
}   // namespace f4m_1405b4e40

// @f4 0x1405b4ec0
namespace f4m_1405b4ec0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x2a8];
	unsigned __int64 u2b0;
};



void FUN_1405b4ec0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u2b0 = auiArg1;
	apThis->V13(0x1000);
}
}   // namespace f4m_1405b4ec0

// @f4 0x1405b4ee0
namespace f4m_1405b4ee0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x2b0];
	unsigned __int64 u2b8;
};



void FUN_1405b4ee0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u2b8 = auiArg1;
	apThis->V13(0x2000);
}
}   // namespace f4m_1405b4ee0

// @f4 0x1405b4f00
namespace f4m_1405b4f00 {
// src: reasoned name
struct Defaults {
    char unknown000[0xf0];
    void* value;
};

Defaults* FUN_14006b2a0();

// src: reasoned name
struct Object {
    char unknown000[0x2c0];
    void* value;

    void* FUN_1405b4f00() const;
};

// The object's own value, or the default one.
void* Object::FUN_1405b4f00() const
{
    void* result = value;
    if (!result)
        result = FUN_14006b2a0()->value;
    return result;
}
}   // namespace f4m_1405b4f00

// @f4 0x1405b4f30
namespace f4m_1405b4f30 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x238];
	unsigned __int64 u240;
};



void FUN_1405b4f30(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u240 = auiArg1;
	apThis->V13(0x400);
}
}   // namespace f4m_1405b4f30

// @f4 0x1405b4f50
namespace f4m_1405b4f50 {
struct FUN_1405b4f50_Target
{
    uint8_t unk00[0x150];
    void* ptr_150;
    uint8_t unk158[0x60];
    void* ptr_1b8;
};

extern "C" void* FUN_1405b4f50(FUN_1405b4f50_Target* self)
{
    void* rax_val = self->ptr_150;
    if (rax_val == nullptr)
    {
        void* rcx_val = self->ptr_1b8;
        if (rcx_val != nullptr)
        {
            struct FUN_1405b4f50_SubTarget
            {
                uint8_t unk00[0x60];
                void* ptr_60;
            };
            FUN_1405b4f50_SubTarget* sub_target = (FUN_1405b4f50_SubTarget*)rcx_val;
            rax_val = sub_target->ptr_60;
        }
    }
    return rax_val;
}
}   // namespace f4m_1405b4f50

// @f4 0x1405b4f80
namespace f4m_1405b4f80 {
// -2.0 for an NPC whose sex is 0, 2.0 otherwise.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: the f4decomp symbol map (TESNPC::GetSex returns the enum SEX)
enum SEX
{
};

// src: RTTI (TESNPC)
class TESNPC
{
public:
    virtual ~TESNPC();

    SEX GetSex();   // src: the f4decomp symbol map
    float FUN_1405b4f80();
};

float TESNPC::FUN_1405b4f80()
{
    if (GetSex() == 0)
        return -2.0f;
    return 2.0f;
}
}   // namespace f4m_1405b4f80

// @f4 0x1405b4fb0
namespace f4m_1405b4fb0 {
extern uint64_t DAT_145aa4388;
uint32_t FUN_1405a2560(void);
uint64_t FUN_140602bf0(int64_t a1, int a2, int a3);

uint64_t FUN_1405b4fb0(int64_t a1, int a2)
{
    uint64_t u1;
    uint64_t u2;
    uint32_t u3;
    uint64_t u4;
    uint32_t u5;

    u4 = 0;
    u5 = 0;
    do {
        if (u5 >= (uint32_t)*(uint8_t*)(a1 + 0x2e8)) break;
        u1 = *(uint64_t*)(*(int64_t*)(a1 + 0x2d0) + (uint64_t)u5 * 8);
        if (*(int*)(u1 + 0x74) == a2) {
            u4 = u1;
        }
        u5 = u5 + 1;
    } while (u4 == 0);
    if ((*(int64_t*)(a1 + 0x268) != 0) && (a1 != *(int64_t*)(DAT_145aa4388 + 0xe0))) {
        u2 = *(uint64_t*)(a1 + 0x1b8);
        u3 = FUN_1405a2560();
        return FUN_140602bf0(u2, u3, a2);
    }
    return u4;
}
}   // namespace f4m_1405b4fb0
