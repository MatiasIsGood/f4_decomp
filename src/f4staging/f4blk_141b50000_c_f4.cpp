// src/f4staging/f4blk_141b50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include "NiRefObject.h"

// @f4 0x141b5c310
namespace f4m_141b5c310 {
typedef unsigned __int64 ArchiveIndex;

class BSHash {
public:
  unsigned __int64 value;
  int compare(const BSHash &other) const {
    if (value < other.value)
      return -1;
    if (value > other.value)
      return 1;
    return 0;
  }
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

struct FileRecord {
  BSHash name;
  unsigned int size;
  unsigned int uiSizeAndFlags;               // +0x0c
  bool alternate() const { return (uiSizeAndFlags >> 31) != 0; }
  bool available(unsigned char flags, bool includeBoth) const {
    return (includeBoth || alternate() == bool((flags >> 3) & 1)) &&
           (uiSizeAndFlags & 0x7fffffff) != 0;
  }
};

struct DirectoryRecord {
  BSHash name;
  unsigned int count;
  FileRecord *pFiles;                        // +0x10
};

extern bool DAT_145c051d8;

class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;                            // +0x1b0
  char archiveHead[0xc];                     // +0x1c0..+0x1cc
  unsigned int archiveFlags;                 // +0x1cc
  char folderIndex[0x10];                    // +0x1d0..+0x1e0
  unsigned short usArchiveTypes;             // +0x1e0
  DirectoryRecord *pDirectories;             // +0x1e8
  char lookupState[0x18];                    // +0x1f0..+0x208
  ArchiveIndex lastFile;                     // +0x208
  char directoryState[0x28];                 // +0x210..+0x238
  unsigned char flags;                       // +0x238

  bool hasNames() const { return ((archiveFlags >> 1) & 1) != 0; }
  bool FUN_141b5e4d0(const FileRecord *, const char *) const;
  const char *FUN_141b5e110(ArchiveIndex, ArchiveIndex) const;
};

extern bool FUN_141b5d700(Archive *self, BSHash &arDirectoryHash, unsigned __int64 &aruiDirectoryIndex, char const *apFileName);

// Same-TU Archive::FindFileInDirectory body (free-function C signature for @f4-second-body) provides
// non-escaping points-at summary for uiFileIndex so Schedule issues pDirectories load before [rsp+0x40].
// @f4-second-body 0x141b5d8a0
bool FUN_141b5d8a0(Archive *archive, ArchiveIndex folderIndex,
                   BSHash &name, ArchiveIndex &result,
                   const char *path, bool includeBoth) {
  if (archive->flags & 1)
    return false;
  bool found = false;
  DirectoryRecord &folder = archive->pDirectories[folderIndex];
  ArchiveIndex index = archive->lastFile;
  if (index < folder.count) {
    const FileRecord &file = folder.pFiles[index];
    if (file.available(archive->flags, includeBoth) &&
        name.compare(file.name) == 0) {
      if (!archive->FUN_141b5e4d0(&file, path)) {
        result = index;
        found = true;
        // Cache-hit path at 0x141b5d8a0+0x00c3 jumps directly to the shared return block at +0x0200.
        goto done;
      }
      return false;
    }
  }
  {
    ArchiveIndex high = folder.count;
    if (folder.count) {
      const FileRecord *entry;
      ArchiveIndex low = 0, half;
      int order;
      do {
        half = (high - low) / 2;
        index = low + half;
        entry = &folder.pFiles[index];
        order = name.compare(entry->name);
        if (order < 0)
          high = index;
        else if (order > 0)
          low = index;
        else
          break;
      } while (half);
      const FileRecord &file = *entry;
      if (!order && file.available(archive->flags, includeBoth) &&
          !archive->FUN_141b5e4d0(&file, path)) {
        result = index;
        found = true;
        archive->lastFile = index;
        if (path && DAT_145c051d8 && archive->hasNames()) {
          char baseName[_MAX_PATH];
          _splitpath_s(path, 0, 0, 0, 0, baseName, sizeof(baseName), 0, 0);
          if (_stricmp(archive->FUN_141b5e110(folderIndex, index), baseName))
            found = false;
        }
      }
    }
  }
done:
  return found;
}

struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.references);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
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

extern ArchiveArray *DAT_145c052f8;

class ArchiveManager {
public:
  static void InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes);
};

