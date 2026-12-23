// src/f4staging/f4blk_142350000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14235e0f0
namespace f4m_14235e0f0 {
struct Object_14235e0f0;

extern void FUN_14235b340(Object_14235e0f0* object, void* arg2, void* arg3, void* arg4);
extern void FUN_14235dcf0(Object_14235e0f0* object, void* arg2, void* arg3, void* arg4);

struct Sub_14235e0f0 {
    uint8_t unk000[0x103];
    uint8_t flag103;                 
};

struct Object_14235e0f0 {
    uint8_t unk000[0x210];
    uint32_t mode210;                
    uint8_t unk214[0x4];
    void* handler218;                
    uint8_t unk220[0x88];
    Sub_14235e0f0* sub2a8;           
};

int FUN_142357b40(Object_14235e0f0* object);

void FUN_14235e0f0(Object_14235e0f0* object, void* arg2, void* arg3, void* arg4)
{
    if (FUN_142357b40(object) != 0)
        return;

    object->sub2a8->flag103 = 1;

    if (object->mode210 != 0)
    {
        object->handler218 = (void*)FUN_14235b340;
        FUN_14235b340(object, arg2, arg3, arg4);
    }
    else
    {
        object->handler218 = (void*)FUN_14235dcf0;
        FUN_14235dcf0(object, arg2, arg3, arg4);
    }
}
}   // namespace f4m_14235e0f0

// @f4 0x14235e750
namespace f4m_14235e750 {
void FUN_14235e180(void*, void*, void*, int);

void FUN_14235e750(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14235e180(apArg1, apArg2, apArg3, 0);
}
}   // namespace f4m_14235e750

// @f4 0x14235e760
namespace f4m_14235e760 {
void FUN_14235e750(void*, int, int);

void FUN_14235e760(void* apArg1)
{
    FUN_14235e750(apArg1, 0, 0);
}
}   // namespace f4m_14235e760

// @f4 0x14235e770
namespace f4m_14235e770 {
// Reasoned: FUN_14235e750 with no first value and the byte passed by address.
struct FUN_14235e770_Object
{
    void* FUN_14235e750(void* first, const uint8_t* value);
    void* FUN_14235e770(uint8_t value);
};

void* FUN_14235e770_Object::FUN_14235e770(uint8_t value)
{
    uint8_t copy = value;
    return FUN_14235e750(NULL, &copy);
}
}   // namespace f4m_14235e770

// @f4 0x14235e7f0
namespace f4m_14235e7f0 {
extern "C" {
    extern void* DAT_142d274a0;
    extern float DAT_142efffc0;
    extern void FUN_14235ec70(void* a);
}

struct RefCountImplCore_Scaleform {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" RefCountImplCore_Scaleform* FUN_14235e7f0(RefCountImplCore_Scaleform* self)
{
    self->vtable = &DAT_142d274a0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = 1;
    self->unk10 = nullptr;
    void* v = (void*)&DAT_142efffc0;
    self->vtable = v;
    FUN_14235ec70(self);
    return self;
}
}   // namespace f4m_14235e7f0

// @f4 0x14235e8f0
namespace f4m_14235e8f0 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;

struct FUN_14235e8f0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" FUN_14235e8f0_Struct* FUN_14235e8f0(FUN_14235e8f0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk10;
    if (ptr != nullptr) {
        FUN_14210ec90(ptr);
    }
    FUN_14210ead0(self);
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(&DAT_146577eb0);
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0xc]);
        func(mgr, self);
    }
    return self;
}
}   // namespace f4m_14235e8f0

// @f4 0x14235e940
namespace f4m_14235e940 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;

struct FUN_14235e8f0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" FUN_14235e8f0_Struct* FUN_14235e940(FUN_14235e8f0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk10;
    if (ptr != nullptr) {
        FUN_14210ec90(ptr);
    }
    FUN_14210ead0(self);
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(&DAT_146577eb0);
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0xc]);
        func(mgr, self);
    }
    return self;
}
}   // namespace f4m_14235e940

