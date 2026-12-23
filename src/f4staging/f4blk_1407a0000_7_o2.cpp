// src/f4staging/f4blk_1407a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407a7210
namespace f4m_1407a7210 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1407a7900(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1407a7210(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        FUN_1407a7900(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_1407a7210

// @f4 0x1407a7290
namespace f4m_1407a7290 {
// Always true (a trivial override).
bool FUN_1407a7290()
{
    return true;
}
}   // namespace f4m_1407a7290

// @f4 0x1407a73e0
namespace f4m_1407a73e0 {
extern unsigned char DAT_145a077c8[];
void FUN_14010b3d0(__int64, __int64);
void FUN_1407a95d0(__int64, __int64);
unsigned char FUN_141b6e100(__int64);

void FUN_1407a73e0(__int64 a0, int a1)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(a0));
    v1004 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(a1));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        FUN_1407a95d0((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
            v1029_in1 = (unsigned char)FUN_141b6e100((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 86784));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)127);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)127);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)10464);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                FUN_14010b3d0((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace f4m_1407a73e0

// @f4 0x1407a7490
namespace f4m_1407a7490 {
// The named object a request is for: slot 58 (vtable offset 0x1D0) gives its file name.
class A7490Named {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFileName();  // 58
};

// What the request's source points at: the named object at +0x08.
struct A7490SourceData {
    void* unk00;          // 00
    A7490Named* named;    // 08
};

// The request's source.
struct A7490Source {
    A7490SourceData* data;  // 00
};

// The request built for the loader (0x30 bytes).
struct A7490Request {
    char unk00[0x30];  // 00
};

// The loader manager: its queue at +0x100.
struct A7490Manager {
    char unk000[0x100];  // 000
    char queue[0x08];    // 100
};

// The key made from a path (0x10 bytes).
struct A7490Key {
    char unk00[0x10];  // 00
};

class A7490Owner;

extern A7490Manager* DAT_145a077c8;  // the loader manager
extern void (*DAT_1436d8c38)();      // what runs when the loader reports a failure

void FUN_1407cac40(char* buffer, uint32_t size, const char* name, uint16_t unk1, uint16_t unk2, uint32_t unk3);  // builds the path
void* FUN_1407a6dc0(A7490Request* request, A7490Source* source, uint16_t unk1, uint16_t unk2);  // builds the request
A7490Key* FUN_141b6f0e0(A7490Key* key, const char* path);                                                // the path's key
uint32_t FUN_1407ae650(void* queue, const char* path, A7490Key* key, A7490Owner* owner, bool unk1, uint32_t unk2,
                       void* request);                                                         // queues the load
void FUN_1407ab0e0(A7490Request* request);                                                     // destroys the request
void FUN_1407ab230(A7490Owner* owner, uint32_t unk);                                           // resets the owner

// src: reasoned name (queues a file load; the real name is not known yet).
// Builds the file's path from the source's name, queues the load for the owner and returns the queue's result; a
// result of 6 runs the failure hook, and any result other than 0 or 6 resets the owner.
uint32_t FUN_1407a7490(A7490Owner* owner, A7490Source* source, uint32_t unk3, uint16_t unk1, uint16_t unk2)
{
    char path[0x104];
    FUN_1407cac40(path, sizeof(path), source->data->named->GetFileName(), unk1, unk2, unk3);
    A7490Manager* manager = DAT_145a077c8;
    A7490Request request;
    void* built = FUN_1407a6dc0(&request, source, unk1, unk2);
    A7490Key keyStorage;
    A7490Key* key = FUN_141b6f0e0(&keyStorage, path + 5);
    const uint32_t result = FUN_1407ae650(manager->queue, path + 5, key, owner, false, 0, built);
    if (result == 6) {
        DAT_1436d8c38();
    }
    FUN_1407ab0e0(&request);
    if (result != 0 && result != 6) {
        FUN_1407ab230(owner, 0);
    }
    return result;
}
}   // namespace f4m_1407a7490

// @f4 0x1407a75b0
namespace f4m_1407a75b0 {
struct Manager_1407a75b0 {
    char unk000[0x100];                  
    char area;                           
};

extern Manager_1407a75b0* DAT_145a077c8;

struct VirtualTarget_1407a75b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unf0() = 0;
    virtual void unf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void* unk1d0() = 0;
};

struct InnerHolder_1407a75b0 {
    uint64_t unk00;                      
    VirtualTarget_1407a75b0* unk08;      
};

struct Source_1407a75b0 {
    InnerHolder_1407a75b0* unk00;        
};

struct Local30_1407a75b0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
};

struct WorkArea_1407a75b0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
};

