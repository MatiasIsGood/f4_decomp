// src/f4staging/f4blk_141b50000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include <windows.h>

// @f4 0x141b5b130
namespace f4m_141b5b130 {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};
struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&references);
    if (!newRefCount)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;
  char archiveHeader[0x20];
  unsigned short types;
};
extern char const *FUN_141b69ae0(char const *apFileName);
extern ARCHIVE_TYPE FUN_141b5c9e0(char const *apExtension);
extern void FUN_141b69800(char const *apString, BSHash &arDirHash,
                          BSHash &arFileHash);
extern bool FUN_141b5d700(Archive *self, BSHash &arDirectoryHash,
                          unsigned __int64 &aruiDirectoryIndex,
                          char const *apFileName);
extern bool FUN_141b5d8a0(Archive *self, unsigned __int64 auiDirectoryIndex,
                          BSHash &arFileNameHash,
                          unsigned __int64 &aruiFileIndex,
                          char const *apFileName,
                          bool abSkipSecondaryArchiveCheck);
struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  ArchivePtr &operator=(Archive *p) {
    if (ptr != p) {
      Archive *old = ptr;
      if (p)
        _InterlockedIncrement(&p->ref.references);
      ptr = p;
      if (old)
        old->ref.DecRefCount();
    }
    return *this;
  }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    Archive **p = 0;
    if (size)
      p = static_cast<Archive **>(data);
    return ArchiveIterator(p);
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};
extern ArchivePtr DAT_145c05300;
extern ArchiveArray *DAT_145c052f8;

class ArchiveManager {
public:
  static Archive *GetArchiveForFile(const char *apFileName,
                                    ARCHIVE_TYPE aeArchiveType);
};

// src: PC_PDB_2019 0x141b5b130
Archive *ArchiveManager::GetArchiveForFile(const char *apFileName,
                                           ARCHIVE_TYPE aeArchiveType) {
  Archive *result = 0;
  if (DAT_145c052f8) {
  unsigned __int64 uidirectoryIndex;
  unsigned __int64 uifileIndex;
  apFileName = FUN_141b69ae0(apFileName);
  if (aeArchiveType == ARCHIVE_ALL)
    {
      const char *ext = apFileName + strlen(apFileName) - 3;
      aeArchiveType = FUN_141b5c9e0(ext);
    }
  BSHash directoryHash, filenameHash;
  FUN_141b69800(apFileName, directoryHash, filenameHash);
  Archive *cachedArchive = DAT_145c05300.ptr;
  if (cachedArchive)
    _InterlockedIncrement(&cachedArchive->ref.references);
  if (cachedArchive &&
      (cachedArchive->types & static_cast<unsigned short>(aeArchiveType)) &&
      FUN_141b5d700(cachedArchive, directoryHash, uidirectoryIndex, apFileName) &&
      FUN_141b5d8a0(cachedArchive, uidirectoryIndex, filenameHash, uifileIndex,
                     apFileName, false)) {
    result = cachedArchive;
  } else {
    ArchiveArray *list = DAT_145c052f8;
    ArchiveIterator it = list->begin();
    Archive **end = list->end();
    for (; it != end; ++it) {
      ArchivePtr archive(*it);
      if (archive.ptr && archive.ptr != cachedArchive &&
          (archive.ptr->types & static_cast<unsigned short>(aeArchiveType)) &&
          FUN_141b5d700(archive.ptr, directoryHash, uidirectoryIndex,
                        apFileName) &&
          FUN_141b5d8a0(archive.ptr, uidirectoryIndex, filenameHash,
                        uifileIndex, apFileName, false)) {
        DAT_145c05300 = archive.ptr;
        result = archive.ptr;
        break;
      }
    }
  }
  if (cachedArchive)
    cachedArchive->ref.DecRefCount();
  }
  return result;
}
}   // namespace f4m_141b5b130

// @f4 0x141b5b6a0
namespace f4m_141b5b6a0 {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
  static void MakeDirAndFile(char const *apString, BSHash &arDirHash,
                             BSHash &arFileHash);
};
struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    long count = _InterlockedDecrement(&references);
    if (count == 0)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;
  char archiveHeader[0x20];
  unsigned short types;
};
struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(const ArchivePtr &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  Archive *operator->() const { return ptr; }
  operator Archive *() const { return ptr; }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  ArchivePtr *ptr;
  ArchiveIterator(ArchivePtr *p) : ptr(p) {}
  ArchivePtr &operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArchiveIterator &o) const { return ptr != o.ptr; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    ArchivePtr *p = 0;
    if (size)
      p = static_cast<ArchivePtr *>(data);
    return ArchiveIterator(p);
  }
  ArchiveIterator end() const {
    ArchivePtr *p;
    if (!size)
      p = 0;
    else
      p = static_cast<ArchivePtr *>(data) + size;
    return ArchiveIterator(p);
  }
};
extern ArchiveArray *DAT_145c052f8;

