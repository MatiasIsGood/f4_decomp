// src/f4staging/f4blk_142390000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14239d4d0
namespace f4m_14239d4d0 {
struct Localm18;
struct Arg1;

struct Localm18
{
	float f0;
	float f4;
	char pad08[0x8];
};

struct Arg1
{
	float f0;
	float f4;
};

void FUN_14239cfd0(unsigned __int64, void*);

void FUN_14239d4d0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Localm18 kLocalm18;
	FUN_14239cfd0(auiArg0, &kLocalm18);
	float v0 = kLocalm18.f0;
	float v1 = kLocalm18.f4;
	apArg1->f0 = v0;
	apArg1->f4 = v1;
}
}   // namespace f4m_14239d4d0

// @f4 0x14239d500
namespace f4m_14239d500 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4 GetInverse() const;

    // Sets this matrix to the inverse of m.
    // src: PC_PDB_2019 0x14239d500
    void SetInverse(const Matrix4x4& m)
    {
        *this = m.GetInverse();
    }

    T M[4][4];
};

template void Matrix4x4<float>::SetInverse(const Matrix4x4<float>& m);

}
}
}   // namespace f4m_14239d500

// @f4 0x14239d720
namespace f4m_14239d720 {
void FUN_14239d720(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, float arg5, float arg6, float arg7)
{
    const float value1 = *reinterpret_cast<const float*>(arg3);
    const float value2 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value3 = *reinterpret_cast<const float*>(arg3 + 0x8);
    const float value4 = *reinterpret_cast<const float*>(arg3 + 0xc);
    *reinterpret_cast<float*>(arg2) = ((((arg5 * value2) + (arg4 * value1)) + (arg6 * value3)) + (arg7 * value4));
    const float value6 = *reinterpret_cast<const float*>(arg3 + 0x14);
    const float value7 = *reinterpret_cast<const float*>(arg3 + 0x18);
    const float value8 = *reinterpret_cast<const float*>(arg3 + 0x10);
    const float value9 = *reinterpret_cast<const float*>(arg3 + 0x1c);
    *reinterpret_cast<float*>(arg2 + 0x4) = ((((arg4 * value8) + (arg5 * value6)) + (arg6 * value7)) + (arg7 * value9));
    const float value11 = *reinterpret_cast<const float*>(arg3 + 0x20);
    const float value12 = *reinterpret_cast<const float*>(arg3 + 0x24);
    const float value13 = *reinterpret_cast<const float*>(arg3 + 0x28);
    const float value14 = *reinterpret_cast<const float*>(arg3 + 0x2c);
    *reinterpret_cast<float*>(arg2 + 0x8) = ((((arg4 * value11) + (arg5 * value12)) + (arg6 * value13)) + (arg7 * value14));
    const float value16 = *reinterpret_cast<const float*>(arg3 + 0x30);
    const float value17 = *reinterpret_cast<const float*>(arg3 + 0x34);
    const float value18 = *reinterpret_cast<const float*>(arg3 + 0x38);
    const float value19 = *reinterpret_cast<const float*>(arg3 + 0x3c);
    *reinterpret_cast<float*>(arg2 + 0xc) = ((((arg4 * value16) + (arg5 * value17)) + (arg6 * value18)) + (arg7 * value19));
    return;
}
}   // namespace f4m_14239d720

// @f4 0x14239d820
namespace f4m_14239d820 {
struct Cls_14239d820 {
    void** data;
    uint32_t size;
    uint32_t pad0c;
};

extern "C" void FUN_14239d820(Cls_14239d820* self)
{
    uint32_t i = 0;
    if (self->size > 0) {
        do {
            void* obj = self->data[i];
            void** vtbl = *static_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(obj, nullptr);
            ++i;
        } while (i < self->size);
    }
    self->data = nullptr;
    self->size = 0;
}
}   // namespace f4m_14239d820

// @f4 0x14239d890
namespace f4m_14239d890 {
// Does nothing (an empty override or callback).
void FUN_14239d890()
{
}
}   // namespace f4m_14239d890

// @f4 0x14239d8a0
namespace f4m_14239d8a0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14239d8a0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142f00c40[];

struct Vol14239d8a0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t FUN_14239d8a0(uint8_t* a0)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol14239d8a0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142f00c40;
    t0 = DAT_146577eb0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x48))(t0, 0x1ff8, 1, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x48);
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x18) = r2;
    *(uint32_t*)(a0 + 0x28) = 0;
    return (uint64_t)a0;
}
}   // namespace f4m_14239d8a0

