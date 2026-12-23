// src/f4staging/f4blk_141d60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141d6a130
namespace f4m_141d6a130 {
extern "C" uint32_t FUN_141d68230(void* visitor, uint64_t key, void* val);
struct _141d6a130_Entry {
    uint64_t key;
    uint64_t val[2];
    _141d6a130_Entry* next;
};

struct _141d6a130_Iter {
    _141d6a130_Entry* cur;
    _141d6a130_Entry* end;

    _141d6a130_Iter(_141d6a130_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _141d6a130_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x2010];
    _141d6a130_Entry* entries;

    _141d6a130_Iter Begin() const {
        return _141d6a130_Iter(entries, cap);
    }

    _141d6a130_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141d6a130
void _141d6a130_TraverseEntries(_141d6a130_Table* table, void* visitor) {
    _141d6a130_Iter it = table->Begin();
    _141d6a130_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_141d68230(visitor, it.cur->key, &it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_141d6a130

// @f4 0x141d6a220
namespace f4m_141d6a220 {
// src: PC_PDB_2019 0x141d6a220
class NiAVObject {
public:
    virtual void vfn0();
    virtual void decRef();
    volatile long m_uiRefCount;
};
struct BSFlattenedBoneRef { NiAVObject* m_pObject; };
struct Entry {
    NiAVObject*       key;
    BSFlattenedBoneRef value;
    unsigned char     pad10[8];
    Entry*            next;
};
struct Table {
    unsigned char pad0[4]; unsigned int uiSize,uiFree,uiLastFree;
    unsigned char pad10[0x2008]; Entry* pTable;
};
void FUN_141d6a220(Table* self, void (&functor)(NiAVObject* const&, BSFlattenedBoneRef const&), bool freeMemory)
{

    Entry* p = self->pTable;
    if (p)
    {
        unsigned int n = self->uiSize;
        if (n)
        {
            do
            {
                --n;
                if (p->next)
                {
                    functor(p->key, p->value);
                    NiAVObject* v = (NiAVObject*)p->value.m_pObject;
                    p->next = 0;
                    if (v) { long r = _InterlockedDecrement(&v->m_uiRefCount); if (!r) v->decRef(); }
                    NiAVObject* k = p->key;
                    if (k) { long r = _InterlockedDecrement(&k->m_uiRefCount); if (!r) k->decRef(); }
                }
                ++p;
            } while (n);
        }
        if (freeMemory) { self->uiSize = 0; self->pTable = 0; }
    }
    else { self->uiSize = 0; }
    unsigned int c = self->uiSize;
    self->uiFree = c;
    self->uiLastFree = c;
}
}   // namespace f4m_141d6a220

// @f4 0x141d6a2e0
namespace f4m_141d6a2e0 {
struct ScrapArrayView {
    void* pad0; // +0x0
    void* data; // +0x8
    unsigned int capacity; // +0x10
    unsigned int pad1; // +0x14
    unsigned int size; // +0x18

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

extern unsigned char DAT_142c49db8[];
extern "C" void FUN_141b10d00(__int64);
extern "C" void FUN_141b10d50(__int64, __int64, int, int);
extern "C" void FUN_141b10fc0(__int64);
extern "C" void FUN_141b114b0(__int64) throw();
extern "C" void FUN_141d699b0(__int64, __int64);
extern "C" void FUN_141d6a720(__int64, __int64);

static inline void Help_1(__int64& v1097, __int64& v1081)
{
    v1097 = (__int64)(v1081);
    FUN_141b10fc0((__int64)(v1097));
    v1081 = (__int64)(v1081 + (__int64)0x28);
}

bool FUN_141d6a2e0(__int64 a0)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    bool v_lh0;
    __int64 v1023;
    __int64 v1024;
    unsigned int v1025;
    unsigned int v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v_lh1;
    int v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1079;
    bool v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1097;
    __int64 v1111;
    __int64 v1125;
    __int64 v1139;
    bool v1140;
    __int64 v1141;
    __int64 v1142;
    __int64 v_l24;
    __int64 v_w_rsp;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe + (__int64)40);
    v_lh0 = false;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1007);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1007);
    *(int*)((signed char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1007));
    FUN_141b10d00((__int64)(v1009));
    v1023 = (__int64)((__int64)DAT_142c49db8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1024 = (__int64)((__int64)&lframe + (__int64)16);
    v1025 = (unsigned int)((unsigned int)(v1007) + (unsigned int)40);
    v1026 = (unsigned int)((unsigned int)(v1007) + (unsigned int)8);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1024);
    FUN_141b10d50((__int64)(v1028), (__int64)(v1027), (int)((int)(v1026)), (int)((int)(v1025)));
    ScrapArrayView* view = (ScrapArrayView*)(v1008);
    v1042 = (unsigned int)(view->size);
    v1043 = (unsigned int)((unsigned int)(v1007));
    v1043 = (__int64)(view->begin());
    v1044 = (unsigned int)(v1042);
    v1045 = (__int64)(view->end());
    v1042 = (__int64)(v1043);
    while (v1043 != v1045)
    {
            v1046 = (__int64)(*(__int64*)((char*)(v1043)));
            v1047 = (__int64)((__int64)&lframe + (__int64)16);
            v1048 = (__int64)((__int64)&v_lh1);
            v_lh1 = (__int64)(v1047);
            FUN_141d6a720((__int64)(v1046), (__int64)(v1048));
            v1043 = (__int64)(v1043 + (__int64)8);
        }
    v1062 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
    if (v1062 != (unsigned int)0) {
        v1063 = (__int64)((__int64)&v_lh0);
        v1064 = (__int64)((__int64)&lframe);
        v1065 = (__int64)((__int64)&lframe + (__int64)16);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1008);
        FUN_141d699b0((__int64)(v1065), (__int64)(v1064));
        v1062 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
    }
    v1079 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    v1080 = v_lh0;
    if (v1079 != (__int64)0) {
        if (v1062 != (unsigned int)0) {
            v1081 = (__int64)(v1079 + (__int64)32);
            v1082 = (unsigned int)(v1062);
            do {
                if ((__int64)*(__int64*)((char*)(v1081) - 16) != v1007) {
                    v1083 = (__int64)(v1081 + (__int64)(-24));
                    FUN_141b114b0((__int64)(v1083));
                    *(int*)((char*)(v1081)) = (int)((unsigned int)(v1007));
                }
                Help_1(v1097, v1081);
                v1082 = (__int64)(v1082 - (__int64)1);
            } while (v1082 != (__int64)0);
        }
        v1111 = (__int64)((__int64)&lframe + (__int64)16);
        FUN_141b114b0((__int64)(v1111));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1007));
    }
    v1125 = (__int64)((__int64)&lframe + (__int64)40);
    FUN_141b10fc0((__int64)(v1125));
    v1139 = (__int64)((__int64)&v_l24);
    v1140 = v1080;
    v1141 = (__int64)(*(__int64*)((char*)(v1139) + 48));
    v1142 = (__int64)(*(__int64*)((char*)(v1139) + 56));
    v_w_rsp = (__int64)(v1139);
    return v1140;
}
}   // namespace f4m_141d6a2e0

