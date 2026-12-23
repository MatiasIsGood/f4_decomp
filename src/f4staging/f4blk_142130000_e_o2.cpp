// src/f4staging/f4blk_142130000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <new>

// @f4 0x14213e020
namespace f4m_14213e020 {
extern "C" char DAT_142ebb5e0[];
extern "C" char DAT_142d274a0[];   // ??_7RefCountImplCore@Scaleform@@6B@

void FUN_14211e2e0(void* lock, uint32_t mode);
void FUN_14210ec90(void* object);
void* FUN_14203f8d0();
void* FUN_14213e3e0(void* snapshot, void* context, void* heap);

struct Allocator_14213e020
{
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
    virtual void* unk50(uint32_t size, uint32_t flags) = 0;
};

extern Allocator_14213e020* DAT_146577eb0;

struct Context_14213e020
{
    void* pHeap;                        
    void* CreateThreadId;               
    void* unk10;                        
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
    void* unk38;                        
    uint8_t unk40[0x28];                
    void* unk68;                        
    void* pCaptureLock;                 
    void* captureFirst;                 
    void* captureLast;                  
    void* pRenderer;                    
    bool multiThreaded;                 
    bool nextCaptureCalledInFrame;      
    volatile bool captureCalled;        
    volatile bool diChangesRequired;    
    volatile bool shutdownRequested;    
    uint8_t unk95[3];                   
    void* pShutdownEvent;               
    uint8_t renderNode[8];              
    void* renderNodeSentinel;           
    void* renderNodeOwner;              
    void* rtFirst;                      
    void* rtLast;                       
    void* pSnapshots[4];                
    uint64_t snapshotFrameIds[4];       
    uint64_t finalizedFrameId;          
};

struct ContextLock_14213e020
{
    void* vtable;                       
    volatile uint32_t refCount;                  
    uint8_t unk0c[4];                   
    uint8_t lockStorage[0x28];          
    Context_14213e020* owner;           
};

static inline void InitSelfList_14213e020(void** field)
{
    field[0] = field;
    field[1] = field;
}

static inline void InitList_14213e020(void** field, size_t offset)
{
    void* node = field ? (void*)((char*)field - offset) : 0;
    field[0] = node;
    field[1] = node;
}

// src: PC_PDB_2019 0x14213e020
Context_14213e020* FUN_14213e020(Context_14213e020* context, Allocator_14213e020* heap)
{
    context->pHeap = heap;
    context->unk10 = context;
    context->unk18 = heap;
    InitSelfList_14213e020(&context->unk20);
    InitSelfList_14213e020(&context->unk30);
    context->unk68 = 0;
    context->pCaptureLock = 0;
    InitList_14213e020(&context->captureFirst, 8);
    context->pRenderer = 0;
    (&context->nextCaptureCalledInFrame)[0] = false;
    (&context->diChangesRequired)[0] = false;
    void** rtField = &context->rtFirst;
    (&context->shutdownRequested)[0] = false;
    context->pShutdownEvent = 0;
    context->renderNodeOwner = context;
    InitList_14213e020(rtField, 0x10);

    void* mem = DAT_146577eb0->unk50(0x40, 0);
    ContextLock_14213e020* lock;
    if (mem)
    {
        lock = (ContextLock_14213e020*)mem;
        (&lock->vtable)[0] = DAT_142d274a0;
        lock->refCount = 1;
        lock->vtable = DAT_142ebb5e0;
        FUN_14211e2e0(lock->lockStorage, 0);
        lock->owner = context;
    }
    else
        lock = 0;

    if (context->pCaptureLock)
        FUN_14210ec90(context->pCaptureLock);
    context->pCaptureLock = lock;
    context->CreateThreadId = FUN_14203f8d0();
    context->multiThreaded = false;

    void* snapshot = ((Allocator_14213e020*)context->pHeap)->unk50(0xa0, 0);
    context->pSnapshots[0] = snapshot ? FUN_14213e3e0(snapshot, context, context->pHeap) : 0;
    context->pSnapshots[3] = 0;
    context->pSnapshots[2] = 0;
    context->pSnapshots[1] = 0;
    context->finalizedFrameId = 0;
    void* firstSnapshot = context->pSnapshots[0];
    context->snapshotFrameIds[1] = 0;
    context->snapshotFrameIds[2] = 0;
    context->snapshotFrameIds[3] = 0;
    context->snapshotFrameIds[0] = 1;
    context->unk68 = firstSnapshot;
    context->captureCalled = false;
    return context;
}
}   // namespace f4m_14213e020

