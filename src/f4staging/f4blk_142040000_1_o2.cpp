// src/f4staging/f4blk_142040000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142041010
namespace f4m_142041010 {
void FUN_140003110(void *object);

extern void *DAT_142eae6e8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142041010(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eae6e8;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142041010

// @f4 0x142041040
namespace f4m_142041040 {
void FUN_142041150(void*, void*, void*);

void FUN_142041040(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_142041150(apArg2, apArg3, apArg3);
}
}   // namespace f4m_142041040

// @f4 0x142041050
namespace f4m_142041050 {
class PinnedArrayAllocator;
void FUN_14212bd50(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_142041050();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_142041050()
{
    FUN_14212bd50(allocator);
}
}   // namespace f4m_142041050

// @f4 0x142041060
namespace f4m_142041060 {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
    bool operator!=(const T* other) const { return pObject != other; }
};
namespace GFx {
class LoadProcess;
struct TagInfo;
typedef void (*TagLoader)(LoadProcess*, const TagInfo&);
extern "C" TagLoader DAT_143867cf0[92], DAT_143867fd0[10];
class LoaderImpl {
    static TagLoader FindTagLoader(unsigned tag) {
        if (tag < 92)
            return DAT_143867cf0[tag];
        if (tag >= 1000 && tag < 1010)
            return DAT_143867fd0[tag - 1000];
        return 0;
    }
public:
    bool CheckTagLoader(unsigned tag) const { return FindTagLoader(tag) != 0; }
};
class Loader {
    Ptr<LoaderImpl> pImpl;
protected:
    virtual bool CheckTagLoader(int tag) const;
};

// src: PC_PDB_2019 0x142041060
bool Loader::CheckTagLoader(int tag) const
{
    return pImpl != 0 ? pImpl->CheckTagLoader(tag) : 0;
}
}}
}   // namespace f4m_142041060

// @f4 0x1420410c0
namespace f4m_1420410c0 {
namespace Scaleform { namespace GFx {
class LoadProcess;
struct TagInfo;
typedef void (*TagLoader)(LoadProcess*, const TagInfo&);
extern "C" TagLoader DAT_143867cf0[92], DAT_143867fd0[10];
class LoaderImpl {
    static TagLoader FindTagLoader(unsigned tag) {
        if (tag < 92)
            return DAT_143867cf0[tag];
        if (tag >= 1000 && tag < 1010)
            return DAT_143867fd0[tag - 1000];
        return 0;
    }
public:
    bool CheckTagLoader(unsigned tag) const;
};

// src: PC_PDB_2019 0x1420410c0
bool LoaderImpl::CheckTagLoader(unsigned tag) const
{
    return FindTagLoader(tag) != 0;
}
}}
}   // namespace f4m_1420410c0

// @f4 0x142041120
namespace f4m_142041120 {
namespace Scaleform {
namespace GFx {

class LoaderImpl;
class MovieDef;

// A movie loader: its implementation at 0x8, default load flags at 0x18.  src: modding community (CommonLibF4 Scaleform::GFx::Loader)
class Loader {
public:
    MovieDef* CreateMovie(const char* filename, uint32_t loadConstants, uint64_t memoryArena);

