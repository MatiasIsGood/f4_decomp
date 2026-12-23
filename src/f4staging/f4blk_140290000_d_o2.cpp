// src/f4staging/f4blk_140290000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14029d840
namespace f4m_14029d840 {
// The target vtable a heap-stored callable starts with, the memory manager's
// instance buffer and its init fence.
extern const unsigned char DAT_142c6a6e8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

class Actor;
class BSFlattenedBoneTree;
class NiNode;
class ProcessBone;
struct BGSBodyPart;
struct BonePartVisitor;
struct BoneSegmentVisitor;
struct BoneVisitorFunction;
struct FuncTarget;

void FUN_141b0f450(void* cbuffer, unsigned int* initFence);                               // MemoryManager::UpdateInitState   // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int alignment, bool aligned);    // MemoryManager::Allocate         // src: PDB 1.10.155
NiNode* FUN_140d6fe20(Actor* apActor, unsigned char cLimb);                               // Actor::GetNodeFromBodyPart      // src: PDB 1.10.155
BSFlattenedBoneTree* FUN_141ba1eb0(NiNode* apRoot, int iFirstPerson);                   // BSFlattenedBoneTree::Find       // src: PDB 1.10.155
int FUN_141ba1860(BSFlattenedBoneTree* apTree, const BSFixedString* apBoneName);          // BSFlattenedBoneTree::GetBoneIndex  // src: PDB 1.10.155
void FUN_14029ec60(BSFlattenedBoneTree* apTree, int iBoneIndex, BoneVisitorFunction* pfn); // BSFlattenedBoneTree::ForEachChild<std::function<...> >  // src: PDB 1.10.155
void FUN_14029c9c0(ProcessBone* apProcessBone, NiNode* apNode, unsigned int uiSegmentId); // <lambda_2a0e6c0b...>::operator()  // src: PDB 1.10.155
void FUN_14029f1f0(NiNode* apRoot, const BoneSegmentVisitor* pVisitor);                   // BSVisit::TraverseScenegraphNodes<...>  // src: PDB 1.10.155

// A scene graph node; only its name is read here.  // src: PDB 1.10.155
class NiNode
{
public:
    void* apVtbl;              // 0x00
    unsigned int m_uiRefCount; // 0x08
    unsigned int pad0C;        // 0x0C
    BSFixedString m_kName;     // 0x10
};

// A skinned mesh's segment table: how many segments it has and whether the
// dismemberment code treats it as a single one.  // src: PDB 1.10.155
class BSGeometrySegmentData
{
public:
    struct Segment;
    struct DrawData;

