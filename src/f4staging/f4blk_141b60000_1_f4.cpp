// src/f4staging/f4blk_141b60000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b61c30
namespace f4m_141b61c30 {
extern const char DAT_142c4bb83[];
extern const char DAT_142e10480[];
class FixedStringBuffer260 {
public:
  char storage[260];
  char *text;
  unsigned length;
  FixedStringBuffer260() : text(0), length(0) {}
  const char *c_str() const { return text ? text : DAT_142c4bb83; }
};
extern int FormatFixedString260(FixedStringBuffer260 *, const char *, ...);

class BSFixedString {
public:
  void *data;
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const char *apString);
};

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const;
  virtual size_t GetPosition() const;
  virtual BSStorageDefs::ErrorCode Seek(size_t aOffset, int aSeekMode) const;
  virtual BSStorageDefs::ErrorCode Read(size_t aNumBytes, void *apBytes) const;
};
template <class T> class BSScrapArray;

namespace BTar {
enum Result { kSuccess = 0, kBadFormat = 1, kEmpty = 2, kReadError = 3 };
Result Extract(const BSStorage &aSource, const char *apDestinationFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest);
}
extern int FUN_141b62250(const BSStorage &aBTarFile, const BSFixedString &aFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest);

template <class T> static inline BTar::Result ReadValue(const BSStorage &aSource, T &aValue) {
  T value;
  BSStorageDefs::ErrorCode error = aSource.Read(sizeof(T), &value);
  if (error == BSStorageDefs::kNone)
    aValue = value;
  return error == BSStorageDefs::kNone ? BTar::kSuccess : BTar::kReadError;
}
template <class T> static inline BTar::Result ReadValue2(const BSStorage &aSource, T &aValue) {
  T value;
  if (aSource.Read(sizeof(T), &value) == BSStorageDefs::kNone) {
    aValue = value;
    return BTar::kSuccess;
  }
  return BTar::kReadError;

}

static inline BTar::Result ReadHeader(const BSStorage &aSource, unsigned short &arFileCount) {
  unsigned int magic = 0;
  BTar::Result result = ReadValue(aSource, magic);
  if (result == BTar::kSuccess) {
    if (magic != 0x52415442)
      result = BTar::kBadFormat;
    else {
      unsigned short version;
      if (ReadValue2(aSource, version) != BTar::kSuccess)
        result = BTar::kReadError;
      else if (version != 1)
        result = BTar::kBadFormat;
      else if (ReadValue2(aSource, arFileCount) != BTar::kSuccess)
        result = BTar::kReadError;
    }
  }
  return result;
}

// src: PC_PDB_2019 0x141b61c30
BTar::Result BTar::Extract(const BSStorage &aSource, const char *apDestinationFolder, const BSScrapArray<BSFixedString> *apExtensionBlacklist, BSStorage *apFileManifest) {
  unsigned short fileCount;
  Result result = ReadHeader(aSource, fileCount);
  if (result == kSuccess) {
    if (fileCount == 0)
      return kEmpty;
    BSFixedString folderWithSlash;
  if (apDestinationFolder && *apDestinationFolder) {
    char last = apDestinationFolder[strlen(apDestinationFolder) - 1];
    if (last == '\\' || last == '/')
      folderWithSlash = apDestinationFolder;
    else {
      FixedStringBuffer260 folderBuffer;
      FormatFixedString260(&folderBuffer, DAT_142e10480, apDestinationFolder);
      folderWithSlash = folderBuffer.c_str();
    }
  }
  for (int i = 0; i < fileCount && result == kSuccess; ++i)
    result = (Result)FUN_141b62250(aSource, folderWithSlash, apExtensionBlacklist, apFileManifest);
  }
  return result;
}
}   // namespace f4m_141b61c30
