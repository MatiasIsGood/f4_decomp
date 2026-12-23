// src/f4staging/f4blk_140130000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "CHUNK_ID.h"

// @f4 0x140131110
namespace f4m_140131110 {
// Form-type ids stored in the game image (formEnumString entries).  // src: PDB 1.10.155
extern unsigned DAT_1436d6810;
extern unsigned DAT_1436d7038;
extern const unsigned DAT_142e0f0b0;  // seek origin  // src: reasoned

extern "C" {
__declspec(dllimport) unsigned long GetLastError(void);
__declspec(dllimport) unsigned long FormatMessageA(unsigned long, const char *, unsigned long, unsigned long, void *, unsigned long, void *);
__declspec(dllimport) void *LocalFree(void *);
}

// NiFile/BSFile virtual order  // src: PDB 1.10.155
class BSFile
{
public:
    virtual ~BSFile();
    virtual operator bool() const;
    virtual void Seek(__int64 a_numBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void *a_info);
    virtual unsigned __int64 DoRead(void *a_buffer, unsigned __int64 a_bytes);
    virtual unsigned __int64 DoWrite(const void *a_buffer, unsigned __int64 a_bytes);
    virtual void Seek_2(__int64 a_offset, int a_origin);
    virtual unsigned __int64 GetFileSize();

    char pad_08[0x178];
    unsigned __int64 uiTrueFilePos;  // +0x180  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned __int16 sFormVersion;
    unsigned __int16 sVCVersion;
};

// src: PDB 1.10.155
struct TESFile
{
    char pad_00[0x50];
    BSFile *m_pFile;                 // +0x50
    char pad_58[0x244];
    FORM m_currentform;              // +0x29c
    int m_currentchunkID;            // +0x2b4
    unsigned int m_actualChunkSize;  // +0x2b8
    unsigned int m_filesize;         // +0x2bc
    unsigned int m_fileoffset;       // +0x2c0
    unsigned int m_formoffset;       // +0x2c4
    unsigned int m_chunkoffset;      // +0x2c8
};

bool __fastcall FUN_140132740(TESFile *tesFile);  // TESFile::ReadFormHeader  // src: PDB 1.10.155
void __fastcall FUN_140132830(TESFile *tesFile);  // TESFile::ReadChunkHeader  // src: PDB 1.10.155

// TESFile::GetNextForm  // src: PDB 1.10.155
bool __fastcall FUN_140131110(TESFile *tesFile)
{
    if (tesFile->m_currentform.form == DAT_1436d6810 || tesFile->m_currentform.form == DAT_1436d7038)
        tesFile->m_fileoffset += 0x18;
    else
        tesFile->m_fileoffset += tesFile->m_currentform.length + 0x18;

    if (tesFile->m_fileoffset >= tesFile->m_filesize)
    {
        memset(&tesFile->m_currentform, 0, sizeof(tesFile->m_currentform));
        return false;
    }

    BSFile *file = tesFile->m_pFile;
    if (file->uiTrueFilePos != tesFile->m_fileoffset)
    {
        file->Seek_2(tesFile->m_fileoffset, DAT_142e0f0b0);
        tesFile->m_fileoffset = (unsigned int)tesFile->m_pFile->uiTrueFilePos;
    }
    if (tesFile->m_fileoffset == 0xFFFFFFFF)
    {
        char *lpMsgBuf;
        FormatMessageA(0x1300, nullptr, GetLastError(), 0x400, &lpMsgBuf, 0, nullptr);
        LocalFree(lpMsgBuf);
        return false;
    }
    tesFile->m_formoffset = 0;
    tesFile->m_chunkoffset = 0;
    memset(&tesFile->m_currentform, 0, sizeof(tesFile->m_currentform));
    if (tesFile->m_currentform.form == 0 && FUN_140132740(tesFile))
    {
        tesFile->m_currentchunkID = 0;
        tesFile->m_actualChunkSize = 0;
        FUN_140132830(tesFile);
    }
    return tesFile->m_currentform.form != 0;
}
}   // namespace f4m_140131110

// @f4 0x140131260
namespace f4m_140131260 {
extern bool FUN_140132740(void *object);
extern void FUN_140132830(void *object);

// src: reasoned preparation of an unresolved reference handle.
void PrepareMissingReferenceHandle(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  if (!*reinterpret_cast<const uint32_t *>(data + 0x29C) &&
      FUN_140132740(object)) {
    *reinterpret_cast<uint32_t *>(data + 0x2B4) = 0;
    *reinterpret_cast<uint32_t *>(data + 0x2B8) = 0;
    FUN_140132830(object);
  }
}
}   // namespace f4m_140131260

// @f4 0x1401312a0
namespace f4m_1401312a0 {
extern bool FUN_140132740(void *object);
extern void FUN_140132830(void *object);
extern void *FUN_1401537f0(uint32_t handle);

// src: reasoned lazy resolution of a stored reference handle.
void *ResolvePreparedReferenceHandle(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  if (!*reinterpret_cast<const uint32_t *>(data + 0x29C)) {
    if (!FUN_140132740(object))
      return 0;
    *reinterpret_cast<uint32_t *>(data + 0x2B4) = 0;
    *reinterpret_cast<uint32_t *>(data + 0x2B8) = 0;
    FUN_140132830(object);
  }
  return FUN_1401537f0(*reinterpret_cast<const uint32_t *>(data + 0x29C));
}
}   // namespace f4m_1401312a0

