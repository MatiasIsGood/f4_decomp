// src/f4staging/f4blk_141b50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <io.h>
#include <intrin.h>

// @f4 0x141b5e110
namespace f4m_141b5e110 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00, DAT_143846dc4;
extern const unsigned DAT_142e0f0b0;
extern void FUN_140021bd0(void *);
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);

struct ArchiveFolder {
  unsigned __int64 hash;
  unsigned count;
  void *files;
};
struct Archive;
struct ArchiveMethods {
  void *streamOperations[5];
  size_t (*read)(Archive *, void *, size_t);
  void *write;
  void (*seek)(Archive *, size_t, unsigned);
};
union ArchiveFlags {
  unsigned raw;
  struct {
    unsigned directoryNames : 1;
    unsigned names : 1;
    unsigned options : 3;
    unsigned indexed : 1;
  } bits;
};
struct Archive {
  ArchiveMethods *methods;
  size_t position;
  char streamState[0x1bc];
  ArchiveFlags archiveFlags;
  char folderIndex[0x18];
  ArchiveFolder *folders;
  size_t folderNames, fileNames;
  char directoryState[0x38];
  unsigned char flags;
  char directoryCache[0x17];
  char *name;
  size_t **offsets;

  void read(char &byte) { position += methods->read(this, &byte, 1); }
  void skipName() {
    char byte = 1;
    while (byte)
      read(byte);
  }
  bool hasNames() const { return ((archiveFlags.raw >> 1) & 1) != 0; }
  bool checkRetain(bool requested, int mode) const {
    if (mode == 1)
      return requested;
    return mode != 0;
  }
  char *GetFileString(size_t folder, size_t file);
};
// src: New Vegas Archive::GetFileString and archive lookup callers
char *Archive::GetFileString(size_t folder, size_t file) {
  if (flags & 0x20)
    return name + offsets[folder][file];
  if (hasNames()) {
    if (name) {
      FUN_140021bd0(name);
      name = 0;
    }
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    unsigned index = 0;
    name = static_cast<char *>(FUN_141b0efd0(&DAT_1438cc980, 256, 0, false));
    if (checkRetain(archiveFlags.bits.indexed, DAT_143846dc4)) {
      methods->seek(this, fileNames + offsets[folder][file], DAT_142e0f0b0);
      read(name[index]);
      while (name[index])
        read(name[++index]);
      return name;
    } else {
      methods->seek(this, fileNames, DAT_142e0f0b0);
      for (unsigned i = 0; i < folder; ++i)
        for (unsigned j = 0; j < folders[i].count; ++j)
          skipName();
      for (unsigned j = 0; j < file; ++j)
        skipName();
      read(name[index]);
      while (name[index])
        read(name[++index]);
    }
    return name;
  }
  return 0;
}
}   // namespace f4m_141b5e110

// @f4 0x141b5e3d0
namespace f4m_141b5e3d0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// Archive::GetFileNameForFileEntry  (context: PDB 1.10.155; target kept as its FUN_ placeholder)
// src: PDB 1.10.155

class Archive;

// The chunk's mapped representation: the entry count and the byte offset of the record array.
struct ArchiveChunk {
    uint64_t unk00;
    uint32_t count;
    uint32_t unk0C;
    uint64_t begin;
};

class Archive {
public:
    char* GetFileString(uint64_t chunkIndex, uint64_t fileIndex);

    uint8_t unk000[0x1D0];
    uint32_t chunkCount;      // +0x1D0
    uint8_t unk1D4[0x14];
    ArchiveChunk* chunks;     // +0x1E8
};

char* FUN_141b5e3d0(Archive* __restrict archive, uint64_t entry)
{
    uint32_t count = archive->chunkCount;
    uint64_t index;
    index = 0xFFFFFFFF;
    for (uint64_t i = 0; i < count; ++i) {
        ArchiveChunk& chunk = archive->chunks[i];
        uint64_t b = chunk.begin;
        if (entry >= b && entry < b + (uint64_t)chunk.count * 16) {
            index = i;
            break;
        }
    }
    if (index != 0xFFFFFFFF) {
        ArchiveChunk& chunk = archive->chunks[index];
        return archive->GetFileString(index, (uint32_t)((entry - chunk.begin) >> 4));
    }
    return 0;
}
}   // namespace f4m_141b5e3d0

