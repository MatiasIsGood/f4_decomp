// src/f4staging/f4blk_140100000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14010a000
namespace f4m_14010a000 {
struct Self14010a000 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; char f040;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x41
bool FUN_14010a000(Self14010a000* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_14010a000

// @f4 0x14010a010
namespace f4m_14010a010 {
void* FUN_14010a010(void* object)
{
    return static_cast<char*>(object) + 0x160;
}
}   // namespace f4m_14010a010

// @f4 0x14010a020
namespace f4m_14010a020 {
struct Obj { char m_pad[1]; };
Obj* FUN_14010a020(Obj* self) { return (Obj*)((char*)self + 0x250); }
}   // namespace f4m_14010a020

// @f4 0x14010a030
namespace f4m_14010a030 {
struct Obj {
    char m_pad_0x0[0x320];
    float m_value;
};

float FUN_14010a030(Obj* self) { return self->m_value; }
}   // namespace f4m_14010a030

// @f4 0x14010a040
namespace f4m_14010a040 {
struct Obj {
    char m_pad_0x0[0x31c];
    float m_value;
};

float FUN_14010a040(Obj* self) { return self->m_value; }
}   // namespace f4m_14010a040

// @f4 0x14010a050
namespace f4m_14010a050 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword70To0And74To4And78To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[28];
    dest[1] = src[29];
    dest[2] = src[30];
    return dest;
}
}   // namespace f4m_14010a050