// @f4 0x14213e1c0
namespace f4m_14213e1c0 {
struct Object;
struct Base;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x27];
    void* m38;
};

struct Base
{
    void* volatile m0;
    int m8;
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ebb5e0[];
void FUN_14211e2e0(void*, int);

void* FUN_14213e1c0(Object* apArg1, void* apArg2)
{
    ((Base*)apArg1)->m0 = DAT_142d274a0;
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142ebb5e0;
    FUN_14211e2e0(&apArg1->m10, 0);
    apArg1->m38 = apArg2;
    return apArg1;
}
}   // namespace f4m_14213e1c0

// @f4 0x14213e250
namespace f4m_14213e250 {
// src: PC_PDB_2019 0x14213e250

extern "C" char DAT_142d274a0[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char DAT_142ebb5f0[]; // ??_7HandleData... vftable
extern "C" void FUN_14210ebf0(void*);

namespace Scaleform {
namespace Render {
namespace ContextImpl {

class ContextLock;
class Entry;

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() {}
    inline Ptr& operator=(const Ptr<T>& src) throw() {
        if (src.pObject)
            FUN_14210ebf0(src.pObject);
        pObject = src.pObject;
        return *this;
    }
};

class Context {
public:
    char pad[112];
    Ptr<ContextLock> pCaptureLock; // offset 112 = 0x70
};

struct RTHandle {
    enum HandleState {
        Handle_None = 0
    };

    struct HandleData {
        void* vptr;
        volatile int RefCount;
        int padC;
        void* pPrev;
        void* pNext;
        Ptr<ContextLock> pContextLock; // offset 32 = 0x20
        HandleState State;             // offset 40 = 0x28
        int pad2C;
        Entry* pEntry;                 // offset 48 = 0x30

        HandleData(Entry* entry, Context* context) throw();
    };
};

RTHandle::HandleData::HandleData(Entry* entry, Context* context) throw()
{
    this->vptr = DAT_142d274a0;
    this->RefCount = 1;
    this->vptr = DAT_142ebb5f0;

    this->pContextLock = context->pCaptureLock;
    this->pEntry = entry;
    this->State = Handle_None;
}

} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213e250

// @f4 0x14213e3e0
namespace f4m_14213e3e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
    uint8_t pad51[0x37];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    unsigned char m90; // +0x90
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    Object8* m0; // +0x0
    void* m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object7* vf10(int, int);
};

struct Object7
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    __int64 m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

struct Object8
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


Object* FUN_14213e3e0(Object* apArg1, void* apArg2, Object6* apArg3)
{
    apArg1->m10 = apArg2;
    Object2* sub = (Object2*)&apArg1->m18;
    sub->m0 = &apArg1->m18;
    sub->m8 = sub;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    Object3* sub2 = (Object3*)&apArg1->m40;
    sub2->m0 = &apArg1->m40;
    sub2->m8 = sub2;
    Object4* sub3 = (Object4*)&apArg1->m50;
    sub3->m0 = &apArg1->m50;
    sub3->m8 = sub3;
    apArg1->m88 = 0;
    Object5* sub4 = (Object5*)&apArg1->m90;
    sub4->m0 = (Object8*)&apArg1->m90;
    sub4->m8 = sub4;
    Object7* result = (Object7*)(apArg3->vf10(0 + 0x38, 0));
    Object7* value6;
    if (result != 0)
    {
        result->m10 = apArg3;
        result->m18 = 0x2000;
        result->m20 = 0;
        result->m28 = 0;
        result->m30 = 0;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    value6->m0 = sub4->m0;
    value6->m8 = sub4;
    sub4->m0->m8 = value6;
    sub4->m0 = (Object8*)value6;
    return apArg1;
}
}   // namespace f4m_14213e3e0

// @f4 0x14213e4d0
namespace f4m_14213e4d0 {
// src: PC_PDB_2019 0x14213e4d0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and template names, layouts of the stand-in types below)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, nested Entry and EntryChange with its pNode member and layout)
        class ContextImpl
        {
        public:
            class Entry;

            class EntryChange
            {
            public:
                Entry* pNode;
                unsigned char unknown008[8];   // a union of the change bits and the next free node, not read here
            };
        };

        // src: PDB 1.10.155 (class template, struct Page with its members, pPages, pLast, freePages, the destructor):
        // items are allocated page by page and every page is freed when the buffer goes
        template <class T, int PerPage>
        class PagedItemBuffer
        {
        public:
            struct Page
            {
                Page* pNext;
                unsigned int Count;
                T Items[PerPage];
            };

            ~PagedItemBuffer();

        private:
            void freePages(bool keepLast)
            {
                Page* page = pPages;
                Page* previous = 0;

                while (page)
                {
                    for (unsigned int i = 0; i < page->Count; i++)
                        page->Items[i].~T();
                    if (previous)
                        Memory::Free(previous);
                    previous = page;
                    page = page->pNext;
                }

                if (previous)
                {
                    if (keepLast)
                    {
                        previous->Count = 0;
                    }
                    else
                    {
                        Memory::Free(previous);
                        previous = 0;
                    }
                }

                pLast = pPages = previous;
            }

            Page* pPages;
            Page* pLast;
        };

        template <>
        PagedItemBuffer<ContextImpl::EntryChange, 63>::~PagedItemBuffer()
        {
            freePages(false);
        }
    }
}
}   // namespace f4m_14213e4d0

