// src/f4staging/f4blk_141890000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <windows.h>

// @f4 0x141893290
namespace f4m_141893290 {
// src: PC_PDB_2019 0x140060630 (twin 0x141893290)

struct hkMemoryAllocator_141893290 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141893290 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141893290 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141893290*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141893290<Elem_141893290>;
}   // namespace f4m_141893290

// @f4 0x1418932f0
namespace f4m_1418932f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418932f0)

struct hkMemoryAllocator_1418932f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418932f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418932f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418932f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418932f0<Elem_1418932f0>;
}   // namespace f4m_1418932f0

// @f4 0x141893370
namespace f4m_141893370 {
// src: PC_PDB_2019 0x140060630 (twin 0x141893370)

struct hkMemoryAllocator_141893370 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141893370 {
    uint64_t f;
};

template <typename T>
struct hkArray_141893370 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141893370*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141893370<Elem_141893370>;
}   // namespace f4m_141893370

// @f4 0x141893450
namespace f4m_141893450 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141893450)

struct hkMemoryAllocator_141893450 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141893450 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141893450 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141893450& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141893450<Elem_141893450>;
}   // namespace f4m_141893450

// @f4 0x1418934b0
namespace f4m_1418934b0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1418934b0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418934b0

// @f4 0x141893510
namespace f4m_141893510 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void FUN_141893510(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893510

// @f4 0x141893570
namespace f4m_141893570 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void FUN_141893570(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893570

// @f4 0x1418935d0
namespace f4m_1418935d0 {
struct PtrArray_1418935d0 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};

void FUN_1414d7200(void* lock, PtrArray_1418935d0* array, int32_t itemSize);

void FUN_1418935d0(PtrArray_1418935d0* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_1418935d0

// @f4 0x141893650
namespace f4m_141893650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141893650)

struct hkMemoryAllocator_141893650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141893650 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141893650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141893650*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141893650<Elem_141893650>;
}   // namespace f4m_141893650

// @f4 0x1418936b0
namespace f4m_1418936b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418936b0)

struct hkMemoryAllocator_1418936b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418936b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418936b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418936b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418936b0<Elem_1418936b0>;
}   // namespace f4m_1418936b0

// @f4 0x141893750
namespace f4m_141893750 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct VisitedEdge
{
    uint32_t first;
    uint32_t second;
    uint8_t unknown008[0x18];
};

struct hkArrayBase
{
    VisitedEdge* data;
    int32_t size;
    int32_t capacity;
};

int FUN_141893750(const hkArrayBase* object, const VisitedEdge& edge, int startIndex, int searchFrom)
{
    if (searchFrom < 0)
        searchFrom = object->size;
    int64_t limit = searchFrom;
    int index = startIndex;
    int64_t position = startIndex;
    if (index >= limit)
        return -1;
    uint32_t first = edge.first;
    const VisitedEdge* element = object->data + index;
    while (position < limit)
    {
        if ((element->first == first && element->second == edge.second) ||
            (element->second == first && element->first == edge.second))
            return index;
        ++position;
        ++index;
        ++element;
    }
    return -1;
}
}   // namespace f4m_141893750

// @f4 0x141893810
namespace f4m_141893810 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_141893810(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893810

// @f4 0x141893870
namespace f4m_141893870 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_141893870(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141893870

// @f4 0x1418938d0
namespace f4m_1418938d0 {
// addr: 0x1418938d0
// src: reasoned name (hkArray pushBack for an 8-byte element)

struct hkMemoryAllocator_1418938d0;

extern hkMemoryAllocator_1418938d0 DAT_14382a4d0;

void FUN_1414d7200(hkMemoryAllocator_1418938d0& alloc, void* array, int sizeElem);

struct hkArray8_1418938d0 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1418938d0(hkArray8_1418938d0* array, const uint64_t* value)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, 8);
    new (array->m_data + array->m_size) uint64_t(*value);
    array->m_size++;
}
}   // namespace f4m_1418938d0