class ArchiveManager {
public:
  static void AddToFileList(BSSimpleList<char const *> *apFileNameList,
                            char const *apSearchName,
                            char const *apBaseFilename,
                            ARCHIVE_TYPE aeArchiveType);
  static char const *TrimFileName(char const *apFileName);
  static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(char const *apExtension);
  static BSHash **AddArchiveToFileList(Archive *apArchive, unsigned aiNumFiles,
                                       BSHash **apHashArray,
                                       BSHash &arDirectoryHash,
                                       BSHash &arSearchHash,
                                       BSSimpleList<char const *> *apFileNameList,
                                       char const *apBaseFilename);
};

static inline void Free(void *p) {
  MemoryManager::Instance().Deallocate(p, false);
}

// src: PC_PDB_2019 0x141b5b6a0
void ArchiveManager::AddToFileList(BSSimpleList<char const *> *apFileNameList,
                                   char const *apSearchName,
                                   char const *apBaseFilename,
                                   ARCHIVE_TYPE aeArchiveType) {
  if (DAT_145c052f8) {
    char const *pbaseFileName = TrimFileName(apSearchName);
    char path[260];
    strcpy_s(path, 260, apBaseFilename);
    char *slash = strrchr(path, '\\');
    if (slash)
      slash[1] = 0;
    if (aeArchiveType == ARCHIVE_ALL)
      aeArchiveType = GetArchiveTypeFromFileExtension(
          pbaseFileName + strlen(pbaseFileName) - 3);
    BSHash **hashArray = 0;
    BSHash directoryHash, searchHash;
    BSHash::MakeDirAndFile(pbaseFileName, directoryHash, searchHash);
    unsigned count = 0;
    for (BSSimpleList<char const *> *n = apFileNameList; n; n = n->m_pkNext)
      if (n->m_item)
        ++count;
    for (ArchivePtr archive : *DAT_145c052f8) {
      if (archive &&
          (archive->types & static_cast<unsigned short>(aeArchiveType))) {
        hashArray =
            AddArchiveToFileList(archive, count, hashArray, directoryHash,
                                 searchHash, apFileNameList, path);
        if (hashArray)
          break;
      }
    }
    if (hashArray) {
      for (unsigned i = 0; i < count; ++i)
        Free(hashArray[i]);
      Free(hashArray);
    }
  }
}
}   // namespace f4m_141b5b6a0

// @f4 0x141b5bc50
namespace f4m_141b5bc50 {
struct CRITICAL_SECTION {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owningThread, *lockSemaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);

enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  enum HASHPROCESS { DIRECTORY = 1 };
  BSHash(const char*, HASHPROCESS);
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};

class BSFileEntry;
class BSDirectoryEntry : public BSHash {
public:
  unsigned uiFiles;
  BSFileEntry *pFiles;
};
class BSArchiveHeader {
public:
  unsigned uiTag, uiVersion, uiHeaderSize, oFlags;
  unsigned uiDirectories, uiFiles, uiDirectoryNamesLength, uiFileNamesLength;
  unsigned short usArchiveType;
};
class BSArchive : public BSArchiveHeader {
public:
  BSDirectoryEntry *pDirectories;
};

// The file base precedes the reference-counted subobject at offset 0x1b0.
class BSFile {
public:
  virtual ~BSFile();
  char streamState[0x1a8];
};
class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
  __int64 ArchiveFileTime;
  size_t uiFileNameArrayOffset, uiLastDirectoryIndex, uiLastFileIndex;
  CRITICAL_SECTION ArchiveCriticalSection;
  unsigned char cArchiveFlags;
  bool FindDirectory(BSHash &, size_t &, const char *);
  char *GetFileString(size_t, size_t);
};