// @f4 0x14213e6f0
namespace f4m_14213e6f0 {
extern uint8_t DAT_142ebb630[];
extern void FUN_142140b20(uint64_t, uint64_t);

void FUN_14213e6f0(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebb630);
  if (argument1[3] == 0) {
    return;
  }
  FUN_142140b20((uint64_t)(argument1[3]), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_14213e6f0

// @f4 0x14213e710
namespace f4m_14213e710 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_14210ead0(void*);
void FUN_14211e360(void*);

void FUN_14213e710(Object* apArg1)
{
    FUN_14211e360(&apArg1->m10);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14213e710

// @f4 0x14213e730
namespace f4m_14213e730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eafc40[];

void* FUN_14213e730(Object* apArg1)
{
    apArg1->m0 = DAT_142eafc40;
    return DAT_142eafc40;
}
}   // namespace f4m_14213e730

// @f4 0x14213e740
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14213e740 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::ContextImpl::RTHandle::HandleData vftable (unnamed in the symbol map)
extern const void* const DAT_142ebb5f0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock)
            {
                pLock = plock;
                pLock->DoLock();
            }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(UPInt)-1;
            pNext = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;

            class ContextLock : public RefCountVImpl
            {
            public:
                Lock LockObject;
                Context* pContext;
            };

            // stand-in: only the flags word is reached here
            class Entry
            {
            public:
                void ClearHasRTHandle() { Flags &= ~(UPInt)1; }

                void* unk00[2];
                UPInt Flags;
            };

            class RTHandle
            {
            public:
                enum HandleState
                {
                    State_Valid
                };

                // stand-in for RefCountBase<HandleData,69>: its destructor is out of line and unnamed
                class SF_NOVTABLE HandleDataBase
                {
                public:
                    virtual ~HandleDataBase() {}