// @f4 0x141b5e4d0
namespace f4m_141b5e4d0 {
// src: F03 archive loose-file reference; target imports and entry bits.
extern bool DAT_143846d91;
struct FUN_141b5e4d0_entry
{
    unsigned int uiHashLow;
    unsigned int uiHashHigh;
    unsigned int uiSizeFlags;
    unsigned int uiElapsedMilliseconds;

    bool IsChecked() const
    {
        return (uiSizeFlags & 0x80000000) ? true : false;
    }
    void SetChecked(bool b)
    {
        b ? (uiSizeFlags |= 0x80000000) : (uiSizeFlags &= ~0x80000000);
    }
    void SetOffset(unsigned int o)
    {
        uiElapsedMilliseconds = (o & 0x7fffffff) | (uiElapsedMilliseconds & 0x80000000);
    }
};
struct FUN_141b5e4d0_shell
{
    bool FUN_141b5e4d0(FUN_141b5e4d0_entry* entry, const char* name);
};

bool FUN_141b5e4d0_shell::FUN_141b5e4d0(FUN_141b5e4d0_entry* entry, const char* name)
{
    char path[0x104];
    if (DAT_143846d91 && !entry->IsChecked())
    {
        if (name)
        {
            strcpy_s(path, 0x104, "Data\\");
            strcat_s(path, 0x104, name);
            if (_access(path, 0) != -1)
            {
                entry->SetOffset(0);
                return true;
            }
        }
        entry->SetChecked(true);
    }
    return false;
}
}   // namespace f4m_141b5e4d0

// @f4 0x141b5e5c0
namespace f4m_141b5e5c0 {
struct MemoryManager;
struct ResourceBufferOwner;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* buffer, bool aligned);

struct ResourceBufferState
{
    union
    {
        uint32_t flags;
        struct
        {
            uint8_t bufferMode : 2;
            uint8_t shared : 1;
            uint8_t streaming : 1;
            uint8_t active : 1;
        } state;
    };
    void* inputBuffer;
    void* outputBuffer;
};

inline void ReleaseBuffer(void* buffer)
{
    if (buffer)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
    }
}

void FUN_141b5e5c0(ResourceBufferOwner* owner)
{
    const size_t bufferStateOffset = 0x238;
    unsigned char* storage = reinterpret_cast<unsigned char*>(owner);
    ResourceBufferState& buffers = *reinterpret_cast<ResourceBufferState*>(storage + bufferStateOffset);
    const uint8_t sharedBuffers = 4;
    const uint8_t buffersActive = 0x10;
    if ((buffers.flags & 4) == 0)
    {
        ReleaseBuffer(buffers.inputBuffer);
        ReleaseBuffer(buffers.outputBuffer);
        buffers.inputBuffer = 0;
        buffers.state.active = false;
        buffers.outputBuffer = 0;
    }
    else
    {
        buffers.state.active = false;
    }
}
}   // namespace f4m_141b5e5c0

// @f4 0x141b5e690
namespace f4m_141b5e690 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;static void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}struct Archive{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;void* p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;void* p1c8;unsigned count,f1d4;void* p1d8;void* p1e0;void* p1e8;void* p1f0;void* p1f8;void* p200;void* p208;void* p210;void* p218;void* p220;void* p228;void* p230;unsigned char flags;void* p240;void* p248;void* memory;void** entries;void FUN_141b5e690(bool);};
void Archive::FUN_141b5e690(bool keep){if(!(flags&4)){if(memory)Free(memory);memory=0;if(entries&&!keep){for(unsigned i=0;i<count;++i)Free(entries[i]);Free(entries);entries=0;}}flags&=~32;}
}   // namespace f4m_141b5e690

// @f4 0x141b5e7e0
namespace f4m_141b5e7e0 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;static void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}struct Entry{void* field00;void* field08;void* memory;};
struct Archive{void* field000;void* field008;void* field010;void* field018;void* field020;void* field028;void* field030;void* field038;void* field040;void* field048;void* field050;void* field058;void* field060;void* field068;void* field070;void* field078;void* field080;void* field088;void* field090;void* field098;void* field0a0;void* field0a8;void* field0b0;void* field0b8;void* field0c0;void* field0c8;void* field0d0;void* field0d8;void* field0e0;void* field0e8;void* field0f0;void* field0f8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;unsigned count,field1d4;void* field1d8;void* field1e0;Entry* entries;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;unsigned char flags;void FUN_141b5e7e0();};void Archive::FUN_141b5e7e0(){if(!(flags&4)){if(entries){for(unsigned i=0;i<count;++i)Free(entries[i].memory);Free(entries);}entries=0;}}
}   // namespace f4m_141b5e7e0

