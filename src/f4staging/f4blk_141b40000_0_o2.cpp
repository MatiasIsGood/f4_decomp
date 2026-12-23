// src/f4staging/f4blk_141b40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b40050
namespace f4m_141b40050 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiSearchPath@@)
class NiSearchPath {
public:
    virtual ~NiSearchPath() {}
};

// src: RTTI (slot 0 of NiSearchPath's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiSearchPath* object, unsigned int flags)
{
    object->NiSearchPath::~NiSearchPath();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b40050

// @f4 0x141b40120
namespace f4m_141b40120 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_145b674d8;

struct TimingInfo
{
    uint32_t processorCount;   
    float frequency;           
};
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

void FUN_141b40120()
{
    if ((*reinterpret_cast<int*>(&DAT_1438cce00)) != 2)
        FUN_141b0f450(reinterpret_cast<uint64_t*>(DAT_1438cc980), reinterpret_cast<int*>(&DAT_1438cce00));

    TimingInfo* info = (TimingInfo*)FUN_141b0efd0(reinterpret_cast<uint64_t*>(DAT_1438cc980), 8, 0, 0);
    if (info)
    {
        SYSTEM_INFO sysInfo;
        GetSystemInfo(&sysInfo);
        info->processorCount = sysInfo.dwNumberOfProcessors;

        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        info->frequency = (float)frequency.QuadPart;

        DAT_145b674d8 = info;
    }
    else
    {
        DAT_145b674d8 = 0;
    }
}
}   // namespace f4m_141b40120

// @f4 0x141b401b0
namespace f4m_141b401b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145b674d8;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b401b0()
{
    void* value = DAT_145b674d8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value, 0);
}
}   // namespace f4m_141b401b0

// @f4 0x141b40200
namespace f4m_141b40200 {
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(void* info);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* frequency);

// src: reasoned; the SYSTEM_INFO block (processor count at +0x20)
struct SystemInfo_141b40200 {
    char unk00[0x20];
    unsigned int processors;  // 20
    char rest[0xc];
};

struct Platform_141b40200 {
    unsigned int processors;  // 00
    float frequency;          // 04
};

// src: Windows import (GetSystemInfo, QueryPerformanceFrequency); records the processor count and timer frequency. Name unknown.
Platform_141b40200* FUN_141b40200(Platform_141b40200* platform)
{
    SystemInfo_141b40200 info;
    GetSystemInfo(&info);
    platform->processors = info.processors;
    long long frequency;
    QueryPerformanceFrequency(&frequency);
    platform->frequency = (float)frequency;
    return platform;
}
}   // namespace f4m_141b40200

// @f4 0x141b40260
namespace f4m_141b40260 {
// NiMemStream constructor. src: RTTI (vtable ??_7NiMemStream@@6B@ and base ??_7NiBinaryStream@@6B@)

void FUN_141b3f180(void* p);

class NiBinaryStream {
public:
    NiBinaryStream(void* p) { FUN_141b3f180(p); }
};

class NiMemStream : public NiBinaryStream {
public:
    NiMemStream(void* buffer, uint64_t size);
    virtual ~NiMemStream() = 0;

    uint64_t reserved8;
    void* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    bool field30;
    bool field31;
};

NiMemStream::NiMemStream(void* buffer, uint64_t size) : NiBinaryStream((void*)this) {
    this->field10 = buffer;
    this->field18 = 0;
    this->field28 = size;
    this->field20 = size;
    this->field30 = true;
    this->field31 = false;
}
}   // namespace f4m_141b40260

// @f4 0x141b402c0
namespace f4m_141b402c0 {
uint64_t FUN_141b3f180();
uint64_t FUN_141b3d6c0(uint32_t);

extern unsigned char DAT_142e0f298[];

uint64_t FUN_141b402c0(uint64_t arg1)
{
    FUN_141b3f180();
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x400;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e0f298);
    const uint64_t callResult2 = FUN_141b3d6c0(0x400);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x30) = static_cast<uint16_t>(0);
    return arg1;
}
}   // namespace f4m_141b402c0

