// src/f4staging/f4blk_142110000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <stdint.h>
#include <Windows.h>

// @f4 0x14211e010
namespace f4m_14211e010 {
// src: PC_PDB_2019 0x14211e010

static inline int GetEncodeCharSize_14211e010(uint32_t c) {
    if (c <= 0x7Fu) return 1;
    if (c <= 0x7FFu) return 2;
    if (c <= 0xFFFFu) return 3;
    if (c <= 0x1FFFFFu) return 4;
    if (c <= 0x3FFFFFFu) return 5;
    if (c <= 0x7FFFFFFFu) return 6;
    return 0;
}

int64_t target_14211e010(const uint16_t* pchar, int64_t length) {
    int64_t size = 0;
    if (length != -1) {
        for (int32_t i = 0; i < length; ++i) {
            size += GetEncodeCharSize_14211e010(pchar[i]);
        }
        return size;
    }
    for (int64_t i = 0; pchar[i] != 0; ++i) {
        size += GetEncodeCharSize_14211e010(pchar[i]);
    }
    return size;
}
}   // namespace f4m_14211e010

// @f4 0x14211e120
namespace f4m_14211e120 {
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef __int64 SPInt;

    namespace UTF8Util
    {
        // Decodes one character and advances past it, also past a terminating zero (returns 0 there). Malformed
        // sequences give 0xFFFD.
        inline UInt32 DecodeNextChar_Advance0(const char** putf8Buffer)
        {
            UInt32 uc;
            char c;

            c = **putf8Buffer;
            (*putf8Buffer)++;
            if (c == 0)
                return 0;

            if ((c & 0x80) == 0)
                return (UInt32)c;

            if ((c & 0xE0) == 0xC0)
            {
                uc = (c & 0x1F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x80)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF0) == 0xE0)
            {
                uc = (c & 0x0F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x800)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF8) == 0xF0)
            {
                uc = (c & 0x07) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x010000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFC) == 0xF8)
            {
                uc = (c & 0x03) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x0200000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFE) == 0xFC)
            {
                uc = (c & 0x01) << 30;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x04000000)
                    return 0x0FFFD;
                return uc;
            }
            else
            {
                return 0x0FFFD;
            }
        }

        SPInt GetLength(const char* buf, SPInt buflen);
    }
}

// Number of characters in buflen bytes (zeros included), or up to the terminating zero when buflen is -1.
// src: PC_PDB_2019 0x14211e120
Scaleform::SPInt Scaleform::UTF8Util::GetLength(const char* buf, SPInt buflen)
{
    const char* p = buf;
    SPInt length = 0;

    if (buflen != -1)
    {
        while (p - buf < buflen)
        {
            DecodeNextChar_Advance0(&p);
            length++;
        }
    }
    else
    {
        while (DecodeNextChar_Advance0(&p))
            length++;
    }

    return length;
}
}   // namespace f4m_14211e120

// @f4 0x14211e2e0
namespace f4m_14211e2e0 {
// Win32 entry points used for the one-time lookup.  src: reasoned name
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* name);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* module, const char* name);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* criticalSection);

// The one-time kernel32 lookup state and function pointer.  src: reasoned name
extern "C" uint8_t DAT_14657c271;
extern "C" void* DAT_14657c278;

typedef void (__stdcall *InitializeCriticalSectionAndSpinCountFn)(void* criticalSection, unsigned long spinCount);

// src: reasoned name — initialises a critical section with a spin count, using
// the kernel32 entry point when it is available.
void* FUN_14211e2e0(void* criticalSection, unsigned long spinCount)
{
    InitializeCriticalSectionAndSpinCountFn initialize;

    if (DAT_14657c271 == 0)
    {
        void* module = LoadLibraryA("kernel32.dll");
        initialize = (InitializeCriticalSectionAndSpinCountFn)GetProcAddress(module, "InitializeCriticalSectionAndSpinCount");
        DAT_14657c271 = 1;
        DAT_14657c278 = (void*)initialize;
    }
    else
    {
        initialize = (InitializeCriticalSectionAndSpinCountFn)DAT_14657c278;
    }

    if (initialize != NULL)
    {
        initialize(criticalSection, spinCount);
        return criticalSection;
    }

    InitializeCriticalSection(criticalSection);
    return criticalSection;
}
}   // namespace f4m_14211e2e0

