// src/f4staging/f4blk_142aa0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa2020
namespace f4m_142aa2020 {
// src: PC_PDB_2019 0x142aa2020: sArchiveInvalidationFile. One definition, two functions: its dynamic initializer 0x142aa2020 and its atexit
// destructor 0x142bdb490.
SettingT<INISettingCollection> sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");
}   // namespace f4m_142aa2020

// @f4 0x142aa2080
namespace f4m_142aa2080 {
// src: PC_PDB_2019 0x142aa2080: sAudioAPI. One definition, two functions: its dynamic initializer 0x142aa2080 and its atexit
// destructor 0x142bdb4d0.
SettingT<INISettingCollection> sAudioAPI("sAudioAPI:Audio", "XAudio2");
}   // namespace f4m_142aa2080

// @f4 0x142aa2170
namespace f4m_142aa2170 {
// src: PC_PDB_2019 0x142aa2170: sCameraOffsetID. One definition, two functions: its dynamic initializer 0x142aa2170 and its atexit
// destructor 0x142bdb560.
SettingT<INISettingCollection> sCameraOffsetID("sOffsetID:CameraPath", "");
}   // namespace f4m_142aa2170

// @f4 0x142aa21d0
namespace f4m_142aa21d0 {
// src: PC_PDB_2019 0x142aa21d0: sCameraPathDir. One definition, two functions: its dynamic initializer 0x142aa21d0 and its atexit
// destructor 0x142bdb5a0.
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");
}   // namespace f4m_142aa21d0

// @f4 0x142aa2230
namespace f4m_142aa2230 {
// src: PC_PDB_2019 0x142aa2230: sCameraPathNif. One definition, two functions: its dynamic initializer 0x142aa2230 and its atexit
// destructor 0x142bdb5e0.
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Cameras\\CameraTest.nif");
}   // namespace f4m_142aa2230

// @f4 0x142aa22f0
namespace f4m_142aa22f0 {
// src: PC_PDB_2019 0x142aa22f0: sCopyProtectionMessage2. One definition, two functions: its dynamic initializer 0x142aa22f0 and its atexit
// destructor 0x142bdb660.
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Fallout4 Disc.");
}   // namespace f4m_142aa22f0

// @f4 0x142aa2350
namespace f4m_142aa2350 {
// src: PC_PDB_2019 0x142aa2350: sCopyProtectionMessage. One definition, two functions: its dynamic initializer 0x142aa2350 and its atexit
// destructor 0x142bdb6a0.
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");
}   // namespace f4m_142aa2350

// @f4 0x142aa23b0
namespace f4m_142aa23b0 {
// src: PC_PDB_2019 0x142aa23b0: sCopyProtectionTitle2. One definition, two functions: its dynamic initializer 0x142aa23b0 and its atexit
// destructor 0x142bdb6e0.
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Fallout4 Disc Not Found");
}   // namespace f4m_142aa23b0

// @f4 0x142aa2410
namespace f4m_142aa2410 {
// src: PC_PDB_2019 0x142aa2410: sCopyProtectionTitle. One definition, two functions: its dynamic initializer 0x142aa2410 and its atexit
// destructor 0x142bdb720.
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");
}   // namespace f4m_142aa2410

// @f4 0x142aa2470
namespace f4m_142aa2470 {
// src: PC_PDB_2019 0x142aa2470: sDebugText. One definition, two functions: its dynamic initializer 0x142aa2470 and its atexit
// destructor 0x142bdb760.
SettingT<INISettingCollection> sDebugText("sDebugText:Display", "VATS");
}   // namespace f4m_142aa2470

// @f4 0x142aa2500
namespace f4m_142aa2500 {
// src: PC_PDB_2019 0x142aa2500: sEssentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa2500 and its atexit
// destructor 0x142bdb7b0.
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");
}   // namespace f4m_142aa2500

// @f4 0x142aa2560
namespace f4m_142aa2560 {
// src: PC_PDB_2019 0x142aa2560: sFaceEmotionalIdlesAsset. One definition, two functions: its dynamic initializer 0x142aa2560 and its atexit
// destructor 0x142bdb7f0.
SettingT<INISettingCollection> sFaceEmotionalIdlesAsset("sFaceEmotionalIdlesAsset:FaceGen", "Misc\\FaceEmotions.bin");
}   // namespace f4m_142aa2560

// @f4 0x142aa2620
namespace f4m_142aa2620 {
// src: PC_PDB_2019 0x142aa2620: sHideTexturePath. One definition, two functions: its dynamic initializer 0x142aa2620 and its atexit
// destructor 0x142bdb870.
SettingT<INISettingCollection> sHideTexturePath("sHideTexturePath:Display", "");
}   // namespace f4m_142aa2620

// @f4 0x142aa2680
namespace f4m_142aa2680 {
// src: PC_PDB_2019 0x142aa2680: sMasterArchiveList. One definition, two functions: its dynamic initializer 0x142aa2680 and its atexit
// destructor 0x142bdb8b0.
SettingT<INISettingCollection> sMasterArchiveList("sArchiveList:Archive", "");
}   // namespace f4m_142aa2680