    void* vtable;
    LoaderImpl* impl;
    uint64_t unk10;
    uint32_t defLoadFlags;
};

}
}

Scaleform::GFx::MovieDef* FUN_14212bf90(Scaleform::GFx::LoaderImpl* impl, const char* filename, uint32_t loadConstants, uint64_t memoryArena);

namespace Scaleform {
namespace GFx {

// Loads a movie from a file name with the loader's default flags added; none for an empty name.  src: modding community (CommonLibF4 + Address Library)
MovieDef* Loader::CreateMovie(const char* filename, uint32_t loadConstants, uint64_t memoryArena)
{
    if (!filename || !*filename || !impl) {
        return 0;
    }
    return FUN_14212bf90(impl, filename, loadConstants | defLoadFlags, memoryArena);
}

}
}
}   // namespace f4m_142041120

// @f4 0x142041150
namespace f4m_142041150 {
extern "C" bool FUN_1420415e0(void* self);
extern "C" void FUN_142123730(void* self, void* other);
extern "C" void FUN_142124140(void* self, const char* str, int64_t len);
extern "C" void FUN_142123ce0(void* self, void* other);
extern "C" const char DAT_142d38368[];

struct Cls_142041150 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_142041150(Cls_142041150* self, Cls_142041150* other)
{
    uint64_t v = other->unk08 & 0xFFFFFFFFFFFFFFFCULL;
    if (FUN_1420415e0(reinterpret_cast<void*>(v + 0xC))) {
        FUN_142123730(self, &other->unk08);
        return;
    }
    uint64_t a = other->unk10 & 0xFFFFFFFFFFFFFFFCULL;
    uint64_t len = *reinterpret_cast<uint64_t*>(a) & 0x7FFFFFFFFFFFFFFFULL;
    if (len > 0) {
        FUN_142123730(self, &other->unk10);
        uint64_t b = other->unk10 & 0xFFFFFFFFFFFFFFFCULL;
        int c = *reinterpret_cast<signed char*>(b + len + 0xB);
        if (c != 0x5C && c != 0x2F) {
            FUN_142124140(self, DAT_142d38368, -1);
        }
        FUN_142123ce0(self, &other->unk08);
    } else {
        FUN_142123730(self, &other->unk08);
    }
}
}   // namespace f4m_142041150

// @f4 0x142041220
namespace f4m_142041220 {
void FUN_142040910();

void FUN_142041220(void)
{
    FUN_142040910();
    return;
}
}   // namespace f4m_142041220

// @f4 0x142041230
namespace f4m_142041230 {
// Scaleform::String: 8 bytes, union of DataDesc* or HeapTypeBits // src: PDB 1.10.155
struct Scaleform_String_DataDesc;
struct Scaleform_String {
  union {
    Scaleform_String_DataDesc *pData;
    unsigned __int64 HeapTypeBits;
  } ___u0;
};

// DataDesc: Size (8 bytes), RefCount (4 bytes volatile int), Data[1] // src: PDB 1.10.155
struct Scaleform_String_DataDesc {
  unsigned __int64 Size;
  long RefCount;
  char Data[1];
};


// Callee declarations
unsigned __int64 __fastcall FUN_142124f30(Scaleform_String *str);
unsigned int __fastcall FUN_142124e00(Scaleform_String *str, __int64 index);
const Scaleform_String *__fastcall FUN_142125830(Scaleform_String *str, Scaleform_String *result, unsigned int start, unsigned __int64 length);
void __fastcall FUN_142123730(Scaleform_String *dst, const Scaleform_String *src);

// Global heap pointer
extern unsigned __int64 DAT_146577eb0;

// ExtractFilePath: strip everything after the last '/' or '\' in the path // src: PDB 1.10.155
bool __fastcall FUN_142041230(Scaleform_String *str) {
  __int64 index = FUN_142124f30(str) - 1;
  if (index >= 0) {
    while (1) {
      unsigned int ch = FUN_142124e00(str, index);
      if (ch == 47 || ch == 92)
        break;
      --index;
      if (index >= 0)
        continue;
      goto done;
    }
    Scaleform_String temp;
    const Scaleform_String *sub = FUN_142125830(str, &temp, 0, index + 1);
    FUN_142123730(str, sub);
    Scaleform_String_DataDesc *desc = (Scaleform_String_DataDesc *)(temp.___u0.HeapTypeBits & ~(unsigned __int64)3);
    if (_InterlockedDecrement(&desc->RefCount) == 0) {
      void *heapPtr = (void *)DAT_146577eb0;
      void **vtable = (void **)*(void **)heapPtr;
      ((void(__fastcall **)(void *, void *))vtable)[0x60 / 8](heapPtr, desc);
    }
  }
done:
  return index >= 0;
}
}   // namespace f4m_142041230

// @f4 0x1420412d0
namespace f4m_1420412d0 {
class DispatchInterface1420412d0_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_1420412d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1420412d0_11*>(arg1)->Invoke(12);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}
}   // namespace f4m_1420412d0

