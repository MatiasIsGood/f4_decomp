// src/f4staging/f4blk_1423f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1423f4070
namespace f4m_1423f4070 {
struct Source_1423f4070 {
    uint64_t value;               
};

struct Block_1423f4070 {
    uint8_t unk00[0x90];          
    void* unk90;                  
};

struct BlockTable_1423f4070 {
    uint8_t unk00[0x28];          
    Block_1423f4070* blocks[1];   
};

struct PageHeader_1423f4070 {
    uint8_t unk00[0x20];          
    BlockTable_1423f4070* table;  
};

struct Object_1423f4070 {
    uint8_t unk00[0x28];          
    uint64_t unk28;               
};

struct Result_1423f4070 {
    uint8_t unk00[0xa0];          
    uint8_t unkA0;                
};

void* FUN_142124f30(Source_1423f4070* source);
void FUN_14228db60(void* target, uint8_t* data, void* value);
Result_1423f4070* FUN_142141880(Object_1423f4070* object, uint32_t flags);
Result_1423f4070* FUN_142141140(Object_1423f4070* object);

Result_1423f4070* FUN_1423f4070(Object_1423f4070* object, Source_1423f4070* source)
{
    PageHeader_1423f4070* page = (PageHeader_1423f4070*)((uintptr_t)object & ~(uintptr_t)0xfff);
    uint32_t index = (uint32_t)(((char*)object - (char*)page - 0x38) / 0x38);
    void* allocator = page->table->blocks[index]->unk90;

    if (allocator != 0) {
        uint8_t* aligned = (uint8_t*)(source->value & ~(uint64_t)3);
        void* extra = FUN_142124f30(source);
        FUN_14228db60(allocator, aligned + 0xc, extra);
    }

    Result_1423f4070* result = FUN_142141880(object, 0x400);
    result->unkA0 |= 1;
    if (object->unk28 == 0)
        return FUN_142141140(object);
    return result;
}
}   // namespace f4m_1423f4070

// @f4 0x1423f4130
namespace f4m_1423f4130 {
// src: PC_PDB_2019 0x1423f4130
// void Scaleform::Render::TreeText::SetText(char const* putf8Str, unsigned __int64 lengthInBytes)
// (Scaleform/Render/Render_TreeText.cpp): hands the text to the node's document view, then marks the text layout
// as changed and queues the node for propagation.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        namespace Text
        {
            class DocView;
        }
    }
}

// src: PC_PDB_2019 (Scaleform::Render::Text::DocView::SetText; not bound in the symbol map yet)
void FUN_14228db60(Scaleform::Render::Text::DocView* apView, const char* putf8Str, Scaleform::UPInt lengthInBytes);

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::DocView)
            class DocView
            {
            public:
                void SetText(const char* putf8Str, UPInt lengthInBytes) { FUN_14228db60(this, putf8Str, lengthInBytes); }
            };
        }

        namespace ContextImpl
        {
            // src: Scaleform SDK (ContextImpl::EntryData, reduced)
            class EntryData
            {
            };

            // src: Scaleform SDK (ContextImpl::SnapshotPage, reduced: the entries' data pointers of the snapshot)
            struct SnapshotPage
            {
                char unk00[0x28];
                EntryData* pData[1];    // 28
            };

            class Entry;

            // src: Scaleform SDK (ContextImpl::EntryPage, reduced: 4 KB aligned page of 0x38-byte entries)
            struct EntryPage
            {
                enum { PageSize = 0x1000 };

                char unk00[0x20];
                SnapshotPage* pSnapshotPage;    // 20
                char unk28[0x38 - 0x28];
            };

            // src: Scaleform SDK (ContextImpl::Entry, reduced)
            class Entry
            {
            public:
                EntryPage* GetEntryPage() const
                {
                    return (EntryPage*)((UPInt)this & ~(UPInt)(EntryPage::PageSize - 1));
                }
                unsigned GetEntryIndex() const
                {
                    return (unsigned)(this - (const Entry*)(GetEntryPage() + 1));
                }
                const EntryData* GetDisplayDataBase() const
                {
                    return GetEntryPage()->pSnapshotPage->pData[GetEntryIndex()];
                }

            protected:
                EntryData* getWritableData(unsigned changeBits);
                void addToPropagateImpl();

                void AddToPropagate()
                {
                    if (!pPropagateNext)
                        addToPropagateImpl();
                }

                char unk00[0x28];
                Entry* pPropagateNext;      // 28
                char unk30[0x38 - 0x30];
            };
        }

        // src: Scaleform SDK (Render::Change_TextLayout)
        enum { Change_TextLayout = 0x400 };

        // src: PC_PDB_2019 (Scaleform::Render::TreeNode)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PC_PDB_2019 (Scaleform::Render::TreeText)
        class TreeText : public TreeNode
        {
        public:
            // src: Scaleform SDK (TreeText::NodeData, reduced)
            struct NodeData : public ContextImpl::EntryData
            {
                enum { Flag_LayoutChanged = 1 };

                char unk00[0x90];
                Text::DocView* pDocView;    // 90
                char unk98[0xa0 - 0x98];
                unsigned char LayoutFlags;  // a0
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
            NodeData* GetWritableData(unsigned changeBits) { return (NodeData*)getWritableData(changeBits); }

            void NotifyLayoutChanged()
            {
                NodeData* pdata = GetWritableData(Change_TextLayout);
                pdata->LayoutFlags |= NodeData::Flag_LayoutChanged;
                AddToPropagate();
            }

            void SetText(const char* putf8Str, UPInt lengthInBytes);
        };

        void TreeText::SetText(const char* putf8Str, UPInt lengthInBytes)
        {
            const NodeData* pdata = GetDisplayData();
            if (pdata->pDocView)
                pdata->pDocView->SetText(putf8Str, lengthInBytes);
            NotifyLayoutChanged();
        }
    }
}
}   // namespace f4m_1423f4130