// @f4 0x14235e990
namespace f4m_14235e990 {
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142f00060;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* FUN_14235e990(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142f00060;
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_14235e990

// @f4 0x14235e9e0
namespace f4m_14235e9e0 {
// FUN_14235e9e0: calls virtual function 12 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235e9e0 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();  // 60
};

struct Object_14235e9e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235e9e0* inner;  // 10

    void FUN_14235e9e0();
};

void Object_14235e9e0::FUN_14235e9e0()
{
    inner->Unk0C();
}
}   // namespace f4m_14235e9e0

// @f4 0x14235e9f0
namespace f4m_14235e9f0 {
// Returns zero.
int FUN_14235e9f0() { return 0; }
}   // namespace f4m_14235e9f0

// @f4 0x14235ea00
namespace f4m_14235ea00 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void target();
};
struct Obj {
    char m_pad[0x10];
    Base* m_obj;
};

void FUN_14235ea00(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14235ea00

// @f4 0x14235ea10
namespace f4m_14235ea10 {
// Always false (a trivial override).
bool FUN_14235ea10()
{
    return false;
}
}   // namespace f4m_14235ea10

// @f4 0x14235ea20
namespace f4m_14235ea20 {
// The object reached through the field at 0x10 is polymorphic; the call is made
// through vtable slot 0x98 (index 19).
struct ForwardTarget {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void forward();
};

struct ForwardHolder {
    void* unused0;
    void* unused8;
    ForwardTarget* target;
};

void FUN_14235ea20(ForwardHolder* holder)
{
    holder->target->forward();
}
}   // namespace f4m_14235ea20

// @f4 0x14235ea30
namespace f4m_14235ea30 {
extern const void* const DAT_142f00060[];   // Scaleform::UnopenedFile vtable

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    struct AllocInfo;

    // src: Scaleform (MemoryHeap, slots up to Alloc)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(UPInt arena, void* sysAlloc);
        virtual void DestroyArena(UPInt arena);
        virtual bool ArenaIsEmpty(UPInt arena);
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
        virtual void SetLimitHandler(void* handler);
        virtual void SetLimit(UPInt newLimit);
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform (RefCountVImpl)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void Release();
    };

    // src: Scaleform (File interface)
    class File : public RefCountVImpl
    {
    public:
        virtual const char* GetFilePath();
        virtual bool IsValid();
        virtual bool IsWritable();
        virtual int Tell();
        virtual __int64 LTell();
        virtual int GetLength();
        virtual __int64 LGetLength();
        virtual int GetErrorCode();
        virtual int Write(const unsigned char* pbuffer, int numBytes);
        virtual int Read(unsigned char* pbuffer, int numBytes);
        virtual int SkipBytes(int numBytes);
        virtual int BytesAvailable();
        virtual bool Flush();
        virtual int Seek(int offset, int origin);
        virtual int SeekToBegin();
        virtual __int64 LSeek(__int64 offset, int origin);
        virtual bool ChangeSize(int newSize);
        virtual int CopyFromStream(File* pstream, int byteSize);
        virtual bool Close();

        void* operator new(size_t size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void*) {}
    };

    // src: Scaleform (UnopenedFile: placeholder file that is never valid)
    class __declspec(novtable) UnopenedFile : public RefCountImplCore
    {
    public:
        UnopenedFile() { *reinterpret_cast<const void* const**>(this) = DAT_142f00060; }

        void* operator new(size_t size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void*) {}
    };

    // src: Scaleform (DelegatedFile)
    class DelegatedFile : public File
    {
    public:
        File* pFile;   // 10  (Ptr<File>)
    };

    // src: PC_PDB_2019 0x14235ea30
    class SysFile : public DelegatedFile
    {
    public:
        virtual bool Close();
    };

    bool SysFile::Close()
    {
        if (IsValid())
        {
            pFile->Close();
            File* punopened = reinterpret_cast<File*>(new UnopenedFile);
            if (pFile)
                static_cast<RefCountVImpl*>(pFile)->Release();
            pFile = punopened;
            return true;
        }
        return false;
    }
}
}   // namespace f4m_14235ea30

// @f4 0x14235eac0
namespace f4m_14235eac0 {
// Always false (a trivial override).
bool FUN_14235eac0()
{
    return false;
}
}   // namespace f4m_14235eac0

