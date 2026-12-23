// src/f4staging/f4blk_142140000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>

// @f4 0x142141100
namespace f4m_142141100 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_142141e60(uint64_t);

void FUN_142141100(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x70);
  EnterCriticalSection((void *)(value1 + 0x10));
  FUN_142141e60((uint64_t)(argument1));
                     LeaveCriticalSection((void *)(value1 + 0x10));
  return;
}
}   // namespace f4m_142141100

// @f4 0x142141140
namespace f4m_142141140 {
// src: PC_PDB_2019 0x142141140
struct PropNode
{
    void* prev;
    void* next;
};

struct PageHeader
{
    unsigned char pad[0x18];
    void* owner;
};

struct ListOwner
{
    unsigned char pad[0x40];
    PropNode* head;
};

void FUN_142141140(void* self)
{
    PropNode* node = reinterpret_cast<PropNode*>(static_cast<char*>(self) + 0x28);
    uintptr_t page = reinterpret_cast<uintptr_t>(self) & ~uintptr_t(0xfff);
    PageHeader* header = reinterpret_cast<PageHeader*>(page);
    ListOwner* lists = reinterpret_cast<ListOwner*>(header->owner);

    PropNode** slot = &lists->head;
    node->prev = *slot;
    node->next = slot;
    (*slot)->next = node;
    *slot = node;
}
}   // namespace f4m_142141140

// @f4 0x142141170
namespace f4m_142141170 {
unsigned int FUN_142141170() { return 0xbad; }
}   // namespace f4m_142141170

// @f4 0x142141180
namespace f4m_142141180 {
// src: PC_PDB_2019 0x142141180
namespace Scaleform { namespace Render { namespace ContextImpl {

class Entry
{
protected:
    void clearHasRTHandle();

private:
    unsigned char _pad0[0x10];
    unsigned __int64 _flags;      // offset 0x10
    unsigned char _pad1[0x20];
};

void Entry::clearHasRTHandle()
{
    _flags &= ~static_cast<unsigned __int64>(1);
}

}}}
}   // namespace f4m_142141180

// @f4 0x142141190
namespace f4m_142141190 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(UPInt(-1));
            pNext = reinterpret_cast<T*>(UPInt(-1));
        }

        T* pPrev;
        T* pNext;
    };

    template<class T, class B = T>
    class List
    {
    public:
        T* GetFirst() const { return (T*)Root.pNext; }
        bool IsNull(const T* p) const { return p == (const T*)&Root; }

        ListNode<B> Root;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace ContextImpl
    {
        class EntryData;
        class Context;

        class Entry
        {
        public:
            enum { HasRTHandle = 1 };

            void ClearHasRTHandle()
            {
                pNative = reinterpret_cast<EntryData*>(reinterpret_cast<UPInt>(pNative) & ~UPInt(HasRTHandle));
            }

            Entry*     pPrev;
            Entry*     pNext;
            EntryData* pNative;
        };

        class RTHandle
        {
        public:
            enum HandleState
            {
                State_Valid,
                State_Captured,
                State_Dead
            };

            class HandleData : public RefCountImplCore, public ListNode<HandleData>
            {
            public:
                Context*    pContext;
                HandleState State;
                Entry*      pEntry;
            };
        };

        class Context
        {
        private:
            void clearRTHandle(Entry* entry);

            void*    pHeap;
            void*    CreateThreadId;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            void*    pCaptureLock;
            uint64_t unk78;
            uint64_t unk80;
            void*    pRenderer;
            bool     MultiThreadedUse;
            bool     NextCaptureCalledInFrame;
            bool     CaptureCalled;
            bool     DIChangesRequired;
            bool     ShutdownRequested;
            void*    pShutdownEvent;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            List<RTHandle::HandleData> RTHandleList;
        };

        // src: PC_PDB_2019 0x142141190
        void Context::clearRTHandle(Entry* entry)
        {
            RTHandle::HandleData* data = RTHandleList.GetFirst();
            while (!RTHandleList.IsNull(data))
            {
                if (data->pEntry == entry)
                {
                    data->RemoveNode();
                    data->State = RTHandle::State_Dead;
                    data->pEntry = 0;
                    entry->ClearHasRTHandle();
                    return;
                }
                data = data->pNext;
            }
        }
    } }
}
}   // namespace f4m_142141190

