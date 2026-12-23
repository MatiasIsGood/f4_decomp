// src/f4staging/f4blk_142120000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142123030
namespace f4m_142123030 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    __int64 m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* m28; // +0x28
};

void FUN_142124340(Object*, void*, void*, void*);

void* FUN_142123030(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m18 = 0x200;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = apArg4;
    FUN_142124340(apArg1, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_142123030

// @f4 0x142123070
namespace f4m_142123070 {
extern uint8_t DAT_142e0f314[];
extern void FUN_14211d7a0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14211e010(uint64_t, uint64_t);
extern void FUN_142125710(uint64_t, uint64_t);

uint64_t * FUN_142123070(uint64_t *argument1,uint8_t *argument2,uint64_t argument3)
{
  uint64_t value1;
  uint8_t *value2;

  argument1[3] = 0x200;
  argument1[5] = argument3;
  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  value2 = (uint8_t *)DAT_142e0f314;
  if (argument2 != (uint8_t *)0x0) {
    value2 = argument2;
  }
  value1 = FUN_14211e010((uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  FUN_142125710((uint64_t)(argument1), (uint64_t)(value1));
  FUN_14211d7a0((uint64_t)(*argument1), (uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  return argument1;
}
}   // namespace f4m_142123070

// @f4 0x1421230e0
namespace f4m_1421230e0 {
struct HashTable_1421230e0
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t capacity;
    uint8_t unk20;
    uint8_t pad21[7];
    void* unk28;
};

uint8_t FUN_142040390(uint32_t value);

HashTable_1421230e0* FUN_1421230e0(HashTable_1421230e0* table, uint64_t count, void* allocator)
{
    table->capacity = 0x200;
    table->unk28 = allocator;
    table->unk00 = 0;
    table->unk08 = 0;
    table->unk10 = 0;
    table->unk20 = 0;

    if (count <= 0x10)
    {
        table->capacity = 0x10;
        return table;
    }

    uint8_t shift = FUN_142040390((uint32_t)(count - 1));
    int64_t rounded = (int64_t)(1 << shift);
    if (rounded == (int64_t)count)
        rounded = (int64_t)count;
    table->capacity = (uint64_t)rounded;
    return table;
}
}   // namespace f4m_1421230e0

// @f4 0x142123160
namespace f4m_142123160 {
extern long DAT_143867ca0;
extern uint64_t DAT_143867c98;

struct StringDH
{
    void* pData;
    void* pHeap;

    StringDH* FUN_142123160(void* pheap);
};

StringDH* StringDH::FUN_142123160(void* pheap)
{
    pHeap = pheap;
    _InterlockedExchangeAdd(&DAT_143867ca0, 1);
    uintptr_t dataBits = (uintptr_t)&DAT_143867c98;
    StringDH* result = this;
    pData = (void*)(dataBits | 2);
    return result;
}
}   // namespace f4m_142123160

// @f4 0x142123190
namespace f4m_142123190 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(uint64_t size, uint64_t flags);
};

struct StringData
{
    uint64_t Size;
    volatile int32_t RefCount;
    char Data[1];
};


}

extern Scaleform::StringData DAT_143867c98;
extern long DAT_143867ca0;

namespace Scaleform
{
class String
{
public:
    struct InitStruct
    {
        virtual void Slot0() const;
        virtual void InitString(char* buffer, uint64_t size) const = 0;
    };

    struct NoConstructor
    {
    };

    String(NoConstructor)
    {
    }

    uintptr_t HeapTypeBits;
};

class StringDH : public String
{
public:
    StringDH(MemoryHeap* pheap, const InitStruct& src, uint64_t size);

    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x142123190
StringDH::StringDH(MemoryHeap* pheap, const InitStruct& src, uint64_t size)
    : String(NoConstructor()), pHeap(pheap)
{
    StringData* data;
    if (size == 0)
    {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        data = &DAT_143867c98;
    }
    else
    {
        data = (StringData*)pheap->Alloc(size + 0x10, 0);
        data->Data[size] = 0;
        data->RefCount = 1;
        data->Size = size;
    }
    HeapTypeBits = (uintptr_t)data | 2;
    src.InitString(((StringData*)(HeapTypeBits & ~(uintptr_t)3))->Data, size);
}
}
}   // namespace f4m_142123190

// @f4 0x142123220
namespace f4m_142123220 {
struct StringPartsResult_142123220
{
    void* encodedBuffer;    
    void* owner;            
};

extern void* DAT_143867c98;
extern long DAT_143867ca0;

void* FUN_142123ee0(StringPartsResult_142123220* result, void* owner, size_t totalLength, uint32_t flags,
                    const char* first, size_t firstLength, const char* second, size_t secondLength);

StringPartsResult_142123220* FUN_142123220(StringPartsResult_142123220* result, void* owner,
                                            const char* first, const char* second, const char* third)
{
    result->encodedBuffer = &DAT_143867c98;
    _InterlockedExchangeAdd(&DAT_143867ca0, 1);

    size_t firstLength = first ? strlen(first) : 0;
    size_t secondLength = second ? strlen(second) : 0;
    size_t thirdLength = third ? strlen(third) : 0;

    void* buffer = FUN_142123ee0(result, owner, firstLength + secondLength + thirdLength, 0,
                                 first, firstLength, second, secondLength);
    memcpy((char*)buffer + secondLength + (firstLength + 12), third, thirdLength);

    void* encoded = (void*)((uintptr_t)buffer | 2);
    result->owner = owner;
    result->encodedBuffer = encoded;
    return result;
}
}   // namespace f4m_142123220

// @f4 0x142123320
namespace f4m_142123320 {
namespace Scaleform {

// src: PDB 1.10.155
class MemoryHeap {
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

struct NoConstructor {};

struct StringDataDesc {
    unsigned __int64 Size;
    volatile long RefCount;
    char Data[1];
};

struct String {
    String(const NoConstructor&) {}
    union {
        StringDataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

struct FUN_142123320 : String {
    FUN_142123320(MemoryHeap* pheap, const char* pdata);
    MemoryHeap* pHeap;
};

}  // namespace Scaleform

extern unsigned char DAT_143867c98[];
extern volatile long DAT_143867ca0;
extern "C" void* memcpy(void* dest, const void* src, unsigned __int64 count);

// Builds a reference-counted or heap-allocated string payload and tags the low bits of its handle.
Scaleform::FUN_142123320::FUN_142123320(MemoryHeap* pheap, const char* pdata)  // src: PC_PDB_2019 0x142123320
    : String(NoConstructor())
{
    unsigned __int64 size = pdata != nullptr ? strlen(pdata) : 0;
    pHeap = pheap;

    StringDataDesc* pdesc;
    if (size == 0) {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        pdesc = (StringDataDesc*)DAT_143867c98;
    } else {
        pdesc = (StringDataDesc*)pheap->Alloc_2(size + 16, nullptr);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size;
    }
    memcpy(pdesc->Data, pdata, size);
    pData = pdesc;
    HeapTypeBits |= 2;
}
}   // namespace f4m_142123320

// @f4 0x1421233d0
namespace f4m_1421233d0 {
namespace Scaleform {
class AllocInfo;
class MemoryHeap {
    const void* const* methods;
public:
    void* Alloc(size_t size,const AllocInfo* info) {
        typedef void* (*Allocate)(MemoryHeap*,size_t,const AllocInfo*);
        return reinterpret_cast<Allocate>(const_cast<void*>(methods[10]))(this,size,info);
    }
};
class String {
public:
    struct DataDesc {size_t Size;volatile long RefCount;char Data[1];};
    struct NoConstructor {};
    union {DataDesc* pData;uintptr_t HeapTypeBits;};
protected:String(const NoConstructor&) {}
};
class StringDH:public String {
public:
    MemoryHeap* pHeap;
    StringDH(MemoryHeap* heap,const char* source,size_t size);
};
}
extern Scaleform::String::DataDesc DAT_143867c98;
// src: PC_PDB_2019 0x1421233d0
Scaleform::StringDH::StringDH(MemoryHeap* heap,const char* source,size_t size):String(NoConstructor()),pHeap(heap) {
    DataDesc* data;
    if(size==0){
        _InterlockedExchangeAdd(&DAT_143867c98.RefCount,1);
        data=&DAT_143867c98;
    } else {
        data=static_cast<DataDesc*>(heap->Alloc(sizeof(DataDesc)+size,0));
        data->Data[size]=0;
        data->RefCount=1;
        data->Size=size;
    }
    memcpy(data->Data,source,size);
    HeapTypeBits=reinterpret_cast<uintptr_t>(data)|2;
}
}   // namespace f4m_1421233d0

// @f4 0x142123470
namespace f4m_142123470 {
extern void* DAT_143867c98;
extern long DAT_143867ca0;

void FUN_1421239a0(void* object, void* arg);

struct Object_142123470
{
    void* vftable;   
    void* unk08;     
};

Object_142123470* FUN_142123470(Object_142123470* object, void* arg, void* extra)
{
    object->vftable = &DAT_143867c98;
    long oldValue = 1;
    _InterlockedExchangeAdd(&DAT_143867ca0, oldValue);
    object->unk08 = arg;
    if (extra != 0)
        FUN_1421239a0(object, extra);
    return object;
}
}   // namespace f4m_142123470

// @f4 0x1421234b0
namespace f4m_1421234b0 {
namespace Scaleform {
class MemoryHeap {
public:
    void** vtable;
    MemoryHeap* GetAllocHeap(const void* address) {
        typedef MemoryHeap* (*GetHeapFn)(MemoryHeap*, const void*);
        return reinterpret_cast<GetHeapFn>(vtable[15])(this, address);
    }
    void* Alloc(uint64_t size, const void* info) {
        typedef void* (*AllocFn)(MemoryHeap*, uint64_t, const void*);
        return reinterpret_cast<AllocFn>(vtable[10])(this, size, info);
    }
};
extern MemoryHeap* DAT_146577eb0;
class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile long RefCount;
        char Data[1];
    };
    struct InitStruct {
        virtual ~InitStruct();
        virtual void InitString(char* data, uint64_t size) const = 0;
    };
    struct NoConstructor {};
    union { DataDesc* pData; uintptr_t HeapTypeBits; };
protected:
    String(const NoConstructor&) {}
};
class StringLH : public String {
public:
    StringLH(const InitStruct& src, uint64_t size);
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;
extern Scaleform::String::DataDesc DAT_143867c98;
extern long DAT_143867ca0;
// src: PC_PDB_2019 0x1421234b0
Scaleform::StringLH::StringLH(const InitStruct& src, uint64_t size)
    : String(NoConstructor())
{
    MemoryHeap* heap = f4m_1421234b0::DAT_146577eb0->GetAllocHeap(this);
    DataDesc* descriptor;
    if (!size) {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        descriptor = &DAT_143867c98;
    } else {
        descriptor = static_cast<DataDesc*>(heap->Alloc(size + sizeof(DataDesc), 0));
        descriptor->Data[size] = 0;
        descriptor->RefCount = 1;
        descriptor->Size = size;
    }
    HeapTypeBits = reinterpret_cast<uintptr_t>(descriptor) | 1;
    src.InitString(reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3))->Data, size);
}
}   // namespace f4m_1421234b0

// @f4 0x142123550
namespace f4m_142123550 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(uint64_t size, uint64_t flags);
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

struct StringData
{
    uint64_t Size;
    volatile int32_t RefCount;
    char Data[1];
};
}

extern Scaleform::StringData DAT_143867c98;
extern long DAT_143867ca0;
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
class String
{
public:
    struct NoConstructor
    {
    };

    String(NoConstructor)
    {
    }

    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
public:
    StringLH(const char* pdata);
};

// src: PC_PDB_2019 0x142123550
StringLH::StringLH(const char* pdata) : String(NoConstructor())
{
    uint64_t length = pdata ? strlen(pdata) : 0;
    MemoryHeap* heap = DAT_146577eb0->GetAllocHeap(this);
    StringData* data;
    if (length == 0)
    {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        data = &DAT_143867c98;
    }
    else
    {
        data = static_cast<StringData*>(heap->Alloc(length + 0x10, 0));
        data->Data[length] = 0;
        data->RefCount = 1;
        data->Size = length;
    }
    memcpy(data->Data, pdata, length);
    HeapTypeBits = reinterpret_cast<uintptr_t>(data) | 1;
}
}
}   // namespace f4m_142123550

// @f4 0x142123610
namespace f4m_142123610 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap {
public:
    struct AllocInfo;
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* Realloc(void* p, UPInt newSize);
    virtual void Free(void* p);
    virtual void FreeAutoHeap(void* p);
    virtual void GetUserData();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};



class String;
class String {
public:
    struct NoConstructor {};
    struct DataDesc {
        UPInt Size;
        volatile long RefCount;
        char Data[1];
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    };
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    String(const NoConstructor&) {}



    static DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
    static DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize) {
        DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
        memcpy(pdesc->Data, pdata, copySize);
        return pdesc;
    }

    void SetDataLcl(DataDesc* pdesc) { HeapTypeBits = (UPInt)pdesc | HT_Local; }

    union {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

extern MemoryHeap* DAT_146577eb0;
extern String::DataDesc DAT_143867c98;
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize) {
        DataDesc* pdesc;
        if (size == 0) {
            DAT_143867c98.AddRef();
            return &DAT_143867c98;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }
class StringLH : public String {
public:
    StringLH(const char* pdata, UPInt size);
};

// src: PC_PDB_2019 0x142123610
StringLH::StringLH(const char* pdata, UPInt size) : String(NoConstructor())
{
    DataDesc* pdesc = AllocData(DAT_146577eb0->GetAllocHeap(this), size, 0);
    memcpy(pdesc->Data, pdata, size);
    SetDataLcl(pdesc);
}

}
}   // namespace f4m_142123610

