// src/f4staging/f4blk_142bd0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bdb030
namespace f4m_142bdb030 {
// src: PC_PDB_2019 0x142aa1a50: iMultiplexDecompressionBufferSize. One definition, two functions: its dynamic initializer 0x142aa1a50 and its atexit
// destructor 0x142bdb030.
SettingT<INISettingCollection> iMultiplexDecompressionBufferSize("iMultiplexDecompressionBufferSize:Archive", 65536);
}   // namespace f4m_142bdb030

// @f4 0x142bdb070
namespace f4m_142bdb070 {
// src: PC_PDB_2019 0x142aa1ab0: iPlayerFlyMountHighQueuedRefCount. One definition, two functions: its dynamic initializer 0x142aa1ab0 and its atexit
// destructor 0x142bdb070.
SettingT<INISettingCollection> iPlayerFlyMountHighQueuedRefCount("iPlayerFlyMountHighQueuedRefCount:General", 200);
}   // namespace f4m_142bdb070

// @f4 0x142bdb0b0
namespace f4m_142bdb0b0 {
// src: PC_PDB_2019 0x142aa1b10: iPreloadPlayerFlyMountPathCellsGridSize. One definition, two functions: its dynamic initializer 0x142aa1b10 and its atexit
// destructor 0x142bdb0b0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsGridSize("iPreloadPlayerFlyMountPathCellsGridSize:General", 3);
}   // namespace f4m_142bdb0b0

// @f4 0x142bdb0f0
namespace f4m_142bdb0f0 {
// src: PC_PDB_2019 0x142aa1b70: iPreloadPlayerFlyMountPathCellsMax. One definition, two functions: its dynamic initializer 0x142aa1b70 and its atexit
// destructor 0x142bdb0f0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsMax("iPreloadPlayerFlyMountPathCellsMax:General", 6);
}   // namespace f4m_142bdb0f0

// @f4 0x142bdb130
namespace f4m_142bdb130 {
// src: PC_PDB_2019 0x142aa1bd0: iRetainDirectoryStringTable. One definition, two functions: its dynamic initializer 0x142aa1bd0 and its atexit
// destructor 0x142bdb130.
SettingT<INISettingCollection> iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);
}   // namespace f4m_142bdb130

// @f4 0x142bdb170
namespace f4m_142bdb170 {
// src: PC_PDB_2019 0x142aa1c30: iRetainFilenameOffsetTable. One definition, two functions: its dynamic initializer 0x142aa1c30 and its atexit
// destructor 0x142bdb170.
SettingT<INISettingCollection> iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);
}   // namespace f4m_142bdb170

// @f4 0x142bdb1b0
namespace f4m_142bdb1b0 {
// src: PC_PDB_2019 0x142aa1c90: iRetainFilenameStringTable. One definition, two functions: its dynamic initializer 0x142aa1c90 and its atexit
// destructor 0x142bdb1b0.
SettingT<INISettingCollection> iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);
}   // namespace f4m_142bdb1b0

// @f4 0x142bdb210
namespace f4m_142bdb210 {
// src: PC_PDB_2019 0x142aa1d00: pAbortText. One definition, two functions: its dynamic initializer 0x142aa1d00 and its atexit
// destructor 0x142bdb210.
SettingT<GameSettingCollection> pAbortText("sAbortText", "Abort");
}   // namespace f4m_142bdb210

// @f4 0x142bdb250
namespace f4m_142bdb250 {
// src: PC_PDB_2019 0x142aa1d60: pContinueText. One definition, two functions: its dynamic initializer 0x142aa1d60 and its atexit
// destructor 0x142bdb250.
SettingT<GameSettingCollection> pContinueText("sContinueText", "Continue Running Executable?");
}   // namespace f4m_142bdb250

// @f4 0x142bdb290
namespace f4m_142bdb290 {
// src: PC_PDB_2019 0x142aa1dc0: pIgnoreText. One definition, two functions: its dynamic initializer 0x142aa1dc0 and its atexit
// destructor 0x142bdb290.
SettingT<GameSettingCollection> pIgnoreText("sIgnoreText", "Ignore");
}   // namespace f4m_142bdb290

