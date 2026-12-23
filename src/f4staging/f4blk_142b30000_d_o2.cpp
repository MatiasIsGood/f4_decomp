// src/f4staging/f4blk_142b30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b3d0a0
namespace f4m_142b3d0a0 {
extern float DAT_146594c94;
extern float DAT_146594c98;

void FUN_142b3d0a0()
{
    DAT_146594c98 = DAT_146594c94;
}
}   // namespace f4m_142b3d0a0

// @f4 0x142b3d0c0
namespace f4m_142b3d0c0 {
extern float DAT_146594c88;
extern float DAT_146594c8c;

void FUN_142b3d0c0()
{
    DAT_146594c8c = DAT_146594c88;
}
}   // namespace f4m_142b3d0c0

// @f4 0x142b3d0e0
namespace f4m_142b3d0e0 {
extern float DAT_146594c88;
extern float DAT_146594c90;

void FUN_142b3d0e0()
{
    DAT_146594c90 = DAT_146594c88;
}
}   // namespace f4m_142b3d0e0

// @f4 0x142b3d100
namespace f4m_142b3d100 {
class BSFixedString;

extern BSFixedString DAT_146594cd0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c03440();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryFlightFixedString()
{
    FUN_141b41d40(&DAT_146594cd0, "IMovementQueryFlight");
    FUN_142936bcc(FUN_142c03440);
}
}   // namespace f4m_142b3d100

// @f4 0x142b3d130
namespace f4m_142b3d130 {
extern float DAT_146594cb8;
extern float DAT_146594ce0;

void FUN_142b3d130()
{
    DAT_146594ce0 = DAT_146594cb8;
}
}   // namespace f4m_142b3d130

// @f4 0x142b3d150
namespace f4m_142b3d150 {
extern float DAT_146594cb8;
extern float DAT_142c494e8;
extern float DAT_146594cc4;

void FUN_142b3d150()
{
	DAT_146594cc4 = DAT_142c494e8 * DAT_146594cb8;
}
}   // namespace f4m_142b3d150

// @f4 0x142b3d170
namespace f4m_142b3d170 {
extern float DAT_1438a9cf8;
extern float DAT_146594cb8;

void FUN_142b3d170()
{
    DAT_146594cb8 = DAT_1438a9cf8;
}
}   // namespace f4m_142b3d170

// @f4 0x142b3d190
namespace f4m_142b3d190 {
extern float DAT_146594cb8;
extern float DAT_142c66a6c;
extern float DAT_146594ccc;

void FUN_142b3d190()
{
	DAT_146594ccc = DAT_142c66a6c * DAT_146594cb8;
}
}   // namespace f4m_142b3d190

// @f4 0x142b3d5e0
namespace f4m_142b3d5e0 {
extern float DAT_146594cc4;
extern float DAT_146594cc8;

void FUN_142b3d5e0()
{
    DAT_146594cc8 = DAT_146594cc4;
}
}   // namespace f4m_142b3d5e0

// @f4 0x142b3d600
namespace f4m_142b3d600 {
extern float DAT_146594cb8;
extern float DAT_146594cbc;

void FUN_142b3d600()
{
    DAT_146594cbc = DAT_146594cb8;
}
}   // namespace f4m_142b3d600

// @f4 0x142b3d620
namespace f4m_142b3d620 {
extern float DAT_146594cb8;
extern float DAT_146594cc0;

void FUN_142b3d620()
{
    DAT_146594cc0 = DAT_146594cb8;
}
}   // namespace f4m_142b3d620

// @f4 0x142b3d640
namespace f4m_142b3d640 {
extern float DAT_146594cf8;
extern float DAT_142c494e8;
extern float DAT_146594d04;

void FUN_142b3d640()
{
	DAT_146594d04 = DAT_142c494e8 * DAT_146594cf8;
}
}   // namespace f4m_142b3d640

// @f4 0x142b3d660
namespace f4m_142b3d660 {
extern float DAT_1438aa064;
extern float DAT_146594cf8;

void FUN_142b3d660()
{
    DAT_146594cf8 = DAT_1438aa064;
}
}   // namespace f4m_142b3d660

