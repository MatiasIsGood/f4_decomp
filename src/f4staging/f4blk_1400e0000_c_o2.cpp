// src/f4staging/f4blk_1400e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1400ec040
namespace f4m_1400ec040 {
extern "C" void* DAT_142c54eb8[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" void FUN_141ca7d50(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_1400ec040 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of BShkbHkxDB): vtable at 0, handle block at 8.
struct QueuedCollection_1400ec040 {
    void* vtbl;
    HandleBlock_1400ec040* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_1400ec040() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_1400ec040::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142c54eb8;
    if (handles) {
        FUN_141ca7d50(handles);
    }
    HandleBlock_1400ec040* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        FUN_141b0f2e0(GetMemMgr_1400ec040(), this, false);
    }
    return this;
}
}   // namespace f4m_1400ec040

// @f4 0x1400ec0d0
namespace f4m_1400ec0d0 {
extern "C" void* DAT_142c54e80[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" void FUN_141ca7d50(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_1400ec0d0 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandlesWithCallback of BSTextureDB): vtable at 0, handle block at 8.
struct QueuedCollection_1400ec0d0 {
    void* vtbl;
    HandleBlock_1400ec0d0* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_1400ec0d0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_1400ec0d0::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142c54e80;
    if (handles) {
        FUN_141ca7d50(handles);
    }
    HandleBlock_1400ec0d0* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        FUN_141b0f2e0(GetMemMgr_1400ec0d0(), this, false);
    }
    return this;
}
}   // namespace f4m_1400ec0d0