// @f4 0x142141200
namespace f4m_142141200 {
namespace Scaleform {

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pNext = pPrev = (T*)-1;
    }
};

template<class T, class B = T>
class List
{
public:
    ListNode<B> Root;
    T* GetFirst() { return Root.pNext; }
    bool IsNull(const T* p) const { return p == static_cast<const T*>(&Root); }
    bool IsEmpty() const { return IsNull(Root.pNext); }
};

namespace Render { namespace ContextImpl {

struct HandleTarget { uint8_t pad[0x10]; uint64_t flags; };

struct HandleDataBase { uint64_t pad[2]; };

struct HandleData : public HandleDataBase, public ListNode<HandleData>
{
    uint64_t pad20;
    uint32_t State;
    uint32_t pad2c;
    HandleTarget* pObject;

    void Unbind()
    {
        State = 2;
        if (pObject)
            pObject->flags &= ~(uint64_t)1;
        pObject = 0;
    }
};

class Context
{
public:
    void clearRTHandleList();
    uint8_t pad[0xb8];
    List<HandleData, HandleData> RTHandleList;
};

// src: PC_PDB_2019 0x142141200
void Context::clearRTHandleList()
{
    while (!RTHandleList.IsEmpty())
    {
        HandleData* h = RTHandleList.GetFirst();
        h->RemoveNode();
        h->Unbind();
    }
}

}}
}
}   // namespace f4m_142141200

// @f4 0x142141270
namespace f4m_142141270 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xb7];
    void* mc8; // +0xc8
};

struct Object2
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5() throw();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf10();
    virtual void vf9();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object4
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object5
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x18];
    Object7* m18; // +0x18
};

struct Object7
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object8
{
    Object9* m0; // +0x0
};

struct Object9
{
    char pad0[0x8];
    void* m8; // +0x8
};

extern Object3* DAT_146577eb0;
void* FUN_14213ed90(void*, Object4*, unsigned int);
Object4* FUN_14213ef50(void*, void*) throw();
Object4* FUN_142141270(Object* __restrict apArg1, Object2* apArg2)
{
    if (apArg2 == 0)
    {
        return 0;
    }
    Object4* result = (Object4*)(FUN_14213ef50(&apArg1->m10, apArg2));
    if (!result)
    {
        apArg2->vf4();
        DAT_146577eb0->vf12(apArg2);
        return 0;
    }
    (&result->m0)[0] = (FUN_14213ed90((apArg1->mc8), result, 0x80000000));
    (&result->m10)[0] = apArg2;
    result->m8 = 1;
    result->m18 = 0;
    result->m20 = 0;
    Object5* sub;
    sub = (Object5*)&result->m28;
    sub->m8 = 0;
    Object6* sub2 = (Object6*)(0xfffffffffffff000 & ((unsigned __int64)result));
    sub->m0 = 0;
    Object8* value7;
    value7 = (Object8*)&sub2->m18->m40;
    sub->m0 = sub2->m18->m40;
    sub->m8 = value7;
    value7->m0->m8 = sub;
    (&value7->m0)[0] = (Object9*)sub;
    return result;
}
}   // namespace f4m_142141270

// @f4 0x1421414d0
namespace f4m_1421414d0 {
struct Object1478a0_1421478a0;

struct Node_1421414d0
{
    Node_1421414d0* prev;       
    Node_1421414d0* next;       
    uintptr_t taggedObject;     
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
};

struct Object_1421414d0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
};

struct Manager_1421414d0
{
    virtual void unk00(Object_1421414d0* object) = 0;
    virtual void unk08(Object_1421414d0* object) = 0;
    virtual void unk10(Object_1421414d0* object) = 0;
    virtual void unk18(Object_1421414d0* object) = 0;
    virtual void unk20(Object_1421414d0* object) = 0;
    virtual void unk28(Object_1421414d0* object) = 0;
    virtual void unk30(Object_1421414d0* object) = 0;
    virtual void unk38(Object_1421414d0* object) = 0;
    virtual void unk40(Object_1421414d0* object) = 0;
    virtual void unk48(Object_1421414d0* object) = 0;
    virtual void unk50(Object_1421414d0* object) = 0;
    virtual void unk58(Object_1421414d0* object) = 0;
    virtual void unk60(Object_1421414d0* object) = 0;
};

extern Object1478a0_1421478a0* DAT_146577eb0;

struct Table_1421414d0
{
    uint8_t unk00[0x28];        
    void* slots[1];             
};

