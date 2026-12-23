// src/f4staging/f4blk_140360000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14036a000
namespace f4m_14036a000 {
void FUN_140361190(void* apThis, void* apOut);

void FUN_14036a000(char* apThis)
{
	char acBuffer[8];
	FUN_140361190(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14036a000

// @f4 0x14036a020
namespace f4m_14036a020 {
struct UnkTarget_14036a020
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_14036a020
{
    UnkTarget_14036a020* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_14036a020
{
    unsigned int capacity;  // 0x00
    UnkSlot_14036a020* heapSlots;     // 0x08

    UnkSlot_14036a020* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_14036a020*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_14036a020
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_14036a020 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int FUN_14036a020(UnkSlotList_14036a020* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_14036a020* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_14036a020

// @f4 0x14036a0c0
namespace f4m_14036a0c0 {
extern "C" void FUN_14036c5e0(char*, int, unsigned char);
void FUN_14036a0c0(char* self, int a) { FUN_14036c5e0(self + 0x100, a, 1); }
}   // namespace f4m_14036a0c0

// @f4 0x14036a0d0
namespace f4m_14036a0d0 {
extern "C" void FUN_14036c6d0(char*, int, unsigned char);
void FUN_14036a0d0(char* self, int a) { FUN_14036c6d0(self + 0x100, a, 1); }
}   // namespace f4m_14036a0d0

// @f4 0x14036a0e0
namespace f4m_14036a0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_14036f5e0(void*);

void FUN_14036a0e0(Object* apArg1)
{
    FUN_14036f5e0(&apArg1->m200);
}
}   // namespace f4m_14036a0e0

// @f4 0x14036a0f0
namespace f4m_14036a0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_14036f9c0(void*);

void FUN_14036a0f0(Object* apArg1)
{
    FUN_14036f9c0(&apArg1->m200);
}
}   // namespace f4m_14036a0f0

// @f4 0x14036a100
namespace f4m_14036a100 {
namespace BGSCombinedCellGeometryDB{class Data;struct DBTraits;}
namespace BSResource{
struct EntryBase{};
class EntryDBBaseUtil{public:enum TryFailAction{QueueFailure=1};static TryFailAction TryFailEntryAction(EntryBase*);};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits{struct CArgs;};
template<class T,class A>class Entry:public EntryBase{};
template<class T,class DB>class RHandleType{public:T* pEntry;RHandleType& operator=(T*);};
template<class T>class EntryQueue{public:unsigned char queueState[24];void Push(T*);};
template<class T,unsigned int N>struct EntryBucketQueue{EntryQueue<T> Buckets[N];volatile unsigned int uiStep;void Push(T* entry){unsigned int index=uiStep+N-1;index&=N-1;Buckets[index].Push(entry);}};
}
typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> CombinedDB;
typedef BSResource::Entry<BGSCombinedCellGeometryDB::Data*,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,CombinedDB>::CArgs> CombinedEntry;
struct CombinedDBABI{unsigned char priorDatabaseState[0x980];BSResource::EntryBucketQueue<CombinedEntry,128> FailureQueue;};
extern CombinedDBABI* DAT_1458e3f80;
template<class T>class BSTAtomicValue{public:T Value;};
namespace BGSCombinedCellGeometryDB{
class LoadTask{protected:virtual void DoOnCanceled();
 BSResource::RHandleType<CombinedEntry,CombinedDB>& DataHandle(){return *reinterpret_cast<BSResource::RHandleType<CombinedEntry,CombinedDB>*>(reinterpret_cast<char*>(this)+280);}
 const BSTAtomicValue<unsigned int>& QueuedTasks()const{return *reinterpret_cast<const BSTAtomicValue<unsigned int>*>(reinterpret_cast<const char*>(this)+300);}
};
// src: PC_PDB_2019 0x14036a100
void LoadTask::DoOnCanceled(){CombinedEntry* entry=DataHandle().pEntry;CombinedDBABI* database=DAT_1458e3f80;
 if(entry){if(BSResource::EntryDBBaseUtil::TryFailEntryAction(entry)==BSResource::EntryDBBaseUtil::QueueFailure)database->FailureQueue.Push(entry);DataHandle()=static_cast<CombinedEntry*>(0);}
 unsigned int spins=0;while(QueuedTasks().Value!=0){if(spins<10000){++spins;Sleep(0);}else Sleep(1);}
}
}
}   // namespace f4m_14036a100

// @f4 0x14036a1b0
namespace f4m_14036a1b0 {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xc0];
	unsigned int uc0;
	char padc4[0x54];
	Member118_Object k118;
};

extern unsigned __int64 DAT_145fff088;
extern unsigned __int64 DAT_1458e3f80;
void FUN_141ca39b0(unsigned __int64, Object*);
void FUN_1403683c0(unsigned __int64, void*);

void FUN_14036a1b0(Object* apThis)
{
	if (apThis->uc0)
	{
	unsigned __int64 v0 = DAT_145fff088;
	FUN_141ca39b0(v0, apThis);
	return;
	}
	FUN_1403683c0(DAT_1458e3f80, &apThis->k118);
}
}   // namespace f4m_14036a1b0

// @f4 0x14036a1e0
namespace f4m_14036a1e0 {
void FUN_140361290(void* apThis, int* apValue);

void FUN_14036a1e0(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_140361290(apThis, &iValue);
}
}   // namespace f4m_14036a1e0

// @f4 0x14036a200
namespace f4m_14036a200 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458d08a8;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_14036a200(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1458d08a8, field, object->unknown00f);
}
}   // namespace f4m_14036a200

// @f4 0x14036a220
namespace f4m_14036a220 {
// A plugin file; its name follows the header data.
struct TESFile
{
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    char fileName[0x104];
};

struct TESDataHandler
{
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t unk0DC;
    uint32_t unk0E0;
    uint32_t unk0E4;
    uint32_t unk0E8;
    uint32_t unk0EC;
    uint32_t unk0F0;
    uint32_t unk0F4;
    uint32_t unk0F8;
    uint32_t unk0FC;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10C;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14C;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15C;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16C;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17C;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18C;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19C;
    uint32_t unk1A0;
    uint32_t unk1A4;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint32_t unk1B0;
    uint32_t unk1B4;
    uint32_t unk1B8;
    uint32_t unk1BC;
    uint32_t unk1C0;
    uint32_t unk1C4;
    uint32_t unk1C8;
    uint32_t unk1CC;
    uint32_t unk1D0;
    uint32_t unk1D4;
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint32_t unk1E0;
    uint32_t unk1E4;
    uint32_t unk1E8;
    uint32_t unk1EC;
    uint32_t unk1F0;
    uint32_t unk1F4;
    uint32_t unk1F8;
    uint32_t unk1FC;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20C;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21C;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22C;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23C;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24C;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25C;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26C;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27C;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28C;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29C;
    uint32_t unk2A0;
    uint32_t unk2A4;
    uint32_t unk2A8;
    uint32_t unk2AC;
    uint32_t unk2B0;
    uint32_t unk2B4;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
    uint32_t unk2C4;
    uint32_t unk2C8;
    uint32_t unk2CC;
    uint32_t unk2D0;
    uint32_t unk2D4;
    uint32_t unk2D8;
    uint32_t unk2DC;
    uint32_t unk2E0;
    uint32_t unk2E4;
    uint32_t unk2E8;
    uint32_t unk2EC;
    uint32_t unk2F0;
    uint32_t unk2F4;
    uint32_t unk2F8;
    uint32_t unk2FC;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30C;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31C;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32C;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33C;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34C;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35C;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t unk36C;
    uint32_t unk370;
    uint32_t unk374;
    uint32_t unk378;
    uint32_t unk37C;
    uint32_t unk380;
    uint32_t unk384;
    uint32_t unk388;
    uint32_t unk38C;
    uint32_t unk390;
    uint32_t unk394;
    uint32_t unk398;
    uint32_t unk39C;
    uint32_t unk3A0;
    uint32_t unk3A4;
    uint32_t unk3A8;
    uint32_t unk3AC;
    uint32_t unk3B0;
    uint32_t unk3B4;
    uint32_t unk3B8;
    uint32_t unk3BC;
    uint32_t unk3C0;
    uint32_t unk3C4;
    uint32_t unk3C8;
    uint32_t unk3CC;
    uint32_t unk3D0;
    uint32_t unk3D4;
    uint32_t unk3D8;
    uint32_t unk3DC;
    uint32_t unk3E0;
    uint32_t unk3E4;
    uint32_t unk3E8;
    uint32_t unk3EC;
    uint32_t unk3F0;
    uint32_t unk3F4;
    uint32_t unk3F8;
    uint32_t unk3FC;
    uint32_t unk400;
    uint32_t unk404;
    uint32_t unk408;
    uint32_t unk40C;
    uint32_t unk410;
    uint32_t unk414;
    uint32_t unk418;
    uint32_t unk41C;
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;
    uint32_t unk42C;
    uint32_t unk430;
    uint32_t unk434;
    uint32_t unk438;
    uint32_t unk43C;
    uint32_t unk440;
    uint32_t unk444;
    uint32_t unk448;
    uint32_t unk44C;
    uint32_t unk450;
    uint32_t unk454;
    uint32_t unk458;
    uint32_t unk45C;
    uint32_t unk460;
    uint32_t unk464;
    uint32_t unk468;
    uint32_t unk46C;
    uint32_t unk470;
    uint32_t unk474;
    uint32_t unk478;
    uint32_t unk47C;
    uint32_t unk480;
    uint32_t unk484;
    uint32_t unk488;
    uint32_t unk48C;
    uint32_t unk490;
    uint32_t unk494;
    uint32_t unk498;
    uint32_t unk49C;
    uint32_t unk4A0;
    uint32_t unk4A4;
    uint32_t unk4A8;
    uint32_t unk4AC;
    uint32_t unk4B0;
    uint32_t unk4B4;
    uint32_t unk4B8;
    uint32_t unk4BC;
    uint32_t unk4C0;
    uint32_t unk4C4;
    uint32_t unk4C8;
    uint32_t unk4CC;
    uint32_t unk4D0;
    uint32_t unk4D4;
    uint32_t unk4D8;
    uint32_t unk4DC;
    uint32_t unk4E0;
    uint32_t unk4E4;
    uint32_t unk4E8;
    uint32_t unk4EC;
    uint32_t unk4F0;
    uint32_t unk4F4;
    uint32_t unk4F8;
    uint32_t unk4FC;
    uint32_t unk500;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50C;
    uint32_t unk510;
    uint32_t unk514;
    uint32_t unk518;
    uint32_t unk51C;
    uint32_t unk520;
    uint32_t unk524;
    uint32_t unk528;
    uint32_t unk52C;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53C;
    uint32_t unk540;
    uint32_t unk544;
    uint32_t unk548;
    uint32_t unk54C;
    uint32_t unk550;
    uint32_t unk554;
    uint32_t unk558;
    uint32_t unk55C;
    uint32_t unk560;
    uint32_t unk564;
    uint32_t unk568;
    uint32_t unk56C;
    uint32_t unk570;
    uint32_t unk574;
    uint32_t unk578;
    uint32_t unk57C;
    uint32_t unk580;
    uint32_t unk584;
    uint32_t unk588;
    uint32_t unk58C;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint32_t unk59C;
    uint32_t unk5A0;
    uint32_t unk5A4;
    uint32_t unk5A8;
    uint32_t unk5AC;
    uint32_t unk5B0;
    uint32_t unk5B4;
    uint32_t unk5B8;
    uint32_t unk5BC;
    uint32_t unk5C0;
    uint32_t unk5C4;
    uint32_t unk5C8;
    uint32_t unk5CC;
    uint32_t unk5D0;
    uint32_t unk5D4;
    uint32_t unk5D8;
    uint32_t unk5DC;
    uint32_t unk5E0;
    uint32_t unk5E4;
    uint32_t unk5E8;
    uint32_t unk5EC;
    uint32_t unk5F0;
    uint32_t unk5F4;
    uint32_t unk5F8;
    uint32_t unk5FC;
    uint32_t unk600;
    uint32_t unk604;
    uint32_t unk608;
    uint32_t unk60C;
    uint32_t unk610;
    uint32_t unk614;
    uint32_t unk618;
    uint32_t unk61C;
    uint32_t unk620;
    uint32_t unk624;
    uint32_t unk628;
    uint32_t unk62C;
    uint32_t unk630;
    uint32_t unk634;
    uint32_t unk638;
    uint32_t unk63C;
    uint32_t unk640;
    uint32_t unk644;
    uint32_t unk648;
    uint32_t unk64C;
    uint32_t unk650;
    uint32_t unk654;
    uint32_t unk658;
    uint32_t unk65C;
    uint32_t unk660;
    uint32_t unk664;
    uint32_t unk668;
    uint32_t unk66C;
    uint32_t unk670;
    uint32_t unk674;
    uint32_t unk678;
    uint32_t unk67C;
    uint32_t unk680;
    uint32_t unk684;
    uint32_t unk688;
    uint32_t unk68C;
    uint32_t unk690;
    uint32_t unk694;
    uint32_t unk698;
    uint32_t unk69C;
    uint32_t unk6A0;
    uint32_t unk6A4;
    uint32_t unk6A8;
    uint32_t unk6AC;
    uint32_t unk6B0;
    uint32_t unk6B4;
    uint32_t unk6B8;
    uint32_t unk6BC;
    uint32_t unk6C0;
    uint32_t unk6C4;
    uint32_t unk6C8;
    uint32_t unk6CC;
    uint32_t unk6D0;
    uint32_t unk6D4;
    uint32_t unk6D8;
    uint32_t unk6DC;
    uint32_t unk6E0;
    uint32_t unk6E4;
    uint32_t unk6E8;
    uint32_t unk6EC;
    uint32_t unk6F0;
    uint32_t unk6F4;
    uint32_t unk6F8;
    uint32_t unk6FC;
    uint32_t unk700;
    uint32_t unk704;
    uint32_t unk708;
    uint32_t unk70C;
    uint32_t unk710;
    uint32_t unk714;
    uint32_t unk718;
    uint32_t unk71C;
    uint32_t unk720;
    uint32_t unk724;
    uint32_t unk728;
    uint32_t unk72C;
    uint32_t unk730;
    uint32_t unk734;
    uint32_t unk738;
    uint32_t unk73C;
    uint32_t unk740;
    uint32_t unk744;
    uint32_t unk748;
    uint32_t unk74C;
    uint32_t unk750;
    uint32_t unk754;
    uint32_t unk758;
    uint32_t unk75C;
    uint32_t unk760;
    uint32_t unk764;
    uint32_t unk768;
    uint32_t unk76C;
    uint32_t unk770;
    uint32_t unk774;
    uint32_t unk778;
    uint32_t unk77C;
    uint32_t unk780;
    uint32_t unk784;
    uint32_t unk788;
    uint32_t unk78C;
    uint32_t unk790;
    uint32_t unk794;
    uint32_t unk798;
    uint32_t unk79C;
    uint32_t unk7A0;
    uint32_t unk7A4;
    uint32_t unk7A8;
    uint32_t unk7AC;
    uint32_t unk7B0;
    uint32_t unk7B4;
    uint32_t unk7B8;
    uint32_t unk7BC;
    uint32_t unk7C0;
    uint32_t unk7C4;
    uint32_t unk7C8;
    uint32_t unk7CC;
    uint32_t unk7D0;
    uint32_t unk7D4;
    uint32_t unk7D8;
    uint32_t unk7DC;
    uint32_t unk7E0;
    uint32_t unk7E4;
    uint32_t unk7E8;
    uint32_t unk7EC;
    uint32_t unk7F0;
    uint32_t unk7F4;
    uint32_t unk7F8;
    uint32_t unk7FC;
    uint32_t unk800;
    uint32_t unk804;
    uint32_t unk808;
    uint32_t unk80C;
    uint32_t unk810;
    uint32_t unk814;
    uint32_t unk818;
    uint32_t unk81C;
    uint32_t unk820;
    uint32_t unk824;
    uint32_t unk828;
    uint32_t unk82C;
    uint32_t unk830;
    uint32_t unk834;
    uint32_t unk838;
    uint32_t unk83C;
    uint32_t unk840;
    uint32_t unk844;
    uint32_t unk848;
    uint32_t unk84C;
    uint32_t unk850;
    uint32_t unk854;
    uint32_t unk858;
    uint32_t unk85C;
    uint32_t unk860;
    uint32_t unk864;
    uint32_t unk868;
    uint32_t unk86C;
    uint32_t unk870;
    uint32_t unk874;
    uint32_t unk878;
    uint32_t unk87C;
    uint32_t unk880;
    uint32_t unk884;
    uint32_t unk888;
    uint32_t unk88C;
    uint32_t unk890;
    uint32_t unk894;
    uint32_t unk898;
    uint32_t unk89C;
    uint32_t unk8A0;
    uint32_t unk8A4;
    uint32_t unk8A8;
    uint32_t unk8AC;
    uint32_t unk8B0;
    uint32_t unk8B4;
    uint32_t unk8B8;
    uint32_t unk8BC;
    uint32_t unk8C0;
    uint32_t unk8C4;
    uint32_t unk8C8;
    uint32_t unk8CC;
    uint32_t unk8D0;
    uint32_t unk8D4;
    uint32_t unk8D8;
    uint32_t unk8DC;
    uint32_t unk8E0;
    uint32_t unk8E4;
    uint32_t unk8E8;
    uint32_t unk8EC;
    uint32_t unk8F0;
    uint32_t unk8F4;
    uint32_t unk8F8;
    uint32_t unk8FC;
    uint32_t unk900;
    uint32_t unk904;
    uint32_t unk908;
    uint32_t unk90C;
    uint32_t unk910;
    uint32_t unk914;
    uint32_t unk918;
    uint32_t unk91C;
    uint32_t unk920;
    uint32_t unk924;
    uint32_t unk928;
    uint32_t unk92C;
    uint32_t unk930;
    uint32_t unk934;
    uint32_t unk938;
    uint32_t unk93C;
    uint32_t unk940;
    uint32_t unk944;
    uint32_t unk948;
    uint32_t unk94C;
    uint32_t unk950;
    uint32_t unk954;
    uint32_t unk958;
    uint32_t unk95C;
    uint32_t unk960;
    uint32_t unk964;
    uint32_t unk968;
    uint32_t unk96C;
    uint32_t unk970;
    uint32_t unk974;
    uint32_t unk978;
    uint32_t unk97C;
    uint32_t unk980;
    uint32_t unk984;
    uint32_t unk988;
    uint32_t unk98C;
    uint32_t unk990;
    uint32_t unk994;
    uint32_t unk998;
    uint32_t unk99C;
    uint32_t unk9A0;
    uint32_t unk9A4;
    uint32_t unk9A8;
    uint32_t unk9AC;
    uint32_t unk9B0;
    uint32_t unk9B4;
    uint32_t unk9B8;
    uint32_t unk9BC;
    uint32_t unk9C0;
    uint32_t unk9C4;
    uint32_t unk9C8;
    uint32_t unk9CC;
    uint32_t unk9D0;
    uint32_t unk9D4;
    uint32_t unk9D8;
    uint32_t unk9DC;
    uint32_t unk9E0;
    uint32_t unk9E4;
    uint32_t unk9E8;
    uint32_t unk9EC;
    uint32_t unk9F0;
    uint32_t unk9F4;
    uint32_t unk9F8;
    uint32_t unk9FC;
    uint32_t unkA00;
    uint32_t unkA04;
    uint32_t unkA08;
    uint32_t unkA0C;
    uint32_t unkA10;
    uint32_t unkA14;
    uint32_t unkA18;
    uint32_t unkA1C;
    uint32_t unkA20;
    uint32_t unkA24;
    uint32_t unkA28;
    uint32_t unkA2C;
    uint32_t unkA30;
    uint32_t unkA34;
    uint32_t unkA38;
    uint32_t unkA3C;
    uint32_t unkA40;
    uint32_t unkA44;
    uint32_t unkA48;
    uint32_t unkA4C;
    uint32_t unkA50;
    uint32_t unkA54;
    uint32_t unkA58;
    uint32_t unkA5C;
    uint32_t unkA60;
    uint32_t unkA64;
    uint32_t unkA68;
    uint32_t unkA6C;
    uint32_t unkA70;
    uint32_t unkA74;
    uint32_t unkA78;
    uint32_t unkA7C;
    uint32_t unkA80;
    uint32_t unkA84;
    uint32_t unkA88;
    uint32_t unkA8C;
    uint32_t unkA90;
    uint32_t unkA94;
    uint32_t unkA98;
    uint32_t unkA9C;
    uint32_t unkAA0;
    uint32_t unkAA4;
    uint32_t unkAA8;
    uint32_t unkAAC;
    uint32_t unkAB0;
    uint32_t unkAB4;
    uint32_t unkAB8;
    uint32_t unkABC;
    uint32_t unkAC0;
    uint32_t unkAC4;
    uint32_t unkAC8;
    uint32_t unkACC;
    uint32_t unkAD0;
    uint32_t unkAD4;
    uint32_t unkAD8;
    uint32_t unkADC;
    uint32_t unkAE0;
    uint32_t unkAE4;
    uint32_t unkAE8;
    uint32_t unkAEC;
    uint32_t unkAF0;
    uint32_t unkAF4;
    uint32_t unkAF8;
    uint32_t unkAFC;
    uint32_t unkB00;
    uint32_t unkB04;
    uint32_t unkB08;
    uint32_t unkB0C;
    uint32_t unkB10;
    uint32_t unkB14;
    uint32_t unkB18;
    uint32_t unkB1C;
    uint32_t unkB20;
    uint32_t unkB24;
    uint32_t unkB28;
    uint32_t unkB2C;
    uint32_t unkB30;
    uint32_t unkB34;
    uint32_t unkB38;
    uint32_t unkB3C;
    uint32_t unkB40;
    uint32_t unkB44;
    uint32_t unkB48;
    uint32_t unkB4C;
    uint32_t unkB50;
    uint32_t unkB54;
    uint32_t unkB58;
    uint32_t unkB5C;
    uint32_t unkB60;
    uint32_t unkB64;
    uint32_t unkB68;
    uint32_t unkB6C;
    uint32_t unkB70;
    uint32_t unkB74;
    uint32_t unkB78;
    uint32_t unkB7C;
    uint32_t unkB80;
    uint32_t unkB84;
    uint32_t unkB88;
    uint32_t unkB8C;
    uint32_t unkB90;
    uint32_t unkB94;
    uint32_t unkB98;
    uint32_t unkB9C;
    uint32_t unkBA0;
    uint32_t unkBA4;
    uint32_t unkBA8;
    uint32_t unkBAC;
    uint32_t unkBB0;
    uint32_t unkBB4;
    uint32_t unkBB8;
    uint32_t unkBBC;
    uint32_t unkBC0;
    uint32_t unkBC4;
    uint32_t unkBC8;
    uint32_t unkBCC;
    uint32_t unkBD0;
    uint32_t unkBD4;
    uint32_t unkBD8;
    uint32_t unkBDC;
    uint32_t unkBE0;
    uint32_t unkBE4;
    uint32_t unkBE8;
    uint32_t unkBEC;
    uint32_t unkBF0;
    uint32_t unkBF4;
    uint32_t unkBF8;
    uint32_t unkBFC;
    uint32_t unkC00;
    uint32_t unkC04;
    uint32_t unkC08;
    uint32_t unkC0C;
    uint32_t unkC10;
    uint32_t unkC14;
    uint32_t unkC18;
    uint32_t unkC1C;
    uint32_t unkC20;
    uint32_t unkC24;
    uint32_t unkC28;
    uint32_t unkC2C;
    uint32_t unkC30;
    uint32_t unkC34;
    uint32_t unkC38;
    uint32_t unkC3C;
    uint32_t unkC40;
    uint32_t unkC44;
    uint32_t unkC48;
    uint32_t unkC4C;
    uint32_t unkC50;
    uint32_t unkC54;
    uint32_t unkC58;
    uint32_t unkC5C;
    uint32_t unkC60;
    uint32_t unkC64;
    uint32_t unkC68;
    uint32_t unkC6C;
    uint32_t unkC70;
    uint32_t unkC74;
    uint32_t unkC78;
    uint32_t unkC7C;
    uint32_t unkC80;
    uint32_t unkC84;
    uint32_t unkC88;
    uint32_t unkC8C;
    uint32_t unkC90;
    uint32_t unkC94;
    uint32_t unkC98;
    uint32_t unkC9C;
    uint32_t unkCA0;
    uint32_t unkCA4;
    uint32_t unkCA8;
    uint32_t unkCAC;
    uint32_t unkCB0;
    uint32_t unkCB4;
    uint32_t unkCB8;
    uint32_t unkCBC;
    uint32_t unkCC0;
    uint32_t unkCC4;
    uint32_t unkCC8;
    uint32_t unkCCC;
    uint32_t unkCD0;
    uint32_t unkCD4;
    uint32_t unkCD8;
    uint32_t unkCDC;
    uint32_t unkCE0;
    uint32_t unkCE4;
    uint32_t unkCE8;
    uint32_t unkCEC;
    uint32_t unkCF0;
    uint32_t unkCF4;
    uint32_t unkCF8;
    uint32_t unkCFC;
    uint32_t unkD00;
    uint32_t unkD04;
    uint32_t unkD08;
    uint32_t unkD0C;
    uint32_t unkD10;
    uint32_t unkD14;
    uint32_t unkD18;
    uint32_t unkD1C;
    uint32_t unkD20;
    uint32_t unkD24;
    uint32_t unkD28;
    uint32_t unkD2C;
    uint32_t unkD30;
    uint32_t unkD34;
    uint32_t unkD38;
    uint32_t unkD3C;
    uint32_t unkD40;
    uint32_t unkD44;
    uint32_t unkD48;
    uint32_t unkD4C;
    uint32_t unkD50;
    uint32_t unkD54;
    uint32_t unkD58;
    uint32_t unkD5C;
    uint32_t unkD60;
    uint32_t unkD64;
    uint32_t unkD68;
    uint32_t unkD6C;
    uint32_t unkD70;
    uint32_t unkD74;
    uint32_t unkD78;
    uint32_t unkD7C;
    uint32_t unkD80;
    uint32_t unkD84;
    uint32_t unkD88;
    uint32_t unkD8C;
    uint32_t unkD90;
    uint32_t unkD94;
    uint32_t unkD98;
    uint32_t unkD9C;
    uint32_t unkDA0;
    uint32_t unkDA4;
    uint32_t unkDA8;
    uint32_t unkDAC;
    uint32_t unkDB0;
    uint32_t unkDB4;
    uint32_t unkDB8;
    uint32_t unkDBC;
    uint32_t unkDC0;
    uint32_t unkDC4;
    uint32_t unkDC8;
    uint32_t unkDCC;
    uint32_t unkDD0;
    uint32_t unkDD4;
    uint32_t unkDD8;
    uint32_t unkDDC;
    uint32_t unkDE0;
    uint32_t unkDE4;
    uint32_t unkDE8;
    uint32_t unkDEC;
    uint32_t unkDF0;
    uint32_t unkDF4;
    uint32_t unkDF8;
    uint32_t unkDFC;
    uint32_t unkE00;
    uint32_t unkE04;
    uint32_t unkE08;
    uint32_t unkE0C;
    uint32_t unkE10;
    uint32_t unkE14;
    uint32_t unkE18;
    uint32_t unkE1C;
    uint32_t unkE20;
    uint32_t unkE24;
    uint32_t unkE28;
    uint32_t unkE2C;
    uint32_t unkE30;
    uint32_t unkE34;
    uint32_t unkE38;
    uint32_t unkE3C;
    uint32_t unkE40;
    uint32_t unkE44;
    uint32_t unkE48;
    uint32_t unkE4C;
    uint32_t unkE50;
    uint32_t unkE54;
    uint32_t unkE58;
    uint32_t unkE5C;
    uint32_t unkE60;
    uint32_t unkE64;
    uint32_t unkE68;
    uint32_t unkE6C;
    uint32_t unkE70;
    uint32_t unkE74;
    uint32_t unkE78;
    uint32_t unkE7C;
    uint32_t unkE80;
    uint32_t unkE84;
    uint32_t unkE88;
    uint32_t unkE8C;
    uint32_t unkE90;
    uint32_t unkE94;
    uint32_t unkE98;
    uint32_t unkE9C;
    uint32_t unkEA0;
    uint32_t unkEA4;
    uint32_t unkEA8;
    uint32_t unkEAC;
    uint32_t unkEB0;
    uint32_t unkEB4;
    uint32_t unkEB8;
    uint32_t unkEBC;
    uint32_t unkEC0;
    uint32_t unkEC4;
    uint32_t unkEC8;
    uint32_t unkECC;
    uint32_t unkED0;
    uint32_t unkED4;
    uint32_t unkED8;
    uint32_t unkEDC;
    uint32_t unkEE0;
    uint32_t unkEE4;
    uint32_t unkEE8;
    uint32_t unkEEC;
    uint32_t unkEF0;
    uint32_t unkEF4;
    uint32_t unkEF8;
    uint32_t unkEFC;
    uint32_t unkF00;
    uint32_t unkF04;
    uint32_t unkF08;
    uint32_t unkF0C;
    uint32_t unkF10;
    uint32_t unkF14;
    uint32_t unkF18;
    uint32_t unkF1C;
    uint32_t unkF20;
    uint32_t unkF24;
    uint32_t unkF28;
    uint32_t unkF2C;
    uint32_t unkF30;
    uint32_t unkF34;
    uint32_t unkF38;
    uint32_t unkF3C;
    uint32_t unkF40;
    uint32_t unkF44;
    uint32_t unkF48;
    uint32_t unkF4C;
    uint32_t unkF50;
    uint32_t unkF54;
    uint32_t unkF58;
    uint32_t unkF5C;
    uint32_t unkF60;
    uint32_t unkF64;
    uint32_t unkF68;
    uint32_t unkF6C;
    uint32_t unkF70;
    uint32_t unkF74;
    uint32_t unkF78;
    uint32_t unkF7C;
    uint32_t unkF80;
    uint32_t unkF84;
    uint32_t unkF88;
    uint32_t unkF8C;
    uint32_t unkF90;
    uint32_t unkF94;
    uint32_t unkF98;
    uint32_t unkF9C;
    uint32_t unkFA0;
    uint32_t unkFA4;
    uint32_t unkFA8;
    uint32_t unkFAC;
    uint32_t unkFB0;
    uint32_t unkFB4;
    uint32_t unkFB8;
    uint32_t unkFBC;
    TESFile** files;
    uint64_t fileCapacity;
    uint32_t fileCount;
    uint32_t unkFD4;
    TESFile** smallFiles;
    uint64_t smallFileCapacity;
    uint32_t smallFileCount;

