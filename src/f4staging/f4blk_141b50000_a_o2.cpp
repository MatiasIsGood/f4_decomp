// src/f4staging/f4blk_141b50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141b5a040
namespace f4m_141b5a040 {
extern const char DAT_142cada64[];  // 3-char extension

// src: PC_PDB_2019 0x141b5a040
void StandardizeModelPath(const char* apFileName, char* apStandardizedFileName, unsigned __int64 auiOutSize)
{
	size_t len = strlen(apFileName);
	if (len > 3 && !_stricmp(apFileName + len - 3, DAT_142cada64)) {
		strcpy_s(apStandardizedFileName, auiOutSize, "Trees");
		strcat_s(apStandardizedFileName, auiOutSize, apFileName);
	} else if (_strnicmp(apFileName, "meshes\\", 7)) {
		strcpy_s(apStandardizedFileName, auiOutSize, "meshes\\");
		strcat_s(apStandardizedFileName, auiOutSize, apFileName);
	} else {
		strcpy_s(apStandardizedFileName, auiOutSize, apFileName);
	}
}
}   // namespace f4m_141b5a040

// @f4 0x141b5a110
namespace f4m_141b5a110 {
struct MemoryManager_141b5a110
{
    void* Allocate(size_t count, unsigned int flags, bool zero);
};

void FUN_141b0f450(void* allocator, int* state);
extern "C" void* FUN_141b0efd0(void* allocator, size_t count, unsigned int flags, bool zero);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern bool DAT_143846d90;
extern void* DAT_145c051c8;
extern char DAT_145c051f0;
extern uint64_t DAT_145c051d0;
extern char DAT_142c4bb83;
extern int (*DAT_142c17fe0)(char* strDestination, size_t numberOfElements, const char* strSource);

// src: PC_PDB_2019 0x141b5a110
void FUN_141b5a110(bool abUseArchives, const char* masterFilePath, const char* archiveList, uint64_t fileBufferSize)
{
    uint64_t size = fileBufferSize;

    DAT_143846d90 = abUseArchives;

    if (archiveList != 0)
    {
        size_t length = strlen(archiveList);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* buffer = FUN_141b0efd0(&DAT_1438cc980, length + 1, 0, false);
        DAT_145c051c8 = buffer;
        DAT_142c17fe0((char*)buffer, length + 1, archiveList);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* buffer = FUN_141b0efd0(&DAT_1438cc980, 0, 0, false);
        DAT_145c051c8 = buffer;
        *(char*)buffer = 0;
    }

    if (masterFilePath != 0)
        DAT_142c17fe0(&DAT_145c051f0, 0x104, masterFilePath);
    else
        DAT_142c17fe0(&DAT_145c051f0, 0x104, reinterpret_cast<const char*>(&DAT_142c4bb83));
    DAT_145c051d0 = size;
}
}   // namespace f4m_141b5a110

// @f4 0x141b5a250
namespace f4m_141b5a250 {
extern char     DAT_1438cc980[];  // MemoryManager instance
extern uint32_t DAT_1438cce00;    // MemoryManager init state

class MemoryManager  // src: RTTI
{
public:
	static MemoryManager& GetSingleton()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
	}

	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state);
};

extern bool  DAT_143846d91;
extern char* DAT_145c051c0;

void FUN_141b5a250(bool a_flag, const char* a_string)
{
	DAT_143846d91 = a_flag;
	if (a_string) {
		size_t length = strlen(a_string);
		DAT_145c051c0 = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
		strcpy_s(DAT_145c051c0, length + 1, a_string);
	}
}
}   // namespace f4m_141b5a250

// @f4 0x141b5a2e0
namespace f4m_141b5a2e0 {
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern void* DAT_145c051c0;
extern void* DAT_145c051c8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Releases the two global buffers through the pool allocator.
void FUN_141b5a2e0()
{
    void* first = DAT_145c051c0;
    if (first) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, first, 0);
    }
    void* second = DAT_145c051c8;
    if (second) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, second, 0);
    }
}
}   // namespace f4m_141b5a2e0