// @f4 0x1423f41c0
namespace f4m_1423f41c0 {
struct Target_1423f41c0
{
    char pad00[0xa0];
    uint8_t flags;                      // 0xa0
};

struct Slot_1423f41c0
{
    char pad00[0x90];
    void* handler;                      // 0x90
};

struct Owner_1423f41c0
{
    char pad00[0x28];
    Slot_1423f41c0* slots[1];           // 0x28
};

struct PageHeader_1423f41c0
{
    char pad00[0x20];
    Owner_1423f41c0* owner;             // 0x20
};

class Object_1423f41c0
{
public:
    void FUN_1423f41c0(void* arg, void* arg2);

    char pad00[0x28];
    void* field28;                      // 0x28
    char pad30[8];
};

void FUN_14228db90(void* handler, void* arg, void* arg2);
Target_1423f41c0* FUN_142141880(Object_1423f41c0* self, uint32_t value);
void FUN_142141140(Object_1423f41c0* self);

void Object_1423f41c0::FUN_1423f41c0(void* arg, void* arg2)
{
    PageHeader_1423f41c0* page = (PageHeader_1423f41c0*)((uintptr_t)this & ~(uintptr_t)0xfff);
    int64_t offset = (char*)this - (char*)page - 0x38;
    uint32_t index = (uint32_t)(offset / 0x38);
    void* handler = page->owner->slots[index]->handler;
    if (handler)
        FUN_14228db90(handler, arg, arg2);
    FUN_142141880(this, 0x400)->flags |= 1;
    if (!field28)
        FUN_142141140(this);
}
}   // namespace f4m_1423f41c0

// @f4 0x1423f43a0
namespace f4m_1423f43a0 {
// src: PC_PDB_2019 0x1423f43a0
namespace Scaleform { namespace Render {
struct TextDocument {
    char layoutState[0x149];
    unsigned char format;
    unsigned char state;
    unsigned char dirty;
};
namespace ContextImpl {
class EntryData {
public:
    char renderState[0x90];
    TextDocument* document;
    char layout[8];
    unsigned char flags;
};
struct DataPage { char header[0x28]; EntryData* entries[72]; };
class Entry {
    char nodeState[0x28];
protected:
    Entry* propagate;
    uintptr_t references;
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
};
struct EntryPage {
    char listState[0x20];
    DataPage* data;
    char pageState[16];
    Entry entries[72];
};
}
class TreeText : public ContextImpl::Entry {
public:
    enum VAlignment { Top, Center, Bottom };
    void SetVAlignment(VAlignment alignment);
};
void TreeText::SetVAlignment(VAlignment alignment) {
    using namespace ContextImpl;
    EntryPage* page = reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    unsigned index = static_cast<unsigned>(static_cast<Entry*>(this) - page->entries);
    TextDocument* doc = page->data->entries[index]->document;
    if (doc) {
        unsigned value;
        switch (alignment) {
        case Center: value = 3; break;
        case Bottom: value = 2; break;
        default: value = 1; break;
        }
        doc->format &= ~12;
        doc->format |= (value & 3) << 2;
        doc->dirty |= 1;
    }
    getWritableData(0x400)->flags |= 1;
    if (!propagate) addToPropagateImpl();
}
} }
}   // namespace f4m_1423f43a0