template <class T> class NiPointer;
template <> class NiPointer<Archive> {
public:
  Archive *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(Archive *p) {
    if (m_pObject != p) {
      Archive *old = m_pObject;
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  Archive *operator->() const { return m_pObject; }
  operator Archive *() const { return m_pObject; }
};

typedef NiPointer<Archive> ArchivePtr;
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  ArchivePtr *ptr;
  ArchiveIterator(ArchivePtr *p) : ptr(p) {}
  ArchivePtr &operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArchiveIterator &o) const { return ptr != o.ptr; }
};
struct ArchiveArray : BSTArray<ArchivePtr, BSTArrayHeapAllocator> {
  ArchiveIterator begin() const {
    ArchivePtr *p = 0;
    if (size)
      p = static_cast<ArchivePtr *>(data);
    return ArchiveIterator(p);
  }
  ArchiveIterator end() const {
    ArchivePtr *p;
    if (!size)
      p = 0;
    else
      p = static_cast<ArchivePtr *>(data) + size;
    return ArchiveIterator(p);
  }
};
extern ArchivePtr DAT_145c05300;
extern ArchiveArray *DAT_145c052f8;
namespace BSRandom { unsigned UnsignedInt(unsigned aMax); }
class ArchiveManager {
public:
  static const char *TrimFileName(const char *apFileName);
  static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char *apExtension);
  static bool GetRandomFileNameForDirectory(const char *apDirectory, char *apFileName,
                                            ARCHIVE_TYPE aeArchiveType);
};
// src: PC_PDB_2019 0x141b5bc50
bool ArchiveManager::GetRandomFileNameForDirectory(
    const char *apDirectory, char *apFileName, ARCHIVE_TYPE aeArchiveType) {
  bool result = false;
  BSDirectoryEntry *directory = 0;
  size_t uidirectoryIndex = 0;
  apDirectory = TrimFileName(apDirectory);
  if (aeArchiveType == ARCHIVE_ALL && apDirectory[strlen(apDirectory) - 1] != '\\')
    aeArchiveType = GetArchiveTypeFromFileExtension(apDirectory + strlen(apDirectory) - 3);

  BSHash directoryHash(apDirectory, BSHash::DIRECTORY);
  ArchivePtr found;
  Archive *cached = DAT_145c05300;
  if (cached)
    cached->IncRefCount();
  if (cached && (cached->usArchiveType & static_cast<unsigned short>(aeArchiveType)) &&
      cached->FindDirectory(directoryHash, uidirectoryIndex, 0)) {
    found = cached;
    directory = &found->pDirectories[uidirectoryIndex];
  }

  if (!found) {
    for (const ArchivePtr &entry : *DAT_145c052f8) {
      Archive *archive = entry;
      if (!archive)
        continue;
      archive->IncRefCount();
      if (archive != cached &&
          (archive->usArchiveType & static_cast<unsigned short>(aeArchiveType)) &&
          archive->FindDirectory(directoryHash, uidirectoryIndex, 0)) {
        DAT_145c05300 = archive;
        found = archive;
        directory = &found->pDirectories[uidirectoryIndex];
        if (directory) {
          archive->DecRefCount();
          break;
        }
      }
      archive->DecRefCount();
    }
  }

  if (found && directory && directory->uiFiles) {
    bool useCriticalSection = true;
    if (found->cArchiveFlags & 0x20)
      useCriticalSection = false;
    if (useCriticalSection)
      EnterCriticalSection(&found->ArchiveCriticalSection);
    unsigned index = BSRandom::UnsignedInt(directory->uiFiles);
    const char *name = found->GetFileString(uidirectoryIndex, index);
    strcpy_s(apFileName, 260, apDirectory);
    char *slash = strrchr(apFileName, '\\');
    // The missing separator path skips both the copy and the unlock.
    if (slash) {
      strcpy_s(slash + 1, 259 - (slash - apFileName), name);
      if (useCriticalSection)
        LeaveCriticalSection(&found->ArchiveCriticalSection);
      result = true;
    }
  }

  if (cached)
    cached->DecRefCount();
  return result;
}
}   // namespace f4m_141b5bc50