// @f4 0x142bdb2d0
namespace f4m_142bdb2d0 {
// src: PC_PDB_2019 0x142aa1e20: pNoText. One definition, two functions: its dynamic initializer 0x142aa1e20 and its atexit
// destructor 0x142bdb2d0.
SettingT<GameSettingCollection> pNoText("sNoText", "No");
}   // namespace f4m_142bdb2d0

// @f4 0x142bdb310
namespace f4m_142bdb310 {
// src: PC_PDB_2019 0x142aa1e80: pOKText. One definition, two functions: its dynamic initializer 0x142aa1e80 and its atexit
// destructor 0x142bdb310.
SettingT<GameSettingCollection> pOKText("sOKText", "OK");
}   // namespace f4m_142bdb310

// @f4 0x142bdb380
namespace f4m_142bdb380 {
// src: PC_PDB_2019 0x142aa1ef0: pRetryText. One definition, two functions: its dynamic initializer 0x142aa1ef0 and its atexit
// destructor 0x142bdb380.
SettingT<GameSettingCollection> pRetryText("sRetryText", "Retry");
}   // namespace f4m_142bdb380

// @f4 0x142bdb3c0
namespace f4m_142bdb3c0 {
// src: PC_PDB_2019 0x142aa1f50: pYesText. One definition, two functions: its dynamic initializer 0x142aa1f50 and its atexit
// destructor 0x142bdb3c0.
SettingT<GameSettingCollection> pYesText("sYesText", "Yes");
}   // namespace f4m_142bdb3c0

// @f4 0x142bdb400
namespace f4m_142bdb400 {
// src: PC_PDB_2019 0x142aa1fb0: pYesToAllText. One definition, two functions: its dynamic initializer 0x142aa1fb0 and its atexit
// destructor 0x142bdb400.
SettingT<GameSettingCollection> pYesToAllText("sYesToAllText", "Yes to All");
}   // namespace f4m_142bdb400

// @f4 0x142bdb490
namespace f4m_142bdb490 {
// src: PC_PDB_2019 0x142aa2020: sArchiveInvalidationFile. One definition, two functions: its dynamic initializer 0x142aa2020 and its atexit
// destructor 0x142bdb490.
SettingT<INISettingCollection> sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");
}   // namespace f4m_142bdb490

// @f4 0x142bdb4d0
namespace f4m_142bdb4d0 {
// src: PC_PDB_2019 0x142aa2080: sAudioAPI. One definition, two functions: its dynamic initializer 0x142aa2080 and its atexit
// destructor 0x142bdb4d0.
SettingT<INISettingCollection> sAudioAPI("sAudioAPI:Audio", "XAudio2");
}   // namespace f4m_142bdb4d0

// @f4 0x142bdb560
namespace f4m_142bdb560 {
// src: PC_PDB_2019 0x142aa2170: sCameraOffsetID. One definition, two functions: its dynamic initializer 0x142aa2170 and its atexit
// destructor 0x142bdb560.
SettingT<INISettingCollection> sCameraOffsetID("sOffsetID:CameraPath", "");
}   // namespace f4m_142bdb560

// @f4 0x142bdb5a0
namespace f4m_142bdb5a0 {
// src: PC_PDB_2019 0x142aa21d0: sCameraPathDir. One definition, two functions: its dynamic initializer 0x142aa21d0 and its atexit
// destructor 0x142bdb5a0.
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");
}   // namespace f4m_142bdb5a0

// @f4 0x142bdb5e0
namespace f4m_142bdb5e0 {
// src: PC_PDB_2019 0x142aa2230: sCameraPathNif. One definition, two functions: its dynamic initializer 0x142aa2230 and its atexit
// destructor 0x142bdb5e0.
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Cameras\\CameraTest.nif");
}   // namespace f4m_142bdb5e0

// @f4 0x142bdb660
namespace f4m_142bdb660 {
// src: PC_PDB_2019 0x142aa22f0: sCopyProtectionMessage2. One definition, two functions: its dynamic initializer 0x142aa22f0 and its atexit
// destructor 0x142bdb660.
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Fallout4 Disc.");
}   // namespace f4m_142bdb660

// @f4 0x142bdb6a0
namespace f4m_142bdb6a0 {
// src: PC_PDB_2019 0x142aa2350: sCopyProtectionMessage. One definition, two functions: its dynamic initializer 0x142aa2350 and its atexit
// destructor 0x142bdb6a0.
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");
}   // namespace f4m_142bdb6a0

