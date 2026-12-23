// src/f4staging/f4blk_1420f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1420fe410
namespace f4m_1420fe410 {
struct Sub_1420fe410 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void FUN_1420fe410(Sub_1420fe410* self, uint32_t index, uint32_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* elem = base + (static_cast<uint64_t>(index) * 5) * 16;
    if (*reinterpret_cast<uint32_t*>(elem + 0x2214) != value) {
        void* p = *reinterpret_cast<void**>(base + 0x18);
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[3])(p);
    }
    uint32_t cur = *reinterpret_cast<uint32_t*>(elem + 0x2210);
    if (cur == 0xFFFFFFFFU) {
        cur = value;
    }
    *reinterpret_cast<uint32_t*>(elem + 0x2214) = cur;
}
}   // namespace f4m_1420fe410

// @f4 0x1420fe4b0
namespace f4m_1420fe4b0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_14210cda0(Container* object, void* context, uint64_t size);

void FUN_1420fe4b0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_14210cda0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_14210cda0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1420fe4b0

// @f4 0x1420fe500
namespace f4m_1420fe500 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::CheckMouseCursorType
// src: PC_PDB_2019 0x1420fe500
namespace Scaleform {
namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class InteractiveObject
{
public:
    virtual ~InteractiveObject() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual void V12() {}
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void V17() {}
    virtual void V18() {}
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void V49() {}
    virtual void V50() {}
    virtual void V51() {}
    virtual void V52() {}
    virtual void V53() {}
    virtual void V54() {}
    virtual void V55() {}
    virtual void V56() {}
    virtual void V57() {}
    virtual void V58() {}
    virtual void V59() {}
    virtual void V60() {}
    virtual void V61() {}
    virtual void V62() {}
    virtual void V63() {}
    virtual void V64() {}
    virtual void V65() {}
    virtual void V66() {}
    virtual void V67() {}
    virtual void V68() {}
    virtual void V69() {}
    virtual void V70() {}
    virtual void V71() {}
    virtual void V72() {}
    virtual void V73() {}
    virtual void V74() {}
    virtual void V75() {}
    virtual void V76() {}
    virtual void V77() {}
    virtual void V78() {}
    virtual void V79() {}
    virtual void V80() {}
    virtual void V81() {}
    virtual void V82() {}
    virtual void V83() {}
    virtual void V84() {}
    virtual void V85() {}
    virtual void V86() {}
    virtual void V87() {}
    virtual void V88() {}
    virtual void V89() {}
    virtual void V90() {}
    virtual void V91() {}
    virtual void V92() {}
    virtual void V93() {}
    virtual void V94() {}
    virtual void V95() {}
    virtual void V96() {}
    virtual void V97() {}
    virtual void V98() {}
    virtual void V99() {}
    virtual void V100() {}
    virtual void V101() {}
    virtual void V102() {}
    virtual void V103() {}
    virtual void V104() {}
    virtual void V105() {}
    virtual void V106() {}
    virtual void V107() {}
    virtual void V108() {}
    virtual void V109() {}
    virtual void V110() {}
    virtual void V111() {}
    virtual void V112() {}
    virtual void V113() {}
    virtual void V114() {}
    virtual void V115() {}
    virtual unsigned GetCursorType() const = 0;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void SetMovie() {}
    virtual void AdvanceFrame() {}
    virtual void ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) = 0;
};

class MouseState
{
public:
    bool FUN_1421039a0() const;

    unsigned GetCursorType() const { return CursorType; }
    void SetCursorType(unsigned curs)
    {
        CursorType = (mPresetCursorType == ~0u) ? curs : mPresetCursorType;
    }

private:
    char        TopmostEntity[24];
    char        MouseButtonDownEntities[24];
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    float       LastPosition[2];
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
    unsigned    Bits;
};

class MovieImpl
{
public:
    virtual ~MovieImpl() {}
    void CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter);
    void ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType);

private:
    char                        pad0[16];
    ASMovieRootBase*            pASMovieRoot;
    char                        pad1[8656 - 24 - 8];
    MouseState                  mMouseState[1];
};