// @f4 0x14010a070
namespace f4m_14010a070 {
struct Obj { char m_pad[1]; };
Obj* FUN_14010a070(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_14010a070

// @f4 0x14010a080
namespace f4m_14010a080 {
// FUN_14010a080: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct Object_14010a080 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    value;  // 40

    bool FUN_14010a080();
};

bool Object_14010a080::FUN_14010a080()
{
    return value != 0;
}
}   // namespace f4m_14010a080

// @f4 0x14010a090
namespace f4m_14010a090 {
struct Flags
{
	char pad00[0x40];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_14010a090(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14010a090

// @f4 0x14010a130
namespace f4m_14010a130 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ab8;
extern SingletonSource DAT_1458d3020;
Singleton* FUN_1407d1080(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a130()
{
    if (!DAT_1458d0ab8)
        DAT_1458d0ab8 = FUN_1407d1080(&DAT_1458d3020);
}
}   // namespace f4m_14010a130

// @f4 0x14010a160
namespace f4m_14010a160 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee90;
extern SingletonSource DAT_1458d1b20;
Singleton* FUN_1400e3840(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a160()
{
    if (!DAT_1458cee90)
        DAT_1458cee90 = FUN_1400e3840(&DAT_1458d1b20);
}
}   // namespace f4m_14010a160

// @f4 0x14010a190
namespace f4m_14010a190 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cf080;
extern SingletonSource DAT_1458d0b00;
Singleton* FUN_14010e140(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a190()
{
    if (!DAT_1458cf080)
        DAT_1458cf080 = FUN_14010e140(&DAT_1458d0b00);
}
}   // namespace f4m_14010a190

// @f4 0x14010a1c0
namespace f4m_14010a1c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0aa0;
extern SingletonSource DAT_1458d2ea0;
Singleton* FUN_1405aa120(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a1c0()
{
    if (!DAT_1458d0aa0)
        DAT_1458d0aa0 = FUN_1405aa120(&DAT_1458d2ea0);
}
}   // namespace f4m_14010a1c0

// @f4 0x14010a1f0
namespace f4m_14010a1f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ab0;
extern SingletonSource DAT_1458d2ef0;
Singleton* FUN_1407dcca0(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a1f0()
{
    if (!DAT_1458d0ab0)
        DAT_1458d0ab0 = FUN_1407dcca0(&DAT_1458d2ef0);
}
}   // namespace f4m_14010a1f0

// @f4 0x14010a220
namespace f4m_14010a220 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ab8;
extern SingletonSource DAT_1458d3020;
Singleton* FUN_1407d1080(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a220()
{
    if (!DAT_1458d0ab8)
        DAT_1458d0ab8 = FUN_1407d1080(&DAT_1458d3020);
}
}   // namespace f4m_14010a220

// @f4 0x14010a250
namespace f4m_14010a250 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee90;
extern SingletonSource DAT_1458d1b20;
Singleton* FUN_1400e3840(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a250()
{
    if (!DAT_1458cee90)
        DAT_1458cee90 = FUN_1400e3840(&DAT_1458d1b20);
}
}   // namespace f4m_14010a250

// @f4 0x14010a280
namespace f4m_14010a280 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cf080;
extern SingletonSource DAT_1458d0b00;
Singleton* FUN_14010e140(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a280()
{
    if (!DAT_1458cf080)
        DAT_1458cf080 = FUN_14010e140(&DAT_1458d0b00);
}
}   // namespace f4m_14010a280

// @f4 0x14010a2b0
namespace f4m_14010a2b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0aa0;
extern SingletonSource DAT_1458d2ea0;
Singleton* FUN_1405aa120(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a2b0()
{
    if (!DAT_1458d0aa0)
        DAT_1458d0aa0 = FUN_1405aa120(&DAT_1458d2ea0);
}
}   // namespace f4m_14010a2b0

// @f4 0x14010a2e0
namespace f4m_14010a2e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ab0;
extern SingletonSource DAT_1458d2ef0;
Singleton* FUN_1407dcca0(SingletonSource* source);

// Creates the global object on first use.
void FUN_14010a2e0()
{
    if (!DAT_1458d0ab0)
        DAT_1458d0ab0 = FUN_1407dcca0(&DAT_1458d2ef0);
}
}   // namespace f4m_14010a2e0

// @f4 0x14010a310
namespace f4m_14010a310 {
struct DispatchView14010a310 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14010a310* view, uint32_t index, uint32_t width);

void FUN_14010a310(void* self, uint32_t index)
{
    DispatchView14010a310 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14010a310

// @f4 0x14010a350
namespace f4m_14010a350 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14010a350 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14010a350(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14010a350::FUN_14010a350(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14010a350

// @f4 0x14010a390
namespace f4m_14010a390 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_14010a390(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_14010a390

// @f4 0x14010a400
namespace f4m_14010a400 {
class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSShaderData*,
            BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSMaterialDB::DBTraits> >,
    8192> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest DAT_1436d4e40;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d4e40);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x14010a400
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_14010a400

// @f4 0x14010a5f0
namespace f4m_14010a5f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14010a5f0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_14010a5f0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_14010a5f0

// @f4 0x14010a660
namespace f4m_14010a660 {
extern void* DAT_1458d0ab8;

void FUN_1407d1250(void* object);

void FUN_14010a660()
{
    void* object = DAT_1458d0ab8;
    if (object != NULL)
    {
        FUN_1407d1250(object);
        DAT_1458d0ab8 = NULL;
    }
}
}   // namespace f4m_14010a660

// @f4 0x14010a690
namespace f4m_14010a690 {
extern void* DAT_1458cee90;
void FUN_1400e3a00(void*);

void FUN_14010a690()
{
    if (DAT_1458cee90 != 0)
    {
        FUN_1400e3a00(DAT_1458cee90);
        DAT_1458cee90 = 0;
    }
}
}   // namespace f4m_14010a690

// @f4 0x14010a6c0
namespace f4m_14010a6c0 {
extern void* DAT_1458cf080;
void FUN_14010e450(void*);

void FUN_14010a6c0()
{
    if (DAT_1458cf080 != 0)
    {
        FUN_14010e450(DAT_1458cf080);
        DAT_1458cf080 = 0;
    }
}
}   // namespace f4m_14010a6c0

// @f4 0x14010a6f0
namespace f4m_14010a6f0 {
extern void* DAT_1458d0aa0;
void FUN_1405aa1b0(void*);

void FUN_14010a6f0()
{
    if (DAT_1458d0aa0 != 0)
    {
        FUN_1405aa1b0(DAT_1458d0aa0);
        DAT_1458d0aa0 = 0;
    }
}
}   // namespace f4m_14010a6f0

// @f4 0x14010a720
namespace f4m_14010a720 {
extern void* DAT_1458d0ab0;
void FUN_1407dd080(void*);

void FUN_14010a720()
{
    if (DAT_1458d0ab0 != 0)
    {
        FUN_1407dd080(DAT_1458d0ab0);
        DAT_1458d0ab0 = 0;
    }
}
}   // namespace f4m_14010a720

// @f4 0x14010a750
namespace f4m_14010a750 {
extern void* DAT_1458d0ab8;
void FUN_1407d1250(void*);

void FUN_14010a750()
{
    if (DAT_1458d0ab8 != 0)
    {
        FUN_1407d1250(DAT_1458d0ab8);
        DAT_1458d0ab8 = 0;
    }
}
}   // namespace f4m_14010a750

// @f4 0x14010a780
namespace f4m_14010a780 {
extern void* DAT_1458cee90;
void FUN_1400e3a00(void*);

void FUN_14010a780()
{
    if (DAT_1458cee90 != 0)
    {
        FUN_1400e3a00(DAT_1458cee90);
        DAT_1458cee90 = 0;
    }
}
}   // namespace f4m_14010a780

// @f4 0x14010a7b0
namespace f4m_14010a7b0 {
extern void* DAT_1458cf080;
void FUN_14010e450(void*);

void FUN_14010a7b0()
{
    if (DAT_1458cf080 != 0)
    {
        FUN_14010e450(DAT_1458cf080);
        DAT_1458cf080 = 0;
    }
}
}   // namespace f4m_14010a7b0

// @f4 0x14010a7e0
namespace f4m_14010a7e0 {
extern void* DAT_1458d0aa0;
void FUN_1405aa1b0(void*);

void FUN_14010a7e0()
{
    if (DAT_1458d0aa0 != 0)
    {
        FUN_1405aa1b0(DAT_1458d0aa0);
        DAT_1458d0aa0 = 0;
    }
}
}   // namespace f4m_14010a7e0

// @f4 0x14010a810
namespace f4m_14010a810 {
extern void* DAT_1458d0ab0;
void FUN_1407dd080(void*);

void FUN_14010a810()
{
    if (DAT_1458d0ab0 != 0)
    {
        FUN_1407dd080(DAT_1458d0ab0);
        DAT_1458d0ab0 = 0;
    }
}
}   // namespace f4m_14010a810

// @f4 0x14010a840
namespace f4m_14010a840 {
extern "C" {
extern BSTArrayHeapAllocator* DAT_1458e2e78;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* block, uint32_t flags);
}

// src: reasoned name
void DestroyGlobalHeapArray()
{
    BSTArrayHeapAllocator* allocator = DAT_1458e2e78;
    if (allocator) {
        if (allocator->data) {
            allocator->Deallocate();
            reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
        }

        FUN_141b10fc0(reinterpret_cast<BSTArrayBase*>(allocator + 1));
        FUN_141b11250(allocator);

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, allocator, 0);
        DAT_1458e2e78 = 0;
    }
}
}   // namespace f4m_14010a840

// @f4 0x14010aa40
namespace f4m_14010aa40 {
extern "C" void* FUN_1403b30f0();

extern "C" void* FUN_14010aa40()
{
    uint8_t* obj = static_cast<uint8_t*>(FUN_1403b30f0());
    if (obj != nullptr && static_cast<uint16_t>(1) < *reinterpret_cast<uint16_t*>(obj + 0x132)) {
        uint8_t* arr = *reinterpret_cast<uint8_t**>(obj + 0x128);
        return *reinterpret_cast<void**>(arr + 8);
    }
    return nullptr;
}
}   // namespace f4m_14010aa40

// @f4 0x14010aac0
namespace f4m_14010aac0 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCellAttachDetachEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCellAttachDetachEvent*));
}
}   // namespace f4m_14010aac0

// @f4 0x14010aaf0
namespace f4m_14010aaf0 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
}
}   // namespace f4m_14010aaf0

