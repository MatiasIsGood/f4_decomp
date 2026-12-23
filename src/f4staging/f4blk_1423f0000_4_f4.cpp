// src/f4staging/f4blk_1423f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1423f4250
namespace f4m_1423f4250 {
struct LogTarget;
struct MovieState;

struct LogProvider
{
    virtual ~LogProvider();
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual LogTarget* GetLog(const MovieState* state);
};

extern LogProvider* DAT_146577eb0;

class TraceText;
void FUN_14226e920(TraceText* text, LogTarget* log);
void FUN_14226ea00(TraceText* text);

class TraceText
{
public:
    TraceText(LogTarget* log) { FUN_14226e920(this, log); }
    ~TraceText() { FUN_14226ea00(this); }

    void FUN_142271b40(bool enabled);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct TraceFormatter
{
    TraceText FUN_142270d30(const TraceText& text);
};

struct LogOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    LogTarget* log;
};

struct MovieState
{
    uint64_t unk00;
    uint64_t unk08;
    LogOwner* owner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    TraceFormatter* formatter;

    void FUN_142280090(const TraceText& text);

    TraceFormatter* GetFormatter() const { return formatter; }
    LogTarget* GetLogTarget() const { return !owner ? DAT_146577eb0->GetLog(this) : owner->log; }
};

struct ScriptVM
{
    uint64_t unk00;
    uint64_t unk08;
    MovieState* state;

    void FUN_14228dbf0(TraceText& text, void* source, void* target);

};

struct MovieRoot
{
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    ScriptVM* vm;
};

struct RootTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    MovieRoot* roots[1];
};

struct DisplayFlags
{
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint8_t flags;
};

struct DisplayEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;

    DisplayFlags* FUN_142141880(uint32_t kind);
    void FUN_142141140();
    void FUN_1423f4250(bool enabled, void* source, void* target);
};

struct DisplayPage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RootTable* table;
    uint64_t unk28;
    uint64_t unk30;
    DisplayEntry entries[1];
};

// Builds a trace text for the entry's movie and hands it to the script VM, then sets bit 0 in the entry's
// kind 0x400 block and calls FUN_142141140 when unk28 is empty.
void DisplayEntry::FUN_1423f4250(bool enabled, void* source, void* target)
{
    DisplayPage* page = reinterpret_cast<DisplayPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF));
    uint32_t index = static_cast<uint32_t>(this - page->entries);
    MovieRoot* root = page->table->roots[index];
    if (root->vm)
    {
        LogTarget* log = root->vm->state->GetLogTarget();
        TraceText text(log);
        text.FUN_142271b40(enabled);
        root->vm->FUN_14228dbf0(text, source, target);
        ScriptVM* vm = root->vm;
        vm->state->FUN_142280090(vm->state->GetFormatter()->FUN_142270d30(text));
    }
    FUN_142141880(0x400)->flags |= 1;
    if (!unk28)
        FUN_142141140();
}
}   // namespace f4m_1423f4250