void MovieImpl::ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType)
{
    unsigned prevCursor = mMouseState[mouseIdx].GetCursorType();
    if (prevCursor != newCursorType)
        pASMovieRoot->ChangeMouseCursorType(mouseIdx, newCursorType);
    mMouseState[mouseIdx].SetCursorType(newCursorType);
}

void MovieImpl::CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter)
{
    if (mMouseState[mouseIdx].FUN_1421039a0())
    {
        unsigned newCursorType = 0;
        if (ptopMouseCharacter)
            newCursorType = ptopMouseCharacter->GetCursorType();
        ChangeMouseCursorType(mouseIdx, newCursorType);
    }
}

}
}
}   // namespace f4m_1420fe500

// @f4 0x1420fe610
namespace f4m_1420fe610 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

struct RefCountVImpl;

extern "C" void FUN_14210ec90(RefCountVImpl* p);

namespace GFx
{
namespace StateBagImpl
{
struct StatePtr
{
    ~StatePtr()
    {
        if (pObject)
            FUN_14210ec90(pObject);
    }

    RefCountVImpl* pObject;
};

struct StatePtrHashOp;
}
}

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::StateBagImpl::StatePtr StatePtr;
typedef GFx::StateBagImpl::StatePtrHashOp StatePtrHashOp;

// src: PC_PDB_2019 0x1420fe610
template <>
void HashSetBase<StatePtr, StatePtrHashOp, StatePtrHashOp,
                 AllocatorGH<StatePtr, 2>, HashsetCachedEntry<StatePtr, StatePtrHashOp> >::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<StatePtr, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1420fe610

// @f4 0x1420fe6a0
namespace f4m_1420fe6a0 {
// src: PC_PDB_2019 0x1420fe6a0
// Scaleform HashSetBase<Ptr<Render::Font>>::Clear: drops the fonts of all used entries, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
class Font
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->FUN_14210ec90();
    }

    C* pObject;
};

template <class C>
class FixedSizeHash
{
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorGH
{
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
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

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Ptr<Render::Font> SetC;
typedef FixedSizeHash<SetC> SetHashF;
typedef SetHashF SetAltHashF;
typedef AllocatorGH<SetC, 2> SetAllocator;
typedef HashsetCachedEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1420fe6a0

// @f4 0x1420fe730
namespace f4m_1420fe730 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_1420fe730(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}
}   // namespace f4m_1420fe730

// @f4 0x1420fe760
namespace f4m_1420fe760 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_1420fe760(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x10);
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *(uint64_t*)param = 0xFFFFFFFFFFFFFFFE;
}
}   // namespace f4m_1420fe760

// @f4 0x1420fe7b0
namespace f4m_1420fe7b0 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_1420fe7b0(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *param = nullptr;
}
}   // namespace f4m_1420fe7b0

// @f4 0x1420fe7e0
namespace f4m_1420fe7e0 {
// The library's memory heap.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

// A shared block whose reference count is its first field.
struct SharedBlock {
    void FUN_1421e3eb0();

    void Release()
    {
        refCount--;
        if (refCount <= 0) {
            FUN_1421e3eb0();
            DAT_146577eb0->Free(this);
        }
    }

    int32_t refCount;
};

struct SharedBlockHolder {
    void FUN_1420fe7e0();

    SharedBlock* block;
};

// Lets go of the block: the last reference destroys it and returns its memory to the global heap.
void SharedBlockHolder::FUN_1420fe7e0()
{
    if (block) {
        block->Release();
    }
    block = 0;
}
}   // namespace f4m_1420fe7e0

// @f4 0x1420fe840
namespace f4m_1420fe840 {
// src: PC_PDB_2019 0x1420fe840

void FUN_14210ecb0(void *obj);
void FUN_142141350(void *obj);

namespace Scaleform {
namespace GFx {
namespace MovieImpl {

struct NodeRefHeader {
    void *vtbl;
    long long refs;
};

static inline void ReleaseNodeSlot(void *&slot) {
    NodeRefHeader *node = static_cast<NodeRefHeader *>(slot);
    if (node != nullptr && --node->refs == 0)
        FUN_142141350(node);
    slot = nullptr;
}

static inline void ReleaseRefSlot(void *&slot) {
    if (slot != nullptr)
        FUN_14210ecb0(slot);
    slot = nullptr;
}

struct IndirectTransPair {
    void *TransformParent;
    void *Obj;
    void *OriginalParent;
    int OrigParentDepth;