// @f4 0x141b5a7f0
namespace f4m_141b5a7f0 {
typedef uint64_t vfunc_t(...);

class Archive;
class ArchiveManager;
class FileFinder;
class MemoryManager;
void * AllocateDefaultAlignedBytes(unsigned __int64);
class ArchiveManager {
public:
    static Archive * OpenArchive(char const * apArchiveName, unsigned short aiForceArchiveType, bool abInvalidateOtherArchives);
};
class FileFinder {
public:
    enum FILE_LOCATION {};
public:
    FileFinder::FILE_LOCATION Exist(char const *, char *, unsigned int, unsigned int);
};
class MemoryManager {
    friend class ArchiveManager;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern char DAT_143846d90;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_145be8060;
extern uint8_t * DAT_145c052f8;

uint8_t FUN_141b10d00(uint8_t *);
uint8_t FUN_141b10fd0(uint8_t *);

uint64_t FUN_141b5cbe0(uint8_t *, char *, uint64_t, bool, bool);
uint32_t FUN_141b5f790(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141b5a7f0
Archive * ArchiveManager::OpenArchive(char const * apArchiveName, unsigned short aiForceArchiveType, bool abInvalidateOtherArchives)
{
    char * a1 = (char *)apArchiveName;
    uint32_t FVar1;
    uint8_t *v2;
    uint8_t *self;
    char s228 [272];
    char s118 [272];

    if (((DAT_143846d90 == '\0') || (strcpy_s(s228,0x104,a1), DAT_145be8060 == (uint8_t *)0x0)) || (FVar1 = ((uint32_t)(((FileFinder *)(DAT_145be8060))->Exist((char const *)(a1), s228, 1, 0xffffffff))), FVar1 == 0)) {
        return (Archive *)((uint8_t *)0x0);
    }
    strcpy_s(s118,0x104,s228);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x260, 0, false)));
    v2 = v2 != 0 ? (uint8_t *)FUN_141b5cbe0(v2,s118,0x40000,false,abInvalidateOtherArchives) : 0;
    if (v2 != (uint8_t *)0x0) {
        if ((v2[0x4c] != (uint8_t)0x0) && (((uint8_t)v2[0x238] & 1) == 0)) {
            if (DAT_145c052f8 == (uint8_t *)0x0) {
                self = ((uint8_t *)(AllocateDefaultAlignedBytes(0x18)));
                if (self != (uint8_t *)0x0) {
                    FUN_141b10fd0(self);
                    FUN_141b10d00((uint8_t *)(self + 0x10));
                    DAT_145c052f8 = (uint8_t *)self;
                }
                else {
                    DAT_145c052f8 = (uint8_t *)0x0;
                }
            }
            FUN_141b5f790(DAT_145c052f8,v2);
            if (aiForceArchiveType != 0) {
                *(uint16_t *)(v2 + 0x1e0) = aiForceArchiveType;
            }
        }
        else {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
            v2 = 0;
        }
    }
    return (Archive *)(v2);
}
}   // namespace f4m_141b5a7f0

// @f4 0x141b5aaa0
namespace f4m_141b5aaa0 {
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const
    {
        return m_pObject;
    }

    T* m_pObject;
};

class BSFile
{
public:
    virtual ~BSFile();

    void* FileMembers[53];
};

class Archive : public BSFile, public NiRefObject
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* DAT_145c052f8;
extern NiPointer<Archive> DAT_145c05300;
extern NiPointer<Archive> DAT_145c05310[2][9];

class ArchiveManager
{
public:
    static bool RemoveArchive(Archive* apArchive);
};

// src: PC_PDB_2019 0x141b5aaa0
bool ArchiveManager::RemoveArchive(Archive* apArchive)
{
    if (!DAT_145c052f8 || !apArchive)
        return false;

    unsigned int uiIndex = static_cast<unsigned int>(-1);
    unsigned int uiSize = DAT_145c052f8->size;
    for (unsigned int i = 0; i < uiSize && uiIndex == static_cast<unsigned int>(-1); ++i)
    {
        if ((*DAT_145c052f8)[i] == apArchive)
            uiIndex = i;
    }

    if (uiIndex != static_cast<unsigned int>(-1))
    {
        DAT_145c052f8->Remove(uiIndex, 1);
    }

    for (unsigned int i = 0; i < 9; ++i)
    {
        if (DAT_145c05310[0][i] == apArchive)
            DAT_145c05310[0][i] = 0;
        if (DAT_145c05310[1][i] == apArchive)
            DAT_145c05310[1][i] = 0;
    }

    if (DAT_145c05300 == apArchive)
        DAT_145c05300 = 0;

    return true;
}
}   // namespace f4m_141b5aaa0

