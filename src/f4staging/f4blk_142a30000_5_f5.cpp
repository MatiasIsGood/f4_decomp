// src/f4staging/f4blk_142a30000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a35010
namespace f4m_142a35010 {
// src: PC_PDB_2019 0x142a35010: fVATSSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a35010 and its atexit
// destructor 0x142ba4ab0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightOffset("fVATSSmartCameraCheckHeightOffset", -30.0f);
}   // namespace f4m_142a35010

// @f4 0x142a35080
namespace f4m_142a35080 {
// src: PC_PDB_2019 0x142a35080: fVATSSmartCameraCheckStepCount. One definition, two functions: its dynamic initializer 0x142a35080 and its atexit
// destructor 0x142ba4af0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount("fVATSSmartCameraCheckStepCount", 5.0f);
}   // namespace f4m_142a35080

// @f4 0x142a350f0
namespace f4m_142a350f0 {
// src: PC_PDB_2019 0x142a350f0: fVATSSmartCameraCheckStepDistance. One definition, two functions: its dynamic initializer 0x142a350f0 and its atexit
// destructor 0x142ba4b30.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance("fVATSSmartCameraCheckStepDistance", 128.0f);
}   // namespace f4m_142a350f0

// @f4 0x142a35160
namespace f4m_142a35160 {
// src: PC_PDB_2019 0x142a35160: fValueofItemForNoOwnership. One definition, two functions: its dynamic initializer 0x142a35160 and its atexit
// destructor 0x142ba4b70.
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);
}   // namespace f4m_142a35160

// @f4 0x142a351d0
namespace f4m_142a351d0 {
// src: PC_PDB_2019 0x142a351d0: fXPDeathRewardHealthThreshold. One definition, two functions: its dynamic initializer 0x142a351d0 and its atexit
// destructor 0x142ba4bb0.
SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold("fXPDeathRewardHealthThreshold", 0.75f);
}   // namespace f4m_142a351d0

// @f4 0x142a35240
namespace f4m_142a35240 {
// src: PC_PDB_2019 0x142a35240: fZKeyComplexHelperMinDistance. One definition, two functions: its dynamic initializer 0x142a35240 and its atexit
// destructor 0x142ba4bf0.
SettingT<GameSettingCollection> fZKeyComplexHelperMinDistance("fZKeyComplexHelperMinDistance", 6.0f);
}   // namespace f4m_142a35240

// @f4 0x142a352b0
namespace f4m_142a352b0 {
// src: PC_PDB_2019 0x142a352b0: fZKeyComplexHelperScale. One definition, two functions: its dynamic initializer 0x142a352b0 and its atexit
// destructor 0x142ba4c30.
SettingT<GameSettingCollection> fZKeyComplexHelperScale("fZKeyComplexHelperScale", 2.0f);
}   // namespace f4m_142a352b0

// @f4 0x142a35320
namespace f4m_142a35320 {
// src: PC_PDB_2019 0x142a35320: fZKeyComplexHelperWeightMax. One definition, two functions: its dynamic initializer 0x142a35320 and its atexit
// destructor 0x142ba4c70.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMax("fZKeyComplexHelperWeightMax", 100.0f);
}   // namespace f4m_142a35320

// @f4 0x142a35390
namespace f4m_142a35390 {
// src: PC_PDB_2019 0x142a35390: fZKeyComplexHelperWeightMin. One definition, two functions: its dynamic initializer 0x142a35390 and its atexit
// destructor 0x142ba4cb0.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMin("fZKeyComplexHelperWeightMin", 0.0f);
}   // namespace f4m_142a35390

// @f4 0x142a35400
namespace f4m_142a35400 {
// src: PC_PDB_2019 0x142a35400: fZKeyHeavyWeight. One definition, two functions: its dynamic initializer 0x142a35400 and its atexit
// destructor 0x142ba4cf0.
SettingT<GameSettingCollection> fZKeyHeavyWeight("fZKeyHeavyWeight", 75.0f);
}   // namespace f4m_142a35400