// @f4 0x141b5e8c0
namespace f4m_141b5e8c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    uint8_t pad38[0x14];
    unsigned char m4c; // +0x4c
    uint8_t pad4d[0x163];
    Object2* m1b0; // +0x1b0
};

struct Object2
{
    uint8_t pad0[0x1b0];
    unsigned char m1b0; // +0x1b0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e10318[];
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b54da0(Object*);

void FUN_141b5e8c0(Object* apArg1)
{
    void* value = apArg1->m30;
    apArg1->m0 = DAT_142e10318;
    if (value != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    Object2* value4 = apArg1->m1b0;
    apArg1->m30 = 0;
    apArg1->m4c = 0;
    if (value4 != 0)
    {
        Object3* sub = (Object3*)&value4->m1b0;
        long count0 = _InterlockedDecrement((long*)&sub->m8);
        if (count0 == 0)
        {
            sub->vf1();
        }
    }
    FUN_141b54da0(apArg1);
}
}   // namespace f4m_141b5e8c0

// @f4 0x141b5e960
namespace f4m_141b5e960 {
extern "C" void* FUN_140042ee0(void* self);

struct FUN_141b5e960_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint8_t unk4c;
};

extern "C" uint8_t FUN_141b5e960(FUN_141b5e960_Struct* self)
{
    if (self->unk30 == 0) {
        self->unk20 = 0;
        self->unk18 = 0;
        self->unk30 = 0;
        if (self->unk10 != nullptr) {
            self->unk30 = (uint64_t)FUN_140042ee0(self->unk10);
        }
        self->unk4c = 1;
    }
    return 1;
}
}   // namespace f4m_141b5e960

// @f4 0x141b5e9b0
namespace f4m_141b5e9b0 {
class Stream_141b5e9b0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void* Slot07(void* value, unsigned int count);
};

// src: reasoned; vtable slot 7 with the value and a count of 1. Name unknown.
void* FUN_141b5e9b0(Stream_141b5e9b0* stream, void* value)
{
    return stream->Slot07(value, 1);
}
}   // namespace f4m_141b5e9b0

// @f4 0x141b5e9d0
namespace f4m_141b5e9d0 {
// src: RTTI (.?AVArchiveFile@@); fields from this function
class ArchiveFile {
public:
    virtual ~ArchiveFile();

    void* unk08;
    void* unk10;
    uint64_t bufferEnd;      // 18
    uint64_t bufferOffset;   // 20
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    uint64_t position;       // 180
    uint64_t size;           // 188
};

bool FUN_141b3ed00(ArchiveFile* file);  // refills the read buffer

// src: RTTI (slot 7 of ArchiveFile's vtable) and a reasoned name (the file seek). Moves the position to offset from
// the start (mode 0), the current position (1) or the end (2), clamped to the file, moves the buffer cursor by the
// same distance and refills the buffer when the cursor leaves it.
void Seek(ArchiveFile* file, int64_t offset, uint32_t mode)
{
    uint64_t oldPosition = file->position;
    switch (mode) {
    case 1:
        file->position = oldPosition + offset;
        if (file->position > file->size) {
            file->position = file->size;
        }
        break;
    case 2:
        if (offset < 0) {
            offset = -offset;
        }
        if ((uint64_t)offset > file->size) {
            offset = file->size;
        }
        file->position = file->size - offset;
        break;
    default:
        if ((uint64_t)offset > file->size) {
            offset = file->size;
        }
        file->position = offset;
        break;
    }
    file->bufferOffset += file->position - oldPosition;
    if (file->bufferOffset > file->bufferEnd) {
        FUN_141b3ed00(file);
    }
}
}   // namespace f4m_141b5e9d0

// @f4 0x141b5ea60
namespace f4m_141b5ea60 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* FUN_141b5ea60(Obj* self) { return self->m_value; }
}   // namespace f4m_141b5ea60