// @f4 0x14235ead0
namespace f4m_14235ead0 {
// Always false (a trivial override).
bool FUN_14235ead0()
{
    return false;
}
}   // namespace f4m_14235ead0

// @f4 0x14235eae0
namespace f4m_14235eae0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void target();
};
struct Obj {
    char m_pad[0x10];
    Base* m_obj;
};

void FUN_14235eae0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14235eae0

// @f4 0x14235eaf0
namespace f4m_14235eaf0 {
int FUN_14235eaf0()
{
    return -1;
}
}   // namespace f4m_14235eaf0

// @f4 0x14235eb00
namespace f4m_14235eb00 {
// FUN_14235eb00: calls virtual function 13 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235eb00 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();  // 68
};

struct Object_14235eb00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235eb00* inner;  // 10

    void FUN_14235eb00();
};

void Object_14235eb00::FUN_14235eb00()
{
    inner->Unk0D();
}
}   // namespace f4m_14235eb00

// @f4 0x14235eb10
namespace f4m_14235eb10 {
// Always false (a trivial override).
bool FUN_14235eb10()
{
    return false;
}
}   // namespace f4m_14235eb10

// @f4 0x14235eb20
namespace f4m_14235eb20 {
// FUN_14235eb20: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235eb20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_14235eb20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235eb20* inner;  // 10

    void FUN_14235eb20();
};

void Object_14235eb20::FUN_14235eb20()
{
    inner->Unk08();
}
}   // namespace f4m_14235eb20

// @f4 0x14235eb30
namespace f4m_14235eb30 {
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
    virtual uint32_t unknown040();
};

struct Container
{
    uint8_t unknown000[0x10];
    VirtualObject* object;
};

uint32_t FUN_14235eb30(Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        return object->unknown040();
    return 0x1001;
}
}   // namespace f4m_14235eb30

// @f4 0x14235eb50
namespace f4m_14235eb50 {
// Returns the fixed value 0x1001; what the value means is not known yet.
int FUN_14235eb50()
{
    return 0x1001;
}
}   // namespace f4m_14235eb50

// @f4 0x14235eb60
namespace f4m_14235eb60 {
// FUN_14235eb60: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235eb60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_14235eb60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235eb60* inner;  // 10

    void FUN_14235eb60();
};

void Object_14235eb60::FUN_14235eb60()
{
    inner->Unk01();
}
}   // namespace f4m_14235eb60

// @f4 0x14235eb70
namespace f4m_14235eb70 {
// Returns zero.
int FUN_14235eb70() { return 0; }
}   // namespace f4m_14235eb70

// @f4 0x14235eb80
namespace f4m_14235eb80 {
// Returns zero.
int FUN_14235eb80() { return 0; }
}   // namespace f4m_14235eb80

// @f4 0x14235eb90
namespace f4m_14235eb90 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_14235eb90() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_14235eb90() const
{
    return part && part->Check();
}
}   // namespace f4m_14235eb90

// @f4 0x14235ebc0
namespace f4m_14235ebc0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_14235ebc0() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_14235ebc0() const
{
    return part && part->Check();
}
}   // namespace f4m_14235ebc0

// @f4 0x14235ebf0
namespace f4m_14235ebf0 {
// Always false (a trivial override).
bool FUN_14235ebf0()
{
    return false;
}
}   // namespace f4m_14235ebf0

// @f4 0x14235ec00
namespace f4m_14235ec00 {
// FUN_14235ec00: calls virtual function 3 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ec00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_14235ec00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ec00* inner;  // 10

    void FUN_14235ec00();
};

void Object_14235ec00::FUN_14235ec00()
{
    inner->Unk03();
}
}   // namespace f4m_14235ec00

// @f4 0x14235ec10
namespace f4m_14235ec10 {
// Always false (a trivial override).
bool FUN_14235ec10()
{
    return false;
}
}   // namespace f4m_14235ec10

// @f4 0x14235ec20
namespace f4m_14235ec20 {
// Returns zero.
int FUN_14235ec20() { return 0; }
}   // namespace f4m_14235ec20

