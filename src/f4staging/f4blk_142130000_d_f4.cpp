// src/f4staging/f4blk_142130000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14213d3d0
namespace f4m_14213d3d0 {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

namespace Render {

class Image;

class TextureManagerLocks
{
public:
    char pad[0x40];
    Mutex ImageLock;            // 0x40
};

class ImageUpdateQueue
{
public:
    void Add(Image* pimage);
};

class ImageUpdateSync
{
public:
    virtual void v0();
    virtual void v1();
};

class TextureManager : public ImageUpdateSync
{
public:
    virtual void UpdateImage(Image* pimage);

    char pad[0x30];
    TextureManagerLocks* pLocks;        // 0x38
    ImageUpdateQueue ImageUpdates;      // 0x40
};

// src: PC_PDB_2019 0x14213d3d0
void TextureManager::UpdateImage(Image* pimage)
{
    Mutex::Locker locker(&pLocks->ImageLock);
    ImageUpdates.Add(pimage);
}

} }
}   // namespace f4m_14213d3d0

// @f4 0x14213d420
namespace f4m_14213d420 {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

namespace Render {

class ImageUpdate;

class TextureManagerLocks
{
public:
    char pad[0x40];
    Mutex ImageLock;            // 0x40
};

class ImageUpdateQueue
{
public:
    void Add(ImageUpdate* pimage);
};

class ImageUpdateSync
{
public:
    virtual void v0();
    virtual void v1();
};

class TextureManager : public ImageUpdateSync
{
public:
    virtual void UpdateImage(ImageUpdate* pimage);

    char pad[0x30];
    TextureManagerLocks* pLocks;        // 0x38
    ImageUpdateQueue ImageUpdates;      // 0x40
};

// src: PC_PDB_2019 0x14213d420
void TextureManager::UpdateImage(ImageUpdate* pimage)
{
    Mutex::Locker locker(&pLocks->ImageLock);
    ImageUpdates.Add(pimage);
}

} }
}   // namespace f4m_14213d420

// @f4 0x14213da40
namespace f4m_14213da40 {
// src: PC_PDB_2019 0x14213da40
// Scaleform::Render::TextureManager::postCreateDepthStencilSurface hands a freshly created
// depth-stencil surface to the render thread: when this thread may create textures the
// surface is initialised right away, otherwise it goes on the depth-stencil init queue and
// the call waits until the render thread has initialised it.

namespace Scaleform
{
    class Mutex
    {
    public:
        void DoLock();
        void Unlock();

        void*       m_ownerThread;   // 0x00
        int         m_lockCount;     // 0x08
        int         m_unused;        // 0x0c

        class Locker
        {
        public:
            Locker(Mutex* pmutex);
            ~Locker();

            Mutex* pMutex;
        };
    };

    class WaitCondition
    {
    public:
        bool Wait(Mutex* pmutex, unsigned int timeout);

        void* m_event[2];
    };
}

namespace Scaleform { namespace Render {

    class TextureManager;
    class DepthStencilSurface;

    // Node of the intrusive queues; a surface's node is at +0x10, the manager's queue root
    // is a plain node whose address is the end marker of the queue.
    struct ListNode
    {
        ListNode* pPrev;    // 0x00
        ListNode* pNext;    // 0x08
    };

    class DepthStencilSurface
    {
    public:
        virtual ~DepthStencilSurface();                            // slot 0
        virtual TextureManager* GetTextureManager() const;         // slot 1
        virtual void GetSize(void* psize) const;                   // slot 2
        virtual bool Initialize() = 0;                             // slot 3

        unsigned int RefCount;      // 0x08
        unsigned int RefCountPad;   // 0x0c
        ListNode     Node;          // 0x10
        void*        pManagerLocks; // 0x20
        unsigned int State;         // 0x28
        unsigned int Size[2];       // 0x2c
    };

    class TextureManagerLocks
    {
    public:
        char Reserved[0x40];                                  // 0x00
        Scaleform::Mutex TextureMutex;                        // 0x40
        char Reserved2[0x68 - 0x40 - sizeof(Scaleform::Mutex)];
        Scaleform::WaitCondition InitCondition;               // 0x68
    };

