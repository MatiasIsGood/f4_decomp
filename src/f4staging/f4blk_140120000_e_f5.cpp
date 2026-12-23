// src/f4staging/f4blk_140120000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <errno.h>
#include <string.h>

// @f4 0x14012e4a0
namespace f4m_14012e4a0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern char const DAT_142c57af4[];
extern bool DAT_1436d59a8;
extern unsigned DAT_1436d59c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <unsigned N> class BSStaticStringT {
  char storage[N];
  char *text;
  unsigned length;

public:
  BSStaticStringT() : text(0), length(0) {}
  char const *c_str() const { return text ? text : ""; }
};
class NiFile {
public:
  enum OpenMode { READ_ONLY, WRITE_ONLY, APPEND_ONLY, READ_WRITE };
};
class BSSystemFile {
public:
  enum AccessMode { Read };
  enum OpenMode { OpenExisting };
  struct Info {
    unsigned __int64 accessTime, modifyTime, createTime, fileSize;
  };
  unsigned uiFlags;
  void *hFile;
  BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64,
               bool);
  ~BSSystemFile();
  bool GetInfo(Info &);
};
namespace BSResource {
struct Info {
  unsigned __int64 modifyTime, createTime, fileSize;
  Info() {
    fileSize = 0;
    modifyTime = 0;
    createTime = 0;
  }
};
class Location {
public:
  virtual ~Location();
  virtual void DoMount();
  virtual void DoUnmount();
  virtual void DoCreateStream();
  virtual void DoCreateAsyncStream();
  virtual void DoTraversePrefix();
  virtual void DoGetInfo();
  virtual void DoGetInfoWithLocation();
  virtual void DoDelete();
  virtual const char *DoGetName() const;
};
} // namespace BSResource
extern void *FUN_1400030d0(unsigned __int64 aSize);
class BSFile {
public:
  virtual ~BSFile();
  virtual operator bool() const;
  virtual void Seek(__int64);
  virtual size_t GetPosition() const;
  virtual void GetBufferInfo(void *);
  virtual size_t DoRead(void *, size_t);
  virtual size_t DoWrite(void const *, size_t);
  virtual void Seek(__int64, int);
  virtual size_t GetFileSize() const;
  virtual bool Open(bool, bool);
  virtual bool AttachFileStream(void *);
  virtual unsigned GetSize();
  char streamState[68];
  bool m_bGood;
  char rest[355];
  static void *operator new(size_t bytes) { return FUN_1400030d0(bytes); }
  BSFile(char const *, NiFile::OpenMode, unsigned __int64, bool);
};
class TESFile;
extern bool FUN_141b456b0(char const *apDirPathStart, char const *apDirPathEnd,
                          void *arsReturnPath);
extern bool FUN_141b459d0(char const *apFilePath, void *arsNormPath,
                          bool abUseBackslashes);
extern char const *FUN_140053f30(char const *apString1, char const *apString2);
extern int FUN_141b7d4b0(char const *apNameText, void *arResult,
                         void *arpLocation, void *apOptionalStart);
extern int FUN_141b47cf0(BSSystemFile const *self, void *arInfo);
inline bool BSSystemFile::GetInfo(Info &info) {
  unsigned error = FUN_141b47cf0(this, &info);
  uiFlags = (uiFlags & 0x80000000) | error;
  return !error;
}
extern bool FUN_141b48030();
extern void FUN_141b54e30(BSFile *self, bool abEnable,
                          unsigned int auiPriority);
extern void FUN_140130e60(TESFile *self, bool getform);
class TESFile {
  unsigned m_lastError;
  char parentAndCache[76];
  BSFile *m_pFile;
  void *pFormUserDataBitArray, *pFormVersionBitArray, *pFormIDBitArray;
  char m_Filename[260], m_Path[260], *m_pBuffer;
  unsigned m_uiBufferAllocSize;
  char cellAndForm[48];
  unsigned m_currentchunkID, m_actualChunkSize, m_filesize;
  char offsetsAndGroups[72];
  BSSystemFile::Info m_FileInfo;
  struct {
    float version;
    unsigned count, next;
  } fileHeaderInfo;

public:
  bool OpenTES(char const *, char const *, NiFile::OpenMode, bool);
};
// src: PC_PDB_2019 0x14012e4a0
bool TESFile::OpenTES(char const *apPath, char const *apFilename,
                      NiFile::OpenMode aeAccessmode, bool abLock) {
  if (!apPath || !apFilename)
    return false;
  MemoryContext context(9);
  if (abLock)
    aeAccessmode = NiFile::WRITE_ONLY;
  if (apPath != m_Path)
    strcpy_s(m_Path, sizeof(m_Path), apPath);
  if (m_Filename != apFilename)
    strcpy_s(m_Filename, sizeof(m_Filename), apFilename);
  if (!m_pFile) {
    BSStaticStringT<260> szFilename;
    FUN_141b456b0(apPath, apFilename, &szFilename);
    FUN_141b459d0(szFilename.c_str(), &szFilename, false);
    char const *path = szFilename.c_str();
    if (*path != '/' && !FUN_140053f30(path, DAT_142c57af4)) {
      BSResource::Location *ploc = 0;
      BSResource::Info info;
      int error = FUN_141b7d4b0(szFilename.c_str(), &info, &ploc, 0);
      if (!error) {
        m_FileInfo.fileSize = info.fileSize;
        m_FileInfo.modifyTime = info.modifyTime;
        m_FileInfo.createTime = info.createTime;
        if (ploc) {
          FUN_141b456b0(ploc->DoGetName(), szFilename.c_str(), &szFilename);
          FUN_141b459d0(szFilename.c_str(), &szFilename, false);
        }
      } else {
        m_lastError = error == 1 ? 2 : 11;
        return false;
      }
    } else {
      BSSystemFile infofile(szFilename.c_str(), BSSystemFile::Read,
                            BSSystemFile::OpenExisting, false, 0, false);
      if ((infofile.uiFlags & 0x3fffffff) || !infofile.GetInfo(m_FileInfo)) {
        m_lastError = (infofile.uiFlags & 0x3fffffff) == 2 ? 2 : 11;
        return false;
      }
    }
    m_pFile = new BSFile(szFilename.c_str(), aeAccessmode, m_uiBufferAllocSize,
                         false);
    if (!m_pFile)
      return false;
    FUN_141b54e30(m_pFile, FUN_141b48030() && DAT_1436d59a8, DAT_1436d59c0);
    m_pFile->Open(true, false);
    if (!m_pFile->m_bGood) {
      switch (errno) {
      case 2:
        m_lastError = 2;
        break;
      case 13:
        m_lastError = 9;
        break;
      }
      return false;
    }
  }
  if (m_pFile->m_bGood)
    m_filesize = (unsigned)m_pFile->GetSize();
  else
    m_filesize = 0;
  bool getform = (aeAccessmode == NiFile::READ_WRITE) |
                 (aeAccessmode == NiFile::READ_ONLY);
  FUN_140130e60(this, getform);
  bool result = true;
  if (getform && m_currentchunkID != 0x52444548 &&
      0.85f != fileHeaderInfo.version) {
    fileHeaderInfo.version = 0.85f;
    result = OpenTES(apPath, apFilename, aeAccessmode, false);
  }
  return result;
}
}   // namespace f4m_14012e4a0