// @f4 0x140131310
namespace f4m_140131310 {
// Returns the sum of two counters plus a fixed offset. // src: reasoned name

int SumCounters(void* self)
{
    return *(int*)((char*)self + 0x2c0) + 0x18 + *(int*)((char*)self + 0x2c4);
}
}   // namespace f4m_140131310

// @f4 0x140131330
namespace f4m_140131330 {
// Moves a plugin file to a record at the given offset. The file is opened first when it is not; a decompressed record
// buffer is dropped. An offset at or past the file's end clears the current record and fails; otherwise the file
// seeks there and takes its true position back. A failed seek formats the system's error text, frees it and fails;
// a good one resets the record position and reads the record there.
// Written after the matched Skyrim SE source of the counterpart function (skyrim_decomp, CC0), found through the
// call graph.


// Win32 imports, declared as windows.h declares them.
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long flags, const void* source,
    unsigned long messageId, unsigned long languageId, char* buffer, unsigned long size, va_list* arguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* memory);

// Private stand-ins until include/ has the types.

extern const int DAT_142e0f0b0;  // NiFile::ms_iSeekSet (src: PDB 1.10.155)

// src: CommonLibF4 TESForms.h
enum ENUM_FORM_ID
{
    kNONE = 0
};

ENUM_FORM_ID FUN_1401537f0(uint32_t formString);  // TESForm::GetFormTypeFromFormString (src: PDB 1.10.155)

// src: RTTI (NiFile); slots 01-06 named by their offset, Seek (07) and the open modes from the PDB 1.10.155
class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READWRITE = 3
    };

    virtual ~NiFile();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void Seek(int64_t offset, int origin);
};

// src: RTTI (BSFile); the members and QTrueFilePos from the PDB 1.10.155
class BSFile : public NiFile
{
public:
    uint64_t QTrueFilePos() const
    {
        return iAuxTrueFilePos != -1 ? iAuxTrueFilePos : uiTrueFilePos;
    }

    uint8_t unknown008[0x58];
    int32_t iAuxTrueFilePos;  // 060
    uint8_t unknown064[0x11C];
    uint64_t uiTrueFilePos;   // 180
};

// src: CommonLibF4 TESFile.h
struct FORM
{
    uint32_t form;            // 00
    uint32_t length;          // 04
    uint32_t flags;           // 08
    uint32_t formID;          // 0C
    uint32_t versionControl;  // 10
    uint16_t formVersion;     // 14
    uint16_t vcVersion;       // 16
};

// src: RTTI (TESFile); the members after CommonLibF4 TESFile.h
class TESFile
{
public:
    // src: PDB 1.10.155 (function names: IsOpen, GetTESForm)
    bool IsOpen() const
    {
        return file != 0;
    }

    ENUM_FORM_ID GetTESForm()
    {
        if (currentform.form == 0) {
            if (!FUN_140132740()) {
                return kNONE;
            }
            currentchunkID = 0;
            actualChunkSize = 0;
            FUN_140132830();
        }
        return FUN_1401537f0(currentform.form);
    }

    bool FUN_14012e4a0(const char* path, const char* name, NiFile::OpenMode mode, bool lock);  // TESFile::OpenTES (src: PDB 1.10.155)
    bool FUN_140132740();  // TESFile::ReadFormHeader (src: PDB 1.10.155)
    bool FUN_140132830();  // TESFile::ReadChunkHeader (src: PDB 1.10.155)

    bool SetOffset(uint32_t newOffset);

    uint8_t unknown000[0x50];
    BSFile* file;                         // 050
    uint8_t unknown058[0x18];
    char filename[260];                   // 070
    char path[260];                       // 174
    uint8_t unknown278[0x24];
    FORM currentform;                     // 29C
    int32_t currentchunkID;               // 2B4
    uint32_t actualChunkSize;             // 2B8
    uint32_t filesize;                    // 2BC
    uint32_t fileoffset;                  // 2C0
    uint32_t formoffset;                  // 2C4
    uint32_t chunkoffset;                 // 2C8
    uint8_t unknown2CC[0xCC];
    char* decompressedFormBuffer;         // 398
    uint32_t decompressedFormBufferSize;  // 3A0
};

// src: PDB 1.10.155 (function name)
bool TESFile::SetOffset(uint32_t newOffset)
{
    if (!IsOpen()) {
        FUN_14012e4a0(path, filename, NiFile::READ_ONLY, false);
    }
    if (decompressedFormBuffer) {
        decompressedFormBuffer = 0;
        decompressedFormBufferSize = 0;
    }
    fileoffset = newOffset;
    if (newOffset >= filesize) {
        memset(&currentform, 0, sizeof(currentform));
        return false;
    }
    file->Seek(newOffset, DAT_142e0f0b0);
    fileoffset = static_cast<uint32_t>(file->QTrueFilePos());
    if (fileoffset == 0xFFFFFFFF) {
        // FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, default language
        char* messageBuffer;
        FormatMessageA(0x1300, 0, GetLastError(), 0x400, reinterpret_cast<char*>(&messageBuffer), 0, 0);
        LocalFree(messageBuffer);
        return false;
    }
    formoffset = 0;
    chunkoffset = 0;
    memset(&currentform, 0, sizeof(currentform));
    GetTESForm();
    return true;
}
}   // namespace f4m_140131330