// @f4 0x1423f4460
namespace f4m_1423f4460 {
// src: PDB 1.10.155

namespace Scaleform {
namespace Render {

namespace ContextImpl {

class EntryData
{
public:
    unsigned char reserved[0xa0];
    unsigned char flags;
};

struct Entry
{
protected:
    EntryData* getWritableData(unsigned int mask);
    void addToPropagateImpl();
};

} // namespace ContextImpl

namespace Text {

struct DocView
{
    void SetWordWrap();
    void ClearWordWrap();
};

} // namespace Text

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* docView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText : ContextImpl::Entry
{
    unsigned char reserved[0x28];
    void* propagationLink;

public:
    void SetWordWrap(bool set);
};

void TreeText::SetWordWrap(bool set)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    NodeRecord* record = page->table->records[index];
    Text::DocView* docView = record->docView;

    if (docView)
    {
        if (set)
            docView->SetWordWrap();
        else
            docView->ClearWordWrap();
    }

    ContextImpl::EntryData* data = getWritableData(0x400);
    data->flags |= 1;

    if (!propagationLink)
        addToPropagateImpl();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f4460

// @f4 0x1423f4500
namespace f4m_1423f4500 {
extern "C" void* FUN_142270a70(void* self, void* out);
extern "C" void FUN_14227ffa0(void* self, void* in);
extern "C" void FUN_14226e9b0(void* self);

struct Cls_1423f4500 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void FUN_1423f4500(void* self, Cls_1423f4500* arg)
{
    uint8_t buf[0x30];
    void* p = arg->ptr10;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x30);
    void* r = FUN_142270a70(q, buf);
    FUN_14227ffa0(arg->ptr10, r);
    FUN_14226e9b0(buf);
}
}   // namespace f4m_1423f4500

// @f4 0x1423f4540
namespace f4m_1423f4540 {
extern "C" void* FUN_142270d30(void* self, void* out);
extern "C" void FUN_142280090(void* self, void* in);
extern "C" void FUN_14226ea00(void* self);

struct Cls_1423f4540 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void FUN_1423f4540(void* self, Cls_1423f4540* arg)
{
    uint8_t buf[0x50];
    void* p = arg->ptr10;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x38);
    void* r = FUN_142270d30(q, buf);
    FUN_142280090(arg->ptr10, r);
    FUN_14226ea00(buf);
}
}   // namespace f4m_1423f4540

// @f4 0x1423f46c0
namespace f4m_1423f46c0 {
struct FUN_1423f46c0_Object {
    void* vtable;
};

extern "C" void FUN_1423f46c0_Release(FUN_1423f46c0_Object* obj);

extern "C" FUN_1423f46c0_Object** FUN_1423f46c0(FUN_1423f46c0_Object** out, FUN_1423f46c0_Object** src)
{
    FUN_1423f46c0_Object* obj = *src;
    if (obj != nullptr) {
        typedef void (*ReleaseFn)(FUN_1423f46c0_Object*);
        ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(reinterpret_cast<uint8_t*>(obj->vtable) + 8);
        fn(obj);
    }
    *out = *src;
    return out;
}
}   // namespace f4m_1423f46c0

// @f4 0x1423f4790
namespace f4m_1423f4790 {
struct Cls_1423f4790 {
    void* unk00;
    void* unk08;
};

extern "C" Cls_1423f4790* FUN_1423f4790(Cls_1423f4790* self, void* obj)
{
    uint64_t buf[4] = { 0, 0, 0, 0 };
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[2]);
        fn(obj, buf);
        self->unk00 = reinterpret_cast<void*>(buf[2]);
        self->unk08 = reinterpret_cast<void*>(buf[1]);
    }
    return self;
}
}   // namespace f4m_1423f4790

