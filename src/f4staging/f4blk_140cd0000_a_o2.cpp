// src/f4staging/f4blk_140cd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140cda040
namespace f4m_140cda040 {
// src: PC_PDB_2019 0x140cda040
unsigned int LoadVariableSizedValueFromBuffer(char* apBuffer, unsigned int& ariVariableValue)
{
    // src: Reasoned names for the decoded payload and the number of bytes it consumed.
    unsigned int bytesRead = 0;
    // Q14: The cursor advances past the tag before each case reads the complete encoded value.
    switch (*apBuffer++ & 3)
    {
    // Q14: The narrow payload is written in its stored width before zero extension.
    case 0:
    {
        bytesRead = sizeof(uint8_t);
        const uint8_t payload = static_cast<uint8_t>(static_cast<uint8_t>(*--apBuffer) >> 2);
        ariVariableValue = 0;
        memcpy(&ariVariableValue, &payload, sizeof(payload));
        ariVariableValue = static_cast<uint8_t>(ariVariableValue);
        break;
    }
    case 1:
    {
        bytesRead = sizeof(uint16_t);
        const uint16_t payload = static_cast<uint16_t>(*reinterpret_cast<const __unaligned uint16_t*>(--apBuffer) >> 2);
        ariVariableValue = 0;
        memcpy(&ariVariableValue, &payload, sizeof(payload));
        ariVariableValue = static_cast<uint16_t>(ariVariableValue);
        break;
    }
    case 2:
        ariVariableValue = *reinterpret_cast<const __unaligned uint32_t*>(--apBuffer) >> 2;
        bytesRead = sizeof(uint32_t);
        break;
    }

    return bytesRead;
}
}   // namespace f4m_140cda040

// @f4 0x140cda090
namespace f4m_140cda090 {
extern void FUN_140cda410(void* obj, const void* data, uint32_t len);

// src: reasoned from disassembly
void FUN_140cda090(void* obj, const char* str) {
    uint16_t len = (uint16_t)(str ? strlen(str) : 0);
    FUN_140cda410(obj, &len, 2);
    if (str) {
        FUN_140cda410(obj, str, len);
    }
}
}   // namespace f4m_140cda090

// @f4 0x140cda100
namespace f4m_140cda100 {
// src: symbol map (??4BSFixedString@@QEAAAEAV0@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct Reader_140cda100
{
    uint64_t FUN_140cda3e0(void* buffer, uint32_t size);
};

const void* FUN_140158810();
void FUN_141b41ed0(void* dst, const void* src);
void FUN_141b0ecc0(char** buffer, uint64_t size, uint32_t alignment);
void FUN_141b0ed40(char** buffer);

bool FUN_140cda100(Reader_140cda100* reader, BSFixedString* out)
{
    uint16_t length = 0;
    bool ok = reader->FUN_140cda3e0(&length, 2) == 2;
    if (ok)
    {
        if (length != 0)
        {
            uint64_t n = length;
            char* buffer;
            FUN_141b0ecc0(&buffer, n + 1, 8);
            char* data = buffer;
            bool read = reader->FUN_140cda3e0(data, (uint32_t)n) == n;
            if (read)
            {
                data[n] = 0;
                *out = data;
            }
            FUN_141b0ed40(&buffer);
            return read;
        }
        FUN_141b41ed0(out, FUN_140158810());
    }
    return ok;
}
}   // namespace f4m_140cda100

// @f4 0x140cda1d0
namespace f4m_140cda1d0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cda1d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cda1d0

// @f4 0x140cda2a0
namespace f4m_140cda2a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cda2a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cda2a0

// @f4 0x140cda2c0
namespace f4m_140cda2c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cda2c0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cda2c0

