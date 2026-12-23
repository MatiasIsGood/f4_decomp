// src/f4staging/f4blk_1419b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>

// @f4 0x1419b4000
namespace f4m_1419b4000 {
// src: PC_PDB_2019 0x1419b4000  hkRefPtr<hkbBehaviorGraphStringData>::hkRefPtr<hkbBehaviorGraphStringData>(hkFinishLoadedObjectFlag)
struct FUN_1419b4000
{
    FUN_1419b4000();
};

FUN_1419b4000::FUN_1419b4000()
{
}
}   // namespace f4m_1419b4000

// @f4 0x1419b4010
namespace f4m_1419b4010 {
// src: PC_PDB_2019 0x1419b4010  hkArrayBase<hkbEventInfo>::hkArrayBase<hkbEventInfo>(hkFinishLoadedObjectFlag f)
struct FUN_1419b4010
{
    FUN_1419b4010();
};

FUN_1419b4010::FUN_1419b4010()
{
}
}   // namespace f4m_1419b4010

// @f4 0x1419b4020
namespace f4m_1419b4020 {
// src: PC_PDB_2019 0x1419b4020  
struct FUN_1419b4020
{
    FUN_1419b4020();
};

FUN_1419b4020::FUN_1419b4020()
{
}
}   // namespace f4m_1419b4020

// @f4 0x1419b4030
namespace f4m_1419b4030 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de43c8[];

Object* FUN_1419b4030(Object* apArg1)
{
    apArg1->m0 = DAT_142de43c8;
    return apArg1;
}
}   // namespace f4m_1419b4030

// @f4 0x1419b4040
namespace f4m_1419b4040 {
// src: PC_PDB_2019 0x1419b4040  static void* hkbBehaviorGraphData::operator new(unsigned __int64, void* p)
void* FUN_1419b4040(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b4040

// @f4 0x1419b4050
namespace f4m_1419b4050 {
extern unsigned char DAT_145b09170[];

void* FUN_1419b4050()
{
    return DAT_145b09170;
}
}   // namespace f4m_1419b4050

// @f4 0x1419b4060
namespace f4m_1419b4060 {
// Nothing to unload for a variable info record.
// src: PC_PDB_2019 0x1419b4060
void cleanupLoadedObjecthkbVariableInfo()
{
}
}   // namespace f4m_1419b4060

// @f4 0x1419b4070
namespace f4m_1419b4070 {
extern unsigned char DAT_145b09210[];

void* FUN_1419b4070()
{
    return DAT_145b09210;
}
}   // namespace f4m_1419b4070

// @f4 0x1419b4080
namespace f4m_1419b4080 {
extern unsigned char DAT_145b091c0[];

void* FUN_1419b4080()
{
    return DAT_145b091c0;
}
}   // namespace f4m_1419b4080

// @f4 0x1419b4090
namespace f4m_1419b4090 {
// Nothing to unload for a foot-IK driver info leg.  The generated cleanup name
// is shared with 0x1419b40a0, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419b4090
extern "C" void FUN_1419b4090()
{
}
}   // namespace f4m_1419b4090

// @f4 0x1419b40a0
namespace f4m_1419b40a0 {
// Nothing to unload for a foot-IK driver info leg (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419b40a0
extern "C" void FUN_1419b40a0()
{
}
}   // namespace f4m_1419b40a0

// @f4 0x1419b40b0
namespace f4m_1419b40b0 {
extern uint8_t DAT_142de6f28;

void FUN_1419b40b0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de6f28;
    }
}
}   // namespace f4m_1419b40b0

// @f4 0x1419b40d0
namespace f4m_1419b40d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419b40d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b40d0

// @f4 0x1419b40e0
namespace f4m_1419b40e0 {
extern unsigned char DAT_142de6f28[];

void* FUN_1419b40e0()
{
    return DAT_142de6f28;
}
}   // namespace f4m_1419b40e0