// @f4 0x142041300
namespace f4m_142041300 {
struct Target_142041300;
bool FUN_14212d770(Target_142041300* target, const char* name, void* a, void* b, uint32_t flags) throw();

struct Owner_142041300
{
    uint64_t pad;
    Target_142041300* target;   // 0x08
    uint64_t pad2;
    uint32_t flags;             // 0x18

    int Send(const char* name, void* a, void* b, uint32_t extra)
    {
        if (target)
            return FUN_14212d770(target, name, a, b, flags | extra);
        return 0;
    }
};

uint8_t FUN_142041300(Owner_142041300* self, const char* name, void* a, void* b, uint32_t extra)
{
    if (name && *name && a)
        return self->Send(name, a, b, extra);
    return 0;
}
}   // namespace f4m_142041300

// @f4 0x142041350
namespace f4m_142041350 {
struct C {
    long long unk00;
    long long unk08;
    void* unk10;
};

void* FUN_142041350(C* self)
{
    return self->unk10;
}
}   // namespace f4m_142041350

// @f4 0x142041360
namespace f4m_142041360 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



unsigned __int64 FUN_142041360(Object* apThis)
{

	return apThis->u0 & 0x7fffffffffffffff;
}
}   // namespace f4m_142041360

// @f4 0x142041380
namespace f4m_142041380 {
extern "C" uint64_t FUN_142041380(void* obj)
{
    struct DataContainer
    {
        uint64_t val00;
        uint64_t val08;
    };

    DataContainer* container = static_cast<DataContainer*>(obj);
    uint64_t masked_ptr = container->val00 & 0xfffffffffffffffcULL;
    uint64_t final_val = *(uint64_t*)masked_ptr;

    return final_val & 0x7fffffffffffffffULL;
}
}   // namespace f4m_142041380

// @f4 0x1420413a0
namespace f4m_1420413a0 {
class StateTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void SetState(uint32_t state);
};

class StateSource {
public:
    virtual StateTarget* GetTarget();
};

// Forwards state to the source's target, when there is one.
void FUN_1420413a0(StateSource* source, uint32_t state) {
    StateTarget* target = source->GetTarget();
    if (target) {
        target->SetState(state);
    }
}
}   // namespace f4m_1420413a0

// @f4 0x1420413d0
namespace f4m_1420413d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x10.  src: reasoned name
struct Part {
    char unknown000[0x10];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_1420413d0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_1420413d0() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1420413d0

// @f4 0x1420413e0
namespace f4m_1420413e0 {
// Returns a null pointer.
void *FUN_1420413e0()
{
    return 0;
}
}   // namespace f4m_1420413e0

// @f4 0x1420413f0
namespace f4m_1420413f0 {
struct EventReceiver;
struct EventSource;
struct EventData;

struct ReceiverDispatch {
    void* lifecycle[4];
    void (*deliver)(EventReceiver*, const EventSource*, const EventData*, uint32_t);
};

struct EventReceiver {
    const ReceiverDispatch* dispatch;
};

struct ReceiverProvider {
    virtual EventReceiver* GetReceiver();
};

void FUN_1420413f0(ReceiverProvider* provider, const EventSource* source,
    const EventData* event, uint32_t flags)
{
    EventReceiver* receiver = provider->GetReceiver();
    if (receiver)
        receiver->dispatch->deliver(receiver, source, event, flags);
}
}   // namespace f4m_1420413f0

// @f4 0x1420414b0
namespace f4m_1420414b0 {
void FUN_142040960();

void FUN_1420414b0(void)
{
    FUN_142040960();
    return;
}
}   // namespace f4m_1420414b0

// @f4 0x1420415e0
namespace f4m_1420415e0 {
namespace Scaleform {
namespace UTF8Util {
    unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}
}

static inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}

namespace Scaleform {
namespace GFx {
class URLBuilder
{
public:
    static bool IsPathAbsolute(const char* putf8str);
};

// src: PC_PDB_2019 0x1420415e0
bool URLBuilder::IsPathAbsolute(const char* putf8str)
{
    if (!putf8str || !*putf8str)
        return true;
    unsigned long c = DecodeNextChar(&putf8str);
    if (c == '/' || c == 0x5c)
        return true;
    for (;;)
    {
        if (c == 0)
            return false;
        if (c == ':')
        {
            c = DecodeNextChar(&putf8str);
            if (c == '/' || c == 0x5c)
                return true;
        }
        else if (c == '/' || c == 0x5c)
            return false;
        c = DecodeNextChar(&putf8str);
    }
}
}
}
}   // namespace f4m_1420415e0

