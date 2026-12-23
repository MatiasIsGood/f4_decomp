// src/f4staging/f4blk_142410000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <errno.h>
#include <stdio.h>
#include <stdint.h>

// @f4 0x14241c0b0
namespace f4m_14241c0b0 {
struct DriveErrorMode_14241c0b0
{
    uint32_t active;
    uint32_t previousMode;
};

DriveErrorMode_14241c0b0* FUN_14241c0b0(DriveErrorMode_14241c0b0* state, const char* path)
{
    if (path != 0 && path[0] != 0 && path[1] == ':')
    {
        state->active = 1;
        state->previousMode = SetErrorMode(1);
    }
    else
    {
        state->active = 0;
    }
    return state;
}
}   // namespace f4m_14241c0b0

// @f4 0x14241c100
namespace f4m_14241c100 {
// Class vftable, addressed directly (checker compares resolved addresses).
extern char DAT_142f1a690;

// Stand-ins (Q5 flagged until include/ has the classes).
struct RefCnt14241c100 {
    void* unk00;
    long refc;          // +0x08
};

class Glob14241c100 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
};

extern Glob14241c100* DAT_146577eb0;

class Cls14241c100 {
public:
    void* vtbl;         // +0x00
    void* unk08;        // +0x08
    uint64_t f10;       // +0x10
    uint8_t f18;        // +0x18

    void FUN_14241c100();
};

extern void FUN_14241c2a0(Cls14241c100*);
extern void FUN_14210ead0(Cls14241c100*);

void Cls14241c100::FUN_14241c100()
{
    vtbl = &DAT_142f1a690;
    if (f18) {
        FUN_14241c2a0(this);
    }
    uint64_t p = f10 & ~(uint64_t)3;
    if (_InterlockedDecrement(&((RefCnt14241c100*)p)->refc) == 0) {
        DAT_146577eb0->Slot12();
    }
    FUN_14210ead0(this);
}
}   // namespace f4m_14241c100

// @f4 0x14241c170
namespace f4m_14241c170 {
// The reference count block an intrusive pointer points at.  src: reasoned name
struct RefCount {
    uint8_t m_pad00[8];
    long m_count;  // +0x08
};

// The engine allocator reached through its global instance.  src: reasoned name
class Allocator {
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Free(void* pointer);  // vtable slot 0x60

    uint8_t m_pad08[8];
};

// The destructed object.  src: reasoned name
struct RefObject {
    void* m_vtbl;        // +0x00
    uint8_t m_pad08[8];
    uintptr_t m_ref;     // +0x10
    uint8_t m_bool18;    // +0x18
};

// The derived vtable installed before the members are torn down.
// src: reasoned name
extern "C" uint8_t DAT_142f1a690[];
// The engine allocator singleton.  src: reasoned name
extern "C" Allocator* DAT_146577eb0;

// Releases the object's optional resource.  src: reasoned name
extern "C" void FUN_14241c2a0(RefObject* self);
// Runs the base class destructor.  src: reasoned name
extern "C" void FUN_14210ead0(RefObject* self);

// Tears the object down and optionally frees its storage.  src: reasoned name
void* DestroyObject(RefObject* self, uint32_t flags)
{
    self->m_vtbl = DAT_142f1a690;

    if (self->m_bool18)
        FUN_14241c2a0(self);

    RefCount* ref = (RefCount*)(self->m_ref & ~(uintptr_t)3);
    if (_InterlockedDecrement(&ref->m_count) == 0)
        DAT_146577eb0->Free(ref);

    FUN_14210ead0(self);

    if (flags & 1)
        DAT_146577eb0->Free(self);

    return self;
}
}   // namespace f4m_14241c170

// @f4 0x14241c1e0
namespace f4m_14241c1e0 {
// _errno (direct CRT call, not through the import table)
int* FUN_142936d86();

class FileStream_14241c1e0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int64_t GetPosition();      // +0x28
    virtual void v06();
    virtual int64_t GetEnd();           // +0x38

    int64_t FUN_14241c1e0();

    char pad08[0x2c - 8];
    int32_t error;                      // 0x2c
};

