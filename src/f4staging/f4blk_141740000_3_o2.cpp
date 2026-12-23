// src/f4staging/f4blk_141740000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141743750
namespace f4m_141743750 {
// FUN_141743750: destroys a run of reference-counted object pointers from the last to the first, releasing each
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
    static void FUN_141743750(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_141743750<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141743750

// @f4 0x141743800
namespace f4m_141743800 {
// src: PC_PDB_2019 0x141743800

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
};

class hkMemoryRouter
{
public:
    static void* easyAlloc(hkMemoryAllocator& allocator, int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};



template <typename T>
T* hkAllocate(int numberOfObjects, int alignment)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(DAT_145b02960);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template float* hkAllocate<float>(int numberOfObjects, int alignment);
}   // namespace f4m_141743800

// @f4 0x141743830
namespace f4m_141743830 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743830)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743830 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141743830* self, int size);

void* FUN_141743830(int n, const char*) {
    StackAlloc_141743830* s = reinterpret_cast<StackAlloc_141743830*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141743830

// @f4 0x141743880
namespace f4m_141743880 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743880)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743880 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141743880* self, int size);

void* FUN_141743880(int n, const char*) {
    StackAlloc_141743880* s = reinterpret_cast<StackAlloc_141743880*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141743880

// @f4 0x1417438d0
namespace f4m_1417438d0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1417438d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1417438d0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1417438d0* self, int size);

void* FUN_1417438d0(int n, const char*) {
    StackAlloc_1417438d0* s = reinterpret_cast<StackAlloc_1417438d0*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1417438d0

// @f4 0x141743920
namespace f4m_141743920 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743920)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743920 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141743920* self, int size);

void* FUN_141743920(int n, const char*) {
    StackAlloc_141743920* s = reinterpret_cast<StackAlloc_141743920*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141743920

// @f4 0x141743970
namespace f4m_141743970 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141743970)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743970 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141743970* self, int size);

void* FUN_141743970(int n, const char*) {
    StackAlloc_141743970* s = reinterpret_cast<StackAlloc_141743970*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141743970

// @f4 0x1417439c0
namespace f4m_1417439c0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417439c0 {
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

void* FUN_1417439c0(int count)
{
    hkLifoAllocator_1417439c0* stack = (hkLifoAllocator_1417439c0*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_1417439c0

// @f4 0x141743a10
namespace f4m_141743a10 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414aea50(uint64_t, uint64_t);

void FUN_141743a10(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414aea50((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141743a10

// @f4 0x141743a40
namespace f4m_141743a40 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743a40)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743a40 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141743a40* self, void* ptr, int size);

void FUN_141743a40(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141743a40* s = reinterpret_cast<StackAlloc_141743a40*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141743a40

// @f4 0x141743ab0
namespace f4m_141743ab0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743ab0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743ab0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141743ab0* self, void* ptr, int size);

void FUN_141743ab0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141743ab0* s = reinterpret_cast<StackAlloc_141743ab0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141743ab0

// @f4 0x141743b20
namespace f4m_141743b20 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743b20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743b20 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141743b20* self, void* ptr, int size);

void FUN_141743b20(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141743b20* s = reinterpret_cast<StackAlloc_141743b20*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141743b20

// @f4 0x141743b90
namespace f4m_141743b90 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743b90)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743b90 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141743b90* self, void* ptr, int size);

void FUN_141743b90(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141743b90* s = reinterpret_cast<StackAlloc_141743b90*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141743b90

// @f4 0x141743c00
namespace f4m_141743c00 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141743c00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141743c00 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_141743c00* self, void* ptr, int size);

void FUN_141743c00(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_141743c00* s = reinterpret_cast<StackAlloc_141743c00*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_141743c00

// @f4 0x141743c70
namespace f4m_141743c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_141743c70 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x141743c70 (hkDeallocateStack<hkbGeneratorOutput>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_141743c70(Element_141743c70* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_141743c70) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_141743c70

// @f4 0x141743ce0
namespace f4m_141743ce0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0;
};

struct Object2
{
    void* m0;
    int m8;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object5* m8;
    void* m10;
    uint8_t pad18[0x24];
    int8_t m3c;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(void*);
    uint8_t pad8[0x70];
    Object8* m78;
};

struct Object6
{
    uint8_t pad0[0x58];
    Object7* m58;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object8
{
    uint8_t pad0[0x80];
    void* m80;
    int m88;
    unsigned char m8c;
    uint8_t pad8d[0x13];
    unsigned int ma0;
    int ma4;
};

extern int DAT_145b02960;
extern void* (*DAT_142c175d0)(int);
void FUN_1414b0100(void*);
void FUN_1414b01c0(void*);
void* FUN_1418bba60(void*);

void FUN_141743ce0(Object* apArg1, Object4* apArg2)
{
    __int64 errorString;
    FUN_1414b0100(&errorString);
    int count = apArg1->me0->m8;
    int index = 0;
    if (count > 0)
    {
        do
        {
            Object3* node = (Object3*)((void**)apArg1->me0->m0)[index];
            if (((uint8_t)(((uint32_t)node->m3c) >> 1) & 1) != 0)
            {
                Object5* clone = node->m8;
                if (clone->vf13(apArg2->m0, &errorString) != 0)
                {
                    apArg2->m10 = node->m10;
                    clone->vf25(apArg2);
                }
                else
                {
                    if (clone->m78 == 0)
                    {
                        Object6* tls = (Object6*)DAT_142c175d0(DAT_145b02960);
                        void* allocated = tls->m58->vf1(0xa8);
                        void* syncInfo = allocated;
                        if (allocated != 0)
                        {
                            syncInfo = FUN_1418bba60(allocated);
                        }
                        else
                        {
                            syncInfo = 0;
                        }
                        clone->m78 = (Object8*)syncInfo;
                    }
                    Object8* syncInfo2 = clone->m78;
                    syncInfo2->m8c = 0;
                    syncInfo2->m80 = 0;
                    syncInfo2->m88 = 0x3f800000;
                    syncInfo2->ma4 = 0x3f800000;
                    syncInfo2->ma0 = 0xbf800000;
                }
            }
            index++;
        } while (index < count);
    }
    FUN_1414b01c0(&errorString);
}
}   // namespace f4m_141743ce0

// @f4 0x141743e10
namespace f4m_141743e10 {
uint8_t FUN_1414b0100(uint8_t *);
void FUN_1414b01c0(uint8_t *);
inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

void FUN_141743e10(uint8_t *self,uint8_t *a1)
{
    int v1;
    int64_t v2;
    int64_t *v3;
    int64_t v4;
    uint64_t home_8;

    FUN_1414b0100((uint8_t *)(&home_8));
    v1 = *(int *)(*(int64_t *)(self + 0xe0) + 8);
    for (v4 = 0; v4 < v1; v4 = v4 + 1) {
        v2 = *(int64_t *)(**(int64_t **)(self + 0xe0) + v4 * 8);
        if (bit_1((uint32_t)(int)*(char *)(v2 + 0x3c))) {
            v3 = *(int64_t **)(v2 + 8);
            *(uint64_t *)(a1 + 0x10) = *(uint64_t *)(v2 + 0x10);
            (*(void (**)(int64_t *, uint8_t *))(*v3 + 200))(v3,a1);
        }
    }
    FUN_1414b01c0((uint8_t *)(&home_8));
    return;
}
}   // namespace f4m_141743e10
