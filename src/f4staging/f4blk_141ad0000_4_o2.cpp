// src/f4staging/f4blk_141ad0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x141ad40f0
namespace f4m_141ad40f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

// src: reasoned layout from this function: the audio manager (an update callback at +0x230)
struct AudioThreadManager {
    uint8_t unk000[0x230];
    void (*update)();   // 230
};

// src: RTTI (.?AVBSAudioManagerThread@@, a BSThread); fields from this function
struct BSAudioManagerThreadView {
    uint8_t unk00[0x50];
    void* startEvent;      // 50
    void* doneSemaphore;   // 58
    bool stop;             // 60 (1 ends the loop)
    bool unk61;            // 61
    uint8_t unk62[2];
    uint32_t interval;     // 64 (milliseconds between rounds)
};

extern AudioThreadManager* DAT_145b0d208;   // the audio manager
void FUN_141acdf00(AudioThreadManager* manager);   // processes queued requests
void FUN_141b48050();                              // a per-round update
void FUN_141ad0b20(AudioThreadManager* manager);   // updates playing sounds

// src: RTTI (slot 1 of BSAudioManagerThread's vtable, its thread body); the function's name is not known. Waits for
// the start signal, then runs the audio manager's update rounds until told to stop, and signals that it is done.
uint32_t FUN_141ad40f0(BSAudioManagerThreadView* thread)
{
    WaitForSingleObject(thread->startEvent, 0xFFFFFFFF);
    thread->unk61 = false;
    while (thread->stop != 1) {
        FUN_141acdf00(DAT_145b0d208);
        Sleep(0);
        FUN_141b48050();
        FUN_141ad0b20(DAT_145b0d208);
        DAT_145b0d208->update();
        Sleep(thread->interval);
    }
    ReleaseSemaphore(thread->doneSemaphore, 1, 0);
    return 0;
}
}   // namespace f4m_141ad40f0

// @f4 0x141ad4340
namespace f4m_141ad4340 {
// src: PC_PDB_2019 0x141ad4340 (declaration types; members are read and written at byte offsets)

struct Table_141ad4340
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;

    uint32_t size() const { return capacity - free; }
    bool empty() const { return size() == 0; }
};

struct Entry_141ad4340
{
    uint8_t pad00[0x10];
    Table_141ad4340 table;
};

struct InnerVisitor_141ad4340
{
    uint64_t context;
    uint64_t* key;
    uint64_t* data;
    uint64_t extra;
};

void FUN_141ad6bc0(Table_141ad4340*, InnerVisitor_141ad4340*);

struct Visitor_141ad4340
{
    uint64_t context;
    uint64_t data;
    uint64_t extra;

    uint32_t FUN_141ad4340(uint64_t key, Entry_141ad4340** entry, bool* empty);
};

uint32_t Visitor_141ad4340::FUN_141ad4340(uint64_t key, Entry_141ad4340** entry, bool* empty)
{
    *empty = true;
    if (*entry) {
        InnerVisitor_141ad4340 inner = { context, &key, &data, extra };
        FUN_141ad6bc0(&(*entry)->table, &inner);
        *empty = (*entry)->table.empty();
    }
    return 1;
}
}   // namespace f4m_141ad4340

// @f4 0x141ad44f0
namespace f4m_141ad44f0 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad44f0 {
    char unk00[0xa4];
    float volume;  // a4
};

