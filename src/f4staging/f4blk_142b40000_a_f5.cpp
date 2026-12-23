// src/f4staging/f4blk_142b40000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4a030
namespace f4m_142b4a030 {
// src: PC_PDB_2019 0x142b4a030: fDefaultRefractionLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a030 and its atexit
// destructor 0x142c08270.
SettingT<INISettingCollection> fDefaultRefractionLODFadeStart("fRefractionLODFadeStart:LightingShader", 0.025f);
}   // namespace f4m_142b4a030

// @f4 0x142b4a0a0
namespace f4m_142b4a0a0 {
// src: PC_PDB_2019 0x142b4a0a0: fDefaultSpecularLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b4a0a0 and its atexit
// destructor 0x142c082b0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeEnd("fSpecularLODFadeEnd:LightingShader", 0.1f);
}   // namespace f4m_142b4a0a0

// @f4 0x142b4a110
namespace f4m_142b4a110 {
// src: PC_PDB_2019 0x142b4a110: fDefaultSpecularLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a110 and its atexit
// destructor 0x142c082f0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeStart("fSpecularLODFadeStart:LightingShader", 0.09f);
}   // namespace f4m_142b4a110

// @f4 0x142b4a180
namespace f4m_142b4a180 {
// src: PC_PDB_2019 0x142b4a180: fDrySpeed. One definition, two functions: its dynamic initializer 0x142b4a180 and its atexit
// destructor 0x142c08330.
SettingT<INISettingCollection> fDrySpeed("fDrySpeed:LightingShader", 0.02f);
}   // namespace f4m_142b4a180

// @f4 0x142b4a1f0
namespace f4m_142b4a1f0 {
// src: PC_PDB_2019 0x142b4a1f0: fHairPrimSpecPow. One definition, two functions: its dynamic initializer 0x142b4a1f0 and its atexit
// destructor 0x142c08370.
SettingT<INISettingCollection> fHairPrimSpecPow("fHairPrimSpecPow:HairLighting", 125.0f);
}   // namespace f4m_142b4a1f0

// @f4 0x142b4a260
namespace f4m_142b4a260 {
// src: PC_PDB_2019 0x142b4a260: fHairPrimSpecScale. One definition, two functions: its dynamic initializer 0x142b4a260 and its atexit
// destructor 0x142c083b0.
SettingT<INISettingCollection> fHairPrimSpecScale("fHairPrimSpecScale:HairLighting", 0.02f);
}   // namespace f4m_142b4a260

// @f4 0x142b4a2d0
namespace f4m_142b4a2d0 {
// src: PC_PDB_2019 0x142b4a2d0: fHairPrimSpecShift. One definition, two functions: its dynamic initializer 0x142b4a2d0 and its atexit
// destructor 0x142c083f0.
SettingT<INISettingCollection> fHairPrimSpecShift("fHairPrimSpecShift:HairLighting", 0.36f);
}   // namespace f4m_142b4a2d0

// @f4 0x142b4a340
namespace f4m_142b4a340 {
// src: PC_PDB_2019 0x142b4a340: fHairSecSpecPow. One definition, two functions: its dynamic initializer 0x142b4a340 and its atexit
// destructor 0x142c08430.
SettingT<INISettingCollection> fHairSecSpecPow("fHairSecSpecPow:HairLighting", 160.0f);
}   // namespace f4m_142b4a340

// @f4 0x142b4a3b0
namespace f4m_142b4a3b0 {
// src: PC_PDB_2019 0x142b4a3b0: fHairSecSpecScale. One definition, two functions: its dynamic initializer 0x142b4a3b0 and its atexit
// destructor 0x142c08470.
SettingT<INISettingCollection> fHairSecSpecScale("fHairSecSpecScale:HairLighting", 1.2f);
}   // namespace f4m_142b4a3b0

// @f4 0x142b4a420
namespace f4m_142b4a420 {
// src: PC_PDB_2019 0x142b4a420: fHairSecSpecShift. One definition, two functions: its dynamic initializer 0x142b4a420 and its atexit
// destructor 0x142c084b0.
SettingT<INISettingCollection> fHairSecSpecShift("fHairSecSpecShift:HairLighting", -0.4f);
}   // namespace f4m_142b4a420

// @f4 0x142b4a490
namespace f4m_142b4a490 {
// src: PC_PDB_2019 0x142b4a490: fWetSpeed. One definition, two functions: its dynamic initializer 0x142b4a490 and its atexit
// destructor 0x142c084f0.
SettingT<INISettingCollection> fWetSpeed("fWetSpeed:LightingShader", 0.03f);
}   // namespace f4m_142b4a490

// @f4 0x142b4a510
namespace f4m_142b4a510 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c08550();
extern "C" uint8_t DAT_1438c4e80[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b4a510() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438c4e80);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c08550);
}
}   // namespace f4m_142b4a510

// @f4 0x142b4a680
namespace f4m_142b4a680 {
// src: PC_PDB_2019 0x142b4a680: fInteriorMeshLODLevel1FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a680 and its atexit
// destructor 0x142c08650.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel1FadeDefault("fInteriorMeshLODLevel1FadeDist:Display", 2600.0f);
}   // namespace f4m_142b4a680

// @f4 0x142b4a6f0
namespace f4m_142b4a6f0 {
// src: PC_PDB_2019 0x142b4a6f0: fInteriorMeshLODLevel2FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a6f0 and its atexit
// destructor 0x142c08690.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel2FadeDefault("fInteriorMeshLODLevel2FadeDist:Display", 1950.0f);
}   // namespace f4m_142b4a6f0