// @f4 0x1423f4580
namespace f4m_1423f4580 {
// src: PC_PDB_2019 0x1423f4580 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemAddressStub;
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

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
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<71>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(71, 0, 0);
            return DAT_146577eb0->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            DAT_146577eb0->Free(memory);
        }
    };

    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    namespace Render
    {
        class TreeCacheNode;
        class TreeCacheRoot;
        class Renderer2DImpl;
        class LinearHeap;
        class TreeText;

        namespace ContextImpl
        {
            class Entry;
            class Context;
            struct EntryPage;

            // src: PDB 1.10.155 (slots, members)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual EntryData* ConstructCopy(LinearHeap& heap) const;
                virtual void CopyTo(void* data) const;
                virtual void ReleaseNodes() const;
                virtual void Destroy();
                virtual bool PropagateUp(Entry* entry) const;

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, pointer view of the snapshot data)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];

                // the low bit of a data pointer is a mark, not part of the address
                EntryData* GetCleanData(unsigned int index)
                {
                    return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1);
                }
            };

            // src: PDB 1.10.155 (members, helpers)
            class Entry
            {
            public:
                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                uint8_t unknown028[0x10];

                inline const EntryData* GetDisplayDataBase() const;
                TreeCacheNode* GetRenderData() const { return pRenderer; }
                void SetRenderData(TreeCacheNode* cache) { pRenderer = cache; }
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)0xfff);
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const
            {
                return EntryRef(this).GetDisplayData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, helpers)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, slots, Is3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                   TreeNode* pnode, unsigned short depth) const;
                virtual void CopyGeomData(TreeNode* node, const TreeNode& source);
                virtual TreeNode* CloneCreate(ContextImpl::Context* context) const;
                virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;

                bool Is3D() const { return (Flags & 0x200) != 0; }   // the node's 3D bit
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (bases, members, helpers)
        class TreeCacheNode : public ListNode<TreeCacheNode>, public NewOverrideBase<71>
        {
        public:
            virtual ~TreeCacheNode();

            TreeCacheRoot* pRoot;
            TreeNode* pNode;
            Renderer2DImpl* pRenderer2D;
            TreeCacheNode* pParent;
            uint8_t unknown038[0x10];
            unsigned short Depth;
            unsigned short Flags;
            uint8_t unknown04c[0x24];

            unsigned int GetFlags() const { return Flags; }
            TreeNode* GetNode() const { return pNode; }
            const TreeNode::NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
            TreeCacheNode* GetParent() const { return pParent; }

            void UpdateInsertIntoParent(TreeCacheNode*, TreeCacheNode*, const TreeNode::NodeData*, unsigned short);
        };

        // src: PDB 1.10.155 (base, size; its own members are not used here)
        class TreeCacheMeshBase : public TreeCacheNode
        {
        public:
            uint8_t unknown070[0x50];
        };

        // src: PDB 1.10.155 (base, size, constructor; its own members are not used here)
        class TreeCacheText : public TreeCacheMeshBase
        {
        public:
            uint8_t unknown0c0[0xf0];

            TreeCacheText(TreeText* node, Renderer2DImpl* renderer2D, unsigned int flags);
        };

        // src: PDB 1.10.155 (base, nested data)
        class TreeText : public TreeNode
        {
        public:
            // src: PDB 1.10.155 (base, updateCache)
            class NodeData : public TreeNode::NodeData
            {
            public:
                TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                           TreeNode* pnode, unsigned short depth) const override;
            };
        };

        TreeCacheNode* TreeText::NodeData::updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                       TreeNode* pnode, unsigned short depth) const
        {
            TreeCacheText* cache = (TreeCacheText*)pnode->GetRenderData();
            if (!cache)
            {
                // keep visible (0x1) and mask-node (0x20); a mask node is also part of a mask (0x40);
                // take the parent's part-of-mask and scale-9 bits (0x40, 0x80)
                unsigned int nodeFlags = (Flags & 0x21) | ((Flags & 0x20) << 1);
                nodeFlags |= pparent->GetFlags() & 0xc0;

                // the text is 3D when any cache ancestor's node is 3D
                bool in3D = false;
                for (TreeCacheNode* up = pparent; up && !in3D; up = up->GetParent())
                {
                    in3D |= up->GetNodeData()->Is3D();
                }

                cache = new ((MemAddressStub*)pparent)
                    TreeCacheText((TreeText*)pnode, pparent->pRenderer2D, nodeFlags | (in3D ? 0x200 : 0));
                if (!cache)
                {
                    return 0;
                }
                pnode->SetRenderData(cache);
            }

            cache->UpdateInsertIntoParent(pparent, pinsert, this, depth);
            return cache;
        }
    }
}
}   // namespace f4m_1423f4580