// @f4 0x14211e360
namespace f4m_14211e360 {
namespace Scaleform
{
    // src: PC_PDB_2019 0x14211e360
    class Lock
    {
    public:
        ~Lock();

    private:
        CRITICAL_SECTION cs;
    };

    // src: PC_PDB_2019 0x14211e360
    Lock::~Lock()
    {
        DeleteCriticalSection(&cs);
    }
}
}   // namespace f4m_14211e360

// @f4 0x14211e370
namespace f4m_14211e370 {
struct Object_14211e370
{
    Object_14211e370* FUN_14211e370();

    Object_14211e370* next; // 0x00
    Object_14211e370* prev; // 0x08
};

// Constructor: an empty circular list (the head points at itself).
Object_14211e370* Object_14211e370::FUN_14211e370()
{
    next = this;
    prev = this;
    return this;
}
}   // namespace f4m_14211e370

// @f4 0x14211e380
namespace f4m_14211e380 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14211e380(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14211e380

// @f4 0x14211e390
namespace f4m_14211e390 {
void FUN_14211e2e0(void* apThis);

void* FUN_14211e390(void* apThis)
{
	FUN_14211e2e0(apThis);
	return apThis;
}
}   // namespace f4m_14211e390

// @f4 0x14211e3b0
namespace f4m_14211e3b0 {
class ResourceManager;
struct ResourceRegistry;

// Slot of the registry's fixed table: back-pointer to the registry and the stored object.
struct RegistrySlot {
    ResourceRegistry* registry;
    void* object;
};

struct ResourceRegistry {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ResourceManager* instance;
    void* unk28;
    RegistrySlot slots[128];
};

extern ResourceRegistry DAT_14657c280;

struct ResourceListNode {
    ResourceListNode* prev;
    ResourceListNode* next;

    void Clear() {
        prev = this;
        next = this;
    }
};

// Lock around a Win32 critical section.
struct ResourceLock {
    uint8_t criticalSection[0x28];

    void FUN_14211e2e0(uint32_t spinCount);
};

class ResourceManager {
public:
    ResourceManager* FUN_14211e3b0(void* heap);

    void* heap;
    ResourceLock lock;
    ResourceListNode root;
    uint32_t count;
    void* unk48;
};

ResourceManager* ResourceManager::FUN_14211e3b0(void* owningHeap) {
    heap = owningHeap;
    lock.FUN_14211e2e0(0);
    root.Clear();
    count = 0;
    unk48 = 0;
    DAT_14657c280.unk10 = 0;
    DAT_14657c280.unk18 = 0;
    for (int i = 0; i < 128; ++i) {
        DAT_14657c280.slots[i].registry = &DAT_14657c280;
        DAT_14657c280.slots[i].object = 0;
    }
    DAT_14657c280.instance = this;
    return this;
}
}   // namespace f4m_14211e3b0

// @f4 0x14211e430
namespace f4m_14211e430 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

extern unsigned __int64 DAT_14657c2a0;
void FUN_14211e7e0();
void FUN_14211e360(void*);

void FUN_14211e430(Object* apThis)
{
	FUN_14211e7e0();
	DAT_14657c2a0 = 0;
	FUN_14211e360(&apThis->k8);
}
}   // namespace f4m_14211e430

// @f4 0x14211e460
namespace f4m_14211e460 {
// src: PC_PDB_2019 0x14211e460

namespace Scaleform {

class MemoryHeapMH;

namespace HeapMH {

struct PageMH;

typedef struct {
    void* pNext;
    void* pPrev;
    bool IsEmpty() const { return pPrev == this; }
} ListNodeMH;

typedef struct {
    char pad0[0x18];
    void* (*Alloc)(void* self, unsigned __int64 size, unsigned __int64 align);
} SysAllocVtbl;

typedef struct {
    SysAllocVtbl* vtbl;
} SysAllocHolder;

class RootMH {
public:
    void* pSysAlloc;                 // 0x00
    char pad0[0x28];                 // 0x08 .. 0x30
    ListNodeMH FreePages;            // 0x30
    char pad1[0x10];                 // 0x40