// @f4 0x142b4a790
namespace f4m_142b4a790 {
// src: PC_PDB_2019 0x142b4a790: fMeshLODFadeBoundDefault. One definition, two functions: its dynamic initializer 0x142b4a790 and its atexit
// destructor 0x142c086d0.
SettingT<INIPrefSettingCollection> fMeshLODFadeBoundDefault("fMeshLODFadeBoundDefault:Display", 256.0f);
}   // namespace f4m_142b4a790

// @f4 0x142b4a800
namespace f4m_142b4a800 {
// src: PC_PDB_2019 0x142b4a800: fMeshLODFadePercentDefault. One definition, two functions: its dynamic initializer 0x142b4a800 and its atexit
// destructor 0x142c08710.
SettingT<INIPrefSettingCollection> fMeshLODFadePercentDefault("fMeshLODFadePercentDefault:Display", 1.2f);
}   // namespace f4m_142b4a800

// @f4 0x142b4a870
namespace f4m_142b4a870 {
// src: PC_PDB_2019 0x142b4a870: fMeshLODFadeScalar. One definition, two functions: its dynamic initializer 0x142b4a870 and its atexit
// destructor 0x142c08750.
SettingT<INIPrefSettingCollection> fMeshLODFadeScalar("fMeshLODFadeScalar:Display", 1.0f);
}   // namespace f4m_142b4a870

// @f4 0x142b4a8e0
namespace f4m_142b4a8e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* DAT_145edb528;   // the singleton
extern unsigned char DAT_1438c4f88[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void FUN_142c08790();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fMeshLODFadeTime:Display" (the key of the setting at DAT_1438c4f88)
void InitINISetting_fMeshLODFadeTime_Display()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_1438c4f88);
	}
	FUN_142936bcc(FUN_142c08790);
}
}   // namespace f4m_142b4a8e0

// @f4 0x142b4a950
namespace f4m_142b4a950 {
// src: PC_PDB_2019 0x142b4a950: fMeshLODLevel1FadeDist. One definition, two functions: its dynamic initializer 0x142b4a950 and its atexit
// destructor 0x142c087d0.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist("fMeshLODLevel1FadeDist:Display", 3500.0f);
}   // namespace f4m_142b4a950

// @f4 0x142b4a9c0
namespace f4m_142b4a9c0 {
// src: PC_PDB_2019 0x142b4a9c0: fMeshLODLevel1FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4a9c0 and its atexit
// destructor 0x142c08810.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeTreeDefault("fMeshLODLevel1FadeTreeDistance:Display", 2844.0f);
}   // namespace f4m_142b4a9c0

// @f4 0x142b4aa30
namespace f4m_142b4aa30 {
// src: PC_PDB_2019 0x142b4aa30: fMeshLODLevel2FadeDist. One definition, two functions: its dynamic initializer 0x142b4aa30 and its atexit
// destructor 0x142c08850.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist("fMeshLODLevel2FadeDist:Display", 2000.0f);
}   // namespace f4m_142b4aa30

// @f4 0x142b4aaa0
namespace f4m_142b4aaa0 {
// src: PC_PDB_2019 0x142b4aaa0: fMeshLODLevel2FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4aaa0 and its atexit
// destructor 0x142c08890.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeTreeDefault("fMeshLODLevel2FadeTreeDistance:Display", 2048.0f);
}   // namespace f4m_142b4aaa0

// @f4 0x142b4ab10
namespace f4m_142b4ab10 {
// src: PC_PDB_2019 0x142b4ab10: fSkyCellRefFadeDistance. One definition, two functions: its dynamic initializer 0x142b4ab10 and its atexit
// destructor 0x142c088d0.
SettingT<INIPrefSettingCollection> fSkyCellRefFadeDistance("fSkyCellRefFadeDistance", 150000.0f);
}   // namespace f4m_142b4ab10

// @f4 0x142b4aba0
namespace f4m_142b4aba0 {
// src: PC_PDB_2019 0x142b4aba0: fDefaultLeafAmplitudeRef. One definition, two functions: its dynamic initializer 0x142b4aba0 and its atexit
// destructor 0x142c08910.
SettingT<INISettingCollection> fDefaultLeafAmplitudeRef("fDefaultLeafAmplitudeRef:Graphics", 10.0f);
}   // namespace f4m_142b4aba0

// @f4 0x142b4ac10
namespace f4m_142b4ac10 {
// src: PC_PDB_2019 0x142b4ac10: fDefaultLeafFrequency. One definition, two functions: its dynamic initializer 0x142b4ac10 and its atexit
// destructor 0x142c08950.
SettingT<INISettingCollection> fDefaultLeafFrequency("fDefaultLeafFrequency:Graphics", 4.0f);
}   // namespace f4m_142b4ac10

// @f4 0x142b4ac80
namespace f4m_142b4ac80 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145b5be58;
extern uint8_t DAT_1438c5050;

void FUN_14010a0a0();
void DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b4ac80()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_14010a0a0();
	DAT_145b5be58->Register(&DAT_1438c5050);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display);
}
}   // namespace f4m_142b4ac80

// @f4 0x142b4acf0
namespace f4m_142b4acf0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_14010a0a0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c089d0();
extern "C" uint8_t DAT_1438c5038[];
extern "C" void** DAT_145b5be58;

// Initializes and registers the static INIPrefSetting entry.
// src: reasoned name
void RegisterINIPrefSetting_142b4acf0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145b5be58[0])[1])(DAT_145b5be58, &DAT_1438c5038);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c089d0);
}
}   // namespace f4m_142b4acf0