// @f4 0x141b40310
namespace f4m_141b40310 {
extern "C" void* DAT_142e0f298;
extern "C" void FUN_141b3d920(void* ptr);
extern "C" void FUN_141b3f1a0(void* self);

struct NiMemStream_141b40310 {
    void* vtable;
    uint64_t unk08;
    void* buffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

extern "C" void FUN_141b40310(NiMemStream_141b40310* self)
{
    self->vtable = &DAT_142e0f298;
    if (self->unk30 == 0 && self->unk31 == 0) {
        FUN_141b3d920(self->buffer);
    }
    FUN_141b3f1a0(self);
}
}   // namespace f4m_141b40310

// @f4 0x141b40350
namespace f4m_141b40350 {
class NiMemStream;

bool FUN_141b40350(const NiMemStream*)
{
    return true;
}
}   // namespace f4m_141b40350

// @f4 0x141b40360
namespace f4m_141b40360 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};



void FUN_141b40360(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u10;
	apArg1->u8 = apThis->u20;
	apArg1->u10 = apThis->u20;
	apArg1->u18 = apThis->u20;
	apArg1->u20 = apThis->u18;
	unsigned __int64 v0 = apThis->u18;
	apArg1->u28 = v0;
}
}   // namespace f4m_141b40360

// @f4 0x141b403a0
namespace f4m_141b403a0 {
// Moves a memory stream's position by an offset, when the new position stays inside the buffer; the stream's
// absolute position follows it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; absoluteCurrentPos after CommonLibF4 NiBinaryStream.h.
// src: RTTI (NiBinaryStream)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

    size_t absoluteCurrentPos;
};

// src: RTTI (NiMemStream)
class NiMemStream : public NiBinaryStream
{
public:
    void FUN_141b403a0(int64_t offset);

    unsigned char unknown010[0x8];
    size_t position;   // the read/write position in the buffer
    unsigned char unknown020[0x8];
    size_t size;       // the end of the buffer's data
};

void NiMemStream::FUN_141b403a0(int64_t offset)
{
    int64_t target = static_cast<int64_t>(position) + offset;
    if (target >= 0 && static_cast<size_t>(target) < size)
    {
        position = target;
        absoluteCurrentPos = target;
    }
}
}   // namespace f4m_141b403a0

// @f4 0x141b403c0
namespace f4m_141b403c0 {
struct Record_141b403c0
{
    unsigned __int64 field00, field08;
    void* object;
    unsigned __int64 field18, field20, field28;
    unsigned char field30;
    unsigned char accessed;
};

// src: reasoned - returns the object pointer and marks the record as accessed.
void* GetObjectAndMarkAccessed(Record_141b403c0* record)
{
    void* object = record->object;
    record->accessed = 1;
    return object;
}
}   // namespace f4m_141b403c0

// @f4 0x141b403d0
namespace f4m_141b403d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned char unk30;
    unsigned char unk31;
};
void FUN_141b403d0(UnknownRecord* record, unsigned char value)
{
    record->unk31 = value;
}
}   // namespace f4m_141b403d0

// @f4 0x141b403e0
namespace f4m_141b403e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_141b403e0 {
    uint8_t unk00[0x10];
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
};

extern "C" uint64_t FUN_141b403e0(Cls_141b403e0* self, void* dest, uint64_t count)
{
    uint64_t avail = self->f20 - self->f18;
    if (count > avail) {
        count = avail;
    }
    void* src = reinterpret_cast<void*>(self->f10 + self->f18);
    memcpy_s(dest, count, src, count);
    self->f18 += count;
    return count;
}
}   // namespace f4m_141b403e0

// @f4 0x141b40440
namespace f4m_141b40440 {
void* NiMalloc(size_t size);
void NiFree(void* p);

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    void* pad08;
};

class NiMemStream : public NiBinaryStream
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* pBuffer, size_t uiBytes);

    char* m_pBuffer;
    size_t m_uiPos;
    size_t m_uiEnd;
    size_t m_uiAllocSize;
    bool m_bUserMemory;
    bool m_bFreeze;
};