struct Block_1421414d0
{
    uint8_t unk00[0x10];        
    uint32_t refCount;          
    uint8_t unk14[0x0c];        
    Table_1421414d0* table;     
    uint8_t unk28[0x10];        
    Node_1421414d0 nodes[1];    
};

struct Destination_1421414d0
{
    uint8_t unk00[0x10];        
    Node_1421414d0* links[4];   
    Node_1421414d0 tail;        
};

void FUN_14213f760(Node_1421414d0** head, Block_1421414d0* block);

void FUN_1421414d0(Destination_1421414d0* destination, Node_1421414d0* source)
{
    Node_1421414d0* node = source->next;
    if (node == source)
        return;

    Node_1421414d0** head = &destination->links[0];

    while (node != source)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;

        ((Object_1421414d0*)(node->taggedObject & ~(uintptr_t)1))->unk20();
        (*reinterpret_cast<Manager_1421414d0**>(&DAT_146577eb0))->unk60((Object_1421414d0*)(node->taggedObject & ~(uintptr_t)1));
        node->taggedObject = 0;

        Node_1421414d0* tail = (Node_1421414d0*)(head + 4);
        node->next = tail->next;
        node->prev = tail;
        tail->next->prev = node;
        tail->next = node;

        Block_1421414d0* block = (Block_1421414d0*)((uintptr_t)node & ~(uintptr_t)0xFFF);
        uint32_t index = (uint32_t)(node - block->nodes);
        block->table->slots[index] = nullptr;
        if (--block->refCount == 0)
            FUN_14213f760(head, block);

        node = source->next;
    }
}
}   // namespace f4m_1421414d0

// @f4 0x1421415d0
namespace f4m_1421415d0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void CreateHeap();
    virtual void SetGranularity();
    virtual void* AllocAligned();
    virtual void* AllocAutoHeap();
    virtual void* AllocAutoHeapAligned();
    virtual void* Alloc();
    virtual void* Realloc();
    virtual void Free(void* buffer);
};

namespace Render {
namespace ContextImpl {
class Entry;
struct EntryListAccessor;
struct EntryPage;

class EntryData {
public:
    virtual ~EntryData();
    virtual void* Clone();
    virtual void Assign();
    virtual void Propagate();
    virtual void ReleaseNodes() const;
};
struct SnapshotPage;

struct SnapshotPageLink {
    SnapshotPage* previous;
    SnapshotPage* next;
};

struct SnapshotPage : SnapshotPageLink {
    EntryPage* owner;
    SnapshotPage* previousVersion;
    SnapshotPage* nextVersion;
    EntryData* data[1];
};

class Entry {
public:
    EntryData* GetSnapshotData() const;

private:
    unsigned char state[0x38];
};

struct EntryPage {
    unsigned char header[0x30];
    SnapshotPage* snapshot;
    Entry entries[1];
};

inline EntryData* Entry::GetSnapshotData() const {
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xfff));
    const ptrdiff_t offset = reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page);
    const unsigned int index =
        static_cast<unsigned int>((offset - ptrdiff_t(offsetof(EntryPage, entries))) / ptrdiff_t(sizeof(Entry)));
    return page->snapshot->data[index];
}

struct EntryChange {
    Entry* entry;
    unsigned int flags;

    bool SkipsRelease() const { return ((flags >> 31) & 1) != 0; }
};

struct ChangePage {
    ChangePage* next;
    unsigned int count;
    EntryChange entries[63];
};
}
}

template <class T, class Accessor>
class List2 {
    void* head;
    void* tail;
};

namespace Render {
namespace ContextImpl {
class Snapshot {
public:
    ~Snapshot();

    unsigned char state[0x18];
    SnapshotPageLink pages;
    ChangePage* firstChangePage;
    unsigned char changeBufferState[0x20];
    List2<Entry, EntryListAccessor> destroyedEntries;
};
}
}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context {
private:
    void destroyNativeNodes(List2<Entry, EntryListAccessor>& entries);
    void destroySnapshot(Snapshot* snapshot);
};

