// src/f4staging/f4blk_140d00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <string.h>

// @f4 0x140d0a090
namespace f4m_140d0a090 {
extern "C" void* FUN_142936d44(void* dst, const void* src, size_t size);
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" uint8_t* DAT_145a735c8;

struct Cls_140d0a090 {
    uint8_t unk00[8];
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_140d0a090(Cls_140d0a090* self, const void* src, uint32_t offset, uint32_t count)
{
    uint32_t total = offset + count;
    if (total > self->unk10) {
        FUN_140d0a110(self, total);
    }
    if (DAT_145a735c8[0x3c] == 0) {
        FUN_142936d44(static_cast<uint8_t*>(self->data) + count, src, offset);
    }
    if (total > self->unk14) {
        self->unk14 = total;
    }
}
}   // namespace f4m_140d0a090

// @f4 0x140d0a220
namespace f4m_140d0a220 {
struct BGSSaveLoadBuffer
{
    uint8_t* pBuffer;
};

class BGSSaveGameBuffer
{
public:
    void* vtable;
    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int aiNewSize);
    void ShiftBuffer(unsigned int aiPosition, int aiAmount);
};

struct BGSSaveGameFlagData
{
    unsigned char pad00[0x3c];
    unsigned char flag3c;
};

extern BGSSaveGameFlagData* DAT_145a735c8;

extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

// src: PC_PDB_2019 0x140d0a220
void BGSSaveGameBuffer::ShiftBuffer(unsigned int aiPosition, int aiAmount)
{
    int newBufferSize = static_cast<int>(iBufferPosition) + aiAmount;
    if (newBufferSize > 0)
    {
        ExpandBuffer(static_cast<unsigned int>(newBufferSize));
        if (DAT_145a735c8->flag3c == 0)
        {
            BGSSaveLoadBuffer block = Buffer;
            memmove_s(block.pBuffer + aiPosition + aiAmount, iBufferSize - aiPosition - aiAmount, block.pBuffer + aiPosition, iBufferPosition - aiPosition);
        }
        iBufferPosition = static_cast<unsigned int>(newBufferSize);
    }
}
}   // namespace f4m_140d0a220