// src: PC_PDB_2019 0x141b40440
size_t NiMemStream::DoWrite(const void* pBuffer, size_t uiBytes)
{
    if (m_bUserMemory)
        return 0;

    size_t uiRemaining = m_uiAllocSize - m_uiPos;
    if (uiBytes > uiRemaining)
    {
        size_t uiNewSize;
        if (uiBytes <= m_uiAllocSize + uiRemaining)
            uiNewSize = m_uiAllocSize * 2;
        else
            uiNewSize = m_uiAllocSize - uiRemaining + uiBytes;

        char* pNewBuffer = (char*)NiMalloc(uiNewSize);
        memcpy_s(pNewBuffer, m_uiEnd, m_pBuffer, m_uiEnd);
        NiFree(m_pBuffer);
        m_pBuffer = pNewBuffer;
        m_uiAllocSize = uiNewSize;
    }

    memcpy_s(m_pBuffer + m_uiPos, uiBytes, pBuffer, uiBytes);
    m_uiPos += uiBytes;
    if (m_uiPos > m_uiEnd)
        m_uiEnd = m_uiPos;
    return uiBytes;
}
}   // namespace f4m_141b40440

// @f4 0x141b40520
namespace f4m_141b40520 {
extern const void* const DAT_142e0f298[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b3d920(void* buffer);
void FUN_141b3f1a0(void* stream);
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiMemStream; REASONED deleting destructor that releases the stream's owned buffer.
void* DeleteNiMemStream(unsigned char* stream, uint32_t flags) {
    const bool releaseBuffer = stream[0x30] == 0;
    *reinterpret_cast<const void* const**>(stream) = DAT_142e0f298;
    if (releaseBuffer && !stream[0x31]) {
        FUN_141b3d920(*reinterpret_cast<void**>(stream + 0x10));
    }
    FUN_141b3f1a0(stream);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, stream, false);
    }
    return stream;
}
}   // namespace f4m_141b40520

// @f4 0x141b405a0
namespace f4m_141b405a0 {
extern void (*DAT_143846968)(void);

void FUN_141b405a0(void)
{
    DAT_143846968();
    return;
}
}   // namespace f4m_141b405a0

// @f4 0x141b405b0
namespace f4m_141b405b0 {
void FUN_141b40850();

extern void (*DAT_143846968)();

// src: reasoned; installs the callback, or FUN_141b40850 when none is given. Name unknown.
void FUN_141b405b0(void (*callback)())
{
    if (!callback) {
        callback = FUN_141b40850;
    }
    DAT_143846968 = callback;
}
}   // namespace f4m_141b405b0

// @f4 0x141b405d0
namespace f4m_141b405d0 {
extern void (*DAT_143846970)(void);

void FUN_141b405d0(void)
{
    DAT_143846970();
    return;
}
}   // namespace f4m_141b405d0

// @f4 0x141b405e0
namespace f4m_141b405e0 {
void FUN_141b408e0(); // the default handler
extern void (*DAT_143846970)(); // the installed handler

// Reasoned: installs a handler (the default one for NULL).
void FUN_141b405e0(void (*handler)())
{
    if (!handler)
        handler = FUN_141b408e0;
    DAT_143846970 = handler;
}
}   // namespace f4m_141b405e0

// @f4 0x141b40600
namespace f4m_141b40600 {
extern void (*DAT_143846978)(void);

void FUN_141b40600(void)
{
    DAT_143846978();
    return;
}
}   // namespace f4m_141b40600

// @f4 0x141b40610
namespace f4m_141b40610 {
extern void (*DAT_143846980)(void);

void FUN_141b40610(void)
{
    DAT_143846980();
    return;
}
}   // namespace f4m_141b40610

// @f4 0x141b40620
namespace f4m_141b40620 {
extern "C" {
    extern void* DAT_143846978;
    extern void FUN_141b3edc0();
}

void FUN_141b40620(void* obj)
{
    void* result = obj;

    if (obj == nullptr)
    {
        result = (void*)FUN_141b3edc0;
    }

    DAT_143846978 = result;
}
}   // namespace f4m_141b40620

// @f4 0x141b40640
namespace f4m_141b40640 {
extern "C" {
    extern void* DAT_143846980;
    extern void FUN_141b3ede0();
}

void FUN_141b40640(void* obj)
{
    void* result = obj;

    if (obj == nullptr)
    {
        result = (void*)FUN_141b3ede0;
    }

    DAT_143846980 = result;
}
}   // namespace f4m_141b40640