// @f4 0x1419b40f0
namespace f4m_1419b40f0 {
namespace hkbFootIkDriverInfo {
// src: PC_PDB_2019 (hkbFootIkDriverInfo::Leg), 80 bytes
struct Leg {
    uint8_t m_data[80];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419b40f0
template void hkArrayUtil::destruct<hkbFootIkDriverInfo::Leg>(hkbFootIkDriverInfo::Leg* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1419b40f0

// @f4 0x1419b4100
namespace f4m_1419b4100 {
// src: PC_PDB_2019 0x1419b4100  hkbFootIkDriverInfo::Leg::Leg(hkFinishLoadedObjectFlag flag)
struct FUN_1419b4100
{
    FUN_1419b4100();
};

FUN_1419b4100::FUN_1419b4100()
{
}
}   // namespace f4m_1419b4100

// @f4 0x1419b4110
namespace f4m_1419b4110 {
// src: PC_PDB_2019 0x1419b4110  hkArrayBase<hkbFootIkDriverInfo::Leg>::hkArrayBase<hkbFootIkDriverInfo::Leg>(hkFinishLoadedObjectFlag f)
struct FUN_1419b4110
{
    FUN_1419b4110();
};

FUN_1419b4110::FUN_1419b4110()
{
}
}   // namespace f4m_1419b4110

// @f4 0x1419b4120
namespace f4m_1419b4120 {
// src: PC_PDB_2019 0x1419b4120  hkbFootIkDriverInfo::Leg::Leg(hkFinishLoadedObjectFlag flag)
struct FUN_1419b4120
{
    FUN_1419b4120();
};

FUN_1419b4120::FUN_1419b4120()
{
}
}   // namespace f4m_1419b4120

// @f4 0x1419b4130
namespace f4m_1419b4130 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de6f28[];

Object* FUN_1419b4130(Object* apArg1)
{
    apArg1->m0 = DAT_142de6f28;
    return apArg1;
}
}   // namespace f4m_1419b4130

// @f4 0x1419b4140
namespace f4m_1419b4140 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419b4140)

struct hkMemoryAllocator_1419b4140 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419b4140 {
    uint64_t f[10];
};

template <typename T>
struct hkArray_1419b4140 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419b4140() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419b4140*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419b4140<Elem_1419b4140>;
}   // namespace f4m_1419b4140

// @f4 0x1419b41b0
namespace f4m_1419b41b0 {
class Object_1419b41b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1419b41b0 DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct Object2_1419b41b0 {
    uint8_t unk00[80];
};

struct Object3_1419b41b0 {
    const void* const* vtable;
    uint64_t unk08;
    Object2_1419b41b0* entries;
    uint32_t unk18;
    int32_t count;
};

void FUN_1419b41b0(Object3_1419b41b0* object)
{
    object->unk18 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 80;
        Object_1419b41b0* allocator = &DAT_14382a4d0;
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1419b41b0

// @f4 0x1419b4230
namespace f4m_1419b4230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419b4230(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b4230

// @f4 0x1419b4320
namespace f4m_1419b4320 {
// src: PC_PDB_2019 0x1419b4320

struct hkMemoryAllocator_1419b4320 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1419b4320 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1419b4320(hkArrayBase_1419b4320* self, hkMemoryAllocator_1419b4320* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 80u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1419b4320

// @f4 0x1419b4380
namespace f4m_1419b4380 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419b4380)

struct hkMemoryAllocator_1419b4380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419b4380 {
    uint64_t f[10];
};

template <typename T>
struct hkArray_1419b4380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419b4380() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419b4380*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419b4380<Elem_1419b4380>;
}   // namespace f4m_1419b4380

// @f4 0x1419b4400
namespace f4m_1419b4400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dc2f10;

void FUN_1419b4400(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dc2f10;
    }
}
}   // namespace f4m_1419b4400

// @f4 0x1419b4420
namespace f4m_1419b4420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b4420(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b4420

// @f4 0x1419b4430
namespace f4m_1419b4430 {
extern unsigned char DAT_142dc2f10[];

void* FUN_1419b4430()
{
    return DAT_142dc2f10;
}
}   // namespace f4m_1419b4430

// @f4 0x1419b4440
namespace f4m_1419b4440 {
// src: PC_PDB_2019 0x1419b4440  
struct FUN_1419b4440
{
    FUN_1419b4440();
};

FUN_1419b4440::FUN_1419b4440()
{
}
}   // namespace f4m_1419b4440

// @f4 0x1419b4450
namespace f4m_1419b4450 {
// src: PC_PDB_2019 0x1419b4450  hkArray<hkbVariableValue,hkContainerHeapAllocator>::hkArray<hkbVariableValue,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_1419b4450
{
    FUN_1419b4450();
};

FUN_1419b4450::FUN_1419b4450()
{
}
}   // namespace f4m_1419b4450

// @f4 0x1419b4460
namespace f4m_1419b4460 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc2f10[];

Object* FUN_1419b4460(Object* apArg1)
{
    apArg1->m0 = DAT_142dc2f10;
    return apArg1;
}
}   // namespace f4m_1419b4460

// @f4 0x1419b4470
namespace f4m_1419b4470 {
// src: PC_PDB_2019 0x1419b4470  static void* hkbVariableValueSet::operator new(unsigned __int64, void* p)
void* FUN_1419b4470(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b4470

// @f4 0x1419b4480
namespace f4m_1419b4480 {
extern unsigned char DAT_145b09360[];

void* FUN_1419b4480()
{
    return DAT_145b09360;
}
}   // namespace f4m_1419b4480

// @f4 0x1419b4490
namespace f4m_1419b4490 {
extern unsigned char DAT_145b09310[];

void* FUN_1419b4490()
{
    return DAT_145b09310;
}
}   // namespace f4m_1419b4490

// @f4 0x1419b44a0
namespace f4m_1419b44a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void FUN_1414b01b0(void*, int);

struct FileNameMeshNamePair
{
    void* m_fileName; // hkStringPtr
    void* m_meshName; // hkStringPtr
};

// src: PC_PDB_2019 0x1419b44a0
void finishLoadedObjecthkbCharacterStringDataFileNameMeshNamePair(void* p, int finishing)
{
    if (p != 0)
    {
        FileNameMeshNamePair* pair = static_cast<FileNameMeshNamePair*>(p);
        FUN_1414b01b0(&pair->m_fileName, finishing);
        FUN_1414b01b0(&pair->m_meshName, finishing);
    }
}
}   // namespace f4m_1419b44a0

// @f4 0x1419b44e0
namespace f4m_1419b44e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_1419b44e0(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_1419b44e0

// @f4 0x1419b4510
namespace f4m_1419b4510 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1419b46f0(void* apThis);

void FUN_1419b4510(void* apThis)
{
	if (apThis)
		FUN_1419b46f0(apThis);
}
}   // namespace f4m_1419b4510

// @f4 0x1419b4530
namespace f4m_1419b4530 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b4530(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b4530

// @f4 0x1419b4540
namespace f4m_1419b4540 {
// src: REASONED 0x1419b4540

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbCharacterStringData
{
public:
    hkbCharacterStringData(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[216];
};

void* getDefaultCharacterStringDataName()
{
    hkbCharacterStringData data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_1419b4540

// @f4 0x1419b4560
namespace f4m_1419b4560 {
class hkStringPtr
{
public:
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

struct hkbCharacterStringData
{
    struct FileNameMeshNamePair
    {
        hkStringPtr m_fileName;
        hkStringPtr m_meshName;
    };
};

namespace hkTrait
{
    template <int B>
    struct TraitBool
    {
    };
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1419b4560
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hkbCharacterStringData::FileNameMeshNamePair>(hkbCharacterStringData::FileNameMeshNamePair*, int, hkTrait::TraitBool<0>);
}   // namespace f4m_1419b4560

// @f4 0x1419b4920
namespace f4m_1419b4920 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414b01c0(void*);

void FUN_1419b4920(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m8);
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_1419b4920

// @f4 0x1419b4eb0
namespace f4m_1419b4eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1419b4eb0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419b4eb0

// @f4 0x1419b4ef0
namespace f4m_1419b4ef0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419b4ef0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b4ef0

// @f4 0x1419b4f40
namespace f4m_1419b4f40 {
extern uint32_t DAT_145b02960;

void FUN_1414b01c0(void* object);

struct ThreadContext_1419b4f40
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
    void* allocator;
};

struct AllocatorDispatch_1419b4f40
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* FUN_1419b4f40(void* object, uint32_t flags)
{
    FUN_1414b01c0((char*)object + 8);
    FUN_1414b01c0(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadContext_1419b4f40* context = (ThreadContext_1419b4f40*)tls;
        AllocatorDispatch_1419b4f40* dispatch = (AllocatorDispatch_1419b4f40*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace f4m_1419b4f40

// @f4 0x1419b4fa0
namespace f4m_1419b4fa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419b4940(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419b4fa0(hkObj* self, uint32_t flags) {
    FUN_1419b4940(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b4fa0
