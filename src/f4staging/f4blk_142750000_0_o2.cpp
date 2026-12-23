// src/f4staging/f4blk_142750000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142750030
namespace f4m_142750030 {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSScript_StatsEventPtrArray& array, BSTEventSinkBSScript_StatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_StatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142750030

// @f4 0x142750080
namespace f4m_142750080 {
struct Resource;
struct ResourceArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase length;

    int32_t FUN_142750080(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::FUN_142750080(Resource* const& resource, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t index = start; index < length.size && found == -1; ++index)
    {
        if (static_cast<Resource* const*>(storage.data)[index] == resource)
            found = index;
    }
    return found;
}
}   // namespace f4m_142750080

// @f4 0x1427500d0
namespace f4m_1427500d0 {
// Find<BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >  // src: PDB 1.10.155

struct BSScriptObjectTypeInfo;

struct ScriptTypeInfoPointer {
    BSScriptObjectTypeInfo* pPtr;  // src: PDB 1.10.155
};

struct ScriptTypeInfoArray {
    ScriptTypeInfoPointer* pBuffer;  // src: PDB 1.10.155
    uint64_t allocatorData;
    uint32_t iSize;  // src: PDB 1.10.155
};

unsigned int FUN_1427500d0(const ScriptTypeInfoArray* arArray, const ScriptTypeInfoPointer* arValue)
{
    uint32_t iSize = arArray->iSize;
    uint32_t result = 0xFFFFFFFFu;
    uint32_t index = 0;
    if (iSize != 0)
    {
        uint64_t byteOffset = 0;
        do
        {
            if (result != 0xFFFFFFFFu)
                break;
            if (*(BSScriptObjectTypeInfo**)((const char*)arArray->pBuffer + byteOffset) == arValue->pPtr)
                result = index;
            ++index;
            byteOffset += sizeof(BSScriptObjectTypeInfo*);
        } while (index < iSize);
    }
    return result;
}
}   // namespace f4m_1427500d0

// @f4 0x142750130
namespace f4m_142750130 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14274dd00(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_142750130(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14274dd00(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142750130

// @f4 0x1427501a0
namespace f4m_1427501a0 {
namespace std {
    __declspec(dllimport, noreturn) void _Xbad_function_call();
}

struct Callable_1427501a0 {
    virtual void unk00();
    virtual void unk08();
    virtual uint32_t unk10(uint64_t* value);
};

struct FunctionState_1427501a0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Callable_1427501a0* target;         
};

struct FunctionWrapper_1427501a0 {
    FunctionState_1427501a0* state;     
};

union ValueData_1427501a0 {
    uint64_t value;                     
    uint64_t* values;                   
};

struct ValueList_1427501a0 {
    uint32_t count;                     
    ValueData_1427501a0 data;           
};

void FUN_1427501a0(ValueList_1427501a0* list, FunctionWrapper_1427501a0* function)
{
    uint32_t count = list->count;
    uint64_t* values = count > 1 ? list->data.values : &list->data.value;

    uint32_t result = 1;
    for (uint32_t i = 0; i < list->count; ++i)
    {
        if (result != 1)
            break;

        uint64_t masked = values[i];
        FunctionState_1427501a0* state = function->state;
        uint64_t arg = masked & ~1ULL;
        Callable_1427501a0* target = state->target;
        if (target == 0)
            std::_Xbad_function_call();

        result = target->unk10(&arg);
    }
}
}   // namespace f4m_1427501a0

// @f4 0x142750250
namespace f4m_142750250 {
// src: reasoned name unknown; kept as the placeholder.
// In-order walk of a B-tree node: each child subtree (FUN_142752fb0, which returns 1 to go on), then each item,
// which is handed to the visitor's second virtual function.

class Visitor142750250
{
public:
    virtual void v00();
    virtual void Visit(void* item);
};

struct Target142750250
{
    uint8_t unk00[0x98];
    Visitor142750250* visitor;
};

struct Holder142750250
{
    Target142750250* target;
};

// The walk's functor, passed by value.
struct Walker142750250
{
    Holder142750250* holder;
};

struct Node142750250
{
    void* items[6];
    Node142750250* children[7];
    uint32_t count;
};

int FUN_142752fb0(Node142750250* node, Walker142750250* walker);

struct Tree142750250
{
    void* unk00;
    void* unk08;
    Node142750250* root;

    void FUN_142750250(Holder142750250* holder);
};

void Tree142750250::FUN_142750250(Holder142750250* holder)
{
    Walker142750250 walker = { holder };
    Node142750250* node = root;
    if (!node)
        return;
    uint32_t count = node->count;
    if (!count)
        return;
    Node142750250** child = node->children;
    void** item = node->items;
    do
    {
        if (*child && FUN_142752fb0(*child, &walker) != 1)
            return;
        walker.holder->target->visitor->Visit(*item);
        ++child;
        ++item;
    } while (--count);
    if (*child)
        FUN_142752fb0(*child, &walker);
}
}   // namespace f4m_142750250

// @f4 0x1427503b0
namespace f4m_1427503b0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14274e100(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1427503b0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14274e100(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1427503b0

// @f4 0x142750420
namespace f4m_142750420 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14274d910(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_142750420(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14274d910(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142750420

// @f4 0x142750490
namespace f4m_142750490 {
// FUN_142750490: hands each element of a small array to FUN_14274d110 with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct ArrayElement
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t FUN_14274d110(ElementVisitor& visitor, ArrayElement* element);

struct SmallArray
{
    uint32_t FUN_142750490(ElementVisitor& visitor);

    ArrayElement* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        ArrayElement* heapElements;
        ArrayElement localElement;
    };
};

uint32_t SmallArray::FUN_142750490(ElementVisitor& visitor)
{
    ArrayElement* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = FUN_14274d110(visitor, &elements[i]);
    return result;
}
}   // namespace f4m_142750490

// @f4 0x142750500
namespace f4m_142750500 {
// FUN_142750500: hands each element of a small array to FUN_14274d110 with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct ArrayElement
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t FUN_14274d110(ElementVisitor& visitor, ArrayElement* element);

struct SmallArray
{
    uint32_t FUN_142750500(ElementVisitor& visitor);

    ArrayElement* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        ArrayElement* heapElements;
        ArrayElement localElement;
    };
};

uint32_t SmallArray::FUN_142750500(ElementVisitor& visitor)
{
    ArrayElement* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = FUN_14274d110(visitor, &elements[i]);
    return result;
}
}   // namespace f4m_142750500

// @f4 0x1427505f0
namespace f4m_1427505f0 {
extern "C" void FUN_1426ed860(void* aObject, const char* apLinePrefix, void* aFunctor, void* arLogger);
extern "C" const char DAT_1430370d0[];

struct AttachedScriptArray {
    uint32_t uiSize;
    union { void* pExternalStorage; unsigned char InternalStorage[8]; };
};
struct BSStaticStringT64 { char Buffer[64]; char* pString; };
struct VirtualMachine { char pad[0x80]; void* rkErrorLogger; };
struct DumpVarsFunctor { void* aObject; VirtualMachine* thisPtr; BSStaticStringT64* indentedPrefix; };

// src: PC_PDB_2019 0x1427505f0
__int64 FUN_1427505f0(const AttachedScriptArray* thisPtr, const DumpVarsFunctor& arFunctor)
{
    unsigned __int64* items = (thisPtr->uiSize > 1)
        ? (unsigned __int64*)thisPtr->pExternalStorage
        : (unsigned __int64*)thisPtr->InternalStorage;

    for (uint32_t i = 0; i < thisPtr->uiSize; ++i) {
        unsigned __int64 obj = items[i] & 0xFFFFFFFFFFFFFFFEULL;
        if (obj) {
            const char* text = "";
            if (arFunctor.indentedPrefix->pString)
                text = arFunctor.indentedPrefix->pString;
            FUN_1426ed860((void*)obj, DAT_1430370d0 ? text : text, arFunctor.aObject, arFunctor.thisPtr->rkErrorLogger);
        }
    }
    return 1;
}
}   // namespace f4m_1427505f0

// @f4 0x142750690
namespace f4m_142750690 {
extern "C" void FUN_1426ef530(void* self, void* arg);

struct Cls_142750690 {
    void** data;
    uint64_t unk08;
    uint32_t size;
    uint32_t unk14;
};

extern "C" uint32_t FUN_142750690(Cls_142750690* self, void** other)
{
    void** begin;
    if (self->size == 0) {
        begin = nullptr;
    } else {
        begin = self->data;
    }
    void** end;
    if (self->size == 0) {
        end = nullptr;
    } else {
        end = self->data + self->size;
    }
    while (begin != end) {
        void* item = *begin;
        if (item != nullptr) {
            void* arg = *other;
            void* rdx;
            if (arg != nullptr) {
                rdx = static_cast<uint8_t*>(arg) + 0x18;
            } else {
                rdx = nullptr;
            }
            FUN_1426ef530(static_cast<uint8_t*>(item) + 8, rdx);
        }
        ++begin;
    }
    return 1;
}
}   // namespace f4m_142750690

// @f4 0x142750790
namespace f4m_142750790 {
extern "C" void FUN_14274baa0(void* ctx, const uint64_t* key);
struct _142750790_Entry {
    uint64_t key;
    _142750790_Entry* next;
};

struct _142750790_Iter {
    _142750790_Entry* cur;
    _142750790_Entry* end;

    _142750790_Iter(_142750790_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142750790_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _142750790_Entry* entries;

    _142750790_Iter Begin() const {
        return _142750790_Iter(entries, cap);
    }

    _142750790_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142750790
void _142750790_TraverseEntries(_142750790_Table* table, void* ctx) {
    _142750790_Iter it = table->Begin();
    _142750790_Entry* end = table->End();
    while (it.cur != end) {
        FUN_14274baa0(ctx, &it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_142750790

// @f4 0x142750840
namespace f4m_142750840 {
struct BSTObjectArenaScrapAlloc {};

template <class T>
struct BSTScrapSet {
    struct Entry {};
};

template <class Key, class Value, class Entry, class Alloc, uint32_t Size, bool Flag>
struct BSTBTreePolicy {
    bool SetAtImpl(const Key& key, const Value& value);

    bool SetAt(Key key) {
        return SetAtImpl(key, key);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
    class ErrorLogger {};

    class Stack;

    namespace Internal {
        class IFuncCallQuery {};

        struct FunctionMessage {
            uint32_t type;
            uint32_t pad04;
            BSTSmartPointer<Stack> stack;
            BSTSmartPointer<IFuncCallQuery> funcQuery;
        };
    }

    class Stack {
    public:
        void DumpDebugInfo(
            const BSTSmartPointer<Internal::IFuncCallQuery>& funcQuery,
            ErrorLogger& logger) const;

        uint8_t pad00[0x58];
        uint32_t frames;
        uint8_t pad5C[0x24];
        uint32_t stackID;
    };
}

template <class T>
struct MessageArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    T* begin() const { return base.size == 0 ? 0 : static_cast<T*>(allocator.data); }
    T* end() const { return base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size; }
};

struct DumpEmptyWaitingCallsFunctor {
    typedef BSTBTreePolicy<uint32_t, uint32_t, BSTScrapSet<uint32_t>::Entry, BSTObjectArenaScrapAlloc, 128, false> StackSet;

    StackSet& dumpedStacks;
    BSScript::ErrorLogger& logger;

    int operator()(const BSScript::Internal::FunctionMessage& msg) const {
        if (msg.type == 1 && msg.stack.ptr->frames == 0) {
            dumpedStacks.SetAt(msg.stack.ptr->stackID);
            msg.stack.ptr->DumpDebugInfo(msg.funcQuery, logger);
        }
        return 1;
    }
};

int FUN_142750840(const MessageArray<BSScript::Internal::FunctionMessage>* messages,
                  DumpEmptyWaitingCallsFunctor& functor)
{
    for (const BSScript::Internal::FunctionMessage* it = messages->begin(), *last = messages->end(); it != last; ++it) {
        if (functor(*it) == 0) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_142750840

// @f4 0x1427508e0
namespace f4m_1427508e0 {
struct Entry_1427508e0
{
    uint64_t key;
    uint64_t value;
};

struct EntryArray_1427508e0
{
    Entry_1427508e0* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Target_1427508e0
{
    uint8_t unk00[0x58];
    int32_t unk58;
    uint8_t unk5c[0x24];
    int32_t unk80;
};

struct Context_1427508e0
{
    void* unk00;
    void* unk08;
};

void FUN_14024c670(void* a, int* value, int* out);
void FUN_1427053e0(Target_1427508e0* target, uint64_t* value, void* arg);

int FUN_1427508e0(EntryArray_1427508e0* array, Context_1427508e0* context)
{
    Entry_1427508e0* end = 0;
    Entry_1427508e0* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Entry_1427508e0* entry = begin; entry != end; ++entry)
    {
        Target_1427508e0* target = (Target_1427508e0*)entry->key;
        if (target->unk58 == 0)
        {
            int value = target->unk80;
            FUN_14024c670(context->unk00, &value, &value);
            FUN_1427053e0((Target_1427508e0*)entry->key, &entry->value, context->unk08);
        }
    }
    return 1;
}
}   // namespace f4m_1427508e0

// @f4 0x142750a20
namespace f4m_142750a20 {
// A script stack that is waiting while the virtual machine runs another one.
// src: PDB 1.10.155
struct BSScriptStack
{
    unsigned char pad0[0x58];
    unsigned int uiFrames;   // 0x58
    unsigned char pad1[0x24];
    unsigned int uiStackID;  // 0x80
};

namespace BSScript
{
namespace Internal
{
// One entry of the lock-free queue: the suspended stack and the function call
// query it was suspended on. // src: PDB 1.10.155
struct SuspendedStack
{
    BSScriptStack* pStack;                 // 0x00
    unsigned char FuncCallQuery[8];        // 0x08
};

namespace
{
// src: PC_PDB_2019 0x142750a20
struct DumpEmptyWaitingCallsFunctor
{
    void* rkStacksAlreadyDumped;   // 0x00
    void* rkErrorLogger;           // 0x08
};
}   // namespace
}   // namespace Internal
}   // namespace BSScript

using BSScript::Internal::SuspendedStack;
using BSScript::Internal::DumpEmptyWaitingCallsFunctor;

// BSTLocklessQueue::PtrMultiProdCons<BSScript::Internal::SuspendedStack,256,0>:
// the 256 slots followed by the cursors, each cursor on its own 128-byte line so
// the producers and the consumer do not share it. // src: PDB 1.10.155
struct SuspendedStackQueue
{
    SuspendedStack* slots[256];            // 0x000
    volatile unsigned int uiQueueStart;    // 0x800
    unsigned int padStart[31];
    volatile unsigned int uiQueueFetched;  // 0x880
    unsigned int padFetched[31];
    volatile unsigned int uiQueueEnd;      // 0x900
    unsigned int padEnd[31];
    volatile unsigned int uiQueueAlloced;  // 0x980
};

// BSTLocklessQueue::ObjMultiProdCons<BSScript::Internal::SuspendedStack,128,0>
// src: PDB 1.10.155
struct SuspendedStackPool
{
    SuspendedStack entries[128];   // 0x000
    SuspendedStackQueue Queued;    // 0x800
};

// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>
// src: PDB 1.10.155
struct BSTCommonStaticMessageQueue
{
    unsigned char pad0[0x80];
    unsigned char QueueBuffer[0x1c00];   // 0x080
    SuspendedStackPool* pLLQueue;        // 0x1c80

    void ForEach(DumpEmptyWaitingCallsFunctor& akFunctor) const;
};

SuspendedStack* FUN_142767b00(SuspendedStackQueue* queue);
void FUN_142761ed0(SuspendedStackQueue* queue, SuspendedStack* item);
void FUN_14024c670(void* map, const unsigned int* key, const unsigned int* value);
void FUN_1427053e0(BSScriptStack* stack, void* funcCallQuery, void* logger);

// Takes every entry that is queued right now out of the queue and puts it back,
// so the queue comes out in the same order it went in, and reports the stacks
// that have no frames left: those are the calls that are still waiting.
// src: PC_PDB_2019 0x142750a20
void BSTCommonStaticMessageQueue::ForEach(DumpEmptyWaitingCallsFunctor& akFunctor) const
{
    SuspendedStackPool* pLLQueue = this->pLLQueue;
    unsigned int uiQueueEndRaw = pLLQueue->Queued.uiQueueEnd;
    unsigned int uiQueueStartRaw = pLLQueue->Queued.uiQueueStart;
    int uiQueueStart = (unsigned char)uiQueueStartRaw;
    int uiQueueEnd = (unsigned char)uiQueueEndRaw;
    unsigned int uiRemaining;

    if (uiQueueEnd >= uiQueueStart)
        uiRemaining = uiQueueEnd - uiQueueStart;
    else
        uiRemaining = uiQueueEnd - uiQueueStart + 0x100;

    if (uiRemaining == 0)
        return;

    bool bHaveEntry;
    do
    {
        SuspendedStack* pSuspended = FUN_142767b00(&this->pLLQueue->Queued);
        if (pSuspended)
        {
            if (pSuspended->pStack->uiFrames == 0)
            {
                unsigned int uiStackID = pSuspended->pStack->uiStackID;
                FUN_14024c670(akFunctor.rkStacksAlreadyDumped, &uiStackID, &uiStackID);
                FUN_1427053e0(pSuspended->pStack, pSuspended->FuncCallQuery, akFunctor.rkErrorLogger);
            }
            bHaveEntry = true;
            FUN_142761ed0(&this->pLLQueue->Queued, pSuspended);
        }
        else
        {
            bHaveEntry = false;
        }
        --uiRemaining;
    } while (uiRemaining != 0 && bHaveEntry);

    bool bKeepRotating = true;
    while (uiRemaining != 0)
    {
        --uiRemaining;
        if (!bKeepRotating)
            break;

        SuspendedStack* pSuspended = FUN_142767b00(&this->pLLQueue->Queued);
        if (pSuspended)
            FUN_142761ed0(&this->pLLQueue->Queued, pSuspended);
        else
            bKeepRotating = false;
    }
}
}   // namespace f4m_142750a20

// @f4 0x142750b60
namespace f4m_142750b60 {
namespace BSContainer
{
enum ForEachResult { kContinue = 1, kStop = 0 };
}

namespace BSScript {
class IVMSaveLoadInterface;
namespace Internal {

class IFuncCallQuery
{
public:
    void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;
};

struct FunctionMessage
{
    char pad00[0x10];
    IFuncCallQuery* spFuncCallQuery;    // 0x10
};

namespace {
struct PreSaveFunctor
{
    BSContainer::ForEachResult operator()(FunctionMessage& arMsg)
    {
        if (arMsg.spFuncCallQuery)
            arMsg.spFuncCallQuery->PreSave(*pSaveLoadInterface);
        return BSContainer::kContinue;
    }
    IVMSaveLoadInterface* pSaveLoadInterface;
};
}

struct MessageArray_142750b60
{
    FunctionMessage* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    FunctionMessage* begin() { return size == 0 ? 0 : data; }
    FunctionMessage* end() { return size == 0 ? 0 : data + size; }
};

// src: PC_PDB_2019 0x142750b60
BSContainer::ForEachResult ForEach_142750b60(MessageArray_142750b60* self, PreSaveFunctor& functor)
{
    FunctionMessage* it = self->begin();
    FunctionMessage* last = self->end();
    for (; it != last; ++it)
        functor(*it);
    return BSContainer::kContinue;
}

}
}
}   // namespace f4m_142750b60

// @f4 0x142750bd0
namespace f4m_142750bd0 {
struct ScriptObject
{
	void FUN_142794710(void* a_arg);
};

struct ObjectEntry
{
	uint64_t      key;     // 00
	ScriptObject* object;  // 08
};

// Array of entries: data, capacity, size.
struct ObjectEntryArray
{
	ObjectEntry* begin() const
	{
		ObjectEntry* result = 0;
		if (size)
			result = data;
		return result;
	}
	ObjectEntry* end() const
	{
		ObjectEntry* result = 0;
		if (size)
			result = data + size;
		return result;
	}

	ObjectEntry* data;      // 00
	uint32_t     capacity;  // 08
	uint32_t     unk0C;     // 0C
	uint32_t     size;      // 10

	uint32_t FUN_142750bd0(void** a_arg);
};

// src: reasoned - forwards the argument to every object in the array; always continues.
uint32_t ObjectEntryArray::FUN_142750bd0(void** a_arg)
{
	ObjectEntry* it = begin();
	ObjectEntry* last = end();
	for (; it != last; ++it) {
		if (it->object)
			it->object->FUN_142794710(*a_arg);
	}
	return 1;
}
}   // namespace f4m_142750bd0

// @f4 0x142750c40
namespace f4m_142750c40 {
class Element;

extern "C" void FUN_142718290(Element* element, void* visitor);

class Visitor
{
public:
    void* visitorData;
    uint8_t unknown008[0x10];
    uint32_t count;
};

class ElementArray
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_142750c40(ElementArray* array, Visitor* visitor)
{
    Element** begin = array->count == 0 ? 0 : array->items;
    Element** end = array->count == 0 ? 0 : array->items + array->count;
    for (Element** element = begin; element != end; ++element)
    {
        ++visitor->count;
        if (*element)
            FUN_142718290(*element, visitor->visitorData);
    }
    return 1;
}
}   // namespace f4m_142750c40

// @f4 0x142750cb0
namespace f4m_142750cb0 {
// A list of element pointers: the block, its capacity and the number of elements in use.
struct PointerList {
    void** items;
    uint64_t capacity;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : items; }
    void** end() const { return count == 0 ? 0 : items + count; }
};

void FUN_1426ec190(void* element, void* value);

// Passes the value to every non-null element of the list.
int FUN_142750cb0(PointerList* list, void** value)
{
    for (void* element : *list) {
        if (element != 0) {
            FUN_1426ec190(element, *value);
        }
    }
    return 1;
}
}   // namespace f4m_142750cb0

// @f4 0x142750d10
namespace f4m_142750d10 {
class Node;
class Processor;

extern "C" void FUN_14271baf0(Node* node, void* context);

class Processor
{
public:
    void* unknown000;
    uint8_t unknown008[0xC];
    uint32_t count;
};

class NodeArray
{
public:
    uint32_t FUN_142750d10(Processor* processor);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::FUN_142750d10(Processor* processor)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        ++processor->count;
        if (*current)
            FUN_14271baf0(*current, processor->unknown000);
    }
    return 1;
}
}   // namespace f4m_142750d10

// @f4 0x142750d80
namespace f4m_142750d80 {
extern "C" void FUN_142794710(void* a, void* b);

struct Cls_142750d80 {
    uint8_t unk00[8];
    volatile long lock;
    uint8_t unk0c[4];
    uint8_t unk10[8];
    void* head;
};

struct Node_142750d80 {
    uint8_t unk00[0x10];
    void* unk10;
    Node_142750d80* next;
};

extern "C" void FUN_142750d80(Cls_142750d80* self, void** arg)
{
    long one = 1;
    bool done;
    do {
        done = _InterlockedCompareExchange(&self->lock, one, 0) == 0;
    } while (!done);
    _mm_mfence();
    Node_142750d80* node = static_cast<Node_142750d80*>(self->head);
    if (node != nullptr) {
        do {
            void* p = node->unk10;
            if (p != nullptr) {
                FUN_142794710(p, *arg);
            }
            node = node->next;
        } while (node != nullptr);
    }
    _mm_mfence();
    _InterlockedCompareExchange(&self->lock, 0, one);
}
}   // namespace f4m_142750d80

// @f4 0x142750e00
namespace f4m_142750e00 {
struct LockFreePointerRing142767b00;
namespace BSScript {
class IVMSaveLoadInterface;
namespace Internal {
class IFuncCallQuery;
}
}
void * PopPointer_142767b00(LockFreePointerRing142767b00 *);
void FUN_142750e00(int64_t a1,uint64_t *a2);
namespace BSScript {
namespace Internal {
class IFuncCallQuery {
public:
    void PreSave(BSScript::IVMSaveLoadInterface &) const;
};
}
}

void FUN_142761ed0(uint8_t *, uint8_t *);

struct Ring_FUN_142750e00 {
    uint8_t pad0000[0x1000];
    volatile uint32_t read;
    uint8_t pad1004[0xfc];
    volatile uint32_t write;
};

void FUN_142750e00(int64_t a1,uint64_t *a2)
{
    bool v1;
    uint8_t *v2;
    Ring_FUN_142750e00 *ring;
    uint32_t w;
    uint32_t r;
    int v3;
    int v4;
    int v5;

    ring = *(Ring_FUN_142750e00 **)(a1 + 0x1c80);
    w = ring->write;
    r = ring->read;
    v3 = (uint8_t)r;
    v4 = (uint8_t)w;
    if (v4 >= v3) {
        v5 = v4 - v3;
    }
    else {
        v5 = v4 - v3 + 0x100;
    }
    if (v5 != 0) {
        do {
            v2 = ((uint8_t *)(PopPointer_142767b00((LockFreePointerRing142767b00 *)((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800))))) ;
            if (v2 != (uint8_t *)0x0) {
                if (*(uint8_t **)(v2 + 8) != (uint8_t *)0x0) {
                    ((BSScript::Internal::IFuncCallQuery *)(*(uint8_t **)(v2 + 8)))->PreSave(*(BSScript::IVMSaveLoadInterface *)((uint8_t *)*a2));
                }
                v1 = true;
                FUN_142761ed0((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800),v2);
            }
            else {
                v1 = false;
            }
            v5 = v5 + -1;
        } while ((v5 != 0) && (v1));
        v1 = true;
        while ((v5 != 0 && (v5 = v5 + -1, v1))) {
            v2 = ((uint8_t *)(PopPointer_142767b00((LockFreePointerRing142767b00 *)((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800))))) ;
            if (v2 != (uint8_t *)0x0) {
                FUN_142761ed0((uint8_t *)(*(int64_t *)(a1 + 0x1c80) + 0x800),v2);
            }
            else {
                v1 = false;
            }
        }
    }
    return;
}
}   // namespace f4m_142750e00

// @f4 0x142750f50
namespace f4m_142750f50 {
class BSContainer
{
public:
    enum ForEachResult
    {
        ForEachStop = 0,
        ForEachContinue = 1
    };
};

namespace BSScript
{
    class IVMSaveLoadInterface;

    class Object
    {
    public:
        void PreSave(IVMSaveLoadInterface& arSaveLoad) const;
    };

    namespace Internal
    {
        struct AttachedScript
        {
            unsigned __int64 uiPtrAndFlagsStorage;

            const Object* get() const
            {
                return (const Object*)(uiPtrAndFlagsStorage & ~1ULL);
            }

            operator bool() const
            {
                return get() != 0;
            }

            const Object* operator->() const
            {
                return get();
            }
        };

        struct PreSaveFunctor
        {
            IVMSaveLoadInterface& rSaveLoadInterface;
            unsigned char pad8[8];
            unsigned int uiCount;

            BSContainer::ForEachResult operator()(const AttachedScript& arScript)
            {
                ++uiCount;
                if (arScript)
                    arScript->PreSave(rSaveLoadInterface);
                return BSContainer::ForEachContinue;
            }
        };
    }
}

template<class T>
class BSTSmallSharedArray;

template<>
class BSTSmallSharedArray<BSScript::Internal::AttachedScript>
{
public:
    unsigned int uiSize;
    union
    {
        BSScript::Internal::AttachedScript* pExternalStorage;
        unsigned char InternalStorage[8];
    };
};

// src: PC_PDB_2019 0x142750f50
BSContainer::ForEachResult FUN_142750f50(
    const BSTSmallSharedArray<BSScript::Internal::AttachedScript>* a_this,
    BSScript::Internal::PreSaveFunctor& arFunctor)
{
    unsigned int uiSize = a_this->uiSize;
    const BSScript::Internal::AttachedScript* pData;

    if (uiSize > 1)
        pData = a_this->pExternalStorage;
    else
        pData = (const BSScript::Internal::AttachedScript*)a_this->InternalStorage;

    unsigned int uiIndex = 0;
    if (uiSize != 0)
    {
        do
        {
            if (arFunctor(pData[uiIndex]) == BSContainer::ForEachStop)
                return BSContainer::ForEachStop;
            ++uiIndex;
        } while (uiIndex < a_this->uiSize);
    }

    return BSContainer::ForEachContinue;
}
}   // namespace f4m_142750f50

// @f4 0x142750fd0
namespace f4m_142750fd0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14275e6b0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_142750fd0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14275e6b0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142750fd0