void FUN_141aef530(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through FUN_141aef530; returns 1 (a visitor). Name unknown.
int FUN_141ad44f0(void* unused, Sound_141ad44f0* sound)
{
    FUN_141aef530(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad44f0

// @f4 0x141ad4520
namespace f4m_141ad4520 {
// src: reasoned layout: a float at +0xa4
struct Sound_141ad4520 {
    char unk00[0xa4];
    float volume;  // a4
};

void FUN_141aef530(void* sound, float value);

// src: reasoned; reapplies the sound +0xa4 value through FUN_141aef530; returns 1. Name unknown.
int FUN_141ad4520(Sound_141ad4520* sound)
{
    FUN_141aef530(sound, sound->volume);
    return 1;
}
}   // namespace f4m_141ad4520

// @f4 0x141ad47e0
namespace f4m_141ad47e0 {
extern void FUN_141aea010(uint64_t, uint64_t, uint64_t);
extern void FUN_141aef450(uint64_t, uint8_t);
extern void FUN_141aef480(uint64_t, uint8_t);
extern uint64_t FUN_141aef820(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141ad47e0(uint64_t *argument1,uint64_t argument2,int64_t argument3)
{
  char value1;

  if (argument3 != 0) {
    value1 = (char)FUN_141aef820((uint64_t)(argument3), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(*(uint8_t *)argument1[1]));
    if (value1 != '\0') {
      if (*(char *)argument1[2] != '\0') {
        FUN_141aef480((uint64_t)(argument3), (uint8_t)(1));
      }
      FUN_141aea010((uint64_t)(argument1[3]), (uint64_t)(&argument3), (uint64_t)(&argument3));
      if (*(char *)argument1[4] != '\0') {
        FUN_141aef450((uint64_t)(argument3), (uint8_t)(1));
      }
    }
  }
  return 1;
}
}   // namespace f4m_141ad47e0

// @f4 0x141ad4880
namespace f4m_141ad4880 {
class BSGameSound;

struct SoundListener_141ad4880 {
    virtual void vf00();
    virtual void Update();
    uint32_t unk08;
    uint32_t uiFlags;
};

class BSGameSound {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual bool vf38();
    virtual bool vf40();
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
    SoundListener_141ad4880* pListener;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint32_t uiFlags;
};

struct UpdateContext_141ad4880;
class BSAudioManager {
public:
    static int FUN_141ad4880(UpdateContext_141ad4880* context, uint32_t auiKey, BSGameSound* apSound);
protected:
    bool UpdateSound(BSGameSound& arSound);
};

template <class T, class A, int N> class BSTObjectArena {
public:
private:
    void* Reserve();
    friend class BSAudioManager;
};
struct BSTObjectArenaScrapAlloc;

class ChunkedQueue1416fbf60 {
public:
    uint32_t* AddEntry_1416fbf60();
};

struct UpdateContext_141ad4880 {
    BSAudioManager* pManager;
    BSTObjectArena<BSGameSound*, BSTObjectArenaScrapAlloc, 32>* pUpdated;
    ChunkedQueue1416fbf60* pFailed;
};

// src: PC_PDB_2019 0x141ad4880
int BSAudioManager::FUN_141ad4880(UpdateContext_141ad4880* context, uint32_t auiKey, BSGameSound* apSound)
{
    bool bShouldUpdate = (uint8_t)~(uint8_t)apSound->uiFlags & 1;
    if (!bShouldUpdate) {
        if ((bool)((apSound->uiFlags >> 1) & 1) && apSound->vf38() && apSound->vf40()) {
            SoundListener_141ad4880* listener = apSound->pListener;
            if (listener && (listener->uiFlags & 0x3000000))
                listener->Update();
            bShouldUpdate = true;
        }
    }
    if (bShouldUpdate) {
        if (context->pManager->UpdateSound(*apSound)) {
            void* slot = context->pUpdated->Reserve();
            if (slot)
                *static_cast<BSGameSound**>(slot) = apSound;
        } else {
            uint32_t* slot = context->pFailed->AddEntry_1416fbf60();
            if (slot)
                *slot = auiKey;
        }
    }
    return 1;
}
}   // namespace f4m_141ad4880

// @f4 0x141ad4b60
namespace f4m_141ad4b60 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c4b1f0[];
__int64 FUN_1416fbf60(__int64);
int FUN_141af0270(__int64);
__declspec(noalias) void FUN_141af0290(__int64, int, __int64);
__declspec(noalias) bool FUN_141af0360(__int64, float);
void FUN_141b107a0(__int64, int, int);
void FUN_141b10d00(__int64);
bool FUN_141b10e10(__int64, __int64, __int64, int, int, int);
void FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);

__forceinline bool GetAtEntry(__int64 entry, __int64& value) throw()
{
    bool valid = entry != 0;
    if (valid)
        value = *(__int64*)((char*)entry + 8);
    return valid;
}
struct U_lframe_141ad4b60 { __int64 q[6]; U_lframe_141ad4b60() {} }; int FUN_141ad4b60(__int64 a0, unsigned int a1, __int64 a2)
{
    U_lframe_141ad4b60 lframe;
    __int64 v1011;
    float v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned __int64 v1016;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1046;
    unsigned int v1051;
    unsigned int v1060;
    __int64 v1061;
    unsigned int v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    unsigned char v1071;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    struct { __int64 rz_v; } v1084;
    unsigned int v1085;
    __int64 v1086;
    __int64 v1087;
    unsigned int v1088;
    unsigned int v1089;
    __int64 v1094;
    __int64 v1103;
    __int64 v1104;
    unsigned int v1105;
    __int64 v1106;
    __int64 v_lh0;
    __int64 v1107;
    __int64 v1108;
    __int64 v1109;

    __int64 v1111;
    unsigned int v1112;
    unsigned int v1113;
    float v1116;
    __int64 v1117;
    unsigned char v1122;
    __int64 v1135;
    __int64 v1140;
    __int64 v1151;
    __int64 v1165;
    unsigned int v1179;
    __int64 t16;
    __int64 t22;
    __int64 t23;
    unsigned char t31;
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (float)((float)(*(float*)DAT_142c4b1f0));
    v1013 = (__int64)((__int64)(a0));
    v1014 = (__int64)((__int64)&lframe + (__int64)40);
    v1015 = (__int64)((__int64)(a2));
    v1016 = (unsigned int)((unsigned int)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1011));
    FUN_141b10d00((__int64)(v1014));
    v1030 = (__int64)((__int64)&lframe + (__int64)16);
    v1031 = (unsigned int)(v1016);
    v1032 = (__int64)(v1015);
    FUN_141af0290((__int64)(v1032), (int)((int)(v1031)), (__int64)(v1030));
    v1046 = (__int64)(v1015);
    v1051 = (int)FUN_141af0270((__int64)(v1046));
    v1060 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 32));
    v1061 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    v1062 = (unsigned int)(v1051);
    v1063 = (__int64)((__int64)DAT_142c49db8);
    v1064 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
    v1065 = (__int64)((__int64)&lframe + (__int64)16);
    v1066 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1065);
    v1071 = (unsigned char)FUN_141b10e10((__int64)(v1066), (__int64)(v1064), (__int64)(v1061), (int)((int)(v1060)), (int)((int)(v1011)), (int)((int)4));
    v1080 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1071 != (unsigned char)0) {
        std::atomic_signal_fence(std::memory_order_seq_cst); if (v1080 != (__int64)0) {
            *(int*)((char*)(v1080)) = (int)(v1062);
            v1080 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
        }
    }
    v1081 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
    v1082 = (__int64)(v1080);
    v1083 = (__int64)(v1011);
    v1084.rz_v = (__int64)(((unsigned int)(v1081) == (unsigned int)0) ? v1011 : v1082);
    if ((unsigned int)(v1081) != (unsigned int)0) {
        std::atomic_signal_fence(std::memory_order_seq_cst); t16 = (__int64)(v1081 << (int)2);
        v1083 = (__int64)(v1080 + t16);
    }
    if (v1084.rz_v != v1083) {
        do {
            v1085 = (unsigned int)(*(int*)((char*)(v1084.rz_v)));
            v1086 = (__int64)(*(__int64*)((char*)(v1013)));
            v1087 = (__int64)((__int64)&v_lh0);
            v1088 = (unsigned int)(v1085);
            v1089 = (unsigned int)((unsigned int)0);
            FUN_141b107a0((__int64)(v1087), (int)((int)(v1088)), (int)((int)(v1089)));
            v1103 = (__int64)(*(__int64*)((char*)(v1086) + 80));
            v1104 = (__int64)(v1011);
            if (v1103 != (__int64)0) {
                v1105 = (unsigned int)(*(int*)((char*)(v1086) + 52));
                v1106 = (unsigned int)(v_lh0);
                v1107 = (unsigned int)(v1105 - (unsigned int)1);
                v1108 = (__int64)(v1107 & v1106);
                t22 = (__int64)(v1108 << (int)1);
                v1094 = (__int64)(v1108 + t22);
                t23 = (__int64)(v1094 << (int)3);
                v1109 = (__int64)(v1103 + t23);
                if (v1109 != (__int64)0) {
                    if ((__int64)*(__int64*)((char*)(v1109) + 16) != v1104) {
                        L141ad4c95:;
                        if ((int)*(int*)((char*)(v1109)) != (int)(v1085)) {
                            v1109 = (__int64)(*(__int64*)((char*)(v1109) + 16));
                            if (v1109 == (__int64)0) goto L141ad4cad;
                            if (v1109 != (__int64)*(__int64*)((char*)(v1086) + 64)) goto L141ad4c95;
                            goto L141ad4cad;
                        }
                        v1104 = (__int64)(v1109);
                    }
                }
            }
            L141ad4cad:;
            if (GetAtEntry(v1104, v1111)) {
                v1112 = (unsigned int)(*(int*)((char*)(v1111) + 152));
                v1113 = (unsigned int)(v1112 >> (unsigned char)5);
                t31 = (unsigned char)((unsigned char)(v1113) & (unsigned char)1);
                if (t31 != (unsigned char)0) goto L141ad4cd7;
            }
            v1084.rz_v = (__int64)(v1084.rz_v + (__int64)4);
        } while (v1084.rz_v != v1083);
        goto L141ad4cdf;
        L141ad4cd7:;
        v1012 = (float)(*(float*)((char*)(v1111) + 168));
        L141ad4cdf:;
    }
    v1116 = (float)(v1012);
    v1117 = (__int64)(v1015);
    v1122 = (unsigned char)FUN_141af0360((__int64)(v1117), (float)(v1116));
    if (v1122 == (unsigned char)0) {
        v1135 = (__int64)(*(__int64*)((char*)(v1013) + 8));
        v1140 = (__int64)FUN_1416fbf60((__int64)(v1135));
        if (v1140 != (__int64)0) {
            *(int*)((char*)(v1140)) = (int)(v1016);
        }
    }
    if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1011) {
        v1151 = (__int64)((__int64)&lframe + (__int64)16);
        FUN_141b114b0((__int64)(v1151));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1011));
    }
    v1165 = (__int64)((__int64)&lframe + (__int64)40);
    FUN_141b10fc0((__int64)(v1165));
    v1179 = (unsigned int)((int)1);
    return (int)((int)(v1179));
}
}   // namespace f4m_141ad4b60