// @f4 0x142bdb6e0
namespace f4m_142bdb6e0 {
// src: PC_PDB_2019 0x142aa23b0: sCopyProtectionTitle2. One definition, two functions: its dynamic initializer 0x142aa23b0 and its atexit
// destructor 0x142bdb6e0.
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Fallout4 Disc Not Found");
}   // namespace f4m_142bdb6e0

// @f4 0x142bdb720
namespace f4m_142bdb720 {
// src: PC_PDB_2019 0x142aa2410: sCopyProtectionTitle. One definition, two functions: its dynamic initializer 0x142aa2410 and its atexit
// destructor 0x142bdb720.
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");
}   // namespace f4m_142bdb720

// @f4 0x142bdb760
namespace f4m_142bdb760 {
// src: PC_PDB_2019 0x142aa2470: sDebugText. One definition, two functions: its dynamic initializer 0x142aa2470 and its atexit
// destructor 0x142bdb760.
SettingT<INISettingCollection> sDebugText("sDebugText:Display", "VATS");
}   // namespace f4m_142bdb760

// @f4 0x142bdb7b0
namespace f4m_142bdb7b0 {
// src: PC_PDB_2019 0x142aa2500: sEssentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa2500 and its atexit
// destructor 0x142bdb7b0.
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");
}   // namespace f4m_142bdb7b0

// @f4 0x142bdb7f0
namespace f4m_142bdb7f0 {
// src: PC_PDB_2019 0x142aa2560: sFaceEmotionalIdlesAsset. One definition, two functions: its dynamic initializer 0x142aa2560 and its atexit
// destructor 0x142bdb7f0.
SettingT<INISettingCollection> sFaceEmotionalIdlesAsset("sFaceEmotionalIdlesAsset:FaceGen", "Misc\\FaceEmotions.bin");
}   // namespace f4m_142bdb7f0

// @f4 0x142bdb870
namespace f4m_142bdb870 {
// src: PC_PDB_2019 0x142aa2620: sHideTexturePath. One definition, two functions: its dynamic initializer 0x142aa2620 and its atexit
// destructor 0x142bdb870.
SettingT<INISettingCollection> sHideTexturePath("sHideTexturePath:Display", "");
}   // namespace f4m_142bdb870

// @f4 0x142bdb8b0
namespace f4m_142bdb8b0 {
// src: PC_PDB_2019 0x142aa2680: sMasterArchiveList. One definition, two functions: its dynamic initializer 0x142aa2680 and its atexit
// destructor 0x142bdb8b0.
SettingT<INISettingCollection> sMasterArchiveList("sArchiveList:Archive", "");
}   // namespace f4m_142bdb8b0

// @f4 0x142bdb8f0
namespace f4m_142bdb8f0 {
// src: PC_PDB_2019 0x142aa26e0: sMissingAssetSoundFile. One definition, two functions: its dynamic initializer 0x142aa26e0 and its atexit
// destructor 0x142bdb8f0.
SettingT<INISettingCollection> sMissingAssetSoundFile("sMissingAssetSoundFile:Audio", "");
}   // namespace f4m_142bdb8f0

// @f4 0x142bdbb40
namespace f4m_142bdbb40 {
// src: PC_PDB_2019 0x142aa2a70: sStartingCell. One definition, two functions: its dynamic initializer 0x142aa2a70 and its atexit
// destructor 0x142bdbb40.
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");
}   // namespace f4m_142bdbb40

// @f4 0x142bdbb80
namespace f4m_142bdbb80 {
// src: PC_PDB_2019 0x142aa2ad0: sStartingCellX. One definition, two functions: its dynamic initializer 0x142aa2ad0 and its atexit
// destructor 0x142bdbb80.
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");
}   // namespace f4m_142bdbb80

// @f4 0x142bdbbc0
namespace f4m_142bdbbc0 {
// src: PC_PDB_2019 0x142aa2b30: sStartingCellY. One definition, two functions: its dynamic initializer 0x142aa2b30 and its atexit
// destructor 0x142bdbbc0.
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");
}   // namespace f4m_142bdbbc0