    PageMH* AllocPage(MemoryHeapMH* pHead);

private:
    bool allocPagePool();
};

struct PageMH;  // forward tag for the typedef below
typedef struct PageMH {
    void* pNext;                     // 0x00
    void* pPrev;                     // 0x08
    Scaleform::MemoryHeapMH* pHeap;  // 0x10
    unsigned char* Start;            // 0x18
} PageMH;

typedef struct { PageMH* p; } PageRef;

PageMH* RootMH::AllocPage(MemoryHeapMH* pHead) {
    if (FreePages.IsEmpty()) {
        if (!allocPagePool())
            return 0;
    }
    PageRef pr = { (PageMH*)FreePages.pPrev };
    SysAllocHolder* sa = (SysAllocHolder*)pSysAlloc;
    void* mem = sa->vtbl->Alloc(sa, 0x1000, 8);
    pr.p->Start = (unsigned char*)mem;
    if (!mem) {
        pr.p->pHeap = 0;
        return 0;
    }
    ((PageMH*)pr.p->pNext)->pPrev = pr.p->pPrev;
    ((PageMH*)pr.p->pPrev)->pNext = pr.p->pNext;
    pr.p->pHeap = pHead;
    unsigned __int64 start = (unsigned __int64)pr.p->Start;
    typedef struct { unsigned __int64 pe, us, re; } A3;
    A3 a = { (start + 0xfff) & 0xfffffffffffff000ULL, (start + 0xf) & 0xfffffffffffffff0ULL, (start + 0x1000) & 0xfffffffffffffff0ULL };
    unsigned __int64 pageEnd = a.pe, userStart = a.us, remainder = a.re;

    void* magic1 = 0;
    void* magic2 = 0;
    if (pageEnd - userStart > 0x10)
        magic1 = (void*)(pageEnd - 0x10);
    remainder -= pageEnd;
    unsigned short m = 0x5fc0;
    if (remainder > 0x10)
        magic2 = (void*)pageEnd;
    if (magic1) *(unsigned short*)magic1 = m;
    if (magic2) *(unsigned short*)magic2 = m;
    return pr.p;
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace f4m_14211e460

// @f4 0x14211e560
namespace f4m_14211e560 {
namespace Scaleform {

class SysAlloc {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void* Alloc(size_t size, size_t align) throw();
};

class MemoryHeap {
public:
    struct HeapDesc {
        unsigned int Flags;
        unsigned __int64 MinAlign;
        unsigned __int64 Granularity;
        unsigned __int64 Reserve;
        unsigned __int64 Threshold;
        unsigned __int64 Limit;
        unsigned __int64 HeapId;
        unsigned __int64 Arena;
    };
    virtual void Reserved0();
    uint8_t pad8[0x10];
    unsigned __int64 SelfSize;
    int RefCount;
    unsigned __int64 pad28;
    unsigned __int64 pad30;
    HeapDesc Info;
    MemoryHeap* pParent;
    const char* pName;
    uint8_t pad88[0xc0 - 0x88];
    bool UseLocks;
    bool ThreadSafe;
    uint8_t padc2[6];
};

namespace HeapMH {
class AllocEngineMH;
class RootMH;
}

class MemoryHeapMH : public MemoryHeap {
public:
    HeapMH::AllocEngineMH* pEngine;
    uint8_t padd0[8];
private:
    friend class HeapMH::RootMH;
    MemoryHeapMH() throw();
};

namespace HeapMH {

class AllocEngineMH {
public:
    uint8_t body[0x258];
    AllocEngineMH(SysAlloc* sysAlloc, MemoryHeapMH* heap, unsigned __int64 minAlign, unsigned __int64 limit) throw();
};

class RootMH {
public:
    SysAlloc* pSysAlloc;
    MemoryHeapMH* CreateHeap(const char* name, MemoryHeapMH* parent, const MemoryHeap::HeapDesc& desc) throw();
};

// src: PC_PDB_2019 0x14211e560
MemoryHeapMH* RootMH::CreateHeap(const char* name, MemoryHeapMH* parent, const MemoryHeap::HeapDesc& desc) throw()
{
    size_t nameLen = strlen(name);
    size_t size = (sizeof(MemoryHeapMH) + sizeof(AllocEngineMH) + 0x10 + nameLen) & ~(size_t)15;
    void* mem = pSysAlloc->Alloc(size, 8);
    if (!mem)
        return 0;
    MemoryHeapMH* heap = new (mem) MemoryHeapMH();
    AllocEngineMH* engine = new ((char*)mem + 0xd8) AllocEngineMH(pSysAlloc, heap, desc.MinAlign, desc.Limit);
    heap->SelfSize = size;
    heap->pad30 = 0;
    heap->RefCount = 1;
    heap->Info = desc;
    heap->pParent = parent;
    char* nameCopy = (char*)mem + 0x330;
    heap->pName = nameCopy;
    heap->UseLocks = !(desc.Flags & 1);
    heap->ThreadSafe = !((desc.Flags >> 4) & 1);
    heap->pEngine = engine;
    memcpy(nameCopy, name, strlen(name) + 1);
    return heap;
}

}
}
}   // namespace f4m_14211e560

// @f4 0x14211e6c0
namespace f4m_14211e6c0 {
class Arg1;
struct Object;
class Type2_0;

class Arg1
{

public:
	virtual void V0(unsigned int);
	char pad08[0x10];
	unsigned __int64 u18;
	char pad20[0xa8];
	unsigned __int64 uc8;
};

struct Object
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(Arg1*, unsigned __int64, unsigned int);
};

void FUN_14211f1a0(unsigned __int64);

void FUN_14211e6c0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u18;
	FUN_14211f1a0(apArg1->uc8);
	apArg1->V0(0);
	apThis->p0->V4(apArg1, v0, 8);
}
}   // namespace f4m_14211e6c0

// @f4 0x14211e720
namespace f4m_14211e720 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_Root.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14211e720
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
};
class LockSafe
{
private:
    Lock mLock;
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
protected:
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAlloc : public SysAllocBase
{
public:
    virtual void* Alloc(UPInt size, UPInt align) = 0;
    virtual void  Free(void* ptr, UPInt size, UPInt align) = 0;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapMH;
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
        BitSetBytes = PageSize/UnitSize/4,
        MaxBytes    = 512
    };
    MemoryHeapMH   *pHeap;
    UByte*         Start;
};
struct DebugDataMH;
struct MagicHeader
{
    UInt16 Magic;
    UInt16 UseCount;
    UInt32 Index;
    DebugDataMH* DebugHeader;
};
struct MagicHeadersInfo
{
    MagicHeader* Header1;
    MagicHeader* Header2;
    UInt32*      BitSet;
    UByte*       AlignedStart;
    UByte*       AlignedEnd;
    UByte*       Bound;
    PageMH*      Page;
};
class RootMH
{
public:
    void    FreePage(PageMH* page);
private:
    static void clearMagic(UByte* pageStart);
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
};
}}
namespace Scaleform { namespace HeapMH {
void GetMagicHeaders(UPInt pageStart, MagicHeadersInfo* headers)
{
    headers->Header1 = 0;
    headers->Header2 = 0;
    UPInt start = (pageStart + PageMH::UnitMask) & ~UPInt(PageMH::UnitMask);
    UPInt end   = (pageStart + PageMH::PageSize) & ~UPInt(PageMH::UnitMask);
    UPInt bound = (pageStart + PageMH::PageMask) & ~UPInt(PageMH::PageMask);
    if (bound-start > PageMH::UnitSize)
    {
        headers->Header1 = (MagicHeader*)(bound - sizeof(MagicHeader));
    }
    if (end-bound > PageMH::UnitSize)
    {
        headers->Header2 = (MagicHeader*)bound;
    }
    headers->BitSet = (UInt32*)((bound-start > end-bound)?
                                (bound - sizeof(MagicHeader) - PageMH::BitSetBytes):
                                (bound + sizeof(MagicHeader)));
    headers->AlignedStart = (UByte*)start;
    headers->AlignedEnd   = (UByte*)end;
    headers->Bound = (UByte*)bound;
    headers->Page  = 0;
}
void RootMH::FreePage(PageMH* page)
{
    clearMagic(page->Start);
    UByte* p = page->Start;
    page->Start = 0;
    page->pHeap = 0;
    pSysAlloc->Free(p, PageMH::PageSize, sizeof(void*));
    FreePages.PushBack(page);
}
void RootMH::clearMagic(UByte* pageStart)
{
    MagicHeadersInfo headers;
    GetMagicHeaders(UPInt(pageStart), &headers);
    if (headers.Header1)
    {
        headers.Header1->Magic = 0;
        headers.Header1->UseCount = 0;
        headers.Header1->Index = 0;
        headers.Header1->DebugHeader = 0;
    }
    if (headers.Header2)
    {
        headers.Header2->Magic = 0;
        headers.Header2->UseCount = 0;
        headers.Header2->Index = 0;
        headers.Header2->DebugHeader = 0;
    }
}
}}
}   // namespace f4m_14211e720

