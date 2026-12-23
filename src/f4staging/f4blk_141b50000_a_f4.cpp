// src/f4staging/f4blk_141b50000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x141b5a370
namespace f4m_141b5a370 {
// src: PC_PDB_2019 0x141b5a370

// src: strings in the executable ("%sPlugins.txt", ".bsa", "Data\").
// Sorts the archive extension list, then opens the archive that goes with
// every plugin named in Plugins.txt and hands it to the archive slots its
// flags ask for.

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

class ArchiveRefCount
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;               // +0x08
};

struct ArchiveName
{
    char text[8];
};

class Archive
{
public:
    uint64_t unk000[2];
    uint64_t dataSize;           // +0x10
    uint64_t unk018[51];
    ArchiveRefCount refs;        // +0x1b0

    void IncRefCount() { _InterlockedIncrement(&refs.refCount); }
    uint32_t DecRefCount()
    {
        ArchiveRefCount* prefs = &refs;
        uint32_t count = _InterlockedDecrement(&prefs->refCount);
        if (count == 0)
            prefs->DeleteThis();
        return count;
    }
    uint64_t unk1c0[4];
    uint16_t slotFlags;          // +0x1e0
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator!() const { return m_pObject == 0; }

    T* m_pObject;
};

bool     FUN_141b55000(Archive* archive, uint64_t size);

static inline void ReserveArchive(Archive* archive, uint32_t size)
{
    if (size > archive->dataSize)
        FUN_141b55000(archive, size);
}

extern bool DAT_143846d90;
extern ArchiveName DAT_143846dd0[29];
extern uint32_t DAT_143846d98[9];
extern NiPointer<Archive> DAT_145c05310[9];
extern const char* DAT_145c051c0;
extern const char* DAT_145c051c8;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142c4bf28[];
extern "C" const char DAT_142ca0300[];
extern "C" const char DAT_142c5aa80[];

void     FUN_141b0f450(MemoryManager* heap, int* initState);
int      FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class ArchiveManager
{
public:
    static bool OpenMasterArchives();
    static Archive* OpenArchive(const char* apName, uint16_t auiFlags, bool abLoadNow);
    static void LoadInvalidationFile(const char* apFileName);
};

bool ArchiveManager::OpenMasterArchives()
{
    bool bResult = true;
    if (DAT_143846d90) {
        LoadInvalidationFile(DAT_145c051c0);
        for (uint32_t i = 0; i < 28; ++i) {
            uint32_t best = i;
            for (uint32_t j = i + 1; j < 29; ++j) {
                if (_stricmp(DAT_143846dd0[j].text, DAT_143846dd0[best].text) < 0)
                    best = j;
            }
            if (i != best) {
                ArchiveName name = DAT_143846dd0[i];
                DAT_143846dd0[i] = DAT_143846dd0[best];
                DAT_143846dd0[best] = name;
            }
        }
        GetTickCount64();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        char* list = (char*)DAT_1438cc980.Allocate(0x8000, 0, false);
        strcpy_s(list, 0x8000, DAT_145c051c8);
        char pPluginsTxtPath[0x104];
        FormatTextBuffer(pPluginsTxtPath, 0x104, "%sPlugins.txt", DAT_142c4bb83);
        FILE* pPlugins = 0;
        fopen_s(&pPlugins, pPluginsTxtPath, DAT_142c4bf28);
        if (pPlugins && !feof(pPlugins)) {
            do {
                char pPlugName[0x104];
                fgets(pPlugName, 0x104, pPlugins);
                char first = pPlugName[0];
                if (first != 0 && first != '\n' && first != '#') {
                    char* ext = strstr(pPlugName, ".esp");
                    if (!ext)
                        ext = strstr(pPlugName, ".esl");
                    if (!ext)
                        ext = strstr(pPlugName, ".esm");
                    if (ext) {
                        strcpy_s(ext, pPlugName + sizeof(pPlugName) - ext, ".bsa");
                        char pPlugArchivePath[0x104];
                        strcpy_s(pPlugArchivePath, 0x104, "Data\\");
                        strcat_s(pPlugArchivePath, 0x104, pPlugName);
                        if (_access(pPlugArchivePath, 0) != -1) {
                            if (list[strlen(list) - 2] == '\n')
                                list[strlen(list) - 2] = 0;
                            strcat_s(list, 0x104, DAT_142ca0300);
                            strcat_s(list, 0x104, pPlugName);
                        }
                    }
                }
            } while (!feof(pPlugins));
        }
        char* start = list;
        char* pstring = list;
        strtok_s(list, DAT_142c5aa80, &list);
        while (*pstring) {
            while (*pstring == ' ' || (uint8_t)(*pstring - 9) <= 1)
                ++pstring;
            NiPointer<Archive> sparchive = OpenArchive(pstring, 0, false);
            if (sparchive) {
                for (uint32_t i = 0; i < 9; ++i) {
                    if (sparchive->slotFlags & (uint16_t)(1 << i)) {
                        if (!DAT_145c05310[i]) {
                            DAT_145c05310[i] = sparchive;
                            ReserveArchive(sparchive, DAT_143846d98[i]);
                        }
                    }
                }
            } else {
                bResult = false;
            }
            pstring = list;
            strtok_s(list, DAT_142c5aa80, &list);
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(start, false);
        GetTickCount64();
    }
    return bResult;
}
}   // namespace f4m_141b5a370