struct Buffer_1407a75b0 {
    uint32_t unk00;                      
    uint8_t unk04;                       
    uint8_t state;                       
    char rest[0xFE];                     
};

bool FUN_141b6d6f0(void* arg1, void* arg2, uint32_t arg3, uint16_t arg4);
int FUN_1407a7490(void* arg1, void* arg2, uint32_t arg3, uint16_t arg4, uint16_t arg5);
int FUN_1407af4a0(Manager_1407a75b0* manager, void* arg1, int mode, int code);
void FUN_1407cac40(Buffer_1407a75b0* buffer, uint32_t size, void* info, uint16_t arg4, uint16_t arg5, uint32_t arg3);
void* FUN_1407a6dc0(WorkArea_1407a75b0* area, void* arg2, uint16_t arg4, uint16_t arg5);
void* FUN_141b6f0e0(Local30_1407a75b0* local, uint8_t* state);
int FUN_1407ac4a0(void* manager, uint8_t* state, void* value, void* arg1, bool flag, void* data);
void FUN_1407ab0e0(WorkArea_1407a75b0* area);
void FUN_1407ab230(void* arg1, int mode);

int FUN_1407a75b0(void* arg1, Source_1407a75b0* arg2, uint32_t arg3, uint16_t arg4, uint16_t arg5)
{
    int result = (int)arg3;
    if (FUN_141b6d6f0(arg1, arg2, arg3, arg4))
    {
        int status = FUN_1407a7490(arg1, arg2, arg3, arg4, arg5);
        if (status == 6)
            return FUN_1407af4a0(DAT_145a077c8, arg1, 0, status + 1);
        return status;
    }

    VirtualTarget_1407a75b0* target = arg2->unk00->unk08;
    void* info = target->unk1d0();

    Local30_1407a75b0 local;
    WorkArea_1407a75b0 area;
    Buffer_1407a75b0 buffer;

    FUN_1407cac40(&buffer, 0x104, info, arg4, arg5, arg3);

    Manager_1407a75b0* manager = DAT_145a077c8;
    void* data = FUN_1407a6dc0(&area, arg2, arg4, arg5);

    void* value = FUN_141b6f0e0(&local, &buffer.state);
    result = FUN_1407ac4a0(&manager->area, &buffer.state, value, arg1, false, data);
    FUN_1407ab0e0(&area);

    if (result != 0 && result != 6)
        FUN_1407ab230(arg1, 0);
    return result;
}
}   // namespace f4m_1407a75b0

