// src/f4staging/f4blk_1418c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <Windows.h>

// @f4 0x1418c42c0
namespace f4m_1418c42c0 {
// FUN_1418c42c0: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1418c42c0(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1418c42c0<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1418c42c0

// @f4 0x1418c4350
namespace f4m_1418c4350 {
// src: PC_PDB_2019 0x1418c4350

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct StepWorkingData
{
    void* m_contexts;             // 0x00
    void* m_generatorOutputs;     // 0x08
    void* m_generateWorkingData;  // 0x10
    int m_numCharacters;          // 0x18
    float m_deltaTime;            // 0x1c
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(DAT_145b02960);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::StepWorkingData* hkAllocateChunk<hkbWorld::StepWorkingData>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace f4m_1418c4350

// @f4 0x1418c4380
namespace f4m_1418c4380 {
// src: PC_PDB_2019 0x1418c4380
// Allocates a chunk of hkbContext objects from the thread-local memory manager.

extern unsigned int DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Manager
{
    virtual void* v00();
    virtual void* allocate(unsigned int bytes);
};

struct ThreadData
{
    char before[0x58];
    Manager* manager;
};

void* FUN_1418c4380(int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    (void)cl;
    return data->manager->allocate((unsigned int)(numberOfObjects * 96));
}
}   // namespace f4m_1418c4380

// @f4 0x1418c43b0
namespace f4m_1418c43b0 {
// src: PC_PDB_2019 0x1418c43b0
// Allocates a chunk of hkbContext objects from the thread-local memory manager.

extern unsigned int DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Manager
{
    virtual void* v00();
    virtual void* allocate(unsigned int bytes);
};

struct ThreadData
{
    char before[0x58];
    Manager* manager;
};

void* FUN_1418c4380(int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    (void)cl;
    return data->manager->allocate((unsigned int)(numberOfObjects * 96));
}
}   // namespace f4m_1418c43b0

// @f4 0x1418c43e0
namespace f4m_1418c43e0 {
// src: PC_PDB_2019 0x1418c43e0

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct GeneratorOutput
{
    void* m_tracks;      // 0x00
    bool m_deleteTracks;  // 0x08
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(DAT_145b02960);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::GeneratorOutput* hkAllocateChunk<hkbWorld::GeneratorOutput>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace f4m_1418c43e0

// @f4 0x1418c4410
namespace f4m_1418c4410 {
extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbCharacter;

class hkLifoAllocator {
public:
    uint8_t pad00[0x10];
    int m_slabSize;
    uint8_t pad14[0x04];
    void* m_cur;
    void* m_end;

    void* allocate(int numBytes) {
        char* cur = static_cast<char*>(m_cur);
        char* next = cur + numBytes;
        if (numBytes <= m_slabSize && next <= static_cast<char*>(m_end)) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);
};

// src: PC_PDB_2019 0x1418c4410
template <typename T>
T* hkAllocateStack(int n, const char* what) {
    (void)what;
    hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = ((n * static_cast<int>(sizeof(T))) + 127) & ~127;
    return static_cast<T*>(alloc->allocate(numBytes));
}

template hkbCharacter** hkAllocateStack<hkbCharacter*>(int n, const char* what);
}   // namespace f4m_1418c4410

// @f4 0x1418c4460
namespace f4m_1418c4460 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418c4460)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418c4460 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1418c4460* self, int size);

void* FUN_1418c4460(int n, const char*) {
    StackAlloc_1418c4460* s = reinterpret_cast<StackAlloc_1418c4460*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1418c4460

// @f4 0x1418c44b0
namespace f4m_1418c44b0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418c44b0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_1418c44b0(int count)
{
    hkLifoAllocator_1418c44b0* stack = (hkLifoAllocator_1418c44b0*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 24);
}
}   // namespace f4m_1418c44b0

// @f4 0x1418c4500
namespace f4m_1418c4500 {
extern uint32_t DAT_145b02960;

struct DispatchObject_1418c4500
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t offset);
};

struct ThreadData_1418c4500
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
    uint64_t unk50;   
    DispatchObject_1418c4500* dispatcher;   
};

void FUN_1418c4500(void* arg, uint32_t index)
{
    ThreadData_1418c4500* data = (ThreadData_1418c4500*)TlsGetValue(DAT_145b02960);
    data->dispatcher->unk10(arg, index << 5);
}
}   // namespace f4m_1418c4500

