// src/f4staging/f4blk_141750000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175b010
namespace f4m_14175b010 {
struct UnkObject_14175b010 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t flags;   
};

void FUN_14175b010(UnkObject_14175b010* obj)
{
    obj->flags &= 0x7fff;
}
}   // namespace f4m_14175b010

// @f4 0x14175b020
namespace f4m_14175b020 {
// src: PC_PDB_2019 0x14175b020
class hkMultiThreadCheck {
public:
    enum AccessType {
        ACCESS_TYPE_READ,
        ACCESS_TYPE_WRITE
    };

    static void accessCheckWithParent(hkMultiThreadCheck const* parentLock, AccessType parentType,
                                      hkMultiThreadCheck const& lock, AccessType type);
};

void hkMultiThreadCheck::accessCheckWithParent(hkMultiThreadCheck const* parentLock, AccessType parentType,
                                               hkMultiThreadCheck const& lock, AccessType type) {
}
}   // namespace f4m_14175b020

// @f4 0x14175b030
namespace f4m_14175b030 {
// src: PC_PDB_2019 0x14175b030
class hkMtcTarget {
public:
    virtual void mtcVirtual();
};

void hkMtcTarget::mtcVirtual() {}
}   // namespace f4m_14175b030

// @f4 0x14175b040
namespace f4m_14175b040 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern __int64 DAT_145b06b98;
extern int DAT_145b02960;
extern int DAT_145b06b88;
extern unsigned int DAT_145b06b8c;
extern void* DAT_145b06b60;
extern void* DAT_145b06b68;
extern void* DAT_145b06b80;
extern void* DAT_145b06b90;
void* FUN_14174e170(void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* FUN_14175b040(void* apArg1)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02960);
    void* result2 = result->m58->vf1(0x28);
    if (result2 != 0)
    {
        void* result3 = FUN_14174e170(result2, 0x3e8);
        DAT_145b06b68 = result3;
    }
    else
    {
        DAT_145b06b68 = 0;
    }
    DAT_145b06b80 = 0;
    DAT_145b06b88 = 0;
    DAT_145b06b8c = 0x80000000;
    DAT_145b06b98 = -1;
    DAT_145b06b90 = apArg1;
    DAT_145b06b60 = &DAT_145b06b80;
    return &DAT_145b06b80;
}
}   // namespace f4m_14175b040

// @f4 0x14175b0e0
namespace f4m_14175b0e0 {
extern void* DAT_145b06b60;
extern void* DAT_145b06b68;
extern int DAT_145b02960;

void FUN_1418e4500(void* p);
void FUN_1418e44f0(void* p);

struct TlsHeap_14175b0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* p, uint32_t size);
};

struct TlsData_14175b0e0 {
    uint8_t unk00[0x58];
    TlsHeap_14175b0e0* heap;
};

void FUN_14175b0e0()
{
    if (DAT_145b06b60 != 0) {
        FUN_1418e4500(DAT_145b06b60);
        FUN_1418e44f0(DAT_145b06b60);
    }

    void* section = DAT_145b06b68;
    if (section != 0) {
        DeleteCriticalSection((CRITICAL_SECTION*)section);
        TlsData_14175b0e0* tls = (TlsData_14175b0e0*)TlsGetValue(DAT_145b02960);
        tls->heap->unk10(section, 0x28);
        DAT_145b06b68 = 0;
    }
}
}   // namespace f4m_14175b0e0

// @f4 0x14175b150
namespace f4m_14175b150 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* DAT_145b06b68;

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    enum ReadMode
    {
        THIS_OBJECT_ONLY,
        RECURSIVE
    };

    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && DAT_145b06b68);
    }

protected:
    void markForReadImpl(ReadMode mode);

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b150
void hkMultiThreadCheck::markForReadImpl(ReadMode mode)
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(DAT_145b06b68);

    hkUint32 threadId = m_threadId;
    if (threadId == hkUint32(UNMARKED) || threadId == hkUint32(MARKED_RO) || threadId == hkUint32(MARKED_RO_SELF_ONLY))
    {
        m_threadId = (mode == RECURSIVE) ? hkUint32(MARKED_RO) : hkUint32(MARKED_RO_SELF_ONLY);
    }

    // a read mark pushes a zero bit
    m_markBitStack = hkUint16(m_markBitStack << 1);
    m_markCount++;
}
}   // namespace f4m_14175b150