// @f4 0x140cda2f0
namespace f4m_140cda2f0 {
struct Manager_140cdaaa0 {
    uint8_t unk00[0x3c];
    uint8_t disabled;       // 3c
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

extern Manager_140cdaaa0* DAT_145a735c8;

struct Source_140cda2f0;
struct Object_140cda2f0;

struct Holder_140cda2f0 {
    uint8_t flag;                   // 00
    uint8_t unk01[0x107];
    Object_140cda2f0* object;       // 108
    uint64_t unk110;                // 110
};

Object_140cda2f0* FUN_141b54c50(void* memory, Source_140cda2f0* source, uint32_t flag, uint64_t extra, bool last);

Holder_140cda2f0* FUN_140cda2f0(Holder_140cda2f0* holder, Source_140cda2f0* source, bool flag, uint32_t extra)
{
    holder->object = 0;
    holder->unk110 = 0;
    holder->flag = 0;
    if (!DAT_145a735c8->disabled) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1b0, 0, false);
        holder->object = memory ? FUN_141b54c50(memory, source, flag != 0, extra, false) : 0;
    }
    return holder;
}
}   // namespace f4m_140cda2f0

// @f4 0x140cda3c0
namespace f4m_140cda3c0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cda3c0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
}
}   // namespace f4m_140cda3c0

// @f4 0x140cda3e0
namespace f4m_140cda3e0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cda3e0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[5](value1);
    *reinterpret_cast<uint64_t*>((value1 + 0x8)) += reinterpret_cast<uint64_t>(result3);
}
}   // namespace f4m_140cda3e0

// @f4 0x140cda410
namespace f4m_140cda410 {
// A file object whose concrete write routine sits at vtable slot 0x30 (BSFile::DoWrite).
struct BSFileVtbl {
    char pad[0x30];
    __int64(__fastcall* DoWrite)(void* apFile, const void* apBuffer, unsigned __int64 aiBytes);
};

struct BSFile {
    BSFileVtbl* vtable;             // 0x00
    __int64 m_uiAbsoluteCurrentPos; // 0x08

    __int64 DoWrite(const void* apBuffer, unsigned __int64 aiBytes) {
        return vtable->DoWrite(this, apBuffer, aiBytes);
    }
};

// src: PDB 1.10.155
struct BGSSaveLoadFile {
    char pSaveFileName[260];             // 0x000
    BSFile* pFile;                       // 0x108
    unsigned int iSimulatedFileSize;     // 0x110
    unsigned int iSimulatedFilePosition; // 0x114

    unsigned __int64 Write(const void* apBuffer, unsigned __int64 aiBytes);
};

// src: PDB 1.10.155 (the save/load manager behind pSaveLoadManager)
struct BGSSaveLoadManager {
    char pad[0x3C];
    bool bSimulatedMode;
};

extern BGSSaveLoadManager* DAT_145a735c8; // src: PDB 1.10.155

// src: PDB 1.10.155  BGSSaveLoadFile::Write
unsigned __int64 BGSSaveLoadFile::Write(const void* apBuffer, unsigned __int64 aiBytes) {
    if (DAT_145a735c8->bSimulatedMode) {
        unsigned int iSize = iSimulatedFileSize;
        unsigned int iPosition = iSimulatedFilePosition;
        unsigned int iRoom = iSize - iPosition;
        if (aiBytes > iRoom) {
            iSimulatedFileSize = iSimulatedFileSize - iRoom + (unsigned int)aiBytes;
        }
        unsigned int iNewPosition = iSimulatedFilePosition + (unsigned int)aiBytes;
        iSimulatedFilePosition = iNewPosition;
        return aiBytes;
    }

    BSFile* pFile = this->pFile;
    __int64 iWritten = pFile->DoWrite(apBuffer, aiBytes);
    pFile->m_uiAbsoluteCurrentPos += iWritten;
    return iWritten;
}
}   // namespace f4m_140cda410

// @f4 0x140cda490
namespace f4m_140cda490 {
extern char* DAT_145a735c8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140cda490(char* arg0)
{
    char* value1 = DAT_145a735c8;
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x3C));
    if (value2 != 0) {
        return true;
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x108));
    char* value4 = *reinterpret_cast<char**>(value3);
    return (*reinterpret_cast<bool (***)(char*, uint32_t, uint32_t)>(value3))[9](value3, 0, 0);
}
}   // namespace f4m_140cda490

