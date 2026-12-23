// src/f4staging/f4blk_142110000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142116450
namespace f4m_142116450 {
// FUN_142116450: 132 bytes.
// Real name (PC_PDB_2019): Scaleform::MemoryFile::MemoryFile
// Declaration: Scaleform::MemoryFile::MemoryFile(char const* pfileName, unsigned char const* pBuffer, int buffSize)
// Decorated: ??0MemoryFile@Scaleform@@QEAA@PEBDPEBEH@Z
// Original source file: BSMenu/BSScaleformFileOpener.cpp
// Tag it: // src: PC_PDB_2019 0x142116450   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142116450` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace Scaleform
{
    // src: Scaleform (String, reduced)
    class String
    {
    public:
        String(const char* pdata);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    // src: Scaleform (RefCountImpl)
    class __declspec(novtable) RefCountImpl : public RefCountImplCore
    {
    };

    // src: Scaleform (File)
    class __declspec(novtable) File : public RefCountImpl
    {
    };

    // src: PC_PDB_2019 0x142116450
    class MemoryFile : public File
    {
    public:
        MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize);
        virtual ~MemoryFile();

        String FilePath;                  // 10
        const unsigned char* pFileData;   // 18
        int FileSize;                     // 20
        int FileIndex;                    // 24
        bool Valid;                       // 28
    };

    MemoryFile::MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize)
        : FilePath(pfileName)
    {
        pFileData = pBuffer;
        FileSize = buffSize;
        FileIndex = 0;
        Valid = (pfileName && pBuffer && buffSize > 0) ? true : false;
    }
}
}   // namespace f4m_142116450
