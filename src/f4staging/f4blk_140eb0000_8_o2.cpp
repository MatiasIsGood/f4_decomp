// src/f4staging/f4blk_140eb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSTArray.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140eb8090
namespace f4m_140eb8090 {
// src: PC_PDB_2019 0x140eb8090

// Private stand-ins (Q5 debt): the say-once topic map is a chained scatter table of
// 24-byte entries under the shared spin lock. Field names/offsets from the layout of
// PlayerCharacter::CurrentSayOnceInfosMap (uiSize +0x82c, uiFree +0x830,
// pTerminator +0x838, pTable +0x848).
struct ScatterEntry {
    unsigned int key;
    unsigned int uiDate;
    float fHour;
    unsigned int pad000C;
    ScatterEntry* next;
};

struct ScatterTable {
    char pad0000[0x82c];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    unsigned int unk0840;
    unsigned int unk0844;
    ScatterEntry* pTable;
};

class TopicInfo {
public:
    char pad0000[0x14];
    unsigned int iFormID;
};

// the shared spin lock: defined in this unit, not just declared
extern "C" extern "C" BSSpinLock DAT_145ac7c30;

// src: PC_PDB_2019 0x141b107a0 (BSCRC32::GenerateCRC)
extern "C" void FUN_141b107a0(unsigned int* pOut, unsigned int uiData, unsigned int uiOld);

// Drops the topic info's form id from the say-once map while the shared lock is held.
void FUN_140eb8090(ScatterTable* pMap, const TopicInfo* pTopicInfo)
{
    if (pTopicInfo == NULL) {
        return;
    }

    DAT_145ac7c30.Lock();

    const unsigned int key = pTopicInfo->iFormID;
    unsigned int hash;
    FUN_141b107a0(&hash, key, 0);

    ScatterEntry* pTable = pMap->pTable;
    if (pTable != NULL) {
        const unsigned long long slot = (unsigned long long)(pMap->uiSize - 1) & hash;
        ScatterEntry* entry = &pTable[slot];
        if (entry->next != NULL) {
            ScatterEntry* previous = NULL;
            do {
                if (entry->key == key) {
                    goto found;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != pMap->pTerminator);
            goto released;

        found:
            ScatterEntry* successor = entry->next;
            ScatterEntry* terminator = pMap->pTerminator;
            if (successor == terminator) {
                if (previous != NULL) {
                    previous->next = terminator;
                }
                entry->next = NULL;
            } else {
                entry->next = NULL;
                memcpy_s(entry, sizeof(ScatterEntry), successor, sizeof(ScatterEntry));
                successor->next = NULL;
            }
            ++pMap->uiFree;
        }
    }

released:
    DAT_145ac7c30.Unlock();
}
}   // namespace f4m_140eb8090

// @f4 0x140eb81b0
namespace f4m_140eb81b0 {
struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

void FUN_141b107a0(uint32_t* a_out, uint32_t a_key, uint32_t a_seed);

struct FormIDEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    FormIDEntry* next;
};

struct FormIDMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormIDEntry* sentinel;
    uint64_t unk20;
    FormIDEntry* entries;
};

extern BSSpinLock DAT_145ac7c30;

struct FormOwner
{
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
    FormIDMap forms;
};

bool FUN_140eb81b0(FormOwner* a_this, const TESForm* a_form)
{
    DAT_145ac7c30.Lock();
    bool result;
    if (a_form) {
        const uint32_t key = a_form->formID;
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        FormIDEntry* found = 0;
        FormIDEntry* entries = a_this->forms.entries;
        if (entries) {
            FormIDEntry* entry = &entries[hash & (a_this->forms.capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != a_this->forms.sentinel);
            }
        }
        result = found != 0;
    } else {
        result = false;
    }
    DAT_145ac7c30.Unlock();
    return result;
}
}   // namespace f4m_140eb81b0

// @f4 0x140eb82a0
namespace f4m_140eb82a0 {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad00[0x1a];
    unsigned char cFormType;
};

struct TopicInfoData_140eb82a0
{
    char pad00[0x30];
    float fResetHours;
};