// @f4 0x1423f47f0
namespace f4m_1423f47f0 {
// src: reasoned, reference-counted object dispatch tables
struct VTable;
extern const VTable DAT_142d274a0;
extern const VTable DAT_142f0f908;
extern const VTable DAT_142f0f8f8;

namespace Scaleform
{
// src: RTTI
class RefCountImplCore
{
public:
    RefCountImplCore() throw() : pVTable(&DAT_142d274a0), RefCount(1) {}
    ~RefCountImplCore() throw();

protected:
    const VTable* pVTable;

private:
    volatile int RefCount;
};

// src: PC_PDB_2019 0x1423f47f0
template <class T, int Stat>
class RefCountBase : public RefCountImplCore
{
protected:
    RefCountBase(const VTable& table) throw()
    {
        pVTable = &table;
    }
};

template <class T>
struct ListNode
{
    ListNode<T>* pPrev;
    ListNode<T>* pNext;
};

template <class T, class Node>
class List
{
public:
    List() throw()
    {
        Root.pPrev = &Root;
        Root.pNext = &Root;
    }

private:
    ListNode<Node> Root;
};

template <class T>
class Ptr
{
public:
    Ptr(T* ptr = 0) throw() : pObject(ptr) {}

private:
    T* pObject;
};

// src: PC_PDB_2019 0x14203b420
class Waitable : public RefCountImplCore
{
    class HandlerArray;
    HandlerArray* pHandlers;
};

// src: RTTI
class AcquireInterface
{
    const VTable* pAcquireVTable;
};

// src: PC_PDB_2019 0x14203e9b0
class Mutex : public Waitable, public AcquireInterface
{
public:
    Mutex(bool recursive, bool initiallyLocked) throw();
    ~Mutex() throw();

private:
    class MutexImpl;
    MutexImpl* pImpl;
};

// src: PC_PDB_2019 0x14203ed20
class WaitCondition
{
public:
    WaitCondition() throw();
    ~WaitCondition() throw();

private:
    class WaitConditionImpl;
    WaitConditionImpl* pImpl;
};

// src: PC_PDB_2019 0x14211e2e0
class Lock
{
public:
    Lock(unsigned int spinCount) throw();
    ~Lock() throw();

private:
    // src: reasoned, native critical section layout
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uintptr_t SpinCount;
};

// src: PC_PDB_2019 0x14203b1e0
class Event : public Waitable, public AcquireInterface
{
public:
    Event(bool state, bool manualReset) throw();

private:
    Mutex StateMutex;
    WaitCondition StateWaitCondition;
    bool State;
    bool Temporary;
};

// src: reasoned, allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t size);
    virtual void FreeSysDirect(void* ptr, size_t size);
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
    virtual void* Realloc(void* oldPtr, size_t size);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) throw();
    virtual void* Alloc(size_t size, const AllocInfo* info) throw();
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
namespace Render
{
class DICommandSet;
struct DIQueuePage;
class DrawableImage;
class ThreadCommandQueue;

namespace ContextImpl
{
class Context;

// src: PC_PDB_2019 0x1423f47f0
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    const VTable* pNotifyVTable;
    Context* pContext;
};
}

// src: PC_PDB_2019 0x1423f47f0
class DrawableImageContext : public RefCountBase<DrawableImageContext, 2>,
                             public ContextImpl::ContextCaptureNotify
{
    ContextImpl::Context* RContext;
    char RContextBacking[272];
    ContextImpl::Context* pControlContext;

public:
    ThreadCommandQueue* pRTCommandQueue;
};

// src: PC_PDB_2019 0x142138c40
class ThreadCommand : public RefCountBase<ThreadCommand, 2>
{
protected:
    ThreadCommand(const VTable& table) throw() : RefCountBase(table) {}
};

// src: PC_PDB_2019 0x1423f47f0
class DICommandQueue : public RefCountBase<DICommandQueue, 2>, public ListNode<DICommandQueue>
{
public:
    DICommandQueue(DrawableImageContext* dicontext) throw();

private:
    // src: PC_PDB_2019 0x1423f4950
    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) throw()
            : ThreadCommand(DAT_142f0f8f8), pQueue(queue), CompletionEvent(false, false)
        {
        }

        static void* operator new(size_t size) throw()
        {
            return DAT_146577eb0->Alloc(size, 0);
        }