// @f4 0x142041670
namespace f4m_142041670 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Loader.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142041670
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    ~String()
    {
        GetData()->Release();
    }
    String  GetProtocol() const;
    bool        operator == (const char* str) const
    {
        return SFstrcmp(GetData()->Data, str) == 0;
    }
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    static bool  __cdecl IsProtocol(const String& path);
};
}}
namespace Scaleform { namespace GFx {
bool URLBuilder::IsProtocol(const String& path)
{
    String protocol = path.GetProtocol();
    return (protocol == "http://" || protocol == "file://" || protocol == "https://");
}
}
}
}   // namespace f4m_142041670

// @f4 0x142041720
namespace f4m_142041720 {
struct Value
{
    uint32_t m_type;
    uint32_t m_pad;
    uint64_t m_data;
};

struct Self
{
    virtual void V0();
    virtual void V1(Value* v, void* a2, void* a3);
};

void FUN_142041720(Self* self, void* a2, ...)
{
    Value v;
    v.m_type = 0x31000;
    va_list ap;
    va_start(ap, a2);
    self->V1(&v, a2, ap);
    va_end(ap);
}
}   // namespace f4m_142041720

// @f4 0x142041760
namespace f4m_142041760 {
extern "C" void* FUN_142129fc0(void* self, void* out);
extern "C" void* FUN_1420417b0(void* self, void* arg, void* val);
extern "C" void FUN_14210ec90(void* ptr);

extern "C" void* FUN_142041760(void* self, void* arg)
{
    void* local;
    void** result = static_cast<void**>(FUN_142129fc0(self, &local));
    void* ret = FUN_1420417b0(self, arg, *result);
    if (local != nullptr) {
        FUN_14210ec90(local);
    }
    return ret;
}
}   // namespace f4m_142041760

// @f4 0x1420417b0
namespace f4m_1420417b0 {
namespace Scaleform {
class File;
class Log;
class RefCountVImpl;
namespace GFx {
class StateBag;
}
}
namespace Scaleform {
namespace GFx {
class StateBag {
public:
    Scaleform::File * OpenFileEx(char const * pfilename, Scaleform::Log * plog);
};
}
class RefCountVImpl {
public:
    void Release();
};
}

void FUN_142041720(uint8_t *, char *, char *, ...);

// src: PC_PDB_2019 0x1420417b0
Scaleform::File * Scaleform::GFx::StateBag::OpenFileEx(char const * pfilename, Scaleform::Log * plog)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)pfilename;
    uint8_t * a2 = (uint8_t *)plog;
    struct { int64_t *v; } w_v1;
    uint8_t *v2;

    w_v1.v = (int64_t *)(*(uint64_t (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x18))(self,0xc);
    if (w_v1.v == (int64_t *)0x0) {
        if (a2 != (uint8_t *)0x0) {
            FUN_142041720(a2,"Loader failed to open '%s', FileOpener not installed",a1);
        }
        return (Scaleform::File *)((uint8_t *)0x0);
    }
    v2 = (uint8_t *)(*(uint64_t (**)(int64_t *, char *, uint8_t *, uint64_t, uint32_t))(*w_v1.v + 0x18))(w_v1.v,a1,a2,0x21,0x1b6);
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return (Scaleform::File *)(v2);
}
}   // namespace f4m_1420417b0