class TESTopicInfo : public TESForm
{
public:
    char pad1b[0x28 - 0x1b];
    TopicInfoData_140eb82a0* pData;
    char pad30[0x46 - 0x30];
    unsigned short usResetHours;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct SayOnceTimeStampStruct
{
    unsigned int uiDate;
    float fHour;
    SayOnceTimeStampStruct() : uiDate(0), fHour(0.0f) {}
};

struct SayOnceEntry_140eb82a0
{
    unsigned int uiKey;
    SayOnceTimeStampStruct kValue;
    SayOnceEntry_140eb82a0* pNext;
};

class BSTHashMap_SayOnce
{
public:
    typedef SayOnceEntry_140eb82a0 Entry;
    struct iterator
    {
        Entry* pEntry;
        Entry* pEnd;
        static bool IsEmptySlot(const Entry* e, const Entry* end) { return e < end && !e->pNext; }
        iterator() : pEntry(0), pEnd(0) {}
        iterator(Entry* e, Entry* end) : pEntry(e), pEnd(end) {}
        iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        iterator& operator=(const iterator& o)
        {
            if (this != &o)
            {
                pEntry = o.pEntry;
                pEnd = o.pEnd;
            }
            return *this;
        }
        bool operator!=(const iterator& o) const { return pEntry != o.pEntry; }
    };

    iterator begin()
    {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pEntries)
        {
            pFirst = pEntries;
            pLast = pEntries + uiCapacity;
            while (iterator::IsEmptySlot(pFirst, pLast))
                ++pFirst;
        }
        return iterator(pFirst, pLast);
    }
    iterator end()
    {
        iterator kEnd;
        kEnd.pEntry = kEnd.pEnd = pEntries ? pEntries + uiCapacity : 0;
        return kEnd;
    }

    iterator erase(const iterator& it)
    {
        Entry* pEntry = it.pEntry;
        Entry* pPos = pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                Entry* pRemoved;
                if (pNext == pSentinel)
                {
                    unsigned int uiCRC;
                    BSCRC32::GenerateCRC(uiCRC, pEntry->uiKey, 0);
                    Entry* pBucket = pEntries + (uiCRC & (uiCapacity - 1));
                    if (pBucket != pEntry)
                    {
                        while (pBucket->pNext != pEntry)
                            pBucket = pBucket->pNext;
                        pBucket->pNext = pSentinel;
                    }
                    pRemoved = pEntry;
                    ++pPos;
                }
                else
                {
                    pEntry->uiKey = pNext->uiKey;
                    pEntry->kValue = pNext->kValue;
                    pEntry->pNext = pNext->pNext;
                    pRemoved = pNext;
                    if (pNext < pEntry)
                        ++pPos;
                }
                pRemoved->pNext = 0;
                ++uiFree;
            }
            while (iterator::IsEmptySlot(pPos, it.pEnd))
                ++pPos;
        }
        iterator result;
        result.pEntry = pPos;
        result.pEnd = it.pEnd;
        return result;
    }

    char pad00[0xc];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    char pad20[8];
    Entry* pEntries;
};

extern BSSpinLock DAT_145ac7c30;
extern char DAT_145ac73e1;
extern float DAT_145ac73e4;
extern int DAT_145ac73e8;
extern int DAT_145ac73ec;
extern float DAT_142cb8f90;
extern float DAT_142c92198;
extern float DAT_142d411d8;

class PlayerCharacter
{
public:
    void UpdateTopicInfoSayOnce();
    char pad00[0x820];
    BSTHashMap_SayOnce CurrentSayOnceInfosMap;
};

