// src/f4staging/f4blk_141b50000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141b591b0
namespace f4m_141b591b0 {
// A file of the operating system.  src: PC_PDB_2019 (class name)
class BSSystemFile {
public:
    // src: PC_PDB_2019 (enum names); values src: reasoned
    enum AccessMode { AM_READ = 0 };
    enum OpenMode { OM_NONE = 0, OM_CREATE = 2, OM_CREATE_ALWAYS = 4 };
    enum SeekMode { SM_SET = 0, SM_CUR = 1, SM_END = 2 };
    enum ErrorCode { EC_NONE = 0 };

    // src: PC_PDB_2019 (bound names)
    BSSystemFile();
    BSSystemFile(const char* apName, AccessMode aeAccess, OpenMode aeOpen, bool abOwnsBuffer, unsigned __int64 auiBufferSize,
                 bool abSequential);
    ~BSSystemFile();
    BSSystemFile& operator=(BSSystemFile&& arFile);

    // src: reasoned
    ErrorCode GetErrorCode() const { return ErrorCode(uiFlags & 0x3fffffff); }
    ErrorCode Seek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos)
    {
        ErrorCode eResult = DoSeek(aiOffset, aeMode, auiPos);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& auiRead)
    {
        ErrorCode eResult = DoRead(apBuffer, auiSize, auiRead);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }
    ErrorCode Write(const void* apBuffer, unsigned __int64 auiSize, unsigned __int64& auiWritten)
    {
        ErrorCode eResult = DoWrite(apBuffer, auiSize, auiWritten);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }

private:
    // src: PC_PDB_2019 (bound names)
    ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos) const;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& auiRead) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiSize, unsigned __int64& auiWritten) const;

protected:
    unsigned int uiFlags;
    void* hFile;
};

// A file of B-tree pages.  src: PC_PDB_2019 (class name)
class BSBTreeFile {
public:
    // The pages of one B-tree on disk.  src: PC_PDB_2019 (class name, field names and types)
    class PageFile {
    public:
        // src: PC_PDB_2019 0x141b591b0
        PageFile(const char* apPath, unsigned int auiPageSize, unsigned int auiInitialSize, BSSystemFile::AccessMode aeAccessMode,
                 BSSystemFile::OpenMode aeOpenMode);

        // The start of the file.  src: reasoned
        struct Header {
            unsigned int uiMagic;
            unsigned int uiLogicalSize;
            unsigned int uiPageSize;
            unsigned int uiPageShift;
        };

        BSSystemFile File;            // +00
        unsigned int uiOwnerCount;    // +10
        unsigned int uiPhysicalSize;  // +14
        unsigned int uiLogicalSize;   // +18
        unsigned int uiPageSize;      // +1C
        unsigned int uiPageShift;     // +20
        bool bValid;                  // +24
    };
};

// Opens the page file and reads its header, or writes a new header when the file is created.
// src: PC_PDB_2019 0x141b591b0
BSBTreeFile::PageFile::PageFile(const char* apPath, unsigned int auiPageSize, unsigned int auiInitialSize,
                                BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode) :
    File(apPath, aeAccessMode, aeOpenMode, false, auiInitialSize < auiPageSize ? auiPageSize : auiInitialSize, false),
    uiOwnerCount(0), uiPhysicalSize(0), uiLogicalSize(0), uiPageSize(auiPageSize)
{
    unsigned long ulShift = 0;
    _BitScanReverse(&ulShift, auiPageSize);
    uiPageShift = ulShift;
    bValid = false;
    unsigned __int64 uiPos = 0;
    bool bOpened = false;
    Header kHeader;
    if (aeOpenMode != BSSystemFile::OM_CREATE && aeOpenMode != BSSystemFile::OM_CREATE_ALWAYS &&
        File.GetErrorCode() == BSSystemFile::EC_NONE) {
        if (File.Seek(0, BSSystemFile::SM_SET, uiPos) == BSSystemFile::EC_NONE &&
            File.Read(&kHeader, sizeof(kHeader), uiPos) == BSSystemFile::EC_NONE && uiPos == sizeof(kHeader)) {
            bool bBad = true;
            if (kHeader.uiMagic == 0x9a6ef17e) {
                uiPageSize = kHeader.uiPageSize;
                uiLogicalSize = kHeader.uiLogicalSize;
                uiPageShift = kHeader.uiPageShift;
                File.Seek(0, BSSystemFile::SM_END, uiPos);
                uiPhysicalSize = (unsigned int)uiPos;
                bBad = uiPhysicalSize < uiLogicalSize;
            }
            bValid = !bBad;
            bOpened = true;
        }
    }
    if (!bOpened && File.GetErrorCode() == BSSystemFile::EC_NONE) {
        unsigned int uiNewSize = auiInitialSize;
        if (uiNewSize < auiPageSize)
            uiNewSize = auiPageSize;
        kHeader.uiMagic = 0x9a6ef17e;
        kHeader.uiPageSize = auiPageSize;
        kHeader.uiLogicalSize = auiPageSize;
        if (File.Seek(0, BSSystemFile::SM_SET, uiPos) == BSSystemFile::EC_NONE &&
            File.Write(&kHeader, sizeof(kHeader), uiPos) == BSSystemFile::EC_NONE) {
            uiPhysicalSize = uiNewSize;
            uiLogicalSize = auiPageSize;
            bValid = true;
        }
    }
    if (!bValid)
        File = BSSystemFile();
}
}   // namespace f4m_141b591b0