    class ThreadCommandQueue
    {
    public:
        virtual void Unused0();
        virtual void SendCommands(void* pcommand);            // slot 1
    };

    class Texture
    {
    public:
        virtual ~Texture();
    };

    class TextureManager
    {
    public:
        virtual void Unused0();
        virtual Texture* CreateTexture();
        virtual void Unused2();
        virtual unsigned int GetTextureUseCaps();
        virtual void Unused4();
        virtual DepthStencilSurface* CreateDepthStencilSurface();
        virtual void Unused6();
        virtual bool CanCreateTextureCurrentThread() const;     // slot 7
        virtual void Unused8();
        virtual void Unused9();
        virtual void Unused10();
        virtual void Unused11();
        virtual void Unused12();
        virtual void Unused13();
        virtual void Unused14();
        virtual void Unused15();
        virtual void ProcessTextureKillList();                  // slot 16
        virtual void ProcessInitTextures();                     // slot 17

    protected:
        DepthStencilSurface* postCreateDepthStencilSurface(DepthStencilSurface* pdss);

    private:
        char                UnusedBase[0x10];                   // 0x08
        void*               ServiceCommandInstance[3];          // 0x18
        void*               RenderThreadId;                     // 0x30
        ThreadCommandQueue* pRTCommandQueue;                    // 0x38
        void*               pTextureCache;                      // 0x40
        TextureManagerLocks* pLocks;                            // 0x48
        char                ImageUpdates[0x18];                 // 0x50
        char                TextureFormats[0x18];               // 0x68
        char                Textures[0x10];                     // 0x80
        ListNode            DepthStencilInitQueueRoot;          // 0x90
        DepthStencilSurface* DepthStencilInitQueueLast;         // 0xa0
        char                UnusedTail[0x08];                   // 0xa8
    };

    DepthStencilSurface* TextureManager::postCreateDepthStencilSurface(DepthStencilSurface* pdss)
    {
        if (!pdss)
            return 0;

        TextureManagerLocks* pLocks = this->pLocks;
        Mutex::Locker locker(&pLocks->TextureMutex);

        if (CanCreateTextureCurrentThread())
        {
            ProcessTextureKillList();
            ProcessInitTextures();
            pdss->Initialize();
        }
        else
        {
            // Append the surface to the depth-stencil init queue.
            pdss->Node.pPrev = (ListNode*)DepthStencilInitQueueLast;
            pdss->Node.pNext = &DepthStencilInitQueueRoot;
            DepthStencilInitQueueLast->Node.pNext = (ListNode*)pdss;
            DepthStencilInitQueueLast = pdss;

            // Ask the render thread to process the queue; the manager's queue pointer is
            // read here because the render thread can replace it.
            ThreadCommandQueue*& pCommandQueue = pRTCommandQueue;
            if (pCommandQueue)
            {
                this->pLocks->TextureMutex.Unlock();
                pCommandQueue->SendCommands(ServiceCommandInstance);
                this->pLocks->TextureMutex.DoLock();
            }

            while (pdss->State == 0)
                this->pLocks->InitCondition.Wait(&this->pLocks->TextureMutex, 0xFFFFFFFF);
        }

        return pdss;
    }

}}

namespace Scaleform
{
    inline Mutex::Locker::Locker(Mutex* pmutex)
    {
        pMutex = pmutex;
        pMutex->DoLock();
    }

    inline Mutex::Locker::~Locker()
    {
        pMutex->Unlock();
    }
}
}   // namespace f4m_14213da40

// @f4 0x14213db50
namespace f4m_14213db50 {
// src: PC_PDB_2019 0x14213db50 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (DoLock, Unlock, Locker)
    class Mutex
    {
    public:
        class Locker
        {
        public:
            Locker(Mutex* mutex)
            {
                pMutex = mutex;
                pMutex->DoLock();
            }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };

        void DoLock();
        void Unlock();

        uint8_t unknown000[0x28];
    };

    // src: PDB 1.10.155 (Wait)
    class WaitCondition
    {
    public:
        bool Wait(Mutex* pmutex, unsigned int delay = 0xffffffff);
    };

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T> class Ptr;

    namespace Render
    {
        // src: PDB 1.10.155 (ImageType, slots)
        class ImageBase
        {
        public:
            enum ImageType
            {
                Type_ImageBase = 0,
                Type_Image = 1,
                Type_RawImage = 2
            };