    void* apVtbl;                             // 0x00
    unsigned int m_uiRefCount;                // 0x08
    unsigned int pad0C;                       // 0x0C
    void* spSharedData;                       // 0x10
    Segment* pSegments;                       // 0x18
    DrawData* pSegmentDrawData;               // 0x20
    unsigned int uiNumDraws;                  // 0x28
    unsigned int uiNumSegments;               // 0x2C
    unsigned int uiTotalNumSegments;          // 0x30
    unsigned int uiTotalNumPrimitives;        // 0x34
    unsigned int uiSegToZeroMap;              // 0x38
    bool bSegmentsChanged;                    // 0x3C
    bool bIgnoreSegments;                     // 0x3D
};

// One body part's damage and dismemberment data.  // src: PDB 1.10.155
struct PART_DATA
{
    unsigned char pad00[0x94];              // 0x00: damage, debris and impact data
    unsigned __int8 cFlags;                 // 0x94
    unsigned __int8 cType;                  // 0x95
    unsigned char pad96[0x0A];              // 0x96: the remaining counts
    unsigned __int8 cGeometrySegmentIndex;  // 0xA0
};

// A body part of the actor's body part table.  // src: PDB 1.10.155
struct BGSBodyPart
{
    unsigned char pad00[0x80];  // 0x00: names, hit reaction data and the models
    PART_DATA Data;             // 0x80
};

// The bone stand-in the visitors of the dismemberment code capture.  // src: PC_PDB_2019
class ProcessBone
{
public:
    BSGeometrySegmentData** psegdata;  // 0x00
    Actor** apActor;                   // 0x08
    void** apGeometry;                 // 0x10
};

// What the body part visitor captures.  // src: PC_PDB_2019
struct BonePartVisitor
{
    Actor** apActor;                 // 0x00
    BSGeometrySegmentData** psegdata; // 0x08
    ProcessBone* pProcessBone;       // 0x10
};

// What the scene graph walk captures.  // src: PC_PDB_2019
struct BoneSegmentVisitor
{
    ProcessBone* pProcessBone;  // 0x00
    unsigned int* pSegmentId;   // 0x08
};

// Actor's vtable as far as this visitor needs it: the 3D getter.  // src: CommonLibF4
struct ActorVtbl
{
    void* apSlots[0x8B];                                               // 0x000
    NiNode* (*pGet3D)(Actor* apActor, bool abFirstPerson);             // 0x458
};

// The 0x20-byte function wrapper the bone walk fills: small-object storage and
// the heap target it points at.  // src: PDB 1.10.155
struct BoneVisitorFunction
{
    void* apStorage[3];  // 0x00
    FuncTarget* pTarget; // 0x18
};

// What the bone visitor the walk stores captures: the bone stand-in, the segment
// the part's geometry uses and the wrapper itself.  // src: PC_PDB_2019
struct BoneVisitorLambda
{
    ProcessBone* pProcessBone;    // 0x00
    unsigned int* pSegmentId;     // 0x08
    BoneVisitorFunction* pfn;     // 0x10
};

// The wrapper's target vtable: copy, move, call, type and the self-deleter.
// src: PDB 1.10.155
struct FuncTargetVtbl
{
    void* apCopy;                                                         // 0x00
    void* apMove;                                                         // 0x08
    void* apCall;                                                         // 0x10
    void* apType;                                                         // 0x18
    void (*pDeleteThis)(FuncTarget* pTarget, bool abDeallocate);          // 0x20
};

// The vtable of the callable base class (std::_Func_base), which its constructor sets first.
extern "C" const unsigned char DAT_142c6a698[];

// std::_Func_base: the heap block a function wrapper points at starts with its vtable.  // src: PDB 1.10.155
struct FuncTarget
{
    FuncTarget() : apVtbl((const FuncTargetVtbl*)DAT_142c6a698) {}

    const FuncTargetVtbl* apVtbl;    // 0x00
};

// std::_Func_impl up to its own vtable.
struct BoneVisitorTargetHeader : FuncTarget
{
    BoneVisitorTargetHeader() { apVtbl = (const FuncTargetVtbl*)DAT_142c6a6e8; }
};

// std::_Callable_obj: the stored lambda.
struct BoneVisitorCallee
{
    BoneVisitorCallee(const BoneVisitorLambda& arLambda) : kObject(arLambda) {}

    BoneVisitorLambda kObject;       // 0x00
};

// std::allocator: empty.
struct BoneVisitorAllocator
{
    BoneVisitorAllocator() {}
    BoneVisitorAllocator(const BoneVisitorAllocator&) {}
};

// The callable the walk stores: the lambda and the allocator it came from.  // src: PDB 1.10.155
struct BoneVisitorTarget : BoneVisitorTargetHeader
{
    BoneVisitorTarget(const BoneVisitorLambda& arLambda, const BoneVisitorAllocator& arAllocator)
        : kCallee(arLambda), kAllocator(arAllocator)
    {
    }