// @f4 0x1421236b0
namespace f4m_1421236b0 {
extern void *DAT_143867c98;
extern long DAT_143867ca0;

void FUN_1421239a0();

struct UnkObject_1421236b0 {
    void *vftable;   
};

UnkObject_1421236b0 *FUN_1421236b0(UnkObject_1421236b0 *object, void *tag)
{
    object->vftable = &DAT_143867c98;
    _InterlockedExchangeAdd(&DAT_143867ca0, 1);
    if (tag != 0)
        FUN_1421239a0();
    return object;
}
}   // namespace f4m_1421236b0

// @f4 0x1421236f0
namespace f4m_1421236f0 {
extern long DAT_143867ca0;
extern void* DAT_143867c98;

struct RefCountedHandle_1421236f0
{
    uint64_t value;
};

RefCountedHandle_1421236f0* FUN_1421236f0(RefCountedHandle_1421236f0* result)
{
    _InterlockedExchangeAdd((long*)&DAT_143867ca0, 1);
    result->value = (uint64_t)((uintptr_t)&DAT_143867c98 | 1);
    return result;
}
}   // namespace f4m_1421236f0

// @f4 0x142123710
namespace f4m_142123710 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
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
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* DAT_146577eb0;

void FUN_142123710(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        DAT_146577eb0->unknown060(data);
}
}   // namespace f4m_142123710