// @f4 0x140cda4c0
namespace f4m_140cda4c0 {
extern uint64_t DAT_145a735c8;

uint64_t FUN_140cda4c0(uint64_t arg1)
{
    const uint64_t value1 = DAT_145a735c8;
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x3c);
    if (!(value2 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x114);
        return static_cast<uint64_t>(value3);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x108);
    const int32_t value4 = *reinterpret_cast<const int32_t*>(value3 + 0x60);
    if (!(static_cast<uint32_t>(static_cast<int64_t>(value4)) == 0xffffffffu)) {
        return static_cast<uint64_t>(static_cast<int64_t>(value4));
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x180);
    return value5;
}
}   // namespace f4m_140cda4c0

// @f4 0x140cda500
namespace f4m_140cda500 {
extern char* DAT_145a735c8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cda500(char* arg0)
{
    char* value1 = DAT_145a735c8;
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x3C));
    if (value2 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x110));
        return value5;
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x108));
    char* value4 = *reinterpret_cast<char**>(value3);
    return (*reinterpret_cast<uint32_t (***)(char*)>(value3))[8](value3);
}
}   // namespace f4m_140cda500

// @f4 0x140cda530
namespace f4m_140cda530 {
struct Type_145a735c8;
struct Object;
class Type2_108;

struct Type_145a735c8
{
	char pad00[0x3c];
	unsigned char u3c;
};

struct Object
{
	char pad00[0x108];
	Type2_108* p108;
	char pad110[0x4];
	unsigned int u114;
};

class Type2_108
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned __int64, unsigned int);
};

extern Type_145a735c8* DAT_145a735c8;
extern unsigned int DAT_142e0f0b0;

void FUN_140cda530(Object* apThis, unsigned int auiArg1)
{
	Type_145a735c8* v0 = DAT_145a735c8;
	if (DAT_145a735c8->u3c)
	{
	apThis->u114 = (unsigned int)auiArg1;
	return;
	}
	apThis->p108->V7((int)((unsigned int)auiArg1), DAT_142e0f0b0);
}
}   // namespace f4m_140cda530

// @f4 0x140cda570
namespace f4m_140cda570 {
struct Type_145a735c8;
struct Object;
class Type2_108;

struct Type_145a735c8
{
	char pad00[0x3c];
	unsigned char u3c;
};

struct Object
{
	char pad00[0x108];
	Type2_108* p108;
	char pad110[0x4];
	unsigned int u114;
};

class Type2_108
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned __int64, unsigned int);
};

extern Type_145a735c8* DAT_145a735c8;
extern unsigned int DAT_142e0f0b4;

void FUN_140cda570(Object* apThis, unsigned int auiArg1)
{
	Type_145a735c8* v0 = DAT_145a735c8;
	if (DAT_145a735c8->u3c)
	{
	apThis->u114 = apThis->u114 + (unsigned int)auiArg1;
	return;
	}
	apThis->p108->V7((int)((unsigned int)auiArg1), DAT_142e0f0b4);
}
}   // namespace f4m_140cda570

// @f4 0x140cda5b0
namespace f4m_140cda5b0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140cda5b0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value1 != 0) {
        return (value1 + 0x6C);
    }
    return "Unknown";
}
}   // namespace f4m_140cda5b0

// @f4 0x140cda5d0
namespace f4m_140cda5d0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_140cda5d0
{
    explicit ScopedMemoryContext_140cda5d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140cda5d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSFile;

class BGSSaveLoadFile
{
public:
    BGSSaveLoadFile(const char* apFileName, bool abWrite, unsigned int aiBufferSize) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    static BGSSaveLoadFile* CreateFileA(const char* apFileName, bool abWrite, unsigned int aiBufferSize);

    char pSaveFileName[260];
    BSFile* pFile;
    unsigned int iSimulatedFileSize;
    unsigned int iSimulatedFilePosition;
};

// src: PC_PDB_2019 0x140cda5d0
BGSSaveLoadFile* BGSSaveLoadFile::CreateFileA(const char* apFileName, bool abWrite, unsigned int aiBufferSize)
{
    ScopedMemoryContext_140cda5d0 context(0x58);
    return new BGSSaveLoadFile(apFileName, abWrite, aiBufferSize);
}
}   // namespace f4m_140cda5d0