// @f4 0x141b40660
namespace f4m_141b40660 {
extern bool (*DAT_143846980)(const char*);
extern bool (*DAT_143846978)(const char*);
void FUN_141b3e530(char* path);
bool FUN_141b40660(const char* path)
{
    if(DAT_143846980(path))return true;
    if(strlen(path)>0x104)return false;
    char buffer[0x104];
    strcpy_s(buffer,0x104,path);
    FUN_141b3e530(buffer);
    unsigned int start=0;
    if(buffer[1]==':')start=2;
    while(start<0x104 && (buffer[start]=='\\' || buffer[start]=='/'))++start;
    for(unsigned int i=start;i<0x104;++i)
    {
        char separator=buffer[i];
        if(separator=='/' || separator=='\\')
        {
            buffer[i]=0;
            if(!DAT_143846980(buffer))
                if(!DAT_143846978(buffer))return false;
            buffer[i]=separator;
        }
    }
    if(DAT_143846980(buffer) || DAT_143846978(buffer))return true;
    return false;
}
}   // namespace f4m_141b40660

// @f4 0x141b407b0
namespace f4m_141b407b0 {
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
    uint32_t unk48;
    uint8_t unk4C;
};

unsigned int FUN_141b407b0(UnkObject* self) {
    return self->unk4C;
}
}   // namespace f4m_141b407b0

// @f4 0x141b407c0
namespace f4m_141b407c0 {
extern unsigned int DAT_142e0f0b4;

class Target_141b407c0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void* Slot07(void* value, unsigned int flags);
};

// src: reasoned; vtable slot 7 with the value and the global default flags. Name unknown.
void* FUN_141b407c0(Target_141b407c0* target, void* value)
{
    return target->Slot07(value, DAT_142e0f0b4);
}
}   // namespace f4m_141b407c0

// @f4 0x141b407e0
namespace f4m_141b407e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_141b407e0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_141b407e0

// @f4 0x141b407f0
namespace f4m_141b407f0 {
struct Cls_141b407f0 {
    void** vtable;
    uint8_t unk08[0x8];
    void* f10;
    void* f18;
    void* f20;
    uint8_t unk28[0x8];
    void* f30;
};

struct Out_141b407f0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
};

extern "C" void FUN_141b407f0(Cls_141b407f0* self, Out_141b407f0* out)
{
    out->f00 = self->f30;
    void* result = reinterpret_cast<void*(*)(Cls_141b407f0*)>(self->vtable[8])(self);
    out->f08 = result;
    out->f10 = self->f10;
    out->f18 = self->f18;
    out->f20 = self->f20;
    out->f28 = reinterpret_cast<void*(*)(Cls_141b407f0*)>(self->vtable[3])(self);
}
}   // namespace f4m_141b407f0

// @f4 0x141b40850
namespace f4m_141b40850 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* FUN_141b3e7e0(void* mem, void* src, uint32_t a, uint64_t b);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* FUN_141b40850(void* src, uint32_t a, uint32_t b)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
    if (mem != nullptr) {
        return FUN_141b3e7e0(mem, src, a, b);
    }
    return nullptr;
}
}   // namespace f4m_141b40850

// @f4 0x141b408e0
namespace f4m_141b408e0 {
void FUN_141b3e7e0(void* file, const char* path, unsigned int mode, void* extra);
void FUN_141b3e8f0(void* file);

// src: reasoned (NiFile: the open flag at +0x4c)
struct File_141b408e0 {
    char data[0x4c];
    bool open;          // 4c
    char rest[3];
};

// src: reasoned; true when the path opens with the mode (constructs and destroys a NiFile). Name unknown.
bool FUN_141b408e0(const char* path, unsigned int mode)
{
    File_141b408e0 file;
    FUN_141b3e7e0(&file, path, mode, 0);
    bool open = file.open;
    FUN_141b3e8f0(&file);
    return open;
}
}   // namespace f4m_141b408e0

// @f4 0x141b40950
namespace f4m_141b40950 {
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_OPER_NEW = 1,
    NI_OPER_NEW_ARRAY = 2,
    NI_OPER_DELETE = 3,
    NI_OPER_DELETE_ARRAY = 4,
    NI_MALLOC = 5,
    NI_REALLOC = 6,
    NI_ALIGNEDMALLOC = 7,
    NI_ALIGNEDREALLOC = 8,
    NI_FREE = 9,
    NI_ALIGNEDFREE = 10
};

class NiAllocator
{
public:
    virtual ~NiAllocator();
};

