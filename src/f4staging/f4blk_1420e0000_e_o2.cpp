// src/f4staging/f4blk_1420e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1420ee050
namespace f4m_1420ee050 {
struct ASStringNode_1420ee050
{
    const char* pData;
    void* pManager;
    ASStringNode_1420ee050* pNextAlloc;
    int RefCount;
};

void FUN_1421aca00(ASStringNode_1420ee050* node);

struct ASString_1420ee050
{
    ASStringNode_1420ee050* pNode;

    void Release()
    {
        ASStringNode_1420ee050* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct NamedValue_1420ee050
{
    void* pOwner;
    ASString_1420ee050 Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo_1420ee050
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo_1420ee050* pClass;
};

extern char DAT_142ebe2d0;

NamedValue_1420ee050* FUN_14205fb80(NamedValue_1420ee050* result, unsigned int id, VM* vm);
void FUN_1420d8400(VM* vm, const NamedValue_1420ee050* value, void* info);

void FUN_1420ee050(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue_1420ee050 value;
    FUN_1420d8400(vm, FUN_14205fb80(&value, 0x3e9, vm), &DAT_142ebe2d0);
    value.Name.Release();
}
}   // namespace f4m_1420ee050

// @f4 0x1420ee0b0
namespace f4m_1420ee0b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        Value() : Flags(0), Bonus(nullptr) {}

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_throw = 0x03 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_throw(UPInt bcp);

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ee0b0
void TR::State::exec_throw(Scaleform::UPInt bcp)
{
    (void)bcp;
    pTracer->PushNewOpCode(Abc::Code::op_throw);
    OpStack.PopBack();
}
}   // namespace f4m_1420ee0b0

// @f4 0x1420ee130
namespace f4m_1420ee130 {
struct WeakProxy
{
    int32_t refCount;
};

struct MemoryHeap
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    WeakProxy* weakProxy;
    void* data;
    void* data2;

    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void FUN_1420c6890();

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
            {
                WeakProxy* proxy = weakProxy;
                if (--proxy->refCount == 0)
                    DAT_146577eb0->Free(proxy);
                weakProxy = 0;
                flags &= ~0x21fu;
                data = 0;
                data2 = 0;
            }
            else
            {
                FUN_1420c6890();
            }
        }
    }
};

struct OpStack
{
    Value* top;
};

struct Slot
{
    void* value;
};

struct SlotTable
{
    Slot* entries;
};

struct Traits
{
    uint8_t unk00[0x28];
    void* owner;
};

SlotTable* FUN_1420a9d40(void* owner, Traits* traits);

struct Machine
{
    uint8_t unk00[0x40];
    OpStack opStack;
    uint8_t unk48[0x68];
    Value result;

    void PickTop(Value& target)
    {
        const Value* top = opStack.top;
        target.flags = top->flags;
        target.weakProxy = top->weakProxy;
        target.data = top->data;
        target.data2 = top->data2;
        --opStack.top;
    }

    void FUN_1420bb4f0(size_t index, Traits* traits);
    void FUN_1420ee130(Slot* slot, Traits* traits);
};

void Machine::FUN_1420ee130(Slot* slot, Traits* traits)
{
    result.Release();
    PickTop(result);
    size_t index = slot - FUN_1420a9d40(traits->owner, traits)->entries;
    FUN_1420bb4f0(index, traits);
}
}   // namespace f4m_1420ee130

// @f4 0x1420ee380
namespace f4m_1420ee380 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" unsigned long DAT_146577ccc;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2UInt32(unsigned long& result) const;
    __declspec(noalias) void SetUInt32(unsigned long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        unsigned long VUInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_urshift();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertShiftCount(Value& right)
{
    unsigned long converted;
    if (right.Convert2UInt32(converted))
    {
        right.SetUInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    unsigned long converted;
    if (!IsConversionSuccessful(passed) || !left.Convert2UInt32(converted))
        return ConversionFailed;
    left.SetUInt32(converted);
    return ConversionSucceeded;
}

struct OperandView
{
    unsigned long& Reference;
    const bool Passed;
    OperandView(unsigned long& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    unsigned long& Get() const { return Reference; }
};

inline OperandView SelectOperand(unsigned long& normal, unsigned long& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420ee380
void VM::exec_urshift()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertShiftCount(right);
    const unsigned long shift =
        SelectOperand(right.value.VUInt, DAT_146577ccc, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    unsigned long* operand = &DAT_146577ccc;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VUInt;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand >>= shift & 0x1f;
}

} } }
}   // namespace f4m_1420ee380

// @f4 0x1420ee4c0
namespace f4m_1420ee4c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace MovieRoot {

// The action entry is the node stored in an action queue; only the link is touched here.  src: PC_PDB_2019
struct ActionEntry {
    ActionEntry* pNextEntry;
    unsigned char reserved[96];
};

// Per-level chain bookkeeping: the head, the tail, and the root sentinel.  src: PC_PDB_2019
struct ActionLevel {
    ActionEntry* pFirst;
    ActionEntry* pLast;
    ActionEntry* pRoot;
};

// ActionQueueType holds seven level chains followed by the queue's modification counter.  src: PC_PDB_2019
struct ActionQueueType {
    ActionLevel Levels[7];
    int ModId;