// src: PC_PDB_2019 0x140eb82a0
void PlayerCharacter::UpdateTopicInfoSayOnce()
{
    DAT_145ac7c30.Lock();
    BSTHashMap_SayOnce::iterator it = CurrentSayOnceInfosMap.begin();
    int iCurMonth = DAT_145ac73e8;
    int iCurDay = DAT_145ac73e1;
    int iCurYear = DAT_145ac73ec;
    float fCurHour = DAT_145ac73e4;
    while (it != CurrentSayOnceInfosMap.end())
    {
        SayOnceTimeStampStruct timestamp;
        unsigned int uiFormID = 0;
        if (it.pEntry)
        {
            uiFormID = it.pEntry->uiKey;
            timestamp = it.pEntry->kValue;
        }
        TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
        bool bRemove = true;
        if (pForm && pForm->cFormType == 0x4f)
        {
            TESTopicInfo* pInfo = static_cast<TESTopicInfo*>(pForm);
            float fHours = pInfo->pData ? pInfo->pData->fResetHours * 24.0f : (float)pInfo->usResetHours * (1.0f / 65535.0f) * 24.0f;
            timestamp.fHour += fHours;
            int iDay = timestamp.uiDate & 0x1ff;
            int iMonth = (timestamp.uiDate >> 9) & 0xf;
            int iYear = (timestamp.uiDate >> 13) & 0x3fff;
            if (timestamp.fHour > 23.0f || (iCurDay > iDay || iCurMonth > iMonth || iCurYear > iYear))
            {
                if (timestamp.fHour > 23.0f)
                {
                    timestamp.fHour -= 23.0f;
                    if (!(fCurHour >= timestamp.fHour && (iCurDay > iDay || iCurMonth > iMonth || iCurYear > iYear)))
                        bRemove = false;
                }
                else if (fCurHour > timestamp.fHour)
                    bRemove = false;
            }
            else if (!(fCurHour >= timestamp.fHour))
                bRemove = false;
        }
        if (bRemove)
            it = CurrentSayOnceInfosMap.erase(it);
        else
            ++it;
    }
    DAT_145ac7c30.Unlock();
}
}   // namespace f4m_140eb82a0

// @f4 0x140eb8600
namespace f4m_140eb8600 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    uint8_t pad0[0x858];
    unsigned char m858; // +0x858
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct StackObj30
{
    int m0; // +0x0
    float m4; // +0x4
};

extern float DAT_145ac73e4;
int FUN_140e2cd40(void*, void*);
unsigned char FUN_140ed3fc0(Object3*, void*, int, void*, void*, void*);
void* FUN_140ef2070(Object3*);
void* FUN_141b107a0(void*, int, int);

void FUN_140eb8600(Object2* apArg1, Object* apArg2)
{
    int tmp;
    StackObj30 tmp2;
    int tmp3;
    char tmp4;
    if (apArg2 != 0)
    {
        int result;
        result = FUN_140e2cd40(apArg1, apArg2);
        int value2 = (&apArg2->m14)[0];
        (&tmp2.m4)[0] = DAT_145ac73e4;
        tmp2.m0 = result;
        tmp3 = value2;
        Object3* sub = (Object3*)&apArg1->m858;
        FUN_141b107a0(&tmp, value2, 0);
        int value5 = tmp;
        unsigned char result3 = FUN_140ed3fc0(sub, sub->m20, tmp, &tmp3, &tmp2, &tmp4);
        if (result3 == 0)
        {
            unsigned char result5;
            do
            {
                FUN_140ef2070(sub);
                result5 = FUN_140ed3fc0(sub, sub->m20, value5, &tmp3, &tmp2, &tmp4);
            } while (result5 == 0);
        }
    }
}
}   // namespace f4m_140eb8600

// @f4 0x140eb86d0
namespace f4m_140eb86d0 {
// Walks a table of timed form records (form ID -> date and hour stamp) and removes every record whose form is gone,
// is not of the expected type, has no active state, or whose stamp is more than a day old; expired forms are reset
// before their record is erased.

struct TESForm
{
    void* vtable;          // 0x00
    uint8_t unknown08[0x12];
    uint8_t formType;      // 0x1a

    int32_t FUN_140621cb0();             // current state, -1 when none
    void FUN_140621d50(int32_t state);   // sets the state
    void FUN_1406213c0(bool enable);
};

TESForm* FUN_140152c90(uint32_t formID);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct GameDate
{
    uint8_t unknown00;     // 0x00
    int8_t day;            // 0x01
    float hour;            // 0x04
    int32_t month;         // 0x08
    int32_t year;          // 0x0c
};

extern GameDate DAT_145ac73e0;

struct DateStamp
{
    uint32_t date;         // day in bits 0-8, month in bits 9-12, year in bits 13-26
    float hour;
};

struct StampEntry
{
    uint32_t formID;       // 0x00
    DateStamp stamp;       // 0x04
    StampEntry* next;      // 0x10
};

struct StampTable
{
    uint64_t unknown00;    // 0x00
    uint32_t unknown08;    // 0x08
    uint32_t capacity;     // 0x0c
    uint32_t freeCount;    // 0x10
    uint32_t freeOffset;   // 0x14
    StampEntry* sentinel;  // 0x18
    void* allocator;       // 0x20
    StampEntry* entries;   // 0x28