// @f4 0x1401314a0
namespace f4m_1401314a0 {
// addr: 0x1401314a0
// src: reasoned, names from PC_PDB_2019 0x1401314a0

extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(
    unsigned long dwFlags, const void* lpSource, unsigned long dwMessageId,
    unsigned long dwLanguageId, char* lpBuffer, unsigned long nSize, void* arguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

extern unsigned int DAT_1436d6810;
extern unsigned int DAT_142e0f0b0;

class BSFile_1401314a0 {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void Seek(unsigned long long offset, unsigned int origin) = 0;

    unsigned char pad0[0x58];
    int m_lockHandle;
    unsigned char pad1[0x11c];
    int m_mapHandle;

    int GetHandle() const { return m_lockHandle != -1 ? m_lockHandle : m_mapHandle; }
};

struct FormState_1401314a0 {
    unsigned int formID;
    unsigned int formOffset;
    unsigned int flags;
    unsigned char rest[12];
};

class TESFile_1401314a0;
bool FUN_140132830(TESFile_1401314a0* file);

class TESFile_1401314a0 {
public:
    unsigned char pad0[0x50];
    BSFile_1401314a0* m_pFile;
    unsigned char pad1[0x244];
    FormState_1401314a0 m_currentform;
    unsigned int m_currentchunkID;
    unsigned int m_actualChunkSize;
    unsigned char pad2[4];
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;

    bool FUN_1401314a0(unsigned int newoffset);
};

bool TESFile_1401314a0::FUN_1401314a0(unsigned int newoffset)
{
    if (m_currentform.formID != DAT_1436d6810 && (m_currentform.flags & 0x40000))
        return false;

    m_formoffset = newoffset - m_fileoffset - 0x18;
    if (m_formoffset >= m_currentform.formOffset) {
        m_currentchunkID = 0;
        m_actualChunkSize = 0;
        memset(&m_currentform, 0, sizeof(FormState_1401314a0));
        return false;
    }

    m_pFile->Seek(newoffset, DAT_142e0f0b0);
    if (m_pFile->GetHandle() == (unsigned int)-1) {
        char* lpMsgBuf;
        FormatMessageA(0x1300, 0, GetLastError(), 0x400,
                       reinterpret_cast<char*>(&lpMsgBuf), 0, 0);
        LocalFree(lpMsgBuf);
        return false;
    }

    m_chunkoffset = 0;
    m_currentchunkID = 0;
    m_actualChunkSize = 0;
    FUN_140132830(this);
    return true;
}
}   // namespace f4m_1401314a0

// @f4 0x1401315a0
namespace f4m_1401315a0 {
extern unsigned int DAT_142e0f0b0;

// Object reached through the handler pointer; only the virtual slot at offset 0x38 is used here.
struct VisitHandler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(unsigned long long id, unsigned int flags);
};

struct VisitState {
    char unk00[0x50];
    VisitHandler* handler;
    char unk58[0x244];
    unsigned int entryIndex;

    unsigned int FUN_1401315a0(unsigned int id);
};

bool FUN_140132740(VisitState* state);
unsigned int FUN_1401537f0(unsigned int index);

unsigned int VisitState::FUN_1401315a0(unsigned int id)
{
    this->handler->unk38(id, DAT_142e0f0b0);
    if (!FUN_140132740(this)) {
        return 0;
    }
    return FUN_1401537f0(this->entryIndex);
}
}   // namespace f4m_1401315a0

// @f4 0x1401315f0
namespace f4m_1401315f0 {
extern const int DAT_142e0f0b0;   // seek origin
class BSFile {
public:
    virtual ~BSFile();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned int auiBytes);   // 28
    virtual void v6();
    virtual void DoSeek(unsigned __int64 aiOffset, int aiWhence);              // 38
    unsigned __int64 Read(void* apBuffer, unsigned int auiBytes) {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }
    unsigned __int64 uiAbsoluteCurrentPos;   // 08
};
struct FORM {
    uint32_t form;       // 00
    uint32_t length;     // 04
    uint32_t flags;      // 08
    uint32_t formID;     // 0c
    uint32_t vc1;        // 10
    uint32_t vc2;        // 14
};
class TESFile {
public:
    unsigned int CopyCurrentFormToBuffer(void* apBuffer, unsigned int aiBufferSize);
protected:
    bool ReadFormHeader();
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSFile* m_pFile;           // 50
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    unsigned int m_currRefOffset;   // 298
    FORM m_currentform;        // 29c
    uint32_t m_currentchunkID; // 2b4
    unsigned int m_actualChunkSize;   // 2b8
    unsigned int m_filesize;   // 2bc
    unsigned int m_fileoffset; // 2c0
};

// src: PC_PDB_2019 0x1401315f0
unsigned int TESFile::CopyCurrentFormToBuffer(void* apBuffer, unsigned int aiBufferSize) {
    if (!apBuffer || !aiBufferSize)
        return 0;
    if (m_currentform.form == 0 && !ReadFormHeader())
        return 0;
    unsigned int uiSize = m_currentform.length + sizeof(FORM);
    if (uiSize > aiBufferSize)
        return 0;
    memcpy(apBuffer, &m_currentform, sizeof(FORM));
    m_pFile->DoSeek(static_cast<unsigned __int64>(m_fileoffset) + sizeof(FORM), DAT_142e0f0b0);
    unsigned __int64 uiRead = m_pFile->Read(static_cast<char*>(apBuffer) + sizeof(FORM), m_currentform.length);
    if (uiRead != m_currentform.length)
        uiSize = 0;
    return uiSize;
}
}   // namespace f4m_1401315f0