// @f4 0x142123730
namespace f4m_142123730 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142123730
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
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return DAT_146577eb0; }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  { return DAT_146577eb0->GetAllocHeap(p); }
};
}
namespace Scaleform {
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift   = (sizeof(UPInt)*8 - 1)
    };
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    AddRef()
        {
            AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, 1);
        }
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
        static UPInt GetLengthFlagBit()     { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt       GetSize() const         { return Size & ~GetLengthFlagBit() ; }
        UPInt       GetLengthFlag()  const  { return Size & GetLengthFlagBit(); }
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
    inline HeapType    GetHeapType() const { return (HeapType) (HeapTypeBits & HT_Mask); }
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
    inline void        SetData(DataDesc* pdesc)
    {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }
    DataDesc*   AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                               const char* pdata, UPInt copySize);
public:
    MemoryHeap* GetHeap() const;
    void        operator =  (const String& src);
};
class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    MemoryHeap* GetHeap() const { return pHeap; }
};
}
namespace Scaleform {
MemoryHeap*    String::GetHeap() const
{
    MemoryHeap* pheap = 0;
    switch(GetHeapType())
    {
    case HT_Global:
        pheap = Memory::GetGlobalHeap();
        break;
    case HT_Local:
        pheap = Memory::GetHeapByAddress(this);
        break;
    case HT_Dynamic:
        pheap = ((const StringDH*)this)->GetHeap();
        break;
    default:;
    }
    return pheap;
}
void    String::operator = (const String& src)
{
    MemoryHeap* pheap = GetHeap();
    DataDesc*    psdata = src.GetData();
    DataDesc*    pdata = GetData();
    if (pheap == src.GetHeap())
    {
        SetData(psdata);
        psdata->AddRef();
    }
    else
    {
        SetData(AllocDataCopy1(pheap, psdata->GetSize(), psdata->GetLengthFlag(),
                               psdata->Data, psdata->GetSize()));
    }
    pdata->Release();
}
}
}   // namespace f4m_142123730