    // The plugin a form identifier belongs to, or null.
    TESFile* GetFile(uint32_t formID)
    {
        uint32_t fileIndex = formID >> 24;
        if (fileIndex == 0xfe)
        {
            uint32_t smallIndex = (formID >> 12) & 0xfff;
            if (smallIndex < smallFileCount)
                return smallFiles[smallIndex];
        }
        else if (fileIndex < fileCount)
        {
            return files[fileIndex];
        }
        return 0;
    }
};

extern TESDataHandler* DAT_1458cf080;
extern const char DAT_142c4bc50[]; // path separator

int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);

// Identifiers of the combined meshes of a cell.
struct CombinedIdList
{
    uint32_t* entries;
    uint64_t capacity;
    uint32_t count;

    // Walks the identifiers in order.
    struct Iterator
    {
        uint32_t* position;

        explicit Iterator(uint32_t* start) : position(start) {}
        Iterator(const Iterator& other) : position(other.position) {}
        uint32_t& operator*() const { return *position; }
        Iterator& operator++()
        {
            ++position;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return position != other.position; }
    };

    Iterator begin()
    {
        uint32_t* start = 0;
        if (count)
            start = entries;
        return Iterator(start);
    }
    Iterator end() { return Iterator(count ? entries + count : 0); }

    // Calls the function on every identifier from the given position to the end.
    template <class Function> void ForEachFrom(Iterator first, Function function)
    {
        for (Iterator last = end(); first != last; ++first)
            function(*first);
    }
};

struct PrecombinedCell;

// Options passed with every mesh request; holds a counted reference to the cell.
struct MeshRequest
{
    uint32_t unk00;
    uint32_t priority;
    uint8_t queued : 1;
    uint8_t blocking : 1;
    uint8_t keepLoaded : 1;
    uint8_t precombined : 1;
    uint8_t physicsOnly : 1;
    uint8_t notify : 1;
    PrecombinedCell* cell;
};

struct PrecombinedCell
{
    // Destroys the cell, freeing its memory when asked.
    virtual void Destroy(uint32_t flags);