    StampEntry* End() { return entries ? entries + capacity : 0; }

};

struct TimedFormOwner
{
    uint8_t unknown000[0x850];
    StampTable timedForms;  // 0x850

    void FUN_140eb86d0();
};

// Advances to the first occupied entry at or after entry.
static inline StampEntry* SkipEmpty(StampEntry* entry, StampEntry* last)
{
    bool occupied = false;
    while (!occupied && entry < last)
    {
        if (entry->next)
            occupied = true;
        else
            ++entry;
    }
    return entry;
}

void TimedFormOwner::FUN_140eb86d0()
{
    StampEntry* entry = 0;
    StampEntry* last = 0;
    if (timedForms.entries)
    {
        last = timedForms.entries + timedForms.capacity;
        entry = SkipEmpty(timedForms.entries, last);
    }
    const int32_t currentMonth = DAT_145ac73e0.month;
    const int32_t currentDay = DAT_145ac73e0.day;
    const int32_t currentYear = DAT_145ac73e0.year;
    const float currentHour = DAT_145ac73e0.hour;

    while (entry != timedForms.End())
    {
        DateStamp stamp = { 0, 0.0f };
        uint32_t formID = 0;
        if (entry)
        {
            stamp = entry->stamp;
            formID = entry->formID;
        }

        TESForm* form = FUN_140152c90(formID);
        if (form && form->formType == 0x4f)
        {
            if (form->FUN_140621cb0() != -1)
            {
                // The record stays until its stamp, pushed one day ahead, is reached by the current date and hour.
                bool expired = false;
                float expireHour = stamp.hour + 24.0f;
                int32_t day = stamp.date & 0x1ff;
                int32_t month = (stamp.date >> 9) & 0xf;
                int32_t year = (stamp.date >> 13) & 0x3fff;
                if (expireHour > 23.0f || currentDay > day || currentMonth > month || currentYear > year)
                {
                    if (!(expireHour > 23.0f))
                    {
                        if (!(currentHour > expireHour))
                            expired = true;
                    }
                    else
                    {
                        expireHour -= 23.0f;
                        if (currentHour >= expireHour && (currentDay > day || currentMonth > month || currentYear > year))
                            expired = true;
                    }
                }
                else if (currentHour >= expireHour)
                {
                    expired = true;
                }
                if (!expired)
                {
                    do
                        ++entry;
                    while (entry < last && !entry->next);
                    continue;
                }
            }
            form->FUN_140621d50(-1);
            form->FUN_1406213c0(false);
        }
        if (entry)
        {
            if (entry->next)
            {
                StampEntry* freed;
                if (entry->next == timedForms.sentinel)
                {
                    uint32_t hash;
                    FUN_141b107a0(&hash, entry->formID, 0);
                    StampEntry* link = &timedForms.entries[hash & (timedForms.capacity - 1)];
                    if (link != entry)
                    {
                        while (link->next != entry)
                            link = link->next;
                        link->next = timedForms.sentinel;
                    }
                    freed = entry;
                    ++entry;
                }
                else
                {
                    freed = entry->next;
                    entry->formID = freed->formID;
                    entry->stamp = freed->stamp;
                    entry->next = freed->next;
                    if (freed < entry)
                        ++entry;
                }
                freed->next = 0;
                ++timedForms.freeCount;
            }
            entry = SkipEmpty(entry, last);
        }
    }
}
}   // namespace f4m_140eb86d0