// @f4 0x142b3d7a0
namespace f4m_142b3d7a0 {
extern float DAT_146594d04;
extern float DAT_146594d08;

void FUN_142b3d7a0()
{
    DAT_146594d08 = DAT_146594d04;
}
}   // namespace f4m_142b3d7a0

// @f4 0x142b3d7c0
namespace f4m_142b3d7c0 {
extern float DAT_146594cf8;
extern float DAT_146594cfc;

void FUN_142b3d7c0()
{
    DAT_146594cfc = DAT_146594cf8;
}
}   // namespace f4m_142b3d7c0

// @f4 0x142b3d7e0
namespace f4m_142b3d7e0 {
extern float DAT_146594cf8;
extern float DAT_146594d00;

void FUN_142b3d7e0()
{
    DAT_146594d00 = DAT_146594cf8;
}
}   // namespace f4m_142b3d7e0

// @f4 0x142b3d800
namespace f4m_142b3d800 {
class BSFixedString;

extern BSFixedString DAT_146594d48;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c03650();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b3d800()
{
    FUN_141b41d40(&DAT_146594d48, "IMovementQueryActorAvoidance");
    FUN_142936bcc(FUN_142c03650);
}
}   // namespace f4m_142b3d800

// @f4 0x142b3d830
namespace f4m_142b3d830 {
extern float DAT_146594d2c;
extern float DAT_142c494e8;
extern float DAT_146594d38;

void FUN_142b3d830()
{
	DAT_146594d38 = DAT_142c494e8 * DAT_146594d2c;
}
}   // namespace f4m_142b3d830

// @f4 0x142b3d850
namespace f4m_142b3d850 {
extern float DAT_1438aa2f0;
extern float DAT_146594d2c;

void FUN_142b3d850()
{
    DAT_146594d2c = DAT_1438aa2f0;
}
}   // namespace f4m_142b3d850

// @f4 0x142b3d870
namespace f4m_142b3d870 {
extern float DAT_146594d2c;
extern float DAT_142c66a6c;
extern float DAT_146594d28;

void FUN_142b3d870()
{
	DAT_146594d28 = DAT_142c66a6c * DAT_146594d2c;
}
}   // namespace f4m_142b3d870

// @f4 0x142b3d9b0
namespace f4m_142b3d9b0 {
// dynamic initializer for 'bUseActorAvoidanceSC'  // src: PDB 1.10.155

extern unsigned int DAT_1467347b4;            // thread-local guard index
extern __declspec(thread) int DAT_146a8c9c0;  // dynamic-initialization guard
extern void* DAT_145edb528;                   // INISettingCollection instance
extern unsigned char DAT_1438aa328[];         // bUseActorAvoidanceSC setting

void FUN_140024120();                 // initialize the settings collection
__int64 FUN_142936bcc(__int64);       // register an atexit callback
void FUN_142c03680();                 // atexit destructor for the setting  // src: PDB 1.10.155

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 FUN_142b3d9b0()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();
    void* collection = DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1438aa328);

    __int64 destructor = (__int64)&FUN_142c03680;
    DAT_146a8c9c0 = savedGuard;
    return FUN_142936bcc(destructor);
}
}   // namespace f4m_142b3d9b0

// @f4 0x142b3db60
namespace f4m_142b3db60 {
extern float DAT_146594d38;
extern float DAT_146594d3c;

void FUN_142b3db60()
{
    DAT_146594d3c = DAT_146594d38;
}
}   // namespace f4m_142b3db60

// @f4 0x142b3de20
namespace f4m_142b3de20 {
extern float DAT_146594d2c;
extern float DAT_146594d30;

void FUN_142b3de20()
{
    DAT_146594d30 = DAT_146594d2c;
}
}   // namespace f4m_142b3de20

// @f4 0x142b3de40
namespace f4m_142b3de40 {
extern float DAT_146594d2c;
extern float DAT_146594d34;

void FUN_142b3de40()
{
    DAT_146594d34 = DAT_146594d2c;
}
}   // namespace f4m_142b3de40