// @f4 0x142041860
namespace f4m_142041860 {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class Loader;
class ResourceLib;
}
}
namespace Scaleform {
namespace GFx {
class Loader {
public:
    void SetResourceLib(Scaleform::GFx::ResourceLib * plib);
};
}
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

// src: PC_PDB_2019 0x142041860
void Scaleform::GFx::Loader::SetResourceLib(Scaleform::GFx::ResourceLib * plib)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)plib;
    int64_t v1;
    struct { int64_t v; } w_v2;
    int64_t v3;

    if (*(int64_t *)(self + 8) != 0) {
        if (a1 != (uint8_t *)0x0) {
            ((Scaleform::RefCountVImpl *)(a1))->AddRef();
        }
        if (*(int64_t *)(self + 0x10) != 0) {
            ((Scaleform::RefCountVImpl *)(*(int64_t *)(self + 0x10)))->Release();
        }
        *(uint8_t **)(self + 0x10) = a1;
        v1 = *(int64_t *)(a1 + 0x10);
        w_v2.v = *(int64_t *)(self + 8);
        if (v1 != 0) {
            ((Scaleform::RefCountVImpl *)((uint8_t *)(v1)))->AddRef();
        }
        v3 = *(int64_t *)(w_v2.v + 0x28);
        if (v3 != 0) {
            ((Scaleform::RefCountVImpl *)(v3))->Release();
        }
        *(int64_t *)(w_v2.v + 0x28) = v1;
    }
    return;
}
}   // namespace f4m_142041860

// @f4 0x1420418e0
namespace f4m_1420418e0 {
class Target_1420418e0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(uint32_t arg1, void* arg2);
};

class Owner_1420418e0
{
public:
    virtual Target_1420418e0* GetTarget();

    void FUN_1420418e0(uint32_t arg1, void* arg2);
};

void Owner_1420418e0::FUN_1420418e0(uint32_t arg1, void* arg2)
{
    Target_1420418e0* target = GetTarget();
    if (target)
        target->Slot2(arg1, arg2);
}
}   // namespace f4m_1420418e0

// @f4 0x142041940
namespace f4m_142041940 {
extern "C" void FUN_14210ebf0(void* self);
extern "C" void FUN_14210ec90(void* self);

struct FUN_142041940_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void FUN_142041940(FUN_142041940_Struct* self, void* ptr)
{
    if (ptr != nullptr) {
        FUN_14210ebf0(ptr);
    }
    if (self->unk28 != nullptr) {
        FUN_14210ec90(self->unk28);
    }
    self->unk28 = ptr;
}
}   // namespace f4m_142041940