// @f4 0x1418c4540
namespace f4m_1418c4540 {
extern uint32_t DAT_145b02960;

struct Target_1418c4540
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t count);
};

struct TlsBlock_1418c4540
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
    uint64_t unk50;                       
    Target_1418c4540* target;             
};

void FUN_1418c4540(void* arg, uint32_t count)
{
    TlsBlock_1418c4540* tlsBlock = (TlsBlock_1418c4540*)TlsGetValue(DAT_145b02960);
    tlsBlock->target->unk10(arg, count * 96);
}
}   // namespace f4m_1418c4540

// @f4 0x1418c4580
namespace f4m_1418c4580 {
extern uint32_t DAT_145b02960;

struct Target_1418c4580
{
    virtual void unk00();
    virtual void unk08();
    virtual void invoke(void* arg, uint32_t count);
};

struct TlsBlock_1418c4580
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
    uint64_t unk50;                       
    Target_1418c4580* target;             
};

void FUN_1418c4580(void* arg, uint32_t count)
{
    TlsBlock_1418c4580* tlsBlock = (TlsBlock_1418c4580*)TlsGetValue(DAT_145b02960);
    tlsBlock->target->invoke(arg, count * 96);
}
}   // namespace f4m_1418c4580

// @f4 0x1418c45c0
namespace f4m_1418c45c0 {
extern uint32_t DAT_145b02960;

struct DispatchInterface_1418c45c0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* arg, uint32_t tableIndex) = 0;
};

struct ThreadContext_1418c45c0
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    void* unk28;   
    void* unk30;   
    void* unk38;   
    void* unk40;   
    void* unk48;   
    void* unk50;   
    DispatchInterface_1418c45c0* dispatcher; 
};

void FUN_1418c45c0(void* arg, uint32_t index)
{
    ThreadContext_1418c45c0* context = (ThreadContext_1418c45c0*)TlsGetValue(DAT_145b02960);
    context->dispatcher->unk10(arg, index << 4);
}
}   // namespace f4m_1418c45c0

// @f4 0x1418c4600
namespace f4m_1418c4600 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c4600)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418c4600 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1418c4600* self, void* ptr, int size);

void FUN_1418c4600(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1418c4600* s = reinterpret_cast<StackAlloc_1418c4600*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1418c4600

// @f4 0x1418c4670
namespace f4m_1418c4670 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c4670)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418c4670 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1418c4670* self, void* ptr, int size);

void FUN_1418c4670(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1418c4670* s = reinterpret_cast<StackAlloc_1418c4670*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1418c4670

// @f4 0x1418c46e0
namespace f4m_1418c46e0 {
extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

void FUN_141507190(void* allocator, void* memory, int size);

namespace hkbSceneCharacters {

struct SceneCharacterInfo
{
    long long m_a;
    long long m_b;
    long long m_c;
};

}

template <class T> void hkDeallocateStack(T* memory, int count);

// src: PC_PDB_2019 0x1418c46e0
template <>
void hkDeallocateStack<hkbSceneCharacters::SceneCharacterInfo>(hkbSceneCharacters::SceneCharacterInfo* memory, int count)
{
    int bytes = (count * (int)sizeof(hkbSceneCharacters::SceneCharacterInfo) + 127) & ~127;
    void* allocator = TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & ~15;
    if (bytes <= *(int*)((char*)allocator + 0x10))
    {
        void* newTop = (char*)memory + aligned;
        if (newTop == *(void**)((char*)allocator + 0x18) &&
            *(void**)((char*)allocator + 0x28) != memory)
        {
            *(void**)((char*)allocator + 0x18) = memory;
            return;
        }
    }
    FUN_141507190(allocator, memory, aligned);
}
}   // namespace f4m_1418c46e0

// @f4 0x1418c4910
namespace f4m_1418c4910 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }

};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
class hkbSceneModifier;

