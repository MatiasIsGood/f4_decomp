// src/f4staging/f4blk_142aa0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142aad010
namespace f4m_142aad010 {
extern float DAT_143797108;
extern float DAT_145ac8dd8;

void FUN_142aad010()
{
    DAT_145ac8dd8 = DAT_143797108;
}
}   // namespace f4m_142aad010

// @f4 0x142aad030
namespace f4m_142aad030 {
extern unsigned char DAT_145ac8dd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aad030()
{
	FUN_1414a5bf0(DAT_145ac8dd0, 0);
}
}   // namespace f4m_142aad030

// @f4 0x142aad040
namespace f4m_142aad040 {
extern float DAT_14379713c;
extern float DAT_145ac8dec;

float FUN_142aad040()
{
    DAT_145ac8dec = 1.0f / DAT_14379713c;
    return 1.0f / DAT_14379713c;
}
}   // namespace f4m_142aad040

// @f4 0x142aad060
namespace f4m_142aad060 {
extern float DAT_145ac8de4;
extern float DAT_145ac8de8;

void FUN_142aad060()
{
    DAT_145ac8de8 = DAT_145ac8de4;
}
}   // namespace f4m_142aad060

// @f4 0x142aad080
namespace f4m_142aad080 {
extern float DAT_145ac8dd8;
extern float DAT_145ac8ddc;

void FUN_142aad080()
{
    DAT_145ac8ddc = DAT_145ac8dd8;
}
}   // namespace f4m_142aad080

// @f4 0x142aad0a0
namespace f4m_142aad0a0 {
extern float DAT_145ac8dd8;
extern float DAT_145ac8de0;

void FUN_142aad0a0()
{
    DAT_145ac8de0 = DAT_145ac8dd8;
}
}   // namespace f4m_142aad0a0

// @f4 0x142aad0c0
namespace f4m_142aad0c0 {
extern float DAT_145ac8dec;
extern float DAT_145ac8e00;
extern float DAT_145ac8e04;
extern float DAT_145ac8e08;

void FUN_142aad0c0()
{
	DAT_145ac8e00 = DAT_145ac8dec;
	DAT_145ac8e04 = DAT_145ac8dec;
	DAT_145ac8e08 = DAT_145ac8dec;
}
}   // namespace f4m_142aad0c0

// @f4 0x142aad0f0
namespace f4m_142aad0f0 {
extern float DAT_14379713c;
extern float DAT_145ac8df0;
extern float DAT_145ac8df4;
extern float DAT_145ac8df8;

void FUN_142aad0f0()
{
	DAT_145ac8df0 = DAT_14379713c;
	DAT_145ac8df4 = DAT_14379713c;
	DAT_145ac8df8 = DAT_14379713c;
}
}   // namespace f4m_142aad0f0

// @f4 0x142aad120
namespace f4m_142aad120 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

int FUN_142936bcc(void* destructor);

extern unsigned char DAT_142be44b0[];
extern void* DAT_145ac9320;

void FUN_142aad120()
{
    HANDLE event = CreateEventA(NULL, FALSE, FALSE, NULL);
    DAT_145ac9320 = event;
    FUN_142936bcc(DAT_142be44b0);
}
}   // namespace f4m_142aad120

// @f4 0x142aad1f0
namespace f4m_142aad1f0 {
extern void* DAT_145ac9318;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void FUN_142936bcc(void (*)());
void FUN_142be4580();

void FUN_142aad1f0()
{
    DAT_145ac9318 = CreateEventA(0, 0 + 1, 0, 0);
    FUN_142936bcc(FUN_142be4580);
}
}   // namespace f4m_142aad1f0

// @f4 0x142aad220
namespace f4m_142aad220 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145ad2780[];
extern unsigned char DAT_145ad2790[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142be4590();

void FUN_142aad220()
{
    FUN_141b10fd0(DAT_145ad2780);
    FUN_141b10d00(DAT_145ad2790);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145ad2780;
        FUN_141b10d50(DAT_145ad2790, &tmp, 0x10 + 0x30, 0x10);
    }
    FUN_142936bcc(FUN_142be4590);
}
}   // namespace f4m_142aad220

// @f4 0x142aad280
namespace f4m_142aad280 {
struct FUN_142aad280_Entry
{
    uint32_t value;
    uint32_t unk04;
};

extern FUN_142aad280_Entry DAT_145ac8ef0[128];

// Static initialiser: clears the 128 entries.
void FUN_142aad280()
{
    FUN_142aad280_Entry* entry = DAT_145ac8ef0;
    for (int32_t i = 0x7f; i >= 0; --i)
    {
        entry->value = 0;
        ++entry;
    }
}
}   // namespace f4m_142aad280