// @f4 0x14239d910
namespace f4m_14239d910 {
// src: PC_PDB_2019 0x14239d910

// Addresses taken from the image: two vftables of the class chain and the
// reflective reference-count helper that File inherits.
extern char DAT_142d274a0;                  // Scaleform::RefCountImplCore vftable
extern char DAT_142efff20;                  // Scaleform::DelegatedFile vftable
extern char DAT_142f00c40;                  // Scaleform::BufferedFile vftable
extern void FUN_14210ebf0(void* pobject);   // Scaleform::RefCountVImpl::AddRef

namespace Scaleform
{
    // The heap the file buffer is taken from. Only the allocation entry point
    // (slot 9) is used here; the earlier slots belong to the heap's own interface.
    class MemoryHeap
    {
    public:
        virtual void Unused00();
        virtual void Unused01();
        virtual void Unused02();
        virtual void Unused03();
        virtual void Unused04();
        virtual void Unused05();
        virtual void Unused06();
        virtual void Unused07();
        virtual void Unused08();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, unsigned int flags);
    };

    // The file interface. Only the 64-bit stream position (slot 5) is used here.
    class File
    {
    public:
        virtual bool IsValid();
        virtual bool IsWritable();
        virtual bool IsReadable();
        virtual int GetErrorCode();
        virtual int Tell();
        virtual unsigned __int64 LTell();
    };

    // A file that reads through its own buffer, delegating the real work to the
    // file it wraps. The inherited reference count and the delegated file live
    // at the top of the object, the buffer state below them.
    class BufferedFile
    {
    public:
        enum BufferModeType
        {
            Mode_Buffered = 0,
            Mode_NotBuffered = 1
        };

        BufferedFile(File* pfile);

        void* volatile vftable;             // 0x00
        volatile int RefCount;              // 0x08
        unsigned int RefCountPad;           // 0x0c
        File* volatile pFile;               // 0x10
        unsigned char* volatile pBuffer;    // 0x18
        BufferModeType BufferMode;          // 0x20
        unsigned int Pos;                   // 0x24
        unsigned int DataSize;              // 0x28
        unsigned int DataSizePad;           // 0x2c
        unsigned __int64 volatile FilePos;  // 0x30
    };

    extern MemoryHeap* DAT_146577eb0;   // the streaming heap
}

using Scaleform::BufferedFile;
using Scaleform::File;
using Scaleform::MemoryHeap;

Scaleform::BufferedFile::BufferedFile(Scaleform::File* pfile)
{
    // Start as a plain reference-counted core, then as the delegating file,
    // then hand the buffer over to the file it wraps.
    vftable = &DAT_142d274a0;
    RefCount = 1;
    vftable = &DAT_142efff20;
    if (pfile)
        FUN_14210ebf0(pfile);
    pFile = pfile;
    vftable = &DAT_142f00c40;

    pBuffer = (unsigned char*)DAT_146577eb0->Alloc(0x1ff8, 1, 0);
    BufferMode = Mode_Buffered;
    FilePos = pfile->LTell();
    Pos = 0;
    DataSize = 0;
}
}   // namespace f4m_14239d910

// @f4 0x14239d9a0
namespace f4m_14239d9a0 {
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Free(void* memory);
};
extern MemoryHeap* DAT_146577eb0;
extern void* const DAT_142f00c40[];

struct RefCountImpl;
struct MovieResource;
void FUN_14239dc30(MovieResource* resource);
void FUN_14210ec90(RefCountImpl* object);
void FUN_14210ead0(MovieResource* resource);

struct MovieResource {
    const void* const* vtable;
    uint64_t unk08;
    RefCountImpl* owner;
    void* buffer;
};

// Destroys the resource (non-deleting).
void FUN_14239d9a0(MovieResource* resource) {
    resource->vtable = DAT_142f00c40;
    if (resource->owner) {
        FUN_14239dc30(resource);
    }
    if (resource->buffer) {
        DAT_146577eb0->Free(resource->buffer);
    }
    if (resource->owner) {
        FUN_14210ec90(resource->owner);
    }
    FUN_14210ead0(resource);
}
}   // namespace f4m_14239d9a0