// @f4 0x140cda690
namespace f4m_140cda690 {
// Copies a_source into a 260-character buffer (MAX_PATH) with the bounds-checked C runtime copy.
void FUN_140cda690(char* a_buffer, const char* a_source)
{
	strcpy_s(a_buffer, 260, a_source);
}
}   // namespace f4m_140cda690

// @f4 0x140cda6b0
namespace f4m_140cda6b0 {
// src: PC_PDB_2019 0x140cda6b0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);

uint64_t FUN_140cda6b0(uint8_t* a0, uint8_t* a1, uint32_t a2)
{
    uint64_t v0;
    uint8_t* r0;
    *(uint32_t*)((uint8_t*)(a0 + 0x34) + 4) = (uint32_t)0xffffffff; *(uint32_t*)(a0 + 0x34) = (uint32_t)0xffffffff;
    *(uint32_t*)(a0 + 0x60) = a2;
    *(uint64_t*)(a0 + 0x8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    ((uint64_t*)(a0 + 0x18))[0] = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x30) = 0;
    *(uint64_t*)(a0 + 0x3c) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x44) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x4c) = 0;
    *(uint16_t*)(a0 + 0x64) = (uint16_t)0x0;
    *(uint8_t*)(a0 + 0x66) = (uint8_t)0x0;
    *(uint64_t*)(a0 + 0x50) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x58) = (uint64_t)0;
    v0 = strlen((const char*)a1);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = FUN_141b0efd0(DAT_1438cc980, (v0 + (uint64_t)1), 0, false);
    *(uint64_t*)(a0) = (uint64_t)r0;
    strcpy_s((char*)r0, (v0 + (uint64_t)1), (const char*)a1);
    return (uint64_t)a0;
}
}   // namespace f4m_140cda6b0

// @f4 0x140cda780
namespace f4m_140cda780 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cda780(char* arg0)
{
    int value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value2, false);
    int value5 = DAT_1438cce00;
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value5 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value6, false);
    int value10 = DAT_1438cce00;
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value10 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value11, false);
    int value15 = DAT_1438cce00;
    char* value16 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value15 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value16, false);
    int value20 = DAT_1438cce00;
    char* value21 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value20 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value21, false);
    int value25 = DAT_1438cce00;
    char* value26 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value25 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(value26, false);
}
}   // namespace f4m_140cda780

// @f4 0x140cda8d0
namespace f4m_140cda8d0 {
struct BGSSaveLoadFileEntry;

class BGSSaveLoadManager
{
public:
    void RemoveSaveGame(BGSSaveLoadFileEntry* entry);
};

struct SaveFile_140cda8d0
{
    char pad00;
};

struct BGSSaveLoadFileEntry
{
    SaveFile_140cda8d0* file;           // 0x00
    char pad08[0x60 - 8];
    uint32_t id;                        // 0x60

    bool FUN_140cda8d0();
};

extern BGSSaveLoadManager* DAT_145a735c8;

bool FUN_140cefb30(SaveFile_140cda8d0* file);
bool FUN_140cefb70(SaveFile_140cda8d0* file);
bool FUN_140cefbf0(SaveFile_140cda8d0* file);
bool FUN_140cefbb0(SaveFile_140cda8d0* file);
bool FUN_140ced1d0(BGSSaveLoadManager* manager, SaveFile_140cda8d0* file, uint32_t id, uint32_t flags, bool flag);
void FUN_140cecf50(BGSSaveLoadManager* manager, SaveFile_140cda8d0* file, uint32_t id, uint32_t flags);

bool BGSSaveLoadFileEntry::FUN_140cda8d0()
{
    if (FUN_140cefb30(file) || FUN_140cefb70(file) || FUN_140cefbf0(file) || FUN_140cefbb0(file))
    {
        if (!FUN_140ced1d0(DAT_145a735c8, 0, id, 0, true))
            return false;
        FUN_140cecf50(DAT_145a735c8, file, id, 0);
    }
    else
    {
        if (!FUN_140ced1d0(DAT_145a735c8, file, id, 0, true))
            return false;
    }
    DAT_145a735c8->RemoveSaveGame(this);
    return true;
}
}   // namespace f4m_140cda8d0