// @f4 0x142aad2a0
namespace f4m_142aad2a0 {
void FUN_142936bcc(void (*)());
void FUN_142be4620();

void FUN_142aad2a0()
{
    FUN_142936bcc(FUN_142be4620);
}
}   // namespace f4m_142aad2a0

// @f4 0x142aad2b0
namespace f4m_142aad2b0 {
extern float DAT_145ac8ea8;
extern float DAT_142c494e8;
extern float DAT_145ac8eb4;

void FUN_142aad2b0()
{
	DAT_145ac8eb4 = DAT_142c494e8 * DAT_145ac8ea8;
}
}   // namespace f4m_142aad2b0

// @f4 0x142aad2d0
namespace f4m_142aad2d0 {
extern float DAT_143797944;
extern float DAT_145ac8ea8;

void FUN_142aad2d0()
{
    DAT_145ac8ea8 = DAT_143797944;
}
}   // namespace f4m_142aad2d0

// @f4 0x142aad2f0
namespace f4m_142aad2f0 {
extern unsigned char DAT_145ac8ea0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aad2f0()
{
	FUN_1414a5bf0(DAT_145ac8ea0, 0);
}
}   // namespace f4m_142aad2f0

// @f4 0x142aad300
namespace f4m_142aad300 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145ad2798[];
extern unsigned char DAT_145ad27a8[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142be4630();

void FUN_142aad300()
{
    FUN_141b10fd0(DAT_145ad2798);
    FUN_141b10d00(DAT_145ad27a8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145ad2798;
        FUN_141b10d50(DAT_145ad27a8, &tmp, 0x10 + 0x10, 0x10);
    }
    FUN_142936bcc(FUN_142be4630);
}
}   // namespace f4m_142aad300

// @f4 0x142aad360
namespace f4m_142aad360 {
extern unsigned char DAT_145ac9380[];
void FUN_140f18090(void*);

void FUN_142aad360()
{
    FUN_140f18090(DAT_145ac9380);
}
}   // namespace f4m_142aad360

// @f4 0x142aad370
namespace f4m_142aad370 {
extern unsigned char DAT_145ac8ed8[];
extern unsigned char DAT_145ac8ee8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142be4690();

void FUN_142aad370()
{
    FUN_141b10fd0(DAT_145ac8ed8);
    FUN_141b10d00(DAT_145ac8ee8);
    FUN_142936bcc(FUN_142be4690);
}
}   // namespace f4m_142aad370

// @f4 0x142aad3a0
namespace f4m_142aad3a0 {
extern int DAT_145ac8ed4;

void FUN_142aad3a0()
{
    DAT_145ac8ed4 = 0;
}
}   // namespace f4m_142aad3a0

// @f4 0x142aad3b0
namespace f4m_142aad3b0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

extern BSTArrayHeapAllocator_FUN_141b10fd0 DAT_145ad27b0;
extern BSTArrayBase_FUN_141b10d00 DAT_145ad27c0;

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void FUN_142be46f0();
void FUN_142936bcc(void (*function)());

struct Array_142aad3b0
{
    void Reserve(uint32_t count, uint32_t itemSize)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145ad27b0);
        FUN_141b10d50(&DAT_145ad27c0, functor, count, itemSize);
    }
};

void FUN_142aad3b0()
{
    new (&DAT_145ad27b0) BSTArrayHeapAllocator_FUN_141b10fd0();
    new (&DAT_145ad27c0) BSTArrayBase_FUN_141b10d00();
    ((Array_142aad3b0*)&DAT_145ad27b0)->Reserve(0x40, 8);
    FUN_142936bcc(FUN_142be46f0);
}
}   // namespace f4m_142aad3b0

// @f4 0x142aad410
namespace f4m_142aad410 {
extern int DAT_145ac8ecc;

void FUN_142aad410()
{
    DAT_145ac8ecc = 0;
}
}   // namespace f4m_142aad410

// @f4 0x142aad720
namespace f4m_142aad720 {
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
extern Setting DAT_143797ad8;   // INISetting "bTaskletActorSceneGraphUpdates:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be4970();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bTaskletActorSceneGraphUpdates:General": registers it with the INISettingCollection.
// src: STRING "bTaskletActorSceneGraphUpdates:General" (the key of the setting at DAT_143797ad8)
void InitINISetting_bTaskletActorSceneGraphUpdates_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143797ad8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be4970);
}
}   // namespace f4m_142aad720