                    int RefCount;
                };

                class SF_NOVTABLE HandleData : public HandleDataBase, public ListNode<HandleData>
                {
                public:
                    virtual ~HandleData();

                    ContextLock* pContextLock;
                    HandleState State;
                    Entry* pEntry;
                };
            };
        }
    }
}

// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void FUN_14210ead0(void* pthis);

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            // src: PC_PDB_2019 0x14213e740
            RTHandle::HandleData::~HandleData()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ebb5f0;
                {
                    Lock::Locker lock(&pContextLock->LockObject);
                    if (pContextLock->pContext && pEntry)
                    {
                        pEntry->ClearHasRTHandle();
                        RemoveNode();
                    }
                }
                if (pContextLock)
                    pContextLock->Release();
                FUN_14210ead0(this);
            }
        }
    }
}
}   // namespace f4m_14213e740
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14213e7f0
namespace f4m_14213e7f0 {
struct Holder_14213e7f0 {
    void* ptr;
};

void FUN_14210ec90(void* ptr);

void FUN_14213e7f0(Holder_14213e7f0* holder)
{
    void* ptr = holder->ptr;
    if (ptr != 0)
        FUN_14210ec90(ptr);
}
}   // namespace f4m_14213e7f0

// @f4 0x14213e800
namespace f4m_14213e800 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142ebb5f8[];
void FUN_14210ead0(void*);
void FUN_142140a80(Object*);

void FUN_14213e800(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb5f8;
    FUN_142140a80(apArg1);
    FUN_14210ead0(&apArg1->m20);
}
}   // namespace f4m_14213e800

// @f4 0x14213e840
namespace f4m_14213e840 {
struct Object_142138f80;

struct ListNodeBase_14213e840
{
    ListNodeBase_14213e840* unk00; 
    ListNodeBase_14213e840* unk08; 
};

struct Disposer_14213e840
{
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
    virtual void unk60(void* value) = 0;
};

extern Object_142138f80* DAT_146577eb0;

struct Element_14213e840
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
};

struct FirstNode_14213e840
{
    FirstNode_14213e840* unk00; 
    FirstNode_14213e840* unk08; 
    Disposer_14213e840* unk10;  
    uint64_t unk18;             
    Element_14213e840* unk20;   
    uint64_t unk28;             
    uint64_t unk30;             
};

struct SecondNode_14213e840
{
    SecondNode_14213e840* unk00; 
    SecondNode_14213e840* unk08; 
    uint64_t unk10;              
    SecondNode_14213e840* unk18; 
    SecondNode_14213e840* unk20; 
};

struct Owner_14213e840
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    void* unk20;    
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    void* unk98;    
};

template <class Node>
static inline void Unlink_14213e840(Node* node)
{
    Node* previous = node->unk00;
    Node* following = node->unk08;
    previous->unk08 = following;
    node->unk08->unk00 = node->unk00;
}

void FUN_14213e4d0(uint64_t* state);