// @f4 0x140cda990
namespace f4m_140cda990 {
void FUN_140ced6d0(char*, char*, uint32_t, uint32_t, uint8_t, uint8_t);
extern char* DAT_145a735c8;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cda990(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = DAT_145a735c8;
    FUN_140ced6d0(value3, value2, value1, 0, 0x1, 0x0);
}
}   // namespace f4m_140cda990

// @f4 0x140cda9c0
namespace f4m_140cda9c0 {
void FUN_140cecf50(char*, char*, uint32_t, uint32_t);
void FUN_140cef370(char*, char*);
extern char* DAT_145a735c8;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cda9c0(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = DAT_145a735c8;
    FUN_140cecf50(value3, value2, value1, 0);
    char* value5 = DAT_145a735c8;
    FUN_140cef370(value5, arg0);
}
}   // namespace f4m_140cda9c0

// @f4 0x140cdaa00
namespace f4m_140cdaa00 {
struct LazyObject {
    void* source;
    void* object;

    void FUN_140cdad80();
    void* FUN_140cdaa00();
};

// Returns the object, creating it first when it does not exist yet.
void* LazyObject::FUN_140cdaa00()
{
    if (!object) {
        FUN_140cdad80();
    }
    return object;
}
}   // namespace f4m_140cdaa00

// @f4 0x140cdaa30
namespace f4m_140cdaa30 {
struct LazyIndex {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    int index;
};

void FUN_140cdad80(LazyIndex* self);

// FUN_140cdaa30: returns the index, computing it on first use (-1 means not computed).  src: reasoned name (placeholder kept)
int FUN_140cdaa30(LazyIndex* self)
{
    if (self->index == -1)
        FUN_140cdad80(self);
    return self->index;
}
}   // namespace f4m_140cdaa30

// @f4 0x140cdaa60
namespace f4m_140cdaa60 {
// A game object whose cached data pointer is created on first access.
// src: reasoned from the lazy-init getter at 0x140cdaa60 and its initializer
// at 0x140cdad80 (which allocates through the global allocator).
struct CachedDataHolder {
    char pad[0x20];
    void* data;  // +0x20
};

void FUN_140cdad80(CachedDataHolder* self);

// Returns the cached data, creating it on first access.
void* CachedDataHolder_GetData(CachedDataHolder* self)
{
    if (!self->data)
        FUN_140cdad80(self);
    return self->data;
}
}   // namespace f4m_140cdaa60

// @f4 0x140cdaa90
namespace f4m_140cdaa90 {
struct UnkObject {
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
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    uint16_t unk64;
    uint8_t unk66;
};

unsigned int FUN_140cdaa90(UnkObject* self) {
    return self->unk66;
}
}   // namespace f4m_140cdaa90

// @f4 0x140cdaaa0
namespace f4m_140cdaaa0 {
struct Manager_140cdaaa0;
struct Entry_140cdaaa0;
struct Target_140cdaaa0;

struct Request_140cdaaa0 {
	void* unk00;
	uint8_t unk08[0x3c];
	uint32_t unk44;
	uint32_t unk48;
	uint32_t unk4c;
	uint8_t unk50[0x10];
	uint32_t unk60;
	uint8_t unk64;
};

extern Manager_140cdaaa0* DAT_145a735c8;

Entry_140cdaaa0* FUN_140cecc80(Manager_140cdaaa0* manager, void* source, uint32_t first, uint32_t second, uint32_t extra);
void FUN_140cdae20(Request_140cdaaa0* request, Entry_140cdaaa0* entry);
void FUN_140ce94c0(Target_140cdaaa0* target, Entry_140cdaaa0* entry, uint32_t a, uint32_t b, uint32_t c, uint32_t mode, uint32_t d);
void FUN_140cecd40(Manager_140cdaaa0* manager, Entry_140cdaaa0* entry, uint32_t flags);

void FUN_140cdaaa0(Request_140cdaaa0* request, uint32_t mode, Target_140cdaaa0* target, uint32_t last)
{
	uint32_t a, b, c;
	if (mode == 0) {
		a = request->unk4c;
		b = request->unk44;
		c = request->unk48;
	} else {
		c = b = a = 0;
	}
	Entry_140cdaaa0* entry = FUN_140cecc80(DAT_145a735c8, request->unk00, 0, 0, request->unk60);
	if (entry) {
		if (!request->unk64)
			FUN_140cdae20(request, entry);
		FUN_140ce94c0(target, entry, a, b, c, mode, last);
		FUN_140cecd40(DAT_145a735c8, entry, 0);
	}
}
}   // namespace f4m_140cdaaa0

