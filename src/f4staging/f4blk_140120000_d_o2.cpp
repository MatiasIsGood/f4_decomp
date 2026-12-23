// src/f4staging/f4blk_140120000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

// @f4 0x14012d140
namespace f4m_14012d140 {
struct MemoryManager;

struct Reference
{
    void* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b50370(void* object);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_14012d140(Reference* reference)
{
    void* object = reference->object;
    if (object == NULL)
        return;
    FUN_141b50370(object);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14012d140

// @f4 0x14012d5e0
namespace f4m_14012d5e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Heap object torn down by FUN_141b50370.
struct OwnedObject
{
    uint64_t data;
};

void FUN_141b50370(OwnedObject* object);

// Sole owner of one heap object.
struct OwnedPointer
{
    OwnedObject* object;

    void FUN_14012d5e0(OwnedObject* replacement);
};

// Replaces the owned object, destroying and freeing the previous one.
void OwnedPointer::FUN_14012d5e0(OwnedObject* replacement)
{
    OwnedObject* previous = object;
    if (replacement != previous)
    {
        if (previous)
        {
            FUN_141b50370(previous);
            GameHeapFree(previous);
        }
        object = replacement;
    }
}
}   // namespace f4m_14012d5e0

// @f4 0x14012d650
namespace f4m_14012d650 {
// src: reasoned names for the reference count and its owning pointer
struct ReferenceCountedResource {
    long referenceCount;
};

struct ResourceHandle {
    ReferenceCountedResource* resource;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern ResourceHandle* DAT_1458d3360;

void FUN_141b0f450(MemoryManager* manager, int* initializationState);
ReferenceCountedResource* FUN_141b542f0(void* storage, uint32_t resourceSize);

// src: reasoned name from the published handle and reference-counted allocation
ResourceHandle* InitializeResourceHandle(ResourceHandle* handle, uint32_t resourceSize) {
    DAT_1458d3360 = handle;

    ReferenceCountedResource* resource;
    if (resourceSize != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        void* storage = DAT_1438cc980.Allocate(0xD0, 0, false);
        resource = storage != nullptr ? FUN_141b542f0(storage, resourceSize) : nullptr;
    } else {
        resource = nullptr;
    }

    handle->resource = resource;
    if (resource != nullptr) {
        _InterlockedIncrement(&resource->referenceCount);
    }
    return handle;
}
}   // namespace f4m_14012d650

// @f4 0x14012d6d0
namespace f4m_14012d6d0 {
extern "C" void FUN_141b544c0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_1458d3360;

struct Cls_14012d6d0 {
    volatile long refCount;
};

extern "C" void FUN_14012d6d0(Cls_14012d6d0** self)
{
    Cls_14012d6d0* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_141b544c0(obj);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
    DAT_1458d3360 = nullptr;
}
}   // namespace f4m_14012d6d0

// @f4 0x14012df80
namespace f4m_14012df80 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long flags, const void* source, unsigned long messageId, unsigned long languageId, char* buffer, unsigned long size, va_list* args);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* mem);

// Opens a plugin file for writing through a temporary ".tes" file: opens (or
// creates) the target, then makes the temp file and writes into it; on failure
// it drops the temp data and puts the old file back.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8c6f9;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* initState);

inline void* AllocateFileStream(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

struct FileStream
{
    virtual ~FileStream();
    virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08();
    virtual void Open(bool write, uint32_t flags);   // +0x48

    uint64_t unk08[8];
    uint32_t unk48;
    bool     isOpen;             // +0x4c
};

FileStream* FUN_141b54c50(void* mem, const char* path, uint32_t mode, uint32_t bufferSize, bool flag);

struct SaveState
{
    uint8_t unk000[0x100d];
    bool    ready;               // +0x100d
};
extern SaveState* DAT_1458cf080;
extern void* DAT_145be8060;
int  FUN_141b4f6e0(void* archives, const char* path, void* a, void* b, int c);
int  FUN_141b474c0(const char* path);

void FUN_141b15ee0(const char* text, void* a, void* b, void* c);

inline void MakeTempName(char* out, const char* dir, char* name)
{
    strcpy_s(out, 0x104, dir);
    char* dot = strchr(name, '.');
    if (dot)
    {
        *dot = 0;
        strcat_s(out, 0x104, name);
        strcat_s(out, 0x104, ".tes");
        *dot = '.';
    }
    else
    {
        strcat_s(out, 0x104, name);
        strcat_s(out, 0x104, ".tes");
    }
}

class PluginFile
{
public:
    bool FUN_14012e4a0(const char* name, const char* folder, uint32_t mode, bool force);
    bool FUN_14012df80(const char* name, char* folder, uint32_t mode);
    void FUN_140130740();
    void FUN_140130910();

    uint32_t    error;           // +0x00
    uint32_t    unk04;
    uint64_t    unk08[8];
    FileStream* original;        // +0x48
    FileStream* stream;          // +0x50
    uint64_t    unk58[3];
    char        folderName[0x104];   // +0x70
    char        fileName[0x104];     // +0x174
    uint8_t     unk278[0x2f0 - 0x278];
    void*       pending;         // +0x2f0
    uint8_t     unk2f8[0x328 - 0x2f8];
    float       version;         // +0x328
    uint8_t     unk32c[0x398 - 0x32c];
    void*       extra;           // +0x398
    uint32_t    extraCount;      // +0x3a0
};

bool PluginFile::FUN_14012df80(const char* name, char* folder, uint32_t mode)
{
    ContextSave context(9);
    char path[0x104];
    while (!FUN_14012e4a0(name, folder, mode, true))
    {
        if (error == 2)
        {
            strcpy_s(path, 0x104, name);
            strcat_s(path, 0x104, folder);
            void* mem = AllocateFileStream(0x1b0);
            stream = mem ? FUN_141b54c50(mem, path, 1, 0x2800, false) : 0;
            if (stream)
                stream->Open(false, 0);
            if (stream && stream->isOpen)
            {
                error = 0;
                break;
            }
            char* message;
            FormatMessageA(0x1300, 0, GetLastError(), 0x400, (char*)&message, 0, 0);
            LocalFree(message);
            error = 0xd;
        }
    }

    original = stream;
    stream = 0;
    MakeTempName(path, name, folder);
    if (!stream)
    {
        bool removed = true;
        if (DAT_145be8060 && FUN_141b4f6e0(DAT_145be8060, path, 0, 0, -1))
            removed = FUN_141b474c0(path) == 0;
        if (!removed)
        {
            error = 0xd;
        }
        else
        {
            void* mem = AllocateFileStream(0x1b0);
            stream = mem ? FUN_141b54c50(mem, path, 1, 0x2800, false) : 0;
            stream->Open(true, 0);
            if (!stream->isOpen)
            {
                error = 0xd;
                if (stream)
                    delete stream;
                stream = 0;
            }
            else
                error = 0;
        }
    }

    if (error == 0xd)
    {
        if (!DAT_1458cf080 || DAT_1458cf080->ready)
        {
            ContextSave inner(9);
            while (pending)
            {
                if (DAT_146a8c6f9)
                    FUN_140130740();
                else
                    FUN_140130910();
            }
            if (stream)
            {
                delete stream;
                stream = 0;
            }
            if (extra)
            {
                extra = 0;
                extraCount = 0;
            }
            if (original)
            {
                char oldPath[0x104];
                strcpy_s(oldPath, 0x104, fileName);
                strcat_s(oldPath, 0x104, folderName);
                char tempPath[0x104];
                strcpy_s(tempPath, 0x104, fileName);
                char* dot = strchr(folderName, '.');
                if (dot)
                {
                    *dot = 0;
                    strcat_s(tempPath, 0x104, folderName);
                    strcat_s(tempPath, 0x104, ".tes");
                    *dot = '.';
                }
                else
                {
                    strcat_s(tempPath, 0x104, folderName);
                    strcat_s(tempPath, 0x104, ".tes");
                }
                if (original)
                    delete original;
                original = 0;
                if (FUN_141b474c0(oldPath) != 0 || rename(tempPath, oldPath) != 0)
                {
                    error = 9;
                    FUN_141b15ee0("ShowNext", 0, 0, 0);
                }
            }
            inner.Restore();
        }
        context.Restore();
        return false;
    }

    version = 1.0f;
    error = 0;
    context.Restore();
    return true;
}
}   // namespace f4m_14012df80