// src: PC_PDB_2019 0x141b5c310
void ArchiveManager::InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes) {
  ArchiveArray *list = DAT_145c052f8;
  ArchiveIterator it = list->begin();
  Archive **end = list->end();
  for (; it != end; ++it) {
    ArchivePtr archive(*it);
    if (archive.ptr->usArchiveTypes & static_cast<unsigned short>(aiArchiveTypes)) {
      unsigned __int64 uiDirectoryIndex;
      unsigned __int64 uiFileIndex;
      if (FUN_141b5d700(archive.ptr, arDirectoryHash, uiDirectoryIndex, 0)) {
        unsigned __int64 uiDirectory = uiDirectoryIndex;
        if (FUN_141b5d8a0(archive.ptr, uiDirectory, arFileHash, uiFileIndex, 0, false)) {
          FileRecord *pFile = archive.ptr->pDirectories[uiDirectory].pFiles + uiFileIndex;
          pFile->uiSizeAndFlags &= 0x80000000;
        }
      }
    }
  }
}
}   // namespace f4m_141b5c310

// @f4 0x141b5c780
namespace f4m_141b5c780 {
class Archive;

// src: PDB 1.10.155 (BSHash, 8 bytes)
class BSHash
{
public:
    const unsigned __int64& Hash() const { return *reinterpret_cast<const unsigned __int64*>(this); }

    int Compare(BSHash& arHash)
    {
        if (Hash() < arHash.Hash())
            return -1;
        if (Hash() > arHash.Hash())
            return 1;
        return 0;
    }

    static void MakeDirAndFile(const char* apFileName, BSHash& arDirectoryHash, BSHash& arFileNameHash);

    unsigned char cLast;   // 0x00
    unsigned char cLast2;  // 0x01
    unsigned char cLength; // 0x02
    unsigned char cFirst;  // 0x03
    unsigned int iCRC;     // 0x04
};

// src: PDB 1.10.155 (BSFileEntry, 0x10 bytes)
class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;   // 0x08
    unsigned int iOffset; // 0x0c
};

// src: PDB 1.10.155 (BSDirectoryEntry, 0x18 bytes)
class BSDirectoryEntry : public BSHash
{
public:
    unsigned int uiFiles; // 0x08
    unsigned int unk00c;  // 0x0c
    BSFileEntry* pFiles;  // 0x10
};

// src: PDB 1.10.155 (BSArchiveHeader, 0x24 bytes)
class BSArchiveHeader
{
public:
    class ArchiveFlag
    {
    public:
        unsigned int uiFlag; // 0x00
    };

    unsigned int uiTag;                  // 0x00
    unsigned int uiVersion;              // 0x04
    unsigned int uiHeaderSize;           // 0x08
    ArchiveFlag oFlags;                  // 0x0c
    unsigned int uiDirectories;          // 0x10
    unsigned int uiFiles;                // 0x14
    unsigned int uiDirectoryNamesLength; // 0x18
    unsigned int uiFileNamesLength;      // 0x1c
    unsigned short usArchiveType;        // 0x20
    unsigned short unk022;               // 0x22
};

// src: PDB 1.10.155 (BSArchive, 0x30 bytes)
class BSArchive : public BSArchiveHeader
{
public:
    unsigned int unk024;            // 0x24
    BSDirectoryEntry* pDirectories; // 0x28
};

// src: PDB 1.10.155 (BSFile, 0x1b0 bytes)
class BSFile
{
public:
    virtual ~BSFile();

    unsigned char unk008[0x1a8]; // 0x008
};

// src: PDB 1.10.155 (BSCriticalSection, 0x28 bytes)
class BSCriticalSection
{
public:
    unsigned char unk000[0x28]; // 0x00
};

// src: PDB 1.10.155 (Archive, 0x260 bytes)
class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    inline bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName);
    // Q14: noalias models same-unit /GL+/LTCG knowledge that FindFileInDirectory does not modify pDirectories
    __declspec(noalias) bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash,
                                                 unsigned __int64& aruiFileIndex, const char* apFileName,
                                                 bool abSkipSecondaryArchiveCheck);
    inline bool InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
    inline bool InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char* apFileName);
    char* GetDirectoryString(unsigned __int64 auiDirectoryIndex);

    __int64 ArchiveFileTime;                   // 0x1f0
    unsigned __int64 uiFileNameArrayOffset;    // 0x1f8
    unsigned __int64 uiLastDirectoryIndex;     // 0x200
    unsigned __int64 uiLastFileIndex;          // 0x208
    BSCriticalSection ArchiveCriticalSection;  // 0x210
    unsigned char cArchiveFlags;               // 0x238
    char* pDirectoryStringArray;               // 0x240
    unsigned __int64* pDirectoryStringOffsets; // 0x248
    char* pFileNameStringArray;                // 0x250
    unsigned __int64** pFileNameStringOffsets; // 0x258
};