// @f4 0x14211e7e0
namespace f4m_14211e7e0 {
extern "C" void* DAT_14657c280;
extern "C" void* DAT_14657c2b8;

struct Cls_14211e7e0 {
    void* unk00;
};

extern "C" void FUN_14211e7e0(Cls_14211e7e0* self)
{
    void** rbx = &DAT_14657c2b8;
    uint64_t edi = 0x80;
    void* rbp = &DAT_14657c280;
    uint64_t r14 = 0;
    do {
        void* rdx = rbx[-1];
        if (rdx != rbp) {
            void* rcx = self->unk00;
            uint64_t r8 = reinterpret_cast<uint64_t>(rbx[0]);
            void** rax = *static_cast<void***>(rcx);
            r8 = (r8 + 1) << 5;
            typedef void (*Fn)(void*, void*, uint64_t, uint32_t);
            reinterpret_cast<Fn>(rax[4])(rcx, rdx, r8, 8);
        }
        rbx[-1] = rbp;
        rbx[0] = reinterpret_cast<void*>(r14);
        rbx += 2;
        --edi;
    } while (edi != 0);
}
}   // namespace f4m_14211e7e0

// @f4 0x14211e890
namespace f4m_14211e890 {
// The regions of a page-sized block.
struct PageLayout {
    uint64_t headGuard;
    uint64_t tailGuard;
    uint64_t header;
    uint64_t start;
    uint64_t end;
    uint64_t page;
    uint64_t unused;
};

// Splits the 4 KB region at base into an aligned page with head/tail guards and a header placement.
void FUN_14211e890(uint64_t base, PageLayout* layout) {
    uint64_t page = (base + 0xfff) & ~static_cast<uint64_t>(0xfff);
    uint64_t start = (base + 0xf) & ~static_cast<uint64_t>(0xf);
    uint64_t end = (base + 0x1000) & ~static_cast<uint64_t>(0xf);
    layout->headGuard = 0;
    layout->tailGuard = 0;
    uint64_t head = page - start;
    if (head > 0x10) {
        layout->headGuard = page - 0x10;
    }
    uint64_t tail = end - page;
    if (tail > 0x10) {
        layout->tailGuard = page;
    }
    layout->header = head > tail ? page - 0x50 : page + 0x10;
    layout->start = start;
    layout->end = end;
    layout->page = page;
    layout->unused = 0;
}
}   // namespace f4m_14211e890