    uint32_t unk008;

    uint32_t unk00C;

    uint32_t unk010;

    uint32_t unk014;

    uint32_t unk018;

    uint32_t unk01C;

    uint32_t unk020;

    uint32_t unk024;

    uint32_t unk028;

    uint32_t unk02C;
    volatile long referenceCount;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unkC0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t unk0DC;
    uint32_t unk0E0;
    uint32_t unk0E4;
    uint32_t unk0E8;
    uint32_t unk0EC;
    uint32_t unk0F0;
    uint32_t unk0F4;
    uint32_t unk0F8;
    uint32_t unk0FC;
    CombinedIdList combinedIds;
    uint32_t unk118;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t formID;
    int32_t pendingMeshes;

    void FUN_14035c540(const char* path, MeshRequest* request);
    void FUN_14036a220();
};

// Requests every precombined mesh of the cell and its physics mesh.
void PrecombinedCell::FUN_14036a220()
{
    uint32_t objectID = formID;
    char directory[0x104];
    FUN_1400431d0(directory, sizeof(directory), "PreCombined");
    if (formID & 0xff000000)
    {
        TESDataHandler* dataHandler = DAT_1458cf080;
        objectID &= 0xffffff;
        TESFile* file = dataHandler->GetFile(formID);
        if (file)
        {
            strcat_s(directory, sizeof(directory), DAT_142c4bc50);
            strcat_s(directory, sizeof(directory), file->fileName);
        }
    }

    MeshRequest request;
    request.unk00 = 0;
    request.queued = 1;
    request.blocking = 0;
    request.keepLoaded = 1;
    request.precombined = 1;
    request.physicsOnly = 0;
    request.notify = 1;
    _InterlockedIncrement(&referenceCount);
    request.cell = this;
    request.priority = 2;

    char path[0x104];
    combinedIds.ForEachFrom(combinedIds.begin(), [&, objectID](uint32_t id)
    {
        FUN_1400431d0(path, sizeof(path), "%s\\%08X_%08X_OC.NIF", directory, objectID, id);
        FUN_14035c540(path, &request);
    });
    FUN_1400431d0(path, sizeof(path), "%s\\%08X_Physics.NIF", directory, objectID);
    FUN_14035c540(path, &request);

    pendingMeshes = unkC0 - 1;

    if (request.cell && _InterlockedDecrement(&request.cell->referenceCount) == 0)
        request.cell->Destroy(1);
}
}   // namespace f4m_14036a220