// @f4 0x14010ab20
namespace f4m_14010ab20 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectCELLPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESObjectCELL*));
}
}   // namespace f4m_14010ab20

// @f4 0x14010ab50
namespace f4m_14010ab50 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleTESActorBaseUshortArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
}
}   // namespace f4m_14010ab50

// @f4 0x14010ab80
namespace f4m_14010ab80 {
struct LockFreeQueue_14010ab80 {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad20004;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad20084;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_14010ab80();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_14010ab80::FUN_14010ab80() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3fff];
            items[head & 0x3fff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3fff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_14010ab80

// @f4 0x14010ac40
namespace f4m_14010ac40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14010ac40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14010ac40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14010ac40;
class Unknown14010ac40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14010ac40 {
public:
    virtual ~UnknownSink14010ac40();
    virtual int ProcessEvent(const UnknownEvent14010ac40* event, Unknown14010ac40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14010ac40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14010ac40*> sinks;
    BSTArray<UnknownSink14010ac40*> pendingRegisters;
    BSTArray<UnknownSink14010ac40*> pendingUnregisters;
    int8_t notifying;

    void FUN_14010ac40(const UnknownEvent14010ac40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14010ac40::FUN_14010ac40(const UnknownEvent14010ac40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14010ac40

// @f4 0x14010af40
namespace f4m_14010af40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14010af40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14010af40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14010af40;
class Unknown14010af40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14010af40 {
public:
    virtual ~UnknownSink14010af40();
    virtual int ProcessEvent(const UnknownEvent14010af40* event, Unknown14010af40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14010af40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14010af40*> sinks;
    BSTArray<UnknownSink14010af40*> pendingRegisters;
    BSTArray<UnknownSink14010af40*> pendingUnregisters;
    int8_t notifying;

    void FUN_14010af40(const UnknownEvent14010af40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14010af40::FUN_14010af40(const UnknownEvent14010af40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14010af40