// @f4 0x141893950
namespace f4m_141893950 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_141893950;
struct Object2_141893950;
struct Object3_141893950;
struct Object4_141893950;

struct Object_141893950
{
    uint8_t pad0[0x58];
    Object2_141893950* m58; // +0x58
};

struct Object2_141893950
{
    virtual void vf0();
    virtual Object3_141893950* vf1(int);
};

struct Object3_141893950
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

struct Object4_141893950
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

class hkMemoryRouter;
struct hkResult
{
public:
    hkResult(int e) : m_enum(e) {}
    int m_enum; // +0x0, HK_SUCCESS = 0
};

extern Object4_141893950* DAT_145b07270;
extern int DAT_145b02960;
extern unsigned char DAT_142cbeaa8[];
extern unsigned char DAT_145b07278;
void* FUN_140635c50(void*);
void* FUN_140635cb0(Object3_141893950*);
void* FUN_1414ba240();
void* FUN_141893a50(void*, void*, void*, void*);
void* FUN_141893c20();
void* FUN_1419971f0(Object3_141893950*, void*, void*);
void* FUN_141d8bbc0();
extern "C" __declspec(dllimport) Object_141893950* __stdcall TlsGetValue(int);

namespace hkBaseSystem
{
// src: PC_PDB_2019 0x141893950
hkResult init(hkMemoryRouter* memoryRouter, void (*errorReportFunction)(const char*, void*), void* errorReportObject)
{
    __int64 tmp;
    if (DAT_145b07278 == 0)
    {
        FUN_141893a50(&tmp, memoryRouter, errorReportFunction, errorReportObject);
        FUN_1414ba240();
        Object_141893950* result3 = (Object_141893950*)TlsGetValue(DAT_145b02960);
        Object3_141893950* result4 = (Object3_141893950*)result3->m58->vf1(0x10);
        if (result4 != 0)
        {
            result4->m8 = 0xffff0001;
            result4->m0 = DAT_142cbeaa8;
        }
        FUN_140635cb0(result4);
        Object_141893950* result6 = (Object_141893950*)TlsGetValue(DAT_145b02960);
        Object3_141893950* result7 = (Object3_141893950*)result6->m58->vf1(0x48);
        void* value9 = result7;
        if (result7 != 0)
        {
            void* result8 = FUN_1419971f0(result7, errorReportFunction, errorReportObject);
            value9 = result8;
        }
        FUN_140635c50(value9);
        FUN_141893c20();
        DAT_145b07270->vf4();
        FUN_141d8bbc0();
        DAT_145b07278 = 1;
    }
    return hkResult(0);
}
}
}   // namespace f4m_141893950

// @f4 0x141893a50
namespace f4m_141893a50 {
extern uint32_t DAT_145b02960;

void FUN_1414ae8c0(void* value);
void FUN_141699270();

struct ThreadLocalState_141893a50 {
    uint32_t unk00;
};

ThreadLocalState_141893a50* FUN_141893a50(ThreadLocalState_141893a50* self, void* threadState)
{
    void* value = TlsGetValue(DAT_145b02960);
    FUN_1414ae8c0(threadState);
    FUN_141699270();
    self->unk00 = 0;
    return self;
}
}   // namespace f4m_141893a50

// @f4 0x141893aa0
namespace f4m_141893aa0 {
extern uint32_t DAT_145b02f18;
extern uint32_t DAT_145b02960;

void FUN_1416992d0(void* data);
void FUN_1414ae8c0(void*);

struct ThreadState_141893aa0
{
    uint32_t unk00;
};

ThreadState_141893aa0* FUN_141893aa0(ThreadState_141893aa0* state)
{
    void* first = TlsGetValue(DAT_145b02f18);
    if (first)
        FUN_1416992d0(first);

    void* second = TlsGetValue(DAT_145b02960);
    if (second)
        FUN_1414ae8c0((void*)0);

    state->unk00 = 0;
    return state;
}
}   // namespace f4m_141893aa0