// @f4 0x14175b2b0
namespace f4m_14175b2b0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* DAT_145b06b68;

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    enum ReadMode
    {
        THIS_OBJECT_ONLY,
        RECURSIVE
    };

    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && DAT_145b06b68);
    }

protected:
    void unmarkForReadImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b2b0
void hkMultiThreadCheck::unmarkForReadImpl()
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(DAT_145b06b68);

    m_markCount--;
    // pop the read bit
    m_markBitStack = hkUint16(m_markBitStack >> 1);
    if (m_markCount == 0)
    {
        m_threadId = hkUint32(UNMARKED);
    }
}
}   // namespace f4m_14175b2b0

// @f4 0x14175b320
namespace f4m_14175b320 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* DAT_145b06b68;

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    enum ReadMode
    {
        THIS_OBJECT_ONLY,
        RECURSIVE
    };

    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && DAT_145b06b68);
    }

protected:
    void unmarkForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b320
void hkMultiThreadCheck::unmarkForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(DAT_145b06b68);

    m_markCount--;
    // pop the write bit
    m_markBitStack = hkUint16(m_markBitStack >> 1);
    if (m_markCount == 0)
    {
        m_threadId = hkUint32(UNMARKED);
    }
}
}   // namespace f4m_14175b320

