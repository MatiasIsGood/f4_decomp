// src/f4staging/f4blk_142200000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <windows.h>

// @f4 0x142202070
namespace f4m_142202070 {
// src: PC_PDB_2019 0x142202070 (function name, parameter names, the local resData)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    class MemoryHeap;

    // src: PDB 1.10.155 (member and Store_Release; volatile as the PDB declares it)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        // a volatile store is a release store under MSVC
        void Store_Release(T val) { Value = val; }

        volatile T Value;
    };

    // src: PDB 1.10.155 (base, constructor, conversion)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }

        operator T*() const { return this->Value; }
    };

    template <class T>
    T* Construct(void* p)
    {
        return ::new (p) T();
    }

    // src: PDB 1.10.155 (classes RefCountImplCore, RefCountImpl, RefCountBaseStatImpl, RefCountBase)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();

        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template RefCountBaseStatImpl)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template RefCountBase)
    template <class OwnerT, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer; the pointer assignment, operator->)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Obj* operator->() const { return pObject; }

        const Ptr<Obj>& operator=(Obj* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        Obj* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class Font: size 0x38, the base and the fields behind it)
        class Font : public RefCountBase<Font, 75>
        {
        public:
            virtual ~Font();

            uint8_t unknown010[0x28];
        };
    }

    namespace GFx
    {
        class LoadStates;
        class ResourceBindData;

        // src: PDB 1.10.155 (member, constructors, assignment)
        class ResourceId
        {
        public:
            ResourceId() : Id(0x40000) {} // the literal is the game's default value; the PDB lists no enumerator for it
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            ResourceId operator=(const ResourceId& src)
            {
                Id = src.Id;
                return *this;
            }

            unsigned long Id;
        };

        // src: PDB 1.10.155 (members, HandleType, GetBindIndex)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ~ResourceHandle();

            unsigned int GetBindIndex() const { return BindIndex; }

            HandleType HType;
            uint8_t unknown004[0x4];
            union
            {
                unsigned int BindIndex;
                uint64_t unknown008[0x1];
            };
        };

        // src: PDB 1.10.155 (members, constructors, destructor, interface slots)
        class ResourceData
        {
        public:
            class DataInterface
            {
            public:
                virtual ~DataInterface();
                virtual void AddRef(void* handle);
                virtual void Release(void* handle);
                virtual bool CreateResource(void* handle, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pheap) const = 0;
            };

            ResourceData()
            {
                pInterface = 0;
                hData = 0;
            }

            ResourceData(DataInterface* pki, void* hk)
            {
                if (pki)
                {
                    pki->AddRef(hk);
                }
                pInterface = pki;
                hData = hk;
            }

            ~ResourceData()
            {
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
            }

            ResourceData& operator=(const ResourceData& src)
            {
                if (src.pInterface)
                {
                    src.pInterface->AddRef(src.hData);
                }
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
                pInterface = src.pInterface;
                hData = src.hData;
                return *this;
            }

            DataInterface* pInterface;
            void* hData;
        };

        // src: PDB 1.10.155 (base, CreateResource)
        class FontResourceCreator : public ResourceData::DataInterface
        {
        public:
            virtual bool CreateResource(void* handle, ResourceBindData* pbindData, LoadStates* pls, MemoryHeap* pheap) const;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceDataNode
        {
            ResourceData Data;
            unsigned int BindIndex;
            AtomicPtr<ResourceDataNode> pNext;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct FontDataUseNode
        {
            FontDataUseNode() : BindIndex(0) {}

            ResourceId Id;
            Ptr<Render::Font> pFontData;
            unsigned int BindIndex;
            AtomicPtr<FontDataUseNode> pNext;
        };

        // src: PDB 1.10.155 (members, OverflowAlloc)
        class DataAllocator
        {
        public:
            // rounds the request up to pointer size and takes it from the current block when it fits
            void* Alloc(size_t bytes)
            {
                bytes = (bytes + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
                if (bytes <= BytesLeft)
                {
                    void* block = pCurrent;
                    pCurrent += bytes;
                    BytesLeft -= bytes;
                    return block;
                }
                return OverflowAlloc(bytes);
            }

            uint8_t* pCurrent;
            size_t BytesLeft;
            uint8_t unknown010[0x10];

        private:
            void* OverflowAlloc(size_t bytes);
        };

        // src: PDB 1.10.155 (class MovieDataDef)
        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (members)
            struct DefBindingData
            {
                uint8_t unknown000[0x20];
                AtomicPtr<FontDataUseNode> pFonts;
                FontDataUseNode* pFontsLast;
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;
            };

            // src: PDB 1.10.155 (class, base, member TagMemAllocator); the path allocator pointer behind it is one gap
            class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
            {
            public:
                DataAllocator TagMemAllocator;
                uint8_t unknown030[0x8];
            };

            // src: PDB 1.10.155 (class, base, members BindData, AddNewResourceHandle, AllocMovieDefClass)
            class LoadTaskData : public LoadTaskDataBase
            {
            public:
                ResourceHandle AddNewResourceHandle(ResourceId rid);

                template <class T>
                T* AllocMovieDefClass()
                {
                    return Construct<T>(TagMemAllocator.Alloc(sizeof(T)));
                }

                uint8_t unknown038[0xc8];
                DefBindingData BindData;
            };
        };

        // src: PDB 1.10.155 (members, AddDataResource)
        class LoadProcess
        {
        public:
            ResourceHandle AddDataResource(ResourceId rid, const ResourceData& resData);
            ResourceHandle AddFontDataResource(ResourceId rid, Render::Font* pfontData);

            uint8_t unknown000[0x38];
            Ptr<MovieDataDef::LoadTaskData> pLoadData;
            uint8_t unknown040[0x33c];
            unsigned int ResourceDataCount;
            unsigned int FontDataCount;
            uint8_t unknown384[0x14];
            ResourceDataNode* pResourceData;
            uint8_t unknown3a0[0x8];
            FontDataUseNode* pFontData;
        };

        // src: PC_PDB_2019 0x142201f60
        // @f4-second-body 0x142201f60
        ResourceHandle LoadProcess::AddDataResource(ResourceId rid, const ResourceData& resData)
        {
            ResourceHandle handle = pLoadData->AddNewResourceHandle(rid);
            MovieDataDef::DefBindingData& binding = pLoadData->BindData;

            ResourceDataNode* node = pLoadData->AllocMovieDefClass<ResourceDataNode>();
            if (node)
            {
                node->Data = resData;
                node->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pResourceData)
                {
                    pResourceData = node;
                }

                // append to the end of the shared list
                if (!binding.pResourceNodes)
                {
                    binding.pResourceNodes.Store_Release(node);
                }
                else
                {
                    binding.pResourceNodesLast->pNext.Store_Release(node);
                }
                binding.pResourceNodesLast = node;

                ResourceDataCount++;
            }
            return handle;
        }

        // static_inst (src: PDB 1.10.155), the font resource creator's one static instance, which the shared map does not name:
        // read through its placeholder at its single use, after the human form was tried first
        extern FontResourceCreator DAT_14386d1b8;

        // src: PC_PDB_2019 0x142202070
        ResourceHandle LoadProcess::AddFontDataResource(ResourceId rid, Render::Font* pfontData)
        {
            ResourceData resData(&DAT_14386d1b8, pfontData);
            ResourceHandle handle = AddDataResource(rid, resData);

            FontDataUseNode* fontNode = pLoadData->AllocMovieDefClass<FontDataUseNode>();
            if (fontNode)
            {
                MovieDataDef::DefBindingData& binding = pLoadData->BindData;

                fontNode->Id = rid;
                fontNode->pFontData = pfontData;
                fontNode->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pFontData)
                {
                    pFontData = fontNode;
                }

                // append to the end of the shared list
                if (!binding.pFonts)
                {
                    binding.pFonts.Store_Release(fontNode);
                }
                else
                {
                    binding.pFontsLast->pNext.Store_Release(fontNode);
                }
                binding.pFontsLast = fontNode;

                FontDataCount++;
            }
            return handle;
        }
    }
}
}   // namespace f4m_142202070