class NiStandardAllocator : public NiAllocator
{
public:
    virtual void* Allocate(
        size_t& stSizeInBytes,
        size_t& stAlignment,
        NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate,
        const char* pcFile,
        int iLine,
        const char* pcFunction);
};

class NiSmallObjectAllocator
{
public:
    void* Allocate(size_t stNumBytes);
};

extern NiSmallObjectAllocator* DAT_145b67548;

void* _NiExternalAlignedMalloc(size_t stSizeInBytes, size_t stAlignment);

static inline void SetSizeToAddress(void* pvMemory, size_t stSize)
{
    char* pcMemory = static_cast<char*>(pvMemory);
    const char* pcSize = reinterpret_cast<const char*>(&stSize);
    pcMemory[0] = pcSize[0];
    pcMemory[1] = pcSize[1];
    pcMemory[2] = pcSize[2];
    pcMemory[3] = pcSize[3];
    pcMemory[4] = pcSize[4];
    pcMemory[5] = pcSize[5];
    pcMemory[6] = pcSize[6];
    pcMemory[7] = pcSize[7];
}

// src: PC_PDB_2019 0x141b40950
void* NiStandardAllocator::Allocate(
    size_t& stSizeInBytes,
    size_t& stAlignment,
    NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate,
    const char* pcFile,
    int iLine,
    const char* pcFunction)
{
    bool bPrependSize = false;
    if (stAlignment == 8 && !bProvideAccurateSizeOnDeallocate &&
        eEventType != NI_ALIGNEDMALLOC && eEventType != NI_ALIGNEDREALLOC)
    {
        stSizeInBytes += sizeof(size_t);
        bPrependSize = true;
    }

    void* pvMemory = nullptr;
    if (eEventType != NI_ALIGNEDMALLOC && eEventType != NI_ALIGNEDREALLOC &&
        stSizeInBytes <= 256 && stAlignment == 8)
    {
        pvMemory = DAT_145b67548->Allocate(stSizeInBytes);
    }
    else
    {
        pvMemory = _NiExternalAlignedMalloc(stSizeInBytes, stAlignment);
    }

    if (pvMemory && bPrependSize)
    {
        SetSizeToAddress(pvMemory, stSizeInBytes);
        return static_cast<char*>(pvMemory) + sizeof(size_t);
    }

    return pvMemory;
}
}   // namespace f4m_141b40950

// @f4 0x141b40a30
namespace f4m_141b40a30 {
extern void* DAT_145b67548;

void FUN_141b419a0(void* table, uint8_t* data, uint64_t value);
void FUN_141b3dc10(uint8_t* data);

struct Key_141b40a30 {
    uint8_t b0;  
    uint8_t b1;  
    uint8_t b2;  
    uint8_t b3;  
    uint8_t b4;  
    uint8_t b5;  
    uint8_t b6;  
    uint8_t b7;  
};

void FUN_141b40a30(void* context, uint8_t* data, uint32_t size, uint64_t value)
{
    if (data == 0)
        return;

    if (((size - 8) & 0xfffffffdU) != 0 && value == (uint64_t)-1) {
        Key_141b40a30 key;
        data -= 8;
        key.b0 = data[0];
        key.b1 = data[1];
        key.b2 = data[2];
        key.b3 = data[3];
        key.b4 = data[4];
        key.b5 = data[5];
        key.b6 = data[6];
        key.b7 = data[7];
        value = *(uint64_t*)&key;
    }

    if (value <= 0x100)
        FUN_141b419a0(DAT_145b67548, data, value);
    else
        FUN_141b3dc10(data);
}
}   // namespace f4m_141b40a30