int64_t FileStream_14241c1e0::FUN_14241c1e0()
{
    int64_t start = GetPosition();
    int64_t end = GetEnd();
    int code;
    if (start != -1 && end != -1)
    {
        code = 0;
        error = code;
        return end - start;
    }
    if (*FUN_142936d86() == ENOENT)
        code = 0x1001;
    else if (*FUN_142936d86() == EACCES || *FUN_142936d86() == EPERM)
        code = 0x1002;
    else
        code = (*FUN_142936d86() == ENOSPC) + 0x1003;
    error = code;
    return 0;
}
}   // namespace f4m_14241c1e0

// @f4 0x14241c290
namespace f4m_14241c290 {
struct Record_14241c290
{
    unsigned __int64 field00, field08, field10, field18, field20;
    unsigned int field28;
    unsigned int state;
};

// src: reasoned - assigns state 0x1003 and returns false.
bool SetRecordState1003(Record_14241c290* record)
{
    record->state = 0x1003;
    return false;
}
}   // namespace f4m_14241c290

// @f4 0x14241c2a0
namespace f4m_14241c2a0 {
int FUN_142936c9e(FILE* file);
int* FUN_142936d86();

struct FileStream {
    const void* dispatch;
    void* path;
    uint64_t flags;
    bool open;
    FILE* file;
    uint32_t mode;
    uint32_t error;
};

static inline uint32_t CloseError()
{
    if (*FUN_142936d86() == ENOENT)
        return 0x1001;
    if (*FUN_142936d86() == EACCES || *FUN_142936d86() == EPERM)
        return 0x1002;
    return *FUN_142936d86() == ENOSPC ? 0x1004 : 0x1003;
}

bool FUN_14241c2a0(FileStream* stream)
{
    if (FUN_142936c9e(stream->file) != 0) {
        stream->error = CloseError();
        return false;
    }

    stream->open = false;
    stream->file = 0;
    stream->error = 0;
    return true;
}
}   // namespace f4m_14241c2a0

// @f4 0x14241c400
namespace f4m_14241c400 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14241c400 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142f1a690[];
uint8_t* FUN_142122aa0(uint8_t*, uint8_t*);
void FUN_14241caa0(uint8_t*);

struct Vol14241c400_0_uint64_t
{
    uint64_t volatile f;
};

uint8_t* FUN_14241c400(uint8_t* a0, int32_t a1, int32_t a2)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    t0 = DAT_146577eb0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x38, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        ((Vol14241c400_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142d274a0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142f1a690;
        FUN_142122aa0((uint8_t*)(r2 + (uint64_t)0x10), a0);
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x28) = (uint32_t)a1;
        FUN_14241caa0((uint8_t*)r2);
        return (uint8_t*)r2;
    } else {
        return (uint8_t*)(uint64_t)0;
    }
}
}   // namespace f4m_14241c400

// @f4 0x14241c490
namespace f4m_14241c490 {
// src: PC_PDB_2019 0x14241c490

class FileObject {
public:
    char m_pad[56];
};

class MemoryHeap {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void* Alloc(unsigned long long size, unsigned int alignment);
};

extern MemoryHeap* DAT_146577eb0;
extern void* FUN_14241bfc0(void* self, struct _iobuf* file, char const* path, int closeFd);

namespace Scaleform {
    class File;

    File* FileFILEOpen(struct _iobuf* file, char const* path, int closeFd) {
        void* memory = DAT_146577eb0->Alloc(sizeof(FileObject), 0);
        if (memory)
            return static_cast<File*>(FUN_14241bfc0(memory, file, path, closeFd));
        return 0;
    }
}
}   // namespace f4m_14241c490

// @f4 0x14241c500
namespace f4m_14241c500 {
uint64_t FUN_142936dc2(uint64_t);

bool FUN_14241c500(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult1 = FUN_142936dc2(value1);
    return static_cast<uint32_t>(callResult1) == 0;
}
}   // namespace f4m_14241c500