// @f4 0x140cdab70
namespace f4m_140cdab70 {
struct Object;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
};

void FUN_140cdad80();

unsigned int FUN_140cdab70(Object* apThis, unsigned int auiArg1)
{
	FUN_140cdad80();
	if (!(unsigned int)auiArg1)
	{
	return apThis->u48;
	}
	return 0;
}
}   // namespace f4m_140cdab70

// @f4 0x140cdabb0
namespace f4m_140cdabb0 {
extern "C" void FUN_140cdad80(void* self);

struct FUN_140cdabb0_Struct {
    uint64_t unk00[11];
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" void FUN_140cdabb0(FUN_140cdabb0_Struct* self, uint64_t* out)
{
    if (self->unk5c == 0 && self->unk58 == 0) {
        FUN_140cdad80(self);
    }
    *out = *reinterpret_cast<uint64_t*>(&self->unk58);
}
}   // namespace f4m_140cdabb0

// @f4 0x140cdac00
namespace f4m_140cdac00 {
struct Manager_140cdaaa0;

extern Manager_140cdaaa0* DAT_145a735c8;

union Object_140cdac00 {
    uint64_t full;                 
    struct {
        uint32_t low;              
        uint32_t high;             
    } halves;
};

struct InputObject_140cdac00 {
    void* unk00;                   
    uint8_t unk08[0x48];           
    Object_140cdac00 cached;  
};

struct WorkBuffer_140cdac00 {
    uint8_t data[0x110];           
};

struct ParseResult_140cdac00 {
    uint32_t status;               
    uint32_t unk04;                
    uint64_t unk08;                
};

struct ExtractedValue_140cdac00 {
    uint64_t unk00;                
    uint64_t value;                
    uint64_t unk10;                
    uint64_t unk18;                
};

void FUN_140cecb70(void* manager, void* source, WorkBuffer_140cdac00* work, uint32_t flags);
void FUN_141b46f50(ParseResult_140cdac00* result, WorkBuffer_140cdac00* work, uint32_t a, uint32_t b, uint8_t c, uint64_t d, uint8_t e);
uint32_t FUN_141b47cf0(ParseResult_140cdac00* result, ExtractedValue_140cdac00* out);
void FUN_141b46fa0(ParseResult_140cdac00* result);

void FUN_140cdac00(InputObject_140cdac00* object)
{
    if (object->cached.halves.high != 0 || object->cached.halves.low != 0)
        return;

    ParseResult_140cdac00 result;
    ExtractedValue_140cdac00 extracted;
    WorkBuffer_140cdac00 work;

    FUN_140cecb70((*reinterpret_cast<void**>(&DAT_145a735c8)), object->unk00, &work, 0);
    FUN_141b46f50(&result, &work, 0, 0, 0, 0, 0);

    if ((result.status & 0x3fffffff) == 0)
    {
        uint32_t code = FUN_141b47cf0(&result, &extracted);
        result.status = (result.status & 0x80000000u) | code;
        if (code == 0)
            object->cached.full = extracted.value;
    }

    FUN_141b46fa0(&result);
}
}   // namespace f4m_140cdac00

// @f4 0x140cdacb0
namespace f4m_140cdacb0 {
// An object holding a pair of 32-bit values at +0x58/+0x5C (its earlier fields are not known here).
struct ValuePairHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	int m_first;   // 58
	int m_second;  // 5C