// @f4 0x1422021c0
namespace f4m_1422021c0 {
namespace Scaleform
{
    class AllocInfo;
    class MemoryHeap;
}

// src: PC_PDB_2019 0x1422021c0 (function name, class names)
// src: PDB 1.10.155 (parameter and local names, members, layouts, slots, enumerators)
namespace Scaleform
{
    class AllocInfo;
    class String;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its slots up to Free)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64 arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(unsigned __int64 arena) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64 arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(unsigned __int64 limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info) = 0;
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, unsigned __int64 newSize) = 0;
        virtual void Free(void* memory) = 0;

        uint8_t unknown008[0xc0];
    };

    // src: PDB 1.10.155 (operator new and delete in a heap)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size, (const AllocInfo*)0); }
        static void operator delete(void* memory, MemoryHeap* heap) { heap->Free(memory); }
    };

    // src: PDB 1.10.155 (member, the destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (virtual AddRef, Release)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (class Memory, the global heap pointer)
    class Memory
    {
    public:
        static MemoryHeap* pGlobalHeap;
    };

    // src: PDB 1.10.155 (base, the plain class operator delete)
    template <class TBaseImpl, int Id>
    class RefCountBaseStatImpl : public TBaseImpl
    {
    public:
        static void operator delete(void* p) { Memory::pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (base)
    template <class TImpl, int Id>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Id>
    {
    };


    // src: PDB 1.10.155 (member and Store_Release; volatile as the PDB declares it)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        // a volatile store is a release store under MSVC
        void Store_Release(T newValue) { Value = newValue; }

        volatile T Value;
    };

    // src: PDB 1.10.155 (base, constructor, conversion)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }

        operator T*() const { return this->Value; }
    };

    // src: PDB 1.10.155 (placement-construction helper)
    // the library declares this helper forced-inline
    template <class T>
    __forceinline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    // src: PDB 1.10.155 (member, the reference constructor, the destructor, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

    private:
        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (partial stand-in: the size and the reference-counted layout only)
        class TextureManager : public RefCountImpl
        {
        public:
            uint8_t unknown010[0xa0];
        };

        // src: PDB 1.10.155 (base)
        class ImageBase : public NewOverrideBase<2>, public RefCountVImpl
        {
        };

        // src: PDB 1.10.155 (base, virtual Release through the base)
        class Image : public ImageBase
        {
        public:
            uint8_t unknown010[0x18];
        };

        // src: PDB 1.10.155 (base)
        class ImageSource : public ImageBase
        {
        };

        // src: PDB 1.10.155 (base, member, constructor)
        class WrapperImageSource : public ImageSource
        {
        public:
            WrapperImageSource(Image* pimage);

            Ptr<Image> pDelegate;   // 10
        };
    }

    namespace GFx
    {
        class FileOpener;
        class Log;
        class Movie;
        class MovieBindProcess;
        class URLBuilder;
        class ResourceBindData;
        class ImageFileHandlerRegistry;
        class LoadStates;
        struct ImageCreateExportInfo;

        // src: PDB 1.10.155 (member, copy constructor)
        class ResourceId
        {
        public:
            ResourceId(const ResourceId& other) : Id(other.Id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (ResourceUse, members, AddRef, Release)
        class Resource : public NewOverrideBase<2>
        {
        public:
            enum ResourceUse
            {
                Use_None = 0,
                Use_Bitmap = 1,
                Use_Gradient = 2,
                Use_FontTexture = 3,
                Use_SoundSample = 4,
                Use_TypeCode_Mask = 0xff
            };

            virtual ~Resource();

            void AddRef();
            void Release();

            int RefCount;
            uint8_t unknown00c[0x4];
            void* pLib;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ImageResource : public Resource
        {
        public:
            ImageResource(Render::Image* pimage, ResourceUse use);

            uint8_t unknown018[0x50];
        };

        // src: PDB 1.10.155 (HandleType, members, the destructor)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            unsigned int GetBindIndex() const { return BindIndex; }

            HandleType HType;
            unsigned int unknown004;
            union
            {
                unsigned int BindIndex;
                Resource* pResource;
            };
        };

        // src: PDB 1.10.155 (members, the constructors, the destructor)
        class ResourceData
        {
        public:
            class DataInterface
            {
            public:
                virtual ~DataInterface() {}
                virtual void AddRef(void* hdata);
                virtual void Release(void* hdata);
                virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls,
                                            MemoryHeap* pbindHeap) const = 0;
            };

            ResourceData() : pInterface(0), hData(0) {}

            ResourceData(DataInterface* pki, void* hk)
            {
                if (pki)
                    pki->AddRef(hk);
                pInterface = pki;
                hData = hk;
            }

            ~ResourceData()
            {
                if (pInterface)
                    pInterface->Release(hData);
            }

            ResourceData& operator=(const ResourceData& src)
            {
                if (src.pInterface)
                {
                    src.pInterface->AddRef(src.hData);
                }
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
                pInterface = src.pInterface;
                hData = src.hData;
                return *this;
            }

            DataInterface* pInterface;
            void* hData;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceDataNode
        {
            ResourceData Data;
            unsigned int BindIndex;
            AtomicPtr<ResourceDataNode> pNext;
        };

        // src: PDB 1.10.155 (members, OverflowAlloc)
        class DataAllocator
        {
        public:
            // rounds the request up to pointer size and takes it from the current block when it fits
            void* Alloc(size_t bytes)
            {
                bytes = (bytes + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
                if (bytes <= BytesLeft)
                {
                    void* block = pCurrent;
                    pCurrent += bytes;
                    BytesLeft -= bytes;
                    return block;
                }
                return OverflowAlloc(bytes);
            }

            uint8_t* pCurrent;
            size_t BytesLeft;
            uint8_t unknown010[0x10];

        private:
            void* OverflowAlloc(size_t size);
        };

        // src: PDB 1.10.155 (CreateType, members, constructor)
        class ImageCreateInfo
        {
        public:
            enum CreateType
            {
                Create_Protocol = 0,
                Create_FileImage = 1,
                Create_ExportImage = 2,
                Create_SourceImage = 3
            };

            ImageCreateInfo(CreateType type, MemoryHeap* heap, unsigned int imageUse,
                                          Resource::ResourceUse resourceUse)
                : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse), pLog(0), pFileOpener(0),
                  pIFHRegistry(0), pMovie(0)
            {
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

        // src: PDB 1.10.155 (base, StateType, member)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_None = 0,
                State_ImageCreator = 14
            };

            virtual ~State() {}

            StateType SType;
        };

        // src: PDB 1.10.155 (base, LoadStage, member, slots)
        class ImageCreator : public State
        {
        public:
            enum LoadStage
            {
                Stage_Load = 0,
                Stage_Bind = 1
            };

            ImageCreator(Render::TextureManager* ptextureManager = 0);

            virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
            virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
            virtual Render::Image* LoadExportedImage(const ImageCreateExportInfo& info, const String& url);
            virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
            virtual RefCountImpl* GetBindKey(LoadStage stage);

            Ptr<Render::TextureManager> pTextureManager;   // 18
        };

        // src: PDB 1.10.155 (base, CreateResource, CreateImageResourceData)
        class ImageResourceCreator : public ResourceData::DataInterface
        {
        public:
            static ResourceData CreateImageResourceData(Render::ImageSource* pimage);

        private:
            virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* pls,
                                        MemoryHeap* pbindHeap) const;
        };

        // src: PDB 1.10.155 (base, members)
        class MovieDefBindStates : public RefCountImpl
        {
        public:
            Ptr<FileOpener> pFileOpener;
            Ptr<URLBuilder> pURLBulider;
            Ptr<ImageCreator> pImageCreator;
            uint8_t unknown028[0x28];
        };

        // src: PDB 1.10.155 (base, members, GetLoadTimeImageCreator)
        class LoadStates : public RefCountImpl
        {
        public:
            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const
            {
                ImageCreator* pkeyImageCreator = 0;
                if (!(loadConstants & 0x80) && pBindStates->pImageCreator)
                    pkeyImageCreator = pBindStates->pImageCreator.GetPtr();
                return pkeyImageCreator;
            }

            Ptr<MovieDefBindStates> pBindStates;
            uint8_t unknown018[0x78];
        };

        // src: PDB 1.10.155 (partial stand-in: the nested load-task data types only)
        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (members)
            struct DefBindingData
            {
                uint8_t unknown000[0x30];
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;
            };

            // src: PDB 1.10.155 (pHeap, GetHeap, AddResource, AddNewResourceHandle, AllocMovieDefClass)
            class LoadTaskData
            {
            public:
                void AddResource(ResourceId rid, Resource* pres);
                ResourceHandle AddNewResourceHandle(ResourceId rid);
                MemoryHeap* GetHeap() const { return pHeap; }
                MemoryHeap* GetImageHeap();

                template <class T>
                T* AllocMovieDefClass()
                {
                    return Construct<T>(TagMemAllocator.Alloc(sizeof(T)));
                }

                uint8_t unknown000[0x10];
                DataAllocator TagMemAllocator;
                uint8_t unknown030[0x8];
                MemoryHeap* pHeap;
                uint8_t unknown040[0xc0];
                DefBindingData BindData;
            };
        };

        // src: PDB 1.10.155 (base, member)
        class Task : public RefCountImpl
        {
        public:
            virtual ~Task();
            virtual void Execute() = 0;
            virtual void OnAbandon(bool abandone);

            uint8_t unknown010[0x8];
        };

        // src: PDB 1.10.155 (base, member)
        class LoaderTask : public Task
        {
        public:
            Ptr<LoadStates> pLoadStates;   // 18
        };

        // src: PDB 1.10.155 (the destructor, IsVerboseActionErrors)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();
            virtual bool IsVerboseActionErrors() const;
        };

        // src: PDB 1.10.155 (bases, members, AddResource, AddDataResource, GetLoadHeap)
        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot = 0,
                LS_LoadingSprite = 1,
                LS_LoadState_Count = 2
            };

            void AddImageResource(ResourceId rid, Render::ImageSource* pimage);

            void AddResource(ResourceId rid, Resource* pres)
            {
                if (LoadState == LS_LoadingRoot)
                    pLoadData->AddResource(rid, pres);
            }

            ResourceHandle AddDataResource(ResourceId rid, const ResourceData& resData);
            MemoryHeap* GetLoadHeap() const { return pLoadData->GetHeap(); }

            unsigned int ParseFlags;
            Ptr<MovieBindProcess> pBindProcess;
            Ptr<MovieDataDef::LoadTaskData> pLoadData;
            uint8_t unknown040[0x328];
            unsigned int LoadFlags;
            unsigned int ImportIndex;
            uint8_t unknown370[0xc];
            unsigned int ResourceDataCount;
            uint8_t unknown380[0x18];
            ResourceDataNode* pResourceData;
            uint8_t unknown3a0[0x18];
            LoadStateType LoadState;
            uint8_t unknown3c0[0x60];
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        // The image-resource data interface of CreateImageResourceData: its function-local
        // static inst, which the game inlines here, written out as the compiler generates it
        // (guard bit, construction, registration), because the checker binds only placeholders.
        extern unsigned int DAT_14657eb58;   // guard bit of 'inst' (src: PDB 1.10.155)
        extern ImageResourceCreator DAT_14657eb50;   // 'inst' (src: PDB 1.10.155)
        void FUN_142c01730();   // the dynamic atexit destructor for 'inst' (src: PDB 1.10.155)

        ResourceData ImageResourceCreator::CreateImageResourceData(Render::ImageSource* pimage)
        {
            if ((DAT_14657eb58 & 1) == 0)
            {
                DAT_14657eb58 |= 1;
                new (&DAT_14657eb50) ImageResourceCreator();
                atexit(FUN_142c01730);
            }

            if (pimage)
                return ResourceData(static_cast<ResourceData::DataInterface*>(&DAT_14657eb50), pimage);
            else
                return ResourceData();
        }


        // @f4-second-body 0x142201f60
        ResourceHandle LoadProcess::AddDataResource(ResourceId rid, const ResourceData& resData)
        {
            ResourceHandle handle = pLoadData->AddNewResourceHandle(rid);
            MovieDataDef::DefBindingData& binding = pLoadData->BindData;

            ResourceDataNode* node = pLoadData->AllocMovieDefClass<ResourceDataNode>();
            if (node)
            {
                node->Data = resData;
                node->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pResourceData)
                {
                    pResourceData = node;
                }

                // append to the end of the shared list
                if (!binding.pResourceNodes)
                {
                    binding.pResourceNodes.Store_Release(node);
                }
                else
                {
                    binding.pResourceNodesLast->pNext.Store_Release(node);
                }
                binding.pResourceNodesLast = node;

                ResourceDataCount++;
            }
            return handle;
        }

        // src: PC_PDB_2019 0x1422021c0
        void LoadProcess::AddImageResource(ResourceId rid, Render::ImageSource* pimage)
        {
            if (!pimage)
                return;

            if (ImageCreator* keyCreator = pLoadStates->GetLoadTimeImageCreator(LoadFlags))
            {
                ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, GetLoadHeap(), 1,
                                            Resource::Use_Bitmap);
                Ptr<Render::Image> image = *keyCreator->CreateImage(icreateInfo, pimage);
                Ptr<ImageResource> imageResource = *new (icreateInfo.pHeap) ImageResource(image.GetPtr(), Resource::Use_Bitmap);
                AddResource(rid, imageResource.GetPtr());
            }
            else
            {
                ImageCreateInfo icreateInfo(ImageCreateInfo::Create_FileImage, GetLoadHeap(), 1,
                                            Resource::Use_Bitmap);
                ImageCreator imgCr;
                Ptr<Render::Image> image = *imgCr.CreateImage(icreateInfo, pimage);
                Ptr<Render::WrapperImageSource> wrapper =
                    *new (icreateInfo.pHeap) Render::WrapperImageSource(image.GetPtr());
                ResourceData rdata = ImageResourceCreator::CreateImageResourceData(wrapper);
                AddDataResource(rid, rdata);
            }
        }
    }
}
}   // namespace f4m_1422021c0