// @f4 0x142a35470
namespace f4m_142a35470 {
// src: PC_PDB_2019 0x142a35470: fZKeyMaxContactDistance. One definition, two functions: its dynamic initializer 0x142a35470 and its atexit
// destructor 0x142ba4d30.
SettingT<GameSettingCollection> fZKeyMaxContactDistance("fZKeyMaxContactDistance", 10.0f);
}   // namespace f4m_142a35470

// @f4 0x142a354e0
namespace f4m_142a354e0 {
// src: PC_PDB_2019 0x142a354e0: fZKeyMaxContactMassRatio. One definition, two functions: its dynamic initializer 0x142a354e0 and its atexit
// destructor 0x142ba4d70.
SettingT<GameSettingCollection> fZKeyMaxContactMassRatio("fZKeyMaxContactMassRatio", 4.0f);
}   // namespace f4m_142a354e0

// @f4 0x142a35550
namespace f4m_142a35550 {
// src: PC_PDB_2019 0x142a35550: fZKeyMaxForce. One definition, two functions: its dynamic initializer 0x142a35550 and its atexit
// destructor 0x142ba4db0.
SettingT<GameSettingCollection> fZKeyMaxForce("fZKeyMaxForce", 250.0f);
}   // namespace f4m_142a35550

// @f4 0x142a355c0
namespace f4m_142a355c0 {
// src: PC_PDB_2019 0x142a355c0: fZKeyMaxForceScaleHigh. One definition, two functions: its dynamic initializer 0x142a355c0 and its atexit
// destructor 0x142ba4df0.
SettingT<GameSettingCollection> fZKeyMaxForceScaleHigh("fZKeyMaxForceScaleHigh", 1.0f);
}   // namespace f4m_142a355c0

// @f4 0x142a35630
namespace f4m_142a35630 {
// src: PC_PDB_2019 0x142a35630: fZKeyMaxForceScaleLow. One definition, two functions: its dynamic initializer 0x142a35630 and its atexit
// destructor 0x142ba4e30.
SettingT<GameSettingCollection> fZKeyMaxForceScaleLow("fZKeyMaxForceScaleLow", 0.2f);
}   // namespace f4m_142a35630

// @f4 0x142a356a0
namespace f4m_142a356a0 {
// src: PC_PDB_2019 0x142a356a0: fZKeyMaxForceWeightHigh. One definition, two functions: its dynamic initializer 0x142a356a0 and its atexit
// destructor 0x142ba4e70.
SettingT<GameSettingCollection> fZKeyMaxForceWeightHigh("fZKeyMaxForceWeightHigh", 300.0f);
}   // namespace f4m_142a356a0

// @f4 0x142a35710
namespace f4m_142a35710 {
// src: PC_PDB_2019 0x142a35710: fZKeyMaxForceWeightLow. One definition, two functions: its dynamic initializer 0x142a35710 and its atexit
// destructor 0x142ba4eb0.
SettingT<GameSettingCollection> fZKeyMaxForceWeightLow("fZKeyMaxForceWeightLow", 0.0f);
}   // namespace f4m_142a35710

// @f4 0x142a35780
namespace f4m_142a35780 {
// src: PC_PDB_2019 0x142a35780: fZKeyObjectDamping. One definition, two functions: its dynamic initializer 0x142a35780 and its atexit
// destructor 0x142ba4ef0.
SettingT<GameSettingCollection> fZKeyObjectDamping("fZKeyObjectDamping", 0.75f);
}   // namespace f4m_142a35780

// @f4 0x142a357f0
namespace f4m_142a357f0 {
// src: PC_PDB_2019 0x142a357f0: fZKeySpringDamping. One definition, two functions: its dynamic initializer 0x142a357f0 and its atexit
// destructor 0x142ba4f30.
SettingT<GameSettingCollection> fZKeySpringDamping("fZKeySpringDamping", 0.5f);
}   // namespace f4m_142a357f0

// @f4 0x142a35860
namespace f4m_142a35860 {
// src: PC_PDB_2019 0x142a35860: fZKeySpringElasticity. One definition, two functions: its dynamic initializer 0x142a35860 and its atexit
// destructor 0x142ba4f70.
SettingT<GameSettingCollection> fZKeySpringElasticity("fZKeySpringElasticity", 0.2f);
}   // namespace f4m_142a35860
