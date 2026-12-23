// src/f4staging/f4blk_141b50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <io.h>
#include <stdlib.h>
#include <atomic>
#include "NiRefObject.h"

// @f4 0x141b5d220
namespace f4m_141b5d220 {
uint64_t FUN_141b5e5c0();
uint64_t FUN_141b5e690(uint64_t, uint32_t);
uint64_t FUN_141b5e7e0(uint64_t);
uint64_t FUN_141b54da0(uint64_t);

extern unsigned char DAT_142e10268[];
extern unsigned char DAT_142e10300[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_141b5d220(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e10268);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1b0) = reinterpret_cast<uintptr_t>(DAT_142e10300);
    FUN_141b5e5c0();
    FUN_141b5e690(arg1, 0);
    FUN_141b5e7e0(arg1);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(arg1 + 0x210));
    *reinterpret_cast<uint64_t*>(arg1 + 0x1b0) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return FUN_141b54da0(arg1);
}
}   // namespace f4m_141b5d220

// @f4 0x141b5d290
namespace f4m_141b5d290 {
struct BSHash;

struct Archive
{
    uint8_t pad0[0x1cc];
    union
    {
        uint8_t flagsByte;
        uint32_t flags;
    };

    const char* FUN_141b5d290(BSHash& arDirectoryHash, BSHash& arFileNameHash, char* apFileName);
    __declspec(noalias) bool FUN_141b5d700(BSHash& arDirectoryHash, uint64_t& aruiDirectoryIndex, const char* apDirectoryName);
    __declspec(noalias) bool FUN_141b5d8a0(uint64_t auiDirectoryIndex, BSHash& arFileNameHash, uint64_t& aruiFileIndex, const char* apFileName, bool abSkip);
    __declspec(noalias) char* FUN_141b5df60(uint64_t auiDirectoryIndex);
    __declspec(noalias) char* FUN_141b5e110(uint64_t auiDirectoryIndex, uint64_t auiFileIndex);
};

extern bool DAT_145c051d8;

extern "C" __declspec(dllimport) int __cdecl _splitpath_s(
    const char* path,
    char* drive,
    uint64_t driveNumberOfElements,
    char* dir,
    uint64_t dirNumberOfElements,
    char* fname,
    uint64_t nameNumberOfElements,
    char* ext,
    uint64_t extNumberOfElements);

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* string1, const char* string2);