// @f4 0x140d0a2a0
namespace f4m_140d0a2a0 {
// src: PC_PDB_2019 0x140d0a2a0
// Game/SaveGame/Buffers/BGSSaveGameBuffer.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// The heap block behind a save-game buffer; it frees the block when destroyed.
class BGSSaveLoadBuffer
{
public:
    static void Free(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    ~BGSSaveLoadBuffer()
    {
        Free(pBuffer);
        pBuffer = 0;
    }

    char* pBuffer;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer() {}

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// BGSSaveGameBuffer::`scalar deleting destructor'
void* FUN_140d0a2a0(BGSSaveGameBuffer* p, unsigned int uiFlags)
{
    p->BGSSaveGameBuffer::~BGSSaveGameBuffer();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140d0a2a0

// @f4 0x140d0a340
namespace f4m_140d0a340 {
class BGSSaveGameBuffer;

int FUN_140d0a340(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace f4m_140d0a340

// @f4 0x140d0a350
namespace f4m_140d0a350 {
class BGSSaveGameBuffer;

int FUN_140d0a350(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace f4m_140d0a350

// @f4 0x140d0a360
namespace f4m_140d0a360 {
class BGSSaveGameBuffer;

int FUN_140d0a360(const BGSSaveGameBuffer*)
{
    return 0;
}
}   // namespace f4m_140d0a360

// @f4 0x140d0a4a0
namespace f4m_140d0a4a0 {
extern "C" void FUN_141b58ea0(void* storage);

namespace BSStorageDefs
{
enum class ErrorCode : int;

class StreamBuffer
{
public:
    size_t GetSize() const { return position - begin; }
    unsigned char* GetBuffer() const { return begin; }
    void Reset() { position = begin; }

    size_t capacity;
    unsigned char* begin;
    unsigned char* position;
};
}

class BGSSaveLoadFile;

class SaveStorageWrapper
{
public:
    virtual ~SaveStorageWrapper();
    virtual int64_t Cancel();
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data);
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* const data);

protected:
    BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        if (!streamBuffer->GetSize()) {
            return BSStorageDefs::ErrorCode();
        }
        buffering = false;
        const BSStorageDefs::ErrorCode result = Write(streamBuffer->GetSize(), streamBuffer->GetBuffer());
        buffering = true;
        streamBuffer->Reset();
        return result;
    }

    unsigned int storageFlags;
    BSStorageDefs::StreamBuffer* streamBuffer;
    bool buffering;

private:
    BGSSaveLoadFile& file;
    unsigned int startPosition;
};

// src: PC_PDB_2019 0x140d0a4a0
SaveStorageWrapper::~SaveStorageWrapper()
{
    if (streamBuffer) {
        FlushStreamBuffer();
    }
    FUN_141b58ea0(this);
}
}   // namespace f4m_140d0a4a0

// @f4 0x140d0a500
namespace f4m_140d0a500 {
// SaveStorageWrapper virtual slot 1: reports failure by returning -1.
// src: RTTI

class SaveStorageWrapper
{
public:
    virtual void slot00();
    virtual long long Cancel();
};

long long SaveStorageWrapper::Cancel()
{
    return -1;
}
}   // namespace f4m_140d0a500

// @f4 0x140d0a510
namespace f4m_140d0a510 {
extern "C" uint32_t FUN_140cda4c0(void* self);

struct Obj_140d0a510 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19[7];
    void* unk20;
    uint32_t unk28;
};

struct Sub_140d0a510 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t FUN_140d0a510(Obj_140d0a510* self)
{
    uint64_t rdi = 0;
    if (self->unk18 != 0) {
        Sub_140d0a510* p = static_cast<Sub_140d0a510*>(self->unk10);
        if (p != nullptr) {
            rdi = p->unk10 - p->unk08;
        }
    }
    uint32_t v = FUN_140cda4c0(self->unk20);
    return static_cast<uint64_t>(v - self->unk28) + rdi;
}
}   // namespace f4m_140d0a510

// @f4 0x140d0a560
namespace f4m_140d0a560 {
class SaveStorageWrapper;

unsigned int FUN_140d0a560(const SaveStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a560

// @f4 0x140d0a570
namespace f4m_140d0a570 {
class SaveStorageWrapper;

unsigned int FUN_140d0a570(const SaveStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a570

// @f4 0x140d0a580
namespace f4m_140d0a580 {
namespace BSStorageDefs
{
enum ErrorCode // src: PDB 1.10.155
{
    NOTSUPPORTED = 2,
};

struct StreamBuffer // src: PDB 1.10.155
{
    unsigned __int64 Capacity;
    void* pBuffer; // MemoryManager::AutoScrapBuffer::pPtr
    unsigned char* pHead;
};
}

struct SaveStorageWrapper // src: PC_PDB_2019 0x140d0a580
{
    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    void* rFile;
    unsigned int uiStartingFilePosition;

    // src: PC_PDB_2019 0x140d0a580
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, unsigned char const* const aucBytes);
};

extern "C" int FUN_140466520(void* apStorage, unsigned __int64 auiNumBytes);
extern "C" unsigned __int64 FUN_140cda410(void* apFile, const unsigned char* apBytes, unsigned __int64 auiNumBytes);

BSStorageDefs::ErrorCode SaveStorageWrapper::Write(unsigned __int64 auiNumBytes, const unsigned char* const aucBytes)
{
    if (UseStreamBuffer && upStreamBuffer != nullptr)
    {
        BSStorageDefs::ErrorCode result = (BSStorageDefs::ErrorCode)FUN_140466520(this, auiNumBytes);
        if (result == 0)
        {
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
            memcpy_s(buffer->pHead, buffer->Capacity + (size_t)((unsigned char*)buffer->pBuffer - buffer->pHead),
                     aucBytes, auiNumBytes);
            buffer->pHead += auiNumBytes;
        }
        return result;
    }
    return (BSStorageDefs::ErrorCode)(FUN_140cda410(rFile, aucBytes, auiNumBytes) != auiNumBytes);
}
}   // namespace f4m_140d0a580

// @f4 0x140d0a620
namespace f4m_140d0a620 {
struct BGSSaveLoadFile;

extern uint8_t DAT_142d38ed8[];

uint32_t FUN_140cda4c0(BGSSaveLoadFile& file);

struct BSStorage
{
    uint8_t* vftable;
    uint32_t uiState;
    uint8_t padc[0x4];
    uint64_t uPosition;
    uint8_t bOpen;
};

struct LoadStorageWrapper
{
    BSStorage base;
    BGSSaveLoadFile* rFile;
    uint32_t uiStartingFilePosition;
};

LoadStorageWrapper* FUN_140d0a620(LoadStorageWrapper* thisObj, BGSSaveLoadFile& arFile)
{
    thisObj->base.uiState = 0;
    (&thisObj->base.uPosition)[0] = 0;
    thisObj->base.bOpen = (uint8_t)0;
    uint8_t* vftable = DAT_142d38ed8;
    thisObj->rFile = &arFile;
    thisObj->base.vftable = vftable;
    thisObj->uiStartingFilePosition = FUN_140cda4c0(arFile);
    return thisObj;
}
}   // namespace f4m_140d0a620

// @f4 0x140d0a660
namespace f4m_140d0a660 {
// LoadStorageWrapper virtual slot 1: reports failure by returning -1.
// src: RTTI

class LoadStorageWrapper
{
public:
    virtual void slot00();
    virtual long long Cancel();
};

long long LoadStorageWrapper::Cancel()
{
    return -1;
}
}   // namespace f4m_140d0a660

// @f4 0x140d0a670
namespace f4m_140d0a670 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	unsigned int u28;
};

unsigned int FUN_140cda4c0(unsigned __int64);

unsigned int FUN_140d0a670(Object* apThis)
{
	unsigned int r0 = FUN_140cda4c0(apThis->u20);
	return (unsigned int)r0 - apThis->u28;
}
}   // namespace f4m_140d0a670

// @f4 0x140d0a6a0
namespace f4m_140d0a6a0 {
class LoadStorageWrapper;

unsigned int FUN_140d0a6a0(const LoadStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a6a0

// @f4 0x140d0a6b0
namespace f4m_140d0a6b0 {
char* FUN_140cda3e0(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d0a6b0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    char* result2 = FUN_140cda3e0(value1, arg2, arg1);
    bool value3 = result2 != arg1;
    return value3;
}
}   // namespace f4m_140d0a6b0

// @f4 0x140d0a6f0
namespace f4m_140d0a6f0 {
class LoadStorageWrapper;

unsigned int FUN_140d0a6f0(const LoadStorageWrapper*)
{
    return 0x2u;
}
}   // namespace f4m_140d0a6f0

// @f4 0x140d0a700
namespace f4m_140d0a700 {
void* FUN_140d0a700(void* value)
{
    return value;
}
}   // namespace f4m_140d0a700

// @f4 0x140d0a710
namespace f4m_140d0a710 {
void* FUN_140d0a710(void* value)
{
    return value;
}
}   // namespace f4m_140d0a710

// @f4 0x140d0a720
namespace f4m_140d0a720 {
void* FUN_140d0a720(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140d0a720

// @f4 0x140d0a730
namespace f4m_140d0a730 {
void FUN_141b0ecc0(uint64_t, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d0a730(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg0) = arg1;
    uint64_t value1 = reinterpret_cast<uint64_t>(arg0) + 8;
    FUN_141b0ecc0(value1, arg1, 8);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value3;
    return arg0;
}
}   // namespace f4m_140d0a730

// @f4 0x140d0a770
namespace f4m_140d0a770 {
void FUN_140d0a8c0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d0a770(char* arg0, char* arg1)
{
    if (arg0 != arg1) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(arg1) = 0;
        FUN_140d0a8c0(arg0, value1);
    }
    return arg0;
}
}   // namespace f4m_140d0a770

// @f4 0x140d0a7a0
namespace f4m_140d0a7a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b58ea0(void*, int);

void* FUN_140d0a7a0(void* apArg1, int apArg2)
{
    FUN_141b58ea0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d0a7a0

// @f4 0x140d0a800
namespace f4m_140d0a800 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140d0a800 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d38ea0[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t* DAT_142d38ec8;
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b58ea0(uint8_t*);

struct Vol140d0a800_10_uint64_t
{
    uint8_t pad0[0x10];
    uint64_t volatile f;
};

uint64_t FUN_140d0a800(uint8_t* a0, uint32_t a1)
{
    uint64_t v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    t0 = *(uint64_t*)(a0 + 0x10);
    *(uint64_t*)(a0) = (uint64_t)DAT_142d38ea0;
    if ((t0 != (uint64_t)0)) {
        t1 = ((Vol140d0a800_10_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
        if ((t1 != *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8))) {
            *(uint8_t*)(a0 + 0x18) = (uint8_t)0x0;
            ((void (*)(uint8_t*, uint64_t, uint64_t))DAT_142d38ec8)(a0, (((Vol140d0a800_10_uint64_t*)((uint8_t*)(uint8_t*)t0))->f - *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8)), *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8));
            t2 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)(a0 + 0x18) = (uint8_t)0x1;
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8);
            *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10) = t3;
            v0 = t3;
        } else {
            v0 = t1;
        }
        v1 = (uint8_t*)v0;
    } else {
        v1 = DAT_142d38ea0;
    }
    FUN_141b58ea0(a0);
    if (((uint8_t)((uint8_t)a1 & (uint8_t)0x1) != (uint8_t)0x0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, a0, false);
    }
    return (uint64_t)a0;
}
}   // namespace f4m_140d0a800

// @f4 0x140d0a8c0
namespace f4m_140d0a8c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b0ed40(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d0a8c0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (value1 != 0) {
            FUN_141b0ed40((value1 + 0x8));
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        *reinterpret_cast<char**>(arg0) = arg1;
    }
}
}   // namespace f4m_140d0a8c0

// @f4 0x140d0a930
namespace f4m_140d0a930 {
enum SIZE_TYPE {
    SIZE_TYPE_0 = 0
};

class BGSNumericIDIndex {
public:
    uint8_t data[3];
    BGSNumericIDIndex() {
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
    }
    void SetNumericID(uint32_t id);
};

#pragma pack(push, 1)
struct ChangeFormHeader {
    BGSNumericIDIndex id;
    uint32_t changeFlags;
    uint8_t type;
    uint8_t version;
    ChangeFormHeader() : changeFlags(0), type(0), version(0) {}
};
#pragma pack(pop)

class BGSSaveLoadFile {
public:
    uint64_t Write(const void* data, uint64_t size);
};

uint32_t LoadGameSizeFromBuffer(char* buf, uint32_t& outSize, SIZE_TYPE sizeType);
void SaveGameSizeToFile(BGSSaveLoadFile* file, uint32_t size, SIZE_TYPE sizeType);

struct FormBuffer {
    char* data;
};

struct ChangeFlags {
    uint32_t v;
};

void FUN_140d0a930(FormBuffer* self, BGSSaveLoadFile* file, uint32_t formID, ChangeFlags changeFlags) {
    char* buf = self->data;
    char* cur = buf + 2;
    ChangeFormHeader hdr;
    hdr.id.SetNumericID(formID);
    hdr.changeFlags = changeFlags.v;
    hdr.type = static_cast<uint8_t>(buf[0]);
    hdr.version = static_cast<uint8_t>(buf[1]);
    file->Write(&hdr, sizeof(hdr));
    SIZE_TYPE szType = static_cast<SIZE_TYPE>(hdr.type >> 6);
    uint32_t sz1 = 0;
    cur += LoadGameSizeFromBuffer(cur, sz1, szType);
    SaveGameSizeToFile(file, sz1, szType);
    uint32_t sz2 = 0;
    cur += LoadGameSizeFromBuffer(cur, sz2, szType);
    SaveGameSizeToFile(file, sz2, szType);
    if (sz1 != 0) {
        file->Write(cur, sz1);
    }
}
}   // namespace f4m_140d0a930

// @f4 0x140d0aa30
namespace f4m_140d0aa30 {
struct Object_140d0aa30;

struct Object2_140d0aa30 {
    uint8_t* data;                       
};

struct Object3_140d0aa30 {
    Object2_140d0aa30 Buffer;     
};

struct Header_140d0aa30 {
    uint8_t unk00;                       
    uint8_t unk00_hi;                    
    uint8_t unk02;                       
    uint8_t unk03[4];                    
    uint8_t unk07[2];                    
};

uint64_t FUN_140cda3e0(Object_140d0aa30* file, void* dest, uint64_t size);
uint32_t FUN_140cd9ef0(Object_140d0aa30* file, uint32_t& size, uint32_t sizeType);
void FUN_1406575d0(Object2_140d0aa30* buffer, uint32_t size);
void FUN_140cd9ed0(uint8_t* dest, uint32_t size, uint32_t sizeType);

// src: PC_PDB_2019 0x140d0aa30
void FUN_140d0aa30(Object3_140d0aa30* buffer, Object_140d0aa30* file)
{
    Header_140d0aa30 header;
    header.unk00 = 0;
    header.unk00_hi = 0;
    header.unk02 = 0;
    *(uint32_t*)&header.unk03 = 0;
    *(uint16_t*)&header.unk07 = 0;

    FUN_140cda3e0(file, &header, 9);
    uint32_t sizeType = header.unk07[0] >> 6;

    uint32_t uidataSize = 0;
    uint32_t uiuncompressedSize = 0;
    uint32_t width = FUN_140cd9ef0(file, uidataSize, sizeType);
    FUN_140cd9ef0(file, uiuncompressedSize, sizeType);

    FUN_1406575d0(&buffer->Buffer, uidataSize + 2 + width * 2);

    uint8_t* cursor = buffer->Buffer.data;
    cursor[1] = header.unk07[1];
    cursor[0] = header.unk07[0];
    cursor += 2;
    FUN_140cd9ed0(cursor, uidataSize, sizeType);
    cursor += width;
    FUN_140cd9ed0(cursor, uiuncompressedSize, sizeType);

    if (uidataSize)
        FUN_140cda3e0(file, cursor + width, uidataSize);
}
}   // namespace f4m_140d0aa30

// @f4 0x140d0ab10
namespace f4m_140d0ab10 {
uint32_t FUN_140cd9f80(const uint8_t* data, uint32_t* out, uint32_t width);
void FUN_140cff7a0(const uint8_t* src, uint32_t rawSize, void* dest, uint32_t size, bool flag);

uint32_t FUN_140d0ab10(const uint8_t** cursor, void* dest, uint32_t maxSize)
{
    const uint8_t* p = *cursor;
    uint32_t width = *p >> 6;
    p += 2;
    uint32_t rawSize = 0;
    p += FUN_140cd9f80(p, &rawSize, width);
    uint32_t packedSize = 0;
    p += FUN_140cd9f80(p, &packedSize, width);
    uint32_t size = packedSize ? packedSize : rawSize;
    if (maxSize < size)
        size = maxSize;
    if (packedSize == 0)
    {
        memcpy(dest, p, size);
        return size;
    }
    FUN_140cff7a0(p, rawSize, dest, size, true);
    return size;
}
}   // namespace f4m_140d0ab10

// @f4 0x140d0afb0
namespace f4m_140d0afb0 {
void FUN_140cd9f80(char*, uint32_t*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d0afb0(char* arg0)
{
    uint32_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 == 0) {
        return 0;
    }
    uint8_t value2 = *reinterpret_cast<uint8_t*>(value1);
    uint32_t value3 = value2 >> 6;
    out1 = 0x0;
    FUN_140cd9f80((value1 + 0x2), &out1, value3);
    uint32_t value5 = out1;
    return value5;
}
}   // namespace f4m_140d0afb0

// @f4 0x140d0aff0
namespace f4m_140d0aff0 {
// The reader: the packed-data pointer at +0x00.  src: reasoned name
struct Reader {
    uint8_t* m_pData;   // +0x00
};

// Reads one typed value at the pointer, returning the number of bytes used and
// writing the value through pOut.  src: reasoned name
extern "C" int32_t FUN_140cd9f80(const uint8_t* pData, int32_t* pOut, uint32_t uiType);

// Reads the pair of typed values and returns the second when set, else the
// first.  src: reasoned name
int32_t FUN_140d0aff0(Reader* pReader)
{
    uint8_t* pData = pReader->m_pData;
    if (pData == NULL)
        return 0;

    uint32_t uiType = *pData >> 6;
    uint8_t* pBase = pData + 2;

    int32_t iFirst = 0;
    uint32_t uiSize = (uint32_t)FUN_140cd9f80(pBase, &iFirst, uiType);

    int32_t iSecond = 0;
    FUN_140cd9f80(pBase + uiSize, &iSecond, uiType);

    return iSecond != 0 ? iSecond : iFirst;
}
}   // namespace f4m_140d0aff0