	void FUN_140cdacb0(int a_first, int a_second);
};

// Sets both values of the pair.
void ValuePairHolder::FUN_140cdacb0(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
}
}   // namespace f4m_140cdacb0

// @f4 0x140cdacc0
namespace f4m_140cdacc0 {
extern "C" void FUN_140cdad80(void* self);

extern "C" uint32_t FUN_140cdacc0(void* self)
{
    FUN_140cdad80(self);
    uint32_t a = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x44);
    FUN_140cdad80(self);
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x48);
    return (a * b) << 2;
}
}   // namespace f4m_140cdacc0

// @f4 0x140cdad10
namespace f4m_140cdad10 {
void FUN_140cefbb0(void*);

void FUN_140cdad10(void* apArg1)
{
    FUN_140cefbb0(*(void**)apArg1);
}
}   // namespace f4m_140cdad10

// @f4 0x140cdad20
namespace f4m_140cdad20 {
void FUN_140cefbf0(void*);

void FUN_140cdad20(void* apArg1)
{
    FUN_140cefbf0(*(void**)apArg1);
}
}   // namespace f4m_140cdad20

// @f4 0x140cdad30
namespace f4m_140cdad30 {
void FUN_140cefb70(void*);

void FUN_140cdad30(void* apArg1)
{
    FUN_140cefb70(*(void**)apArg1);
}
}   // namespace f4m_140cdad30

// @f4 0x140cdad40
namespace f4m_140cdad40 {
void FUN_140cefc30(void*);

void FUN_140cdad40(void* apArg1)
{
    FUN_140cefc30(*(void**)apArg1);
}
}   // namespace f4m_140cdad40

// @f4 0x140cdad50
namespace f4m_140cdad50 {
struct ResourceLoad
{
    bool Failed() const
    {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x65);
    }
};

void FUN_140cdad80(ResourceLoad* load);

bool FUN_140cdad50(ResourceLoad* load)
{
    if (load->Failed())
        return true;

    FUN_140cdad80(load);
    return load->Failed();
}
}   // namespace f4m_140cdad50

// @f4 0x140cdad80
namespace f4m_140cdad80 {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x58];
	unsigned int u60;
	unsigned char u64;
	unsigned char u65;
	unsigned char u66;
};

struct Result1
{
	char pad00[0x258];
	unsigned int u258;
};

extern unsigned __int64 DAT_145a735c8;
unsigned __int64 FUN_140cecc80(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int);
Result1* FUN_14292c110();
void FUN_140cdae20(Object*, unsigned __int64);
void FUN_140cecd40(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140cdad80(Object* apThis)
{
	if (!apThis->u64)
	{
	if (!apThis->u65)
	{
	unsigned __int64 r0 = FUN_140cecc80(DAT_145a735c8, apThis->u0, 0, 1, apThis->u60);
	if (!r0)
	{
	apThis->u65 = 1;
	return;
	}
	Result1* r1 = FUN_14292c110();
	if (!r1->u258)
	{
	FUN_140cdae20(apThis, r0);
	apThis->u66 = 0;
	}
	else
	{
	unsigned int v0 = r1->u258;
	if (v0 == 1)
	{
	apThis->u66 = (unsigned char)v0;
	}
	}
	FUN_140cecd40(DAT_145a735c8, r0, 0);
	}
	}
}
}   // namespace f4m_140cdad80

// @f4 0x140cdae20
namespace f4m_140cdae20 {
extern "C" void FUN_140ce9160(void* self, void* a);
extern "C" bool FUN_140cefcc0(void* self, void* a);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_145a735c8;
extern "C" void* DAT_1438cc980;
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t size, const char* src);

struct Cls_140cdae20 {
    void* unk00;
    uint8_t unk08[0x10];
    void* unk18;
    uint8_t unk20[0x44];
    uint8_t unk64;
};