// @f4 0x142aad780
namespace f4m_142aad780 {
extern float DAT_143797978;
extern float DAT_145ac8ebc;

float FUN_142aad780()
{
    DAT_145ac8ebc = 1.0f / DAT_143797978;
    return 1.0f / DAT_143797978;
}
}   // namespace f4m_142aad780

// @f4 0x142aad880
namespace f4m_142aad880 {
extern float DAT_145ac8eb4;
extern float DAT_145ac8eb8;

void FUN_142aad880()
{
    DAT_145ac8eb8 = DAT_145ac8eb4;
}
}   // namespace f4m_142aad880

// @f4 0x142aad8a0
namespace f4m_142aad8a0 {
extern float DAT_145ac8eb4;
extern float DAT_145ac8ec0;

void FUN_142aad8a0()
{
    DAT_145ac8ec0 = DAT_145ac8eb4;
}
}   // namespace f4m_142aad8a0

// @f4 0x142aada80
namespace f4m_142aada80 {
extern float DAT_145ac8ea8;
extern float DAT_145ac8eac;

void FUN_142aada80()
{
    DAT_145ac8eac = DAT_145ac8ea8;
}
}   // namespace f4m_142aada80

// @f4 0x142aadaa0
namespace f4m_142aadaa0 {
extern float DAT_145ac8ea8;
extern float DAT_145ac8eb0;

void FUN_142aadaa0()
{
    DAT_145ac8eb0 = DAT_145ac8ea8;
}
}   // namespace f4m_142aadaa0

// @f4 0x142aadb20
namespace f4m_142aadb20 {
extern unsigned char DAT_143797b68[];
extern void* DAT_145ad27f8;
void FUN_142936bcc(void (*)());
void FUN_142be4b70();

void FUN_142aadb20()
{
    DAT_145ad27f8 = DAT_143797b68;
    FUN_142936bcc(FUN_142be4b70);
}
}   // namespace f4m_142aadb20

// @f4 0x142aadb40
namespace f4m_142aadb40 {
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
extern Setting DAT_143797b50;   // INISetting "uMaxClothCount:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be4b90();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at DAT_143797b50)
void InitINISetting_uMaxClothCount_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143797b50);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be4b90);
}
}   // namespace f4m_142aadb40

// @f4 0x142aadba0
namespace f4m_142aadba0 {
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
extern Setting DAT_143797b38;   // INISetting "uMaxClothCount:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be4bd0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at DAT_143797b38)
void FUN_142aadba0()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143797b38);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be4bd0);
}
}   // namespace f4m_142aadba0

// @f4 0x142aadc00
namespace f4m_142aadc00 {
extern float DAT_145ac8ebc;
extern float DAT_145ad27e0;
extern float DAT_145ad27e4;
extern float DAT_145ad27e8;

void FUN_142aadc00()
{
	DAT_145ad27e0 = DAT_145ac8ebc;
	DAT_145ad27e4 = DAT_145ac8ebc;
	DAT_145ad27e8 = DAT_145ac8ebc;
}
}   // namespace f4m_142aadc00

// @f4 0x142aadc30
namespace f4m_142aadc30 {
extern float DAT_143797978;
extern float DAT_145ad27d0;
extern float DAT_145ad27d4;
extern float DAT_145ad27d8;

void FUN_142aadc30()
{
	DAT_145ad27d0 = DAT_143797978;
	DAT_145ad27d4 = DAT_143797978;
	DAT_145ad27d8 = DAT_143797978;
}
}   // namespace f4m_142aadc30

// @f4 0x142aadc60
namespace f4m_142aadc60 {
extern unsigned char DAT_1438cd038[];
void FUN_142be4c10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aadc60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be4c10);
}
}   // namespace f4m_142aadc60

// @f4 0x142aadc90
namespace f4m_142aadc90 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aadc90()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aadc90

// @f4 0x142aadca0
namespace f4m_142aadca0 {
void FUN_142936bcc(void (*)());
void FUN_142be4c70();

void FUN_142aadca0()
{
    FUN_142936bcc(FUN_142be4c70);
}
}   // namespace f4m_142aadca0

