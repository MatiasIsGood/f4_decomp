// src/f4staging/f4blk_142a60000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a69020
namespace f4m_142a69020 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374a798;

void FUN_140024120();
void DestroyINISetting_fSurfaceTileSize_Water();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a69020()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374a798);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fSurfaceTileSize_Water);
}
}   // namespace f4m_142a69020

// @f4 0x142a69090
namespace f4m_142a69090 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374a7b0;

void FUN_140024120();
void DestroyINISetting_fTileTextureDivisor_Water();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a69090()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374a7b0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fTileTextureDivisor_Water);
}
}   // namespace f4m_142a69090

// @f4 0x142a69100
namespace f4m_142a69100 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bbfe80();
extern "C" uint8_t DAT_14374a7c8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a69100() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374a7c8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bbfe80);
}
}   // namespace f4m_142a69100

// @f4 0x142a69170
namespace f4m_142a69170 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374a7e0;

void FUN_140024120();
void DestroyINISetting_fWadingWaterTextureRes_Water();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a69170()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374a7e0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fWadingWaterTextureRes_Water);
}
}   // namespace f4m_142a69170

// @f4 0x142a691e0
namespace f4m_142a691e0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374a7f8;

void FUN_140024120();
void DestroyINISetting_fWaterGroupHeightRange_Water();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a691e0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374a7f8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fWaterGroupHeightRange_Water);
}
}   // namespace f4m_142a691e0

// @f4 0x142a694b0
namespace f4m_142a694b0 {
// src: PC_PDB_2019 0x142a694b0: fRefractionWaterPlaneBias. One definition, two functions: its dynamic initializer 0x142a694b0 and its atexit
// destructor 0x142bc0040.
SettingT<INISettingCollection> fRefractionWaterPlaneBias("fRefractionWaterPlaneBias:Water", 3.0f);
}   // namespace f4m_142a694b0