// @f4 0x1400ec160
namespace f4m_1400ec160 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400ec160(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m30) == 0)
        {
            value->vf0(1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ec160

// @f4 0x1400ec1e0
namespace f4m_1400ec1e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b6d030(void* object);

void* FUN_1400ec1e0(void* object, unsigned int flags)
{
    FUN_141b6d030(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec1e0

// @f4 0x1400ec240
namespace f4m_1400ec240 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
};
void FUN_14035c240(void* apThis);
void FUN_141b6d030(Object* apThis);

Object* FUN_1400ec240(Object* apThis, unsigned int auiFlags)
{
	FUN_14035c240(&apThis->k20);
	FUN_141b6d030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400ec240

// @f4 0x1400ec2b0
namespace f4m_1400ec2b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14066c580(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b6d030(Object*);

Object* FUN_1400ec2b0(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m20;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m0) == 0)
        {
            FUN_14066c580(value, apArg2);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    FUN_141b6d030(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ec2b0

// @f4 0x1400ec360
namespace f4m_1400ec360 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14066bc00(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b6d030(Object*);

Object* FUN_1400ec360(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m20;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m0) == 0)
        {
            FUN_14066bc00(value, apArg2);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    FUN_141b6d030(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ec360

// @f4 0x1400ec410
namespace f4m_1400ec410 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

class RefCounted
{
public:
    uint32_t refCount;
    virtual void Unused();
    virtual void DeleteThis();
};

struct OwnerObject
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    RefCounted* held;
};

void FUN_141b6d030(OwnerObject* object);

OwnerObject* FUN_1400ec410(OwnerObject* object, unsigned int flags)
{
    RefCounted* held = object->held;
    if (held)
    {
        if (_InterlockedDecrement((long*)&held->refCount) == 0)
            held->DeleteThis();
    }
    FUN_141b6d030(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec410

// @f4 0x1400ec480
namespace f4m_1400ec480 {
// The event sink's virtual table.
extern const void* const DAT_142c54c78[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void*,void*,bool);

void* FUN_1400ec480(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142c54c78;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0((void*)&DAT_1438cc980, (void*)sink, 0);
    }
    return sink;
}
}   // namespace f4m_1400ec480

// @f4 0x1400ec4d0
namespace f4m_1400ec4d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Reference-counted scene object (NiRefObject: count at 0x08, slot 1 deletes it).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long refCount;  // 0x08
};

class IOTask;

void FUN_141ca4c30(IOTask* task) throw();

// Queued background task (base part destroyed by FUN_141ca4c30).
class IOTask
{
public:
    virtual void Run();

    uint8_t pad08[0x48 - 0x08];
};

// Task that attaches distant 3D to its object.
class AttachDistant3DTask : public IOTask
{
public:
    virtual ~AttachDistant3DTask() throw()
    {
        NiRefObject* object = node;
        if (object && !_InterlockedDecrement(&object->refCount))
            object->DeleteThis();
        FUN_141ca4c30(this);
    }

    AttachDistant3DTask* FUN_1400ec4d0(uint32_t flags);

    NiRefObject* node;  // 0x48
};

// Deleting destructor: destroys the task and frees it when asked to.
AttachDistant3DTask* AttachDistant3DTask::FUN_1400ec4d0(uint32_t flags)
{
    this->AttachDistant3DTask::~AttachDistant3DTask();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1400ec4d0

// @f4 0x1400ec550
namespace f4m_1400ec550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1400e3490(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_1400ec550(void* apArg1, int apArg2)
{
    FUN_1400e3490(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1400ec550

// @f4 0x1400ec5b0
namespace f4m_1400ec5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_1400ec5b0(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ec5b0

// @f4 0x1400ec610
namespace f4m_1400ec610 {
struct Object_1400ec610
{
    void* vtable;
    uint8_t unk08[0x10];
    void* member;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b41e60(void** member);
void FUN_14035c100(Object_1400ec610* object);
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
Object_1400ec610* FUN_1400ec610(Object_1400ec610* object, unsigned int deleteFlags)
{
    FUN_141b41e60(&object->member);
    FUN_14035c100(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, (int*)&DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec610

// @f4 0x1400ec680
namespace f4m_1400ec680 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct FixedString1400ec680 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b41e60(FixedString1400ec680* string);

// Stand-in for BSScript::Internal::CachedErrorMessageImpl<lambda>.
struct CachedErrorMessage1400ec680 {
    void* vftable;                 // 00
    char pad08[8];
    FixedString1400ec680 message;  // 10

    CachedErrorMessage1400ec680* FUN_1400ec680(uint32_t flags);
};
// ICachedErrorMessage destructor.
void FUN_141b41e60(CachedErrorMessage1400ec680* message);

// src: RTTI - BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual function slot 0: scalar deleting destructor.
CachedErrorMessage1400ec680* CachedErrorMessage1400ec680::FUN_1400ec680(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_141b41e60(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ec680

// @f4 0x1400ec6f0
namespace f4m_1400ec6f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400ec6f0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m30);
        if (count0 == 0)
        {
            value->vf0(-1 + 2);
        }
    }
    int value4 = -1;
    if (apArg1->m8 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m8->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ec6f0

// @f4 0x1400ec790
namespace f4m_1400ec790 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14066c580(void* object);

void* FUN_1400ec790(void* object, unsigned int flags)
{
    FUN_14066c580(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec790

// @f4 0x1400ec7f0
namespace f4m_1400ec7f0 {
struct Bucket_1400ec7f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Registry_1400ec7f0 {
    uint8_t unk00[0x22700];
    Bucket_1400ec7f0 buckets[64];
    volatile uint32_t nextIndex;
};

extern Registry_1400ec7f0* DAT_1458d0800;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

extern "C" void FUN_141b41e60(void* apString);
extern "C" bool FUN_141b6e100(void* apObject);
extern "C" void FUN_1400f06c0(void* apBucket, void* apObject);
extern "C" void FUN_141b0f450(uint64_t* apBuffer, int* apFence);
extern "C" void FUN_141b0f2e0(uint64_t* apBuffer, void* apObject, bool abFlag);

struct NativeClosure_1400ec7f0 {
    void* data;
    uint64_t name;

    void* FUN_1400ec7f0(uint32_t flags);
};

void* NativeClosure_1400ec7f0::FUN_1400ec7f0(uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(this) + 8);

    void* object = data;
    if (object != 0) {
        Registry_1400ec7f0* registry = DAT_1458d0800;
        if (FUN_141b6e100(object)) {
            uint32_t index = registry->nextIndex + 0x3f;
            index &= 0x3f;
            FUN_1400f06c0(&registry->buckets[index], object);
        }
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1400ec7f0

// @f4 0x1400ec8a0
namespace f4m_1400ec8a0 {
class QueuedActor {
public:
    void* FUN_1400ec8a0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400e0fd0(void* object);

void* QueuedActor::FUN_1400ec8a0(unsigned int flags)
{
    FUN_1400e0fd0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ec8a0

// @f4 0x1400ec900
namespace f4m_1400ec900 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const DAT_142c4fc68[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const DAT_142c4fd20[];
void FUN_141c8e4a0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor_1400ec900(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = DAT_142c4fc68;
    object->vtablePostFlushNotify = DAT_142c4fd20;
    FUN_141c8e4a0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400ec900

// @f4 0x1400ec970
namespace f4m_1400ec970 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x328];
    Object2* m328; // +0x328
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1400e0fd0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1400ec970(Object* apArg1, int apArg2)
{
    if (apArg1->m328 != 0)
    {
        Object2* value = apArg1->m328;
        if (_InterlockedDecrement((long*)&apArg1->m328->m30) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_1400e0fd0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ec970

// @f4 0x1400ec9f0
namespace f4m_1400ec9f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141c97ac0(void* object);

void* FUN_1400ec9f0(void* object, unsigned int flags)
{
    FUN_141c97ac0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec9f0

// @f4 0x1400eca50
namespace f4m_1400eca50 {
class QueuedHead {
public:
    void* FUN_1400eca50(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400eaa30(void* object);

void* QueuedHead::FUN_1400eca50(unsigned int flags)
{
    FUN_1400eaa30(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400eca50

// @f4 0x1400ecab0
namespace f4m_1400ecab0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const DAT_142c4fc68[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const DAT_142c4fd20[];
void FUN_141c8e4a0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor_1400ecab0(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = DAT_142c4fc68;
    object->vtablePostFlushNotify = DAT_142c4fd20;
    FUN_141c8e4a0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400ecab0

// @f4 0x1400ecb20
namespace f4m_1400ecb20 {
struct MemoryManager;
struct ResourceObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1400eacb0(ResourceObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ResourceObject* FUN_1400ecb20(ResourceObject* object, uint32_t deleteFlags)
{
    FUN_1400eacb0(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ecb20

// @f4 0x1400ecb80
namespace f4m_1400ecb80 {
class QueuedReference {
public:
    void* FUN_1400ecb80(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400e0fd0(void* object);

void* QueuedReference::FUN_1400ecb80(unsigned int flags)
{
    FUN_1400e0fd0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ecb80

// @f4 0x1400ecbe0
namespace f4m_1400ecbe0 {
class QueuedTree {
public:
    void* FUN_1400ecbe0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400e0fd0(void* object);

void* QueuedTree::FUN_1400ecbe0(unsigned int flags)
{
    FUN_1400e0fd0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ecbe0

// @f4 0x1400ecc40
namespace f4m_1400ecc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400ecc40(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ecc40

// @f4 0x1400ecc90
namespace f4m_1400ecc90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400ecc90(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ecc90

// @f4 0x1400ecce0
namespace f4m_1400ecce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400ecce0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ecce0

// @f4 0x1400ecd30
namespace f4m_1400ecd30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14066bc00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1400ecd30(void* apArg1, int apArg2)
{
    FUN_14066bc00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400ecd30

// @f4 0x1400ecd90
namespace f4m_1400ecd90 {
void FUN_1400ecd90(void* object, void* source, uint64_t stride, int count, void* (*allocator)(void*, void*))
{
    if (--count < 0)
        return;
    char* current = static_cast<char*>(source);
    int64_t distance = static_cast<char*>(object) - static_cast<char*>(source);
    do
    {
        char* target = current + distance;
        allocator(target, current);
        current += stride;
    } while (--count >= 0);
}
}   // namespace f4m_1400ecd90

// @f4 0x1400ece70
namespace f4m_1400ece70 {
extern void FUN_14035c130(uint64_t, uint64_t);
extern void FUN_141b41ed0(uint64_t, uint64_t);

uint64_t FUN_1400ece70(int64_t argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument2 + 0x38);
  argument1 = (((((argument2 - argument1) + -0x10000) >> 6) & 0xffffffffU) + 0x3820) * 0x20 + argument1;
  FUN_14035c130((uint64_t)(argument3), (uint64_t)(argument1));
  FUN_141b41ed0((uint64_t)(argument3 + 0x18), (uint64_t)(argument1 + 0x18));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace f4m_1400ece70

// @f4 0x1400ecef0
namespace f4m_1400ecef0 {
extern void FUN_141b41ed0(uint64_t, uint64_t);

uint64_t FUN_1400ecef0(int64_t argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument2 + 0x38);
  argument1 = argument1 + (((((argument2 - argument1) + -0x2000) >> 6) & 0xffffffffU) + 0x980) * 0x18;
  *(uint8_t *)(argument3 + 0xc) = *(uint8_t *)(argument1 + 0xc);
  *(uint32_t *)(argument3 + 8) = *(uint32_t *)(argument1 + 8);
  *(uint8_t *)(argument3 + 0xd) = *(uint8_t *)(argument1 + 0xd);
  *(uint8_t *)(argument3 + 0xe) = *(uint8_t *)(argument1 + 0xe);
  FUN_141b41ed0((uint64_t)(argument3), (uint64_t)(argument1));
  FUN_141b41ed0((uint64_t)(argument3 + 0x10), (uint64_t)(argument1 + 0x10));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace f4m_1400ecef0

// @f4 0x1400ecf90
namespace f4m_1400ecf90 {
// addr: 0x1400ecf90
// src: PC_PDB_2019 0x1400ecf90
// src: reasoned

void* FUN_141b41ed0(void* apThis, const void* apRHS);

class BSFixedString_1400ecf90
{
public:
    BSFixedString_1400ecf90& operator=(const BSFixedString_1400ecf90& arRHS)
    {
        FUN_141b41ed0(this, &arRHS);
        return *this;
    }
    const char* pData;
};

struct Entry_1400ecf90;

// texture database entry creation arguments
struct CArgs_1400ecf90
{
    uint32_t uiFlags;
    bool bA;
    bool bB;
    bool bC;
    bool bD;
    bool bE;
    BSFixedString_1400ecf90 kName;
};

struct Request_1400ecf90
{
    uint8_t pad00[0x38];
    Entry_1400ecf90* pEntry;
};

// resource streamer with 1024 request slots
struct Streamer_1400ecf90
{
    uint8_t pHeader[0x4000];
    Request_1400ecf90 kRequests[1024];
    uint8_t pQueue[0x8400];
    CArgs_1400ecf90 kArgs[1024];

    // AcquireEntry
    Entry_1400ecf90* FUN_1400ecf90(Request_1400ecf90* apReq, CArgs_1400ecf90& arArgs);
};

Entry_1400ecf90* Streamer_1400ecf90::FUN_1400ecf90(Request_1400ecf90* apReq, CArgs_1400ecf90& arArgs)
{
    Entry_1400ecf90* pEntry = apReq->pEntry;
    uint32_t uiIndex = (uint32_t)(apReq - kRequests);
    arArgs = kArgs[uiIndex];
    apReq->pEntry = 0;
    return pEntry;
}
}   // namespace f4m_1400ecf90