// @f4 0x142aadcb0
namespace f4m_142aadcb0 {
void FUN_142936bcc(void (*)());
void FUN_142be4c80();

void FUN_142aadcb0()
{
    FUN_142936bcc(FUN_142be4c80);
}
}   // namespace f4m_142aadcb0

// @f4 0x142aadcc0
namespace f4m_142aadcc0 {
void FUN_142936bcc(void (*)());
void FUN_142be4c90();

void FUN_142aadcc0()
{
    FUN_142936bcc(FUN_142be4c90);
}
}   // namespace f4m_142aadcc0

// @f4 0x142aadcd0
namespace f4m_142aadcd0 {
void FUN_142936bcc(void (*)());
void FUN_142be4ca0();

void FUN_142aadcd0()
{
    FUN_142936bcc(FUN_142be4ca0);
}
}   // namespace f4m_142aadcd0

// @f4 0x142aadce0
namespace f4m_142aadce0 {
void FUN_142936bcc(void (*)());
void FUN_142be4cb0();

void FUN_142aadce0()
{
    FUN_142936bcc(FUN_142be4cb0);
}
}   // namespace f4m_142aadce0

// @f4 0x142aadcf0
namespace f4m_142aadcf0 {
void FUN_142936bcc(void (*)());
void FUN_142be4cc0();

void FUN_142aadcf0()
{
    FUN_142936bcc(FUN_142be4cc0);
}
}   // namespace f4m_142aadcf0

// @f4 0x142aadd00
namespace f4m_142aadd00 {
extern float DAT_145ad2808;
extern float DAT_142c494e8;
extern float DAT_145ad2814;

void FUN_142aadd00()
{
	DAT_145ad2814 = DAT_142c494e8 * DAT_145ad2808;
}
}   // namespace f4m_142aadd00

// @f4 0x142aadd20
namespace f4m_142aadd20 {
extern float DAT_143797e30;
extern float DAT_145ad2808;

void FUN_142aadd20()
{
    DAT_145ad2808 = DAT_143797e30;
}
}   // namespace f4m_142aadd20

// @f4 0x142aadd40
namespace f4m_142aadd40 {
extern unsigned char DAT_145ad2800[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aadd40()
{
	FUN_1414a5bf0(DAT_145ad2800, 0);
}
}   // namespace f4m_142aadd40

// @f4 0x142aadd50
namespace f4m_142aadd50 {
extern float DAT_143797e64;
extern float DAT_145ad281c;

float FUN_142aadd50()
{
    DAT_145ad281c = 1.0f / DAT_143797e64;
    return 1.0f / DAT_143797e64;
}
}   // namespace f4m_142aadd50

// @f4 0x142aadd70
namespace f4m_142aadd70 {
extern float DAT_145ad2814;
extern float DAT_145ad2818;

void FUN_142aadd70()
{
    DAT_145ad2818 = DAT_145ad2814;
}
}   // namespace f4m_142aadd70

// @f4 0x142aadd90
namespace f4m_142aadd90 {
extern float DAT_145ad2814;
extern float DAT_145ad2820;

void FUN_142aadd90()
{
    DAT_145ad2820 = DAT_145ad2814;
}
}   // namespace f4m_142aadd90

// @f4 0x142aaddb0
namespace f4m_142aaddb0 {
extern float DAT_145ad2808;
extern float DAT_145ad280c;

void FUN_142aaddb0()
{
    DAT_145ad280c = DAT_145ad2808;
}
}   // namespace f4m_142aaddb0

// @f4 0x142aaddd0
namespace f4m_142aaddd0 {
extern float DAT_145ad2808;
extern float DAT_145ad2810;

void FUN_142aaddd0()
{
    DAT_145ad2810 = DAT_145ad2808;
}
}   // namespace f4m_142aaddd0

// @f4 0x142aaddf0
namespace f4m_142aaddf0 {
extern float DAT_145ad281c;
extern float DAT_145ad2840;
extern float DAT_145ad2844;
extern float DAT_145ad2848;

void FUN_142aaddf0()
{
	DAT_145ad2840 = DAT_145ad281c;
	DAT_145ad2844 = DAT_145ad281c;
	DAT_145ad2848 = DAT_145ad281c;
}
}   // namespace f4m_142aaddf0

// @f4 0x142aade20
namespace f4m_142aade20 {
extern float DAT_143797e64;
extern float DAT_145ad2830;
extern float DAT_145ad2834;
extern float DAT_145ad2838;

void FUN_142aade20()
{
	DAT_145ad2830 = DAT_143797e64;
	DAT_145ad2834 = DAT_143797e64;
	DAT_145ad2838 = DAT_143797e64;
}
}   // namespace f4m_142aade20

// @f4 0x142aade50
namespace f4m_142aade50 {
extern unsigned char DAT_1438cd038[];
void FUN_142be4cd0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aade50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be4cd0);
}
}   // namespace f4m_142aade50