// @f4 0x14175b4a0
namespace f4m_14175b4a0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * FUN_14175b4a0(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace f4m_14175b4a0

// @f4 0x14175b4f0
namespace f4m_14175b4f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14175b4f0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_14175b4f0

// @f4 0x14175b530
namespace f4m_14175b530 {
extern int DAT_145b02960;

struct ThreadData_14175b530
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_14175b530
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_14175b530(void* object)
{
    if (object != 0)
    {
        ThreadData_14175b530* threadData = (ThreadData_14175b530*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_14175b530*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_14175b530

// @f4 0x14175b570
namespace f4m_14175b570 {
void FUN_1418e44f0(void*);

void* FUN_14175b570(void* apArg1)
{
    FUN_1418e44f0(apArg1);
    return apArg1;
}
}   // namespace f4m_14175b570

// @f4 0x14175b590
namespace f4m_14175b590 {
extern int DAT_145b02960;

struct Object_14175b590
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, uint32_t size);
};

struct AllocatorHolder_14175b590
{
    Object_14175b590* allocator;
};

struct ThreadData_14175b590
{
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
    AllocatorHolder_14175b590* holder;
};

CRITICAL_SECTION* FUN_14175b590(CRITICAL_SECTION* section, uint32_t flags)
{
    DeleteCriticalSection(section);

    if ((flags & 1) != 0 && section != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_14175b590* threadData = reinterpret_cast<ThreadData_14175b590*>(tls);
        AllocatorHolder_14175b590* holder = reinterpret_cast<AllocatorHolder_14175b590*>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        Object_14175b590* allocator = holder->allocator;
        allocator->unk10(section, 0x28);
    }

    return section;
}
}   // namespace f4m_14175b590

// @f4 0x14175b7b0
namespace f4m_14175b7b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkString
{
    int strCmp(char const * first, char const * second);
}

struct hkSingletonInitNode
{
    char const * name;
    unsigned char unknown008[0x8];
    hkSingletonInitNode* next;

    hkSingletonInitNode* FUN_14175b7b0(char const * targetName);
};

hkSingletonInitNode* hkSingletonInitNode::FUN_14175b7b0(char const * targetName)
{
    hkSingletonInitNode* node = this;
    do
    {
        char const * name = node->name;
        if (name != NULL && hkString::strCmp(targetName, name) == 0)
            return node;
        node = node->next;
    } while (node != NULL);
    return NULL;
}
}   // namespace f4m_14175b7b0

// @f4 0x14175b800
namespace f4m_14175b800 {
// src: PC_PDB_2019 0x14175b800
// hkStringMap<hkSingletonInitNode const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

struct hkSingletonInitNode;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkSingletonInitNode const*, hkContainerHeapAllocator>;
}   // namespace f4m_14175b800

// @f4 0x14175b850
namespace f4m_14175b850 {
struct String_14175b850
{
    char* data;          
    uint32_t size;       
    uint32_t capacity;   
    char inlineBuffer[8];
};
uint32_t FUN_1416549e0(const void*);
void FUN_1414e3900(String_14175b850* str, int length);
void FUN_1416550a0(char* dest, const void* source, int length);

String_14175b850* FUN_14175b850(String_14175b850* str, const void* source)
{
    str->data = str->inlineBuffer;
    str->size = 0;
    str->capacity = 0x80000080;

    if (source != 0)
    {
        int length = FUN_1416549e0(source);
        FUN_1414e3900(str, length);
        FUN_1416550a0(str->data, source, length);
    }
    else
    {
        str->size = 1;
        str->inlineBuffer[0] = 0;
    }

    return str;
}
}   // namespace f4m_14175b850

// @f4 0x14175b8e0
namespace f4m_14175b8e0 {
struct Node_14175b8e0 {
    Node_14175b8e0* link; 
    uint32_t unk08;       
    uint32_t unk0c;       
};

void FUN_14175bb70(Node_14175b8e0* self, uint64_t flags);

Node_14175b8e0* FUN_14175b8e0(Node_14175b8e0* self, uint64_t* source)
{
    self->link = self + 1;
    self->unk08 = 0;
    self->unk0c = 0x80000080;
    uint64_t flags = *source & 0xfffffffffffffffe;
    FUN_14175bb70(self, flags);
    return self;
}
}   // namespace f4m_14175b8e0

// @f4 0x14175b920
namespace f4m_14175b920 {
struct StringState_14175b920
{
    char* data;                  
    uint32_t refCount;           
    uint32_t capacity;           
    char buffer[0x10];           
};

void FUN_14175c4f0(StringState_14175b920* self, void* arg2, void* arg3, void* arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7);

StringState_14175b920* FUN_14175b920(StringState_14175b920* self, void* arg2, void* arg3, void* arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    char* buffer = self->buffer;
    self->refCount = 0;
    self->capacity = 0x80000080;
    self->data = buffer;
    *buffer = 0;
    ++self->refCount;
    FUN_14175c4f0(self, arg2, arg3, arg4, arg5, arg6, arg7);
    return self;
}
}   // namespace f4m_14175b920

// @f4 0x14175b980
namespace f4m_14175b980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};

extern unsigned char DAT_14382a4c8[];
void* FUN_1414d7140(void*, void*, Object*, int, int);
void* FUN_1416550a0(void*, void*, int);

Object* FUN_14175b980(Object* apArg1, void* apArg2, int apArg3)
{
    int tmp;
    apArg1->m8 = 0;
    apArg1->m0 = &apArg1->m10;
    apArg1->mc = 0x80000080;
    if ((apArg3 + 1) > 0x80)
    {
        FUN_1414d7140(&tmp, DAT_14382a4c8, apArg1, ((apArg3 + 1) < 0x100 ? 0x100 : apArg3 + 1), 1);
    }
    (&apArg1->m8)[0] = apArg3 + 1;
    ((unsigned char*)apArg1->m0)[(__int64)apArg3] = 0;
    FUN_1416550a0(apArg1->m0, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_14175b980

// @f4 0x14175ba20
namespace f4m_14175ba20 {
struct StringSource_14175ba20
{
    char* data;
    int length;
};

struct StringDest_14175ba20
{
    char* data;
    int length;
    int capacity;
};

struct AllocatorVtbl_14175ba20
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*unk18)(void* self, int* requested);
};

extern uint8_t DAT_14382a4c8;

StringDest_14175ba20* FUN_14175ba20(StringDest_14175ba20* dest, StringSource_14175ba20* source)
{
    dest->data = (char*)(dest + 1);
    dest->length = 0;
    dest->capacity = 0x80000080;

    int length = source->length;
    if (length > 0x80)
    {
        int requested = length;
        dest->data = (char*)(*reinterpret_cast<AllocatorVtbl_14175ba20**>(&DAT_14382a4c8))->unk18(reinterpret_cast<AllocatorVtbl_14175ba20**>(&DAT_14382a4c8), &requested);
        dest->capacity = requested;
    }

    int count = source->length;
    dest->length = count;
    char* src = source->data;
    char* dst = dest->data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace f4m_14175ba20

// @f4 0x14175bac0
namespace f4m_14175bac0 {
// Havok's memory allocator interface, as used by the string buffer. The game reaches it
// through the vtable of the global temp allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& numBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The allocator object is only known by address here.
extern char DAT_14382a4c8[];

// hkString: the shared string header (pointer, size, capacity and flags).
struct hkString {
    char* m_string;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringBuf : hkString {
};

// src: PDB 1.10.155 (hkStringBuf::operator=)
hkStringBuf* FUN_14175bac0(hkStringBuf* self, const hkString* rhs)
{
    hkMemoryAllocator* const allocator = (hkMemoryAllocator*)DAT_14382a4c8;
    const int capacityAndFlags = self->m_capacityAndFlags;
    if ((capacityAndFlags & 0x3fffffff) < rhs->m_size) {
        if (capacityAndFlags >= 0) {
            allocator->bufFree(self->m_string, capacityAndFlags & 0x3fffffff);
        }
        int newCapacity = rhs->m_size;
        self->m_string = (char*)allocator->bufAlloc(newCapacity);
        self->m_capacityAndFlags = newCapacity;
    }

    const int size = rhs->m_size;
    self->m_size = size;

    char* dst = self->m_string;
    const char* src = rhs->m_string;
    for (int i = 0; i < size; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_14175bac0

// @f4 0x14175bb70
namespace f4m_14175bb70 {
struct HashSlot_14175e1d0;
struct HashTable_14175e1d0;
struct String_14175b850;
uint32_t FUN_1416549e0(const void*);
void FUN_1414e3900(String_14175b850*,int);
void FUN_1416550a0(char*,const void*,int);
void FUN_1414d7140(HashSlot_14175e1d0*,void*,HashTable_14175e1d0*,int,int);

extern uint8_t DAT_14382a4c8;

struct Object_14175bb70 {
    uint8_t* buffer;       
    uint32_t field08;      
    int32_t flags;         
};

Object_14175bb70* FUN_14175bb70(Object_14175bb70* object, void* argument)
{
    if (argument != 0)
    {
        uint32_t index = FUN_1416549e0((const void*)argument);
        FUN_1414e3900((String_14175b850*)object, index);
        FUN_1416550a0((char*)object->buffer, (const void*)argument, index);
    }
    else
    {
        int32_t state = object->flags & 0x3fffffff;
        if (state < 1)
        {
            int32_t count = state * 2;
            uint32_t result;
            FUN_1414d7140((HashSlot_14175e1d0*)&result, (void*)&DAT_14382a4c8, (HashTable_14175e1d0*)object, count > 1 ? count : 1, 1);
        }
        (&object->field08)[0] = 1;
        *object->buffer = 0;
    }
    return object;
}
}   // namespace f4m_14175bb70

// @f4 0x14175bc20
namespace f4m_14175bc20 {
struct ByteBuffer_14175bc20 {
    uint8_t* data;    
    int32_t count;    
};

int32_t FUN_14175bc20(ByteBuffer_14175bc20* buffer, uint8_t value, int32_t start, int32_t end)
{
    int32_t last = buffer->count - 1;
    int32_t limit = end < last ? end : last;
    for (int32_t i = start; i < limit; ++i) {
        if (buffer->data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace f4m_14175bc20

// @f4 0x14175bc60
namespace f4m_14175bc60 {
struct Object_14175bc60
{
    char* data;   
};

void* FUN_141654af0(char* ptr);

int FUN_14175bc60(Object_14175bc60* buffer, int unused, int offset)
{
    char* result = (char*)FUN_141654af0(buffer->data + offset);
    if (result != 0)
        return (int)(result - buffer->data);
    return -1;
}
}   // namespace f4m_14175bc60

// @f4 0x14175bd50
namespace f4m_14175bd50 {
struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    int lastIndexOf(char c, int start, int end) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bd50
int hkStringBuf::lastIndexOf(char c, int start, int end) const
{
    if (end > getLength())
    {
        end = getLength();
    }
    for (int i = end - 1; i >= start; --i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_14175bd50

// @f4 0x14175bd90
namespace f4m_14175bd90 {
namespace hkString
{
    const char* strStr(const char* haystack, const char* needle);
}

class hkStringBuf
{
public:
    int lastIndexOf(const char* needle, int startIndex, int endIndex) const;

    char* m_data;       // hkInplaceArray<char,128>::m_data
    char pad08[0x88];
};

// src: PC_PDB_2019 0x14175bd90
int hkStringBuf::lastIndexOf(const char* needle, int startIndex, int endIndex) const
{
    int result = -1;
    const char* found = hkString::strStr(m_data, needle);
    while (found)
    {
        result = (int)(found - m_data);
        found = hkString::strStr(found + 1, needle);
    }
    return result;
}
}   // namespace f4m_14175bd90

// @f4 0x14175be00
namespace f4m_14175be00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_141654840(void*);

void FUN_14175be00(Object* apArg1)
{
    FUN_141654840(apArg1->m0);
}
}   // namespace f4m_14175be00

// @f4 0x14175be10
namespace f4m_14175be10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_141654880(void*);

void FUN_14175be10(Object* apArg1)
{
    FUN_141654880(apArg1->m0);
}
}   // namespace f4m_14175be10

// @f4 0x14175be20
namespace f4m_14175be20 {
class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

namespace hkString {
int strCmp(const char* a, const char* b);
}

class hkStringBuf {
public:
    const char* cString() const { return m_string; }
    hkBool operator<(const char* other) const;
    char* m_string;   // 00 (hkInplaceArray<char,128> data)
};

// src: PC_PDB_2019 0x14175be20
hkBool hkStringBuf::operator<(const char* other) const {
    return hkString::strCmp(cString(), other) < 0;
}
}   // namespace f4m_14175be20

// @f4 0x14175be50
namespace f4m_14175be50 {
int FUN_14175be00(const void* apThis, const char* apOther);

// src: PC_PDB_2019 0x14175be50
unsigned int FUN_14175be50(const void* apThis, const char* apOther)
{
    return FUN_14175be00(apThis, apOther) == 0;
}
}   // namespace f4m_14175be50

// @f4 0x14175be70
namespace f4m_14175be70 {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 startsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175be70
// src: PC_PDB_2019 0x14175be70
hkBool32 hkStringBuf::startsWith(const char* s) const
{
    int i = 0;
    for (; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (m_string[i] != s[i])
        {
            return false;
        }
    }
    return s[i] == 0;
}
}   // namespace f4m_14175be70

// @f4 0x14175bec0
namespace f4m_14175bec0 {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);

    inline char toLower(char c)
    {
        return static_cast<char>((c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c);
    }
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 startsWithCase(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bec0
hkBool32 hkStringBuf::startsWithCase(const char* s) const
{
    for (int i = 0; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (hkString::toLower(m_string[i]) != hkString::toLower(s[i]))
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14175bec0

// @f4 0x14175bf20
namespace f4m_14175bf20 {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}

struct hkContainerTempAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 endsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bf20
hkBool32 hkStringBuf::endsWith(const char* s) const
{
    int len = hkString::strLen(s);
    if (len > getLength())
    {
        return false;
    }
    int offset = getLength() - len;
    for (int i = 0; i < len; ++i)
    {
        if (m_string.begin()[offset + i] != s[i])
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14175bf20

// @f4 0x14175bf90
namespace f4m_14175bf90 {
struct String_14175bf90 {
    char* data;      
    int32_t length;  
};
uint32_t FUN_1416549e0(const void*);

static inline int lower_14175bf90(char c)
{
    if ((uint8_t)(c - 0x41) <= 0x19)
        return (int)(int8_t)c + 0x20;
    return (int)(int8_t)c;
}

int FUN_14175bf90(String_14175bf90* str, const char* text)
{
    int start = FUN_1416549e0((const void*)text);
    int length = str->length;
    if (start > length - 1)
        return 0;

    int tail = length - start - 1;
    int64_t skip = (int64_t)tail;
    int64_t limit = (int64_t)start;

    for (int64_t i = 0; i < limit; ++i)
    {
        if ((char)lower_14175bf90(str->data[skip + i]) != (char)lower_14175bf90(text[i]))
            return 0;
    }
    return 1;
}
}   // namespace f4m_14175bf90