    void Clear();
};

void IndirectTransPair::Clear() {
    ReleaseNodeSlot(TransformParent);
    ReleaseRefSlot(Obj);
    ReleaseRefSlot(OriginalParent);
    OrigParentDepth = 0;
}

}  // namespace MovieImpl
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420fe840

// @f4 0x1420fe8a0
namespace f4m_1420fe8a0 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_1420fe8a0(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *param = nullptr;
}
}   // namespace f4m_1420fe8a0

// @f4 0x1420fe930
namespace f4m_1420fe930 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const throw();
    int RefCount;
};

namespace Render { namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}}

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class T>
struct Ptr
{
    T* p;
    void Reset() { if (p) p->Release(); p = 0; }
};

namespace GFx {

class MovieImpl
{
public:
    struct IndirectTransPair
    {
        Ptr<Render::ContextImpl::Entry> pEntry;     // 0x00
        Ptr<RefCountNTSImpl> pB;                    // 0x08
        Ptr<RefCountNTSImpl> pC;                    // 0x10
        uint32_t flags;                             // 0x18
    };

    void ClearIndirectTransformPairs();

    char pad00[0x3128];
    ArrayDataBase<IndirectTransPair, AllocatorLH<IndirectTransPair, 2>, ArrayDefaultPolicy> IndirectTransformPairs;   // 0x3128
};

// src: PC_PDB_2019 0x1420fe930
void MovieImpl::ClearIndirectTransformPairs()
{
    uint64_t count = IndirectTransformPairs.Size;
    for (uint64_t i = 0; i < count; ++i)
    {
        IndirectTransPair& pair = IndirectTransformPairs.Data[i];
        pair.pEntry.Reset();
        pair.pB.Reset();
        pair.pC.Reset();
        pair.flags = 0;
    }
    IndirectTransformPairs.ResizeNoConstruct(&IndirectTransformPairs, 0);
}

}
}
}   // namespace f4m_1420fe930

// @f4 0x1420fe9e0
namespace f4m_1420fe9e0 {
// An entry in the array.
struct Object
{
    void** vtable;            // 0x00
};

// The owner of the array.
struct Self
{
    unsigned char pad2928[0x2928];
    Object** array;           // 0x2928
    size_t count;             // 0x2930
};

// Finds the entry with the given id and activates it.
extern "C" void FUN_1420fe9e0(Self* self, int32_t id)
{
    size_t count = self->count;
    for (size_t i = 0; i < count; ++i)
    {
        if (self->array[i] != 0 &&
            ((int (*)(Object*))self->array[i]->vtable[8])(self->array[i]) == id)
        {
            ((void (*)(Object*))self->array[i]->vtable[4])(self->array[i]);
            break;
        }
    }
}
}   // namespace f4m_1420fe9e0

// @f4 0x1420fea70
namespace f4m_1420fea70 {
// Node of the object's singly linked list. The first 0x90 bytes are unknown;
// this function clears the next pointer and the three qwords after it.
struct ListNode {
    uint8_t unk00[0x90];
    ListNode* next;
    void* unk98;
    void* unkA0;
    void* unkA8;
};

// The object owning the list. The 0x2f68 bytes before the head pointer are
// unknown and untouched by this function.
struct ListNodeHolder {
    uint8_t unk00[0x2f68];
    ListNode* head;   // +0x2f68
    ListNode* tail;   // +0x2f70
};

void FUN_1420fea70(ListNodeHolder* self) {
    ListNode* node = self->head;
    while (node) {
        ListNode* next = node->next;
        node->unkA8 = 0;
        node->unkA0 = 0;
        node->unk98 = 0;
        node->next = 0;
        node = next;
    }
    self->tail = 0;
    self->head = 0;
}
}   // namespace f4m_1420fea70