// @f4 0x142123870
namespace f4m_142123870 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned int UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    namespace Memory
    {
        inline MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    }

    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucsCharacter);
    }

    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap())
            : pData(0), Size(0), BufferSize(0), GrowSize(512), LengthIsSize(false), pHeap(pheap)
        {
        }
        ~StringBuffer()
        {
            if (pData)
                DAT_146577eb0->Free(pData);
        }

        UPInt GetSize() const { return Size; }
        const char* ToCStr() const { return pData ? pData : ""; }

        void Reserve(UPInt size)
        {
            if (size >= BufferSize)
            {
                BufferSize = (size + 1 + GrowSize - 1) & ~(GrowSize - 1);
                if (!pData)
                    pData = (char*)pHeap->Alloc(BufferSize);
                else
                    pData = (char*)DAT_146577eb0->Realloc(pData, BufferSize);
            }
        }
        void Resize(UPInt size)
        {
            Reserve(size);
            LengthIsSize = false;
            Size = size;
            if (pData)
                pData[Size] = 0;
        }
        void AppendChar(UInt32 ch)
        {
            char buff[8];
            UPInt origSize = GetSize();
            SPInt srcSize = 0;
            UTF8Util::EncodeChar(buff, &srcSize, ch);
            UPInt newSize = origSize + srcSize;
            Resize(newSize);
            memcpy(pData + origSize, buff, srcSize);
        }
        void AppendString(const char* putf8str, SPInt utf8StrSz = -1)
        {
            if (!putf8str || !utf8StrSz)
                return;
            if (utf8StrSz == -1)
                utf8StrSz = (SPInt)strlen(putf8str);
            UPInt origSize = GetSize();
            UPInt newSize = origSize + utf8StrSz;
            Resize(newSize);
            memcpy(pData + origSize, putf8str, utf8StrSz);
        }

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = DAT_146577eb0;
                break;
            case HT_Local:
                heap = DAT_146577eb0->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        void operator=(const StringBuffer& src);
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
        DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize);

        static void EscapeSpecialHTML(const char* psrc, UPInt length, String* pescapedStr);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc DAT_143867c98;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            DAT_143867c98.AddRef();
            return &DAT_143867c98;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    inline String::DataDesc* String::AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize)
    {
        DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
        memcpy(pdesc->Data, pdata, copySize);
        return pdesc;
    }

    // src: PC_PDB_2019 0x142123870
    void String::operator=(const StringBuffer& src)
    {
        DataDesc* polddata = GetData();
        SetData(AllocDataCopy1(GetHeap(), src.GetSize(), 0, src.ToCStr(), src.GetSize()));
        polddata->Release();
    }

}
}   // namespace f4m_142123870