extern "C" void FUN_140cdae20(Cls_140cdae20* self, void* a)
{
    FUN_140ce9160(a, self);
    char* ptr = static_cast<char*>(self->unk00);
    if (FUN_140cefcc0(DAT_145a735c8, ptr)) {
        void* rbx = self->unk18;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        int64_t len = -1;
        char* rax = static_cast<char*>(self->unk00);
        do {
            ++len;
        } while (rax[len] != 0);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(&DAT_1438cc980, (uint64_t)(len + 1), 0, false);
        self->unk18 = mem;
        strcpy_s(static_cast<char*>(mem), (size_t)(len + 1), static_cast<const char*>(self->unk00));
    }
    self->unk64 = 1;
}
}   // namespace f4m_140cdae20

// @f4 0x140cdaf00
namespace f4m_140cdaf00 {
void FUN_140cdad80(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cdaf00(char* arg0)
{
    FUN_140cdad80(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x48));
    return value2;
}
}   // namespace f4m_140cdaf00

// @f4 0x140cdaf20
namespace f4m_140cdaf20 {
void FUN_140cdad80(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cdaf20(char* arg0)
{
    FUN_140cdad80(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x44));
    return value2;
}
}   // namespace f4m_140cdaf20

// @f4 0x140cdaf60
namespace f4m_140cdaf60 {
extern uint8_t DAT_1436cdad4[];

#pragma pack(push, 4)
// A 0x30-byte slot (the same layout as the single-slot objects of this family).
struct Slot_140cdaf60
{
    void Init()
    {
        unk0C = 0;
        unk14 = 0;
        unk28 = 0;
        unk18 = DAT_1436cdad4;
    }

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
};
#pragma pack(pop)

struct Object_140cdaf60;
void FUN_140cdb160(Object_140cdaf60* object, int flags);

struct Object_140cdaf60
{
    Object_140cdaf60* FUN_140cdaf60(); // constructor

    Slot_140cdaf60 slots[2]; // 0x00
    uint32_t       unk60;    // 0x60
};

Object_140cdaf60* Object_140cdaf60::FUN_140cdaf60()
{
    slots[0].Init();
    slots[1].Init();
    unk60 = 0;
    FUN_140cdb160(this, 0);
    return this;
}
}   // namespace f4m_140cdaf60

// @f4 0x140cdafb0
namespace f4m_140cdafb0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x38.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x2f];
    Second second;

    void FUN_140cdafb0();
};

void FUN_140034fd0(Second* second);
void FUN_140034fd0(First* first);

// Tears the members down, last first.
void Owner::FUN_140cdafb0()
{
    FUN_140034fd0(&second);
    FUN_140034fd0(&first);
}
}   // namespace f4m_140cdafb0

// @f4 0x140cdafe0
namespace f4m_140cdafe0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* initState);
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Entry Entry;

    typedef void (*ClearVisitor)(const typename Traits::KeyType&, const typename Traits::ValueType&);

    void Clear(ClearVisitor visit, bool release)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = nullptr;
                }
                ++entry;
            }
            if (release) {
                Entry* releasedEntries = entries;
                MemoryManager::GetSingleton().Deallocate(releasedEntries, false);
                capacity = 0;
                entries = nullptr;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        nextFree = capacity;
    }

private:
    unsigned int precedingCapacity;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const Entry* endOfChain;
    unsigned char allocatorState[8];
    Entry* entries;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<
    unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> > FormIDTable;

class BGSSaveLoadFormIDMap {
public:
    void Clear();
    unsigned int AddFormID(unsigned int formID);

private:
    char precedingFormIDToIndex[8];
    FormIDTable formIDToIndex;
    char precedingIndexToFormID[8];
    FormIDTable indexToFormID;
    unsigned int nextIndex;
};

// src: PC_PDB_2019 0x140cdafe0
void BGSSaveLoadFormIDMap::Clear()
{
    formIDToIndex.Clear(FormIDTable::NoOpFunctor, true);
    indexToFormID.Clear(FormIDTable::NoOpFunctor, true);
    nextIndex = 0;
    AddFormID(0);
}
}   // namespace f4m_140cdafe0