void FUN_14213e840(Owner_14213e840* object)
{
    {
        ListNodeBase_14213e840* head = reinterpret_cast<ListNodeBase_14213e840*>(&object->unk90);
        if (head->unk08 != head)
        {
            uint64_t zero = 0;
            do
            {
                FirstNode_14213e840* node = reinterpret_cast<FirstNode_14213e840*>(object->unk98);
                Unlink_14213e840(node);
                node->unk00 = reinterpret_cast<FirstNode_14213e840*>(static_cast<uintptr_t>(-1));
                node->unk08 = reinterpret_cast<FirstNode_14213e840*>(static_cast<uintptr_t>(-1));

                uint64_t count = (&node->unk30)[0];
                if (count != zero)
                {
                    void** slots = reinterpret_cast<void**>(node->unk20);
                    Element_14213e840* element = reinterpret_cast<Element_14213e840*>(slots + (count * 3 - 3));
                    do
                    {
                        --node->unk30;
                        void* value = element->unk00;
                        if (value)
                            static_cast<Disposer_14213e840*>(node->unk10)->unk60(value);
                        --element;
                    } while (node->unk30 != zero);

                    Disposer_14213e840* disposer = static_cast<Disposer_14213e840*>(node->unk10);
                    --node->unk30;
                    disposer->unk60(node->unk20);
                }

                node->unk28 = zero;
                node->unk20 = reinterpret_cast<Element_14213e840*>(static_cast<uintptr_t>(zero));
                node->unk30 = zero;
                (*reinterpret_cast<Disposer_14213e840**>(&DAT_146577eb0))->unk60(node);
            } while (head->unk08 != head);
        }
    }

    {
        ListNodeBase_14213e840* head = reinterpret_cast<ListNodeBase_14213e840*>(&object->unk18);
        if (head->unk08 != head)
        {
            do
            {
                SecondNode_14213e840* node = reinterpret_cast<SecondNode_14213e840*>(object->unk20);
                Unlink_14213e840(node);
                SecondNode_14213e840* nextLink = node->unk20;
                node->unk00 = reinterpret_cast<SecondNode_14213e840*>(static_cast<uintptr_t>(-1));
                node->unk08 = reinterpret_cast<SecondNode_14213e840*>(static_cast<uintptr_t>(-1));
                if (nextLink)
                    nextLink->unk18 = node->unk18;
                if (node->unk18)
                    node->unk18->unk20 = node->unk20;
                (*reinterpret_cast<Disposer_14213e840**>(&DAT_146577eb0))->unk60(node);
            } while (head->unk08 != head);
        }
    }

    return FUN_14213e4d0(&object->unk28);
}
}   // namespace f4m_14213e840

// @f4 0x14213ea20
namespace f4m_14213ea20 {
// src: PC_PDB_2019 0x14213ea20
namespace Scaleform
{
	class Unnamed_14213ea20;
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_14213ea20>;
}
}   // namespace f4m_14213ea20

// @f4 0x14213ea60
namespace f4m_14213ea60 {
// src: PC_PDB_2019 0x14213ea60
namespace Scaleform
{
	class Unnamed_14213ea60;
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_14213ea60>;
}
}   // namespace f4m_14213ea60

// @f4 0x14213eac0
namespace f4m_14213eac0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_14213eac0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213eac0

