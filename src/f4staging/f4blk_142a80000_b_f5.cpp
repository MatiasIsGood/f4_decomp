// src/f4staging/f4blk_142a80000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8b3b0
namespace f4m_142a8b3b0 {
// src: PC_PDB_2019 0x142a8b3b0: fActorLODMax. One definition, two functions: its dynamic initializer 0x142a8b3b0 and its atexit
// destructor 0x142bd0670.
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
}   // namespace f4m_142a8b3b0

// @f4 0x142a8b420
namespace f4m_142a8b420 {
// src: PC_PDB_2019 0x142a8b420: fActorLODMin. One definition, two functions: its dynamic initializer 0x142a8b420 and its atexit
// destructor 0x142bd06b0.
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);
}   // namespace f4m_142a8b420

// @f4 0x142a8b4b0
namespace f4m_142a8b4b0 {
// src: PC_PDB_2019 0x142a8b4b0: fGamepadHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b4b0 and its atexit
// destructor 0x142bd06f0.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);
}   // namespace f4m_142a8b4b0

// @f4 0x142a8b520
namespace f4m_142a8b520 {
// src: PC_PDB_2019 0x142a8b520: fGamepadHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b520 and its atexit
// destructor 0x142bd0730.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);
}   // namespace f4m_142a8b520

// @f4 0x142a8b590
namespace f4m_142a8b590 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145b5be58;
extern uint8_t DAT_143782620;

void FUN_14010a0a0();
void SettingDestructor_fHUDOpacity();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a8b590()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_14010a0a0();
	DAT_145b5be58->Register(&DAT_143782620);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fHUDOpacity);
}
}   // namespace f4m_142a8b590

// @f4 0x142a8b600
namespace f4m_142a8b600 {
// src: PC_PDB_2019 0x142a8b600: fItemLODMax. One definition, two functions: its dynamic initializer 0x142a8b600 and its atexit
// destructor 0x142bd07b0.
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);
}   // namespace f4m_142a8b600

// @f4 0x142a8b670
namespace f4m_142a8b670 {
// src: PC_PDB_2019 0x142a8b670: fItemLODMin. One definition, two functions: its dynamic initializer 0x142a8b670 and its atexit
// destructor 0x142bd07f0.
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);
}   // namespace f4m_142a8b670

// @f4 0x142a8b6e0
namespace f4m_142a8b6e0 {
// src: PC_PDB_2019 0x142a8b6e0: fLightLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8b6e0 and its atexit
// destructor 0x142bd0830.
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);
}   // namespace f4m_142a8b6e0

// @f4 0x142a8b750
namespace f4m_142a8b750 {
// src: PC_PDB_2019 0x142a8b750: fLightLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8b750 and its atexit
// destructor 0x142bd0870.
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142a8b750

// @f4 0x142a8b7e0
namespace f4m_142a8b7e0 {
// src: PC_PDB_2019 0x142a8b7e0: fMeshLODFadeScalarMax. One definition, two functions: its dynamic initializer 0x142a8b7e0 and its atexit
// destructor 0x142bd08b0.
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);
}   // namespace f4m_142a8b7e0

// @f4 0x142a8b850
namespace f4m_142a8b850 {
// src: PC_PDB_2019 0x142a8b850: fMeshLODFadeScalarMin. One definition, two functions: its dynamic initializer 0x142a8b850 and its atexit
// destructor 0x142bd08f0.
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);
}   // namespace f4m_142a8b850

// @f4 0x142a8b8c0
namespace f4m_142a8b8c0 {
// src: PC_PDB_2019 0x142a8b8c0: fMouseHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b8c0 and its atexit
// destructor 0x142bd0930.
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);
}   // namespace f4m_142a8b8c0

// @f4 0x142a8b930
namespace f4m_142a8b930 {
// src: PC_PDB_2019 0x142a8b930: fMouseHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b930 and its atexit
// destructor 0x142bd0970.
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);
}   // namespace f4m_142a8b930

// @f4 0x142a8b9a0
namespace f4m_142a8b9a0 {
// src: PC_PDB_2019 0x142a8b9a0: fObjectLODMax. One definition, two functions: its dynamic initializer 0x142a8b9a0 and its atexit
// destructor 0x142bd09b0.
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);
}   // namespace f4m_142a8b9a0

// @f4 0x142a8ba10
namespace f4m_142a8ba10 {
// src: PC_PDB_2019 0x142a8ba10: fObjectLODMin. One definition, two functions: its dynamic initializer 0x142a8ba10 and its atexit
// destructor 0x142bd09f0.
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);
}   // namespace f4m_142a8ba10

// @f4 0x142a8bac0
namespace f4m_142a8bac0 {
// src: PC_PDB_2019 0x142a8bac0: fSpecularLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8bac0 and its atexit
// destructor 0x142bd0a30.
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
}   // namespace f4m_142a8bac0