// @f4 0x141b40ac0
namespace f4m_141b40ac0 {
enum MemoryEventType {
    MEMORY_EVENT_ALIGNED_ALLOCATE = 7,
    MEMORY_EVENT_ALIGNED_REALLOCATE = 8,
    MEMORY_EVENT_ALIGNED_FREE = 10
};

struct NiStandardAllocator {
    virtual ~NiStandardAllocator();
    virtual void* Allocate(size_t& size, size_t& alignment, MemoryEventType eventType, bool provideAccurateSize,
                           const char* file, int line, const char* function);
    virtual void Deallocate(void* memory, MemoryEventType eventType, size_t size);
    virtual void* Reallocate(void* memory, size_t& size, size_t& alignment, MemoryEventType eventType,
                             bool provideAccurateSize, size_t currentSize, const char* file, int line,
                             const char* function);
};

void* FUN_141b3daf0(void* memory, size_t size, size_t alignment);

inline void CopySizeBytes(void* destination, const void* source)
{
    char* target = static_cast<char*>(destination);
    const char* bytes = static_cast<const char*>(source);
    target[0] = bytes[0];
    target[1] = bytes[1];
    target[2] = bytes[2];
    target[3] = bytes[3];
    target[4] = bytes[4];
    target[5] = bytes[5];
    target[6] = bytes[6];
    target[7] = bytes[7];
}

// Grows or shrinks a block, keeping the size header that small allocations carry in front of the user pointer.
// src: RTTI (NiStandardAllocator, virtual slot 3) and the New Vegas twin of the same name
void* NiStandardAllocator::Reallocate(void* memory, size_t& size, size_t& alignment, MemoryEventType eventType,
                                      bool provideAccurateSize, size_t currentSize, const char* file, int line,
                                      const char* function)
{
    if (eventType != MEMORY_EVENT_ALIGNED_REALLOCATE && eventType != MEMORY_EVENT_ALIGNED_FREE &&
        currentSize == static_cast<size_t>(-1) && !provideAccurateSize) {
        memory = static_cast<char*>(memory) - sizeof(size_t);
        CopySizeBytes(&currentSize, memory);
    }

    bool hasHeader = false;
    if (alignment == 8 && !provideAccurateSize && eventType != MEMORY_EVENT_ALIGNED_ALLOCATE &&
        eventType != MEMORY_EVENT_ALIGNED_REALLOCATE) {
        size += sizeof(size_t);
        hasHeader = true;
    }

    if (currentSize != static_cast<size_t>(-1) && size <= currentSize && hasHeader) {
        size = currentSize;
        return static_cast<char*>(memory) + sizeof(size_t);
    }

    void* newMemory;
    if (eventType != MEMORY_EVENT_ALIGNED_ALLOCATE && eventType != MEMORY_EVENT_ALIGNED_REALLOCATE &&
        (currentSize <= 0x100 || size <= 0x100)) {
        size -= sizeof(size_t);
        newMemory = Allocate(size, alignment, eventType, provideAccurateSize, file, line, function);
        hasHeader = false;
        if (currentSize != static_cast<size_t>(-1)) {
            memcpy_s(newMemory, size, static_cast<char*>(memory) + sizeof(size_t), currentSize - sizeof(size_t));
            Deallocate(memory, eventType, currentSize);
        }
    } else {
        newMemory = FUN_141b3daf0(memory, size, alignment);
    }

    if (newMemory && hasHeader) {
        size_t storedSize = size;
        CopySizeBytes(newMemory, &storedSize);
        newMemory = static_cast<char*>(newMemory) + sizeof(size_t);
    }
    return newMemory;
}
}   // namespace f4m_141b40ac0

// @f4 0x141b40cf0
namespace f4m_141b40cf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, void*, int, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_142936d38(void*, int, void*);

void* FUN_141b40cf0(void* apArg1, Object* apArg2, Object2* apArg3, int apArg4)
{
    void* value11;
    if (apArg4 != 0xd)
    {
        void* value3 = apArg2->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg2->m0;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value3 = value;
        }
        void* result2 = FUN_141b0efd0(DAT_1438cc980, value3, 0, 0);
        value11 = result2;
    }
    else
    {
        void* value8 = apArg2->m0;
        int value9 = apArg3->m0;
        if (DAT_1438cce00 != 2)
        {
            void* value5 = apArg2->m0;
            int value6 = apArg3->m0;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value8 = value5;
            value9 = value6;
        }
        void* result4 = FUN_141b0efd0(DAT_1438cc980, value8, value9, 1);
        value11 = result4;
    }
    FUN_142936d38(value11, 0, apArg2->m0);
    return value11;
}
}   // namespace f4m_141b40cf0

// @f4 0x141b40da0
namespace f4m_141b40da0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (MemoryManager::GetSingleton: constructs the heap manager on first use)
inline MemoryManager& GetNiAllocatorHeap() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class NiStandardAllocator;