// @f4 0x1401316e0
namespace f4m_1401316e0 {
struct PluginFile;
bool FUN_140132830(PluginFile* file);

struct ChunkHeader
{
    uint32_t tag;
    uint32_t length;
};

struct PluginFile
{
    uint8_t fileState[0x2b4];
    ChunkHeader currentChunk;

    uint32_t FUN_1401316e0();
};

uint32_t PluginFile::FUN_1401316e0()
{
    if (currentChunk.tag == 0 && !FUN_140132830(this))
        return 0;

    return currentChunk.tag;
}
}   // namespace f4m_1401316e0

// @f4 0x140131730
namespace f4m_140131730 {
// Moves a plugin file to the next chunk of the current record: past the current chunk and its 6-byte header. At the
// end of the record (its length, or the decompressed buffer's size for a compressed record) the chunk is cleared and
// the answer is false; otherwise an uncompressed record seeks the file to the chunk, the chunk state is reset and the
// next chunk header is read.
// Written after the matched Skyrim SE source of the counterpart function (skyrim_decomp, CC0), found through the
// call graph.


// Private stand-ins until include/ has the types.

extern uint32_t DAT_1436d6810;
extern const int DAT_142e0f0b0;  // NiFile::ms_iSeekSet (src: PDB 1.10.155)

// src: RTTI (NiFile); slots 01-06 named by their offset, Seek (07) from the PDB 1.10.155
class NiFile
{
public:
    virtual ~NiFile();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void Seek(int64_t offset, int origin);
};

// src: RTTI (BSFile)
class BSFile : public NiFile
{
};

// src: CommonLibF4 TESFile.h
struct FORM
{
    uint32_t form;            // 00
    uint32_t length;          // 04
    uint32_t flags;           // 08
    uint32_t formID;          // 0C
    uint32_t versionControl;  // 10
    uint16_t formVersion;     // 14
    uint16_t vcVersion;       // 16
};

// src: RTTI (TESFile); the members after CommonLibF4 TESFile.h
class TESFile
{
public:
    // src: PDB 1.10.155 (function name)
    bool IsCurrentFormCompressed() const
    {
        return currentform.form != DAT_1436d6810 && (currentform.flags & 0x40000) != 0;
    }

    bool FUN_140132830();  // TESFile::ReadChunkHeader (src: PDB 1.10.155)

    bool NextChunk();

    uint8_t unknown000[0x50];
    BSFile* file;                         // 050
    uint8_t unknown058[0x244];
    FORM currentform;                     // 29C
    int32_t currentchunkID;               // 2B4
    uint32_t actualChunkSize;             // 2B8
    uint32_t filesize;                    // 2BC
    uint32_t fileoffset;                  // 2C0
    uint32_t formoffset;                  // 2C4
    uint32_t chunkoffset;                 // 2C8
    uint8_t unknown2CC[0xD4];
    uint32_t decompressedFormBufferSize;  // 3A0
};

// src: PDB 1.10.155 (function name)
bool TESFile::NextChunk()
{
    uint32_t limit = currentform.length;
    if (IsCurrentFormCompressed()) {
        limit = decompressedFormBufferSize;
    }
    formoffset += actualChunkSize + 6;
    if (formoffset >= limit) {
        currentchunkID = 0;
        actualChunkSize = 0;
        return false;
    }
    uint32_t position = fileoffset + formoffset + sizeof(FORM);
    if (!IsCurrentFormCompressed()) {
        file->Seek(position, DAT_142e0f0b0);
    }
    chunkoffset = 0;
    currentchunkID = 0;
    actualChunkSize = 0;
    FUN_140132830();
    return true;
}
}   // namespace f4m_140131730

// @f4 0x1401317f0
namespace f4m_1401317f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long flags, const void* source, unsigned long messageId, unsigned long languageId,
                                                                       char* buffer, unsigned long size, va_list* arguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* memory);

extern uint32_t DAT_1436d6810;
extern uint32_t DAT_142e0f0b0;

enum CHUNK_ID
{
};

class TESForm
{
public:
    static void ChunkIDToString(CHUNK_ID id, char* buffer, uint32_t bufferSize);
};

class BSFile
{
public:
    virtual ~BSFile();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual uint64_t DoRead(void* buffer, uint64_t size);
    virtual void VirtualFunction06();
    virtual void DoSeek(uint32_t offset, uint32_t whence);

    uint64_t Read(void* buffer, uint64_t size)
    {
        uint64_t bytesRead = DoRead(buffer, size);
        position += bytesRead;
        return bytesRead;
    }

    uint64_t position;  // 08
};