// @f4 0x142b3de60
namespace f4m_142b3de60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438aa3d0;   // INISetting "iMaxActorsToAvoid:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c03900();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxActorsToAvoid:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxActorsToAvoid:Pathfinding" (the key of the setting at DAT_1438aa3d0)
void InitINISetting_iMaxActorsToAvoid_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438aa3d0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c03900);
}
}   // namespace f4m_142b3de60

// @f4 0x142b3dec0
namespace f4m_142b3dec0 {
extern float DAT_146594d60;
extern float DAT_142c494e8;
extern float DAT_146594d6c;

void FUN_142b3dec0()
{
	DAT_146594d6c = DAT_142c494e8 * DAT_146594d60;
}
}   // namespace f4m_142b3dec0

// @f4 0x142b3dee0
namespace f4m_142b3dee0 {
extern float DAT_146594d60;
extern float DAT_142c54434;
extern float DAT_146594d84;

void FUN_142b3dee0()
{
	DAT_146594d84 = DAT_142c54434 * DAT_146594d60;
}
}   // namespace f4m_142b3dee0

// @f4 0x142b3df00
namespace f4m_142b3df00 {
extern float DAT_1438aa6a8;
extern float DAT_146594d60;

void FUN_142b3df00()
{
    DAT_146594d60 = DAT_1438aa6a8;
}
}   // namespace f4m_142b3df00

// @f4 0x142b3df20
namespace f4m_142b3df20 {
extern float DAT_146594d60;
extern float DAT_142c66a6c;
extern float DAT_146594d80;

void FUN_142b3df20()
{
	DAT_146594d80 = DAT_142c66a6c * DAT_146594d60;
}
}   // namespace f4m_142b3df20

// @f4 0x142b3df40
namespace f4m_142b3df40 {
extern float DAT_146594d60;
extern float DAT_142c4cd98;
extern float DAT_146594d74;

void FUN_142b3df40()
{
	DAT_146594d74 = DAT_142c4cd98 * DAT_146594d60;
}
}   // namespace f4m_142b3df40

// @f4 0x142b3df60
namespace f4m_142b3df60 {
extern "C" char DAT_146594d88;
extern "C" unsigned int DAT_146594d90;
extern "C" void* DAT_146594d78;
extern "C" char DAT_1430346b0;
extern "C" char DAT_1430346f0;
extern "C" char DAT_143034708;
extern "C" char DAT_142c039d0;
extern "C" char DAT_142c03940;
extern "C" void FUN_141b41d40(void* str, const char* text);
extern "C" void FUN_142936bcc(void (*fn)());
extern "C" void* FUN_140282470();
extern "C" void FUN_141b10830(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool FUN_1402816e0(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void FUN_140282630(void* table);
extern "C" void FUN_1424e6dc0(unsigned char flags, const void* name);

void FUN_142b3df60()
{
	unsigned int guard = DAT_146594d90;
	if ((guard & 1) == 0)
	{
		DAT_146594d90 = guard | 1;
		FUN_141b41d40(&DAT_146594d88, &DAT_143034708);
		FUN_142936bcc((void (*)())&DAT_142c039d0);
	}

	void* factory = &DAT_1430346b0;
	DAT_146594d78 = factory;
	{
		void* factoryObj = &DAT_146594d78;
		void* table;
		{
			void* mgr = FUN_140282470();
			table = (char*)mgr + 8;
		}
		unsigned int crc;
		FUN_141b10830(&crc, *(unsigned __int64*)&DAT_146594d88, 0);
		unsigned int crcVal = crc;
		char functor;
		void** valueSlot = &factoryObj;
		while (!FUN_1402816e0(table, *(void**)((char*)table + 0x618), crcVal, &DAT_146594d88, valueSlot, &functor))
			FUN_140282630(table);
	}

	void* vt2 = &DAT_1430346f0;
	DAT_146594d78 = vt2;
	FUN_1424e6dc0(3, &DAT_146594d88);
	FUN_142936bcc((void (*)())&DAT_142c03940);
}
}   // namespace f4m_142b3df60