// src: PC_PDB_2019 0x1418c4910
template <>
hkLocalBuffer<hkbSceneModifier*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbSceneModifier*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbSceneModifier**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1418c4910

// @f4 0x1418c4970
namespace f4m_1418c4970 {
// src: PC_PDB_2019 0x1418c4970

extern "C" DWORD DAT_145b02960;

namespace hkbSceneCharacters
{
struct SceneCharacterInfo
{
    unsigned char m_storage[24];
};
}

class hkLifoAllocator
{
public:
    void* allocate(int byteCount)
    {
        int rounded = (byteCount + 0x7f) & ~0x7f;
        char* block = m_current;
        char* next = block + rounded;
        if (rounded <= m_slabSize && next <= m_slabEnd)
        {
            m_current = next;
            return block;
        }
        return allocateFromNewSlab(rounded);
    }

protected:
    void* allocateFromNewSlab(int byteCount);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
};

template<class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int capacity, const char* what);

    T* m_data;
    int m_size;
};

template<class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    m_data = (T*)allocator->allocate((int)sizeof(T) * capacity);
    m_size = capacity;
}

template hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::hkLocalBuffer(int, const char*);
}   // namespace f4m_1418c4970

// @f4 0x1418c49e0
namespace f4m_1418c49e0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418c49e0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap_1418c49e0 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_1418c49e0* FUN_1418c49e0(int numKeys);
};
int FUN_1416dc970(int numKeys);
void FUN_1416dca00(void* self, void* buf, int bytes);

hkLocalPointerMap_1418c49e0* hkLocalPointerMap_1418c49e0::FUN_1418c49e0(int numKeys)
{
    int bytes = FUN_1416dc970(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_1418c49e0* stack = (hkLifoAllocator_1418c49e0*)TlsGetValue(DAT_145b02960);
    m_storage = stack->fastBlockAlloc(bytes);
    FUN_1416dca00(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_1418c49e0

// @f4 0x1418c4a60
namespace f4m_1418c4a60 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418c4a60 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap_1418c4a60 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_1418c4a60* FUN_1418c4a60(int numKeys);
};
int FUN_1416dc970(int numKeys);
void FUN_1416dca00(void* self, void* buf, int bytes);

hkLocalPointerMap_1418c4a60* hkLocalPointerMap_1418c4a60::FUN_1418c4a60(int numKeys)
{
    int bytes = FUN_1416dc970(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_1418c4a60* stack = (hkLifoAllocator_1418c4a60*)TlsGetValue(DAT_145b02960);
    m_storage = stack->fastBlockAlloc(bytes);
    FUN_1416dca00(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_1418c4a60

// @f4 0x1418c4ce0
namespace f4m_1418c4ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};

void FUN_14174e170(void*, int);

void* FUN_1418c4ce0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_14174e170(&apArg1->m10, 0);
    return apArg1;
}
}   // namespace f4m_1418c4ce0

// @f4 0x1418c4d50
namespace f4m_1418c4d50 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c4d50)

struct hkMemoryAllocator_1418c4d50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418c4d50 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418c4d50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418c4d50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418c4d50<Elem_1418c4d50>;
}   // namespace f4m_1418c4d50

// @f4 0x1418c4db0
namespace f4m_1418c4db0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c4db0)

struct hkMemoryAllocator_1418c4db0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418c4db0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418c4db0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418c4db0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418c4db0<Elem_1418c4db0>;
}   // namespace f4m_1418c4db0

// @f4 0x1418c4e10
namespace f4m_1418c4e10 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418c4e10)

struct hkMemoryAllocator_1418c4e10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418c4e10 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_1418c4e10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418c4e10() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418c4e10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418c4e10<Elem_1418c4e10>;
}   // namespace f4m_1418c4e10

// @f4 0x1418c4e70
namespace f4m_1418c4e70 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbSceneModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1418c4e70
template <>
hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_1418c4e70