// @f4 0x1420419c0
namespace f4m_1420419c0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct UIArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  UIArray() {
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&count);
  }
};
struct UILock {
  volatile BSSpinLock lock;
  UILock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
template <class Event> struct MenuEventSource {
  UILock lock;
  UIArray sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  MenuEventSource() : notifying(false) {}
};
class UI;
extern UI *DAT_1458d0898;
struct UISingletonStorage {};
struct UISingletonTraits {};
struct UISingleton : UISingletonTraits, UISingletonStorage {
  UISingleton();
};
struct InputEvent;
class BSInputEventReceiver {
public:
  virtual void PerformInputProcessing(const InputEvent *) = 0;
  unsigned currInputTimeCount;
  BSInputEventReceiver() : currInputTimeCount(~0u) {}
};
struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;
struct MenuMapEntry;
struct MenuAtomicCounter {
  unsigned value;
  MenuAtomicCounter(unsigned n = 0) : value(n) {}
};
extern const char DAT_143865e28;
struct MenuMap {
  unsigned __int64 allocatorState;
  unsigned reserved, capacity, freeCount, lastFree;
  const void *end;
  void *allocator;
  MenuMapEntry *entries;
  MenuMap()
      : capacity(0), freeCount(0), lastFree(0), end(&DAT_143865e28),
        entries(0) {}
};
struct UITimer {
  __int64 highPrecisionInitTime;
  float clamp, clampRemainder, delta, realTimeDelta;
  unsigned __int64 lastTime, firstTime, disabledLastTime, disabledFirstTime;
  unsigned disableCounter;
  bool useGlobalTimeMultiplierTarget;
  UITimer(bool start);
};
extern void FUN_141b1a0f0(UITimer *, bool);
inline UITimer::UITimer(bool start) { FUN_141b1a0f0(this, start); }
struct UIMessageQueue;
extern UIMessageQueue DAT_1465774d0;
extern UIMessageQueue *DAT_1458d0ac8;
extern UIMessageQueue *FUN_14204cb10(UIMessageQueue *);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct UIMemoryContext {
  unsigned old;
  UIMemoryContext() : old(DAT_146a8c9c0) { DAT_146a8c9c0 = 66; }
  void restore() const { DAT_146a8c9c0 = old; }
};
// src: RTTI identifies UI and its input receiver base.
class UI : public UISingleton,
           public BSInputEventReceiver,
           public MenuEventSource<MenuOpenCloseEvent>,
           public MenuEventSource<MenuModeChangeEvent>,
           public MenuEventSource<MenuModeCounterChangedEvent>,
           public MenuEventSource<TutorialEvent> {
public:
  UI();
  virtual void PerformInputProcessing(const InputEvent *);
  virtual ~UI();
  UIArray releasedMovies, menuStack;
  MenuMap menuMap;
  UILock processMessagesLock;
  unsigned menuMode;
  MenuAtomicCounter itemMenuMode, pauseMenuDisableCt;
  unsigned freezeFrameMenuBG, freezeFramePause;
  unsigned savingDisabled, disablesCompanion, largeCacheRenderModeCount,
      movementToDirectionalCount;
  UITimer timer;
  bool menuSystemVisible, closingAllMenus, freezeFrameScreenshotReady;
};
inline UISingleton::UISingleton() { DAT_1458d0898 = static_cast<UI *>(this); }
UI::UI()
    : menuMode(0), itemMenuMode(0), pauseMenuDisableCt(0), freezeFrameMenuBG(0),
      freezeFramePause(0), savingDisabled(0), disablesCompanion(0),
      largeCacheRenderModeCount(0), movementToDirectionalCount(0), timer(false),
      menuSystemVisible(true), closingAllMenus(false),
      freezeFrameScreenshotReady(false) {
  UIMemoryContext context;
  if (!DAT_1458d0ac8)
    DAT_1458d0ac8 = FUN_14204cb10(&DAT_1465774d0);
  context.restore();
}
}   // namespace f4m_1420419c0

// @f4 0x142041c70
namespace f4m_142041c70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct UI;
struct Object2_142041c70;

struct UI
{
    ~UI();
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x57];
    unsigned char m70; // +0x70
    uint8_t pad71[0x57];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x57];
    unsigned char m120; // +0x120
    uint8_t pad121[0x57];
    unsigned char m178; // +0x178
    uint8_t pad179[0x17];
    unsigned char m190; // +0x190
    uint8_t pad191[0x1f];
    unsigned char m1b0; // +0x1b0
};

struct Object2_142041c70
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142eae7c0[];
extern void* DAT_1458d0898;
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object2_142041c70*);
void* FUN_141b11250(Object2_142041c70*);
void* FUN_141b41e60(void*);
void* FUN_1420468f0(void*, void (*)(), unsigned char);
void* FUN_1420475f0(void*);
void* FUN_1420477e0(void*);
void* FUN_142047880(void*);
void* FUN_142047920(void*);
void* FUN_1420479c0(void*);
void FUN_142048de0();

// src: PC_PDB_2019 0x142041c70
UI::~UI()
{
    this->m0 = DAT_142eae7c0;
    FUN_1420468f0(&this->m1b0, FUN_142048de0, 1);
    FUN_1420475f0(&this->m190);
    Object2_142041c70* sub = (Object2_142041c70*)&this->m178;
    void* value11 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value9 = sub->m0;
        if (sub->m10 != 0)
        {
            int value4 = sub->m10;
            void* value5 = sub->m0;
            void* cur = value5;
            unsigned __int64 cur2 = (unsigned int)value4;
            do
            {
                FUN_141b41e60(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value11 = value9;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_1420479c0(&this->m120);
    FUN_142047880(&this->mc8);
    FUN_1420477e0(&this->m70);
    FUN_142047920(&this->m18);
    DAT_1458d0898 = 0;
}
}   // namespace f4m_142041c70