// @f4 0x142aa26e0
namespace f4m_142aa26e0 {
// src: PC_PDB_2019 0x142aa26e0: sMissingAssetSoundFile. One definition, two functions: its dynamic initializer 0x142aa26e0 and its atexit
// destructor 0x142bdb8f0.
SettingT<INISettingCollection> sMissingAssetSoundFile("sMissingAssetSoundFile:Audio", "");
}   // namespace f4m_142aa26e0

// @f4 0x142aa2a70
namespace f4m_142aa2a70 {
// src: PC_PDB_2019 0x142aa2a70: sStartingCell. One definition, two functions: its dynamic initializer 0x142aa2a70 and its atexit
// destructor 0x142bdbb40.
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");
}   // namespace f4m_142aa2a70

// @f4 0x142aa2ad0
namespace f4m_142aa2ad0 {
// src: PC_PDB_2019 0x142aa2ad0: sStartingCellX. One definition, two functions: its dynamic initializer 0x142aa2ad0 and its atexit
// destructor 0x142bdbb80.
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");
}   // namespace f4m_142aa2ad0

// @f4 0x142aa2b30
namespace f4m_142aa2b30 {
// src: PC_PDB_2019 0x142aa2b30: sStartingCellY. One definition, two functions: its dynamic initializer 0x142aa2b30 and its atexit
// destructor 0x142bdbbc0.
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");
}   // namespace f4m_142aa2b30

// @f4 0x142aa2b90
namespace f4m_142aa2b90 {
// src: PC_PDB_2019 0x142aa2b90: sStartingConsoleCommand. One definition, two functions: its dynamic initializer 0x142aa2b90 and its atexit
// destructor 0x142bdbc00.
SettingT<INISettingCollection> sStartingConsoleCommand("sStartingConsoleCommand:General", "");
}   // namespace f4m_142aa2b90

// @f4 0x142aa2bf0
namespace f4m_142aa2bf0 {
// src: PC_PDB_2019 0x142aa2bf0: sStartingWorld. One definition, two functions: its dynamic initializer 0x142aa2bf0 and its atexit
// destructor 0x142bdbc40.
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");
}   // namespace f4m_142aa2bf0

// @f4 0x142aa2c80
namespace f4m_142aa2c80 {
// src: PC_PDB_2019 0x142aa2c80: sTestFile10. One definition, two functions: its dynamic initializer 0x142aa2c80 and its atexit
// destructor 0x142bdbc90.
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");
}   // namespace f4m_142aa2c80

// @f4 0x142aa2ce0
namespace f4m_142aa2ce0 {
// src: PC_PDB_2019 0x142aa2ce0: sTestFile1. One definition, two functions: its dynamic initializer 0x142aa2ce0 and its atexit
// destructor 0x142bdbcd0.
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");
}   // namespace f4m_142aa2ce0

// @f4 0x142aa2d40
namespace f4m_142aa2d40 {
// src: PC_PDB_2019 0x142aa2d40: sTestFile2. One definition, two functions: its dynamic initializer 0x142aa2d40 and its atexit
// destructor 0x142bdbd10.
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");
}   // namespace f4m_142aa2d40

// @f4 0x142aa2da0
namespace f4m_142aa2da0 {
// src: PC_PDB_2019 0x142aa2da0: sTestFile3. One definition, two functions: its dynamic initializer 0x142aa2da0 and its atexit
// destructor 0x142bdbd50.
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");
}   // namespace f4m_142aa2da0

// @f4 0x142aa2e00
namespace f4m_142aa2e00 {
// src: PC_PDB_2019 0x142aa2e00: sTestFile4. One definition, two functions: its dynamic initializer 0x142aa2e00 and its atexit
// destructor 0x142bdbd90.
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");
}   // namespace f4m_142aa2e00

// @f4 0x142aa2e60
namespace f4m_142aa2e60 {
// src: PC_PDB_2019 0x142aa2e60: sTestFile5. One definition, two functions: its dynamic initializer 0x142aa2e60 and its atexit
// destructor 0x142bdbdd0.
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");
}   // namespace f4m_142aa2e60

// @f4 0x142aa2ec0
namespace f4m_142aa2ec0 {
// src: PC_PDB_2019 0x142aa2ec0: sTestFile6. One definition, two functions: its dynamic initializer 0x142aa2ec0 and its atexit
// destructor 0x142bdbe10.
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");
}   // namespace f4m_142aa2ec0

// @f4 0x142aa2f20
namespace f4m_142aa2f20 {
// src: PC_PDB_2019 0x142aa2f20: sTestFile7. One definition, two functions: its dynamic initializer 0x142aa2f20 and its atexit
// destructor 0x142bdbe50.
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");
}   // namespace f4m_142aa2f20

// @f4 0x142aa2f80
namespace f4m_142aa2f80 {
// src: PC_PDB_2019 0x142aa2f80: sTestFile8. One definition, two functions: its dynamic initializer 0x142aa2f80 and its atexit
// destructor 0x142bdbe90.
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");
}   // namespace f4m_142aa2f80

// @f4 0x142aa2fe0
namespace f4m_142aa2fe0 {
// src: PC_PDB_2019 0x142aa2fe0: sTestFile9. One definition, two functions: its dynamic initializer 0x142aa2fe0 and its atexit
// destructor 0x142bdbed0.
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");
}   // namespace f4m_142aa2fe0