    BoneVisitorCallee kCallee;       // 0x08: the callable the walk stores
    BoneVisitorAllocator kAllocator; // 0x20: to 0x28, the size the wrapper asks for
};

// Checks one body part for dismemberment: finds the bone it hangs from and walks
// that bone's children with the segment the part's geometry uses.
// src: PC_PDB_2019 0x14029d840 (<lambda_fd9da5dd8443d2262bef46937ec3954a>::operator())
char FUN_14029d840(BonePartVisitor* this_, const BGSBodyPart* apBodyPart)
{
    unsigned char cFlags = apBodyPart->Data.cFlags;
    if ((cFlags & 1) != 0 && (cFlags & 0x10) == 0)
    {
        unsigned int segmentid = apBodyPart->Data.cGeometrySegmentIndex;
        NiNode* pNode = FUN_140d6fe20(*this_->apActor, apBodyPart->Data.cType);
        if (pNode != nullptr)
        {
            BSGeometrySegmentData* psegdata = *this_->psegdata;
            unsigned int uiNumSegments = psegdata->bIgnoreSegments ? 1 : psegdata->uiNumSegments;
            if (uiNumSegments > segmentid)
            {
                NiNode* pGeometry = (*(ActorVtbl**)*this_->apActor)->pGet3D(*this_->apActor, false);
                BSFlattenedBoneTree* pBoneTree = FUN_141ba1eb0(pGeometry, 1);
                BoneVisitorFunction fn;
                if (pBoneTree != nullptr)
                {
                    BoneVisitorLambda kLambda;
                    kLambda.pProcessBone = this_->pProcessBone;
                    kLambda.pSegmentId = &segmentid;
                    kLambda.pfn = &fn;
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    BoneVisitorAllocator kAllocator;
                    void* pMemory = FUN_141b0efd0(DAT_1438cc980, sizeof(BoneVisitorTarget), 0, false);
                    if (pMemory == nullptr)
                    {
                        std::_Xbad_alloc();
                        __debugbreak();
                    }
                    FuncTarget* pTarget = ::new (pMemory) BoneVisitorTarget(kLambda, kAllocator);
                    fn.pTarget = pTarget;
                    FUN_14029c9c0(this_->pProcessBone, pNode, segmentid);
                    int iBoneIndex = FUN_141ba1860(pBoneTree, &pNode->m_kName);
                    FUN_14029ec60(pBoneTree, iBoneIndex, &fn);
                    if (fn.pTarget != nullptr)
                        fn.pTarget->apVtbl->pDeleteThis(fn.pTarget, fn.pTarget != (FuncTarget*)&fn);
                }
                else
                {
                    BoneSegmentVisitor* pVisitor = (BoneSegmentVisitor*)&fn;   // the walk reuses the wrapper's storage
                    pVisitor->pProcessBone = this_->pProcessBone;
                    pVisitor->pSegmentId = &segmentid;
                    FUN_14029f1f0(pNode, pVisitor);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14029d840

// @f4 0x14029da10
namespace f4m_14029da10 {
struct Context_14029da10
{
    char pad[0x347158];
    uint32_t current;               // 0x347158
};

struct Table_14029da10;

bool FUN_141b9d950(Table_14029da10* table, uint32_t id, uint32_t current);
int FUN_141b9dd10(Table_14029da10* table, uint32_t id, uint32_t value);
void FUN_141b9db40(Table_14029da10* table, uint32_t id, uint32_t current, int index, float amount);
void FUN_140299a10(Context_14029da10* ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t* out);
bool FUN_14029a410(Context_14029da10* ctx);

struct Lambda_14029da10
{
    Context_14029da10** ctx;        // 0x00
    Table_14029da10** table;        // 0x08
    uint32_t* id;                  // 0x10
    Table_14029da10** table2;       // 0x18
    float* amount;                 // 0x20
    bool* found;                   // 0x28

    int FUN_14029da10(uint32_t value);
};

int Lambda_14029da10::FUN_14029da10(uint32_t value)
{
    int result = 1;
    (*ctx)->current = value;
    if (FUN_141b9d950(*table, *id, (*ctx)->current))
    {
        uint32_t unused;
        FUN_140299a10(*ctx, 0, 0, 0, &unused);
        Context_14029da10* c = *ctx;
        if (FUN_14029a410(c))
        {
            int index = FUN_141b9dd10(*table, *id, value);
            if (index != -1)
                FUN_141b9db40(*table2, *id, (*ctx)->current, index, *amount);
            else
                *found = true;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_14029da10

// @f4 0x14029db30
namespace f4m_14029db30 {
extern "C" void* FUN_141ba1c10(void* self, uint32_t id);
extern "C" void FUN_14029c9c0(void* a, void* b, uint32_t c);
extern "C" void FUN_14029ec60(void* self, uint32_t id, void* arg);

struct Cls_14029db30 {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" void FUN_14029db30(Cls_14029db30* self, void* a, uint32_t id)
{
    void* p = FUN_141ba1c10(a, id);
    if (p != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x100) != nullptr) {
        FUN_14029c9c0(self->unk00, p, *self->unk08);
    }
    FUN_14029ec60(a, id, self->unk10);
}
}   // namespace f4m_14029db30

// @f4 0x14029dbc0
namespace f4m_14029dbc0 {
uint64_t FUN_14029c9c0(uint64_t, uint64_t, uint32_t);

uint32_t FUN_14029dbc0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2);
    FUN_14029c9c0(value3, arg2, value4);
    return 0;
}
}   // namespace f4m_14029dbc0

// @f4 0x14029dc00
namespace f4m_14029dc00 {
class DispatchInterface14029dc00_13 {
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
uint64_t FUN_1402a1c00(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern uint64_t DAT_1458d4e78;

uint32_t FUN_14029dc00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult191 = reinterpret_cast<DispatchInterface14029dc00_13*>(arg2)->Invoke();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(callResult191 + 0x28);
        const uint64_t value341 = DAT_1458d4e78;
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value301 + 0x10);
        if (!(value411 == value341)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult501 = FUN_1402a1c00(value471, value341, value301);
            if (!(callResult501 == 0)) {
                *reinterpret_cast<uint64_t*>(callResult501) = callResult191;
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
            }
        }
    }
    return 0;
}
}   // namespace f4m_14029dc00

// @f4 0x14029dc80
namespace f4m_14029dc80 {
uint64_t FUN_1402993d0(uint64_t);
uint64_t FUN_1402997c0(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback14029dc80_1e)(uint64_t);
typedef uint64_t (*MemberCallback14029dc80_2f)(uint64_t);
typedef uint64_t (*MemberCallback14029dc80_49)(uint64_t);
uint64_t FUN_1402a12b0(uint64_t);

uint32_t FUN_14029dc80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value101);
    if (!(value191 == 0)) {
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value241);
        const uint64_t callResult301 = (*reinterpret_cast<const MemberCallback14029dc80_1e*>(value271 + 0x1d8))(value241);
        if (!(callResult301 == 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value411);
            const uint64_t callResult471 = (*reinterpret_cast<const MemberCallback14029dc80_2f*>(value441 + 0x1d8))(value411);
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult471 + 0x10);
            if (!(value531 == 0)) {
                FUN_1402a12b0(value531);
            }
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value671);
            const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback14029dc80_49*>(value701 + 0x1d8))(value671);
            const uint64_t value791 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x10);
            if (!(value791 == 0)) {
                *reinterpret_cast<uint8_t*>(value791 + 0x60) = 0;
            }
        }
    }
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value921);
    FUN_1402993d0(value961);
    const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(value1041);
    FUN_1402997c0(value1111, value1081);
    return 1;
}
}   // namespace f4m_14029dc80

// @f4 0x14029dd20
namespace f4m_14029dd20 {
class DispatchInterface14029dd20_13 {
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
uint64_t FUN_1402a1c00(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t FUN_14029dd20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult191 = reinterpret_cast<DispatchInterface14029dd20_13*>(arg2)->Invoke();
    if (!(callResult191 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult331 = FUN_1402a1c00(value301);
        if (!(callResult331 == 0)) {
            *reinterpret_cast<uint64_t*>(callResult331) = callResult191;
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
    }
    return 0;
}
}   // namespace f4m_14029dd20

// @f4 0x14029dd80
namespace f4m_14029dd80 {
extern "C" {
    void FUN_1402997c0(void* param_rcx, void* param_rdx);
}

int32_t FUN_14029dd80(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref_1 = *(void**)param_rcx;
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref_1;

    FUN_1402997c0(param_rcx_deref_2, param_rdx_deref);

    return 1;
}
}   // namespace f4m_14029dd80