// @f4 0x14036a690
namespace f4m_14036a690 {
extern uint32_t DAT_145efe564;
extern uint32_t DAT_145efe574;
extern uint32_t DAT_145e4fcbc;
extern uint32_t DAT_145c0c3fc;
extern uint32_t DAT_14671ed74;

// Stand-in (Q5 flagged until include/ has the class).
struct Rt14036a690 {
    uint32_t f00;        // +0x00
    uint32_t f04;        // +0x04
};

extern Rt14036a690* FUN_14036d3e0();

int FUN_14036a690(int v)
{
    int r = 8;
    Rt14036a690* t = FUN_14036d3e0();
    if (v == (int)t->f04) {
        return r - 5;
    }
    if (v == (int)DAT_145efe564) {
        return 1;
    }
    if (v == (int)DAT_145efe574) {
        return 2;
    }
    if (v == (int)DAT_145e4fcbc) {
        return 5;
    }
    if (v == (int)DAT_145c0c3fc) {
        return 0;
    }
    if (v == (int)DAT_14671ed74) {
        r = 7;
    }
    return r;
}
}   // namespace f4m_14036a690

// @f4 0x14036a740
namespace f4m_14036a740 {
extern "C" void FUN_140361000(void* arg1, void* arg2);

extern "C" void FUN_14036a740(void* self)
{
    void* ptr = self;
    FUN_140361000((uint8_t*)self + 0x880, &ptr);
}
}   // namespace f4m_14036a740