const char* Archive::FUN_141b5d290(BSHash& arDirectoryHash, BSHash& arFileNameHash, char* apFileName)
{
    if (DAT_145c051d8 && (this->flagsByte & 1) != 0 && ((uint8_t)(this->flags >> 1) & 1) != 0)
    {
        uint64_t uidirectoryIndex;
        uint64_t uifileIndex;
        char pdirectoryName[260];
        char pfileName[260];

        _splitpath_s(apFileName, 0, 0, pdirectoryName, 260, pfileName, 260, 0, 0);
        if (FUN_141b5d700(arDirectoryHash, uidirectoryIndex, 0))
        {
            if (FUN_141b5d8a0(uidirectoryIndex, arFileNameHash, uifileIndex, 0, false))
            {
                char* dirStr = FUN_141b5df60(uidirectoryIndex);
                char* fileStr = FUN_141b5e110(uidirectoryIndex, uifileIndex);
                if (_stricmp(dirStr, pdirectoryName) != 0)
                {
                    return dirStr;
                }
                if (_stricmp(fileStr, pfileName) != 0)
                {
                    return fileStr;
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_141b5d290

// @f4 0x141b5d3d0
namespace f4m_141b5d3d0 {
struct Hash{unsigned __int64 value;int Compare(unsigned __int64 b)const{if(value<b)return -1;if(value>b)return 1;return 0;}};struct List{Hash** data;void* p8;unsigned count;bool Has(const unsigned __int64& h)const{for(unsigned i=0;i<count;++i)if(data[i]->Compare(h)==0)return true;return false;}};extern List* DAT_145c051e8;extern List* DAT_145c051e0;extern char DAT_142c56eb0[],DAT_142c4bc50[],DAT_142c4bb83[];extern unsigned char DAT_145c051f0;
struct Sub{unsigned __int64 hash;unsigned f8,flags;void Clear(){flags&=0x80000000u;}};struct Entry{unsigned __int64 hash;unsigned count;Sub* subs;};struct Object{
void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;void* p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;unsigned f1c8,flags,count,f1d4;void* p1d8;void* p1e0;Entry* entries;bool Flag1()const{return(flags&1)!=0;}bool Flag2()const{return(flags>>1)&1;}const char* FUN_141b5df60(size_t);const char* FUN_141b5e110(size_t,size_t);void FUN_141b69d40(unsigned __int64*);unsigned FUN_141b69b40(void*,const char*,unsigned __int64*);size_t FUN_141b5d3d0();};
size_t Object::FUN_141b5d3d0(){size_t result=0;if(Flag1()&&Flag2()){for(size_t i=0;i<count;++i){Entry* e=entries+i;if(DAT_145c051e8&&DAT_145c051e8->Has(e->hash)){for(unsigned k=0;k<e->count;++k)e->subs[k].Clear();result+=e->count;continue;}char path[260];strcpy_s(path,260,DAT_142c56eb0);strcat_s(path,260,FUN_141b5df60(i));if(_access(path,0)!=-1){for(unsigned j=0;j<e->count;++j){Sub* sub=e->subs+j;if(DAT_145c051e0&&DAT_145c051e0->Has(sub->hash)){sub->Clear();++result;continue;}char full[260];strcpy_s(full,260,path);strcat_s(full,260,DAT_142c4bc50);strcat_s(full,260,FUN_141b5e110(i,j));if(_access(full,0)!=-1){sub->Clear();++result;}}}}}else{unsigned __int64 hash;FUN_141b69d40(&hash);result=FUN_141b69b40(&DAT_145c051f0,DAT_142c4bb83,&hash);}return result;}
}   // namespace f4m_141b5d3d0

// @f4 0x141b5d680
namespace f4m_141b5d680 {
struct Arg3;

struct Arg3
{
	unsigned __int64 u0;
};

unsigned char FUN_141b5d700(unsigned __int64, unsigned __int64, Arg3*, unsigned __int64);
unsigned char FUN_141b5d8a0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

unsigned char FUN_141b5d680(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	unsigned char r0 = FUN_141b5d700(auiArg0, auiArg1, apArg3, auiArg5);
	unsigned __int64 v0;
	v0 = r0;
	if ((unsigned char)r0)
	{
	unsigned char r1 = FUN_141b5d8a0(auiArg0, apArg3->u0, auiArg2, auiArg4, auiArg5, 0);
	if ((unsigned char)r1)
	{
	return 1;
	}
	v0 = r1;
	}
	return 0;
}
}   // namespace f4m_141b5d680

// @f4 0x141b5d700
namespace f4m_141b5d700 {
// Reference: saved FO3 archive hash lookup source (read-only), target64-bit indices.
struct Key {unsigned __int64 value;int Compare(Key* rhs){if(value<rhs->value)return -1;else if(value>rhs->value)return 1;return 0;}};
struct Entry {Key key;unsigned count;void* files;};extern bool DAT_145c051d8;
struct Archive {
unsigned int field000;
unsigned int field004;
unsigned int field008;
unsigned int field00c;
unsigned int field010;
unsigned int field014;
unsigned int field018;
unsigned int field01c;
unsigned int field020;
unsigned int field024;
unsigned int field028;
unsigned int field02c;
unsigned int field030;
unsigned int field034;
unsigned int field038;
unsigned int field03c;
unsigned int field040;
unsigned int field044;
unsigned int field048;
unsigned int field04c;
unsigned int field050;
unsigned int field054;
unsigned int field058;
unsigned int field05c;
unsigned int field060;
unsigned int field064;
unsigned int field068;
unsigned int field06c;
unsigned int field070;
unsigned int field074;
unsigned int field078;
unsigned int field07c;
unsigned int field080;
unsigned int field084;
unsigned int field088;
unsigned int field08c;
unsigned int field090;
unsigned int field094;
unsigned int field098;
unsigned int field09c;
unsigned int field0a0;
unsigned int field0a4;
unsigned int field0a8;
unsigned int field0ac;
unsigned int field0b0;
unsigned int field0b4;
unsigned int field0b8;
unsigned int field0bc;
unsigned int field0c0;
unsigned int field0c4;
unsigned int field0c8;
unsigned int field0cc;
unsigned int field0d0;
unsigned int field0d4;
unsigned int field0d8;
unsigned int field0dc;
unsigned int field0e0;
unsigned int field0e4;
unsigned int field0e8;
unsigned int field0ec;
unsigned int field0f0;
unsigned int field0f4;
unsigned int field0f8;
unsigned int field0fc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int field138;
unsigned int field13c;
unsigned int field140;
unsigned int field144;
unsigned int field148;
unsigned int field14c;
unsigned int field150;
unsigned int field154;
unsigned int field158;
unsigned int field15c;
unsigned int field160;
unsigned int field164;
unsigned int field168;
unsigned int field16c;
unsigned int field170;
unsigned int field174;
unsigned int field178;
unsigned int field17c;
unsigned int field180;
unsigned int field184;
unsigned int field188;
unsigned int field18c;
unsigned int field190;
unsigned int field194;
unsigned int field198;
unsigned int field19c;
unsigned int field1a0;
unsigned int field1a4;
unsigned int field1a8;
unsigned int field1ac;
unsigned int field1b0;
unsigned int field1b4;
unsigned int field1b8;
unsigned int field1bc;
unsigned int field1c0;
unsigned int field1c4;
unsigned int field1c8;
unsigned flags1cc,count,field1d4;unsigned __int64 field1d8,field1e0;Entry* entries;unsigned __int64 field1f0,field1f8;size_t cached;__int64 status;
unsigned int field210;
unsigned int field214;
unsigned int field218;
unsigned int field21c;
unsigned int field220;
unsigned int field224;
unsigned int field228;
unsigned int field22c;
unsigned int field230;
unsigned int field234;
unsigned flags238;
 Key* GetHash(size_t i){return &entries[i].key;}const char* FUN_141b5df60(size_t);bool FUN_141b5d700(Key*,size_t*,const char*);
};
bool Archive::FUN_141b5d700(Key* key,size_t* out,const char* path){
 if(flags238&1)return false;
 bool result=false;
 size_t index=cached;
 if(index<count){if(key->Compare(GetHash(index))==0){*out=index;result=true;}}
 if(!result){status=-1;if(count){size_t lower=0;size_t upper=count;size_t middle=0;size_t step=1;int comparison=0;
 while(step){step=(upper-lower)>>1;middle=lower+step;comparison=key->Compare(GetHash(middle));if(comparison>0)lower=middle;else if(comparison<0)upper=middle;else break;}
 if(comparison==0){*out=middle;cached=middle;result=true;if(path&&DAT_145c051d8&&(flags1cc&1)){char buffer[260];_splitpath_s(path,0,0,buffer,260,0,0,0,0);const char* name=FUN_141b5df60(middle);if(_stricmp(name,buffer))result=false;}}
 }}return result;
}
}   // namespace f4m_141b5d700

// @f4 0x141b5d8a0
namespace f4m_141b5d8a0 {
typedef unsigned __int64 ArchiveIndex;
struct FileNameHash {
  unsigned __int64 value;
  int compare(const FileNameHash &other) const {
    if (value < other.value)
      return -1;
    if (value > other.value)
      return 1;
    return 0;
  }
};
struct ArchiveFile {
  FileNameHash name;
  unsigned size, location;
  bool alternate() const { return (location >> 31) != 0; }
  bool available(unsigned char flags, bool includeBoth) const {
    return (includeBoth || alternate() == bool((flags >> 3) & 1)) &&
           (location & 0x7fffffff) != 0;
  }
};
struct ArchiveFolder {
  FileNameHash name;
  unsigned count;
  ArchiveFile *files;
};
extern bool DAT_145c051d8;
struct ArchiveDirectory {
  char streamState[0x1cc];
  unsigned archiveFlags;
  char folderIndex[0x18];
  ArchiveFolder *folders;
  char lookupState[0x18];
  ArchiveIndex lastFile;
  char directoryState[0x28];
  unsigned char flags;

  bool hasNames() const { return ((archiveFlags >> 1) & 1) != 0; }
  bool FUN_141b5e4d0(const ArchiveFile *, const char *) const;
  const char *FUN_141b5e110(ArchiveIndex, ArchiveIndex) const;
};
bool FUN_141b5d8a0(ArchiveDirectory *archive, ArchiveIndex folderIndex,
                   const FileNameHash &name, ArchiveIndex &result,
                   const char *path, bool includeBoth) {
  if (archive->flags & 1)
    return false;
  bool found = false;
  ArchiveFolder &folder = archive->folders[folderIndex];
  ArchiveIndex index = archive->lastFile;
  if (index < folder.count) {
    const ArchiveFile &file = folder.files[index];
    if (file.available(archive->flags, includeBoth) &&
        name.compare(file.name) == 0) {
      if (!archive->FUN_141b5e4d0(&file, path)) {
        result = index;
        found = true;
        goto done;
      }
      return false;
    }
  }
  {
    ArchiveIndex high = folder.count;
    if (folder.count) {
      const ArchiveFile *entry;
      ArchiveIndex low = 0, half;
      int order;
      do {
        half = (high - low) / 2;
        index = low + half;
        entry = &folder.files[index];
        order = name.compare(entry->name);
        if (order < 0)
          high = index;
        else if (order > 0)
          low = index;
        else
          break;
      } while (half);
      const ArchiveFile &file = *entry;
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
}   // namespace f4m_141b5d8a0

// @f4 0x141b5dc40
namespace f4m_141b5dc40 {
struct MemoryManager;
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

// ArchiveFile / CompressedArchiveFile  // src: RTTI
struct ArchiveFile;
struct Archive;

struct ArchiveEntryInfo {
    uint64_t entryHeader;
    uint32_t packedSize : 30;
    uint32_t isCompressed : 1;
    uint32_t reservedFlag : 1;
    uint32_t dataSize : 31;
    uint32_t useAltStorage : 1;

    bool IsAltStorage() const {
        return useAltStorage != 0;
    }

    bool IsCompressed() const {
        return isCompressed != 0;
    }
};

extern "C" ArchiveFile* FUN_141b5eab0(
    void* mem,
    void* pathOrName,
    Archive* archive,
    uint32_t dataSize,
    uint64_t packedSize,
    void* extraContext);

extern "C" ArchiveFile* FUN_141b5f200(
    void* mem,
    void* pathOrName,
    Archive* archive,
    uint32_t dataSize,
    uint64_t packedSize,
    void* extraContext);

// Archive::CreateArchiveFile  // src: reasoned
struct Archive {
    uint32_t headerWords[0x1CC / 4];
    uint32_t archiveFlags;
    uint8_t midBytes[0x238 - 0x1D0];
    uint8_t stateFlags;

    bool IsAltStorage() const {
        return ((stateFlags >> 3) & 1) != 0;
    }

    bool HasCompressedFlag() const {
        return ((archiveFlags >> 2) & 1) != 0;
    }

    ArchiveFile* CreateArchiveFile(
        const ArchiveEntryInfo* entry,
        void* extraContext,
        void* pathOrName);
};

ArchiveFile* Archive::CreateArchiveFile(
    const ArchiveEntryInfo* entry,
    void* extraContext,
    void* pathOrName) {
    if (entry && entry->IsAltStorage() == IsAltStorage() && entry->dataSize != 0) {
        if (HasCompressedFlag() == entry->IsCompressed()) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x1C0, 0, false);
            if (mem) {
                return FUN_141b5eab0(mem, pathOrName, this, entry->dataSize, entry->packedSize, extraContext);
            }
        } else {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x1F0, 0, false);
            if (mem) {
                return FUN_141b5f200(mem, pathOrName, this, entry->dataSize, entry->packedSize, extraContext);
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_141b5dc40

// @f4 0x141b5dda0
namespace f4m_141b5dda0 {
// Archive::GetFileEntryForFile
// src: PC_PDB_2019 0x141b5dda0
// src: New Vegas twin Archive::GetFileEntryForFile / Archive::FindDirectory (fnv_decomp bssystem/archive.cpp), CC0
// Archive.obj defines FindDirectory (0x141b5d700) ahead of GetFileEntryForFile. Its body is in this unit as in the
// original: with it visible the compiler knows FindDirectory does not keep the address of the directory index, so the
// index is not reloaded after FindFileInDirectory.

class BSHash
{
public:
	bool operator<(const BSHash& arRhs) const { return *(const unsigned __int64*)this < *(const unsigned __int64*)&arRhs; }
	bool operator>(const BSHash& arRhs) const { return *(const unsigned __int64*)this > *(const unsigned __int64*)&arRhs; }
	int Compare(const BSHash& arRhs) const
	{
		if (*this < arRhs)
			return -1;
		if (*this > arRhs)
			return 1;
		return 0;
	}

	unsigned int m_uiCRC;
	unsigned int m_uiExt;
};

class BSFileEntry
{
public:
	BSHash m_hash;
	unsigned int m_uiSize;
	unsigned int m_uiOffset;
};

class BSDirectoryEntry
{
public:
	BSHash m_hash;
	unsigned int m_uiFiles;
	unsigned int pad_000c;
	BSFileEntry* m_pFiles;
};

extern bool DAT_145c051d8;   // archive directory-name check setting

class Archive
{
public:
	bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& ariDirectoryIndex, const char* apFileName);
	bool FindFileInDirectory(unsigned __int64 aiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& ariFileIndex, const char* apFileName, bool abSkipSecondaryArchiveCheck);
	BSFileEntry* GetFileEntryForFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
	char* GetDirectoryString(unsigned __int64 aiDirectoryIndex);

	unsigned char pad_0000[0x1cc];
	unsigned int m_uiArchiveFlags;               // 1cc (bit 0: directory names stored)
	unsigned int m_uiDirectories;                // 1d0
	unsigned char pad_01d4[0x1e8 - 0x1d4];
	BSDirectoryEntry* pDirectories;              // 1e8
	unsigned char pad_01f0[0x200 - 0x1f0];
	unsigned __int64 m_iLastDirectoryIndex;      // 200
	unsigned __int64 m_iLastFileIndex;           // 208
	unsigned char pad_0210[0x238 - 0x210];
	unsigned char m_ucStatus;                    // 238 (bit 0: disabled)
};

bool Archive::FindDirectory(BSHash& arDirectoryHash, unsigned __int64& ariDirectoryIndex, const char* apFileName)
{
	if (m_ucStatus & 1)
		return false;
	bool bfound = false;
	unsigned __int64 itempLastDirectoryIndex = m_iLastDirectoryIndex;
	if (itempLastDirectoryIndex < m_uiDirectories && arDirectoryHash.Compare(pDirectories[itempLastDirectoryIndex].m_hash) == 0)
	{
		ariDirectoryIndex = itempLastDirectoryIndex;
		bfound = true;
	}
	else
	{
		m_iLastFileIndex = (unsigned __int64)-1;
		if (m_uiDirectories)
		{
			unsigned __int64 ilowerBound = 0;
			unsigned __int64 iupperBound = m_uiDirectories;
			unsigned __int64 icurrent = 0;
			unsigned __int64 ioffset = 1;
			int icompare = 0;
			while (ioffset)
			{
				ioffset = (iupperBound - ilowerBound) >> 1;
				icurrent = ilowerBound + ioffset;
				icompare = arDirectoryHash.Compare(pDirectories[icurrent].m_hash);
				if (icompare < 0)
					iupperBound = icurrent;
				else if (icompare > 0)
					ilowerBound = icurrent;
				else
					break;
			}
			if (icompare == 0)
			{
				ariDirectoryIndex = icurrent;
				bfound = true;
				m_iLastDirectoryIndex = icurrent;
				if (apFileName && DAT_145c051d8 && (m_uiArchiveFlags & 1))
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

BSFileEntry* Archive::GetFileEntryForFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName)
{
	unsigned __int64 idirectoryIndex = 0;
	unsigned __int64 ifileIndex = 0;
	if (FindDirectory(arDirectoryHash, idirectoryIndex, apFileName) &&
		FindFileInDirectory(idirectoryIndex, arFileNameHash, ifileIndex, apFileName, true))
		return &pDirectories[idirectoryIndex].m_pFiles[ifileIndex];
	return 0;
}
}   // namespace f4m_141b5dda0

// @f4 0x141b5de40
namespace f4m_141b5de40 {
// src: PC_PDB_2019 0x141b5de40

class BSHash {
public:
    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

class BSFileEntry {
public:
    BSHash nameHash;
    uint32_t fileSize;
    uint32_t flags;
};

struct DirectoryEntry {
    uint64_t directoryIndex;
    uint32_t fileCount;
    uint32_t padC;
    BSFileEntry* files;
};

class Archive {
public:
    char pad0[0x1e8];
    DirectoryEntry* directories;

    bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& aruiFileIndex, char const* apFileName, bool abCheckUncompressed);
    bool InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, char const*);
};

bool Archive::InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, char const*)
{
    unsigned __int64 uifileIndex;
    if (FindFileInDirectory(auiDirectoryIndex, arFileNameHash, uifileIndex, 0, false)) {
        BSFileEntry* file = &directories[auiDirectoryIndex].files[uifileIndex];
        file->flags &= 0x80000000;
        return true;
    }
    return false;
}
}   // namespace f4m_141b5de40

// @f4 0x141b5deb0
namespace f4m_141b5deb0 {
bool FUN_141b5d700(__int64, __int64, __int64, int);
__declspec(noalias) bool FUN_141b5d8a0(__int64, __int64, __int64, __int64, __int64, unsigned char);

struct U_lframe_141b5deb0 { __int64 q[2]; U_lframe_141b5deb0() {} }; bool FUN_141b5deb0(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    U_lframe_141b5deb0 lframe;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned char v1011;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1043;
    unsigned char v1046;
    __int64 t13;
    v1003 = (__int64)((__int64)(a2));
    v1004 = (__int64)((__int64)&lframe);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    v1011 = (unsigned char)FUN_141b5d700((__int64)((__int64)(a0)), (__int64)((__int64)(a1)), (__int64)(v1004), (int)((int)(v1005)));
    if (v1011 != (unsigned char)0) {
        v1020 = (__int64)(v1003);
        v1021 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1022 = (__int64)((__int64)&lframe + (__int64)8);
        v1023 = (__int64)(v1006);
        v1024 = (__int64)(v1021);
        v1029 = (unsigned char)FUN_141b5d8a0((__int64)(v1023), (__int64)(v1024), (__int64)(v1020), (__int64)(v1022), (__int64)((__int64)0), (unsigned char)((unsigned char)0));
        if (v1029 != (unsigned char)0) {
            v1038 = (__int64)(*(__int64*)((char*)(v1006) + 488));
            v1039 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
            t13 = (__int64)(v1021 << (int)1);
            v1040 = (__int64)(v1021 + t13);
            v1041 = (__int64)(v1039 << (unsigned char)4);
            v1042 = (__int64)(v1041 + (__int64)*(__int64*)((char*)(v1038) + (v1040)*8 + 16));
            v1043 = (unsigned char)((unsigned char)1);
            *(int*)((char*)(v1042) + 12) &= (int)((-2147483647 - 1));
            return ((unsigned char)(v1043)) != 0;
        }
    }
    v1046 = (unsigned char)((unsigned char)0);
    return ((unsigned char)(v1046)) != 0;
}
}   // namespace f4m_141b5deb0

// @f4 0x141b5df60
namespace f4m_141b5df60 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*);
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool alignmentRequired);
    void Deallocate(void* mem, bool alignmentRequired);
};

static inline void* malloc_(size_t size) {
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}
static inline void free_(void* mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
}

extern int DAT_142e0f0b0;
extern int DAT_142e0f0b4;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 aiNumBytes) = 0;
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);
    virtual size_t DoRead(void* apBuffer, size_t auiBytes) = 0;
    virtual size_t DoWrite(const void* apBuffer, size_t auiBytes) = 0;
    size_t Read(void* apBuffer, size_t auiBytes) {
        size_t uiRead = DoRead(apBuffer, auiBytes);
        absoluteCurrentPos += uiRead;
        return uiRead;
    }
    size_t absoluteCurrentPos;
};

class NiFile : public NiBinaryStream {
public:
    virtual void Seek(__int64 aiOffset, int aiWhence);
    char pad10[0x40];
};

class BSFile : public NiFile {
public:
    char pad50[0x1b0 - 0x50];
};

class BSArchive {
public:
    struct Header {
        unsigned int uiTag;
        unsigned int uiVersion;
        unsigned int uiHeaderSize;
        unsigned int uiFlags;
        unsigned int uiDirectories;
        unsigned int uiFiles;
        unsigned int uiDirectoryNamesLength;
        unsigned int uiFileNamesLength;
        unsigned int uiFileFlags;
    };
    struct FileRecord {
        unsigned __int64 uiHash;
        unsigned int uiSize;
        unsigned int uiOffset;
    };
    struct DirectoryRecord {
        unsigned __int64 uiHash;
        unsigned int uiFiles;
        unsigned __int64 uiOffset;
    };
    Header kHeader;
    DirectoryRecord* pDirectories;
};

class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    char ArchiveCriticalSection[40];
    unsigned char cArchiveFlags;
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
    char* GetDirectoryString(unsigned __int64 auiDirectoryIndex);
};

// src: PC_PDB_2019 0x141b5df60
char* Archive::GetDirectoryString(unsigned __int64 auiDirectoryIndex) {
    if (cArchiveFlags & 0x10)
        return pDirectoryStringArray + pDirectoryStringOffsets[auiDirectoryIndex];
    if (kHeader.uiFlags & 1) {
        unsigned char clength;
        Seek(sizeof(Header) + kHeader.uiDirectories * sizeof(DirectoryRecord), DAT_142e0f0b0);
        for (unsigned int i = 0; i < auiDirectoryIndex; ++i) {
            Read(&clength, 1);
            Seek(pDirectories[i].uiFiles * sizeof(FileRecord) + clength, DAT_142e0f0b4);
        }
        Read(&clength, 1);
        if (pDirectoryStringArray) {
            free_(pDirectoryStringArray);
            pDirectoryStringArray = 0;
        }
        pDirectoryStringArray = (char*)malloc_(clength);
        Read(pDirectoryStringArray, clength);
        return pDirectoryStringArray;
    }
    return 0;
}
}   // namespace f4m_141b5df60
