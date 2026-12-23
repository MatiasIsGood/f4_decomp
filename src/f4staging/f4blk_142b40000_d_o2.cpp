// src/f4staging/f4blk_142b40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142b4d010
namespace f4m_142b4d010 {
extern unsigned char DAT_146723bc8[];
extern unsigned char DAT_146723bd8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0a2c0();

void FUN_142b4d010()
{
    FUN_141b10fd0(DAT_146723bc8);
    FUN_141b10d00(DAT_146723bd8);
    FUN_142936bcc(FUN_142c0a2c0);
}
}   // namespace f4m_142b4d010

// @f4 0x142b4d1f0
namespace f4m_142b4d1f0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_1438c99a0;   // INIPrefSetting "iDirShadowSplits:Display"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142c0a420();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iDirShadowSplits:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iDirShadowSplits:Display" (the key of the setting at DAT_1438c99a0)
void InitINIPrefSetting_iDirShadowSplits_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_1438c99a0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c0a420);
}
}   // namespace f4m_142b4d1f0

// @f4 0x142b4d250
namespace f4m_142b4d250 {
// FUN_142b4d250: static initialiser for a global pair of arrays: sets up both arrays' allocator
// and count parts and schedules the pair's destruction at exit.

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_base);
void FUN_142c0a460();
int FUN_142936bcc(void (*a_function)());

struct GlobalArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct GlobalArrayPair
{
    GlobalArray first;
    GlobalArray second;
};

extern GlobalArrayPair DAT_1438c9a70;

int FUN_142b4d250()
{
    FUN_141b10fd0(&DAT_1438c9a70.first.allocator);
    FUN_141b10d00(&DAT_1438c9a70.first.base);
    FUN_141b10fd0(&DAT_1438c9a70.second.allocator);
    FUN_141b10d00(&DAT_1438c9a70.second.base);
    return FUN_142936bcc(FUN_142c0a460);
}
}   // namespace f4m_142b4d250

// @f4 0x142b4d2a0
namespace f4m_142b4d2a0 {
extern "C" __declspec(dllimport) void* CreateEventA(void* security, int manualReset,
                                                   int initialState, const char* name);

extern void* DAT_146732700;
void DAT_142c0a470();
int FUN_142936bcc(void (*cleanup)());

int FUN_142b4d2a0()
{
    DAT_146732700 = CreateEventA(0, 0, 0, 0);
    return FUN_142936bcc(DAT_142c0a470);
}
}   // namespace f4m_142b4d2a0

// @f4 0x142b4d2d0
namespace f4m_142b4d2d0 {
// src: PC_PDB_2019 0x142b4d2d0

extern void FUN_141b10fd0(BSTArrayHeapAllocator* apAlloc);
extern void FUN_141b10d00(BSTArrayBase* apBase);
extern void FUN_142c0a480();
extern int FUN_142936bcc(void (*apFunc)());

struct JobArena
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t uiSize;

    void Init()
    {
        pHead = 0;
        ppTail = &pHead;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        uiSize = 0;
    }
};

struct JobArray
{
    BSTArrayHeapAllocator Allocator;
    BSTArrayBase Base;

    void Init()
    {
        FUN_141b10fd0(&Allocator);
        FUN_141b10d00(&Base);
    }
};

struct JobData
{
    JobArena RecordArena;
    JobArena ObjectArena;
    JobArray RecordA;
    JobArray PointA;

    void Init()
    {
        RecordArena.Init();
        ObjectArena.Init();
        RecordA.Init();
        PointA.Init();
    }
};

extern JobData DAT_146732730[3];

int FUN_142b4d2d0()
{
    JobData* pJob = DAT_146732730;
    for (int i = 2; i >= 0; --i)
    {
        pJob->Init();
        ++pJob;
    }
    return FUN_142936bcc(&FUN_142c0a480);
}
}   // namespace f4m_142b4d2d0

// @f4 0x142b4d380
namespace f4m_142b4d380 {
class BSFixedString;

extern BSFixedString DAT_1467326f8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c0a540();

// src: The initializer's string literal supplies the name.
void InitializeBSDynamicObjectQueryManagerFixedString()
{
    FUN_141b41d40(&DAT_1467326f8, "BSDynamicObjectQueryManager");
    FUN_142936bcc(FUN_142c0a540);
}
}   // namespace f4m_142b4d380

// @f4 0x142b4d3b0
namespace f4m_142b4d3b0 {
struct GlobalObject;
extern GlobalObject DAT_146732728;
void FUN_141b10d00(GlobalObject* object);
void FUN_142c0a550();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b4d3b0()
{
    FUN_141b10d00(&DAT_146732728);
    return FUN_142936bcc(FUN_142c0a550);
}
}   // namespace f4m_142b4d3b0

// @f4 0x142b4ddd0
namespace f4m_142b4ddd0 {
extern unsigned char DAT_146732980[];
void FUN_1402bbbf0(void*);

void FUN_142b4ddd0()
{
    FUN_1402bbbf0(DAT_146732980);
}
}   // namespace f4m_142b4ddd0

// @f4 0x142b4deb0
namespace f4m_142b4deb0 {
struct GlobalBlock {
  float f[12];
};

extern GlobalBlock DAT_1467329d8;

void FUN_142b4deb0(void)
{
  DAT_1467329d8.f[0] = 0.0f;
  DAT_1467329d8.f[1] = 0.0f;
  DAT_1467329d8.f[2] = 0.0f;
  DAT_1467329d8.f[3] = 0.0f;
  DAT_1467329d8.f[4] = 0.0f;
  DAT_1467329d8.f[5] = 0.0f;
  DAT_1467329d8.f[6] = 0.0f;
  DAT_1467329d8.f[7] = 0.0f;
  DAT_1467329d8.f[8] = 0.0f;
  DAT_1467329d8.f[9] = 0.0f;
  DAT_1467329d8.f[10] = 0.0f;
  DAT_1467329d8.f[11] = 0.0f;
}
}   // namespace f4m_142b4deb0

// @f4 0x142b4df00
namespace f4m_142b4df00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146732b18;
extern TypeInfo DAT_146721890;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkyShaderProperty type by name.  src: STRING "BSSkyShaderProperty"
void FUN_142b4df00()
{
    FUN_141ba6400(&DAT_146732b18, "BSSkyShaderProperty", &DAT_146721890);
}
}   // namespace f4m_142b4df00

// @f4 0x142b4df20
namespace f4m_142b4df20 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void FUN_142936bcc(void (*callback)());
void FUN_142c0ac20();

void FUN_142b4df20()
{
    FUN_142936bcc(FUN_142c0ac20);
}
}   // namespace f4m_142b4df20