// @f4 0x1420feac0
namespace f4m_1420feac0 {
struct ListNode
{
    virtual void Destroy(uint32_t flags);
    uint64_t unk08;
    ListNode* next;
};

struct SharedData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void FUN_1421aca00(SharedData* data);

struct Entry
{
    int64_t key;
    SharedData* data;
    ListNode* head;
};

struct Table
{
    uint64_t unk00;
    int64_t lastIndex;

    Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
};

struct TableAllocator
{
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern TableAllocator* DAT_146577eb0;

struct MapIterator;

struct Map
{
    Table* table;

    MapIterator Begin();

    void Clear()
    {
        if (table != 0)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t i = 0; i <= last; ++i)
            {
                Table* t = table;
                if (t->Entries()[i].key != -2)
                {
                    SharedData* data = t->Entries()[i].data;
                    if (--data->refCount == 0)
                        FUN_1421aca00(data);
                    t->Entries()[i].key = -2;
                }
            }
            DAT_146577eb0->Free(table);
            table = 0;
        }
    }
};

struct MapIterator
{
    Map* map;
    int64_t index;

    MapIterator(Map* owner, int64_t start) : map(owner), index(start) {}

    bool Valid() const
    {
        return map != 0 && map->table != 0 && index <= map->table->lastIndex;
    }

    Entry& Get() const { return map->table->Entries()[index]; }

    void Next()
    {
        Table* t = map->table;
        uint64_t last = t->lastIndex;
        uint64_t i = index;
        if ((int64_t)i <= (int64_t)last)
        {
            ++i;
            while (i <= last && t->Entries()[i].key == -2)
                ++i;
        }
        index = i;
    }
};

inline MapIterator Map::Begin()
{
    if (table == 0)
        return MapIterator(0, 0);
    uint64_t i = 0;
    while (i <= (uint64_t)table->lastIndex && table->Entries()[i].key == -2)
        ++i;
    return MapIterator(this, i);
}