// @f4 0x141893af0
namespace f4m_141893af0 {
// Global state consulted at shutdown.  src: PC_PDB_2019 0x141893af0
extern char DAT_145b07278;
extern char DAT_145b08b90;
extern void (*DAT_143839290)(void);

// A reference-counted object: the vtable at +0, the packed count at +8
// (low half = references, high half = lock flag) at +0xa.
union RefCount {
    volatile long both;
    struct {
        uint16_t low;
        uint16_t high;
    } part;
};

struct RefObject {
    void** vtbl;
    RefCount count;
};

extern RefObject* DAT_145b03130;
extern RefObject* DAT_145b03138;

struct DestroyVtbl {
    void* slot0;
    void* slot1;
    void* slot2;
    void (*destroy)(void* self);   // +0x18
};

extern "C" {
    void FUN_1414ba0c0(int);
    void FUN_141893db0(void);
    void FUN_1414ba2d0(void);
    void FUN_141893aa0(void* result);
}

struct hkResult {
    int m_enum;
};

hkResult* FUN_141893af0(hkResult* __restrict result)  // src: PC_PDB_2019 0x141893af0
{
    result->m_enum = 0;
    if (DAT_145b07278) {
        FUN_1414ba0c0(0);
        FUN_141893db0();
        if (DAT_145b08b90) {
            void (*quitFunc)(void) = DAT_143839290;
            if (quitFunc) {
                quitFunc();
                DAT_145b08b90 = 0;
            }
        }

        RefObject* first = DAT_145b03130;
        if (first) {
            if (first->count.part.high) {
                long oldCount;
                long newCount;
                do {
                    oldCount = first->count.both;
                    newCount = (long)(((uint32_t)oldCount & 0xffff0000u) | (((uint32_t)oldCount - 1u) & 0xffffu));
                } while (_InterlockedCompareExchange(&first->count.both, newCount, oldCount) != oldCount);
                if ((uint16_t)newCount == 0) {
                    DestroyVtbl* vtbl = *(DestroyVtbl**)first;
                    vtbl->destroy(first);
                }
            }
        }

        RefObject* second = DAT_145b03138;
        DAT_145b03130 = 0;
        if (second) {
            if (second->count.part.high) {
                long oldCount2;
                long newCount2;
                do {
                    oldCount2 = second->count.both;
                    newCount2 = (long)(((uint32_t)oldCount2 & 0xffff0000u) | (((uint32_t)oldCount2 - 1u) & 0xffffu));
                } while (_InterlockedCompareExchange(&second->count.both, newCount2, oldCount2) != oldCount2);
                if ((uint16_t)newCount2 == 0) {
                    DestroyVtbl* vtbl2 = *(DestroyVtbl**)second;
                    vtbl2->destroy(second);
                }
            }
        }
        DAT_145b03138 = 0;

        FUN_1414ba2d0();
        hkResult threadResult;
        FUN_141893aa0(&threadResult);
        DAT_145b07278 = 0;
    }
    return result;
}
}   // namespace f4m_141893af0

// @f4 0x141893c00
namespace f4m_141893c00 {
extern uint8_t DAT_145b07278;

uint8_t* FUN_141893c00(uint8_t* dest)
{
    *dest = DAT_145b07278;
    return dest;
}
}   // namespace f4m_141893c00

// @f4 0x141893f00
namespace f4m_141893f00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


extern uint32_t DAT_145b02960;

struct Allocator
{
    virtual void unknown000();
    virtual void* unknown008(uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

struct hkDummySingleton
{
    virtual void unknown000();
    uint32_t unknown008;
};

void* FUN_141893f00()
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    void* memory = threadData->allocator->unknown008(0x10);
    if (memory != NULL)
    {
        hkDummySingleton* singleton = (hkDummySingleton*)memory;
        singleton->unknown008 = 0xffff0001;
        new (singleton) hkDummySingleton;
        return singleton;
    }
    return NULL;
}
}   // namespace f4m_141893f00