// @f4 0x142202e80
namespace f4m_142202e80 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoadProcess.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ResourceCount (GFx/GFx_ResourceHandle.h:222), pResources (GFx/GFx_ResourceHandle.h:223), Frozen (GFx/GFx_ResourceHandle.h:232).
// src: PC_PDB_2019 0x142202e80
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
    inline operator T() const { return Value; }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
};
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
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T>
class ConstructorCPP
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    static int __stdcall   CompareNoCase(const char* a, const char* b);
};
class StringLH : public String
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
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
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
    friend class ResourceWeakLib;
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ResourceKey  GetKey()                        ;
};
class ResourceReport
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph;
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic               = 0x0001,
        FF_Bold                 = 0x0002,
        FF_BoldItalic           = FF_Bold | FF_Italic,
        FF_Style_Mask           = FF_BoldItalic,
        FF_DeviceFont           = 0x0010,
        FF_NativeHinting        = 0x0020,
        FF_NotResolved          = 0x0040,
        FF_RasterOnly           = 0x0080,
        FF_CodePage_Mask        = 0x0300,
        FF_CodePage_Unicode     = 0x0000,
        FF_CodePage_Ansi        = 0x0100,
        FF_CodePage_ShiftJis    = 0x0200,
        FF_CreateFont_Mask     = FF_Style_Mask | FF_CodePage_Mask,
        FF_GlyphShapesStripped  = 0x1000,
        FF_HasLayout            = 0x2000,
        FF_WideCodes            = 0x4000,
        FF_PixelAligned         = 0x8000,
        FF_DistanceFieldAlpha   = 0x10000
    };
    bool MatchSubstituteFont(Font *fd) const
    {
        return MatchFont(fd->GetName(), fd->GetCreateFontFlags());
    }
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
    virtual bool IsHintedVectorGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual const TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const ;
    virtual void*       GetTextureGlyphData() const ;
    virtual void        SetTextureGlyphData(void*) ;
    virtual float GetTextureGlyphHeight() const ;
    virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned glyphIndex) const = 0;
    virtual bool GetTemporaryGlyphShape(unsigned glyphIndex, unsigned hintedSize, GlyphShape* shape);
    virtual bool GetGlyphRaster(unsigned glyphIndex, unsigned hintedSize, GlyphRaster* raster);
    virtual int         GetCharValue(unsigned glyphIndex) const ;
    virtual unsigned    GetGlyphShapeCount() const ;
    virtual bool        HasVectorOrRasterGlyphs() const ;
    unsigned    GetFontFlags() const { return Flags; }
    unsigned    GetCreateFontFlags() const { return Flags & FF_CreateFont_Mask; }
    void        SetNotResolvedFlag()        { Flags |= FF_NotResolved; }
    static bool __stdcall MatchFontFlags_Static(unsigned fontFlags, unsigned matchFlags)
    {
        unsigned matchMask= (matchFlags & FF_DeviceFont) | ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0);
        unsigned ourFlags = fontFlags & (FF_Style_Mask | matchMask);
        unsigned flags    = matchFlags & (FF_Style_Mask | FF_DeviceFont | FF_CodePage_Mask);
        return (ourFlags == flags);
    }
    bool MatchFontFlags(unsigned matchFlags) const
    {
        return MatchFontFlags_Static(GetFontFlags(), matchFlags);
    }
    bool MatchFont(const char* name, unsigned matchFlags) const
    {
        return (MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name));
    }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};
}}
namespace Scaleform {
namespace GFx {
class   ImageFileHandlerRegistry;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ParseControl : public State
{
};
class ProgressHandler : public State
{
};
class ZlibSupportBase : public State
{
};
class ASSupport : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
class Loader : public StateBag
{
    class LoaderImpl*   pImpl;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
class LogState : public State, public LogBase<LogState>
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    volatile unsigned               ResourceCount;
    ResourceBindData* volatile      pResources;
    mutable Lock                    ResourceLock;
    volatile bool                   Frozen;
public:
    void            GetResourceData_Locked(ResourceBindData *pdata, unsigned index) const;
    inline void     GetResourceData(ResourceBindData *pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
};
class ResourceData
{
public:
    typedef void*   DataHandle;
    class DataInterface
    {
    };
};
}}
namespace Scaleform { namespace GFx {
class TaskManager : public State
{
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::Font;
class FontResource : public Resource
{
public:
    FontResource(Font *pfont, ResourceBinding* pbinding);
private:
    Ptr<Font>               pFont;
    ResourceBinding*        pBinding;
    ResourceKey             FontKey;
    SInt16 LowerCaseTop;
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct FontDataUseNode
{
    ResourceId      Id;
    Ptr<Font>       pFontData;
    unsigned        BindIndex;
    AtomicPtr<FontDataUseNode> pNext;
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
    public:
        FontDataUseNode*    GetFirstFont() const            { return BindData.pFonts; }
    };
    Ptr<LoadTaskData>  pData;
    FontDataUseNode*    GetFirstFont() const     { return pData->GetFirstFont(); }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class LoadStates : public RefCountBase<LoadStates, Stat_Default_Mem>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState>           pLog;
    Ptr<ParseControl>       pParseControl;
    Ptr<ProgressHandler>    pProgressHandler;
    Ptr<TaskManager>        pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ZlibSupportBase>    pZlibSupport;
    Ptr<ASSupport>          pAS2Support;
    Ptr<ASSupport>          pAS3Support;
    Ptr<ResourceWeakLib>    pWeakResourceLib;
    Ptr<LoaderImpl>         pLoaderImpl;
    String                  RelativePath;
    bool                    ThreadedLoading;
    Array<Ptr<MovieDefImpl> > SubstituteFontMovieDefs;
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    const ResourceBinding&  GetResourceBinding() const { return pBindData->ResourceBinding; }
};
}}
namespace Scaleform {
namespace GFx {
class FontResourceCreator : public ResourceData::DataInterface
{
    typedef ResourceData::DataHandle DataHandle;
    virtual bool    CreateResource(DataHandle hdata, ResourceBindData *pbindData,
                                   LoadStates *plp, MemoryHeap* pbindHeap) const;
};
}}
namespace Scaleform { namespace GFx {
bool   FontResourceCreator::CreateResource(DataHandle hdata, ResourceBindData *pbindData,
                                              LoadStates *pls, MemoryHeap *pbindHeap) const
{
    Font *pfd = (Font*) hdata;
    Array<Ptr<MovieDefImpl> >& fontDefs = pls->SubstituteFontMovieDefs;
    for(unsigned ifontDef=0; ifontDef<fontDefs.GetSize(); ifontDef++)
    {
        MovieDefImpl*    pdefImpl = fontDefs[ifontDef];
        FontDataUseNode* psourceFont =
            pdefImpl->GetDataDef()->GetFirstFont();
        for(; psourceFont != 0; psourceFont = psourceFont->pNext)
        {
            Font *psourceFontData = psourceFont->pFontData;
            if (psourceFontData->GetGlyphShapeCount() > 0)
            {
                if (pfd->MatchSubstituteFont(psourceFontData))
                {
                    pdefImpl->GetResourceBinding().
                        GetResourceData(pbindData, psourceFont->BindIndex);
                    return 1;
                }
            }
        }
    }
    if (!pfd->HasVectorOrRasterGlyphs() && pfd->GetName())
    {
        pfd->SetNotResolvedFlag();
    }
    if (!pbindData->pResource)
    {
        pbindData->pResource = *new(pbindHeap) FontResource(pfd, pbindData->pBinding);
    }
    return pbindData->pResource ? 1 : 0;
}
}}
}   // namespace f4m_142202e80