struct Owner
{
    uint64_t unk0000;
    uint64_t unk0008;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    uint64_t unk2350;
    uint64_t unk2358;
    uint64_t unk2360;
    uint64_t unk2368;
    uint64_t unk2370;
    uint64_t unk2378;
    uint64_t unk2380;
    uint64_t unk2388;
    uint64_t unk2390;
    uint64_t unk2398;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint64_t unk23B0;
    uint64_t unk23B8;
    uint64_t unk23C0;
    uint64_t unk23C8;
    uint64_t unk23D0;
    uint64_t unk23D8;
    uint64_t unk23E0;
    uint64_t unk23E8;
    uint64_t unk23F0;
    uint64_t unk23F8;
    uint64_t unk2400;
    uint64_t unk2408;
    uint64_t unk2410;
    uint64_t unk2418;
    uint64_t unk2420;
    uint64_t unk2428;
    uint64_t unk2430;
    uint64_t unk2438;
    uint64_t unk2440;
    uint64_t unk2448;
    uint64_t unk2450;
    uint64_t unk2458;
    uint64_t unk2460;
    uint64_t unk2468;
    uint64_t unk2470;
    uint64_t unk2478;
    uint64_t unk2480;
    uint64_t unk2488;
    uint64_t unk2490;
    uint64_t unk2498;
    uint64_t unk24A0;
    uint64_t unk24A8;
    uint64_t unk24B0;
    uint64_t unk24B8;
    uint64_t unk24C0;
    uint64_t unk24C8;
    uint64_t unk24D0;
    uint64_t unk24D8;
    uint64_t unk24E0;
    uint64_t unk24E8;
    uint64_t unk24F0;
    uint64_t unk24F8;
    uint64_t unk2500;
    uint64_t unk2508;
    uint64_t unk2510;
    uint64_t unk2518;
    uint64_t unk2520;
    uint64_t unk2528;
    uint64_t unk2530;
    uint64_t unk2538;
    uint64_t unk2540;
    uint64_t unk2548;
    uint64_t unk2550;
    uint64_t unk2558;
    uint64_t unk2560;
    uint64_t unk2568;
    uint64_t unk2570;
    uint64_t unk2578;
    uint64_t unk2580;
    uint64_t unk2588;
    uint64_t unk2590;
    uint64_t unk2598;
    uint64_t unk25A0;
    uint64_t unk25A8;
    uint64_t unk25B0;
    uint64_t unk25B8;
    uint64_t unk25C0;
    uint64_t unk25C8;
    uint64_t unk25D0;
    uint64_t unk25D8;
    uint64_t unk25E0;
    uint64_t unk25E8;
    uint64_t unk25F0;
    uint64_t unk25F8;
    uint64_t unk2600;
    uint64_t unk2608;
    uint64_t unk2610;
    uint64_t unk2618;
    uint64_t unk2620;
    uint64_t unk2628;
    uint64_t unk2630;
    uint64_t unk2638;
    uint64_t unk2640;
    uint64_t unk2648;
    uint64_t unk2650;
    uint64_t unk2658;
    uint64_t unk2660;
    uint64_t unk2668;
    uint64_t unk2670;
    uint64_t unk2678;
    uint64_t unk2680;
    uint64_t unk2688;
    uint64_t unk2690;
    uint64_t unk2698;
    uint64_t unk26A0;
    uint64_t unk26A8;
    uint64_t unk26B0;
    uint64_t unk26B8;
    uint64_t unk26C0;
    uint64_t unk26C8;
    uint64_t unk26D0;
    uint64_t unk26D8;
    uint64_t unk26E0;
    uint64_t unk26E8;
    uint64_t unk26F0;
    uint64_t unk26F8;
    uint64_t unk2700;
    uint64_t unk2708;
    uint64_t unk2710;
    uint64_t unk2718;
    uint64_t unk2720;
    uint64_t unk2728;
    uint64_t unk2730;
    uint64_t unk2738;
    uint64_t unk2740;
    uint64_t unk2748;
    uint64_t unk2750;
    uint64_t unk2758;
    uint64_t unk2760;
    uint64_t unk2768;
    uint64_t unk2770;
    uint64_t unk2778;
    uint64_t unk2780;
    uint64_t unk2788;
    uint64_t unk2790;
    uint64_t unk2798;
    uint64_t unk27A0;
    uint64_t unk27A8;
    uint64_t unk27B0;
    uint64_t unk27B8;
    uint64_t unk27C0;
    uint64_t unk27C8;
    uint64_t unk27D0;
    uint64_t unk27D8;
    uint64_t unk27E0;
    uint64_t unk27E8;
    uint64_t unk27F0;
    uint64_t unk27F8;
    uint64_t unk2800;
    uint64_t unk2808;
    uint64_t unk2810;
    uint64_t unk2818;
    uint64_t unk2820;
    uint64_t unk2828;
    uint64_t unk2830;
    uint64_t unk2838;
    uint64_t unk2840;
    uint64_t unk2848;
    uint64_t unk2850;
    uint64_t unk2858;
    uint64_t unk2860;
    uint64_t unk2868;
    uint64_t unk2870;
    uint64_t unk2878;
    uint64_t unk2880;
    uint64_t unk2888;
    uint64_t unk2890;
    uint64_t unk2898;
    uint64_t unk28A0;
    uint64_t unk28A8;
    uint64_t unk28B0;
    uint64_t unk28B8;
    uint64_t unk28C0;
    uint64_t unk28C8;
    uint64_t unk28D0;
    uint64_t unk28D8;
    uint64_t unk28E0;
    uint64_t unk28E8;
    uint64_t unk28F0;
    Map map;
};

void FUN_1420feac0(Owner* owner)
{
    for (MapIterator it = owner->map.Begin(); it.Valid(); it.Next())
    {
        ListNode* node = it.Get().head;
        while (node != 0)
        {
            ListNode* current = node;
            node = node->next;
            current->Destroy(1);
        }
    }
    owner->map.Clear();
}
}   // namespace f4m_1420feac0

// @f4 0x1420fec20
namespace f4m_1420fec20 {
extern "C" void FUN_1421281b0(void* pointer);

// A payload with two reference-counted pointers.
// src: reasoned name
struct TwoPointers {
    void* first;   // +0x00
    void* second;  // +0x08
};

// Copies both pointers, taking a reference on each non-null source pointer.
// src: reasoned name
void CopyPointers(TwoPointers* destination, TwoPointers* source)
{
    if (!destination)
        return;
    if (source->first)
        FUN_1421281b0(source->first);
    destination->first = source->first;
    if (source->second)
        FUN_1421281b0(source->second);
    destination->second = source->second;
}
}   // namespace f4m_1420fec20