// @f4 0x142123970
namespace f4m_142123970 {
// src: PC_PDB_2019 0x142123970
namespace Scaleform {

class String
{
public:
    struct DataDesc;

    DataDesc* pData;    // 0x00

    void AssignString(const char* pstr, size_t len);
    void operator=(const char* pstr);
};

void String::operator=(const char* pstr)
{
    AssignString(pstr, pstr ? strlen(pstr) : 0);
}

}
}   // namespace f4m_142123970

// @f4 0x1421239a0
namespace f4m_1421239a0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            UPInt GetLengthFlag() const { return Size & ((UPInt)0x8000000000000000); }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = DAT_146577eb0;
                break;
            case HT_Local:
                heap = DAT_146577eb0->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        void operator=(const wchar_t* pwstr);
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);


    public:
        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };

    namespace UTF8Util
    {
        __int64 GetEncodeStringSize(const wchar_t* pchar, __int64 length = -1);
        void EncodeString(char* pbuff, const wchar_t* pchar, __int64 length = -1);
    }
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc DAT_143867c98;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            DAT_143867c98.AddRef();
            return &DAT_143867c98;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    // src: PC_PDB_2019 0x1421239a0
    void String::operator=(const wchar_t* pwstr)
    {
        DataDesc* poldData = GetData();
        UPInt size = pwstr ? (UPInt)UTF8Util::GetEncodeStringSize(pwstr) : 0;
        DataDesc* pnewData = AllocData(GetHeap(), size, 0);
        UTF8Util::EncodeString(pnewData->Data, pwstr);
        SetData(pnewData);
        poldData->Release();
    }
}
}   // namespace f4m_1421239a0