class TESFile
{
public:
    bool GetChunkData(void* chunkData, uint32_t maxSize);

protected:
    char* GetDecompressedBuffer();
    void DecompressCurrentForm();

public:
    char pad000[0x50];
    BSFile* file;  // 50
    char pad058[0x29C - 0x58];
    uint32_t currentFormType;  // 29C
    char pad2A0[0x2A4 - 0x2A0];
    uint32_t currentFormFlags;  // 2A4
    char pad2A8[0x2B4 - 0x2A8];
    uint32_t currentChunkID;    // 2B4
    uint32_t actualChunkSize;   // 2B8
    char pad2BC[0x2C0 - 0x2BC];
    uint32_t currentFormOffset;   // 2C0
    uint32_t currentChunkOffset;  // 2C4
    uint32_t actualChunkRead;     // 2C8
    char pad2CC[0x398 - 0x2CC];
    char* decompressedFormBuffer;  // 398
};

// src: PC_PDB_2019 0x1401317f0
bool TESFile::GetChunkData(void* chunkData, uint32_t maxSize)
{
    if (actualChunkSize == 0) {
        return true;
    }

    bool compressed;
    if (currentFormType != DAT_1436d6810 && (currentFormFlags & 0x40000)) {
        compressed = true;
    } else {
        compressed = false;
    }

    if (actualChunkRead > 0) {
        if (!compressed) {
            file->DoSeek(currentChunkOffset + 0x1E + currentFormOffset, DAT_142e0f0b0);
        }
        actualChunkRead = 0;
    }

    if (maxSize && actualChunkSize > maxSize) {
        uint32_t readSize = maxSize - 1;
        static_cast<char*>(chunkData)[readSize] = 0;
        if (!compressed) {
            actualChunkRead = static_cast<uint32_t>(file->Read(chunkData, readSize));
            if (actualChunkRead != readSize) {
                char* message;
                FormatMessageA(0x1300, nullptr, GetLastError(), 0x400, reinterpret_cast<char*>(&message), 0, nullptr);
                LocalFree(message);
                return false;
            }
        } else {
            uint32_t offset = currentChunkOffset + 6;
            const char* source = GetDecompressedBuffer() + offset;
            memcpy(chunkData, source, readSize);
            actualChunkRead = readSize;
        }
        char chunkName[5];
        TESForm::ChunkIDToString(static_cast<CHUNK_ID>(currentChunkID), chunkName, 5);
    } else if (!compressed) {
        actualChunkRead = static_cast<uint32_t>(file->Read(chunkData, actualChunkSize));
        if (actualChunkRead != actualChunkSize) {
            char* message;
            FormatMessageA(0x1300, nullptr, GetLastError(), 0x400, reinterpret_cast<char*>(&message), 0, nullptr);
            LocalFree(message);
            return false;
        }
    } else {
        uint32_t offset = currentChunkOffset + 6;
        if (!decompressedFormBuffer) {
            DecompressCurrentForm();
        }
        memcpy(chunkData, decompressedFormBuffer + offset, actualChunkSize);
        actualChunkRead = actualChunkSize;
        if (actualChunkRead < maxSize) {
            memset(static_cast<char*>(chunkData) + actualChunkRead, 0, maxSize - actualChunkRead);
        }
    }
    return true;
}
}   // namespace f4m_1401317f0

// @f4 0x140131a50
namespace f4m_140131a50 {
void FUN_1401317f0(void*, void*, int);

void FUN_140131a50(void* apArg1, void* apArg2)
{
    FUN_1401317f0(apArg1, apArg2, 0);
}
}   // namespace f4m_140131a50

// @f4 0x140131ae0
namespace f4m_140131ae0 {
struct PathHolder
{
    void* vtable;
    void* unknown08;
    void* unknown10;
    void* unknown18;
    void* unknown20;
    void* unknown28;
    void* unknown30;
    void* unknown38;
    void* unknown40;
    void* unknown48;
    void* unknown50;
    void* unknown58;
    void* unknown60;
    void* unknown68;
    char path[0x104];

    bool FUN_140131ae0(const char* newPath);
};

// Copies the path into the fixed buffer; fails for null or too-long input.
bool PathHolder::FUN_140131ae0(const char* newPath)
{
    if (newPath && strlen(newPath) < sizeof(path))
    {
        strcpy_s(path, sizeof(path), newPath);
        return true;
    }
    return false;
}
}   // namespace f4m_140131ae0

// @f4 0x140131b30
namespace f4m_140131b30 {
// src: PDB 1.10.155
enum TES_RETURN_CODE : int
{
    TES_ERROR_NONE = 0,
    TES_ERROR_WRITE_FAILURE = 10,
};

struct TESForm; // src: PDB 1.10.155

// src: PDB 1.10.155
struct FILE_HEADER
{
    float fVersion;        // +0x00
    unsigned int iFormCount;   // +0x04
    unsigned int iNextFormID;  // +0x08
};

// NiFile/BSFile virtual order // src: PDB 1.10.155
class BSFile
{
public:
    virtual ~BSFile();
    virtual operator bool() const;
    virtual void Seek(__int64 a_numBytes);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(void *a_info);
    virtual size_t DoRead(void *a_buffer, size_t a_bytes);
    virtual size_t DoWrite(const void *a_buffer, size_t a_bytes);
    virtual void Seek_2(__int64 a_offset, int a_origin);
    virtual size_t GetFileSize();