// @f4 0x141d6a420
namespace f4m_141d6a420 {
struct NiObj_141d6a420 {
    virtual ~NiObj_141d6a420();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141d6a420 {
    NiObj_141d6a420* ptr;

    __forceinline NiPtr_141d6a420(const NiPtr_141d6a420& o) : ptr(o.ptr) {
        NiObj_141d6a420* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }

    __forceinline NiPtr_141d6a420& operator=(const NiPtr_141d6a420& o) {
        NiObj_141d6a420* old = ptr;
        NiObj_141d6a420* p = o.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

struct BoneRef_141d6a420 {
    NiPtr_141d6a420 obj;
    uint32_t idx;

    __forceinline BoneRef_141d6a420(const BoneRef_141d6a420& o) : obj(o.obj), idx(o.idx) {}
    __forceinline BoneRef_141d6a420& operator=(const BoneRef_141d6a420& o) {
        obj = o.obj;
        idx = o.idx;
        return *this;
    }
};

struct ScatterEntry_141d6a420;
struct ScatterTable_141d6a420;

extern "C" void FUN_141d6b550(ScatterEntry_141d6a420* dst, ScatterEntry_141d6a420* next, const NiPtr_141d6a420* key, const BoneRef_141d6a420* value);
extern ScatterEntry_141d6a420* FUN_141d6b730(ScatterTable_141d6a420* table, ScatterEntry_141d6a420* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_141d6a420 {
    NiPtr_141d6a420 key;
    BoneRef_141d6a420 value;
    ScatterEntry_141d6a420* next;

    __forceinline ScatterEntry_141d6a420(ScatterEntry_141d6a420* nextEntry, const NiPtr_141d6a420& newKey, const BoneRef_141d6a420& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141d6a420 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d6a420* sentinel;

    bool SetAt(ScatterEntry_141d6a420* entries, uint32_t hash, const NiPtr_141d6a420* key, const BoneRef_141d6a420* value);
};

// src: PC_PDB_2019 0x141d6a420
bool ScatterTable_141d6a420::SetAt(ScatterEntry_141d6a420* entries, uint32_t hash, const NiPtr_141d6a420* key, const BoneRef_141d6a420* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141d6a420* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d6a420(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141d6a420* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d6a420* freeEntry = FUN_141d6b730(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_141d6a420* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141d6b550(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d6a420), entry, sizeof(ScatterEntry_141d6a420));
                        home->next = freeEntry;
                        FUN_141d6b550(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d6a420

// @f4 0x141d6a5d0
namespace f4m_141d6a5d0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

struct TableEntry;

struct Table {
    void FUN_141d6a5d0(const uint64_t& key, void* value, TableEntry** result);
    bool FUN_141d6a420(TableEntry* entries, uint32_t hash, const uint64_t& key, void* value, TableEntry** result);
    void FUN_141d6bcc0();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1B8;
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
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    TableEntry* entries;
};

// Inserts the key and value, growing the table until the insertion succeeds; `result` receives the entry.
void Table::FUN_141d6a5d0(const uint64_t& key, void* value, TableEntry** result)
{
    uint32_t hash = HashKey(key);
    while (!FUN_141d6a420(entries, hash, key, value, result)) {
        FUN_141d6bcc0();
    }
}
}   // namespace f4m_141d6a5d0

// @f4 0x141d6a670
namespace f4m_141d6a670 {
struct Node_141d6a670;
struct Leaf_141d6a670;

class Object_141d6a670 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_141d6a670* unk20();
};

struct Node_141d6a670 {
    uint8_t unk00[0x128];
    Object_141d6a670** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct Visitor_141d6a670 {
    void** unk00;                   
    void* unk08;                    
};

bool FUN_141d68010(void* target, void* key, void* value);
void FUN_141b97810(Object_141d6a670* object, void* value);

int FUN_141d6a670(Object_141d6a670* object, Visitor_141d6a670* visitor)
{
    int result = 0;
    if (object) {
        if (FUN_141d68010((uint8_t*)object + 0x10, *visitor->unk00, visitor->unk08))
            FUN_141b97810(object, visitor->unk08);

        if (Node_141d6a670* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141d6a670* child = node->children[i];
                result = FUN_141d6a670(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141d6a670

// @f4 0x141d6a720
namespace f4m_141d6a720 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_141d693f0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_141d6a720(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_141d693f0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_141d6a720(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d6a720

// @f4 0x141d6a800
namespace f4m_141d6a800 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_141d696c0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_141d6a800(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_141d696c0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_141d6a800(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d6a800

// @f4 0x141d6a8e0
namespace f4m_141d6a8e0 {
class BSGeometry;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSGeometry*>: a BSTArray<BSGeometry*, BSScrapArrayAllocator>.
class BSGeometryPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSGeometryPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSGeometryPtrScrapArray* BSGeometryPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSGeometry*));
    return this;
}
}   // namespace f4m_141d6a8e0

// @f4 0x141d6a950
namespace f4m_141d6a950 {
class BSGeometry;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSGeometry*, BSScrapArrayAllocator>
class BSGeometryPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSGeometryPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSGeometryPtrScrapBSTArray* BSGeometryPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSGeometry*));
    return this;
}
}   // namespace f4m_141d6a950

// @f4 0x141d6a9c0
namespace f4m_141d6a9c0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_141d6a9c0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141d6a9c0

// @f4 0x141d6abf0
namespace f4m_141d6abf0 {
struct FixedString;
extern const FixedString DAT_146542ba8;
extern const void* const DAT_142e3cdf8[];

struct ExtraData;
struct ChildArray;
struct ChildArrayStorage;

ExtraData* FUN_141b96610(ExtraData* extra, const FixedString& name);
ChildArray* FUN_141b10fd0(ChildArray* children);
ChildArrayStorage* FUN_141b10d00(ChildArrayStorage* storage);

struct ExtraData
{
    const void* dispatch;
    uint32_t references;
    const char* name;

    ExtraData()
    {
        FUN_141b96610(this, DAT_146542ba8);
    }
};

struct ChildArray
{
    void* entries;
    uint32_t capacity;
    uint32_t size;

    ChildArray()
    {
        FUN_141b10fd0(this);
    }
};

struct ChildArrayStorage
{
    uint64_t allocatorState;

    ChildArrayStorage()
    {
        FUN_141b10d00(this);
    }
};

struct ChildrenExtraData : ExtraData
{
    ChildrenExtraData()
    {
        dispatch = DAT_142e3cdf8;
    }
};

struct ChildrenCollection
{
    ChildArray children;
    ChildArrayStorage storage;
};

struct ConnectPointChildren : ChildrenExtraData
{
    ChildrenCollection collection;
    bool includesRoot;

    ConnectPointChildren()
    {
        includesRoot = false;
    }

    ConnectPointChildren* FUN_141d6abf0();
};

ConnectPointChildren* ConnectPointChildren::FUN_141d6abf0()
{
    this->ConnectPointChildren::ConnectPointChildren();
    return this;
}
}   // namespace f4m_141d6abf0

// @f4 0x141d6ac40
namespace f4m_141d6ac40 {
void FUN_141d6b810(void* apThis);

void* FUN_141d6ac40(void* apThis)
{
	FUN_141d6b810(apThis);
	return apThis;
}
}   // namespace f4m_141d6ac40

// @f4 0x141d6ac60
namespace f4m_141d6ac60 {
struct Named_141d6ac60
{
    char pad00[0x80];
    char name[0x80];            // 0x80
};

Named_141d6ac60* FUN_141d6b810(Named_141d6ac60* self, void* arg) throw();

Named_141d6ac60* FUN_141d6ac60(Named_141d6ac60* self, void* arg, const char* src)
{
    FUN_141d6b810(self, arg);
    if (src)
    {
        char* dst = self->name;
        char* end = dst + sizeof(self->name);
        const char* s = src;
        while (*s && dst < end)
        {
            char c = *s++;
            *dst++ = c;
        }
        *dst = 0;
    }
    return self;
}
}   // namespace f4m_141d6ac60

// @f4 0x141d6ae40
namespace f4m_141d6ae40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141d6ae40();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141d6ae40()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141d6ae40

// @f4 0x141d6ae70
namespace f4m_141d6ae70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141d6ae70();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141d6ae70()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141d6ae70

// @f4 0x141d6aef0
namespace f4m_141d6aef0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		T* pobject = m_pObject;
		if (pobject)
		{
			long lcount = _InterlockedDecrement(&pobject->m_uiRefCount);
			if (lcount == 0)
				pobject->DeleteThis();
		}
	}

	T* m_pObject;
};

class BSFlattenedBoneRef
{
public:
	void Release()
	{
		NiRefObject* pobject = pBone;
		if (pobject)
		{
			long lcount = _InterlockedDecrement(&pobject->m_uiRefCount);
			if (lcount == 0)
				pobject->DeleteThis();
		}
	}

	NiRefObject* pBone;
	uint64_t unk08;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	T value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class T, unsigned int N, template <class> class HashPolicy>
class BSTStaticHashMapBase
{
public:
	template <class Entry>
	struct Allocator
	{
		Entry kStorage[N];
	};
};

template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef T ValueType;
	typedef BSTScatterTableEntry<Key, T, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::EntryType EntryType;

	static void NoOpFunctor(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue);

	uint32_t uiPad00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	const EntryType* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
protected:
	~BSTScatterTableBase();

	typename Traits::EntryType* pTable;
};

typedef BSTScatterTableEntry<NiPointer<NiAVObject>, BSFlattenedBoneRef, BSTScatterTableDefaultKVStorage> BoneMapEntry;
typedef BSTScatterTableTraits<NiPointer<NiAVObject>, BSFlattenedBoneRef, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,
	BSTStaticHashMapBase<NiPointer<NiAVObject>, BSFlattenedBoneRef, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BoneMapEntry>, 256>
	BoneMapTraits;

// src: PC_PDB_2019 0x141d6aef0
template <>
BSTScatterTableBase<BoneMapTraits>::~BSTScatterTableBase()
{
	BoneMapEntry* pentry = pTable;
	if (pentry)
	{
		uint32_t uiRemaining = uiSize;
		while (uiRemaining)
		{
			--uiRemaining;
			if (pentry->pNext)
			{
				NoOpFunctor(pentry->key, pentry->value);
				pentry->pNext = 0;
				pentry->value.Release();
				pentry->key.Release();
			}
			++pentry;
		}
		uiSize = 0;
		uiFree = 0;
		pTable = 0;
		uiLastFree = 0;
	}
	else
	{
		uiSize = 0;
		uiFree = 0;
		uiLastFree = 0;
	}
}
}   // namespace f4m_141d6aef0

// @f4 0x141d6afa0
namespace f4m_141d6afa0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; FUN_141d6afa0 releases both, the second first.
struct PointerPair_141d6afa0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_141d6afa0();
};

void PointerPair_141d6afa0::FUN_141d6afa0()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141d6afa0

// @f4 0x141d6aff0
namespace f4m_141d6aff0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers and a value at +0x18; FUN_141d6aff0 clears the value, then releases the pointers,
// the second first.
struct PointerPairWithValue6aff0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	void*                  unk10;     // 10
	void*                  m_value;   // 18

	void FUN_141d6aff0();
};

void PointerPairWithValue6aff0::FUN_141d6aff0()
{
	m_value = 0;
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141d6aff0