// @f4 0x14241c520
namespace f4m_14241c520 {
struct Record_14241c520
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
};
int FUN_14241c520(const Record_14241c520* record)
{
    return record->unk2c;
}
}   // namespace f4m_14241c520

// @f4 0x14241c530
namespace f4m_14241c530 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};



unsigned __int64 FUN_14241c530(Object* apThis)
{

	return (apThis->u10 & 0xfffffffffffffffc) + 0xc;
}
}   // namespace f4m_14241c530

// @f4 0x14241c610
namespace f4m_14241c610 {
struct Interface_14241c610 {
    virtual int unk00() = 0;
    virtual int unk08() = 0;
    virtual int unk10() = 0;
    virtual int unk18() = 0;
    virtual int unk20() = 0;
    virtual int unk28() = 0;
    virtual int unk30() = 0;
    virtual int unk38() = 0;
    virtual int unk40() = 0;
    virtual int unk48() = 0;
    virtual int unk50() = 0;
    virtual int unk58() = 0;
    virtual int unk60() = 0;
    virtual int unk68() = 0;
    virtual int unk70(int a, int b) = 0;
};

int FUN_14241c610(Interface_14241c610* self)
{
    int first = self->unk20();
    if (first >= 0)
    {
        self->unk70(0, 2);
        int second = self->unk20();
        self->unk70(first, 0);
        return second;
    }
    return -1;
}
}   // namespace f4m_14241c610

// @f4 0x14241c680
namespace f4m_14241c680 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_14241c680(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14241c680

// @f4 0x14241c690
namespace f4m_14241c690 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned char V2();
	char pad08[0x20];
	unsigned char u28;
};



unsigned char FUN_14241c690(Object* apThis)
{
	unsigned char r0 = apThis->V2();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	if ((apThis->u28 & 2))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14241c690

// @f4 0x14241c6c0
namespace f4m_14241c6c0 {
class DispatchInterface14241c6c0_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

int64_t FUN_14241c6c0(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14241c6c0_7*>(arg1)->Invoke();
    return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)));
}
}   // namespace f4m_14241c6c0

// @f4 0x14241c6e0
namespace f4m_14241c6e0 {
class DispatchInterface14241c6e0_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke() = 0;
};

int64_t FUN_14241c6e0(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14241c6e0_7*>(arg1)->Invoke();
    return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)));
}
}   // namespace f4m_14241c6e0

// @f4 0x14241c700
namespace f4m_14241c700 {
extern "C" int FUN_142937828(void* stream);
extern "C" int* FUN_142936d86();

namespace Scaleform
{
class File
{
public:
    virtual ~File() {}
};

class String
{
public:
    uint8_t data[8];
};

class FILEFile : public File
{
public:
    String FileName;
    bool Opened;
    uint8_t pad19[7];
    uint8_t pad20[8];
    void* fs;
    int OpenFlags;
    int ErrorCode;
    int LastOp;

    virtual __int64 LTell();
};
}

// src: PC_PDB_2019 0x14241c700
__int64 Scaleform::FILEFile::LTell()
{
    __int64 result = FUN_142937828(fs);
    if (result < 0)
    {
        int errorCode;
        if (*FUN_142936d86() == 2)
        {
            errorCode = 0x1001;
        }
        else if (*FUN_142936d86() == 0xd || *FUN_142936d86() == 1)
        {
            errorCode = 0x1002;
        }
        else
        {
            errorCode = 0x1003 + (*FUN_142936d86() == 0x1c);
        }
        ErrorCode = errorCode;
    }
    return result;
}
}   // namespace f4m_14241c700

