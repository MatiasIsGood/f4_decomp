// src/f4staging/f4blk_142060000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142060150
namespace f4m_142060150 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::ImageResource vftable
extern const void* const DAT_142eb02b0[];
// Scaleform::GFx::ImageResource::ImageDelegate vftable
extern const void* const DAT_142eb01e0[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ImageResource : public Resource
        {
        public:
            // The game's ImageDelegate vftable (DAT_142eb01e0) has no symbol-map name,
            // so its ctor stores it by hand.
            class __declspec(novtable) ImageDelegate : public Render::Image
            {
            public:
                ImageDelegate() { *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0; }

                Ptr<Render::Image> pImage;
            };

            ImageResource(Render::Image* pimage, ResourceUse use);

            Render::ImageBase* pImage;
            ImageDelegate Delegate;
            ResourceKey Key;
            ResourceUse UseType;
        };

        // src: PC_PDB_2019 0x142060150
        ImageResource::ImageResource(Render::Image* pimage, ResourceUse use) : pImage((vfptr = DAT_142eb02b0, (Render::ImageBase*)0))
        {
            if (pImage && pImage != &Delegate)
                pImage->Release();
            Delegate.pImage = pimage;
            UseType = use;
            pImage = &Delegate;
        }
    }
}
}   // namespace f4m_142060150

// @f4 0x142060a70
namespace f4m_142060a70 {
// AS3::LoadQueueEntryMT_LoadMovie vftable
extern const void* const DAT_142eb1fd8[];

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
        virtual void* Alloc(UPInt size, UPInt align);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        void* pData;
    };

    namespace GFx
    {
        class Task : public RefCountVImpl
        {
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_TaskManager = 0x18
            };
        };

        class TaskManager : public State
        {
        public:
            virtual bool AddTask(Task* ptask);
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<TaskManager> GetTaskManager() const { return *(TaskManager*)GetStateAddRef(State::State_TaskManager); }
        };

        // stand-ins: only the slots reached here
        class SwfInfo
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
            virtual unsigned GetSWFFlags() const;
        };

        class MovieDataSource
        {
        public:
            virtual void vf000();
            virtual void vf008();
            virtual void vf010();
            virtual void vf018();
            virtual void vf020();
            virtual void vf028();
            virtual void vf030();
            virtual void vf038();
            virtual void vf040();
            virtual void vf048();
            virtual void vf050();
            virtual void vf058();
            virtual void vf060();
            virtual void vf068();
            virtual void vf070();
            virtual void vf078();
            virtual void vf080();
            virtual void vf088();
            virtual void vf090();
            virtual void vf098();
            virtual void vf0a0();
            virtual void vf0a8();
            virtual void vf0b0();
            virtual void vf0b8();
            virtual void vf0c0();
            virtual void vf0c8();
            virtual void vf0d0();
            virtual void vf0d8();
            virtual void vf0e0();
            virtual void vf0e8();
            virtual void vf0f0();
            virtual void vf0f8();
            virtual void vf100();
            virtual void vf108();
            virtual void vf110();
            virtual void vf118();
            virtual void vf120();
            virtual void vf128();
            virtual void vf130();
            virtual void vf138();
            virtual void vf140();
            virtual void vf148();
            virtual void vf150();
            virtual void vf158();
            virtual void vf160();
            virtual void vf168();
            virtual void vf170();
            virtual void vf178();
            virtual void vf180();
            virtual void vf188();
            virtual void vf190();
            virtual void vf198();
            virtual void vf1a0();
            virtual void vf1a8();
            virtual void vf1b0();
            virtual void vf1b8();
            virtual void vf1c0();
            virtual void vf1c8();
            virtual void vf1d0();
            virtual void vf1d8();
            virtual void vf1e0();
            virtual void vf1e8();
            virtual void vf1f0();
            virtual void vf1f8();
            virtual void vf200();
            virtual void vf208();
            virtual SwfInfo* GetSwfInfo() const;
        };

        struct MovieLink2
        {
            void* unk00[10];
            MovieDataSource* pData;
        };

        struct MovieLink1
        {
            void* unk00[2];
            MovieLink2* pLink;
        };

        class Movie
        {
        public:
            virtual void vf00();

            void* unk08;
        };

        class MovieImpl : public Movie, public StateBag
        {
        public:
            MovieLink1* pLink;
        };

        class MoviePreloadTask : public Task
        {
        public:
            MoviePreloadTask(MovieImpl* pmovieRoot, const String& url, bool stripped, bool quietOpen);

            void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
            void operator delete(void* p);

            void* unk10[8];
        };

        class LoadQueueEntry
        {
        public:
            void* unk00[3];
            String URL;
            unsigned unk20;
            bool QuietOpen;
        };

        // stand-in without virtuals: the derived ctor stores its own vftable by hand
        class LoadQueueEntryMT
        {
        public:
            LoadQueueEntryMT(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot);

            const void* const* vfptr;
            void* unk08[2];
            MovieImpl* pMovieImpl;
            void* unk20;
        };

        namespace AS3
        {
            class LoadQueueEntry : public GFx::LoadQueueEntry
            {
            };

            class LoadQueueEntryMT_LoadMovie : public LoadQueueEntryMT
            {
            public:
                LoadQueueEntryMT_LoadMovie(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot);

                Ptr<MoviePreloadTask> pPreloadTask;
                bool CharSwitched;
                unsigned BytesLoaded;
                bool FirstFrameLoaded;
            };

            // src: PC_PDB_2019 0x142060a70
            LoadQueueEntryMT_LoadMovie::LoadQueueEntryMT_LoadMovie(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot)
                : LoadQueueEntryMT(pqueueEntry, pmovieRoot), pPreloadTask((vfptr = DAT_142eb1fd8, (MoviePreloadTask*)0)), CharSwitched(false), FirstFrameLoaded(false)
            {
                BytesLoaded = 0;
                bool stripped = false;
                MovieDataSource* pdata = pMovieImpl->pLink->pLink->pData;
                if (pdata)
                    stripped = ((pdata->GetSwfInfo()->GetSWFFlags() >> 4) & 1) != 0;
                pPreloadTask = *new MoviePreloadTask(pMovieImpl, pqueueEntry->URL, stripped, pqueueEntry->QuietOpen);
                pMovieImpl->GetTaskManager()->AddTask(pPreloadTask);
            }
        }
    }
}
}   // namespace f4m_142060a70