// src: RTTI (slot 5 of NiStandardAllocator's vtable); the function's name is not known (NiAllocator::Deallocate in
// Gamebryo). Frees a block to the engine heap (as aligned for event type 0x10).
void FUN_141b40da0(NiStandardAllocator* allocator, void* block, uint32_t eventType)
{
    if (block) {
        if (eventType != 0x10) {
            GetNiAllocatorHeap().Deallocate(block, false);
        } else {
            GetNiAllocatorHeap().Deallocate(block, true);
        }
    }
}
}   // namespace f4m_141b40da0

// @f4 0x141b40e10
namespace f4m_141b40e10 {
struct Arg2;
struct Arg3;

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned char u0;
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_141b0f230(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);
unsigned __int64 FUN_141b41120(unsigned __int64, unsigned int, unsigned __int64);
extern "C" void* __cdecl memset(void*, int, size_t);

unsigned __int64 FUN_141b40e10(void*, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3, unsigned int auiArg4)
{
	unsigned __int64 v1;
	if ((unsigned int)auiArg4 != 0xe)
	{
	unsigned __int64 v0 = apArg2->u0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = FUN_141b0f230(DAT_1438cc980, auiArg1, v0, 0, 0);
	v1 = r1;
	}
	else
	{
	unsigned __int64 r2 = FUN_141b41120(auiArg1, apArg3->u0, apArg2->u0);
	v1 = r2;
	}
	memset((void*)v1, 0, apArg2->u0);
	return v1;
}
}   // namespace f4m_141b40e10

// @f4 0x141b40ea0
namespace f4m_141b40ea0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145b67548;

void* FUN_141b0efd0(void*, uint32_t, int, int);
void FUN_141b0f450(void*, void*);
void* FUN_141b418a0(void*, uint32_t);

void FUN_141b40ea0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 0x6800, 0, 0);
    if (result != 0) {
        DAT_145b67548 = FUN_141b418a0(result, 0x6400);
        return;
    }
    DAT_145b67548 = 0;
}
}   // namespace f4m_141b40ea0

// @f4 0x141b40f10
namespace f4m_141b40f10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (MemoryManager::GetSingleton: constructs the heap manager on first use)
inline MemoryManager& GetNiAllocatorHeap() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class NiStandardAllocator;

// src: reasoned layout from this function: the allocator's 0x68-byte pools (256 of them)
struct NiAllocatorPool {
    uint8_t unk00[0x68];
};

extern NiAllocatorPool* DAT_145b67548;          // the pools
void FUN_141b415d0(NiAllocatorPool* pool) throw();  // a pool's destructor

// src: RTTI (slot 8 of NiStandardAllocator's vtable); the function's name is not known (NiAllocator::Shutdown in
// Gamebryo). Destroys the 256 pools from the last one down, frees them to the engine heap and clears the pointer.
void FUN_141b40f10(NiStandardAllocator* allocator)
{
    NiAllocatorPool* pools = DAT_145b67548;
    if (pools) {
        NiAllocatorPool* pool = pools + 256;
        for (int i = 255; i >= 0; --i) {
            --pool;
            FUN_141b415d0(pool);
        }
        GetNiAllocatorHeap().Deallocate(pools, false);
    }
    DAT_145b67548 = 0;
}
}   // namespace f4m_141b40f10

// @f4 0x141b40fa0
namespace f4m_141b40fa0 {
class NiStandardAllocator;

bool FUN_141b40fa0(const NiStandardAllocator*)
{
    return true;
}
}   // namespace f4m_141b40fa0

// @f4 0x141b40fb0
namespace f4m_141b40fb0 {
extern void* DAT_145b67548;

void* FUN_141b40fb0()
{
    return DAT_145b67548;
}
}   // namespace f4m_141b40fb0

// @f4 0x141b40fc0
namespace f4m_141b40fc0 {
extern "C" uint64_t FUN_141b40fc0(const uint8_t* self)
{
    uint64_t value;
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
    bytes[0] = self[0];
    bytes[1] = self[1];
    bytes[2] = self[2];
    bytes[3] = self[3];
    bytes[4] = self[4];
    bytes[5] = self[5];
    bytes[6] = self[6];
    bytes[7] = self[7];
    return value;
}
}   // namespace f4m_141b40fc0