// @f4 0x14211e910
namespace f4m_14211e910 {
// A 32-byte allocation unit of a block pool.
struct PoolBlock
{
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// One pool of blocks: the first block and the largest valid block index.
struct BlockPool
{
    const PoolBlock* blocks;  // 00
    uint64_t indexMask;       // 08
};

extern BlockPool DAT_14657c2b0[];

// Same layout as the Windows CRITICAL_SECTION.
struct CriticalSection
{
    void* debugInfo;        // 00
    long lockCount;         // 08
    long recursionCount;    // 0C
    void* owningThread;     // 10
    void* lockSemaphore;    // 18
    uintptr_t spinCount;    // 20
};

struct BlockPoolManager
{
    uint64_t unk00;          // 00
    CriticalSection lock;    // 08
    uint64_t unk30;          // 30
    uint64_t unk38;          // 38
    uint32_t poolCount;      // 40

    uint32_t FUN_14211e910(const PoolBlock* block) const;
};

// Builds a block handle (block index above bit 7, pool index in the low seven
// bits) for a block address, or returns 0xFFFFFFFF when no pool holds it.
uint32_t BlockPoolManager::FUN_14211e910(const PoolBlock* block) const
{
    for (uint32_t pool = 0; pool < poolCount; ++pool) {
        const BlockPool& entry = DAT_14657c2b0[pool];
        uint64_t index = static_cast<uint64_t>(block - entry.blocks);
        if (index <= entry.indexMask)
            return static_cast<uint32_t>((index << 7) | pool);
    }
    return 0xFFFFFFFF;
}
}   // namespace f4m_14211e910

// @f4 0x14211e960
namespace f4m_14211e960 {
// Self-linked entry: the link at offset 8 points back at the entry itself.
struct SelfLinkedEntry {
    void* unk00;
    SelfLinkedEntry* unk08;
};

bool FUN_14211e960(SelfLinkedEntry* entry) {
    return entry->unk08 == entry;
}
}   // namespace f4m_14211e960

// @f4 0x14211e970
namespace f4m_14211e970 {
// Always true (a trivial override).
bool FUN_14211e970()
{
    return true;
}
}   // namespace f4m_14211e970

// @f4 0x14211e980
namespace f4m_14211e980 {
struct ListNode_14211e980 {
    ListNode_14211e980* next;
    ListNode_14211e980* prev;
};

void FUN_14211e980(ListNode_14211e980* node, ListNode_14211e980* other)
{
    ListNode_14211e980* next = node->next;

    other->prev = node;
    other->next = next;

    next = node->next;
    next->prev = other;
    node->next = other;
}
}   // namespace f4m_14211e980

// @f4 0x14211e9a0
namespace f4m_14211e9a0 {
void FUN_14211e9a0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value4) = value5;
}
}   // namespace f4m_14211e9a0