// @f4 0x140eb89a0
namespace f4m_140eb89a0 {
class TESTopicInfo;

class PlayerCharacter
{
public:
    void AddRumorInfo(TESTopicInfo* apInfo);
};

struct TESTopicInfo141eb89a0
{
    uint8_t pad00[0x14];
    uint32_t infoId;
};

struct RumorArray141eb89a0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140eb89a0
void PlayerCharacter::AddRumorInfo(TESTopicInfo* apInfo)
{
    if (apInfo != nullptr) {
        RumorArray141eb89a0* array = (RumorArray141eb89a0*)((uint8_t*)this + 0x9d8);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t value = ((TESTopicInfo141eb89a0*)apInfo)->infoId;
        uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 4);
        uint32_t* slot = (uint32_t*)array->allocator.data + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
}
}   // namespace f4m_140eb89a0

// @f4 0x140eb8a10
namespace f4m_140eb8a10 {
class MovementHandlerArbiter;

// src: RTTI (slot 17 of MovementHandlerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0x9e8 when the pointer at +0x9d8 is set.
void FUN_140eb8a10(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x9d8)) {
        *reinterpret_cast<unsigned int*>(bytes + 0x9e8) = 0;
    }
}
}   // namespace f4m_140eb8a10

// @f4 0x140eb8a30
namespace f4m_140eb8a30 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormID() const { return formID; }
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t formID;
};

class TESTopicInfo : public TESForm {};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    int GetIndex(const T& rItem) const {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (Data()[i] == rItem) {
                index = static_cast<int>(i);
            }
        }
        return index;
    }
};

class PlayerCharacter {
public:
    bool HasRumorInfo(TESTopicInfo* apInfo) const;

    uint8_t unk000[0x9d8];
    BSTArray<uint32_t> RumorTopicInfoList;
};

// src: PC_PDB_2019 0x140eb8a30
bool PlayerCharacter::HasRumorInfo(TESTopicInfo* apInfo) const
{
    return apInfo && RumorTopicInfoList.GetIndex(apInfo->GetFormID()) != -1;
}
}   // namespace f4m_140eb8a30

// @f4 0x140eb8a80
namespace f4m_140eb8a80 {
struct Member_140eb8a80;

void FUN_1402a4740(Member_140eb8a80* member);

struct Object_140eb8a80
{
    void FUN_140eb8a80();

    uint8_t unk00[0xD00];
    Member_140eb8a80* member; // 0xD00
};

// Forwards to the member.
void Object_140eb8a80::FUN_140eb8a80()
{
    FUN_1402a4740(member);
}
}   // namespace f4m_140eb8a80

// @f4 0x140eb8aa0
namespace f4m_140eb8aa0 {
// FUN_140eb8aa0: passes the call on to the object held at +0xD00.
// src: reasoned (name unknown)
struct Inner_140eb8aa0 {
    uint64_t unk00;  // 00

    void FUN_1402aa9c0();
};

struct Object_140eb8aa0 {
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
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    Inner_140eb8aa0* inner;  // D00

    void FUN_140eb8aa0();
};

void Object_140eb8aa0::FUN_140eb8aa0()
{
    inner->FUN_1402aa9c0();
}
}   // namespace f4m_140eb8aa0

// @f4 0x140eb8ac0
namespace f4m_140eb8ac0 {
// src: PC_PDB_2019 0x140d74610
enum SEX
{
    SEX_NONE = -1
};

namespace BGSCharacterTint
{
namespace Template
{
// src: PC_PDB_2019 0x1402a4980
class Groups;
}

// src: PC_PDB_2019 0x1402a4980
class Entries
{
public:
    // src: PC_PDB_2019 0x1402a4980
    void SetEntryData(const Template::Groups& arGroups, unsigned short ausID, float afValue,
        unsigned int auiColor);
};
}

struct FaceData_140eb8ac0
{
    BGSCharacterTint::Template::Groups* tintGroups;
};

struct Race_140eb8ac0
{
    char unk00[0x698];
    FaceData_140eb8ac0* faceData[2];

    BGSCharacterTint::Template::Groups* GetTintGroups(SEX aeSex) const
    {
        return faceData[aeSex] ? faceData[aeSex]->tintGroups : 0;
    }
};

// src: PC_PDB_2019 0x140d74610
class Actor
{
public:
    SEX GetSex() const;  // src: PC_PDB_2019 0x140d74610
};

// src: PC_PDB_2019 0x140eb8ac0
class PlayerCharacter : public Actor
{
public:
    void SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor);