// src: PC_PDB_2019 0x1421415d0
void Context::destroySnapshot(Snapshot* snapshot) {
    if (!snapshot)
        return;

    for (SnapshotPage* page = snapshot->pages.next; page != &snapshot->pages; page = page->next) {
        if (page->owner)
            page->owner->snapshot = page;
    }
    for (ChangePage* page = snapshot->firstChangePage; page; page = page->next) {
        for (unsigned int index = 0; index < page->count; ++index) {
            const EntryChange& change = page->entries[index];
            Entry* entry = change.entry;
            if (entry && !change.SkipsRelease())
                entry->GetSnapshotData()->ReleaseNodes();
        }
    }
    destroyNativeNodes(snapshot->destroyedEntries);
    snapshot->~Snapshot();
    DAT_146577eb0->Free(snapshot);
}
}
}
}
}   // namespace f4m_1421415d0

// @f4 0x142141700
namespace f4m_142141700 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Page
{
    Page* next;
    uint32_t count;
    uint8_t unknown00c[0x3f4];
};

struct PagedItemBuffer
{
    Page* first;
    Page* current;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual Page* unknown070(void* object, uint32_t size, uint32_t flags);
};

extern Allocator* DAT_146577eb0;

void FUN_142141700(PagedItemBuffer* object, uint32_t count)
{
    Page* page = object->current;
    if (page == NULL)
    {
        page = DAT_146577eb0->unknown070(object, 0x400, 0);
        object->first = page;
        object->current = page;
    }
    else
    {
        uint32_t needed = page->count + count;
        if (needed <= 0x3f)
            return;
        Page* memory = DAT_146577eb0->unknown070(object, 0x400, 0);
        object->current = memory;
        page->next = memory;
        page = object->current;
    }
    page->next = NULL;
    object->current->count = 0;
}
}   // namespace f4m_142141700

// @f4 0x142141780
namespace f4m_142141780 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x142141780
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12 (+0x60)
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

namespace Scaleform { namespace Render {

struct VertexElement { unsigned int Offset; unsigned int Attribute; };

template <class T, int PageSize> class PagedItemBuffer
{
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    Page* pPages;
    Page* pLastPage;
    void freePages_142141780(bool keepLast);
};

template <>
void PagedItemBuffer<VertexElement, 32>::freePages_142141780(bool keepLast)
{
    Page* page = pPages;
    Page* prev = 0;
    while (page)
    {
        if (prev)
            DAT_146577eb0->Free(prev);
        prev = page;
        page = page->pNext;
    }
    if (prev)
    {
        if (keepLast)
            prev->Count = 0;
        else
        {
            DAT_146577eb0->Free(prev);
            prev = 0;
        }
    }
    pPages = prev;
    pLastPage = prev;
}

}}
}   // namespace f4m_142141780

// @f4 0x142141880
namespace f4m_142141880 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t FUN_14213ed90(uint64_t, uint64_t, uint64_t);

uint64_t FUN_142141880(int64_t *argument1,uint32_t argument2)
{
  uint32_t *value1;
  int64_t value2;
  uint64_t value3;
  int64_t value4;
  uint64_t value5;

  value5 = (uint64_t)argument1 & 0xfffffffffffff000;
  value2 = *(int64_t *)(value5 + 0x20) +
          ((int64_t)((int64_t)argument1 + (-0x38 - value5)) / 0x38 & 0xffffffffU) * 8;
  if (*argument1 == 0) {
    value4 = *(int64_t *)(value5 + 0x18);
    value3 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value2 + 0x28) + 8)))((uint64_t)(*(int64_t **)(value2 + 0x28)), (uint64_t)(*(int64_t *)(value4 + 0x98) + 0x10));
    *(uint64_t *)(value2 + 0x28) = value3;
    value4 = FUN_14213ed90((uint64_t)(value4), (uint64_t)(argument1), (uint64_t)(argument2));
    *argument1 = value4;
  }
  else {
    value1 = (uint32_t *)(*argument1 + 8);
    *value1 = *value1 | argument2;
  }
  return *(uint64_t *)(value2 + 0x28);
}
}   // namespace f4m_142141880