// @f4 0x14211e9c0
namespace f4m_14211e9c0 {
namespace Scaleform {
namespace HeapMH {

struct PageMH {
    struct ListNode {
        void* pNext;
        void* pPrev;
    } link;
    void* pHeap;          // src: PDB 1.10.155
    unsigned char* Start; // src: PDB 1.10.155
};

struct PageTableEntryMH {
    PageMH* FirstPage;         // src: PDB 1.10.155
    unsigned __int64 SizeMask; // src: PDB 1.10.155
};

} // namespace HeapMH
} // namespace Scaleform

extern "C" Scaleform::HeapMH::PageTableEntryMH DAT_14657c2b0[128];

namespace Scaleform {
namespace HeapMH {

inline PageMH* PageForMagic(unsigned int raw) {
    const PageTableEntryMH& entry = DAT_14657c2b0[raw & 0x7f];
    return &entry.FirstPage[((unsigned __int64)raw >> 7) & entry.SizeMask];
}

struct RootMH {
    PageMH* ResolveAddress(unsigned __int64 addr) const; // src: PC_PDB_2019 0x14211e9c0
};

PageMH* RootMH::ResolveAddress(unsigned __int64 addr) const {
    const unsigned __int64 pageBase = addr & 0xFFFFFFFFFFFFF000ull;

    if (*(const unsigned short*)pageBase == 0x5fc0) {
        PageMH* page = PageForMagic(*(const unsigned int*)(pageBase + 4));
        if (addr - (unsigned __int64)page->Start < 0x1000)
            return page;
    }

    if (*(const unsigned short*)(pageBase + 0xff0) == 0x5fc0) {
        PageMH* page = PageForMagic(*(const unsigned int*)(pageBase + 0xff4));
        if (addr - (unsigned __int64)page->Start < 0x1000)
            return page;
    }
    return nullptr;
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace f4m_14211e9c0

// @f4 0x14211ea50
namespace f4m_14211ea50 {
// Link of an intrusive doubly linked list.
struct ListLink
{
    ListLink* next;
    ListLink* prev;
};

// A pooled node: its free-list link and two payload pointers.
struct PoolNode
{
    ListLink link;
    void* payload10;
    void* payload18;
};

// A block of nodes handed out by the allocator.
struct NodeBlock
{
    PoolNode* nodes;
    int64_t lastIndex;
};

extern NodeBlock DAT_14657c2b0[];

class BlockAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Allocate(size_t size, size_t alignment);  // slot 3
};

// Pool that grows by blocks of 128 << (block / 16) nodes.
struct NodePool
{
    BlockAllocator* allocator;
    uint8_t pad08[0x28];
    ListLink freeList;    // 0x30
    uint32_t blockCount;  // 0x40

    bool FUN_14211ea50();
};

// Stops the program by writing through a null object.
inline void ForceCrash()
{
    *reinterpret_cast<int*>(4) = 0;
}

// Allocates the next block and threads all of its nodes onto the free list.
bool NodePool::FUN_14211ea50()
{
    if (blockCount >= 128)
    {
        ForceCrash();
        return false;
    }
    size_t count = 128 << (blockCount >> 4);
    PoolNode* nodes = static_cast<PoolNode*>(allocator->Allocate(count * sizeof(PoolNode), 8));
    if (!nodes)
        return false;
    DAT_14657c2b0[blockCount].nodes = nodes;
    DAT_14657c2b0[blockCount].lastIndex = count - 1;
    for (size_t i = 0; i < count; ++i)
    {
        PoolNode* node = &nodes[i];
        node->payload10 = 0;
        node->payload18 = 0;
        node->link.next = freeList.next;
        node->link.prev = &freeList;
        freeList.next->prev = &node->link;
        freeList.next = &node->link;
    }
    ++blockCount;
    return true;
}
}   // namespace f4m_14211ea50

// @f4 0x14211ebe0
namespace f4m_14211ebe0 {
namespace Scaleform
{
class SysAlloc
{
public:
    unsigned char m_pad_0000[8];
};

class MemoryHeapMH
{
public:
    unsigned char m_pad_0000[216];
};

namespace HeapMH
{
class PageMH
{
public:
    unsigned char m_pad_0000[8];
};

// An empty intrusive list points at itself in both directions.
template <class T>
class List
{
public:
    List() : m_pNext(this), m_pPrev(this)
    {
    }