    char unk00[0xd00];
    BGSCharacterTint::Entries* pTintingData;
    char unkd08[8];
    Race_140eb8ac0* pCharGenRace;
};

// src: PC_PDB_2019 0x140eb8ac0
void PlayerCharacter::SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor)
{
    if (pCharGenRace)
    {
        BGSCharacterTint::Template::Groups* groups = pCharGenRace->GetTintGroups(GetSex());
        if (groups)
            pTintingData->SetEntryData(*groups, ausID, afValue, auiColor);
    }
}
}   // namespace f4m_140eb8ac0

// @f4 0x140eb8b40
namespace f4m_140eb8b40 {
// The process-wide manager pointer.  src: reasoned name
extern "C" void* DAT_1458d0898;

// Returns the current console object.  src: traced callee
extern "C" void* FUN_14204aad0();
// Tests the manager against the console object.  src: traced callee
extern "C" bool FUN_142042160(void* manager, void* object);
// Applies a float value to the sub-object.  src: traced callee
extern "C" void FUN_140c6c7d0(void* object, float value);

// The manager layout; only the count at +0x1e0 is read.  src: reasoned name
struct Manager {
    uint8_t m_pad00[0x1e0];
    uint32_t m_count1e0;  // +0x1e0
};

// The owner object; only the flag at +0xb6c is read.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0xb6c];
    uint32_t m_fieldB6C;  // +0xb6c
};

// src: reasoned name — refreshes the owner's sub-object when the manager allows.
void FUN_140eb8b40(Owner* self)
{
    Manager* manager = (Manager*)DAT_1458d0898;

    if (manager->m_count1e0 > 0)
    {
        if (self->m_fieldB6C != 0)
            return;

        if (FUN_142042160(manager, FUN_14204aad0()))
            return;

        FUN_140c6c7d0((char*)self + 0x110, 0.0f);
    }
}
}   // namespace f4m_140eb8b40

// @f4 0x140eb8ba0
namespace f4m_140eb8ba0 {
extern "C" void* DAT_145a69a68;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a69a70;
extern "C" void* FUN_140c3e6e0(void* a, void* b);
extern "C" void FUN_140eebef0(void* a, void* b);

extern "C" void FUN_140eb8ba0(void* self, uint8_t value)
{
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0xCF1) = value;
    void* p = DAT_145a69a68;
    uint8_t local = value;
    if (p == nullptr) {
        p = FUN_140c3e6e0(&DAT_145a69a70, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a69a68 = p;
    }
    FUN_140eebef0(reinterpret_cast<uint8_t*>(p) + 0x10, &local);
}
}   // namespace f4m_140eb8ba0

// @f4 0x140eb8c00
namespace f4m_140eb8c00 {
struct Form;
Form* FUN_140152c90(uint32_t formId);

struct FormReferenceOwner {
    uint8_t objectState[0x9f0];
    uint32_t linkedFormId;

    Form* FUN_140eb8c00() const;
};

Form* FormReferenceOwner::FUN_140eb8c00() const
{
    const uint32_t formId = linkedFormId;
    return formId ? FUN_140152c90(formId) : nullptr;
}
}   // namespace f4m_140eb8c00

// @f4 0x140eb8c20
namespace f4m_140eb8c20 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

struct Object
{
	char pad00[0x9f0];
	unsigned int u9f0;
	char pad9f4[0x40d];
	unsigned char ue01;
};



void FUN_140eb8c20(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned int v0 = apArg1->u14;
	apThis->ue01 = apThis->ue01 & 0xef;
	apThis->u9f0 = v0;
	return;
	}
	apThis->ue01 = apThis->ue01 & 0xef;
	apThis->u9f0 = 0;
}
}   // namespace f4m_140eb8c20