// @f4 0x1423f49d0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1423f49d0 {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DICommandQueue vftable (unnamed in the symbol map)
extern const void* const DAT_142f0f908[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void FUN_14210ead0(void* pthis);

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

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

    class Lock
    {
    public:
        ~Lock();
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

    class Mutex
    {
    public:
        virtual ~Mutex();

        void* unk08[4];
    };

    class WaitCondition
    {
    public:
        ~WaitCondition();

        void* pImpl;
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

    template <class T, class B = T>
    class List
    {
    public:
        T* GetFirst() const { return (T*)Root.pNext; }
        bool IsEmpty() const { return Root.pNext == (const T*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class DICommandSet;
        class ThreadCommandQueue;

        class DrawableImage
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release();
        };

        struct DIQueuePage : public ListNode<DIQueuePage>
        {
        };

        // stand-in for RefCountBase<DICommandQueue,2>: its core destructor is out of line and unnamed
        class SF_NOVTABLE DICommandQueueBase
        {
        public:
            virtual ~DICommandQueueBase() { FUN_14210ead0(this); }

            int RefCount;
        };

        class SF_NOVTABLE DICommandQueue : public DICommandQueueBase, public ListNode<DICommandQueue>
        {
        public:
            enum
            {
                DICQueue_Free = 3,
                DICQueue_Count = 4
            };

            class ExecuteCommand : public RefCountVImpl
            {
            };

            virtual ~DICommandQueue();

            Mutex CommandSetMutex;
            WaitCondition CommandSetWC;
            DICommandSet* pRTCommands;
            Ptr<DrawableImage> pCPUModifiedImageList;
            Ptr<DrawableImage> pGPUModifiedImageList;
            ThreadCommandQueue* pRTCommandQueue;
            Lock QueueLock;
            Ptr<ExecuteCommand> ExecuteCmd;
            List<DIQueuePage> Queues[DICQueue_Count];
            unsigned CaptureFrameId;
            unsigned FreePageCount;
            unsigned AllocPageCount;
        };

        // src: PC_PDB_2019 0x1423f49d0
        DICommandQueue::~DICommandQueue()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142f0f908;
            Lock::Locker lock(&QueueLock);
            while (!Queues[DICQueue_Free].IsEmpty())
            {
                DIQueuePage* page = Queues[DICQueue_Free].GetFirst();
                page->RemoveNode();
                DAT_146577eb0->Free(page);
            }
        }
    }
}
}   // namespace f4m_1423f49d0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423f4e40
namespace f4m_1423f4e40 {
namespace Scaleform
{

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };

private:
    char _pad[0x28];
};

class WaitCondition
{
public:
    void NotifyAll();

private:
    void* _pImpl;
};

class Event
{
public:
    void SetEvent();

private:
    char _pad[0x58];
};

struct ListNode
{
    ListNode* pPrev;
    ListNode* pNext;
};

class List
{
public:
    List() { Root.pNext = Root.pPrev = &Root; }

    bool IsEmpty() const { return Root.pNext == &Root; }

    ListNode* GetFirst() { return Root.pNext; }
    ListNode* GetLast() { return Root.pPrev; }

    void Clear() { Root.pNext = Root.pPrev = &Root; }

    void PushListToBack(List& src)
    {
        if (!src.IsEmpty())
        {
            ListNode* pfirst = src.GetFirst();
            ListNode* plast = src.GetLast();
            src.Clear();
            plast->pNext = &Root;
            pfirst->pPrev = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev = plast;
        }
    }

private:
    ListNode Root;
};

namespace Render
{

struct HAL { };
struct Renderer2D { };
struct TextureManager { };
typedef void* ThreadId;

struct Interfaces
{
    TextureManager* pTextureManager;
    HAL* pHAL;
    Renderer2D* pRenderer2D;
    ThreadId RenderThreadID;

    Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) { }
};

class ThreadCommand
{
public:
    virtual void Execute() = 0;

    int RefCount;
    char _pad00c[0x4];
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue() { }
    virtual void PushThreadCommand(ThreadCommand* command) { }
    virtual void GetRenderInterfaces(Interfaces* p) { }
};

struct DICommandContext
{
    Renderer2D* pR2D;
    HAL* pHAL;

    DICommandContext(ThreadCommandQueue* rtQueue)
    {
        Interfaces i;
        if (!rtQueue)
            return;
        rtQueue->GetRenderInterfaces(&i);
        pR2D = i.pRenderer2D;
        pHAL = i.pHAL;
    }
};

enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};

class DICommandQueue;

class DICommandSet
{
    friend class DICommandQueue;

public:
    DICommandSet(DICommandQueue* queue) : pQueue(queue) { }

    void ExecuteCommandsRT(DICommandContext& context);

private:
    DICommandQueue* pQueue;
    List QueueList;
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

    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) : pQueue(queue) { }

        virtual void Execute();

    private:
        DICommandQueue* pQueue;
        Event ExecuteDone;
    };

private:
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
    {
        Mutex::Locker mlock(&CommandSetMutex);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
        if (type == DICommand_All)
        {
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
        }
    }

    char _pad000[0x20];
    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    char _pad058[0x10];
    ThreadCommandQueue* pRTCommandQueue;
    char _pad070[0x30];
    List Queues[DIQueue_Item_Count];
};

}

}

void FUN_14210ec90(void* pRefCounted);  // Scaleform::RefCountVImpl::Release

// src: PC_PDB_2019 0x1423f4e40
void Scaleform::Render::DICommandQueue::ExecuteCommand::Execute()
{
    DICommandContext context(pQueue->pRTCommandQueue);
    DICommandSet cmdSet(pQueue);

    pQueue->popCommandSet(&cmdSet, DICommand_All);
    pQueue->pRTCommands = &cmdSet;
    cmdSet.ExecuteCommandsRT(context);

    {
        Mutex::Locker mlock(&pQueue->CommandSetMutex);
        pQueue->pRTCommands = 0;
        pQueue->CommandSetWC.NotifyAll();
    }

    FUN_14210ec90(pQueue);
    ExecuteDone.SetEvent();
    FUN_14210ec90(this);
}
}   // namespace f4m_1423f4e40