// @f4 0x141ad4d80
namespace f4m_141ad4d80 {
// src: PC_PDB_2019 0x141ad4d80
// Removes the multisound registered for one audio id from the manager's lookup table.

struct BSMultisoundComponent {};

template <class T, class A> class BSTArray;
template <> class BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> {
public:
    ~BSTArray();
};
typedef BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> MultisoundArray;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t init);
}

class MemoryManager {
    friend struct lambda_67678690c4638bbbbd354b2ca16faa40;
public:
    void Deallocate(void* block, bool release);
protected:
    static void UpdateInitState(char* context, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct MultisoundEntry {
    uint32_t handle;
    MultisoundArray* component;
    MultisoundEntry* next;
};

struct MultisoundTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t unk0c;
    MultisoundEntry* sentinel;
    char unk18[8];
    MultisoundEntry* buckets;
};

struct MultisoundManager {
    char base[0x120];
    MultisoundTable table;
};

struct lambda_67678690c4638bbbbd354b2ca16faa40 {
    MultisoundManager* manager;
    unsigned int operator()(unsigned int auiID);
};

// src: PC_PDB_2019 0x141ad4d80
unsigned int lambda_67678690c4638bbbbd354b2ca16faa40::operator()(unsigned int auiID)
{
    MultisoundTable& table = manager->table;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiID, 0);