    List* m_pNext;                                          // +0x00
    List* m_pPrev;                                          // +0x08
};

class AllocBitSet2MH
{
public:
    AllocBitSet2MH();

    unsigned char m_pad_0000[520];
};

class AllocEngineMH
{
public:
    AllocEngineMH(SysAlloc* sysAlloc, MemoryHeapMH* heap, unsigned __int64 minAlignSize, unsigned __int64 limit);

    SysAlloc* pSysAlloc;                                    // +0x000
    MemoryHeapMH* pHeap;                                    // +0x008
    unsigned __int64 MinAlignSize;                          // +0x010
    AllocBitSet2MH Allocator;                               // +0x018
    List<PageMH> Pages;                                     // +0x220
    unsigned __int64 Footprint;                             // +0x230
    unsigned __int64 UsedSpace;                             // +0x238
    unsigned __int64 Limit;                                 // +0x240
    void* pLimHandler;                                      // +0x248
    unsigned __int64 UseCount;                              // +0x250
};
}
}

// src: PC_PDB_2019 0x14211ebe0
Scaleform::HeapMH::AllocEngineMH::AllocEngineMH(Scaleform::SysAlloc* sysAlloc, Scaleform::MemoryHeapMH* heap,
                                               unsigned __int64 minAlignSize, unsigned __int64 limit)
    : pSysAlloc(sysAlloc)
    , pHeap(heap)
    , MinAlignSize(minAlignSize < 8 ? 8 : minAlignSize)
    , Allocator()
    , Pages()
    , Footprint(0)
    , UsedSpace(0)
    , Limit(limit)
    , pLimHandler(0)
    , UseCount(0)
{
}
}   // namespace f4m_14211ebe0

// @f4 0x14211ec50
namespace f4m_14211ec50 {
// Reference: saved FNV scoped-critical-section holder pattern. Target specifically calls LeaveCriticalSection, not enter.
struct UnlockScope {CRITICAL_SECTION* section;UnlockScope* FUN_14211ec50(CRITICAL_SECTION*);};
UnlockScope* UnlockScope::FUN_14211ec50(CRITICAL_SECTION* value){section=value;LeaveCriticalSection(section);return this;}
}   // namespace f4m_14211ec50

// @f4 0x14211ec90
namespace f4m_14211ec90 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class SysAlloc;
class MemoryHeapMH;

template <class T, class Accessor>
class RadixTree {
public:
    bool Insert(T* node)
    {
        T** pRoot = &Root;
        if (Root == 0) {
            *pRoot = node;
            Accessor::SetParent(node, (T*)pRoot);
            return true;
        }
        UPInt key = Accessor::GetKey(node);
        T* pn = *pRoot;
        for (; Accessor::GetKey(pn) != Accessor::GetKey(node);) {
            T** pp = &Accessor::GetChildRef(pn, key >> (sizeof(UPInt) * 8 - 1));
            key <<= 1;
            if (*pp == 0) {
                *pp = node;
                Accessor::SetParent(node, pn);
                return true;
            }
            pn = *pp;
        }
        return false;
    }