// @f4 0x14036a760
namespace f4m_14036a760 {
extern "C" void FUN_140360f10(void* arg1, void* arg2);

extern "C" void FUN_14036a760(void* self)
{
    void* ptr = self;
    FUN_140360f10((uint8_t*)self + 0x90600, &ptr);
}
}   // namespace f4m_14036a760

// @f4 0x14036a780
namespace f4m_14036a780 {
extern "C" void FUN_140361000(void* target, void** pptr);

struct _14036a780_Inner {
    uint8_t arr[0x880];
    uint64_t target;
};

struct _14036a780_Obj {
    uint8_t pad00[0x100];
    _14036a780_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_14036a780(_14036a780_Obj* self, bool all) {
    if (all) {
        _14036a780_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            FUN_140361000(&p->target, &ptr);
        }
    } else {
        _14036a780_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_140361000(&p->target, &ptr);
    }
}
}   // namespace f4m_14036a780

// @f4 0x14036a800
namespace f4m_14036a800 {
// FUN_14036a800: BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>, virtual function
// slot 2. Posts the database's worker pool to the pool's own request queue.

struct RequestQueue
{
    void FUN_140361000(void** a_item);
};

struct WorkerPool
{
    unsigned char pad000[0x880];
    RequestQueue queue;
};

struct CellGeometryEntryDB
{
    virtual void Unk_00();