// @f4 0x142141930
namespace f4m_142141930 {
struct Object1478a0_1421478a0;

struct Allocator_142141930 {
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
    virtual void** unk50(uint64_t sizeBytes, uint32_t flags) = 0;  
    virtual void unk58() = 0;
    virtual void unk60(void* ptr) = 0;  
};

struct GrowableArray_142141930 {
    void** data;                        
    uint32_t count;                     
    uint32_t size;                      
    Allocator_142141930* allocator;     
    void* fillValue;                    
    void* inlineData[1];                
};

extern Object1478a0_1421478a0* DAT_146577eb0;

bool FUN_142141930(GrowableArray_142141930* array, uint32_t count)
{
    uint32_t aligned = (count + 0x1f) & ~0x1fu;
    void** newData = array->allocator->unk50((uint64_t)aligned * 8, 0);
    if (!newData)
        return false;

    memcpy(newData, array->data, (uint64_t)array->count * 8);

    uint32_t fillCount = aligned - array->count;
    for (uint32_t i = 0; i < fillCount; ++i)
        newData[array->count + i] = array->fillValue;

    void** oldData = array->data;
    if (oldData != array->inlineData)
        (*reinterpret_cast<Allocator_142141930**>(&DAT_146577eb0))->unk60(oldData);

    array->data = newData;
    array->size = count;
    return true;
}
}   // namespace f4m_142141930

// @f4 0x1421419e0
namespace f4m_1421419e0 {
// src: PC_PDB_2019 0x1421419e0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (member)
    template <class T, class Accessor>
    class List2
    {
    public:
        T Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, Page with its members, GetSize and GetItem, GetFirstPage)
        template <class T, int PageSize>
        class PagedItemBuffer
        {
        public:
            struct Page
            {
                unsigned int GetSize() const { return Count; }
                T& GetItem(unsigned int index) { return Items[index]; }

                Page* pNext;
                unsigned int Count;
                T Items[PageSize];
            };

            Page* GetFirstPage() const { return pPages; }

            Page* pPages;
            Page* pLast;
        };

        namespace ContextImpl
        {
            class Entry;
            struct EntryListAccessor;
            struct SnapshotPage;

            // src: PDB 1.10.155 (slots)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual void unknown008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void Destroy() = 0;
            };

            // src: PDB 1.10.155 (members, IsNewNode)
            class EntryChange
            {
            public:
                // the top bit marks a node created in this snapshot
                bool IsNewNode() const { return (ChangeBits & 0x80000000) != 0; }

                Entry* pNode;
                union
                {
                    unsigned int ChangeBits;
                    uint8_t unknown008[0x8];
                };
            };

            // src: PDB 1.10.155 (members, GetNative)
            class Entry
            {
            public:
                EntryData* GetNative() const { return pNative; }

                uint8_t unknown000[0x10];
                EntryData* pNative;
                uint8_t unknown018[0x20];
            };

            // src: PDB 1.10.155 (base, members, SetData_KeepDestroyedBit, GetCleanData)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                // the lowest bit of an item marks it destroyed and stays as it was
                void SetData_KeepDestroyedBit(unsigned int index, EntryData* arg)
                {
                    pData[index] = (EntryData*)(((unsigned __int64)arg & ~(unsigned __int64)1) | ((unsigned __int64)pData[index] & 1));
                }
                EntryData* GetCleanData(unsigned int index) { return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1); }

                uint8_t unknown010[0x8];
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                uint8_t unknown010[0x10];
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetIndex, GetDisplaySnapshotPage, GetCleanData, SetData_KeepDestroyedBit)
            class EntryRef
            {
            public:
                // entry pages are 4 KB aligned: the page is the entry's address rounded down
                EntryRef(const Entry* pentry)
                {
                    pPage = (EntryPage*)((unsigned __int64)pentry & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(pentry - &pPage->Entries[0]);
                }

                unsigned int GetIndex() const { return Index; }
                SnapshotPage* GetDisplaySnapshotPage() const { return pPage->pDisplaySnapshotPage; }
                EntryData* GetCleanData() const { return pPage->pSnapshotPage->GetCleanData(Index); }
                void SetData_KeepDestroyedBit(EntryData* arg) { pPage->pSnapshotPage->SetData_KeepDestroyedBit(Index, arg); }

            private:
                EntryPage* pPage;
                unsigned int Index;
            };

            class Context;

            // src: PDB 1.10.155 (bases, members, destructor)
            class Snapshot : public ListNode<Snapshot>, public NewOverrideBase<69>
            {
            public:
                ~Snapshot();

                Context* pContext;
                uint8_t unknown018[0x10];
                PagedItemBuffer<EntryChange, 63> Changes;
                uint8_t unknown038[0x18];
                List2<Entry, EntryListAccessor> DestroyedNodes;
            };

            // src: PDB 1.10.155 (members, handleFinalizingSnaphot, destroyNativeNodes)
            class Context
            {
            public:
                uint8_t unknown000[0xc8];
                Snapshot* pSnapshots[4];
                unsigned __int64 SnapshotFrameIds[4];
                unsigned __int64 FinalizedFrameId;

            private:
                void destroyNativeNodes(List2<Entry, EntryListAccessor>& nodes);
                void handleFinalizingSnaphot();
            };

            void Context::handleFinalizingSnaphot()
            {
                // index 3 is the snapshot being finalized
                if (pSnapshots[3])
                {
                    Snapshot* snapshot = pSnapshots[3];

                    // destroy every finalized change item, pointing kept entries at their native data first
                    PagedItemBuffer<EntryChange, 63>::Page* page = pSnapshots[3]->Changes.GetFirstPage();
                    while (page)
                    {
                        for (unsigned int i = 0; i < page->GetSize(); i++)
                        {
                            EntryChange& change = page->GetItem(i);
                            if (!change.pNode || change.IsNewNode())
                            {
                                continue;
                            }

                            Entry* entry = change.pNode;
                            EntryRef ref(entry);
                            unsigned int index = ref.GetIndex();

                            SnapshotPage* olderPage = ref.GetDisplaySnapshotPage()->pOlderSnapshotPage;
                            if (olderPage->pData[index] == ref.GetCleanData())
                            {
                                // unchanged since the finalize: the native data is the newest
                                ref.SetData_KeepDestroyedBit(entry->GetNative());
                            }

                            olderPage->pData[index]->Destroy();
                        }
                        page = page->pNext;
                    }

                    // the deleted nodes' native memory goes too
                    destroyNativeNodes(snapshot->DestroyedNodes);
                    delete snapshot;
                    pSnapshots[3] = 0;
                    FinalizedFrameId = SnapshotFrameIds[3];
                }
            }
        }
    }
}
}   // namespace f4m_1421419e0