    T* Root;
};

namespace HeapMH {

    struct NodeMH {
        NodeMH* Parent;
        NodeMH* Child[2];
        UPInt pHeap;
        UPInt Align;
    };

    struct TreeNodeAccessor {
        static UPInt GetKey(const NodeMH* n) { return UPInt(n); }
        static NodeMH*& GetChildRef(NodeMH* n, UPInt i) { return n->Child[i]; }
        static void SetChild(NodeMH* n, UPInt i, NodeMH* c) { n->Child[i] = c; }
        static void SetParent(NodeMH* n, NodeMH* p) { n->Parent = p; }
    };

    class RootMH {
    public:
        NodeMH* AddToGlobalTree(UByte* ptr, UPInt size, UPInt align, MemoryHeapMH* heap);

        SysAlloc* pSysAlloc;
        uint64_t RootLock0, RootLock1, RootLock2, RootLock3, RootLock4;
        uint64_t FreePages0, FreePages1;
        unsigned int TableCount;
        RadixTree<NodeMH, TreeNodeAccessor> HeapTree;
    };

    // src: PC_PDB_2019 0x14211ec90
    NodeMH* RootMH::AddToGlobalTree(UByte* ptr, UPInt size, UPInt align, MemoryHeapMH* heap)
    {
        NodeMH* node = (NodeMH*)(ptr + size);
        switch (align) {
        case 1:
        case 2:
        case 4:
            node->pHeap = UPInt(heap);
            break;
        case 8:
            node->pHeap = UPInt(heap) | 1;
            break;
        case 16:
            node->pHeap = UPInt(heap) | 2;
            break;
        default:
            node->pHeap = UPInt(heap) | 3;
            node->Align = align;
            break;
        }
        node->Parent = node->Child[0] = node->Child[1] = 0;
        HeapTree.Insert(node);
        return node;
    }

}
}
}   // namespace f4m_14211ec90

// @f4 0x14211ef80
namespace f4m_14211ef80 {
namespace Scaleform {

class SysAlloc
{
public:
    virtual ~SysAlloc();
    virtual bool InitHeapEngine(const void* heapDesc);
    virtual void ShutdownHeapEngine();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    virtual bool Free(void* ptr, unsigned __int64 size, unsigned __int64 align);
};

template<class T, class Accessor> class RadixTree
{
public:
    void Remove(T* node);
};

namespace HeapMH {

struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    unsigned __int64 pHeap;
    unsigned __int64 Align;

    unsigned __int64 GetAlign() const
    {
        if ((pHeap & 3) < 3)
            return unsigned __int64(1) << ((pHeap & 3) + 2);
        return Align;
    }
};

struct TreeNodeAccessor;

struct RootMH
{
    void* pSysAlloc;
    unsigned char Lock[0x40];
    RadixTree<NodeMH, TreeNodeAccessor> TreeNodes;

    void RemoveNode(NodeMH* node) { TreeNodes.Remove(node); }
};

struct AllocBitSet2MH
{
    unsigned char Storage[0x208];
};

struct PageList
{
    void* pFirst;
    void* pLast;
};

class AllocEngineMH
{
public:
    SysAlloc* pSysAlloc;
    void* pHeap;
    unsigned __int64 MinAlignSize;
    AllocBitSet2MH Allocator;
    PageList Pages;
    unsigned __int64 Footprint;
    unsigned __int64 UsedSpace;
    unsigned __int64 Limit;
    void* pLimHandler;
    unsigned __int64 UseCount;

    void Free(NodeMH* node, void* ptr, bool);
};

}
}

extern Scaleform::HeapMH::RootMH* DAT_14657c2a0;

// src: PC_PDB_2019 0x14211ef80
void Scaleform::HeapMH::AllocEngineMH::Free(NodeMH* node, void* ptr, bool)
{
    DAT_14657c2a0->RemoveNode(node);
    unsigned __int64 align = node->GetAlign();
    unsigned __int64 headerSize = (align <= 16) ? 0x20 : 0x28;
    unsigned __int64 size = (unsigned char*)node + headerSize - (unsigned char*)ptr;
    UseCount--;
    Footprint -= size;
    UsedSpace -= size - headerSize;
    pSysAlloc->Free(ptr, size, align);
}
}   // namespace f4m_14211ef80