// @f4 0x1420fecf0
namespace f4m_1420fecf0 {
extern "C" void FUN_1421281b0(void* self);

struct Obj_1420fecf0 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_1420fecf0(Obj_1420fecf0* self, Obj_1420fecf0* src)
{
    if (self == nullptr) {
        return;
    }
    self->unk00 = src->unk00;
    if (src->unk08 != nullptr) {
        FUN_1421281b0(src->unk08);
    }
    self->unk08 = src->unk08;
}
}   // namespace f4m_1420fecf0

// @f4 0x1420fed40
namespace f4m_1420fed40 {
extern "C" void FUN_14210ebf0(void* ptr);

extern "C" void FUN_1420fed40(void** self, void** src)
{
    if (self == nullptr) {
        return;
    }
    void* ptr = *src;
    if (ptr != nullptr) {
        FUN_14210ebf0(ptr);
    }
    *self = *src;
}
}   // namespace f4m_1420fed40

// @f4 0x1420fee30
namespace f4m_1420fee30 {
uint64_t FUN_14207ffe0(uint64_t, uint32_t);
uint64_t FUN_142061b30(uint64_t, uint64_t);
uint64_t FUN_1421cca60(uint64_t, uint64_t);

extern uint32_t DAT_14657d40c;
extern unsigned char DAT_142eb44e0[];

uint64_t FUN_1420fee30(uint64_t arg1, uint64_t arg2)
{
    DAT_14657d40c = (DAT_14657d40c + 1);
    const uint64_t callResult1 = FUN_14207ffe0(arg2, 0xa0);
    if (!(callResult1 == 0)) {
        FUN_142061b30(callResult1, arg1);
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142eb44e0);
        FUN_1421cca60(callResult1 + 0x90, arg1 + 0x90);
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_1420fee30

// @f4 0x1420feea0
namespace f4m_1420feea0 {
extern uint32_t DAT_14657d40c;

void* FUN_14207ffe0(void*, int);
void FUN_1420f7d50(void*, void*);

void FUN_1420feea0(void* object, void* object2)
{
    DAT_14657d40c++;
    void* result = FUN_14207ffe0(object2, 208);
    if (result != 0) {
        FUN_1420f7d50(result, object);
    }
}
}   // namespace f4m_1420feea0

// @f4 0x1420fef70
namespace f4m_1420fef70 {
struct Object;
struct Arg1;

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

struct Member90_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	Member90_Arg1 k90;
};

extern unsigned int DAT_14657d414;
unsigned __int64 FUN_142071eb0(Arg1*, Object*);
unsigned __int64 FUN_1421ccdb0(void*, void*);

void FUN_1420fef70(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_142071eb0(apArg1, apThis);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_1421ccdb0(&apArg1->k90, &apThis->k90);
	unsigned __int64 v1 = r1;
	++DAT_14657d414;
}
}   // namespace f4m_1420fef70

// @f4 0x1420fefb0
namespace f4m_1420fefb0 {
extern uint32_t DAT_14657d414;

void FUN_1420fa890(void*, void*);

void FUN_1420fefb0(void* object, void* object2)
{
    FUN_1420fa890(object2, object);
    DAT_14657d414++;
}
}   // namespace f4m_1420fefb0

// @f4 0x1420fefd0
namespace f4m_1420fefd0 {
// src: reasoned name unknown; kept as the placeholder.

struct Allocator1420fefd0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Allocate(uint64_t size, uint32_t align);
};

extern Allocator1420fefd0* DAT_146577eb0;

void* FUN_1421f1f90(void* mem, void* a, int32_t b, void* c, Allocator1420fefd0* alloc, uint8_t flag, void* d);

// Allocates a 0x48-byte object from the given allocator (or the default one) and constructs it.
void* FUN_1420fefd0(void* a, int32_t b, void* c, Allocator1420fefd0* alloc, uint8_t flag, void* d)
{
    Allocator1420fefd0* use = alloc ? alloc : DAT_146577eb0;
    void* mem = use->Allocate(0x48, 0);
    if (mem)
        return FUN_1421f1f90(mem, a, b, c, alloc, flag, d);
    return 0;
}
}   // namespace f4m_1420fefd0