// @f4 0x142141d20
namespace f4m_142141d20 {
namespace Scaleform {
template <class T>
class Ptr {
public:
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode() {
        T* previous = pPrev;
        previous->pNext = pNext;
        T* next = pNext;
        next->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(-1);
        pNext = reinterpret_cast<T*>(-1);
    }
};

struct RefCountImplCore {
    virtual ~RefCountImplCore();
    unsigned int RefCount;
};

template <class T, class Base>
class List {
public:
    T* GetFirst() { return Root.pNext; }
    T* GetEnd() { return static_cast<T*>(&Root); }

private:
    ListNode<Base> Root;
};

template <class T, class Accessor>
class List2 {
public:
    T* GetFirst() { return Root.pNext; }
    bool IsNull(const T* node) const { return node == reinterpret_cast<const T*>(this); }
    static T* GetNext(T* node) { return Accessor::GetNext(node); }

private:
    ListNode<T> Root;
};

namespace Render {
template <class T, unsigned int ItemsPerPage>
class PagedItemBuffer {
private:
    class Page;
    Page* pFirst;
    Page* pLast;
};

namespace ContextImpl {
class Context;
class EntryChange;
class Entry;

class Lock {
    CRITICAL_SECTION Section;

public:
    class Locker {
    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&pLock->Section); }
        ~Locker() { LeaveCriticalSection(&pLock->Section); }

    private:
        Lock* pLock;
    };
};

class ContextLock : RefCountImplCore {
public:
    Lock CaptureLock;
};

class Entry {
public:
    bool HasRTHandle() const { return (RefCount & 1) != 0; }
    void ClearRTHandleFlag() { RefCount &= ~size_t(1); }
    void SetRenderDataAsBAD() { pRenderData = reinterpret_cast<void*>(0xbad); }

