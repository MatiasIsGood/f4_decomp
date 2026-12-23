// src/f4staging/f4blk_1423f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>

// @f4 0x1423f57c0
namespace f4m_1423f57c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp, DICommandQueue::ExecuteNextCapture
// src: PC_PDB_2019 0x1423f57c0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class Mutex
{
public:
    char data[40];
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

class WaitCondition
{
public:
    void NotifyAll();
    void* pImpl;
};

class Lock
{
public:
    char cs[40];
    inline void DoLock() { EnterCriticalSection(cs); }
    inline void Unlock() { LeaveCriticalSection(cs); }
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
            { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
            { pLock->Unlock(); }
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

class HAL;
class Renderer2D;
class TextureManager;

struct Interfaces
{
    TextureManager* pTextureManager;
    HAL*            pHAL;
    Renderer2D*     pRenderer2D;
    UPInt           RenderThreadID;

    Interfaces(TextureManager* pmanager = 0, HAL* hal = 0, Renderer2D* r2d = 0, UPInt rtid = 0)
        : pTextureManager(pmanager), pHAL(hal), pRenderer2D(r2d), RenderThreadID(rtid)
    { }
    Interfaces(const Interfaces& other)
        : pTextureManager(other.pTextureManager), pHAL(other.pHAL),
          pRenderer2D(other.pRenderer2D), RenderThreadID(other.RenderThreadID)
    { }
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue();
    virtual void Slot1();
    virtual void GetRenderInterfaces(Interfaces* p);
};

struct DICommandContext
{
    Renderer2D*     pR2D;
    HAL*            pHAL;

    DICommandContext(ThreadCommandQueue* rtQueue)
    {
        Interfaces i;
        if ( !rtQueue )
            return;
        rtQueue->GetRenderInterfaces(&i);
        pR2D = i.pRenderer2D;
        pHAL = i.pHAL;
    }
};

struct DIQueuePage : public ListNode<DIQueuePage>
{
    char Buffer[512 - 16];
    unsigned Offset;
    unsigned CaptureFrameId;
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

    void ExecuteCommandsRT(DICommandContext& context);

    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
};

class ContextImpl
{
public:
    class RenderNotify
    {
    public:
        virtual ~RenderNotify();
        char pad[0x10];
        ThreadCommandQueue* pRTCommandQueue;
    };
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

    void ExecuteNextCapture(ContextImpl::RenderNotify* pnotify);
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type);

    char                pad0[0x20];
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    void*               pCPUModifiedImageList;
    void*               pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
    void*               ExecuteCmd;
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

void DICommandQueue::ExecuteNextCapture(ContextImpl::RenderNotify* pnotify)
{
    if (!pRTCommandQueue && pnotify)
        pRTCommandQueue = pnotify->pRTCommandQueue;

    DICommandContext context(pRTCommandQueue);
    DICommandSet     cmdSet(this);

    {
        Mutex::Locker mlock(&CommandSetMutex);

        Lock::Locker lock(&QueueLock);
        Queues[DIQueue_Displaying].PushListToBack(Queues[DIQueue_Captured]);
        popCommandSet(&cmdSet, DICommand_Displaying);
        pRTCommands = &cmdSet;
    }

    cmdSet.ExecuteCommandsRT(context);

    {
        Mutex::Locker mlock(&CommandSetMutex);
        pRTCommands = 0;
        CommandSetWC.NotifyAll();
    }
}

}}
}   // namespace f4m_1423f57c0

// @f4 0x1423f5a40
namespace f4m_1423f5a40 {
// src: PC_PDB_2019 0x1423f5a40 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, arrow access)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    namespace Render
    {
        class TextureManager;
        class HAL;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor)
        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            void* RenderThreadID;
        };

        // src: PDB 1.10.155 (virtual slots)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(void* command) = 0;
            virtual void GetRenderInterfaces(Interfaces* result);
        };

        // src: PDB 1.10.155 (members, constructor from a render-thread queue)
        struct DICommandContext
        {
            DICommandContext(ThreadCommandQueue* queue)
            {
                Interfaces found;
                if (!queue)
                    return;
                queue->GetRenderInterfaces(&found);
                pR2D = found.pRenderer2D;
                pHAL = found.pHAL;
            }

            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (enum values)
        class ImageBase
        {
        public:
            enum ImageType
            {
                Type_DrawableImage = 6
            };
        };

        // src: PDB 1.10.155 (virtual slots, size)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
            virtual ImageBase::ImageType GetImageType() const;

            uint8_t unknown008[0x20];
        };

        // src: PDB 1.10.155 (member, constructor, operator[])
        struct DISourceImages
        {
            DISourceImages() { memset(pImages, 0, sizeof(pImages)); }

            Image* operator[](unsigned index) const { return pImages[index]; }

            Image* pImages[2];
        };

        // src: PDB 1.10.155 (member)
        class DICommandQueue
        {
        public:
            uint8_t unknown000[0x70];
            Lock QueueLock;
        };

        // src: PDB 1.10.155 (member, GetQueue)
        class DrawableImageContext
        {
        public:
            ThreadCommandQueue* GetQueue() const { return pRTCommandQueue; }

            uint8_t unknown000[0x150];
            ThreadCommandQueue* pRTCommandQueue;
        };

        // src: PDB 1.10.155 (members, base class, GetContext, isMappedWithEmptyQueue, addToCPUModifiedList)
        class DrawableImage : public Image
        {
        public:
            DrawableImageContext* GetContext() const { return pContext.pObject; }

        protected:
            friend class DICommand;
            bool isMappedWithEmptyQueue() const;
            void addToCPUModifiedList();

        public:

            uint8_t unknown028[0x28];
            Ptr<DICommandQueue> pQueue;
            uint8_t unknown058[0x58];
            Ptr<DrawableImageContext> pContext;
        };

        // src: PDB 1.10.155 (virtual slots, member, enum values, executeSWHelper)
        class DICommand
        {
        public:
            enum RenderCaps
            {
                RC_CPU_Return = 0x10,
                RC_CPU_NoModify = 0x20
            };

            virtual ~DICommand();
            virtual int GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;
            virtual unsigned GetSourceImages(DISourceImages* result) const;

            bool ExecuteSWOnAddCommand(DrawableImage* i) const;

        protected:
            bool executeSWHelper(DICommandContext& context, DrawableImage* i, DISourceImages& sources,
                                 unsigned count) const;

        public:
            Ptr<DrawableImage> pImage;
        };

        bool DICommand::ExecuteSWOnAddCommand(DrawableImage* i) const
        {
            unsigned renderFlags = GetRenderCaps();
            // Only a command that must hand back a value runs at once on this thread.
            if ((renderFlags & RC_CPU_Return) == 0)
                return false;

            DISourceImages sources;
            unsigned count = GetSourceImages(&sources);

            Lock::Locker guard(&i->pQueue->QueueLock);

            if (!i->isMappedWithEmptyQueue())
                return false;

            for (unsigned n = 0; n < 2; ++n)
            {
                if (sources[n] && sources[n]->GetImageType() == ImageBase::Type_DrawableImage)
                {
                    if (!static_cast<DrawableImage*>(sources[n])->isMappedWithEmptyQueue())
                        return false;
                }
            }

            DICommandContext context(i->GetContext()->GetQueue());
            executeSWHelper(context, i, sources, count);

            if ((renderFlags & RC_CPU_NoModify) == 0)
                i->addToCPUModifiedList();
            return true;
        }
    }
}
}   // namespace f4m_1423f5a40
