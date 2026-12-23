// src/f4staging/f4blk_142200000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422035d0
namespace f4m_1422035d0 {
// src: PC_PDB_2019 0x1422035d0 (function name, class names)
// src: PDB 1.10.155 (parameter and local names, members, layouts, slots, helper names)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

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
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (operator new and delete in a heap)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size); }
        static void operator delete(void* memory, MemoryHeap* heap) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (member, GetPtr); a holder that owns one reference
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        explicit Ptr(T* owned) : pObject(owned) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        // takes over the reference the caller holds
        Ptr& operator=(T* owned)
        {
            if (pObject)
                pObject->Release();
            pObject = owned;
            return *this;
        }

        template <class U>
        Ptr& operator=(const Ptr<U>& other)
        {
            if (other.GetPtr())
                other.GetPtr()->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.GetPtr();
            return *this;
        }

        T* GetPtr() const { return pObject; }

    private:
        T* pObject;
    };

    // src: PDB 1.10.155 (GetGlobalLog)
    class Log
    {
    public:
        static Log* FUN_1421afab0();   // Log::GetGlobalLog (src: PDB 1.10.155)
    };

    namespace Render
    {
        class ImageSource;

        // src: PDB 1.10.155 (first slots)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };
    }

    namespace GFx
    {
        class FileOpener;
        class ImageFileHandlerRegistry;
        class Movie;
        class ResourceLibBase;
        class ResourceBinding;

        // src: PDB 1.10.155 (base, members, AddRef, Release)
        class Resource : public NewOverrideBase<2>
        {
        public:
            enum ResourceUse
            {
                Use_None = 0,
                Use_Bitmap = 1
            };

            virtual ~Resource();

            void AddRef();
            void Release();

            long RefCount;
            ResourceLibBase* pLib;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ImageResource : public Resource
        {
        public:
            ImageResource(Render::Image* image, ResourceUse use = Use_Bitmap);

            uint8_t unknown018[0x50];
        };

        // src: PDB 1.10.155 (members, constructor, SetStates)
        class ImageCreateInfo
        {
        public:
            enum CreateType
            {
                Create_Protocol = 0,
                Create_FileImage = 1
            };

            ImageCreateInfo(CreateType type, MemoryHeap* heap, unsigned int use, Resource::ResourceUse resourceUse)
                : Type(type), pHeap(heap), Use(use), RUse(resourceUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
            {
            }

            void SetStates(Log* log, FileOpener* opener, ImageFileHandlerRegistry* registry)
            {
                pFileOpener = opener;
                pLog = log;
                pIFHRegistry = registry;
            }

            CreateType Type;
            MemoryHeap* pHeap;
            unsigned int Use;
            Resource::ResourceUse RUse;
            Log* pLog;
            FileOpener* pFileOpener;
            ImageFileHandlerRegistry* pIFHRegistry;
            Movie* pMovie;
        };

        // src: PDB 1.10.155 (slots up to CreateImage)
        class ImageCreator
        {
        public:
            virtual ~ImageCreator();
            virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const void* url);
            virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
        };

        // src: PDB 1.10.155 (members, GetLog)
        class LogState
        {
        public:
            Log* GetLog() const { return pLog ? pLog : Log::FUN_1421afab0(); }

            uint8_t unknown000[0x20];
            Log* pLog;
        };

        // src: PDB 1.10.155 (members)
        class MovieDefBindStates
        {
        public:
            uint8_t unknown000[0x10];
            FileOpener* pFileOpener;
            void* pURLBulider;
            ImageCreator* pImageCreator;
        };

        // src: PDB 1.10.155 (members, GetLog, GetFileOpener, GetImageFileHandlerRegistry, GetBindStates)
        class LoadStates
        {
        public:
            Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
            FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
            ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
            MovieDefBindStates* GetBindStates() const { return pBindStates; }

            uint8_t unknown000[0x10];
            MovieDefBindStates* pBindStates;
            LogState* pLog;
            uint8_t unknown020[0x18];
            ImageFileHandlerRegistry* pImageFileHandlerRegistry;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (base slot 0, CreateResource)
        class ImageResourceCreator
        {
        public:
            virtual ~ImageResourceCreator();

        private:
            virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pbindHeap) const;
        };

        bool ImageResourceCreator::CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pbindHeap) const
        {
            Render::ImageSource* source = static_cast<Render::ImageSource*>(hdata);

            // describe a file image made in the bind heap
            ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, pbindHeap, 0, Resource::Use_None);
            icreateInfo.SetStates(pls->GetLog(), pls->GetFileOpener(), pls->GetImageFileHandlerRegistry());
            icreateInfo.pHeap = pbindHeap;

            ImageCreator* creator = pls->GetBindStates()->pImageCreator;
            if (!creator)
                return false;

            Ptr<Render::Image> image;
            if (creator)
                image = creator->CreateImage(icreateInfo, source);
            if (!image.GetPtr())
                return false;

            Ptr<ImageResource> res(new (pbindHeap) ImageResource(image.GetPtr()));
            if (!res.GetPtr())
                return false;

            // the bind data takes its own reference to the new resource
            pbindData->pResource = res;
            return true;
        }
    }
}
}   // namespace f4m_1422035d0