    void AddToFreeList(ActionEntry* entry);
};

// src: PC_PDB_2019
struct ActionQueueIterator {
    int ModId;
    ActionQueueType* pActionQueue;
    ActionEntry* pCurEntry;
    ActionEntry* pRootEntry;
    ActionEntry* pLastEntry;
    int Level;

    ActionEntry const* getNext();
};

ActionEntry const* ActionQueueIterator::getNext() // src: PC_PDB_2019 0x1420ee4c0
{
    if (pActionQueue->ModId != ModId) {
        ModId = pActionQueue->ModId;
        pCurEntry = pRootEntry ? pRootEntry->pNextEntry : pActionQueue->Levels[Level].pFirst;
    }

    ActionEntry* cur = pCurEntry;
    if (cur) {
        if (cur == pActionQueue->Levels[Level].pLast) {
            ActionEntry* next = cur->pNextEntry;
            pActionQueue->Levels[Level].pLast = next ? next : pRootEntry;
        }
        if (pCurEntry == pActionQueue->Levels[Level].pFirst)
            pActionQueue->Levels[Level].pFirst = pCurEntry->pNextEntry;
        else if (pRootEntry)
            pRootEntry->pNextEntry = pCurEntry->pNextEntry;
        pCurEntry = pCurEntry->pNextEntry;
    }

    if (pActionQueue->Levels[Level].pFirst == 0) {
        pActionQueue->Levels[Level].pLast = 0;
        pActionQueue->Levels[Level].pRoot = 0;
    }

    if (pLastEntry) {
        pLastEntry->pNextEntry = 0;
        pActionQueue->AddToFreeList(pLastEntry);
        ++pActionQueue->ModId;
        ModId = pActionQueue->ModId;
    }
    pLastEntry = cur;
    return cur;
}

} // namespace MovieRoot
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ee4c0

// @f4 0x1420ee610
namespace f4m_1420ee610 {
void FUN_1420ee610(void*, unsigned* result)
{
    *result = 1;
}
}   // namespace f4m_1420ee610

// @f4 0x1420ee620
namespace f4m_1420ee620 {
extern int DAT_146577d08;
extern int DAT_146577d28;
extern void* DAT_146577d10;
void FUN_1422a5620(void*, void*, int);
void FUN_142936bcc(void (*)(), int);
void FUN_142c01110();

void FUN_1420ee620(void* apArg1, int apArg2)
{
    if ((DAT_146577d28 & 1) == 0)
    {
        DAT_146577d28 = DAT_146577d28 | 1;
        DAT_146577d08 = 0;
        DAT_146577d10 = 0;
        FUN_142936bcc(FUN_142c01110, apArg2);
    }
    FUN_1422a5620(apArg1, &DAT_146577d08, apArg2);
}
}   // namespace f4m_1420ee620

// @f4 0x1420ee680
namespace f4m_1420ee680 {
void FUN_1420812d0(void*, void*);
void* FUN_1420aab10();

void FUN_1420ee680(void*, void* object)
{
    FUN_1420812d0(object, FUN_1420aab10());
}
}   // namespace f4m_1420ee680

// @f4 0x1420ee870
namespace f4m_1420ee870 {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* Slot68();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* DAT_146577eb0;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashEntry {
    uint32_t key;
    uintptr_t value;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    HashEntry entry;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void FUN_142083cb0(HashTable** table, void* owner);
int FUN_142040390(uint64_t value);
void FUN_142054f10(HashTable** table, void* owner, HashEntry* entry, uint64_t hash);
void FUN_1420c6790(RefCountedNode* node);

void FUN_1420ee870(HashTable** table, void* owner, uint64_t requested)
{
    if (requested == 0) {
        FUN_142083cb0(table, owner);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (FUN_142040390(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 0x154;
    TableHolder fresh;
    fresh.table = 0;
    fresh.table = DAT_146577eb0->AllocAutoHeap(owner, capacity * sizeof(HashNode) + 16, &info);
    fresh.table->count = 0;
    fresh.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        fresh.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            HashEntry* entry = &node->entry;
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 4; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->entry.key)[--b];
                }
                FUN_142054f10(&fresh.table, owner, entry, hash);
                if (entry->value) {
                    if (entry->value & 1) {
                        entry->value = entry->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(entry->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            FUN_1420c6790(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        DAT_146577eb0->Free(*table);
    }
    *table = fresh.table;
}
}   // namespace f4m_1420ee870

// @f4 0x1420eea00
namespace f4m_1420eea00 {
// src: PC_PDB_2019 0x1420eea00

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int SID>
struct AllocatorLH {};

namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

namespace AS3 {

class ASStringNodeHashFunc {
public:
    UPInt operator()(GFx::ASStringNode* const& ps) const
    {
        return (UPInt)ps->HashFlags;
    }
};

} // namespace AS3
} // namespace GFx

template <class C, class U, class H>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        UPInt operator()(const C& key) const { return H()(key); }
    };
    struct NodeAltHashF {
        UPInt operator()(const C& key) const { return H()(key); }
    };
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    __int64 NextInChain;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

namespace Alg {
    unsigned char UpperBit(UPInt);
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows this structure in memory.
    };

    TableType* pTable;

    HashSetBase() {}

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear();

private:
    template <class K>
    void add(void* pheap, const K& value, UPInt hash);

    void setRawCapacity(void* pheapAddr, UPInt newSize);
};

extern "C" void* const DAT_146577eb0;

} // namespace Scaleform

typedef Scaleform::GFx::ASStringNode NodeKey;
typedef Scaleform::HashNode<NodeKey*, __int64, Scaleform::GFx::AS3::ASStringNodeHashFunc> Node;
typedef Node::NodeHashF NodeHashF;
typedef Node::NodeAltHashF NodeAltHashF;
typedef Scaleform::HashsetNodeEntry<Node, NodeHashF> Entry;
typedef Scaleform::HashSetBase<Node, NodeHashF, NodeAltHashF,
                               Scaleform::AllocatorLH<NodeKey*, 333>, Entry> HashSet;
typedef HashSet::TableType TableType;
typedef Scaleform::UPInt UPInt;

struct AllocInfo { int Id; };

extern "C" void FUN_142055090(void* pThis, void* pheap, void const* value, UPInt hash);

void HashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = (UPInt)1 << bits;
    }