    MultisoundEntry* buckets = table.buckets;
    if (!buckets)
        return 1;

    size_t index = static_cast<size_t>(table.bucketCount - 1) & crc;
    MultisoundEntry* entry = &buckets[index];
    if (!entry->next)
        return 1;

    MultisoundEntry* prev = nullptr;
    do {
        if (entry->handle == auiID)
            goto found;
        prev = entry;
        entry = entry->next;
    } while (entry != table.sentinel);
    return 1;

found:
    MultisoundArray* component = entry->component;
    MultisoundEntry* next = entry->next;
    if (next == table.sentinel) {
        if (prev)
            prev->next = table.sentinel;
        entry->next = nullptr;
    } else {
        entry->next = nullptr;
        memcpy_s(entry, sizeof(MultisoundEntry), next, sizeof(MultisoundEntry));
        next->next = nullptr;
    }

    ++table.freeCount;
    if (component) {
        component->~MultisoundArray();
        if (DAT_1438cce00 != 2u)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        DAT_1438cc980.Deallocate(component, false);
    }
    return 1;
}
}   // namespace f4m_141ad4d80

// @f4 0x141ad4ec0
namespace f4m_141ad4ec0 {
// src: PDB 1.10.155 0x141ad4ec0 (function name, parameter and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BSGameSound;
class BSISoundCategory;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form, the eight-byte form and the one that picks by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class BSGameSound: the members at their offsets, the flag accessors the code uses and the size, 0xc8;
// untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    bool IsPlaying() const { return (uiStateFlags >> 7) & 1; }
    bool QPositionSet() const { return (uiStateFlags >> 5) & 1; }
    bool QOwnsStream() const { return (uiStateFlags >> 18) & 1; }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    bool IsInCategory(const BSISoundCategory* apCategory, bool abExclusive) const;
    void SetVolume(float afNewVolume);

