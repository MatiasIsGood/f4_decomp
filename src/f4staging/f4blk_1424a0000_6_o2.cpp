// src/f4staging/f4blk_1424a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x1424a6aa0
namespace f4m_1424a6aa0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1424a53b0(void*);

void* FUN_1424a6aa0(Object* apArg1)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = -1;
    void* value5 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0 = 0;
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            FUN_1424a53b0(value);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    return apArg1;
}
}   // namespace f4m_1424a6aa0

// @f4 0x1424a6b70
namespace f4m_1424a6b70 {
void FUN_1424a9e80(void*, void*);

void* FUN_1424a6b70(void* apArg1, void* apArg2)
{
    FUN_1424a9e80(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1424a6b70

// @f4 0x1424a6cd0
namespace f4m_1424a6cd0 {
struct ScatterTable_1424a6cd0 {
    uint8_t unk00[8];                 
};

struct Message_1424a6cd0 {
    void* unk00;
    uint8_t unk08[8];
};

struct TaskQueue_1424a6cd0 {
    BSTArrayHeapAllocator allocator;  
    BSTArrayBase base;                
};

extern uint8_t DAT_14302e348[];

struct MessageQueue_1424a6cd0 {
    void* vtable;
    uint8_t unk008[0x2c78];
    void* unk2c80;
    uint8_t unk2c88[0x78];

    void Destroy()
    {
        unk2c80 = 0;
        vtable = DAT_14302e348;
    }
};

struct Manager_1424a6cd0 {
    void* vtable;                                    
    uint8_t unk08[0x58];                             
    HANDLE unk60;                                    
    HANDLE unk68;                                    
    uint8_t unk70[0x10];                             
    TaskQueue_1424a6cd0 unk80;
    uint8_t unk98[0x68];
    MessageQueue_1424a6cd0 unk100;
    MessageQueue_1424a6cd0 unk2e00;
    uint8_t unk5b00[0x10];
    ScatterTable_1424a6cd0 unk5b10;
};

extern uint8_t DAT_14302e330[];

void FUN_1424abb20(void*);

extern "C" {
void FUN_1424a9c40(void* table);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b159c0(Manager_1424a6cd0* object);
}

// src: PC_PDB_2019 0x1424a6cd0
void FUN_1424a6cd0(Manager_1424a6cd0* object)
{
    FUN_1424a9c40(&object->unk5b10);

    object->unk2e00.Destroy();
    object->unk100.Destroy();

    TaskQueue_1424a6cd0* queue = &object->unk80;

    Message_1424a6cd0* message = (Message_1424a6cd0*)queue->allocator.data;
    if (message != 0) {
        uint32_t count = queue->base.size;
        for (uint32_t i = 0; i != count; ++i) {
            FUN_1424abb20(message->unk00);
            ++message;
        }
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }
    FUN_141b10fc0(&queue->base);
    FUN_141b11250(&queue->allocator);

    object->vtable = DAT_14302e330;
    CloseHandle(object->unk68);
    CloseHandle(object->unk60);
    FUN_141b159c0(object);
}
}   // namespace f4m_1424a6cd0

// @f4 0x1424a6db0
namespace f4m_1424a6db0 {
// The dedicated pathing-server thread.  src: reasoned name
struct PathingServer {
    char pad00[0x68];
    void* threadHandle;   // +0x68
    char pad70[0x04];
    uint8_t started;      // +0x74
    char pad75[0x23];
    void* pending98;      // +0x98
    char padA0[0x08];
    uint32_t fieldA8;     // +0xa8
    uint8_t fieldAC;      // +0xac
    char padAD[0x0b];
    uint32_t fieldB8;     // +0xb8
};

void FUN_141b15a30(PathingServer* self, int stackSize, const char* name);
void FUN_141b15ba0(PathingServer* self, int priority);

extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

// Starts the pathing server thread and resets its work state.  src: reasoned name
bool FUN_1424a6db0(PathingServer* self)
{
    FUN_141b15a30(self, 0x10000, "Pathing Server");
    FUN_141b15ba0(self, -1);

    if (!self->started) {
        ResetEvent(self->threadHandle);
        self->started = 1;
    }

    self->pending98 = 0;
    self->fieldA8 = 0;
    self->fieldAC = 0;
    self->fieldB8 = 0;
    return true;
}
}   // namespace f4m_1424a6db0

// @f4 0x1424a6e20
namespace f4m_1424a6e20 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" void* DAT_142c17500;
extern "C" void* DAT_142c172a0;

struct Cls_1424a6e20 {
    uint8_t unk00[0x60];
    void* handle60;
    void* handle68;
    uint8_t unk70[4];
    uint8_t flag74;
    uint8_t flag75;
};

extern "C" uint32_t FUN_1424a6e20(Cls_1424a6e20* self)
{
    self->flag74 = 0;
    SetEvent(self->handle60);
    self->flag75 = 1;
    SetEvent(self->handle60);
    return WaitForSingleObjectEx(self->handle68, 0xFFFFFFFFU, 0);
}
}   // namespace f4m_1424a6e20

// @f4 0x1424a6e70
namespace f4m_1424a6e70 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
void FUN_1424aa840(void* sub, void* arg);
}

struct _1424a6e70_AutoLock {
    BSSpinLock* lock;
    _1424a6e70_AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(l, 0); }
    ~_1424a6e70_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_1424a6e70 {
    uint8_t pad00[0x78];
    BSSpinLock lock;
    uint8_t sub[8];

    void UpdateMember_1424a6e70(void* arg);
};

// Acquires member spin-lock and updates subobject via FUN_1424aa840.
// src: reasoned name
void _LockedUpdater_1424a6e70::UpdateMember_1424a6e70(void* arg) {
    _1424a6e70_AutoLock guard(&lock);
    FUN_1424aa840(sub, arg);
}
}   // namespace f4m_1424a6e70