    void FUN_14036a800();

    unsigned char pad008[0xf8];
    WorkerPool pool;
};

void CellGeometryEntryDB::FUN_14036a800()
{
    WorkerPool* workers = &pool;
    void* item = workers;
    workers->queue.FUN_140361000(&item);
}
}   // namespace f4m_14036a800

// @f4 0x14036a830
namespace f4m_14036a830 {
// src: reasoned name (texture/render-target stream flush helper).

extern "C" void FUN_140360f10(void* stream, void** cursor);

void FUN_14036a830(uint8_t* self, bool allMips)
{
    if (allMips)
    {
        uint8_t* cursor = self + 0x100;
        uint8_t* stream = cursor + 0x90600;
        for (int i = 0; i < 4; i++)
            FUN_140360f10(stream, (void**)&cursor);
    }
    else
    {
        uint8_t* cursor = self + 0x100;
        FUN_140360f10(cursor + 0x90600, (void**)&cursor);
    }
}
}   // namespace f4m_14036a830

// @f4 0x14036a8b0
namespace f4m_14036a8b0 {
struct FUN_14036a8b0_Other
{
    uint8_t data[8];
};
struct FUN_14036a8b0_Part
{
    uint8_t             data[0x90600];
    FUN_14036a8b0_Other other; // +0x90600
};
void FUN_140360f10(FUN_14036a8b0_Other* other, FUN_14036a8b0_Part** part);

// Reasoned: hands a pointer to the big part (0x100) to the part that follows it.
struct FUN_14036a8b0_Object
{
    void FUN_14036a8b0();