// @f4 0x14239d9f0
namespace f4m_14239d9f0 {
struct ScaleformReference;

struct ScaleformHeap {
    typedef void (*FreeFunction)(ScaleformHeap*, void*);
    const FreeFunction* dispatch;

    void Free(void* memory)
    {
        const size_t freeSlot = 12;
        dispatch[freeSlot](this, memory);
    }
};

struct ResourceOwner {
    const void* const* dispatch;
    uint32_t referenceCount;
    ScaleformReference* resource;
    void* buffer;
};

extern "C" {
    extern const void* const DAT_142f00c40[];
    extern ScaleformHeap* DAT_146577eb0;
    void FUN_14239dc30(ResourceOwner*);
    void FUN_14210ec90(ScaleformReference*);
    void FUN_14210ead0(ResourceOwner*);
}

ResourceOwner* FUN_14239d9f0(ResourceOwner* owner, unsigned flags)
{
    owner->dispatch = DAT_142f00c40;
    if (owner->resource)
        FUN_14239dc30(owner);
    if (owner->buffer)
        DAT_146577eb0->Free(owner->buffer);
    if (owner->resource)
        FUN_14210ec90(owner->resource);
    FUN_14210ead0(owner);
    if (flags & 1)
        DAT_146577eb0->Free(owner);
    return owner;
}
}   // namespace f4m_14239d9f0

// @f4 0x14239da70
namespace f4m_14239da70 {
typedef int32_t (*Slot)(void *object);

int32_t FUN_14239da70(void *object) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 0x10);
  Slot *slots = *static_cast<Slot **>(nested);
  int32_t result = slots[0x0c](nested);
  switch (*reinterpret_cast<int32_t *>(bytes + 0x20)) {
  case 1:
    return *reinterpret_cast<int32_t *>(bytes + 0x28) -
           *reinterpret_cast<int32_t *>(bytes + 0x24) + result;
  case 2:
    result -= *reinterpret_cast<int32_t *>(bytes + 0x24);
    if (result < 0) {
      return 0;
    }
    break;
  default:
    break;
  }
  return result;
}
}   // namespace f4m_14239da70

// @f4 0x14239dac0
namespace f4m_14239dac0 {
struct Object;
class Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17(unsigned int);
};

void FUN_14239dc30();

void FUN_14239dac0(Object* apThis, unsigned int auiArg1)
{
	FUN_14239dc30();
	apThis->p10->V17((unsigned int)auiArg1);
}
}   // namespace f4m_14239dac0

// @f4 0x14239daf0
namespace f4m_14239daf0 {
extern "C" void FUN_14239dc30(void* object);

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
};

struct Object
{
    uint8_t unknown000[0x10];
    VirtualObject* unknown010;
    uint8_t unknown018[0x8];
    uint32_t state;
};

void FUN_14239daf0(Object* object)
{
    switch (object->state)
    {
    case 1:
        object->state = 0;
        break;
    case 2:
        FUN_14239dc30(object);
        object->unknown010->unknown098();
        return;
    }
    object->unknown010->unknown098();
}
}   // namespace f4m_14239daf0

// @f4 0x14239dc10
namespace f4m_14239dc10 {
struct Object;
class Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
};

void FUN_14239dc30();

void FUN_14239dc10(Object* apThis)
{
	FUN_14239dc30();
	apThis->p10->V13();
}
}   // namespace f4m_14239dc10

// @f4 0x14239dc30
namespace f4m_14239dc30 {
struct Stream
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual int32_t Write(const void* buffer, uint32_t bytes);
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual int64_t Seek(int64_t offset, uint32_t origin);
};

struct BufferedStream
{
    const void* vtable;
    uint32_t referenceCount;
    Stream* stream;
    void* buffer;
    uint32_t mode;
    int32_t cursor;
    int32_t readLimit;
    int64_t streamPosition;
};

void FUN_14239dc30(BufferedStream* buffered)
{
    switch (buffered->mode)
    {
    case 2:
        buffered->streamPosition += buffered->stream->Write(buffered->buffer, buffered->cursor);
        buffered->cursor = 0;
        break;
    case 1:
        if (buffered->readLimit != buffered->cursor)
            buffered->streamPosition = buffered->stream->Seek(buffered->cursor - buffered->readLimit, 1);
        buffered->cursor = 0;
        buffered->readLimit = 0;
        break;
    }
}
}   // namespace f4m_14239dc30

