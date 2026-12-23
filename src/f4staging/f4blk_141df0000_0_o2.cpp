// src/f4staging/f4blk_141df0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0060
namespace f4m_141df0060 {
void FUN_14192f9f0(void* object);

void FUN_141df0060(void* object)
{
    if (object != 0)
        FUN_14192f9f0(object);
}
}   // namespace f4m_141df0060

// @f4 0x141df0080
namespace f4m_141df0080 {
// Empty stub: returns immediately without touching any state.
void FUN_141df0080() {
}
}   // namespace f4m_141df0080

// @f4 0x141df0090
namespace f4m_141df0090 {
extern uint8_t DAT_142dd69e8[];
extern void FUN_14192f9f0(uint64_t, uint32_t);
extern void FUN_141930100(uint64_t, uint8_t);
extern void FUN_1419c8290(void);

void FUN_141df0090(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd69e8);
    FUN_14192f9f0((uint64_t)(argument1 + 4), (uint32_t)(argument2));
    if ((argument2 != 0) && (*(char *)((int64_t)argument1 + 0x156) != '\0')) {
      FUN_141930100((uint64_t)(argument1), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace f4m_141df0090

// @f4 0x141df00f0
namespace f4m_141df00f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df00f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df00f0

// @f4 0x141df0100
namespace f4m_141df0100 {
extern unsigned char DAT_142dd69e8[];
void FUN_14192f9f0(void*, int);
void FUN_1419c8290(void*, int);

void* FUN_141df0100(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    unsigned char tmp2[392];
    FUN_1419c8290(&tmp, 0);
    tmp = DAT_142dd69e8;
    FUN_14192f9f0(&tmp2[0x10], 0);
    return tmp;
}
}   // namespace f4m_141df0100

// @f4 0x141df01c0
namespace f4m_141df01c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14171d980(void* apThis);

void FUN_141df01c0(void* apThis)
{
	if (apThis)
		FUN_14171d980(apThis);
}
}   // namespace f4m_141df01c0

// @f4 0x141df01e0
namespace f4m_141df01e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df01e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df01e0

// @f4 0x141df01f0
namespace f4m_141df01f0 {
void FUN_14171d980(void* out, int value);

void* FUN_141df01f0()
{
    uint8_t buffer[0xb8];
    FUN_14171d980(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141df01f0

// @f4 0x141df0230
namespace f4m_141df0230 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f599f0(void* apThis);

void FUN_141df0230(void* apThis)
{
	if (apThis)
		FUN_141f599f0(apThis);
}
}   // namespace f4m_141df0230

// @f4 0x141df0250
namespace f4m_141df0250 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0250(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0250

// @f4 0x141df0260
namespace f4m_141df0260 {
// src: REASONED 0x141df0260
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshMaterial
{
public:
	hkMemoryMeshMaterial(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshMaterial()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshMaterial obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df0260

// @f4 0x141df02a0
namespace f4m_141df02a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f5b420(void* apThis);

void FUN_141df02a0(void* apThis)
{
	if (apThis)
		FUN_141f5b420(apThis);
}
}   // namespace f4m_141df02a0

// @f4 0x141df02c0
namespace f4m_141df02c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df02c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df02c0

// @f4 0x141df02d0
namespace f4m_141df02d0 {
// src: REASONED - constructs a BSAlignBoneModifier on the stack (zeroed align mode) and returns the
// pointer-sized field at its start.

struct AlignMode141f5b420
{
    unsigned char m_mode;   // 0x00
};

class BSAlignBoneModifier
{
public:
    BSAlignBoneModifier(AlignMode141f5b420 mode);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *FUN_141df02d0()
{
    AlignMode141f5b420 mode = { 0 };
    BSAlignBoneModifier tmp(mode);
    return tmp.m_first;
}
}   // namespace f4m_141df02d0

// @f4 0x141df0320
namespace f4m_141df0320 {
// Empty stub: returns immediately without touching any state.
void FUN_141df0320() {
}
}   // namespace f4m_141df0320

// @f4 0x141df0330
namespace f4m_141df0330 {
void FUN_141df0480();

void FUN_141df0330(void)
{
    FUN_141df0480();
    return;
}
}   // namespace f4m_141df0330

// @f4 0x141df0340
namespace f4m_141df0340 {
void FUN_141f5c0c0(void* object);

void FUN_141df0340(void* object)
{
    if (object != 0)
        FUN_141f5c0c0(object);
}
}   // namespace f4m_141df0340

// @f4 0x141df0360
namespace f4m_141df0360 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141df0360(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0360

// @f4 0x141df0370
namespace f4m_141df0370 {
// src: PC_PDB_2019 0x141df0370
// getVtablehkMemoryMeshShape
// Returns the vtable pointer a freshly constructed memory mesh shape carries in its
// first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hkMemoryMeshShape
{
public:
    hkMemoryMeshShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehkMemoryMeshShape()
{
    hkMemoryMeshShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace f4m_141df0370

// @f4 0x141df03c0
namespace f4m_141df03c0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141df03c0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141df03c0();
};

hkRefPtr_141df03c0::~hkRefPtr_141df03c0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141df03c0

// @f4 0x141df0420
namespace f4m_141df0420 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141df0420 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141df0420();
};

hkRefPtr_141df0420::~hkRefPtr_141df0420() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141df0420

// @f4 0x141df0480
namespace f4m_141df0480 {
class Allocator;

struct RefObject_141df0480
{
    virtual void unk00_141df0480();
    virtual void unk08_141df0480();
    virtual void unk10_141df0480();
    virtual void release_141df0480();

    union
    {
        uint32_t packed;            
        struct
        {
            uint16_t refCount;      
            uint16_t latch;         
        } halves;
    };
};

struct TaskVTable_141df0480
{
    void (*unk00_141df0480)();
    void (*unk08_141df0480)();
    void (*unk10_141df0480)();
    void (*unk18_141df0480)();
    void (*unk20_141df0480)(void* self, void* ptr, uint32_t count);
};

struct TaskManager_141df0480
{
    TaskVTable_141df0480* vtable;
};

extern Allocator DAT_14382a4d0;

struct Handle_141df0480
{
    RefObject_141df0480* first;     
    RefObject_141df0480* second;    
    void* context;                  
    uint32_t count;                 
    uint32_t flags;                 
};

static inline void ReleaseRef_141df0480(RefObject_141df0480* object)
{
    if (object == 0)
        return;
    if (object->halves.latch == 0)
        return;

    uint32_t oldCount;
    uint32_t newCount;
    do
    {
        oldCount = object->packed;
        newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
    } while (_InterlockedCompareExchange((long*)&object->packed, (long)newCount, (long)oldCount) != (long)oldCount);

    if ((newCount & 0xffffu) == 0)
        object->release_141df0480();
}

void FUN_141df0480(Handle_141df0480* handle)
{
    uint32_t flags = handle->flags;
    handle->count = 0;

    if ((flags & 0x80000000u) == 0)
        (*reinterpret_cast<TaskManager_141df0480*>(&DAT_14382a4d0)).vtable->unk20_141df0480(reinterpret_cast<TaskManager_141df0480*>(&DAT_14382a4d0), handle->context, (flags & 0x3fffffffu) * 2u);

    handle->context = 0;
    (&handle->flags)[0] = 0x80000000u;

    ReleaseRef_141df0480(handle->second);
    (&handle->second)[0] = 0;

    ReleaseRef_141df0480(handle->first);
    handle->first = 0;
}
}   // namespace f4m_141df0480

// @f4 0x141df0580
namespace f4m_141df0580 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141df0580(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace f4m_141df0580

// @f4 0x141df05c0
namespace f4m_141df05c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141df0480(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141df05c0(void* self, uint32_t flags) {
    FUN_141df0480(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace f4m_141df05c0

// @f4 0x141df0620
namespace f4m_141df0620 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f5cf00(void* apThis);

void FUN_141df0620(void* apThis)
{
	if (apThis)
		FUN_141f5cf00(apThis);
}
}   // namespace f4m_141df0620

// @f4 0x141df0640
namespace f4m_141df0640 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0640(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0640

// @f4 0x141df0650
namespace f4m_141df0650 {
// src: PC_PDB_2019 0x141df0650

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class BSAssignVariablesModifier
{
public:
    BSAssignVariablesModifier(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0x118];
};

const void* getVtableBSAssignVariablesModifier()
{
    BSAssignVariablesModifier u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df0650

// @f4 0x141df0690
namespace f4m_141df0690 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t FUN_1414b01b0(uint64_t);

extern unsigned char DAT_142e73a88[];

void FUN_141df0690(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e73a88);
        FUN_1414b01b0((arg1 + 16));
    }
}
}   // namespace f4m_141df0690

// @f4 0x141df06c0
namespace f4m_141df06c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df06c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df06c0

// @f4 0x141df06d0
namespace f4m_141df06d0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    unsigned __int64 m_base[3];
};

extern "C" char DAT_142e73a88;
extern "C" void FUN_1414b01b0(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x141df06d0
void* getVtablehkMemoryMeshTexture()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &DAT_142e73a88;
    FUN_1414b01b0(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_141df06d0

// @f4 0x141df0770
namespace f4m_141df0770 {
class Allocator;

class Allocator_141df0770 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];
extern void FUN_1414b01c0(void* subObject);

struct SubObject_141df0770 {
    uint64_t unk00;                     
};

struct BufferEntry_141df0770 {
    const void* const* vtable;          
    uint64_t unk08;                     
    SubObject_141df0770 subObject;      
    void* data;                         
    uint32_t unk20;                     
    int32_t count;                      
};

void FUN_141df0770(BufferEntry_141df0770* object)
{
    int32_t count = object->count;
    object->unk20 = 0;
    if (count >= 0)
    {
        uint32_t size = static_cast<uint32_t>(count) & 0x3fffffffu;
        Allocator_141df0770* allocator = reinterpret_cast<Allocator_141df0770*>(&DAT_14382a4d0);
        allocator->unk20(object->data, size);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    FUN_1414b01c0(&object->subObject);
    object->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141df0770

// @f4 0x141df07f0
namespace f4m_141df07f0 {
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

void FUN_141df07f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df07f0

// @f4 0x141df0840
namespace f4m_141df0840 {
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

void FUN_141df0840(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df0840

// @f4 0x141df0940
namespace f4m_141df0940 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141df0940(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df0940

// @f4 0x141df09a0
namespace f4m_141df09a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_141df09a0()
{
    return false;
}
}   // namespace f4m_141df09a0

// @f4 0x141df09b0
namespace f4m_141df09b0 {
extern char DAT_14656da80;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141df09b0() const;
};

const void* BGSProcedureRangeExecState::FUN_141df09b0() const
{
    return &DAT_14656da80;
}
}   // namespace f4m_141df09b0

// @f4 0x141df09c0
namespace f4m_141df09c0 {
// src: reasoned — in-place construction wrapper for the behaviour-graph swap
// generator: it only builds the object when a destination block was supplied,
// otherwise it does nothing. FUN_1418a4810 is the constructor that fills the
// block in place and hands it back.
void *FUN_1418a4810(void *object, int mode);

void FUN_141df09c0(void *object, int mode)
{
    if (object != nullptr)
        FUN_1418a4810(object, mode);
}
}   // namespace f4m_141df09c0

// @f4 0x141df09e0
namespace f4m_141df09e0 {
struct Object_141df09e0
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141df09e0();
};

// Calls virtual function 0 with 0.
void Object_141df09e0::FUN_141df09e0()
{
    Call(0);
}
}   // namespace f4m_141df09e0

// @f4 0x141df09f0
namespace f4m_141df09f0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void FUN_1418a4810(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df09f0()
{
    Result result;
    FUN_1418a4810(&result, 0);
    return result.value;
}
}   // namespace f4m_141df09f0

// @f4 0x141df0a30
namespace f4m_141df0a30 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f5e250(void* apThis);

void FUN_141df0a30(void* apThis)
{
	if (apThis)
		FUN_141f5e250(apThis);
}
}   // namespace f4m_141df0a30

// @f4 0x141df0a50
namespace f4m_141df0a50 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0a50(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0a50

// @f4 0x141df0a60
namespace f4m_141df0a60 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x1b8];
};

void FUN_141f5e250(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0a60()
{
    Result result;
    FUN_141f5e250(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0a60

// @f4 0x141df0aa0
namespace f4m_141df0aa0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f5e6b0(void* apThis);

void FUN_141df0aa0(void* apThis)
{
	if (apThis)
		FUN_141f5e6b0(apThis);
}
}   // namespace f4m_141df0aa0

// @f4 0x141df0ac0
namespace f4m_141df0ac0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0ac0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0ac0

// @f4 0x141df0ad0
namespace f4m_141df0ad0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void FUN_141f5e6b0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0ad0()
{
    Result result;
    FUN_141f5e6b0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0ad0

// @f4 0x141df0b40
namespace f4m_141df0b40 {
// Does nothing (an empty override or callback).
void FUN_141df0b40()
{
}
}   // namespace f4m_141df0b40

// @f4 0x141df0b50
namespace f4m_141df0b50 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141df0b50(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141df0b50

// @f4 0x141df0bc0
namespace f4m_141df0bc0 {
// Does nothing (an empty override or callback).
void FUN_141df0bc0()
{
}
}   // namespace f4m_141df0bc0

// @f4 0x141df0bd0
namespace f4m_141df0bd0 {
// Does nothing (an empty override or callback).
void FUN_141df0bd0()
{
}
}   // namespace f4m_141df0bd0

// @f4 0x141df0be0
namespace f4m_141df0be0 {
void FUN_141f5f5f0(void* apThis);

void FUN_141df0be0(void* apThis)
{
	if (apThis)
		FUN_141f5f5f0(apThis);
}
}   // namespace f4m_141df0be0

// @f4 0x141df0c00
namespace f4m_141df0c00 {
struct Object_141df0c00
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141df0c00();
};

// Calls virtual function 0 with 0.
void Object_141df0c00::FUN_141df0c00()
{
    Call(0);
}
}   // namespace f4m_141df0c00

// @f4 0x141df0c10
namespace f4m_141df0c10 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x158];
};

void FUN_141f5f5f0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0c10()
{
    Result result;
    FUN_141f5f5f0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0c10

// @f4 0x141df0c40
namespace f4m_141df0c40 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141df0c40(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141df0c40

// @f4 0x141df0cc0
namespace f4m_141df0cc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141df0cc0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141df0cc0

// @f4 0x141df0d00
namespace f4m_141df0d00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct VertexBufferInfo;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct VertexBufferInfo
{
    void* m0; // +0x0
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree(VertexBufferInfo*, int);
};


extern int DAT_145b02960;
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141df0d00 (hkMultipleVertexBuffer::VertexBufferInfo scalar deleting destructor)
VertexBufferInfo* VertexBufferInfo_ScalarDeletingDestructor(VertexBufferInfo* self, int flags)
{
    if (self->m0 != 0)
    {
        HkRemoveReference(self->m0);
    }
    self->m0 = 0;
    if ((flags & 1) != 0)
    {
        TlsGetValue(DAT_145b02960)->m_heap->blockFree(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141df0d00

// @f4 0x141df0da0
namespace f4m_141df0da0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f621a0(void* apThis);

void FUN_141df0da0(void* apThis)
{
	if (apThis)
		FUN_141f621a0(apThis);
}
}   // namespace f4m_141df0da0

// @f4 0x141df0dc0
namespace f4m_141df0dc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0dc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0dc0

// @f4 0x141df0dd0
namespace f4m_141df0dd0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void FUN_141f621a0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0dd0()
{
    Result result;
    FUN_141f621a0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0dd0

// @f4 0x141df0e10
namespace f4m_141df0e10 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f625e0(void* apThis);

void FUN_141df0e10(void* apThis)
{
	if (apThis)
		FUN_141f625e0(apThis);
}
}   // namespace f4m_141df0e10

// @f4 0x141df0e30
namespace f4m_141df0e30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0e30(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0e30

// @f4 0x141df0e40
namespace f4m_141df0e40 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void FUN_141f625e0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0e40()
{
    Result result;
    FUN_141f625e0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0e40

// @f4 0x141df0e80
namespace f4m_141df0e80 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f62ab0(void* apThis);

void FUN_141df0e80(void* apThis)
{
	if (apThis)
		FUN_141f62ab0(apThis);
}
}   // namespace f4m_141df0e80

// @f4 0x141df0ea0
namespace f4m_141df0ea0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0ea0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0ea0

// @f4 0x141df0eb0
namespace f4m_141df0eb0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void FUN_141f62ab0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0eb0()
{
    Result result;
    FUN_141f62ab0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0eb0

// @f4 0x141df0ef0
namespace f4m_141df0ef0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f63510(void* apThis);

void FUN_141df0ef0(void* apThis)
{
	if (apThis)
		FUN_141f63510(apThis);
}
}   // namespace f4m_141df0ef0

// @f4 0x141df0f10
namespace f4m_141df0f10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0f10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0f10

// @f4 0x141df0f20
namespace f4m_141df0f20 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void FUN_141f63510(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0f20()
{
    Result result;
    FUN_141f63510(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0f20

// @f4 0x141df0f60
namespace f4m_141df0f60 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f63c80(void* apThis);

void FUN_141df0f60(void* apThis)
{
	if (apThis)
		FUN_141f63c80(apThis);
}
}   // namespace f4m_141df0f60

// @f4 0x141df0f80
namespace f4m_141df0f80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0f80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0f80

// @f4 0x141df0f90
namespace f4m_141df0f90 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x118];
};

void FUN_141f63c80(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df0f90()
{
    Result result;
    FUN_141f63c80(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0f90

// @f4 0x141df0fd0
namespace f4m_141df0fd0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f64ff0(void* apThis);

void FUN_141df0fd0(void* apThis)
{
	if (apThis)
		FUN_141f64ff0(apThis);
}
}   // namespace f4m_141df0fd0

// @f4 0x141df0ff0
namespace f4m_141df0ff0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df0ff0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0ff0