// src: PDB 1.10.155 (NiPointer, 8 bytes)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject; // 0x00
};

// src: PDB 1.10.155 (BSTArrayConstIterator, 8 bytes)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent; // 0x00
};

// src: PDB 1.10.155 (BSTArrayIterator, 8 bytes)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (BSTArray, 0x18 bytes)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (ArchiveManager)
class ArchiveManager
{
public:
    static const char* TrimFileName(const char* apFileName);
    static bool InvalidateFile(const char* apFileName);
};

extern bool DAT_145c051d8;                                                   // ArchiveManager::bCheckRuntimeCollisions
extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* DAT_145c052f8;   // ArchiveManager::pArchiveList

// src: PC_PDB_2019 0x141b5d700
inline bool Archive::FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName)
{
    if (cArchiveFlags & 1)
        return false;

    bool bfound = false;
    unsigned __int64 itempLastDirectoryIndex = uiLastDirectoryIndex;
    if (itempLastDirectoryIndex < uiDirectories && arDirectoryHash.Compare(pDirectories[itempLastDirectoryIndex]) == 0)
    {
        aruiDirectoryIndex = itempLastDirectoryIndex;
        bfound = true;
    }
    else
    {
        uiLastFileIndex = (unsigned __int64)-1;
        if (uiDirectories)
        {
            unsigned __int64 ilowerBound = 0;
            unsigned __int64 iupperBound = uiDirectories;
            unsigned __int64 icurrent = 0;
            unsigned __int64 ioffset = 1;
            int icompare = 0;
            while (ioffset)
            {
                ioffset = (iupperBound - ilowerBound) >> 1;
                icurrent = ilowerBound + ioffset;
                icompare = arDirectoryHash.Compare(pDirectories[icurrent]);
                if (icompare < 0)
                    iupperBound = icurrent;
                else if (icompare > 0)
                    ilowerBound = icurrent;
                else
                    break;
            }
            if (icompare == 0)
            {
                aruiDirectoryIndex = icurrent;
                bfound = true;
                uiLastDirectoryIndex = icurrent;
                if (apFileName && DAT_145c051d8 && (oFlags.uiFlag & 1))
                {
                    char pdirectoryName[260];
                    _splitpath_s(apFileName, 0, 0, pdirectoryName, 260, 0, 0, 0, 0);
                    if (_stricmp(GetDirectoryString(icurrent), pdirectoryName))
                        bfound = false;
                }
            }
        }
    }
    return bfound;
}

// src: PC_PDB_2019 0x141b5de40
inline bool Archive::InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uifileIndex;
    if (FindFileInDirectory(auiDirectoryIndex, arFileNameHash, uifileIndex, 0, false))
    {
        BSFileEntry* pFileEntry = &pDirectories[auiDirectoryIndex].pFiles[uifileIndex];
        pFileEntry->iOffset &= 0x80000000;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141b5deb0
inline bool Archive::InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uidirectoryIndex;
    if (FindDirectory(arDirectoryHash, uidirectoryIndex, 0))
        return InvalidateFile(uidirectoryIndex, arFileNameHash, 0);
    return false;
}

// src: PC_PDB_2019 0x141b5c780
bool ArchiveManager::InvalidateFile(const char* apFileName)
{
    bool bRet = false;
    if (DAT_145c052f8)
    {
        BSHash directoryHash;
        BSHash filenameHash;
        BSHash::MakeDirAndFile(TrimFileName(apFileName), directoryHash, filenameHash);
        for (auto& rspArchive : *DAT_145c052f8)
        {
            // Q14: explicit pointer + refcount keeps archive in rdi, directory index in rbx, and releases before bRet
            Archive* pArchive = rspArchive;
            if (pArchive)
                pArchive->IncRefCount();
            if (pArchive->InvalidateFile(directoryHash, filenameHash, 0))
            {
                pArchive->DecRefCount();
                bRet = true;
                break;
            }
            pArchive->DecRefCount();
        }
    }
    return bRet;
}
}   // namespace f4m_141b5c780