    uint8_t             unk00[0x100];
    FUN_14036a8b0_Part  part;  // 0x100
};

void FUN_14036a8b0_Object::FUN_14036a8b0()
{
    FUN_14036a8b0_Part* p = &part;
    FUN_140360f10(&p->other, &p);
}
}   // namespace f4m_14036a8b0

// @f4 0x14036a8e0
namespace f4m_14036a8e0 {
void FUN_140361190(void* apThis, void* apOut);

void FUN_14036a8e0(char* apThis)
{
	char acBuffer[8];
	FUN_140361190(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14036a8e0

// @f4 0x14036a900
namespace f4m_14036a900 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_14036ea70(unsigned __int64, unsigned __int64);
void FUN_140365c90(Arg1*, unsigned int);

void FUN_14036a900(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	FUN_14036ea70(auiArg0 + 0x180, v0);
	FUN_140365c90(apArg1, 0);
}
}   // namespace f4m_14036a900

// @f4 0x14036a960
namespace f4m_14036a960 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits; } }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x14036a960
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_14036a960

// @f4 0x14036a9b0
namespace f4m_14036a9b0 {
// Stand-in for the object this getter reads; only its first field is known.
struct Unk14036A9B0 {
    int unk00;
};

// Returns the first field of the object.
int FUN_14036a9b0(Unk14036A9B0* obj) {
    return obj->unk00;
}
}   // namespace f4m_14036a9b0

// @f4 0x14036a9c0
namespace f4m_14036a9c0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    Entry unknown000[255];
    uint8_t unknownff0[0xc];
    uint32_t unknownffc;
};

bool FUN_14036a9c0(Container* object, uint32_t index, Entry* result)
{
    bool valid = index < (object->unknownffc & 0x7FFFFFFFu);
    if (valid)
    {
        *result = object->unknown000[index];
    }
    return valid;
}
}   // namespace f4m_14036a9c0

// @f4 0x14036a9f0
namespace f4m_14036a9f0 {
// FUN_14036a9f0: whether the 32-bit value at +0x12C is zero.
// src: reasoned (name unknown)
struct Object_14036a9f0 {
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
    uint32_t unk128;  // 128
    uint32_t value;  // 12C