// @f4 0x141b5ea70
namespace f4m_141b5ea70 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

bool FUN_141b5ea70(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141b5ea70

// @f4 0x141b5ea90
namespace f4m_141b5ea90 {
extern "C" {
    struct VTable_140135ec0 {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        uint64_t (*func_0x28)(void*);
    };
}

void FUN_141b5ea90(void* self) {
    VTable_140135ec0* vtable = *(VTable_140135ec0**)self;
    uint64_t result = vtable->func_0x28(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace f4m_141b5ea90

// @f4 0x141b5eab0
namespace f4m_141b5eab0 {
// Private stand-ins for the engine's file and archive classes.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class BSFile {
public:
    virtual ~BSFile();
    unsigned __int64 ReadFromBuffer(void* apBuffer, unsigned __int64 auiBytes);

protected:
    BSFile() throw();

public:
    char pad0[8];
    unsigned __int64 uiBufferAllocSize;
    unsigned __int64 uiBufferUsed;
    unsigned __int64 uiBufferPos;
    char pad1[8];
    char* pBuffer;
    char pad2[0x14];
    bool bAllocatedBuffer;
    char pad3[0x1f];
    char sFileName[0x104];
    char pad4[0x10];
    __int64 iNameBytes;
    unsigned __int64 uiFileSize;
    char pad5[0x20];
};

class BSArchive {
public:
    char pad0[0xc];
    unsigned int uiArchiveFlags;
};

class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
    char pad6[0x90];
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        T* object = apObject;
        if (previous != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern unsigned __int64 DAT_145c051d0;
extern unsigned char DAT_142e10318[];

extern "C" void* FUN_140042ee0(size_t uiSize) throw();

class ArchiveFile : public BSFile {
public:
    unsigned __int64 ReadFromArchive(void* apBuffer, unsigned __int64 auiSize, __int64 aiOffset) throw();

protected:
    ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize) throw();

public:
    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PC_PDB_2019 0x141b5eab0
ArchiveFile::ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize) throw()
    : BSFile()
{
    if (apFileName) {
        strcpy_s(sFileName, 0x104, apFileName);
    }
    pBuffer = 0;
    spArchive = apArchive;
    iArchiveOffset = aiOffset;
    uiFileSize = auiSize;
    unsigned __int64 uiBufferSize = DAT_145c051d0;
    if (auiSize <= uiBufferSize || auiBufferSize == 0xffffffff) {
        uiBufferSize = auiSize;
    }
    uiBufferAllocSize = uiBufferSize;
    if (!pBuffer) {
        uiBufferPos = 0;
        uiBufferUsed = 0;
        pBuffer = 0;
        if (uiBufferSize) {
            pBuffer = (char*)FUN_140042ee0(uiBufferSize);
        }
        bAllocatedBuffer = true;
    }
    if (auiBufferSize == 0xffffffff || ((unsigned char)(spArchive->uiArchiveFlags >> 8) & 1)) {
        uiBufferUsed = ReadFromArchive(pBuffer, uiBufferAllocSize, 0);
        if ((unsigned char)(spArchive->uiArchiveFlags >> 8) & 1) {
            unsigned int uiNameLength = (unsigned char)pBuffer[uiBufferPos];
            memcpy(sFileName, pBuffer + uiBufferPos + 1, uiNameLength);
            sFileName[uiNameLength] = 0;
            int iNameSize = uiNameLength + 1;
            uiBufferPos += iNameSize;
            iNameBytes = iNameSize;
        }
    }
}
}   // namespace f4m_141b5eab0

// @f4 0x141b5ec30
namespace f4m_141b5ec30 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

struct Archive {
  void *streamInterface[2];
  size_t capacity, buffered, cursor, truePosition;
  char fileNameAndStream[0x150];
  size_t position, length;
  char archiveIndex[0x80];
  char lock[40];
};
extern char *FUN_141b407e0(Archive *);
extern size_t FUN_141b3ec10(Archive *, void *, size_t);
extern void FUN_141b3e940(Archive *, __int64, unsigned);
extern unsigned DAT_142e0f0b4;
struct ArchiveFile {
  char fileState[0x180];
  size_t position, length;
  char entryState[0x20];
  Archive *archive;
  size_t entryStart;
  size_t ReadFromArchive(void *, size_t, __int64);
};

// src: Fallout 3 and New Vegas ArchiveFile
size_t ArchiveFile::ReadFromArchive(void *buffer, size_t count,
                                    __int64 offset) {
  size_t additional = 0, bytesRead = 0;
  size_t pos = entryStart + position + offset;
  if (archive)
    EnterCriticalSection(archive->lock);
  size_t current = archive->truePosition;
  __int64 start = current - archive->buffered;
  if (start <= (__int64)pos && current > pos) {
    size_t index = pos - start;
    additional = archive->buffered - index;
    if (additional > count)
      additional = count;
    char *data = FUN_141b407e0(archive);
    memcpy(buffer, data + index, additional);
    buffer = (char *)buffer + additional;
    if (count == additional) {
      if (archive)
        LeaveCriticalSection(archive->lock);
      return count;
    }
    count -= additional;
    pos += additional;
  }
  archive->cursor = 0;
  archive->buffered = 0;
  __int64 delta = pos - current;
  if (delta) {
    FUN_141b3e940(archive, delta, DAT_142e0f0b4);
    archive->position = pos;
  }
  if (position + count + offset > length)
    count = length - position - offset;
  Archive *input = archive;
  size_t actual;
  if (pos < input->length) {
    if (count < input->capacity) {
      actual = FUN_141b3ec10(input, FUN_141b407e0(input), input->capacity);
      archive->cursor = 0;
      archive->buffered = actual;
      bytesRead = actual < count ? actual : count;
      memcpy(buffer, FUN_141b407e0(archive), bytesRead);
    } else {
      bytesRead = actual = FUN_141b3ec10(input, buffer, count);
    }
  } else
    actual = 0;
  archive->position = pos + actual;
  if (archive)
    LeaveCriticalSection(archive->lock);
  return additional + bytesRead;
}
}   // namespace f4m_141b5ec30

// @f4 0x141b5ee60
namespace f4m_141b5ee60 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

// src: reasoned layout from this function: a stream (position override at +0x60, -1 when unused; position at
// +0x180; its lock at +0x210); slot 7 seeks, slot 13 reads
class ArchiveStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07(int64_t position, uint32_t origin);
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual size_t v13(void* buffer, size_t size);

    uint8_t unk008[0x58];
    int32_t positionOverride;   // 60
    uint8_t unk064[0x11c];
    int64_t position;           // 180
    size_t readSize;            // 188
    uint8_t unk190[0x20];
    ArchiveStream* source;      // 1B0 (the archive the file lives in)
    int64_t offset;             // 1B8 (the file's offset in the archive)
    uint8_t unk1C0[0x50];
    uint8_t lock[0x28];         // 210 (a CRITICAL_SECTION)
};

// src: reasoned (a stream's current position: the override when set, else the tracked one)
inline int64_t ArchiveStreamPosition(const ArchiveStream* stream) throw()
{
    return stream->positionOverride != -1 ? stream->positionOverride : stream->position;
}

// src: RTTI (slot 13 of ArchiveFile's vtable); the function's name is not known. Under the archive's lock, seeks the
// archive to this file's position when it is elsewhere, reads the file's read size into the buffer and advances the
// position. Returns the bytes read.
size_t FUN_141b5ee60(ArchiveStream* file, void* buffer)
{
    if (file->source) {
        EnterCriticalSection(file->source->lock);
    }
    int64_t position = ArchiveStreamPosition(file) + file->offset;
    if (ArchiveStreamPosition(file->source) != position) {
        file->source->v07(position, 0);
    }
    size_t read = file->source->v13(buffer, file->readSize);
    file->position += read;
    if (file->source) {
        LeaveCriticalSection(file->source->lock);
    }
    return read;
}
}   // namespace f4m_141b5ee60