// @f4 0x142bdbc00
namespace f4m_142bdbc00 {
// src: PC_PDB_2019 0x142aa2b90: sStartingConsoleCommand. One definition, two functions: its dynamic initializer 0x142aa2b90 and its atexit
// destructor 0x142bdbc00.
SettingT<INISettingCollection> sStartingConsoleCommand("sStartingConsoleCommand:General", "");
}   // namespace f4m_142bdbc00

// @f4 0x142bdbc40
namespace f4m_142bdbc40 {
// src: PC_PDB_2019 0x142aa2bf0: sStartingWorld. One definition, two functions: its dynamic initializer 0x142aa2bf0 and its atexit
// destructor 0x142bdbc40.
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");
}   // namespace f4m_142bdbc40

// @f4 0x142bdbc90
namespace f4m_142bdbc90 {
// src: PC_PDB_2019 0x142aa2c80: sTestFile10. One definition, two functions: its dynamic initializer 0x142aa2c80 and its atexit
// destructor 0x142bdbc90.
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");
}   // namespace f4m_142bdbc90

// @f4 0x142bdbcd0
namespace f4m_142bdbcd0 {
// src: PC_PDB_2019 0x142aa2ce0: sTestFile1. One definition, two functions: its dynamic initializer 0x142aa2ce0 and its atexit
// destructor 0x142bdbcd0.
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");
}   // namespace f4m_142bdbcd0

// @f4 0x142bdbd10
namespace f4m_142bdbd10 {
// src: PC_PDB_2019 0x142aa2d40: sTestFile2. One definition, two functions: its dynamic initializer 0x142aa2d40 and its atexit
// destructor 0x142bdbd10.
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");
}   // namespace f4m_142bdbd10

// @f4 0x142bdbd50
namespace f4m_142bdbd50 {
// src: PC_PDB_2019 0x142aa2da0: sTestFile3. One definition, two functions: its dynamic initializer 0x142aa2da0 and its atexit
// destructor 0x142bdbd50.
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");
}   // namespace f4m_142bdbd50

// @f4 0x142bdbd90
namespace f4m_142bdbd90 {
// src: PC_PDB_2019 0x142aa2e00: sTestFile4. One definition, two functions: its dynamic initializer 0x142aa2e00 and its atexit
// destructor 0x142bdbd90.
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");
}   // namespace f4m_142bdbd90

// @f4 0x142bdbdd0
namespace f4m_142bdbdd0 {
// src: PC_PDB_2019 0x142aa2e60: sTestFile5. One definition, two functions: its dynamic initializer 0x142aa2e60 and its atexit
// destructor 0x142bdbdd0.
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");
}   // namespace f4m_142bdbdd0

// @f4 0x142bdbe10
namespace f4m_142bdbe10 {
// src: PC_PDB_2019 0x142aa2ec0: sTestFile6. One definition, two functions: its dynamic initializer 0x142aa2ec0 and its atexit
// destructor 0x142bdbe10.
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");
}   // namespace f4m_142bdbe10

// @f4 0x142bdbe50
namespace f4m_142bdbe50 {
// src: PC_PDB_2019 0x142aa2f20: sTestFile7. One definition, two functions: its dynamic initializer 0x142aa2f20 and its atexit
// destructor 0x142bdbe50.
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");
}   // namespace f4m_142bdbe50

// @f4 0x142bdbe90
namespace f4m_142bdbe90 {
// src: PC_PDB_2019 0x142aa2f80: sTestFile8. One definition, two functions: its dynamic initializer 0x142aa2f80 and its atexit
// destructor 0x142bdbe90.
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");
}   // namespace f4m_142bdbe90

// @f4 0x142bdbed0
namespace f4m_142bdbed0 {
// src: PC_PDB_2019 0x142aa2fe0: sTestFile9. One definition, two functions: its dynamic initializer 0x142aa2fe0 and its atexit
// destructor 0x142bdbed0.
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");
}   // namespace f4m_142bdbed0

// @f4 0x142bdbf10
namespace f4m_142bdbf10 {
// src: PC_PDB_2019 0x142aa3040: sUnessentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa3040 and its atexit
// destructor 0x142bdbf10.
SettingT<INISettingCollection> sUnessentialFileCacheList("sUnessentialFileCacheList:General", "");
}   // namespace f4m_142bdbf10