// @f4 0x141b5abe0
namespace f4m_141b5abe0 {
struct Localm118;

struct Localm118
{
	char pad00[0x110];
};

extern unsigned __int64 DAT_145c052f8;
extern unsigned __int64 DAT_145be8060;
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
unsigned int FUN_141b4f6e0(unsigned __int64, unsigned __int64, void*, unsigned int, unsigned int);
unsigned __int64 FUN_141b5a970(void*);
unsigned char FUN_141b5aaa0(unsigned __int64);

unsigned char FUN_141b5abe0(unsigned __int64 auiArg0)
{
	Localm118 kLocalm118;
	if (DAT_145c052f8)
	{
	strcpy_s((char*)&kLocalm118, 0x104, (const char*)auiArg0);
	unsigned __int64 v0 = DAT_145be8060;
	if (v0)
	{
	unsigned int r1 = FUN_141b4f6e0(v0, auiArg0, &kLocalm118, 1, 0xffffffff);
	if ((unsigned int)r1)
	{
	unsigned __int64 r2 = FUN_141b5a970(&kLocalm118);
	unsigned char r3 = FUN_141b5aaa0(r2);
	return (unsigned char)r3;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141b5abe0

// @f4 0x141b5ac70
namespace f4m_141b5ac70 {
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
class MemoryManager;
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);

static inline MemoryManager *manager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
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
};
struct ArchivePtr {
  Archive *ptr;
  void assign(Archive *other) {
    if (ptr != other) {
      Archive *old = ptr;
      if (other)
        _InterlockedIncrement(&other->ref.references);
      ptr = other;
      if (old)
        old->ref.DecRefCount();
    }
  }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern void FUN_141b5fb60(ArchiveArray *);
extern ArchiveArray *DAT_145c052f8;
struct BSHash {
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};
struct HashArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSHash *operator[](unsigned i) const {
    return static_cast<BSHash **>(data)[i];
  }
};
extern HashArray *DAT_145c051e0, *DAT_145c051e8;
struct ArchiveCache {
  ArchivePtr first[9], second[9];
};
extern ArchiveCache DAT_145c05310;
class ArchiveManager {
public:
  static void CloseAll();
};

// src: PC_PDB_2019 0x141b5ac70
void ArchiveManager::CloseAll() {
  if (DAT_145c052f8) {
    ArchiveArray *all = DAT_145c052f8;
    FUN_141b5fb60(all);
    FUN_141b0f2e0(manager(), all, false);
    DAT_145c052f8 = 0;
  }
  if (DAT_145c051e0) {
    for (unsigned i = 0; i < DAT_145c051e0->size; ++i)
      FUN_141b0f2e0(manager(), (*DAT_145c051e0)[i], false);
    HashArray *files = DAT_145c051e0;
    if (files->data) {
      files->Deallocate();
      files->size = 0;
    }
    FUN_141b10fc0(files);
    FUN_141b11250(files);
    FUN_141b0f2e0(manager(), files, false);
  }
  if (DAT_145c051e8) {
    for (unsigned i = 0; i < DAT_145c051e8->size; ++i)
      FUN_141b0f2e0(manager(), (*DAT_145c051e8)[i], false);
    HashArray *directories = DAT_145c051e8;
    if (directories->data) {
      directories->Deallocate();
      directories->size = 0;
    }
    FUN_141b10fc0(directories);
    FUN_141b11250(directories);
    FUN_141b0f2e0(manager(), directories, false);
  }
  for (unsigned i = 0; i < 9; ++i) {
    DAT_145c05310.first[i].assign(0);
    DAT_145c05310.second[i].assign(0);
  }
}
}   // namespace f4m_141b5ac70