// @f4 0x14239dca0
namespace f4m_14239dca0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual int unknown020();
    virtual void unknown028();
    virtual int unknown030();
};

struct Object
{
    uint8_t unknown000[0x10];
    VirtualObject* unknown010;
    uint8_t unknown018[0x8];
    uint32_t unknown020;
    uint32_t unknown024;
};

int FUN_14239dca0(Object* object)
{
    int result = object->unknown010->unknown030();
    if (result != -1 && object->unknown020 == 2)
    {
        int total = object->unknown010->unknown020() + object->unknown024;
        if (total > result)
            result = total;
    }
    return result;
}
}   // namespace f4m_14239dca0

// @f4 0x14239dcf0
namespace f4m_14239dcf0 {
const char* FUN_14239dcf0(const char* path)
{
    uint64_t length = strlen(path);
    while (length != 0)
    {
        char ch = path[length];
        if (ch == '\\' || ch == '/')
            return path + length + 1;
        --length;
    }
    return path;
}
}   // namespace f4m_14239dcf0

// @f4 0x14239dd30
namespace f4m_14239dd30 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028();
    virtual void unknown030();
    virtual int64_t unknown038();
};

struct Object
{
    uint8_t unknown000[0x10];
    VirtualObject* virtualObject;
    uint8_t unknown018[0x8];
    uint32_t unknown020;
    uint32_t unknown024;
};

int64_t FUN_14239dd30(Object* object)
{
    int64_t result = object->virtualObject->unknown038();
    if (result != -1)
    {
        if (object->unknown020 == 2)
        {
            int64_t value = object->virtualObject->unknown028() + object->unknown024;
            if (value > result)
                result = value;
        }
    }
    return result;
}
}   // namespace f4m_14239dd30

// @f4 0x14239dd80
namespace f4m_14239dd80 {
struct TimeSource_14239dd80 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual uint64_t unk78(uint64_t value, uint32_t direction) = 0;
};

struct Timer_14239dd80 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    TimeSource_14239dd80* source;         
    uint64_t unk18;                       
    uint32_t mode;                        
    uint32_t current;                     
    uint32_t maximum;                     
    uint64_t base;                        
};

void FUN_14239dc30(Timer_14239dd80* timer, uint64_t delta, uint32_t direction);

uint64_t FUN_14239dd80(Timer_14239dd80* timer, uint64_t delta, uint32_t direction)
{
    uint64_t value = delta;
    if (timer->mode == 1) {
        if (direction == 1) {
            uint32_t next = timer->current + (uint32_t)delta;
            if (next <= timer->maximum) {
                timer->current = next;
                return timer->base - timer->maximum + next;
            }
            uint64_t span = timer->base - timer->maximum;
            uint64_t carried = delta + timer->current;
            direction = 0;
            timer->current = 0;
            timer->maximum = 0;
            value = carried + span;
        } else if (direction == 0) {
            uint64_t check = (uint64_t)timer->maximum - timer->base + delta;
            if (check <= timer->maximum) {
                timer->current = timer->maximum - (uint32_t)timer->base + (uint32_t)delta;
                return delta;
            }
            timer->current = 0;
            timer->maximum = 0;
        } else {
            FUN_14239dc30(timer, delta, direction);
        }
    } else {
        FUN_14239dc30(timer, delta, direction);
    }
    timer->base = timer->source->unk78(value, direction);
    return timer->base;
}
}   // namespace f4m_14239dd80

// @f4 0x14239de50
namespace f4m_14239de50 {
struct Cursor_139de50_14239de50;

struct CursorSource_139de50_14239de50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int64_t unk28();
};

struct Cursor_139de50_14239de50 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    CursorSource_139de50_14239de50* source;   
    int32_t mode;                   
    uint32_t unk1C;                 
    int32_t mode20;                 
    uint32_t offset24;              
    uint32_t base28;                
    uint32_t unk2C;                 
    int64_t baseOffset;             
};

int64_t FUN_14239de50(Cursor_139de50_14239de50* cursor)
{
    if (cursor->mode20 == 1)
    {
        uint32_t base = cursor->base28;
        uint64_t length = cursor->offset24;
        return (int64_t)(length - base) + cursor->baseOffset;
    }

    int64_t position = cursor->source->unk28();
    if (position != -1 && cursor->mode20 == 2)
        position += cursor->offset24;
    return position;
}
}   // namespace f4m_14239de50