// @f4 0x14213eb00
namespace f4m_14213eb00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_14213eb00(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213eb00

// @f4 0x14213eb40
namespace f4m_14213eb40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_14213eb40(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213eb40

// @f4 0x14213eb80
namespace f4m_14213eb80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142ebb630[];
void FUN_140003110(void*);
void FUN_142140b20(void*, void*);

void* FUN_14213eb80(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb630;
    if (apArg1->m18 != 0)
    {
        FUN_142140b20(apArg1->m18, apArg1);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213eb80

// @f4 0x14213ebd0
namespace f4m_14213ebd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14210ead0(void*);
void FUN_14211e360(void*, int);

void* FUN_14213ebd0(Object* apArg1, int apArg2)
{
    FUN_14211e360(&apArg1->m10, apArg2);
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213ebd0

// @f4 0x14213ec20
namespace f4m_14213ec20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14213e740(void*, int);

void* FUN_14213ec20(void* apArg1, int apArg2)
{
    FUN_14213e740(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213ec20

// @f4 0x14213ec60
namespace f4m_14213ec60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_14213f3f0(void*, int);

void* FUN_14213ec60(Object* apArg1, int apArg2)
{
    FUN_14213f3f0(&apArg1->m10, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213ec60

// @f4 0x14213eca0
namespace f4m_14213eca0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142ebb5f8[];
void FUN_140003110(void*);
void FUN_14210ead0(void*);
void FUN_142140a80(Object*, int);

void* FUN_14213eca0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb5f8;
    FUN_142140a80(apArg1, apArg2);
    FUN_14210ead0(&apArg1->m20);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213eca0

// @f4 0x14213ecf0
namespace f4m_14213ecf0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14213e840(void*, int);

void* FUN_14213ecf0(void* apArg1, int apArg2)
{
    FUN_14213e840(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14213ecf0

// @f4 0x14213ed30
namespace f4m_14213ed30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Context::AddCaptureNotify
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.h, Context / ContextCaptureNotify / getLock
// src: PC_PDB_2019 0x14213ed30

namespace Scaleform {

extern void (*DAT_142c17538)(void*);
extern void (*DAT_142c17530)(void*);

class Lock
{
public:
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* p) : pLock(p) { DAT_142c17538(p); }
        ~Locker() { DAT_142c17530(pLock); }
    };
};


template<class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

template<class T>
class List
{
public:
    ListNode<T> Root;
    void PushBack(T* p)
    {
        p->pPrev          = Root.pPrev;
        p->pNext          = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev        = p;
    }
};

namespace Render { namespace ContextImpl {

class ContextCaptureNotify;
class Context;

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator -> () const { return pObject; }
};

class ContextLock
{
public:
    int RefCount;
    void* pad;
    Lock LockObject;
    Context* pContext;
    void Release();
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
public:
    virtual ~ContextCaptureNotify() {}
    Context* pOwnedContext;
};

class Context
{
public:
    void* pHeap;
    void* CreateThreadId;
    char Table[96];
    Ptr<ContextLock> pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;

    Lock* getLock() const { return &pCaptureLock->LockObject; }
    void AddCaptureNotify(ContextCaptureNotify* notify);
};

void Context::AddCaptureNotify(ContextCaptureNotify* notify)
{
    Lock::Locker scopeLock(getLock());
    notify->pOwnedContext = this;
    CaptureNotifyList.PushBack(notify);
}

} } // Render::ContextImpl

} // Scaleform
}   // namespace f4m_14213ed30

// @f4 0x14213ed90
namespace f4m_14213ed90 {
// src: PC_PDB_2019 0x14213ed90
namespace Scaleform { namespace Render {

template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    T* AddItem()
    {
        ensureCountAvailable(1);
        Page* page = pLast;
        return &page->Items[page->Count++];
    }
private:
    void ensureCountAvailable(unsigned int count);
public:
    Page* pPages;
    Page* pLast;
};

namespace ContextImpl {
class Entry;

class EntryChange
{
public:
    Entry* pNode;
    union
    {
        unsigned int ChangeBits;
        EntryChange* pNextFreeNode;
    };
};

class Snapshot
{
public:
    EntryChange* AddChangeItem(Entry* pentry, unsigned int changeBits);
    char pad[0x28];
    PagedItemBuffer<EntryChange, 63> Changes; // 0x28
    EntryChange* pFreeChangeNodes;            // 0x38
};

EntryChange* Snapshot::AddChangeItem(Entry* pentry, unsigned int changeBits)
{
    EntryChange* e;
    if (pFreeChangeNodes)
    {
        e = pFreeChangeNodes;
        pFreeChangeNodes = e->pNextFreeNode;
    }
    else
    {
        e = Changes.AddItem();
    }
    e->pNode = pentry;
    e->ChangeBits = changeBits;
    return e;
}
}

} }
}   // namespace f4m_14213ed90

// @f4 0x14213ee00
namespace f4m_14213ee00 {
struct ListNode_14213ee00
{
    ListNode_14213ee00* next;      
    ListNode_14213ee00* prev;      
    uint8_t unk10[0x28];           
};

struct Object_14213ee00
{
    ListNode_14213ee00 nodes[73];  
};

void FUN_14213ee00(Object_14213ee00* object, ListNode_14213ee00* head)
{
    for (uint32_t group = 0; group < 12; ++group)
    {
        for (uint32_t index = 0; index < 6; ++index)
        {
            ListNode_14213ee00* node = &object->nodes[group * 6 + index + 1];
            node->next = head->next;
            node->prev = head;
            head->next->prev = node;
            head->next = node;
        }
    }
}
}   // namespace f4m_14213ee00

// @f4 0x14213eeb0
namespace f4m_14213eeb0 {
namespace Scaleform { namespace Render
{
    namespace ContextImpl
    {
        class Entry;

        class EntryChange
        {
        public:
            Entry* pNode;
            union
            {
                unsigned     ChangeBits;
                EntryChange* pNextFreeNode;
            };
        };
    }

    template<class T, int PageSize>
    class PagedItemBuffer
    {
    public:
        struct Page
        {
            Page*    pNext;
            unsigned Count;
            T        Items[PageSize];
        };

        // src: PC_PDB_2019 0x14213eeb0
        T* AddItem()
        {
            ensureCountAvailable(1);
            return &pLast->Items[pLast->Count++];
        }

    private:
        void ensureCountAvailable(unsigned count);

        Page* pPages;
        Page* pLast;
    };

    template ContextImpl::EntryChange* PagedItemBuffer<ContextImpl::EntryChange, 63>::AddItem();
} }
}   // namespace f4m_14213eeb0

// @f4 0x14213ef00
namespace f4m_14213ef00 {
struct Object_14213ef00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void* unk48(uint32_t size, uint32_t align, uint32_t flags);
};

struct Node_14213ef00 {
    uint64_t unk00;
    uint64_t unk08;
    void* owner;
    uint64_t unk18;
    uint64_t unk20;
};

Node_14213ef00* FUN_14213ef00(Object_14213ef00* allocator, void* owner)
{
    Node_14213ef00* node = (Node_14213ef00*)allocator->unk48(0x268, 0x10, 0);
    if (node == 0)
        return 0;

    node->owner = owner;
    node->unk00 = 0;
    node->unk08 = 0;
    node->unk18 = 0;
    node->unk20 = 0;
    return node;
}
}   // namespace f4m_14213ef00

// @f4 0x14213ef50
namespace f4m_14213ef50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14213ef50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
    inline static void SetPrev(ValueType* self, ValueType* what)  { Accessor::SetPrev(self, what);  }
    inline static void SetNext(ValueType* self, ValueType* what)  { Accessor::SetNext(self, what);  }
    inline static const ValueType* GetNext(const ValueType* self) { return Accessor::GetNext(self); }
    inline static       ValueType* GetPrev(ValueType* self)       { return Accessor::GetPrev(self); }
    inline static       ValueType* GetNext(ValueType* self)       { return Accessor::GetNext(self); }
          ValueType* GetFirst()       { return GetNext(&Root); }
    bool IsEmpty()                   const { return GetNext(&Root) == &Root; }
    static void Remove(ValueType* p)
    {
        SetNext(GetPrev(p), GetNext(p));
        SetPrev(GetNext(p), GetPrev(p));
    }
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
struct EntryListAccessor
{
    static void SetPrev(Entry* self, Entry* what)  { self->pPrev = what; }
    static void SetNext(Entry* self, Entry* what)  { self->pNext = what; }
    static const Entry* GetNext(const Entry* self) { return self->pNext; }
    static       Entry* GetPrev(Entry* self)       { return self->pPrev; }
    static       Entry* GetNext(Entry* self)       { return self->pNext; }
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryPage*       GetEntryPage() const       { return pPage; }
    inline EntryData*&      GetDataRef() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    bool            AllocEntryPage();
public:
    Entry*  AllocEntry(EntryData* pdata);
};
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
}}}
namespace Scaleform { namespace Render { namespace ContextImpl {
EntryData*& EntryRef::GetDataRef() const
{
    return pPage->pSnapshotPage->pData[Index];
}
Entry* EntryTable::AllocEntry(EntryData* pdata)
{
    if (FreeNodes.IsEmpty() && !AllocEntryPage())
        return 0;
    Entry* p = FreeNodes.GetFirst();
    FreeNodes.Remove(p);
    EntryRef eref(p);
    eref.GetEntryPage()->UseCount++;
    eref.GetDataRef() = pdata;
    return p;
}
}}}
}   // namespace f4m_14213ef50

// @f4 0x14213eff0
namespace f4m_14213eff0 {
namespace Scaleform
{
    typedef size_t UPInt;
    struct AllocInfo;

    // src: Scaleform SDK (Kernel/SF_MemoryHeap.h); overloads sit reversed in the vtable
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(UPInt arena, void* sysAlloc);
        virtual void DestroyArena(UPInt arena);
        virtual bool ArenaIsEmpty(UPInt arena);
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
        virtual void SetLimitHandler(void* handler);
        virtual void SetLimit(UPInt newLimit);
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

            // src: Scaleform SDK (Kernel/SF_List.h)
            template <class T, class B = T>
            struct ListNode
            {
                ListNode() : pPrev(0), pNext(0) {}
                T* pPrev;
                T* pNext;
            };

            template <class T, class B = T>
            class List
            {
            public:
                void PushBack(T* p)
                {
                    p->pPrev = Root.pPrev;
                    p->pNext = (T*)&Root;
                    Root.pPrev->pNext = p;
                    Root.pPrev = p;
                }
                ListNode<B> Root;
            };

            template <class T, class Accessor>
            class List2
            {
            public:
                T* pFirst;
            };

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;
            class Snapshot;
            class Entry;
            class EntryPage;
            struct EntryListAccessor;

            // src: Scaleform SDK (Render/Render_Context.h)
            class SnapshotPage : public ListNode<SnapshotPage>
            {
            public:
                SnapshotPage(EntryPage* entryPage)
                    : pEntryPage(entryPage), pSnapshot(0), pPrevSnapshotPage(0)
                {
                }


                EntryPage* pEntryPage;           // 10
                Snapshot* pSnapshot;             // 18
                SnapshotPage* pPrevSnapshotPage; // 20
                char Data[0x268 - 0x28];         // 28 entry snapshot data
            };

            class EntryPageBase : public ListNode<EntryPageBase>
            {
            };

            class EntryPage : public EntryPageBase
            {
            public:
                enum { PageSize = 0x1000 - 8 };

                void AddEntriesToList(List2<Entry, EntryListAccessor>* list);

                unsigned UseCount;           // 10
                Snapshot* pSnapshot;         // 18
                SnapshotPage* pSnapshotPage; // 20
                Entry* pFreeEntries;         // 28
            };

            // src: PC_PDB_2019 (Scaleform::Render::ContextImpl::EntryTable)
            class EntryTable
            {
            public:
                bool AllocEntryPage();

                Context* pContext;                                  // 00
                MemoryHeap* pHeap;                                  // 08
                List<EntryPage, EntryPageBase> EntryPages;          // 10
                List2<Entry, EntryListAccessor> FreeNodes;          // 20
                char FreeNodesData[0x58 - 0x28];
                Snapshot* pActiveSnapshot;                          // 58
            };
        }
    }
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render { namespace ContextImpl {

// src: PC_PDB_2019 0x14213eff0
bool EntryTable::AllocEntryPage()
{
    EntryPage* page = (EntryPage*)pHeap->Alloc(EntryPage::PageSize, 0x1000);
    if (!page)
        return false;
    memset(page, 0, EntryPage::PageSize);

    void* mem = pHeap->Alloc(sizeof(SnapshotPage), 16);
    page->pSnapshotPage = !mem ? 0 : new(mem) SnapshotPage(page);
    if (!page->pSnapshotPage)
    {
        DAT_146577eb0->Free(page);
        return false;
    }
    page->pFreeEntries = 0;
    page->pSnapshot = pActiveSnapshot;
    page->UseCount = 0;
    page->AddEntriesToList(&FreeNodes);
    EntryPages.PushBack(page);
    return true;
}

}}}
}   // namespace f4m_14213eff0