// @f4 0x141b5a970
namespace f4m_141b5a970 {
// src: PC_PDB_2019 (sizes); only the file name is read here
struct BSCriticalSection
{
    uint8_t data[40];
};

class BSFile {
public:
    virtual ~BSFile();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint32_t unk68;
    char cFileName[260];
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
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
    T* m_pObject;
};

class Archive : public BSFile, public NiRefObject {
public:
    uint64_t ArchiveFileTime;
    uint64_t uiFileNameArrayOffset;
    uint64_t uiLastDirectoryIndex;
    uint64_t uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    char* pDirectoryStringArray;
    uint64_t* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    uint64_t** pFileNameStringOffsets;
};
// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

extern BSTArray<NiPointer<Archive> >* DAT_145c052f8;   // the loaded archives

class ArchiveManager {
public:
    static Archive* GetArchive(const char* apArchiveName);
};

// src: PC_PDB_2019 0x141b5a970
Archive* ArchiveManager::GetArchive(const char* apArchiveName)
{
    Archive* pResult = 0;
    if (DAT_145c052f8)
    {
        for (BSTArray<NiPointer<Archive> >::iterator it = DAT_145c052f8->begin(), itEnd = DAT_145c052f8->end(); it != itEnd; ++it)
        {
            NiPointer<Archive> spArchive = *it;
            if (spArchive && !_stricmp(spArchive->cFileName, apArchiveName))
            {
                pResult = spArchive;
                break;
            }
        }
    }
    return pResult;
}
}   // namespace f4m_141b5a970

// @f4 0x141b5aea0
namespace f4m_141b5aea0 {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};
class ArchiveFile;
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
extern ArchiveFile *FUN_141b5dad0(Archive *self,
                                  unsigned __int64 auiDirectoryIndex,
                                  unsigned __int64 auiFileIndex,
                                  unsigned __int64 auiBufferSize,
                                  char const *apFileName);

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
    if (!size)
      return ArchiveIterator(0);
    return ArchiveIterator(static_cast<Archive **>(data));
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
  static ArchiveFile *GetFile(const char *apFileName, unsigned aiBufferSize,
                              ARCHIVE_TYPE aeArchiveType);
};

// src: PC_PDB_2019 0x141b5aea0
ArchiveFile *ArchiveManager::GetFile(const char *apFileName,
                                     unsigned aiBufferSize,
                                     ARCHIVE_TYPE aeArchiveType) {
  ArchiveFile *file = 0;
  unsigned __int64 uidirectoryIndex = 0;
  unsigned __int64 uifileIndex = 0;
  apFileName = FUN_141b69ae0(apFileName);
  if (aeArchiveType == ARCHIVE_ALL)
    aeArchiveType = FUN_141b5c9e0(apFileName + strlen(apFileName) - 3);
  BSHash directoryHash, filenameHash;
  FUN_141b69800(apFileName, directoryHash, filenameHash);
  Archive *cachedArchive = DAT_145c05300.ptr;
  if (cachedArchive)
    _InterlockedIncrement(&cachedArchive->ref.references);
  unsigned __int64 dirIndex;
  if (cachedArchive &&
      (cachedArchive->types & static_cast<unsigned short>(aeArchiveType)) &&
      FUN_141b5d700(cachedArchive, directoryHash, uidirectoryIndex, apFileName) &&
      (dirIndex = uidirectoryIndex,
       FUN_141b5d8a0(cachedArchive, dirIndex, filenameHash, uifileIndex,
                     apFileName, false))) {
    file = FUN_141b5dad0(cachedArchive, dirIndex, uifileIndex, aiBufferSize,
                         apFileName);
  } else if (DAT_145c052f8) {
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
        file = FUN_141b5dad0(archive.ptr, uidirectoryIndex, uifileIndex,
                             aiBufferSize, apFileName);
        if (file)
          break;
      }
    }
  }
  if (cachedArchive)
    cachedArchive->ref.DecRefCount();
  return file;
}
}   // namespace f4m_141b5aea0