// @f4 0x14235ec30
namespace f4m_14235ec30 {
// FUN_14235ec30: calls virtual function 15 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ec30 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();  // 78
};

struct Object_14235ec30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ec30* inner;  // 10

    void FUN_14235ec30();
};

void Object_14235ec30::FUN_14235ec30()
{
    inner->Unk0F();
}
}   // namespace f4m_14235ec30

// @f4 0x14235ec40
namespace f4m_14235ec40 {
// Returns the not-found marker used by the lookups of this file.
int64_t FUN_14235ec40(void)
{
    return -1;
}
}   // namespace f4m_14235ec40

// @f4 0x14235ec50
namespace f4m_14235ec50 {
// FUN_14235ec50: calls virtual function 5 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ec50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_14235ec50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ec50* inner;  // 10

    void FUN_14235ec50();
};

void Object_14235ec50::FUN_14235ec50()
{
    inner->Unk05();
}
}   // namespace f4m_14235ec50

// @f4 0x14235ec60
namespace f4m_14235ec60 {
// Returns zero.
int FUN_14235ec60() { return 0; }
}   // namespace f4m_14235ec60

// @f4 0x14235ec70
namespace f4m_14235ec70 {
// Scaleform's global heap: slot 10 allocates.  src: modding community (Scaleform::MemoryHeap)
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Alloc(size_t size, void* info);
};
extern MemoryHeap* DAT_146577eb0;

namespace Scaleform {
// src: RTTI
class RefCountImplCore {
public:
    RefCountImplCore() : refCount(1) {}
    virtual ~RefCountImplCore();
    volatile int refCount;  // updated atomically by AddRef/Release
};
}

// Vtable of the placeholder object stored when loading fails (0x142f00060, no RTTI of its own).
extern void* DAT_142f00060[];

// The placeholder: a bare reference count whose constructor installs the placeholder vtable.
class EmptyRefCounted : public Scaleform::RefCountImplCore {
public:
    EmptyRefCounted() { *(void***)this = DAT_142f00060; }
};

// A loaded object: slot 2 reports whether it is usable.
class Loaded {
public:
    virtual void v00();
    virtual void v01();
    virtual bool IsValid();
};

Loaded* FUN_14241c400(void* source, uint32_t flags, int mode);
void FUN_14210ec90(Loaded* object);
Loaded* FUN_14239d910(void* memory, Loaded* inner);

struct Loader {
    uint8_t pad[0x10];
    Loaded* object;

    void Set(Loaded* value)
    {
        if (object)
            FUN_14210ec90(object);
        object = value;
    }
};

// Loads the object; with flag 0x20 the result is wrapped in a 0x38-byte holder. On failure an empty
// placeholder is stored and false returned.
bool FUN_14235ec70(Loader* self, void* source, uint32_t flags, int mode)
{
    self->Set(FUN_14241c400(source, flags, mode));
    if (self->object && self->object->IsValid()) {
        if (flags & 0x20) {
            void* memory = DAT_146577eb0->Alloc(0x38, 0);
            self->Set(memory ? FUN_14239d910(memory, self->object) : 0);
        }
        return true;
    }
    void* memory = DAT_146577eb0->Alloc(0x10, 0);
    self->Set(memory ? (Loaded*)new (memory) EmptyRefCounted : 0);
    return false;
}
}   // namespace f4m_14235ec70

// @f4 0x14235ed80
namespace f4m_14235ed80 {
int FUN_14235ed80()
{
    return -1;
}
}   // namespace f4m_14235ed80

// @f4 0x14235ed90
namespace f4m_14235ed90 {
// FUN_14235ed90: calls virtual function 14 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235ed90 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();  // 70
};

struct Object_14235ed90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235ed90* inner;  // 10

    void FUN_14235ed90();
};

void Object_14235ed90::FUN_14235ed90()
{
    inner->Unk0E();
}
}   // namespace f4m_14235ed90

// @f4 0x14235eda0
namespace f4m_14235eda0 {
// Always returns -1.
int32_t FUN_14235eda0()
{
    return -1;
}
}   // namespace f4m_14235eda0

// @f4 0x14235edb0
namespace f4m_14235edb0 {
// FUN_14235edb0: calls virtual function 11 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235edb0 {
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
    virtual void Unk0A();
    virtual void Unk0B();  // 58
};