// @f4 0x1407a7900
namespace f4m_1407a7900 {
struct NiNode {
    void* __vftable;
    unsigned int m_uiRefCount;
};
struct BGSDistantObjectBlock;

struct NiPointer_NiNode {
    NiNode* m_pObject;
};

struct BSTArray_uint {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct __declspec(align(8)) BGSDistantObjectBlock {
    void* pNode;                        // offset 0
    NiPointer_NiNode spNode;           // offset 8
    BSTArray_uint pInstanceGroups;     // offset 0x10 (24 bytes, aligned to 8)
    bool bDoneLoading;                 // offset 0x28
    bool bAttached;                     // offset 0x29
    bool bPrepared;                     // offset 0x2a
};

void __fastcall FUN_1407a79a0(BGSDistantObjectBlock* thisPtr);  // Detach
void __fastcall FUN_1407a82a0(BGSDistantObjectBlock* thisPtr);  // RemoveInstanceGroups
void __fastcall FUN_141b10fc0(BSTArrayBase* base);             // BSTArrayBase dtor
void __fastcall FUN_141b111f0(BSTArrayHeapAllocator* alloc);   // BSTArrayHeapAllocator::Deallocate
void __fastcall FUN_141b11250(BSTArrayHeapAllocator* alloc);   // BSTArrayHeapAllocator dtor

extern unsigned DAT_145a077a4;  // uiTotalBlocksCreated

void __fastcall FUN_1407a7900(BGSDistantObjectBlock* thisPtr)  // src: PDB 1.10.155
{
    if (thisPtr->bAttached)
        FUN_1407a79a0(thisPtr);
    else
        FUN_1407a82a0(thisPtr);

    --DAT_145a077a4;

    NiNode* pObject = thisPtr->spNode.m_pObject;
    if (pObject != nullptr)
    {
        thisPtr->spNode.m_pObject = nullptr;
        long result = _InterlockedDecrement((long*)&pObject->m_uiRefCount);
        if (result == 0)
        {
            void** vftable = *(void***)pObject;
            ((void(__fastcall *)(NiNode*))vftable[1])(pObject);
        }
    }

    if (thisPtr->pInstanceGroups.allocator.data != nullptr)
    {
        FUN_141b111f0(&thisPtr->pInstanceGroups.allocator);
        thisPtr->pInstanceGroups.base.size = 0;
    }

    FUN_141b10fc0(&thisPtr->pInstanceGroups.base);
    FUN_141b11250(&thisPtr->pInstanceGroups.allocator);

    NiNode* pObject2 = thisPtr->spNode.m_pObject;
    if (pObject2 != nullptr)
    {
        long result2 = _InterlockedDecrement((long*)&pObject2->m_uiRefCount);
        if (result2 == 0)
        {
            void** vftable2 = *(void***)pObject2;
            ((void(__fastcall *)(NiNode*))vftable2[1])(pObject2);
        }
    }
}
}   // namespace f4m_1407a7900

// @f4 0x1407a7a60
namespace f4m_1407a7a60 {
class DispatchInterface1407a7a60_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};
class DispatchInterface1407a7a60_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1407a7a60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(value1 + 0x134);
    if (!(value2 >= static_cast<uint32_t>(value3))) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x128);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(value2) * 8));
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407a7a60_24*>(value5)->Invoke(arg2, value1);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x128);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9);
        return reinterpret_cast<DispatchInterface1407a7a60_38*>(value9)->Invoke();
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1407a7a60

// @f4 0x1407a7c00
namespace f4m_1407a7c00 {
class NiCamera
{
public:
    uint8_t pad00[0xa0];
    float fWorldX;
    float fWorldY;
    float fWorldZ;
};

class BSCullingProcess;
class BGSDistantObjectBlock;

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Switches the thread's allocation context and restores the previous one afterwards.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

namespace BSResource
{
    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    struct DistantObjectEntry : public EntryBase
    {
    };

    struct EntryQueue
    {
        uint64_t pHead;
        uint64_t pTail;
        uint64_t uiCount;

        void FUN_14010b3d0(DistantObjectEntry* apEntry);
    };

    struct EntryBucketQueue
    {
        EntryQueue kBuckets[128];
        uint32_t uiWriteBucket;

        void FUN_1407a9d90(struct ReleaseBucketFunctor& arFunctor);

        // Queues the entry in the bucket processed last.
        void PushDeferred(DistantObjectEntry* apEntry)
        {
            uint32_t uiBucket = uiWriteBucket + 0x7f;
            const uint32_t* pBucket = &uiBucket;
            kBuckets[*pBucket & 0x7f].FUN_14010b3d0(apEntry);
        }
    };

    struct EntryCache
    {
        void FUN_1407a9680(void* apFunctor);
    };

    struct EntryDBCore;

    // Finishes the entries waiting in one release bucket.
    struct ReleaseBucketFunctor
    {
        EntryDBCore* pDB;
    };

