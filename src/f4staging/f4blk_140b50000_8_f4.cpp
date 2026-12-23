// src/f4staging/f4blk_140b50000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>

// @f4 0x140b58700
namespace f4m_140b58700 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

// A fixed-capacity string with its own buffer.  src: PC_PDB_2019 (FilePathUtilities::Join's parameter type)
template <int N> class BSStaticStringT {
public:
  BSStaticStringT() : pString(0), uiLength(0) {}
  const char *c_str() const { return pString ? pString : ""; }

  char Buffer[N];
  char *pString;
  uint32_t uiLength;
};

namespace FilePathUtilities {
bool Join(const char *apPath, const char *apName, BSStaticStringT<MAX_PATH> &arResult);
}

int BSsprintf(char *apBuffer, size_t auiBufferSize, const char *apFormat, ...);

class BSSystemFile {
public:
  enum ErrorCode { kErrorNone = 0 };
  static ErrorCode DeleteFile(const char *apPath);
};

class CreationClubMenu;

// The lambda CreationClubMenu passes in: it captures the menu and deletes the creation files (*.ckm) it is
// given. It is passed by value (8 bytes), so it lives in its home slot across the loop.
struct DeleteCreationFile {
  CreationClubMenu *pMenu;

  BSContainer::ForEachResult operator()(const char *apPath) const {
    const char *pExtension = strrchr(apPath, '.');
    if (pExtension && _stricmp(pExtension, ".ckm") == 0)
      BSSystemFile::DeleteFile(apPath);
    return BSContainer::kContinue;
  }
};

class BSSystemDir {
public:
  BSSystemDir(const char *apPath);
  ~BSSystemDir();
  BSSystemFile::ErrorCode NextEntry(bool &abCompleted);

  static BSContainer::ForEachResult FUN_140b58700(const char *apPath,
                                                  DeleteCreationFile arFunctor,
                                                  bool abRecurse);

  char DirPath_[260];
  void *Handle_;
  WIN32_FIND_DATAA FindData_;
  bool bFirstFile;
  BSSystemFile::ErrorCode eLastError;
  unsigned __int64 uiEntryPos;
};

// src: PC_PDB_2019 0x140b58700 (BSSystemDir::ForEachFile<lambda>, instantiated for CreationClubMenu)
BSContainer::ForEachResult BSSystemDir::FUN_140b58700(const char *apPath,
                                                      DeleteCreationFile arFunctor,
                                                      bool abRecurse) {
  BSContainer::ForEachResult result = BSContainer::kContinue;
  BSSystemDir systemDir(apPath);
  if (systemDir.eLastError == BSSystemFile::kErrorNone) {
    bool bcompleted = false;
    while (result == BSContainer::kContinue && !bcompleted &&
           systemDir.eLastError == BSSystemFile::kErrorNone) {
      if (systemDir.NextEntry(bcompleted) == BSSystemFile::kErrorNone && !bcompleted) {
        const bool bIsDirectory = (systemDir.FindData_.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (bIsDirectory && abRecurse) {
          if (_stricmp(systemDir.FindData_.cFileName, ".") != 0 &&
              _stricmp(systemDir.FindData_.cFileName, "..") != 0) {
            BSStaticStringT<MAX_PATH> pathToCheck;
            FilePathUtilities::Join(apPath, systemDir.FindData_.cFileName, pathToCheck);
            result = FUN_140b58700(pathToCheck.c_str(), arFunctor, true);
          }
        } else if (systemDir.FindData_.dwFileAttributes &
                   (FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_NORMAL | FILE_ATTRIBUTE_SPARSE_FILE)) {
          char pfullPath[MAX_PATH];
          BSsprintf(pfullPath, MAX_PATH, "%s/%s", apPath, systemDir.FindData_.cFileName);
          result = arFunctor(pfullPath);
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_140b58700