struct Object_14235edb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235edb0* inner;  // 10

    void FUN_14235edb0();
};

void Object_14235edb0::FUN_14235edb0()
{
    inner->Unk0B();
}
}   // namespace f4m_14235edb0

// @f4 0x14235edc0
namespace f4m_14235edc0 {
// Returns zero.
int FUN_14235edc0() { return 0; }
}   // namespace f4m_14235edc0

// @f4 0x14235edd0
namespace f4m_14235edd0 {
// FUN_14235edd0: calls virtual function 4 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_14235edd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_14235edd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_14235edd0* inner;  // 10

    void FUN_14235edd0();
};

void Object_14235edd0::FUN_14235edd0()
{
    inner->Unk04();
}
}   // namespace f4m_14235edd0

// @f4 0x14235ede0
namespace f4m_14235ede0 {
// Returns zero.
int FUN_14235ede0() { return 0; }
}   // namespace f4m_14235ede0

// @f4 0x14235edf0
namespace f4m_14235edf0 {
int FUN_14235edf0()
{
    return -1;
}
}   // namespace f4m_14235edf0

// @f4 0x14235ee00
namespace f4m_14235ee00 {
void FUN_14293766c();

void FUN_14235ee00(void)
{
    FUN_14293766c();
    return;
}
}   // namespace f4m_14235ee00

// @f4 0x14235ee10
namespace f4m_14235ee10 {
void FUN_142937666();

void FUN_14235ee10(void)
{
    FUN_142937666();
    return;
}
}   // namespace f4m_14235ee10

// @f4 0x14235ee20
namespace f4m_14235ee20 {
extern const __m128 DAT_1438a04c0;

__m128 FUN_14235ee20()
{
    return DAT_1438a04c0;
}
}   // namespace f4m_14235ee20

// @f4 0x14235ee30
namespace f4m_14235ee30 {
// A node of a singly linked list of typed entries: the type comes from the second virtual function.
struct ListEntry_14235ee30
{
	virtual ~ListEntry_14235ee30();
	virtual int GetType() const;

	ListEntry_14235ee30* m_next;  // 08
};

// The list: its first entry.
struct EntryList_14235ee30
{
	ListEntry_14235ee30* m_head;  // 00

	ListEntry_14235ee30* FUN_14235ee30() const;
};

// Returns the first entry of type 1, or none.
ListEntry_14235ee30* EntryList_14235ee30::FUN_14235ee30() const
{
	ListEntry_14235ee30* entry = m_head;
	while (entry && entry->GetType() != 1)
		entry = entry->m_next;
	return entry;
}
}   // namespace f4m_14235ee30

// @f4 0x14235ee60
namespace f4m_14235ee60 {
// A node of a singly linked list of typed entries: the type comes from the second virtual function.
struct ListEntry_14235ee30
{
	virtual ~ListEntry_14235ee30();
	virtual int GetType() const;

	ListEntry_14235ee30* m_next;  // 08
};

// The list: its first entry.
struct EntryList_14235ee60
{
	ListEntry_14235ee30* m_head;  // 00

	ListEntry_14235ee30* FUN_14235ee60() const;
};

// Returns the first entry of type 3, or none.
ListEntry_14235ee30* EntryList_14235ee60::FUN_14235ee60() const
{
	ListEntry_14235ee30* entry = m_head;
	while (entry && entry->GetType() != 3)
		entry = entry->m_next;
	return entry;
}
}   // namespace f4m_14235ee60

// @f4 0x14235ee90
namespace f4m_14235ee90 {
class ListNode
{
public:
	virtual void Unk00();
	virtual int32_t GetType() const;  // 08

	ListNode* next;  // 08
};

// src: reasoned - first node of type 4 in the list, or null.
struct NodeList
{
	ListNode* FUN_14235ee90() const;

	ListNode* head;  // 00
};

ListNode* NodeList::FUN_14235ee90() const
{
	ListNode* node = head;
	while (node && node->GetType() != 4)
		node = node->next;
	return node;
}
}   // namespace f4m_14235ee90