// @f4 0x14241c790
namespace f4m_14241c790 {
void FUN_142936dc2(uint64_t);
uint64_t FUN_14293781c(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142936d86();

uint64_t FUN_14241c790(int64_t argument1,uint64_t argument2,int argument3)

{
  uint64_t value1;
  int *destination2;
  int value3;
  
  if (1 < *(uint32_t *)(argument1 + 0x30)) {
    FUN_142936dc2((uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  }
  *(uint32_t *)(argument1 + 0x30) = 1;
  value1 = FUN_14293781c((uint64_t)(argument2),(uint64_t)(1),(uint64_t)((int64_t)argument3),(uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  if ((int)value1 < argument3) {
    destination2 = (int *)FUN_142936d86();
    if (*destination2 == 2) {
      value3 = 0x1001;
    }
    else {
      destination2 = (int *)FUN_142936d86();
      if ((*destination2 == 0xd) || (destination2 = (int *)FUN_142936d86(), *destination2 == 1)) {
        value3 = 0x1002;
      }
      else {
        destination2 = (int *)FUN_142936d86();
        value3 = (*destination2 == 0x1c) + 0x1003;
      }
    }
    *(int *)(argument1 + 0x2c) = value3;
    return value1 & 0xffffffff;
  }
  return value1;
}
}   // namespace f4m_14241c790

// @f4 0x14241c830
namespace f4m_14241c830 {
uint64_t FUN_142936d86();

uint32_t FUN_14241c830()
{
    const uint64_t callResult41 = FUN_142936d86();
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(callResult41);
    if (!(value91 != 2)) {
        return 0x1001;
    } else {
        const uint64_t callResult241 = FUN_142936d86();
        const uint32_t value291 = *reinterpret_cast<const uint32_t*>(callResult241);
        if (!(value291 == 13)) {
            const uint64_t callResult341 = FUN_142936d86();
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(callResult341);
            if (!(value391 == 1)) {
                const uint64_t callResult441 = FUN_142936d86();
                const uint32_t value511 = *reinterpret_cast<const uint32_t*>(callResult441);
                return static_cast<uint32_t>(static_cast<uint8_t>(value511 == 0x1c) + 0x1003);
            } else {
                return 0x1002;
            }
        } else {
            return 0x1002;
        }
    }
}
}   // namespace f4m_14241c830

// @f4 0x14241c880
namespace f4m_14241c880 {
int FUN_142937822(void* stream, int offset, int whence);

namespace Scaleform
{
class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();

    int RefCount;  // 0x08
};

class FILEFile : public File
{
public:
    // Moves the file position; returns the new position or -1 on failure.
    // src: PC_PDB_2019 0x14241c880
    virtual int Seek(int offset, int origin);

    char* FileName;  // 0x10, a Scaleform::String in the original layout
    bool Opened;     // 0x18
    char pad19[7];   // 0x19
    void* fs;        // 0x20, the C file handle
    int OpenFlags;   // 0x28
    int ErrorCode;   // 0x2c
    int LastOp;      // 0x30
};
}  // namespace Scaleform

int Scaleform::FILEFile::Seek(int offset, int origin)
{
    int whence = 0;
    switch (origin)
    {
    case 1:
        whence = 1;
        goto Seek;
    case 2:
        whence = 2;
        goto Seek;
    case 0:
        goto Tell;
    }
Tell:
    // An absolute seek to the current position needs no system call.
    if (offset == Tell())
        return Tell();
Seek:
    if (FUN_142937822(fs, offset, whence) != 0)
        return -1;
    return Tell();
}
}   // namespace f4m_14241c880

// @f4 0x14241c900
namespace f4m_14241c900 {
// The object's vtable, addressed by the two slots the game calls.  src: reasoned name
struct ObjectVtable {
    void* pad00[5];
    int64_t (*getFirst)(void* self);                              // +0x28
    void* pad30[9];
    int64_t (*getSecond)(void* self, int64_t arg, int64_t flag);  // +0x78
};

// The object whose two positions are compared.  src: reasoned name
struct PositionObject {
    ObjectVtable* vtable;   // +0x00
};

// Returns the distance between the two positions, or -1 when either is unknown.
int FUN_14241c900(PositionObject* self, int32_t arg)
{
    int64_t first = self->vtable->getFirst(self);
    int64_t second = self->vtable->getSecond(self, arg, 1);

    if (first == -1 || second == -1)
        return -1;

    return (int)(second - first);
}
}   // namespace f4m_14241c900

// @f4 0x14241c970
namespace f4m_14241c970 {
long FUN_142937828(FILE* file);
int* FUN_142936d86();

enum StreamError
{
    MissingFile = 0x1001,
    AccessDenied = 0x1002,
    IoError = 0x1003,
    OutOfSpace = 0x1004
};

struct FileStream
{
    uint8_t streamState[0x20];
    FILE* file;
    uint32_t mode;
    StreamError error;

    long FUN_14241c970();
};

inline StreamError CurrentStreamError()
{
    if (*FUN_142936d86() == ENOENT)
        return MissingFile;
    if (*FUN_142936d86() == EACCES || *FUN_142936d86() == EPERM)
        return AccessDenied;
    return *FUN_142936d86() == ENOSPC ? OutOfSpace : IoError;
}

long FileStream::FUN_14241c970()
{
    const long position = FUN_142937828(file);
    if (position < 0)
        error = CurrentStreamError();
    return position;
}
}   // namespace f4m_14241c970

// @f4 0x14241ca00
namespace f4m_14241ca00 {
void FUN_142936dc2(uint64_t);
uint64_t FUN_142936dec(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142936d86();

uint64_t FUN_14241ca00(int64_t argument1,uint64_t argument2,int argument3)

{
  uint64_t value1;
  int *destination2;
  int value3;
  
  if ((*(uint32_t *)(argument1 + 0x30) & 0xfffffffd) != 0) {
    FUN_142936dc2((uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  }
  *(uint32_t *)(argument1 + 0x30) = 2;
  value1 = FUN_142936dec((uint64_t)(argument2),(uint64_t)(1),(uint64_t)((int64_t)argument3),(uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  if ((int)value1 < argument3) {
    destination2 = (int *)FUN_142936d86();
    if (*destination2 == 2) {
      value3 = 0x1001;
    }
    else {
      destination2 = (int *)FUN_142936d86();
      if ((*destination2 == 0xd) || (destination2 = (int *)FUN_142936d86(), *destination2 == 1)) {
        value3 = 0x1002;
      }
      else {
        destination2 = (int *)FUN_142936d86();
        value3 = (*destination2 == 0x1c) + 0x1003;
      }
    }
    *(int *)(argument1 + 0x2c) = value3;
    return value1 & 0xffffffff;
  }
  return value1;
}
}   // namespace f4m_14241ca00

// @f4 0x14241cc80
namespace f4m_14241cc80 {
void FUN_142936d38(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14241cc80(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = 0;
    FUN_142936d38((arg0 + 0x8), 0, 0x200);
    return arg0;
}
}   // namespace f4m_14241cc80

// @f4 0x14241ccf0
namespace f4m_14241ccf0 {
// src: reasoned - rounds up using the supplied alignment mask.
unsigned __int64 RoundUpByMask(unsigned __int64 value, unsigned __int64 mask)
{
    return (value + mask) & ~mask;
}
}   // namespace f4m_14241ccf0

// @f4 0x14241cd00
namespace f4m_14241cd00 {
struct Record_14241cd00
{
    unsigned __int64 field00;
    unsigned __int64 taggedValue;
};

// src: reasoned - removes the low four tag bits from the stored value.
unsigned __int64 GetValueWithoutLowTags(const Record_14241cd00* record)
{
    return record->taggedValue & ~15ULL;
}
}   // namespace f4m_14241cd00

// @f4 0x14241cd10
namespace f4m_14241cd10 {
// Returns the stored pointer with its low tag bits cleared, i.e. rounded down
// to a 16-byte boundary.
void* FUN_14241cd10(void* const* p)
{
    return (void*)((uintptr_t)*p & ~(uintptr_t)0xF);
}
}   // namespace f4m_14241cd10

// @f4 0x14241cd20
namespace f4m_14241cd20 {
struct Source
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint32_t unknown008;
    uint8_t unknown00c[4];
};

uint64_t FUN_14241cd20(Source* source)
{
    uint64_t high = source[-1].unknown008 & 0xf;
    uint64_t low = source[-1].unknown000 & 0xf;
    return (high << 4) | low;
}
}   // namespace f4m_14241cd20

// @f4 0x14241cd40
namespace f4m_14241cd40 {
uint64_t FUN_14241cd40(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 - 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 - 0x10);
    return (((static_cast<uint64_t>((value1 & 15)) << 4) | static_cast<uint64_t>((value2 & 15))) << 4);
}
}   // namespace f4m_14241cd40

// @f4 0x14241cd60
namespace f4m_14241cd60 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp, ListBinMH::Merge (SF_64BIT_POINTERS)
// src: PC_PDB_2019 0x14241cd60
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

namespace Scaleform {

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
{
    return (a < b) ? a : b;
}
}

namespace HeapMH {

struct PageMH
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
    };
    void* pPrev;
    void* pNext;
    void* pHeap;
    UByte* Start;
};

struct BinNodeMH
{
    enum { MinBlocks = 2 };
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;

    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }

    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }

    UPInt GetPrevBlocks() const
    {
        const UPInt* tail  = ((const UPInt*)this) - 2;
        return (tail[0] & 0xF) | ((tail[1] & 0xF) << 4);
    }

    UPInt GetPrevBytes() const
    {
        return GetPrevBlocks() << PageMH::UnitShift;
    }

    void SetBlocks(UPInt blocks)
    {
        UPInt bytes = blocks << PageMH::UnitShift;
        UPInt* tail  = ((UPInt*)this) + bytes / sizeof(UPInt) - 2;
        tail[0] = Prev = (Prev & ~UPInt(0xF)) | (blocks & 0xF);
        tail[1] = Next = (Next & ~UPInt(0xF)) | (blocks >> 4);
    }

    void SetPage(PageMH* page)
    {
        if (GetBlocks() > MinBlocks)
            Page = page;
    }

    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }

    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};

struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };

    void        Pull(UByte* node);
    void        Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page);

private:
    void        pushNode(UPInt idx, BinNodeMH* node);
    BinNodeMH*  getPrevAdjacent(UByte* node) const;
    BinNodeMH*  getNextAdjacent(UByte* node) const;

    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};

inline void ListBinMH::pushNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (root)
    {
        node->SetPrev(root);
        node->SetNext(root->GetNext());
        root->GetNext()->SetPrev(node);
        root->SetNext(node);
    }
    else
    {
        node->SetPrev(node);
        node->SetNext(node);
    }
    Roots[idx] = node;
    Mask |= UPInt(1) << idx;
}