    struct EntryDBCore
    {
        uint8_t pad000[0x80];
        EntryCache kCache;
        uint8_t pad081[0x14600 - 0x81];
        EntryBucketQueue kReleaseQueue;

        void ProcessReleaseQueue()
        {
            ReleaseBucketFunctor kFunctor = { this };
            for (uint32_t i = 0; i < 128; ++i)
            {
                kReleaseQueue.FUN_1407a9d90(kFunctor);
            }
        }
    };

    struct EntryDBHeader
    {
        uint8_t pad000[0x100];
    };

    struct EntryDB : public EntryDBHeader, public EntryDBCore
    {
    };
}

extern BSResource::EntryDB* DAT_145a077c8;

// Marks the visible multi-bounds of every loaded block.
struct UpdateMultiBoundFunctor
{
    BSCullingProcess* pCullProc;
    float fCameraX;
    float fCameraY;
    float fCameraZ;
};

// Visits every cached block, keeping the last released entry.
struct VisitCachedBlocks
{
    UpdateMultiBoundFunctor* pFunctor;
    BSResource::DistantObjectEntry** ppEntry;
};


class BGSDistantObjectBlock
{
public:
    static void UpdateMultiBoundVisibility(const NiCamera* apCamera, BSCullingProcess& aCullProc);
};

// src: PC_PDB_2019 0x1407a7c00
void BGSDistantObjectBlock::UpdateMultiBoundVisibility(const NiCamera* apCamera, BSCullingProcess& aCullProc)
{
    AllocationContextScope kContext;
    kContext.Enter(0x54);

    UpdateMultiBoundFunctor functor;
    functor.pCullProc = &aCullProc;
    functor.fCameraX = apCamera->fWorldX;
    functor.fCameraY = apCamera->fWorldY;
    functor.fCameraZ = apCamera->fWorldZ;

    DAT_145a077c8->ProcessReleaseQueue();

    BSResource::DistantObjectEntry* pEntry = 0;
    VisitCachedBlocks kVisitor = { &functor, &pEntry };
    DAT_145a077c8->kCache.FUN_1407a9680(&kVisitor);

    BSResource::DistantObjectEntry* pReleased = pEntry;
    if (pReleased)
    {
        BSResource::EntryDB* pDB = DAT_145a077c8;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
        {
            pDB->kReleaseQueue.PushDeferred(pReleased);
        }
    }

    kContext.Leave();
}
}   // namespace f4m_1407a7c00

// @f4 0x1407a7d40
namespace f4m_1407a7d40 {
struct Context_1407a7d40 {
    void* deferred;
};

extern __declspec(thread) Context_1407a7d40* DAT_146a8cb20;

namespace BSGraphics {
struct Renderer_1461e0900 {
    void FUN_141d0b390() throw();
    void FUN_141d0b3b0() throw();
};
}
extern BSGraphics::Renderer_1461e0900 DAT_1461e0900;

namespace BSPreCulledObjects {
bool QEnabled() throw();
}

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer& QInstance() throw();
    void ShowAllForBlock(unsigned int id) throw();
    void UpdateBlockVisibility(unsigned int id, bool (*filter)(unsigned int)) throw();
};

bool FUN_1407a8660(unsigned int id);