    Entry* pPrev;
    Entry* pNext;

private:
    size_t RefCount;
    void* pRenderData;
};

struct EntryListAccessor {
    static Entry* GetNext(Entry* entry) { return entry->pNext; }
};

class RTHandle {
public:
    struct HandleData : RefCountImplCore, ListNode<HandleData> {
        virtual ~HandleData();
        Ptr<ContextLock> pLock;
        enum StateType { State_PreCapture, State_Valid, State_Dead } State;
        Entry* pEntry;
    };
};

class Snapshot {
public:
    unsigned char SnapshotPagesAndLinks[0x28];
    PagedItemBuffer<EntryChange, 63> Changes;
    EntryChange* pFreeChangeNodes;
    unsigned char PropagateEntrys[0x10];
    List2<Entry, EntryListAccessor> DestroyedNodes;
    unsigned char DestroyedNodeState[0x28];
    bool ForceUpdateImagesFlag;
};

class RenderNotify {
public:
    virtual ~RenderNotify();
    virtual void NewCapture(Context* context, bool hasChanges);
    virtual void ContextReleased(Context* context);
    virtual void ServiceQueues();
    virtual void EntryChanges(Context& context, PagedItemBuffer<EntryChange, 63>& changes, bool forceUpdateImages);
    virtual void EntryDestroy(Entry* entry);
};

class Context {
private:
    void nextCapture_NotifyChanges(Snapshot* displaySnapshot, RenderNotify* pnotify);
    void clearRTHandle(Entry* entry);

    unsigned char CaptureState[0x70];
    Ptr<ContextLock> pCaptureLock;
    unsigned char RenderState[0x40];
    List<RTHandle::HandleData, RTHandle::HandleData> RTHandleList;
};

inline void Context::clearRTHandle(Entry* entry) {
    for (RTHandle::HandleData* handle = RTHandleList.GetFirst(); handle != RTHandleList.GetEnd(); handle = handle->pNext) {
        if (handle->pEntry == entry) {
            handle->RemoveNode();
            handle->State = RTHandle::HandleData::State_Dead;
            handle->pEntry = nullptr;
            entry->ClearRTHandleFlag();
            break;
        }
    }
}

// src: PC_PDB_2019 0x142141d20
void Context::nextCapture_NotifyChanges(Snapshot* displaySnapshot, RenderNotify* pnotify) {
    if (!displaySnapshot)
        return;

    pnotify->EntryChanges(*this, displaySnapshot->Changes, displaySnapshot->ForceUpdateImagesFlag);
    Entry* entry = displaySnapshot->DestroyedNodes.GetFirst();
    displaySnapshot->ForceUpdateImagesFlag = false;
    List2<Entry, EntryListAccessor>& destroyedNodes = displaySnapshot->DestroyedNodes;
    if (!destroyedNodes.IsNull(entry)) {
        do {
            pnotify->EntryDestroy(entry);
            entry->SetRenderDataAsBAD();
            entry = destroyedNodes.GetNext(entry);
        } while (!destroyedNodes.IsNull(entry));

        Entry* handleEntry = displaySnapshot->DestroyedNodes.GetFirst();
        Lock::Locker locker(&pCaptureLock->CaptureLock);
        do {
            if (handleEntry->HasRTHandle())
                clearRTHandle(handleEntry);
            handleEntry = destroyedNodes.GetNext(handleEntry);
        } while (!destroyedNodes.IsNull(handleEntry));
    }
}
}
}
}
}   // namespace f4m_142141d20

// @f4 0x142141e60
namespace f4m_142141e60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x88];
    Object6* m88;
    uint8_t pad90[0x8];
    void* volatile m98;
    uint8_t pada0[0x38];
    Object2* md8;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

extern "C" void FUN_14203e000(void*);

void FUN_142141e60(Object* apArg1)
{
    if (apArg1->m88 != 0)
    {
        Object2* value = apArg1->md8;
        if (value != 0)
        {
            void* value2 = value->m20;
            void* value3 = &value->m18;
            if (value2 != value3)
            {
                Object3* cur = (Object3*)value2;
                Object5* value9;
                do
                {
                    value9 = (Object5*)cur->m10;
                    if (cur->m10 != 0)
                    {
                        void* value5 = &cur->m10->m50;
                        Object5* cur2 = (Object5*)value5;
                        __int64 cur3 = 0x48;
                        do
                        {
                            if ((unsigned __int64)cur2->m0 != 0xbad && cur2->m0 != 0)
                            {
                                apArg1->m88->vf6((uint8_t*)cur2 - 0x18);
                            }
                            cur2 = (Object5*)((uint8_t*)cur2 + 0x38);
                            cur3 = cur3 - 1;
                        } while ((cur3) != 0);
                        value9 = cur2;
                    }
                    cur = (Object3*)cur->m8;
                } while ((void*)cur != value3);
            }
            apArg1->m88->vf2(apArg1);
            if (apArg1->m98 != 0)
            {
                FUN_14203e000((void*)apArg1->m98);
                apArg1->m98 = 0;
            }
        }
    }
}
}   // namespace f4m_142141e60