// @f4 0x14239dea0
namespace f4m_14239dea0 {
// The object whose state is advanced by this routine.  Offsets are the stand-in fields the code touches.
struct FUN_14239dea0_Obj {
    void* field00;
    void* field08;
    void* reader;
    void* buffer;
    int state;
    int field24;
    int field28;
    int field2c;
    long long acc;
};

// Read method at vtable slot 0x50 of the reader object.
struct FUN_14239dea0_Reader {
    void* unused[10];
    int (*read)(void* self, void* buf, unsigned int size);
};

void FUN_14239dea0(FUN_14239dea0_Obj* self) {
    if (self->state == 1) {
        FUN_14239dea0_Reader* vtbl = *(FUN_14239dea0_Reader**)self->reader;
        int result = vtbl->read(self->reader, self->buffer, 0x1ff8);
        self->field24 = 0;
        if (result < 0) result = 0;
        self->field28 = result;
        self->acc += (unsigned int)result;
    }
}
}   // namespace f4m_14239dea0

// @f4 0x14239dee0
#pragma push_macro("FILEBUFFER_SIZE")
#pragma push_macro("FILEBUFFER_TOLERANCE")
namespace f4m_14239dee0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_File.cpp, BufferedFile::Read
// src: PC_PDB_2019 0x14239dee0

extern "C" void* memcpy(void*, const void*, size_t);

#define FILEBUFFER_SIZE (8192 - 8)
#define FILEBUFFER_TOLERANCE 4096

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned long long UInt64;

class File
{
public:
    virtual ~File();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual int Read(UByte* pbuffer, int numBytes);
};

class DelegatedFile : public File
{
protected:
    void* pad08;
    File* pFile;
};

class BufferedFile : public DelegatedFile
{
protected:
    enum BufferModeType
    {
        NoBuffer,
        ReadBuffer,
        WriteBuffer
    };

    UByte*         pBuffer;
    BufferModeType BufferMode;
    unsigned       Pos;
    unsigned       DataSize;
    UInt64         FilePos;

    bool SetBufferMode(BufferModeType mode)
    {
        if (!pBuffer)
            return false;
        if (mode == BufferMode)
            return true;

        FlushBuffer();

        BufferMode = mode;
        Pos        = 0;
        DataSize   = 0;
        return 1;
    }
    void FlushBuffer();
    void LoadBuffer()
    {
        if (BufferMode == ReadBuffer)
        {
            int sz   = pFile->Read(pBuffer, FILEBUFFER_SIZE);
            DataSize = sz < 0 ? 0 : (unsigned)sz;
            Pos      = 0;
            FilePos  += DataSize;
        }
    }

public:
    virtual int Read(UByte* pdestBuffer, int numBytes);
};

int BufferedFile::Read(UByte* pdestBuffer, int numBytes)
{
    if ((BufferMode == ReadBuffer) || SetBufferMode(ReadBuffer))
    {
        if ((int)(DataSize - Pos) >= numBytes)
        {
            memcpy(pdestBuffer, pBuffer + Pos, numBytes);
            Pos += numBytes;
            return numBytes;
        }

        int readBytes = DataSize - Pos;
        memcpy(pdestBuffer, pBuffer + Pos, readBytes);
        numBytes    -= readBytes;
        pdestBuffer += readBytes;
        Pos = DataSize;

        if (numBytes > FILEBUFFER_TOLERANCE)
        {
            numBytes = pFile->Read(pdestBuffer, numBytes);
            if (numBytes > 0)
            {
                FilePos += numBytes;
                Pos = DataSize = 0;
            }
            return readBytes + ((numBytes == -1) ? 0 : numBytes);
        }

        LoadBuffer();
        if ((int)(DataSize - Pos) < numBytes)
            numBytes = (int)DataSize - Pos;

        memcpy(pdestBuffer, pBuffer + Pos, numBytes);
        Pos += numBytes;
        return numBytes + readBytes;
    }
    int sz = pFile->Read(pdestBuffer, numBytes);
    if (sz > 0)
        FilePos += sz;
    return sz;
}

}
}   // namespace f4m_14239dee0
#pragma pop_macro("FILEBUFFER_SIZE")
#pragma pop_macro("FILEBUFFER_TOLERANCE")