// @f4 0x141b5bfa0
namespace f4m_141b5bfa0 {
// ArchiveManager::GetFileNameForSmallestFileInDirectory
// src: PC_PDB_2019 0x141b5bfa0

class Archive;
class BSDirectoryEntry;

// src: PC_PDB_2019 (member layout)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    // Q14: the initializer's store is repeated after the count, as in the game's copies (verified form of 0x14075fae0)
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return *this = arPointer.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the current element)
template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& aIt) const { return pCurrent != aIt.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// src: PC_PDB_2019 (the array over the shared BSTArray.h base types: begin, end)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

enum ARCHIVE_TYPE
{
};

// src: PC_PDB_2019 (member layout)
class BSHash
{
public:
    enum HASHPROCESS
    {
    };

    BSHash(const char* apString, HASHPROCESS aeProcess);

    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

// src: PC_PDB_2019 (the archive and file classes): only the members this function reads, at the offsets the
// class layouts give.
class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;
    unsigned int iOffset;
};

class BSDirectoryEntry : public BSHash
{
public:
    unsigned int iFiles;
    unsigned int unknown00c;
    BSFileEntry* pFiles;
};

class BSFile
{
public:
    virtual ~BSFile();

    unsigned char unknown008[0x1a8];
};

class BSCriticalSection
{
public:
    CRITICAL_SECTION CriticalSection;
};

class BSArchiveHeader
{
public:
    unsigned char unknown000[0x20];
    unsigned short usArchiveType;
    unsigned char unknown022[6];
};

class BSArchive : public BSArchiveHeader
{
public:
    BSDirectoryEntry* pDirectories;
};

class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& auiDirectoryIndex, const char* apDirectoryName);
    char* GetFileString(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex);

    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    unsigned char unknown239[7];
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
};

class ArchiveManager
{
public:
    static const char* TrimFileName(const char* apFileName);
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char* apExtension);
    static bool GetFileNameForSmallestFileInDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType);
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* DAT_145c052f8;   // ArchiveManager::pArchiveList (src: PC_PDB_2019)
extern NiPointer<Archive> DAT_145c05300;   // ArchiveManager::spLastArchive (src: PC_PDB_2019)

// src: PC_PDB_2019 0x141b5bfa0
bool ArchiveManager::GetFileNameForSmallestFileInDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType)
{
    unsigned __int64 uidirectoryIndex = 0;
    bool bResult = false;
    const char* pDirectoryName = TrimFileName(apDirectory);
    if (aeArchiveType == 0xffff && pDirectoryName[strlen(pDirectoryName) - 1] != '\\')
        aeArchiveType = GetArchiveTypeFromFileExtension(pDirectoryName + strlen(pDirectoryName) - 3);

    BSHash directoryHash(pDirectoryName, static_cast<BSHash::HASHPROCESS>(1));
    BSDirectoryEntry* pDirectory = 0;   // Q14: declared before spArchive (the game zeroes it first; the other order swaps the two stores)
    NiPointer<Archive> spArchive;
    NiPointer<Archive> spLastArchive = DAT_145c05300;
    if (spLastArchive && (spLastArchive->usArchiveType & static_cast<unsigned short>(aeArchiveType)) && spLastArchive->FindDirectory(directoryHash, uidirectoryIndex, 0))
    {
        spArchive = spLastArchive;
        pDirectory = &spArchive->pDirectories[uidirectoryIndex];
    }
    if (!spArchive)
    {
        for (NiPointer<Archive> spCurrent : *DAT_145c052f8)
        {
            if (spCurrent && spCurrent != spLastArchive && (spCurrent->usArchiveType & static_cast<unsigned short>(aeArchiveType)) && spCurrent->FindDirectory(directoryHash, uidirectoryIndex, 0))
            {
                DAT_145c05300 = spCurrent;
                spArchive = spCurrent;
                pDirectory = &spArchive->pDirectories[uidirectoryIndex];
                if (pDirectory)
                    break;
            }
        }
    }

    if (spArchive && pDirectory && pDirectory->iFiles)
    {
        bool bLocked = true;
        if (spArchive->cArchiveFlags & 0x20)
            bLocked = false;
        else
            EnterCriticalSection(&spArchive->ArchiveCriticalSection.CriticalSection);

        unsigned int uiSmallestSize = 0xffffffff;
        unsigned int uiSmallestIndex = 0;
        for (unsigned int i = 0; i < pDirectory->iFiles; ++i)
        {
            unsigned int uiSize = pDirectory->pFiles[i].iSize & 0x3fffffff;
            if (uiSize < uiSmallestSize)
            {
                uiSmallestSize = uiSize;
                uiSmallestIndex = i;
            }
        }

        char* pFileString = spArchive->GetFileString(uidirectoryIndex, uiSmallestIndex);
        strcpy_s(apFileName, 260, pDirectoryName);
        char* pSlash = strrchr(apFileName, '\\');
        if (pSlash)
        {
            strcpy_s(pSlash + 1, 260 - (pSlash + 1 - apFileName), pFileString);
            if (bLocked)
                LeaveCriticalSection(&spArchive->ArchiveCriticalSection.CriticalSection);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141b5bfa0