            virtual ~ImageBase();
            virtual void AddRef();
            virtual void Release();
            virtual ImageType GetImageType() const;
        };

        class Image : public ImageBase
        {
        };

        // src: PDB 1.10.155 (freeData)
        class RawImage : public Image
        {
        public:
            void freeData();
        };

        // src: PDB 1.10.155 (ImageUse value)
        enum ImageUse
        {
            ImageUse_NoDataLoss = 0x100
        };

        class TextureManagerLocks;

        // src: PDB 1.10.155 (bases, CreateState, slots, members)
        class Texture : public RefCountImpl, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending = 0,
                State_InitFailed = 1,
                State_Valid = 2
            };

            virtual bool Initialize() = 0;
            virtual bool IsValid() const = 0;

            void Release() { FUN_14210ec90(); }

            uint8_t unknown020[0x8];
            ImageBase* pImage;
            uint8_t unknown030[0x8];
            CreateState State;
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x40];
            Mutex TextureMutex;
            WaitCondition TextureInitWC;
        };

        class ThreadCommand
        {
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (slot)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(ThreadCommand* command) = 0;
        };
    }

    // src: PDB 1.10.155 (member, operator->)
    template <>
    class Ptr<Render::TextureManagerLocks>
    {
    public:
        Render::TextureManagerLocks* operator->() const { return pObject; }

        Render::TextureManagerLocks* pObject;
    };

    template <class T, class B> class List;

    // src: PDB 1.10.155 (member, PushBack)
    template <>
    class List<Render::Texture, Render::Texture>
    {
    public:
        void PushBack(Render::Texture* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = (Render::Texture*)&Root;
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<Render::Texture> Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots, members, ServiceCommand, postCreateTexture)
        class TextureManager
        {
        public:
            class ServiceCommand : public ThreadCommand
            {
            };

            virtual ~TextureManager();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual bool CanCreateTextureCurrentThread() const;
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual void unknownVirtual050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void processTextureKillList();
            virtual void processInitTextures();

            uint8_t unknown008[0x10];
            ServiceCommand ServiceCommandInstance;
            uint8_t unknown030[0x8];
            ThreadCommandQueue* pRTCommandQueue;
            uint8_t unknown040[0x8];
            Ptr<TextureManagerLocks> pLocks;
            uint8_t unknown050[0x30];
            List<Texture, Texture> Textures;
            List<Texture, Texture> TextureInitQueue;

        protected:
            Texture* postCreateTexture(Texture* ptexture, unsigned int use);
        };

        Texture* TextureManager::postCreateTexture(Texture* ptexture, unsigned int use)
        {
            if (!ptexture)
            {
                return 0;
            }
            if (!ptexture->IsValid())
            {
                ptexture->Release();
                return 0;
            }

            Mutex::Locker lock(&pLocks->TextureMutex);

            if (CanCreateTextureCurrentThread())
            {
                // finish the earlier requests before this one
                processTextureKillList();
                processInitTextures();

                if (ptexture->Initialize())
                {
                    Textures.PushBack(ptexture);
                }
            }
            else
            {
                // the render thread initializes it: hand it over and wait
                TextureInitQueue.PushBack(ptexture);

                pLocks->TextureMutex.Unlock();
                pRTCommandQueue->PushThreadCommand(&ServiceCommandInstance);
                pLocks->TextureMutex.DoLock();

                while (ptexture->State == Texture::State_InitPending)
                {
                    pLocks->TextureInitWC.Wait(&pLocks->TextureMutex);
                }
            }

            // drop the image unless its data has to be kept; a raw image frees its data too
            if (use & ImageUse_NoDataLoss)
            {
                if (ptexture->pImage && ptexture->pImage->GetImageType() == ImageBase::Type_RawImage)
                {
                    ((RawImage*)ptexture->pImage)->freeData();
                }
                ptexture->pImage = 0;
            }

            if (ptexture->State == Texture::State_InitFailed)
            {
                ptexture->pImage = 0;
                ptexture->Release();
                return 0;
            }

            return ptexture;
        }
    }
}
}   // namespace f4m_14213db50