    size_t m_uiAbsoluteCurrentPos;  // +0x08 // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct TESFile
{
    TES_RETURN_CODE m_lastError;   // +0x00
    char pad_04[0x4c];
    BSFile *m_pFile;               // +0x50
    char pad_58[0x2d0];
    FILE_HEADER fileHeaderInfo;    // +0x328
};

// Callees // src: PDB 1.10.155
void __fastcall FUN_140130bc0(TESFile *tesFile, TESForm *apForm, __int64 a3, bool a4); // TESFile::StartAndEndGroupsForForm
void __fastcall FUN_140154db0(TESForm *apForm); // TESForm::FreeFormBuffer

// Globals // src: PDB 1.10.155
extern void *DAT_1458d36d8;        // TESForm::pFormBuffer
extern unsigned int DAT_1458d36e0; // TESForm::iBufferSize
extern const int DAT_142e0f0b8;   // seek origin: end of file // src: reasoned

// FUN_140131b30 // src: PDB 1.10.155 TESFile::AddTESForm
TES_RETURN_CODE __fastcall FUN_140131b30(TESFile *tesFile, TESForm *apForm, __int64 a3, bool a4)
{
    FUN_140130bc0(tesFile, apForm, a3, a4);

    tesFile->m_pFile->Seek_2(0, DAT_142e0f0b8);

    TES_RETURN_CODE lastError;
    if (DAT_1458d36d8 != nullptr)
    {
        unsigned int bufferSize = DAT_1458d36e0;
        BSFile *file = tesFile->m_pFile;
        size_t written = file->DoWrite(DAT_1458d36d8, bufferSize);
        file->m_uiAbsoluteCurrentPos += written;
        if (written < bufferSize)
        {
            _errno();
            lastError = TES_ERROR_WRITE_FAILURE;
        }
        else
        {
            lastError = TES_ERROR_NONE;
        }
    }
    else
    {
        lastError = TES_ERROR_NONE;
    }
    tesFile->m_lastError = lastError;
    if (DAT_1458d36d8 != nullptr && DAT_1458d36e0 != 0)
    {
        ++tesFile->fileHeaderInfo.iFormCount;
    }
    FUN_140154db0(apForm);
    return lastError;
}
}   // namespace f4m_140131b30

// @f4 0x140131be0
namespace f4m_140131be0 {
// src: PC_PDB_2019 0x140131be0

enum TES_RETURN_CODE
{
    TES_RETURN_CODE_OK = 0,
    TES_RETURN_CODE_WRITE_ERROR = 10
};

struct FormTypeInfo
{
    uint32_t uiFormType4CC;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" FormTypeInfo DAT_1436d67e0[];
extern "C" uint32_t DAT_142e0f0b8;

class BSFile
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual uint64_t DoWrite(const void* apBuffer, uint64_t auiBytes) = 0;
    virtual void Seek(int64_t aiOffset, uint32_t aeOrigin) = 0;

    uint64_t Write(const void* apBuffer, uint64_t auiBytes)
    {
        uint64_t uiWritten = DoWrite(apBuffer, auiBytes);
        uiBytesWritten += uiWritten;
        return uiWritten;
    }

    int64_t Tell() const
    {
        int64_t iPos = iFilePos;
        if (static_cast<int32_t>(iPos) == -1)
            iPos = iFilePos64;
        return iPos;
    }