// @f4 0x140eb8df0
namespace f4m_140eb8df0 {
// The float getter.  src: traced callee
extern "C" float FUN_140d7a290(void* p);

// The comparison threshold.  src: reasoned name
extern "C" float DAT_143795d20;

// The object's virtual table; slot 254 is the predicate.  src: reasoned name
struct SelfVTable {
    void* m_pad000[254];
    bool (*m_pMethod254)(void* self);   // +0x7f0
};

// The object.  src: reasoned name
struct Self {
    SelfVTable* m_pVTable;   // +0x00
};

// Returns true when the object is active and its value exceeds the threshold.
bool FUN_140eb8df0(Self* self)
{
    if (!self->m_pVTable->m_pMethod254(self))
    {
        float threshold = DAT_143795d20;
        float value = FUN_140d7a290(self);
        if (value > threshold)
            return true;
    }

    return false;
}
}   // namespace f4m_140eb8df0

// @f4 0x140eb8e40
namespace f4m_140eb8e40 {
// Starts the power attack cooldown: the timer takes the cooldown setting's value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_143726768;   // the cooldown setting's value

// src: RTTI (PlayerCharacter); powerAttackTimer after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    void FUN_140eb8e40();

    unsigned char unknown008[0xB94];
    float powerAttackTimer;   // B9C
};

void PlayerCharacter::FUN_140eb8e40()
{
    powerAttackTimer = DAT_143726768;
}
}   // namespace f4m_140eb8e40

// @f4 0x140eb8e60
namespace f4m_140eb8e60 {
// Whether the power attack is cooling down: its timer is above zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (PlayerCharacter); powerAttackTimer after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    bool FUN_140eb8e60() const;

    unsigned char unknown008[0xB94];
    float powerAttackTimer;   // B9C
};

bool PlayerCharacter::FUN_140eb8e60() const
{
    return !(powerAttackTimer <= 0.0f);
}
}   // namespace f4m_140eb8e60

// @f4 0x140eb8e80
namespace f4m_140eb8e80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (BSIntrusiveRefCounted: the reference count first)
struct PlayerSharedData {
    volatile long refCount;  // 00
};
void FUN_140080790(PlayerSharedData* data) throw();  // the data's destructor

// src: modding community (BSTSmartPointer: copying takes a reference, the last release destroys and frees it)
struct PlayerSharedPointer {
    PlayerSharedData* object;

    PlayerSharedPointer(const PlayerSharedPointer& other) throw() : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~PlayerSharedPointer() throw()
    {
        PlayerSharedData* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            FUN_140080790(released);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(released, false);
        }
    }
};

// src: reasoned layout from this function: the form (type byte at +0x1A, a kind byte at +0x2CF)
struct PlayerItemForm {
    uint8_t unk000[0x1a];
    uint8_t formType;    // 1A
    uint8_t unk01B[0x2b4];
    uint8_t kind;        // 2CF
};

// src: RTTI (.?AVPlayerCharacter@@); fields from this function
struct PlayerCharacterItemView {
    uint8_t unk000[0xda0];
    void* unkDA0;   // DA0 (cleared for kinds 10 and 11 of type 0x2B)
};

bool FUN_140dc0530(PlayerCharacterItemView* player, PlayerItemForm* form, PlayerSharedPointer data, void* extra,
                   bool flag, uint32_t count) throw();  // the base class's handler

// src: RTTI (slot 111 of PlayerCharacter's vtable); the function's name is not known. Clears +0xDA0 for a type-0x2B
// form of kind 10 or 11, then hands everything to the base class's handler.
bool FUN_140eb8e80(PlayerCharacterItemView* player, PlayerItemForm* form, PlayerSharedPointer data, void* extra,
                   bool flag, uint32_t count)
{
    if (player->unkDA0 && form->formType == 0x2b && static_cast<uint8_t>(form->kind - 10) <= 1) {
        player->unkDA0 = 0;
    }
    return FUN_140dc0530(player, form, data, extra, flag, count);
}
}   // namespace f4m_140eb8e80

// @f4 0x140eb8f40
namespace f4m_140eb8f40 {
// Worn armor changed: when the player has an inventory list, its cached weight is marked for recount and the change is handled as on any reference.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSInventoryList)
class BGSInventoryList
{
public:
    void FUN_1401ac9e0();   // marks the cached weight for recount
};

// src: RTTI (TESObjectREFR); inventoryList after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void FUN_140400470();   // the reference's own handling

    unsigned char unknown008[0xF0];
    BGSInventoryList* inventoryList;   // 0F8
};