// @f4 0x142123ab0
namespace f4m_142123ab0 {
extern uint8_t DAT_142c4bb83[];
extern void FUN_142125710(uint64_t, uint64_t);

void FUN_142123ab0(uint64_t *argument1,uint64_t *argument2)
{
  uint8_t *value1;

  argument1[5] = argument2[5];
  argument1[3] = argument2[3];
  FUN_142125710((uint64_t)(argument1), (uint64_t)(argument2[1]));
  value1 = (uint8_t *)DAT_142c4bb83;
  if ((uint8_t *)*argument2 != (uint8_t *)0x0) {
    value1 = (uint8_t *)*argument2;
  }
  memcpy((void *)(*argument1), (const void *)(value1), (size_t)(argument2[1]));
  *(uint8_t *)(argument1 + 4) = *(uint8_t *)(argument2 + 4);
  return;
}
}   // namespace f4m_142123ab0

// @f4 0x142123b10
namespace f4m_142123b10 {
extern void FUN_142125710(uint64_t, uint64_t);

void FUN_142123b10(uint64_t *argument1,uint64_t *argument2)
{
  FUN_142125710((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  memcpy((void *)(*argument1), (const void *)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (size_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  return;
}
}   // namespace f4m_142123b10

// @f4 0x142123b70
namespace f4m_142123b70 {
extern char DAT_142c4bb83;

struct StringBuilder_142123b70
{
    char* data;                  
};

void FUN_142125710(StringBuilder_142123b70* self, size_t length);

void FUN_142123b70(StringBuilder_142123b70* self, const char* text)
{
    const char* source = text ? text : &DAT_142c4bb83;
    size_t length = strlen(source);
    FUN_142125710(self, length);
    memcpy(self->data, source, length);
}
}   // namespace f4m_142123b70

// @f4 0x142123bd0
namespace f4m_142123bd0 {
extern uint8_t DAT_142e0f314[];
extern void FUN_14211d7a0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14211e010(uint64_t, uint64_t);
extern void FUN_142125710(uint64_t, uint64_t);

void FUN_142123bd0(uint64_t *argument1,uint8_t *argument2)
{
  uint64_t value1;
  uint8_t *value2;

  value2 = (uint8_t *)DAT_142e0f314;
  if (argument2 != (uint8_t *)0x0) {
    value2 = argument2;
  }
  value1 = FUN_14211e010((uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  FUN_142125710((uint64_t)(argument1), (uint64_t)(value1));
  FUN_14211d7a0((uint64_t)(*argument1), (uint64_t)(value2), (uint64_t)(0xffffffffffffffff));
  return;
}
}   // namespace f4m_142123bd0

// @f4 0x142123c50
namespace f4m_142123c50 {
void FUN_142122aa0(void*, void*, void*);
void FUN_142123ce0(void*, void*);

void* FUN_142123c50(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_142122aa0(apArg2, apArg1, apArg3);
    FUN_142123ce0(apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_142123c50

// @f4 0x142123c90
namespace f4m_142123c90 {
extern uint8_t DAT_142c4bb83[];
extern void FUN_142122aa0(uint64_t, uint64_t);
extern void FUN_142124140(uint64_t, uint64_t, uint64_t);

uint64_t FUN_142123c90(uint64_t argument1,uint64_t argument2,uint8_t *argument3)
{
  uint8_t *value1;

  FUN_142122aa0((uint64_t)(argument2), (uint64_t)(argument1));
  value1 = (uint8_t *)DAT_142c4bb83;
  if (argument3 != (uint8_t *)0x0) {
    value1 = argument3;
  }
  FUN_142124140((uint64_t)(argument2), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
  return argument2;
}
}   // namespace f4m_142123c90

// @f4 0x142123ce0
namespace f4m_142123ce0 {
// FUN_142123ce0: 241 bytes.
// Real name (PC_PDB_2019): Scaleform::String::operator+=
// Declaration: void Scaleform::String::operator+=(Scaleform::String const& src)
// Decorated: ??YString@Scaleform@@QEAAXAEBV01@@Z
// Original source file: Scaleform/Kernel/SF_String.cpp
// Tag it: // src: PC_PDB_2019 0x142123ce0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142123ce0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform GFx SDK (MemoryHeap virtual interface; only the slots used here are named)
class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* ptr);
    virtual void Unknown13();
    virtual void Unknown14();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap* DAT_146577eb0;

const UPInt String_LengthIsSize = (UPInt)1 << 63;

class String
{
public:
    enum HeapType
    {
        HT_Global = 0,
        HT_Local = 1,
        HT_Dynamic = 2,
        HT_Mask = 3
    };

    struct DataDesc
    {
        UPInt Size;
        volatile long RefCount;
        char Data[1];

        UPInt GetSize() const { return Size & ~String_LengthIsSize; }
        UPInt GetLengthFlag() const { return Size & String_LengthIsSize; }
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                DAT_146577eb0->Free(this);
            }
        }
    };

    void operator+=(const String& src);

protected:
    DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                             const char* pdata1, UPInt size1, const char* pdata2, UPInt size2);

    HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
    void SetData(DataDesc* pdesc) { HeapType ht = GetHeapType(); pData = pdesc; HeapTypeBits |= ht; }
    MemoryHeap* GetHeap() const;

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

// String with its own heap pointer (HT_Dynamic).
class StringDH : public String
{
public:
    MemoryHeap* pHeap;
};

inline MemoryHeap* String::GetHeap() const
{
    MemoryHeap* heap = 0;
    switch (GetHeapType())
    {
    case HT_Global:
        heap = DAT_146577eb0;
        break;
    case HT_Local:
        heap = DAT_146577eb0->GetAllocHeap(this);
        break;
    case HT_Dynamic:
        heap = ((const StringDH*)this)->pHeap;
        break;
    }
    return heap;
}

// src: PC_PDB_2019 0x142123ce0
void String::operator+=(const String& src)
{
    DataDesc* pdata = GetData();
    DataDesc* psrcData = src.GetData();
    UPInt lsize = pdata->GetSize();
    UPInt srcSize = psrcData->GetSize();
    UPInt lengthIsSize = psrcData->Size & pdata->Size & String_LengthIsSize;

    SetData(AllocDataCopy2(GetHeap(), lsize + srcSize, lengthIsSize, pdata->Data, lsize, psrcData->Data, srcSize));
    pdata->Release();
}

}  // namespace Scaleform
}   // namespace f4m_142123ce0

// @f4 0x142123df0
namespace f4m_142123df0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class MemoryHeap
{
public:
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
    virtual void* unknown050(uint64_t size, uint32_t flags);
};

struct String
{
    struct DataDesc
    {
        uint64_t sizeAndFlags;
        uint32_t refCount;
        uint8_t chars[1];
    };
};

}

extern long DAT_143867ca0;
extern Scaleform::String::DataDesc DAT_143867c98;

Scaleform::String::DataDesc* FUN_142123df0(Scaleform::String* object, Scaleform::MemoryHeap* heap, uint64_t count, uint64_t flags)
{
    if (count == 0)
    {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        return &DAT_143867c98;
    }
    Scaleform::String::DataDesc* data = (Scaleform::String::DataDesc*)heap->unknown050(count + 0x10, 0);
    data->chars[count] = 0;
    data->refCount = 1;
    data->sizeAndFlags = count | flags;
    return data;
}
}   // namespace f4m_142123df0

// @f4 0x142123e60
namespace f4m_142123e60 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    void ScanFilePath(const char* url, const char** pfilename, const char** pext);
    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

    protected:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
        {
            String::DataDesc* pdesc;
            if (size == 0)
            {
                DAT_143867c98.AddRef();
                return &DAT_143867c98;
            }
            pdesc = static_cast<DataDesc*>(pheap->Alloc(sizeof(DataDesc) + size));
            pdesc->Data[size] = 0;
            pdesc->RefCount = 1;
            pdesc->Size = size | lengthIsSize;
            return pdesc;
        }

        DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize);

        // String::NullData
        static DataDesc DAT_143867c98;

    public:

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// src: PC_PDB_2019 0x142123e60
Scaleform::String::DataDesc* Scaleform::String::AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize)
{
    String::DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata, copySize);
    return pdesc;
}
}   // namespace f4m_142123e60

// @f4 0x142123ee0
namespace f4m_142123ee0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

    protected:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
        {
            String::DataDesc* pdesc;
            if (size == 0)
            {
                DAT_143867c98.AddRef();
                return &DAT_143867c98;
            }
            pdesc = static_cast<DataDesc*>(pheap->Alloc(sizeof(DataDesc) + size));
            pdesc->Data[size] = 0;
            pdesc->RefCount = 1;
            pdesc->Size = size | lengthIsSize;
            return pdesc;
        }

        DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata1, UPInt copySize1, const char* pdata2, UPInt copySize2);

        // String::NullData
        static DataDesc DAT_143867c98;

    public:

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // Finds where the file name and its extension (the last dot after the last slash) begin.
    inline void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* filename = url;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
            *pfilename = filename;
        if (pext)
            *pext = lastDot;
    }
}

// src: PC_PDB_2019 0x142123ee0
Scaleform::String::DataDesc* Scaleform::String::AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata1, UPInt copySize1, const char* pdata2, UPInt copySize2)
{
    String::DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata1, copySize1);
    memcpy(pdesc->Data + copySize1, pdata2, copySize2);
    return pdesc;
}
}   // namespace f4m_142123ee0