    uint64_t uiBytesWritten;
    uint8_t pad10[0x50];
    int32_t iFilePos;
    uint32_t unk64;
    uint8_t pad68[0x118];
    int64_t iFilePos64;
};

struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iFormID;
    uint32_t iVersionControl;
    uint32_t uiFormVersion;
};

class TESForm
{
public:
    uint8_t pad00[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESFile
{
public:
    void StartAndEndGroupsForForm(TESForm* apForm);
    TES_RETURN_CODE StartForm(TESForm* apForm);

    TES_RETURN_CODE WriteData(const void* apData, uint64_t auiSize)
    {
        if (apData)
        {
            uint64_t uiWritten = m_pFile->Write(apData, auiSize);
            if (uiWritten < auiSize)
            {
                (void)errno;
                m_lastError = TES_RETURN_CODE_WRITE_ERROR;
                return TES_RETURN_CODE_WRITE_ERROR;
            }
        }
        m_lastError = TES_RETURN_CODE_OK;
        return TES_RETURN_CODE_OK;
    }

    TES_RETURN_CODE m_lastError;
    uint8_t pad04[0x4c];
    BSFile* m_pFile;
    uint8_t pad58[0x274];
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
};

// src: PC_PDB_2019 0x140131be0
TES_RETURN_CODE TESFile::StartForm(TESForm* apForm)
{
    StartAndEndGroupsForForm(apForm);

    m_saveform.flags = apForm->iFormFlags & 0x10432be0;
    m_saveform.form = DAT_1436d67e0[apForm->cFormType].uiFormType4CC;
    m_saveform.iFormID = apForm->iFormID;
    m_saveform.uiFormVersion = 0x83;
    m_saveform.iVersionControl = 0;
    m_saveform.length = 0;

    m_pFile->Seek(0, DAT_142e0f0b8);
    m_saveformoffset = static_cast<uint32_t>(m_pFile->Tell());
    m_savechunkoffset = 0;

    return WriteData(&m_saveform, sizeof(FORM));
}
}   // namespace f4m_140131be0

// @f4 0x140131cd0
namespace f4m_140131cd0 {
struct TESFile;
struct TESForm;

bool FUN_140132740(TESFile* file);
void FUN_140132830(TESFile* file);
uint32_t FUN_1401537f0(uint32_t formTypeCode);
void FUN_140153710(TESForm* form, TESFile* file);

struct TESForm {  // src: RTTI
    virtual void vfunc00() = 0;
    virtual void vfunc01() = 0;
    virtual void vfunc02() = 0;
    virtual void vfunc03() = 0;
    virtual void vfunc04() = 0;
    virtual void vfunc05() = 0;
    virtual void vfunc06() = 0;
    virtual void vfunc07() = 0;
    virtual void vfunc08() = 0;
    virtual void vfunc09() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc11() = 0;
    virtual void vfunc12() = 0;
    virtual void vfunc13() = 0;
    virtual void vfunc14() = 0;
    virtual void vfunc15() = 0;
    virtual void vfunc16() = 0;
    virtual void vfunc17() = 0;
    virtual void vfunc18() = 0;
    virtual void vfunc19() = 0;
    virtual void vfunc20() = 0;
    virtual void vfunc21() = 0;
    virtual void vfunc22() = 0;
    virtual void vfunc23() = 0;
    virtual void vfunc24() = 0;
    virtual void vfunc25() = 0;
    virtual void vfunc26() = 0;
    virtual void vfunc27() = 0;
    virtual void vfunc28() = 0;
    virtual void vfunc29() = 0;
    virtual void vfunc30() = 0;
    virtual void vfunc31() = 0;
    virtual void vfunc32() = 0;
    virtual void vfunc33() = 0;
    virtual void vfunc34() = 0;
    virtual void vfunc35() = 0;
    virtual void vfunc36() = 0;
    virtual void vfunc37() = 0;
    virtual void vfunc38() = 0;
    virtual void vfunc39() = 0;
    virtual void vfunc40() = 0;
    virtual void vfunc41() = 0;
    virtual void vfunc42() = 0;
    virtual void vfunc43() = 0;
    virtual void vfunc44() = 0;
    virtual void vfunc45() = 0;
    virtual void vfunc46() = 0;
    virtual void vfunc47() = 0;
    virtual void vfunc48() = 0;
    virtual void vfunc49() = 0;
    virtual void vfunc50() = 0;
    virtual void vfunc51() = 0;
    virtual void vfunc52() = 0;
    virtual void vfunc53() = 0;
    virtual void vfunc54() = 0;
    virtual void vfunc55() = 0;
    virtual void vfunc56() = 0;
    virtual void vfunc57() = 0;
    virtual void vfunc58() = 0;
    virtual void vfunc59() = 0;
    virtual void vfunc60() = 0;
    virtual void vfunc61() = 0;
    virtual void vfunc62() = 0;
    virtual void vfunc63() = 0;
    virtual void vfunc64() = 0;
    virtual void SetFormID(uint32_t formID, bool generateID) = 0;

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

struct Block64 {  // src: reasoned
    uint64_t u0, u1, u2, u3, u4, u5, u6, u7;
};

struct TESFile {  // src: reasoned
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint32_t unk298;
    uint32_t headerFormType;
    uint32_t headerDataSize;
    uint32_t headerFlags;
    uint32_t headerFormID;
    uint32_t unk2ac;
    uint32_t unk2b0;
    uint32_t unk2b4;
    uint32_t unk2b8;

    uint32_t GetNextType() {
        if (headerFormType == 0) {
            if (!FUN_140132740(this)) {
                return 0;
            }
            unk2b4 = 0;
            unk2b8 = 0;
            FUN_140132830(this);
        }
        return FUN_1401537f0(headerFormType);
    }

    void FUN_140131cd0(TESForm* form);  // src: reasoned
};

void TESFile::FUN_140131cd0(TESForm* form) {
    form->formType = static_cast<uint8_t>(GetNextType());

    uint32_t keptFlags = form->formFlags & 0x604000;
    if ((static_cast<uint8_t>(form->formFlags >> 3) & 1) != 0 && (headerFlags & 0x20) != 0) {
        keptFlags |= 8;
    }
    form->formFlags = headerFlags | keptFlags;
    form->SetFormID(headerFormID, true);
    FUN_140153710(form, this);
}
}   // namespace f4m_140131cd0

// @f4 0x140131d70
namespace f4m_140131d70 {
// src: PC_PDB_2019 0x140131d70

enum TES_RETURN_CODE {
    TES_NO_ERROR = 0,
    TES_ERROR_WRITE = 10
};

struct CHUNK_HDR {
    CHUNK_ID eChunkID;
    uint16_t sSize;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual uint64_t DoWrite(const void* apvBuffer, uint32_t auiBytes);