inline BinNodeMH* ListBinMH::getPrevAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node - ((BinNodeMH*)node)->GetPrevBytes());
}

inline BinNodeMH* ListBinMH::getNextAdjacent(UByte* node) const
{
    return (BinNodeMH*)(node + ((BinNodeMH*)node)->GetBytes());
}

void ListBinMH::Merge(UByte* node, UPInt bytes, bool left, bool right, PageMH* page)
{
    BinNodeMH* mergeNode = (BinNodeMH*)node;
    UPInt      mergeSize = bytes >> PageMH::UnitShift;

    mergeNode->SetBlocks(mergeSize);
    if (left)
    {
        mergeNode  = getPrevAdjacent(node);
        mergeSize += mergeNode->GetBlocks();
        Pull((UByte*)mergeNode);
    }
    if (right)
    {
        BinNodeMH* nextAdjacent = getNextAdjacent(node);
        mergeSize += nextAdjacent->GetBlocks();
        Pull((UByte*)nextAdjacent);
    }
    mergeNode->SetBlocks(mergeSize);
    mergeNode->SetPage(page);
    pushNode(Alg::Min<UPInt>(mergeSize-1, BinSize-1), mergeNode);
}

}}
}   // namespace f4m_14241cd60

// @f4 0x14241cf40
namespace f4m_14241cf40 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on pullNode (kernel/heapmh/heapmh_freebin.cpp:58).
// src: PC_PDB_2019 0x14241cf40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        Pull(UByte* node);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace HeapMH {
__forceinline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
void ListBinMH::Pull(UByte* node)
{
    BinNodeMH* tn = (BinNodeMH*)node;
    UPInt blocks = tn->GetBlocks();
    pullNode(Alg::Min<UPInt>(blocks-1, BinSize-1), tn);
}
}}
}   // namespace f4m_14241cf40