    private:
        DICommandQueue* pQueue;
        Event CompletionEvent;
    };

    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    Ptr<DrawableImage> pCPUModifiedImageList;
    Ptr<DrawableImage> pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock QueueLock;
    Ptr<ExecuteCommand> ExecuteCmd;
    List<DIQueuePage, DIQueuePage> Queues[4];
    unsigned int CaptureFrameId;
    unsigned int FreePageCount;
    unsigned int AllocPageCount;
};

// src: PC_PDB_2019 0x1423f47f0
DICommandQueue::DICommandQueue(DrawableImageContext* dicontext) throw()
    : RefCountBase(DAT_142f0f908),
      CommandSetMutex(true, false),
      pRTCommands(0),
      pRTCommandQueue(dicontext->pRTCommandQueue),
      QueueLock(0),
      ExecuteCmd(new ExecuteCommand(this)),
      CaptureFrameId(0),
      FreePageCount(0),
      AllocPageCount(0)
{
}
}
}
}   // namespace f4m_1423f47f0

// @f4 0x1423f4950
namespace f4m_1423f4950 {
extern uint8_t DAT_142d274a0;
extern uint8_t DAT_142f0f8f8;

void FUN_14203b1e0(void* sub, uint32_t first, uint32_t second);

struct SubObject_1423f4950 {
    uint64_t unk00;     
    uint64_t unk08;     
};

struct NativeObject_1423f4950 {
    void* vtable;               
    volatile uint32_t refCount;
    uint32_t unk0c;             
    void* arg;                  
    SubObject_1423f4950 sub;    
};

NativeObject_1423f4950* FUN_1423f4950(NativeObject_1423f4950* self, void* arg)
{
    self->arg = arg;
    self->vtable = &DAT_142d274a0;
    self->refCount = 1;
    self->vtable = &DAT_142f0f8f8;
    FUN_14203b1e0(&self->sub, 0, 0);
    return self;
}
}   // namespace f4m_1423f4950

// @f4 0x1423f4ad0
namespace f4m_1423f4ad0 {
// FUN_1423f4ad0: runs FUN_14203b650 on its part at +0x18, then FUN_14210ead0 on itself.
// src: reasoned (name unknown)
struct Inner_1423f4ad0 {
    uint64_t unk00;  // 00

    void FUN_14203b650();
};

struct Object_1423f4ad0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_1423f4ad0 part;  // 18

    void FUN_14210ead0();
    void FUN_1423f4ad0();
};

void Object_1423f4ad0::FUN_1423f4ad0()
{
    part.FUN_14203b650();
    FUN_14210ead0();
}
}   // namespace f4m_1423f4ad0