// src: RTTI (PlayerCharacter; bases Actor, TESObjectREFR)
class PlayerCharacter : public TESObjectREFR
{
public:
    void FUN_140eb8f40();
};

void PlayerCharacter::FUN_140eb8f40()
{
    if (inventoryList)
    {
        inventoryList->FUN_1401ac9e0();
        TESObjectREFR::FUN_140400470();
    }
}
}   // namespace f4m_140eb8f40

// @f4 0x140eb8f80
namespace f4m_140eb8f80 {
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual void V210();
	virtual void V211();
	virtual void V212();
	virtual void V213();
	virtual void V214();
	virtual void V215();
	virtual void V216();
	virtual void V217();
	virtual void V218();
	virtual void V219();
	virtual void V220();
	virtual void V221();
	virtual void V222();
	virtual void V223();
	virtual void V224();
	virtual void V225();
	virtual void V226();
	virtual void V227();
	virtual void V228();
	virtual void V229();
	virtual void V230();
	virtual void V231();
	virtual void V232();
	virtual void V233();
	virtual void V234();
	virtual void V235();
	virtual void V236();
	virtual void V237();
	virtual void V238();
	virtual void V239();
	virtual void V240();
	virtual void V241();
	virtual void V242();
	virtual void V243();
	virtual void V244();
	virtual void V245();
	virtual void V246();
	virtual void V247();
	virtual void V248();
	virtual void V249();
	virtual void V250();
	virtual void V251();
	virtual void V252();
	virtual void V253();
	virtual void V254();
	virtual void V255();
	virtual void V256();
	virtual void V257();
	virtual void V258();
	virtual void V259();
	virtual void V260();
	virtual void V261();
	virtual void V262();
	virtual void V263();
	virtual void V264();
	virtual void V265();
	virtual void V266();
	virtual void V267();
	virtual void V268();
	virtual void V269();
	virtual void V270();
	virtual void V271();
	virtual void V272();
	virtual void V273();
	virtual void V274();
	virtual void V275();
	virtual void V276();
	virtual void V277();
	virtual void V278();
	virtual void V279();
	virtual void V280();
	virtual void V281();
	virtual void V282();
	virtual void V283();
	virtual void V284();
	virtual void V285();
	virtual void V286();
	virtual void V287();
	virtual void V288();
	virtual void V289();
	virtual void V290();
	virtual void V291();
	virtual void V292();
	virtual void V293();
	virtual void V294();
	virtual void V295();
	virtual void V296();
	virtual void V297();
	virtual void V298();
	virtual void V299();
	virtual void V300();
	virtual void V301();
	virtual void V302();
	virtual void V303();
	virtual void V304();
	virtual void V305();
	virtual void V306();
	virtual void V307();
	virtual void V308();
	virtual void V309();
	virtual unsigned __int64 V310(unsigned __int64);
	char pad08[0x2f8];
	unsigned __int64 u300;
	char pad308[0x720];
	unsigned __int64 ua28;
	unsigned int ua30;
	char pada34[0x3cc];
	unsigned char ue00;
};

void FUN_1405a55c0(unsigned __int64, unsigned int, unsigned int);
void FUN_140e2cc70(unsigned __int64, unsigned int);

void FUN_140eb8f80(Object* apThis)
{
	unsigned __int64 v0 = apThis->ua28;
	if (v0)
	{
	FUN_1405a55c0(v0, 0, 0);
	unsigned __int64 v1 = apThis->ua28;
	apThis->ua30 = 0;
	unsigned __int64 r1 = apThis->V310(v1);
	unsigned __int64 v2 = apThis->u300;
	apThis->ua28 = 0;
	unsigned __int64 v3 = r1;
	FUN_140e2cc70(v2, 0);
	}
	apThis->ue00 = apThis->ue00 & 0xfd;
}
}   // namespace f4m_140eb8f80

// @f4 0x140eb8ff0
namespace f4m_140eb8ff0 {
class PlayerCharacter;

// src: RTTI (slot 89 of PlayerCharacter's vtable); the function's name is not known. It returns false.
bool FUN_140eb8ff0(PlayerCharacter* object)
{
    return false;
}
}   // namespace f4m_140eb8ff0