    bool FUN_14036a9f0();
};

bool Object_14036a9f0::FUN_14036a9f0()
{
    return value == 0;
}
}   // namespace f4m_14036a9f0

// @f4 0x14036aa00
namespace f4m_14036aa00 {
extern int FormatTextBuffer(char *destination, uint64_t capacity,
                            const char *format, ...);
// src: STRING CombineObjectLoadTask; reasoned load-task diagnostic name.
bool FormatCombinedGeometryLoadTaskName(const void *task, char *destination,
                                        uint32_t capacity) {
  const uint8_t *data = static_cast<const uint8_t *>(task);
  FormatTextBuffer(destination, capacity, "CombineObjectLoadTask(%08X)-%u NIFs",
      *reinterpret_cast<const uint32_t *>(data + 0x134),
      *reinterpret_cast<const uint32_t *>(data + 0x110));
  return true;
}
}   // namespace f4m_14036aa00

// @f4 0x14036aa40
namespace f4m_14036aa40 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_14035f430(char* table, void* key, void (*callback)());
extern void FUN_14036c060();
extern void* FUN_1403670e0(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_14035ff00(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_14036aa40(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_14035f430(&owner->table, key, FUN_14036c060);
    } else {
        entry = FUN_1403670e0(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_14035ff00(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_14036aa40

// @f4 0x14036aaf0
namespace f4m_14036aaf0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_14035f7c0(char* table, void* key, void (*callback)());
extern void FUN_14036c070();
extern void* FUN_140367190(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_14035fb50(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_14036aaf0(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_14035f7c0(&owner->table, key, FUN_14036c070);
    } else {
        entry = FUN_140367190(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_14035fb50(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_14036aaf0

// @f4 0x14036acd0
namespace f4m_14036acd0 {
// BSTScatterTableEntry<uint, NiPointer<NiNode>>: one slot of the hash table.
struct UintNiPointerNiNodeEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiNodeEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<NiNode>: the counts of a hash table.
struct UintNiPointerNiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerNiNodeEntry* FUN_14036acd0(UintNiPointerNiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerNiNodeEntry* UintNiPointerNiNodeEntryKernel::FUN_14036acd0(UintNiPointerNiNodeEntry* entries)
{
    UintNiPointerNiNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14036acd0

// @f4 0x14036ad30
namespace f4m_14036ad30 {
// BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>: one slot of the hash table.
struct BSGeometryNiPointerBSFadeNodeEntry {
    void* key;
    void* value;
    BSGeometryNiPointerBSFadeNodeEntry* next;
};

// BSTScatterTableKernel for keys BSGeometry* and values NiPointer<BSFadeNode>: the counts of a hash table.
struct BSGeometryNiPointerBSFadeNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSGeometryNiPointerBSFadeNodeEntry* FUN_14036ad30(BSGeometryNiPointerBSFadeNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSGeometryNiPointerBSFadeNodeEntry* BSGeometryNiPointerBSFadeNodeEntryKernel::FUN_14036ad30(BSGeometryNiPointerBSFadeNodeEntry* entries)
{
    BSGeometryNiPointerBSFadeNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14036ad30

// @f4 0x14036ae00
namespace f4m_14036ae00 {
// addr: 0x14036ae00
// src: reasoned name

// A packed pair of 32-bit halves with trailing storage in the return slot.
struct Res_14036ae00 {
    uint32_t lo : 32;
    uint32_t hi : 32;
    uint32_t reserved0;
    uint32_t reserved1;
};

// The two halves of the stored id.
struct Id_14036ae00 {
    uint32_t lo : 32;
    uint32_t hi : 32;
};

// Source object: flags at the front and a 64-bit id at +0x8.
struct Source_14036ae00 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t id;
};

// Destination object: the id first, then an auxiliary value.
struct Key_14036ae00 {
    Id_14036ae00 id;
    uint32_t extra;
};

uint32_t FUN_1403721c0(uint32_t);
void FUN_141b6efb0(Res_14036ae00*, uint32_t, uint32_t);

// Builds the destination key from the source id and its flags.
void FUN_14036ae00(Source_14036ae00* src, Key_14036ae00* key) {
    uint32_t type = FUN_1403721c0(src->flags & 0x7f);
    uint32_t high = (uint32_t)(src->id >> 32);
    Res_14036ae00 res;
    FUN_141b6efb0(&res, (uint32_t)src->id, type);

    key->extra = high;
    uint64_t combined = ((uint64_t)res.hi << 32) | (uint32_t)res.lo;
    key->id.lo = (uint32_t)combined;
    key->id.hi = (uint32_t)(combined >> 32);
}
}   // namespace f4m_14036ae00

// @f4 0x14036aef0
namespace f4m_14036aef0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_14036aef0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14036aef0

// @f4 0x14036af80
namespace f4m_14036af80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f80;
extern SingletonSource DAT_1459747a0;
Singleton* FUN_140362c70(SingletonSource* source);

// Creates the global object on first use.
void FUN_14036af80()
{
    if (!DAT_1458e3f80)
        DAT_1458e3f80 = FUN_140362c70(&DAT_1459747a0);
}
}   // namespace f4m_14036af80

// @f4 0x14036afb0
namespace f4m_14036afb0 {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* FUN_140362ce0();
};

extern Registry DAT_1458e3fa0;
extern void* DAT_1458d08a8;  // cached entry

void FUN_14036afb0()
{
	if (!DAT_1458d08a8)
		DAT_1458d08a8 = DAT_1458e3fa0.FUN_140362ce0();
}
}   // namespace f4m_14036afb0

// @f4 0x14036afe0
namespace f4m_14036afe0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f88;
extern SingletonSource DAT_145975e30;
Singleton* FUN_140363cb0(SingletonSource* source);

// Creates the global object on first use.
void FUN_14036afe0()
{
    if (!DAT_1458e3f88)
        DAT_1458e3f88 = FUN_140363cb0(&DAT_145975e30);
}
}   // namespace f4m_14036afe0