// @f4 0x1423f4b30
namespace f4m_1423f4b30 {
class MemoryHeap
{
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_1423f4b30(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423f4b30

// @f4 0x1423f4b70
namespace f4m_1423f4b70 {
class MemoryHeap
{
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_1423f49d0(void* apThis);

void* FUN_1423f4b70(void* apThis, unsigned int auiFlags)
{
	FUN_1423f49d0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423f4b70

// @f4 0x1423f4bb0
namespace f4m_1423f4bb0 {
// Saves and restores state around the target object's deferred operations.
// The two helpers are the game's own routines at their bound addresses.
extern "C" void FUN_14203b650(void* field, int flag);
extern "C" void FUN_14210ead0(void* object);

// A listener with a notification virtual at vtable slot 12 (src: RTTI/vtable).
class GlobalListener {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Notify(void* object) = 0;
};

extern "C" GlobalListener* DAT_146577eb0;

// The target object: a small state block whose flag word sits at offset 0x18.
struct Target {
    char unk00[0x18];  // 0x00
    int  flag;         // 0x18
};

Target* FUN_1423f4bb0(Target* object, int flag)
{
    FUN_14203b650(&object->flag, flag);
    FUN_14210ead0(object);
    if (flag & 1) {
        DAT_146577eb0->Notify(object);
    }
    return object;
}
}   // namespace f4m_1423f4bb0

// @f4 0x1423f4c40
namespace f4m_1423f4c40 {
struct FUN_1423f4c40_Struct {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void FUN_1423f4c40(FUN_1423f4c40_Struct* self)
{
    if (self->unk08 != 0) {
        if (self->unk09 == 0) {
            void* obj = self->unk00;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[6])(obj);
        }
        if (self->unk0a != 0) {
            void* obj = self->unk00;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[9])(obj);
        }
    }
}
}   // namespace f4m_1423f4c40

// @f4 0x1423f4c80
namespace f4m_1423f4c80 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp, DICommandQueue::DiscardCommands
// src: PC_PDB_2019 0x1423f4c80

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0;

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class Mutex
{
public:
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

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

    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;

    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    const ValueType* GetFirst() const { return (const ValueType*)Root.pNext; }
    const ValueType* GetLast () const { return (const ValueType*)Root.pPrev; }
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
          ValueType* GetLast ()       { return (ValueType*)Root.pPrev; }

    bool IsEmpty()                   const { return Root.pVoidNext == (const T*)(const B*)&Root; }

    void PushListToBack(List<T>& src)
    {
        if (!src.IsEmpty())
        {
            ValueType* pfirst = src.GetFirst();
            ValueType* plast  = src.GetLast();
            src.Clear();
            plast->pNext   = (ValueType*)&Root;
            pfirst->pPrev  = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev        = plast;
        }
    }

    ListNode<B> Root;
};

namespace Render {

class DrawableImage;

struct DICommand
{
    virtual ~DICommand() { }
    virtual int GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(void*) const { return 0; }
    virtual void     ExecuteHW(void*) const { }
    virtual void     ExecuteSW(void*, void*, void** = 0) const { }
    virtual void     ExecuteDiscard() { }
    void* pImage;
};

template<class T>
inline void Destruct(T *pobj)
{
    pobj->~T();
}

struct DIQueuePage : public ListNode<DIQueuePage>
{
    enum { BufferSize = 512 - 16 };
    UByte        Buffer[BufferSize];
    unsigned     Offset;
    unsigned     CaptureFrameId;

    DICommand* getFirst()
    {
        return Offset ? ((DICommand*)Buffer) : 0;
    }
    DICommand* getNext(DICommand* prevCommand)
    {
        UPInt   commandSize = prevCommand->GetSize();
        UByte*  next = ((UByte*)prevCommand) + commandSize;
        if ((UByte*)next >= (Buffer + Offset))
            return 0;
        return (DICommand*)next;
    }

    DICommand* destroyAndGetNext(DICommand* prevCommand)
    {
        DICommand* next = getNext(prevCommand);
        Destruct(prevCommand);
        return next;
    }

    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
};

enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};

class DICommandQueue;

class DICommandSet
{
public:
    DICommandSet(DICommandQueue* queue)
        : pQueue(queue)
    { }

    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
};

class DICommandQueue
{
public:
    enum DIQueueType
    {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count
    };

    void DiscardCommands();
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type);

    char                pad0[0x20];
    Mutex               CommandSetMutex;
    char                pad1[0xa0 - 0x21];
    List<DIQueuePage>   Queues[DIQueue_Item_Count];
};

void DICommandQueue::popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
{
    Mutex::Locker mlock(&CommandSetMutex);

    cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
    if (type == DICommand_All)
    {
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
    }
}

void DICommandQueue::DiscardCommands()
{
    DICommandSet cmdSet(this);

    popCommandSet(&cmdSet, DICommand_All);
    while(!cmdSet.QueueList.IsEmpty())
    {
        DIQueuePage* page = cmdSet.QueueList.GetFirst();
        page->RemoveNode();
        DICommand* cmd = page->getFirst();
        while (cmd)
        {
            cmd->ExecuteDiscard();
            cmd = page->destroyAndGetNext(cmd);
        }
        delete page;
    }
}

}}
}   // namespace f4m_1423f4c80

// @f4 0x1423f4fe0
namespace f4m_1423f4fe0 {
extern "C" void FUN_14210ebf0(void* self);
extern "C" void FUN_14203e320(void* self, int value);
extern "C" void FUN_14203deb0(void* self);

struct Cls_1423f4fe0 {
    uint8_t unk00[0x68];
    void* ptr68;
    uint8_t unk70[0x28];
    void* ptr98;
};

extern "C" void FUN_1423f4fe0(Cls_1423f4fe0* self)
{
    FUN_14210ebf0(self);
    FUN_14210ebf0(self->ptr98);
    void* obj = self->ptr68;
    void* arg = self->ptr98;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(obj, arg);
    void* p = self->ptr98;
    FUN_14203e320(reinterpret_cast<uint8_t*>(p) + 0x18, -1);
    FUN_14203deb0(reinterpret_cast<uint8_t*>(p) + 0x18);
}
}   // namespace f4m_1423f4fe0