    HashSet newHash;
    AllocInfo info;
    info.Id = 0x14d;
    newHash.pTable = 0;
    void** vtbl = *(void***)Scaleform::DAT_146577eb0;
    newHash.pTable = (TableType*)
        ((void* (__fastcall*)(void*, void*, UPInt, AllocInfo*))vtbl[0x70 / 8])
            (Scaleform::DAT_146577eb0, pheapAddr,
             sizeof(TableType) + sizeof(Entry) * newSize, &info);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    UPInt i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;
    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                FUN_142055090(&newHash, pheapAddr, &e->Value, NodeHashF()(e->Value.First));
                e->NextInChain = -2;
            }
        }
        void** vt2 = *(void***)Scaleform::DAT_146577eb0;
        ((void (__fastcall*)(void*, void*))vt2[0x60 / 8])(Scaleform::DAT_146577eb0, pTable);
    }
    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1420eea00

// @f4 0x1420eeb30
namespace f4m_1420eeb30 {
// src: PC_PDB_2019 0x1420eeb30
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class GASRefCountBase;
            class WeakProxy;
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::AS3::GASRefCountBase*, Scaleform::GFx::AS3::WeakProxy*, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::GASRefCountBase*> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<Scaleform::GFx::AS3::GASRefCountBase*, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1420eeb30

// @f4 0x1420eec80
namespace f4m_1420eec80 {
// src: PC_PDB_2019 0x1420eec80
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class Resource
        {
        public:
            void Release();
        };

        class MovieDefImpl : public Resource
        {
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                struct LoadedMovieDefInfo
                {
                    Ptr<MovieDefImpl> pDefImpl;
                    unsigned int UseCnt;
                };
            };
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::MovieDefImpl*, Scaleform::GFx::AS3::MovieRoot::LoadedMovieDefInfo, Scaleform::IdentityHash<Scaleform::GFx::MovieDefImpl*> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::MovieDefImpl*, 2>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1420eec80

// @f4 0x1420eef90
namespace f4m_1420eef90 {
// src: PC_PDB_2019 0x1420eef90
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.pNode->HashFlags; }
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            // src: Scaleform SDK (Kernel/SF_RefCountGC.h)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                virtual ~RefCountBaseGC();

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* operator->() const { return pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: Scaleform SDK; layout from Namespace::GetHash (0x1420a6e20), members after Uri not modelled
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        unsigned int GetHash() const { return (unsigned int)((Uri.pNode->HashFlags & 0x00FFFFFF) << 2) ^ (unsigned int)Kind; }

                        __int64 Kind : 4;
                        const void* pFile;
                        ASString Uri;
                    };
                }
            }

            namespace Abc
            {
                class File;
            }

            // The key's members are not used by this code; their names are placeholders.
            template <class T, int Stat>
            class AbcMultinameHash
            {
            public:
                struct Key
                {
                    const Abc::File* pFile;
                    int Index;
                };
            };

            template <class T, int Stat>
            class MultinameHash
            {
            public:
                struct Key
                {
                    struct HashFunctor
                    {
                        UPInt operator()(const Key& key) const { return key.pNs->GetHash() ^ (key.Name.pNode->HashFlags & 0x00FFFFFF); }
                    };

                    ASString Name;
                    SPtr<const Instances::fl::Namespace> pNs;
                };
            };
        }
    }
}

typedef Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key KeyT;
typedef Scaleform::HashNode<KeyT, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::FixedSizeHash<KeyT> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<KeyT, 340>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1420eef90