    unsigned char unknown000[0x90];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

// src: PDB 1.10.155 (class BSAudioManager: the member SoundMap at its offset and the size, 0x238; the other members are one gap)
class BSAudioManager
{
public:
    unsigned char unknown000[0x28];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;  // 28
    unsigned char unknown058[0x1e0];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSAudioManager::UpdateMultisounds.
// src: PDB 1.10.155 (the lambda type lambda_f892e5bfafb70d9bfaa1786740dfff0c: its captures __this and fdist in order)
class lambda_f892e5bfafb70d9bfaa1786740dfff0c
{
public:
    BSContainer::ForEachResult operator()(unsigned int auiGSID) const;

    BSAudioManager* const& __this;
    float& fdist;
};

BSContainer::ForEachResult lambda_f892e5bfafb70d9bfaa1786740dfff0c::operator()(unsigned int auiGSID) const
{
    BSGameSound* pSound = 0;
    if (__this->SoundMap.GetAt(auiGSID, pSound) && pSound->QPositionSet())
    {
        fdist = pSound->GetLastDistanceToListener();
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_141ad4ec0

// @f4 0x141ad4f80
namespace f4m_141ad4f80 {
bool FUN_141ad4f80(int code)
{
    bool valid = false;
    switch (code)
    {
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 24:
    case 28:
    case 29:
    case 37:
    case 38:
    case 39:
    case 42:
    case 43:
    case 44:
    case 45:
        valid = true;
        break;
    default:
        break;
    }
    return valid;
}
}   // namespace f4m_141ad4f80

// @f4 0x141ad4ff0
namespace f4m_141ad4ff0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141ad4ff0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141ad4ff0