    uint64_t Write(const void* apvBuffer, uint32_t auiBytes) {
        uint64_t uiWritten = DoWrite(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

class BSFile : public NiBinaryStream {
};

class TESBitArrayFile;
class TESObjectCELL;

struct FORM {
    uint32_t fields[6];
};

class TESFile {
public:
    TES_RETURN_CODE AddChunk(CHUNK_ID aChunkID, void* apData, unsigned int aiSize);

    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    uint64_t ThreadSafeFileMap[6];
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
};

TES_RETURN_CODE TESFile::AddChunk(CHUNK_ID aChunkID, void* apData, unsigned int aiSize) {
    TES_RETURN_CODE eErr = TES_NO_ERROR;
    CHUNK_HDR chunk;
    uint16_t sSize = static_cast<uint16_t>(aiSize);

    // Chunks > 0xFFFF bytes emit an 'XXXX' (0x58585858) 4-byte size prefix first.
    if (aiSize > 0xFFFF) {
        chunk.eChunkID = static_cast<CHUNK_ID>(0x58585858);
        chunk.sSize = 4;
        m_savechunkoffset += 10;
        if (m_pFile->Write(&chunk, 6) < 6) {
            int iErr = errno;
            m_lastError = TES_ERROR_WRITE;
            eErr = TES_ERROR_WRITE;
        } else {
            m_lastError = TES_NO_ERROR;
            eErr = TES_NO_ERROR;
        }
        if (eErr != TES_NO_ERROR) {
            return eErr;
        }
        if (m_pFile->Write(&aiSize, 4) < 4) {
            int iErr = errno;
            m_lastError = TES_ERROR_WRITE;
            eErr = TES_ERROR_WRITE;
        } else {
            m_lastError = TES_NO_ERROR;
            eErr = TES_NO_ERROR;
        }
        if (eErr != TES_NO_ERROR) {
            return eErr;
        }
        sSize = 0;
    }

    chunk.sSize = sSize;
    m_savechunkoffset += aiSize + 6;
    chunk.eChunkID = aChunkID;
    if (m_pFile->Write(&chunk, 6) < 6) {
        int iErr = errno;
        m_lastError = TES_ERROR_WRITE;
        eErr = TES_ERROR_WRITE;
    } else {
        m_lastError = TES_NO_ERROR;
        eErr = TES_NO_ERROR;
    }
    if (eErr != TES_NO_ERROR) {
        return eErr;
    }

    if (apData) {
        unsigned int uiWriteSize = aiSize;
        if (m_pFile->Write(apData, uiWriteSize) < uiWriteSize) {
            int iErr = errno;
            m_lastError = TES_ERROR_WRITE;
            eErr = TES_ERROR_WRITE;
        } else {
            m_lastError = TES_NO_ERROR;
            eErr = TES_NO_ERROR;
        }
    } else {
        m_lastError = TES_NO_ERROR;
        eErr = TES_NO_ERROR;
    }
    return eErr;
}
}   // namespace f4m_140131d70

// @f4 0x140131ea0
namespace f4m_140131ea0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_142e0f0b0;

uint64_t FUN_140131ea0(uint32_t *argument1)
{
  int64_t *value1;
  uint64_t value2;

  argument1[0xcb] = argument1[0xcb] + 1;
  argument1[0xb4] = argument1[0xba];
  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x14) + 0x38)))((uint64_t)(*(int64_t **)(argument1 + 0x14)), (uint64_t)(argument1[0xb9]), (uint64_t)(DAT_142e0f0b0));
  if (argument1 + 0xb3 != (uint32_t *)0x0) {
    value1 = *(int64_t **)(argument1 + 0x14);
    value2 = ((Callback3R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0xb3), (uint64_t)(0x18));
    value1[1] = value1[1] + value2;
    if (value2 < 0x18) {
      _errno();
      *argument1 = 10;
      return 10;
    }
  }
  *argument1 = 0;
  return 0;
}
}   // namespace f4m_140131ea0

// @f4 0x140131f50
namespace f4m_140131f50 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt334By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[205]) & 0x1;
}
}   // namespace f4m_140131f50

// @f4 0x140131f60
namespace f4m_140131f60 {
// FUN_140131f60: sets or clears flag 0x200 of the flags at +0x334.
// src: reasoned (name unknown)
struct Object_140131f60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint32_t unk330;  // 330
    uint32_t flags;  // 334

    void FUN_140131f60(bool a_set);
};

void Object_140131f60::FUN_140131f60(bool a_set)
{
    if (a_set) {
        flags |= 0x200;
    } else {
        flags &= ~0x200u;
    }
}
}   // namespace f4m_140131f60

// @f4 0x140131f80
namespace f4m_140131f80 {
// An object with packed flags at +0x334.  src: reasoned name
struct Flags {
    char unknown000[0x334];
    uint32_t bits;

    uint32_t FUN_140131f80() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::FUN_140131f80() const
{
    return (bits >> 9) & 1;
}
}   // namespace f4m_140131f80

// @f4 0x140131fa0
namespace f4m_140131fa0 {
extern "C" void FUN_140131fa0(const uint8_t* self, uint32_t* out)
{
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(out) + 3) = 0;
    uint32_t flags = *reinterpret_cast<const uint32_t*>(self + 0x334);
    flags >>= 9;
    uint8_t bit = static_cast<uint8_t>(flags);
    if ((bit & 1) != 0) {
        *out = (*out & 0xFFF) | 0xFE000000U;
        uint32_t value = *reinterpret_cast<const uint16_t*>(self + 0x372);
        *out |= value << 12;
    } else {
        uint32_t value = *reinterpret_cast<const uint8_t*>(self + 0x370);
        *out |= value << 24;
    }
}
}   // namespace f4m_140131fa0

// @f4 0x140131fe0
namespace f4m_140131fe0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x10;
    } else {
        fields[205] &= ~0x10;
    }
}
}   // namespace f4m_140131fe0