// @f4 0x142aade80
namespace f4m_142aade80 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aade80()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aade80

// @f4 0x142aade90
namespace f4m_142aade90 {
void FUN_142936bcc(void (*)());
void FUN_142be4d30();

void FUN_142aade90()
{
    FUN_142936bcc(FUN_142be4d30);
}
}   // namespace f4m_142aade90

// @f4 0x142aadea0
namespace f4m_142aadea0 {
void FUN_142936bcc(void (*)());
void FUN_142be4d40();

void FUN_142aadea0()
{
    FUN_142936bcc(FUN_142be4d40);
}
}   // namespace f4m_142aadea0

// @f4 0x142aadeb0
namespace f4m_142aadeb0 {
void FUN_142936bcc(void (*)());
void FUN_142be4d50();

void FUN_142aadeb0()
{
    FUN_142936bcc(FUN_142be4d50);
}
}   // namespace f4m_142aadeb0

// @f4 0x142aadec0
namespace f4m_142aadec0 {
extern float DAT_145ad2858;
extern float DAT_142c494e8;
extern float DAT_145ad2864;

void FUN_142aadec0()
{
	DAT_145ad2864 = DAT_142c494e8 * DAT_145ad2858;
}
}   // namespace f4m_142aadec0

// @f4 0x142aadee0
namespace f4m_142aadee0 {
extern float DAT_143797e70;
extern float DAT_145ad2858;

void FUN_142aadee0()
{
    DAT_145ad2858 = DAT_143797e70;
}
}   // namespace f4m_142aadee0

// @f4 0x142aadf00
namespace f4m_142aadf00 {
extern unsigned char DAT_145ad2850[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aadf00()
{
	FUN_1414a5bf0(DAT_145ad2850, 0);
}
}   // namespace f4m_142aadf00

// @f4 0x142aadf10
namespace f4m_142aadf10 {
extern float DAT_143797ea4;
extern float DAT_145ad286c;

float FUN_142aadf10()
{
    DAT_145ad286c = 1.0f / DAT_143797ea4;
    return 1.0f / DAT_143797ea4;
}
}   // namespace f4m_142aadf10

// @f4 0x142aadf30
namespace f4m_142aadf30 {
extern float DAT_145ad2864;
extern float DAT_145ad2868;

void FUN_142aadf30()
{
    DAT_145ad2868 = DAT_145ad2864;
}
}   // namespace f4m_142aadf30

// @f4 0x142aadf50
namespace f4m_142aadf50 {
extern float DAT_145ad2858;
extern float DAT_145ad285c;

void FUN_142aadf50()
{
    DAT_145ad285c = DAT_145ad2858;
}
}   // namespace f4m_142aadf50

// @f4 0x142aadf70
namespace f4m_142aadf70 {
extern float DAT_145ad2858;
extern float DAT_145ad2860;

void FUN_142aadf70()
{
    DAT_145ad2860 = DAT_145ad2858;
}
}   // namespace f4m_142aadf70

// @f4 0x142aadf90
namespace f4m_142aadf90 {
extern float DAT_145ad286c;
extern float DAT_145ad2880;
extern float DAT_145ad2884;
extern float DAT_145ad2888;

void FUN_142aadf90()
{
	DAT_145ad2880 = DAT_145ad286c;
	DAT_145ad2884 = DAT_145ad286c;
	DAT_145ad2888 = DAT_145ad286c;
}
}   // namespace f4m_142aadf90

// @f4 0x142aadfc0
namespace f4m_142aadfc0 {
extern float DAT_143797ea4;
extern float DAT_145ad2870;
extern float DAT_145ad2874;
extern float DAT_145ad2878;

void FUN_142aadfc0()
{
	DAT_145ad2870 = DAT_143797ea4;
	DAT_145ad2874 = DAT_143797ea4;
	DAT_145ad2878 = DAT_143797ea4;
}
}   // namespace f4m_142aadfc0

// @f4 0x142aadff0
namespace f4m_142aadff0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be4d60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aadff0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be4d60);
}
}   // namespace f4m_142aadff0