struct RendererLock_1407a7d40 {
    RendererLock_1407a7d40() throw() { if (DAT_146a8cb20->deferred == 0) DAT_1461e0900.FUN_141d0b390(); }
    ~RendererLock_1407a7d40() throw() { if (DAT_146a8cb20->deferred == 0) DAT_1461e0900.FUN_141d0b3b0(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    T* QBuffer() { return (T*)data; }
};

class BGSDistantObjectBlock {
public:
    void UpdateInstanceVisibility(bool abShowAll);

    void* pNode;                                        // 0x00
    void* spNode;                                       // 0x08
    BSTArray<unsigned int, BSTArrayHeapAllocator> pInstanceGroups;  // 0x10
    bool bDoneLoading;                                  // 0x28
    bool bAttached;                                     // 0x29
    bool bPrepared;                                     // 0x2a
};

// src: PC_PDB_2019 0x1407a7d40
void BGSDistantObjectBlock::UpdateInstanceVisibility(bool abShowAll)
{
    if (!BSPreCulledObjects::QEnabled()) {
        RendererLock_1407a7d40 lock;
        for (uint32_t i = 0; i < pInstanceGroups.QSize(); ++i) {
            if (abShowAll)
                BSDistantObjectInstanceRenderer::QInstance().ShowAllForBlock(pInstanceGroups.QBuffer()[i]);
            else
                BSDistantObjectInstanceRenderer::QInstance().UpdateBlockVisibility(pInstanceGroups.QBuffer()[i], FUN_1407a8660);
        }
    }
}
}   // namespace f4m_1407a7d40

// @f4 0x1407a7f20
namespace f4m_1407a7f20 {
extern "C" void FUN_1427bc3e0(void* self, uint32_t flag, bool value);

struct Cls_1407a7f20 {
    uint8_t unk00[8];
    void* unk08;
};

struct Sub_1407a7f20 {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[4];
    uint16_t unk134;
};

struct Prop_1407a7f20 {
    uint8_t unk00[0x64];
    float unk64;
};

extern "C" void FUN_1407a7f20(Cls_1407a7f20* self, float value, bool flag)
{
    Sub_1407a7f20* sub = static_cast<Sub_1407a7f20*>(self->unk08);
    uint32_t count = sub->unk134;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (i >= count) {
                goto next;
            }
            void* obj = sub->unk128[i];
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* r = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
            void* r2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x128);
            void* r3 = *reinterpret_cast<void**>(r2);
            void** vtbl2 = *reinterpret_cast<void***>(r3);
            void* r4 = reinterpret_cast<void*(*)(void*)>(vtbl2[0xd])(r3);
            if (r4 != nullptr) {
                Prop_1407a7f20* prop = static_cast<Prop_1407a7f20*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r4) + 0x138));
                prop->unk64 = value;
                FUN_1427bc3e0(prop, 0x3a, flag);
            }
        next:
            sub = static_cast<Sub_1407a7f20*>(self->unk08);
            ++i;
            count = sub->unk134;
        } while (i < count);
    }
}
}   // namespace f4m_1407a7f20

// @f4 0x1407a7fc0
namespace f4m_1407a7fc0 {
// addr: 0x1407a7fc0
// src: PC_PDB_2019 0x1407a7fc0

// src: reasoned name
extern bool FUN_141b6e100(void *entry);
extern void *DAT_145a077c8;

struct EntryQueue1407a7fc0
{
    void FUN_14010b3d0(void *entry);
    void *head;
    void *tail;
    void *lock;
};

// A ring of 128 release queues of 24 bytes each, followed by the current ring index.
struct DB1407a7fc0
{
    char pad[0x14700];
    EntryQueue1407a7fc0 queues[128];
    volatile uint32_t current;
};

struct FindEntry1407a7fc0
{
    char *key;
    void **result;
};

struct EntryLock1407a7fc0
{
    void FUN_1407a9520(FindEntry1407a7fc0 *functor);
};

// BGSDistantObjectBlock::DisableBlockVisibility
void FUN_1407a7fc0()
{
    void *entry = 0;
    char key;
    FindEntry1407a7fc0 functor;
    functor.key = &key;
    functor.result = &entry;
    ((EntryLock1407a7fc0 *)((char *)DAT_145a077c8 + 0x180))->FUN_1407a9520(&functor);
    void *found = entry;
    if (found) {
        void *owner = DAT_145a077c8;
        if (FUN_141b6e100(found)) {
            // The released entry goes to the previous slot of the ring.
            DB1407a7fc0 *db = (DB1407a7fc0 *)owner;
            uint32_t prev = db->current + 127;
            uint64_t idx = prev & 127;
            ((EntryQueue1407a7fc0 *)&((uint64_t *)owner)[(idx << 1) + idx + 0x28e0])->FUN_14010b3d0(found);
        }
    }
}
}   // namespace f4m_1407a7fc0