// @f4 0x141b5ef20
namespace f4m_141b5ef20 {
// Windows critical section (src: Windows SDK) - opaque pointer
struct RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void EnterCriticalSection(RTL_CRITICAL_SECTION* lpSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(RTL_CRITICAL_SECTION* lpSection);

// NiPointer<T>: smart pointer wrapper (src: reasoned)
template <typename T>
struct NiPointer {
    T* m_pObject;
};

// Archive forward declaration (src: PDB 1.10.155)
struct Archive;

// BSStringT forward declaration (src: reasoned)
template <typename T, int N, typename AllocPolicy>
struct BSStringT;

// ArchiveFile class (src: PDB 1.10.155)
// Offsets from disassembly: iAuxTrueFilePos=0x60, uiTrueFilePos=0x180,
// uiFileSize=0x188, spArchive=0x1b0, iArchiveOffset=0x1b8
struct ArchiveFile {
    char pad0[0x60];
    int32_t iAuxTrueFilePos; // offset 0x60
    char pad64[0x180 - 0x64];
    uint64_t uiTrueFilePos; // offset 0x180
    uint64_t uiFileSize; // offset 0x188
    char pad190[0x1b0 - 0x190];
    NiPointer<Archive> spArchive; // offset 0x1b0
    int64_t iArchiveOffset; // offset 0x1b8
};

// Archive vtable (src: reasoned from disassembly)
struct ArchiveVtbl {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void* slot4;
    void* slot5;
    void* slot6;
    void (__fastcall* Seek)(Archive* pThis, int64_t a2, int a3); // slot 7 at offset 0x38
    void* slot8;
    void* slot9;
    void* slot10;
    void* slot11;
    uint64_t (__fastcall* ReadString)(Archive* pThis, BSStringT<char, -1, int>* arString, uint64_t auiMaxLength); // slot 12 at offset 0x60
};

// Archive minimal struct (src: PDB 1.10.155)
struct Archive {
    ArchiveVtbl* vtable;
    char pad8[0x58];
    int32_t iAuxTrueFilePos; // offset 0x60
    char pad64[0x180 - 0x64];
    uint64_t uiTrueFilePos; // offset 0x180
    char pad188[0x210 - 0x188];
    void* pCriticalSection; // offset 0x210 (RTL_CRITICAL_SECTION*, embedded address)
};

// ArchiveFile::ReadString  // src: PDB 1.10.155
uint64_t FUN_141b5ef20(ArchiveFile* pThis, BSStringT<char, -1, int>* arString, uint64_t auiMaxLength)
{
    Archive* pArchive = pThis->spArchive.m_pObject;
    if (pArchive != nullptr) {
        EnterCriticalSection((RTL_CRITICAL_SECTION*)((char*)pArchive + 0x210));
    }

    int32_t auxPos = pThis->iAuxTrueFilePos;
    int64_t pos = auxPos;
    if (auxPos == -1) {
        pos = pThis->uiTrueFilePos;
    }
    int64_t targetPos = pos + pThis->iArchiveOffset;

    Archive* pArchive2 = pThis->spArchive.m_pObject;
    int64_t archivePos = (int64_t)pArchive2->iAuxTrueFilePos;
    if ((int32_t)archivePos == -1) {
        archivePos = pArchive2->uiTrueFilePos;
    }

    if (archivePos != targetPos) {
        pArchive2->vtable->Seek(pArchive2, targetPos, 0);
    }

    Archive* pArchive3 = pThis->spArchive.m_pObject;
    uint64_t result = pArchive3->vtable->ReadString(pArchive3, arString, pThis->uiFileSize);

    pThis->uiTrueFilePos += result;

    Archive* pArchive4 = pThis->spArchive.m_pObject;
    if (pArchive4 != nullptr) {
        LeaveCriticalSection((RTL_CRITICAL_SECTION*)((char*)pArchive4 + 0x210));
    }

    return result;
}
}   // namespace f4m_141b5ef20

// @f4 0x141b5efe0
namespace f4m_141b5efe0 {
// A file inside an archive, read from a position within a known length.  src: RTTI
struct ArchiveFile
{
    uint8_t pad000[0x180];
    size_t position;  // 0x180
    size_t length;    // 0x188

    size_t FUN_141b5efe0(void* buffer, size_t size);
};

size_t FUN_141b69d80(ArchiveFile* file, void* buffer, size_t size);

// Reads up to size bytes, clamped to the end of the file, and advances the position.
size_t ArchiveFile::FUN_141b5efe0(void* buffer, size_t size)
{
    if (position + size > length)
    {
        if (position > length)
        {
            position = length;
            size = 0;
        }
        else
        {
            size = length - position;
        }
    }
    size_t read = FUN_141b69d80(this, buffer, size);
    position += read;
    return read;
}
}   // namespace f4m_141b5efe0
