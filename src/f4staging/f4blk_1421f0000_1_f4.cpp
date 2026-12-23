// src/f4staging/f4blk_1421f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1421f11d0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f11d0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDefImpl::BindTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca368[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const DAT_142eca278[];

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
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class ShapeMeshProvider;
    }

    namespace GFx
    {
        class MovieDefImpl;
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
        };

        class ResourceBinding
        {
        public:
            ResourceBinding(MemoryHeap* pheap);
            void SetOwnerDefImpl(MovieDefImpl* powner)
            {
                Lock::Locker lock(&ResourceLock);
                pOwnerDefImpl = powner;
            }

            MemoryHeap* pHeap;
            unsigned ResourceCount;
            void* pResources;
            Lock ResourceLock;
            bool Frozen;
            MovieDefImpl* pOwnerDefImpl;
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            struct LoadTaskData
            {
                char Pad[72];
                String FileURL;
                unsigned FileBytes;
            };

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
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual unsigned GetLoadingFrame() const;

            const char* GetFileURL() const { return pData->FileURL.ToCStr(); }

            char Pad[48];
            MovieDataType MovieType;
            LoadTaskData* pData;
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(DAT_142eca278), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDefImpl
        {
        public:
            class SF_NOVTABLE BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded);

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                MovieDefImpl* pDefImpl_Unsafe;
                unsigned LoadFlags;
                ResourceBinding mResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264> ImportSourceMovies;
                Lock ImportSourceLock;
                ArrayLH<Ptr<MovieDefImpl>, 264> ResourceImports;
                HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, 2> BoundShapeMeshProviders;
                volatile unsigned BindState;
                Ptr<LoadUpdateSync> pBindUpdate;
                volatile unsigned BindingFrame;
                volatile unsigned long BytesLoaded;
                volatile bool BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421f11d0
        MovieDefImpl::BindTaskData::BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded)
            : RefCountBase<BindTaskData, 2>(DAT_142eca368), pHeap(pheap), pDataDef(pdataDef), pDefImpl_Unsafe(pdefImpl), mResourceBinding(pheap)
        {
            mResourceBinding.SetOwnerDefImpl(pdefImpl);
            LoadFlags = loadFlags;
            BindingCanceled = false;
            BindingFrame = 0;
            BytesLoaded = 0;
            BindState = 0;

            if (pdataDef->MovieType != MovieDataDef::MT_Image || !LoaderImpl::IsProtocolImage(pdataDef->GetFileURL()))
                pBindUpdate = *new LoadUpdateSync();

            if (fullyLoaded)
            {
                BindingFrame = pDataDef->GetLoadingFrame();
                BytesLoaded = pDataDef->pData->FileBytes;
            }
        }
    }
}
}   // namespace f4m_1421f11d0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f1600
namespace f4m_1421f1600 {
// src: PC_PDB_2019 0x1421f1600
// Scaleform/GFx/GFx_MovieDef.cpp: the key of a loaded movie data definition (file name, modify time, file opener
// and image creator).

namespace Scaleform
{
    class RefCountVImpl;
}

void FUN_14210ebf0(Scaleform::RefCountVImpl* object);   // Scaleform::RefCountVImpl::AddRef (not bound yet)
void FUN_14210ec90(Scaleform::RefCountVImpl* object);   // Scaleform::RefCountVImpl::Release (not bound yet)
extern const void* const DAT_142eca730[];               // GFxMovieDataDefFileKeyData vtable

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String();
        void operator=(const char* pstr);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;          // 08
    };

    // src: Scaleform (RefCountVImpl: AddRef/Release of virtually released objects)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef() { FUN_14210ebf0(this); }
        void Release() { FUN_14210ec90(this); }
    };

    // src: Scaleform (Ptr<C>)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

namespace GFx
{
    // src: PC_PDB_2019 (reduced)
    class FileOpener : public RefCountVImpl
    {
    };

    // src: PC_PDB_2019 (reduced)
    class ImageCreator : public RefCountVImpl
    {
    };

    // src: Scaleform (RefCountBase<C, Stat>); the final class's vtable has no name in the map, so the store the
    // compiler makes once the bases are built is written here.
    template <class C, int Stat>
    class __declspec(novtable) RefCountBase : public RefCountImplCore
    {
    public:
        RefCountBase() { *reinterpret_cast<const void* const**>(this) = DAT_142eca730; }
    };

    // src: PC_PDB_2019
    class __declspec(novtable) GFxMovieDataDefFileKeyData : public RefCountBase<GFxMovieDataDefFileKeyData, 2>
    {
    public:
        GFxMovieDataDefFileKeyData(const char* pfilename, __int64 modifyTime, FileOpener* pfileOpener,
                                   ImageCreator* pimageCreator);

        String FileName;                    // 10
        Ptr<FileOpener> pFileOpener;        // 18
        __int64 ModifyTime;                 // 20
        Ptr<ImageCreator> pImageCreator;    // 28
    };

    GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData(const char* pfilename, __int64 modifyTime,
                                                           FileOpener* pfileOpener, ImageCreator* pimageCreator)
    {
        FileName = pfilename;
        ModifyTime = modifyTime;
        pFileOpener = pfileOpener;
        pImageCreator = pimageCreator;
    }
}
}
}   // namespace f4m_1421f1600

// @f4 0x1421f16e0
namespace f4m_1421f16e0 {
extern void* DAT_142eca8b0;

namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore
{
public:
    RefCountImpl() { *reinterpret_cast<void**>(this) = &DAT_142eca8b0; }
};

namespace GFx {

class Resource
{
public:
    void AddRef();
};

class MovieDataDef : public Resource
{
};

class MovieDefBindStates
{
public:
    void FUN_14210ebf0();
    void AddRef() { FUN_14210ebf0(); }
};

}

template <class C>
class Ptr
{
public:
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    C* pObject;
};

namespace GFx {

class __declspec(novtable) GFxMovieDefImplKey : public RefCountImpl
{
public:
    GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates);

    Ptr<MovieDataDef> pDataDef;
    Ptr<MovieDefBindStates> pBindStates;
};

// src: PC_PDB_2019 0x1421f16e0
GFxMovieDefImplKey::GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates)
    : pDataDef(pdataDef), pBindStates(pbindStates)
{
}

}
}
}   // namespace f4m_1421f16e0

// @f4 0x1421f18f0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f18f0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca290[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const DAT_142eca278[];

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
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        void AddRef();
        void Release();
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(C& robj) : pObject(&robj) {}
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };


    class StringLH : public String
    {
    public:
        StringLH(const char* pdata);
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    template <class T>
    class AutoPtr
    {
    public:
        AutoPtr() : pObject(0), Owner(true) {}

        T* pObject;
        bool Owner;
    };

    template <class K, class V>
    class HashUncachedLH
    {
    public:
        HashUncachedLH() : pTable(0) {}

        void* pTable;
    };

    template <int StatType>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* pheap);
        void operator delete(void* p);
    };

    namespace Render
    {
        class SF_NOVTABLE ShapeDataInterface : public RefCountBase<ShapeDataInterface, 2>
        {
        public:
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };
    }

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };

        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                IdType_InternalConstant = 0x10000,
                IdType_GradientImage = 0x50000
            };

            ResourceId(unsigned id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class CharacterDef : public Resource
        {
        public:
            enum
            {
                CharId_EmptyMovieClip = ResourceId::IdType_InternalConstant | 1,
                CharId_EmptyTextField = ResourceId::IdType_InternalConstant | 2,
                CharId_EmptyButton = ResourceId::IdType_InternalConstant | 3,
                CharId_EmptyShape = ResourceId::IdType_InternalConstant | 4
            };
        };

        class MovieDataDef;

        class SpriteDef : public CharacterDef
        {
        public:
            SpriteDef(MovieDataDef* pdataDef);
            void InitEmptyClipDef();

            char Pad[0x58];
        };

        class TextFieldDef : public CharacterDef
        {
        public:
            TextFieldDef();
            void InitEmptyTextDef();

            char Pad[0x88];
        };

        class ButtonDef : public CharacterDef
        {
        public:
            ButtonDef();

            char Pad[0x58];
        };

        class ShapeDataBase : public Render::ShapeDataInterface
        {
        public:
            enum EmptyShape
            {
                Empty_Shape
            };

            ShapeDataBase(EmptyShape);

            const unsigned char* Paths;
            unsigned char Flags;
        };

        class ConstShapeNoStyles : public ShapeDataBase
        {
        public:
            ConstShapeNoStyles() : ShapeDataBase(Empty_Shape) {}
            virtual ~ConstShapeNoStyles();
        };

        class SwfShapeCharacterDef : public CharacterDef
        {
        public:
            SwfShapeCharacterDef(ShapeDataBase* shapeData);

            char Pad[0x28];
        };

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            PathAllocator(unsigned pageSize = 0x2000);

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            DataAllocator(MemoryHeap* pheap) : pHeap(pheap)
            {
                pAllocations = 0;
                pCurrent = 0;
                BytesLeft = 0;
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            MovieHeaderData();

            char Data[128];
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(DAT_142eca278), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDef : public Resource
        {
        };
        struct FrameBindData;
        struct ImportData;
        struct FontDataUseNode;
        struct ResourceDataNode;

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            struct DefBindingData
            {
                AtomicPtr<FrameBindData> pFrameData;
                FrameBindData* pFrameDataLast;
                AtomicPtr<ImportData> pImports;
                ImportData* pImportsLast;
                AtomicPtr<FontDataUseNode> pFonts;
                FontDataUseNode* pFontsLast;
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;

                DefBindingData() : pFrameDataLast(0), pImportsLast(0), pFontsLast(0), pResourceNodesLast(0) {}
            };

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                LoadTaskDataBase(MemoryHeap* pheap) : TagMemAllocator(pheap), pPathAllocator(0) {}

                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            struct Frame
            {
                void* pTagPtrList;
                UPInt TagCount;
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap);

                void AddResource(ResourceId rid, Resource* pres);

                MemoryHeap* pHeap;
                Ptr<MemoryHeap> pImageHeap;
                StringLH FileURL;
                MovieHeaderData Header;
                unsigned FileAttributes;
                unsigned char* pMetadata;
                unsigned MetadataSize;
                MovieLoadState LoadState;
                unsigned LoadingFrame;
                volatile bool LoadingCanceled;
                unsigned TagCount;
                Ptr<LoadUpdateSync> pFrameUpdate;
                DefBindingData BindData;
                unsigned ResIndexCounter;
                Lock ResourceLock;
                Ptr<MovieDef> pExtMovieDef;
                HashUncachedLH<ResourceId, void*> Resources;
                HashLH<String, void*, 2> Exports;
                HashLH<ResourceId, StringLH, 2> InvExports;
                Lock PlaylistLock;
                ArrayLH<Frame, 2> Playlist;
                ArrayLH<Frame, 2> InitActionList;
                int InitActionsCnt;
                HashLH<String, unsigned, 2> NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH<SceneInfo, 2> > Scenes;
            };

            char Pad[48];
            MovieDataType MovieType;
        };

        // src: PC_PDB_2019 0x1421f18f0
        MovieDataDef::LoadTaskData::LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap)
            : LoadTaskDataBase(pheap), pHeap((*reinterpret_cast<const void* const**>(this) = DAT_142eca290, pheap)), FileURL(purl),
              GradientIdGenerator(ResourceId::IdType_GradientImage)
        {
            FileAttributes = 0;
            pMetadata = 0;
            MetadataSize = 0;
            pPathAllocator = new (pHeap) PathAllocator();
            LoadState = LS_Uninitialized;
            LoadingFrame = 0;
            TagCount = 0;
            LoadingCanceled = false;
            ResIndexCounter = 0;
            InitActionsCnt = 0;

            if (pdataDef->MovieType != MT_Image || !LoaderImpl::IsProtocolImage(purl))
                pFrameUpdate = *new LoadUpdateSync();

            Ptr<SpriteDef> pemptySprite = *new (pHeap) SpriteDef(pdataDef);
            pemptySprite->InitEmptyClipDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyMovieClip), pemptySprite);

            Ptr<TextFieldDef> pemptyTextField = *new (pHeap) TextFieldDef();
            pemptyTextField->InitEmptyTextDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyTextField), pemptyTextField);

            Ptr<ButtonDef> pemptyButton = *new (pHeap) ButtonDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyButton), pemptyButton);

            Ptr<SwfShapeCharacterDef> pemptyShape = *new (pHeap) SwfShapeCharacterDef(Ptr<ShapeDataBase>(*new (pHeap) ConstShapeNoStyles()));
            AddResource(ResourceId(CharacterDef::CharId_EmptyShape), pemptyShape);
        }
    }
}
}   // namespace f4m_1421f18f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f1dc0
namespace f4m_1421f1dc0 {
extern void* DAT_142eca480;

namespace Scaleform {

class MemoryHeap {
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
    virtual void* Alloc(size_t size, void* pinfo = 0);
    virtual void vf58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

class RefCountVImpl {
public:
    void AddRef();
};

class RefCountNTSImpl {
public:
    virtual void vf00();
    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src) {
        if (src.pObject) {
            src.pObject->AddRef();
        }
        pObject = src.pObject;
    }

    Ptr<C>& operator=(C* psrc) {
        if (pObject) {
            pObject->Release();
        }
        pObject = psrc;
        return *this;
    }

    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];
    };

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    String();
    ~String() {
        DataDesc* pdata = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
        if (_InterlockedDecrement(&pdata->RefCount) == 0) {
            DAT_146577eb0->Free(pdata);
        }
    }
};

class Log;

namespace GFx {

class LoadStates;
class MovieDefImpl;
class MovieDataDef;
class FrameBindData;
class ImagePacker;
class MovieDefBindStates;
class LogState;
class TempBindData;
class ImageFileHandlerRegistry;
class FileOpenerBase;
class ImageCreator;
class ResourceId {
public:
    uint32_t Id;
    ResourceId(uint32_t id) : Id(id) {}
};

class ImageCreateInfo {
public:
    uint32_t Type;
    uint32_t pad04;
    MemoryHeap* pHeap;
    uint32_t Use;
    uint32_t RUse;
    Log* pLog;
    FileOpenerBase* pFileOpener;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;
    void* pRenderSync;
    uint64_t unk38;
    uint64_t unk40;
    String ExportName;
    uint64_t unk50;

    ImageCreateInfo(uint32_t type)
        : Type(type), pHeap(0), Use(1), RUse(1), pLog(0),
          pFileOpener(0), pImageFileHandlerRegistry(0), pRenderSync(0) {}

    void SetStates(Log* plog, FileOpenerBase* pfo, ImageFileHandlerRegistry* pifhr) {
        pLog = plog;
        pFileOpener = pfo;
        pImageFileHandlerRegistry = pifhr;
    }
};

class Task {
public:
    enum TaskId {
        Id_MovieBind = 0x20003
    };
};

class LoaderTask {
public:
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    LoaderTask(LoadStates* pls, Task::TaskId id);
};

class LoaderImpl {
public:
    struct LoadStackItem {
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };
};

class ImagePacker : public RefCountNTSImpl {
public:
    virtual void SetBindData(void* pbindData);
};

class ImagePackParamsBase {
public:
    virtual void vf00();
    virtual void vf08();
    virtual ImagePacker* Begin(ResourceId* pidGen, ImageCreator* pcreator, ImageCreateInfo* pinfo);
};

class MovieDataDef {
public:
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80();
    virtual uint32_t GetSWFFlags();
};

class MovieDefBindStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    FileOpenerBase* pFileOpener;
    uint64_t unk18;
    ImageCreator* pImageCreator;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ImagePackParamsBase* pImagePackParams;
};

class LogState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Log* pLog;
};

class LoadStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieDefBindStates* pBindStates;
    LogState* pLog;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;

    Log* GetLog() const;
};

class MovieDefImpl {
public:
    class BindTaskData : public RefCountVImpl {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        MovieDataDef* pDataDef;
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88();
    virtual MemoryHeap* GetHeap();

    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    uint64_t unk28; uint64_t unk30;
    Ptr<BindTaskData> pBindData;
};

class TempBindData {
public:
    uint64_t unk00;
    TempBindData() : unk00(0) {}
    void* operator new(size_t size) {
        return DAT_146577eb0->Alloc(size, 0);
    }
};

class LoaderTaskVtable : public LoaderTask {
public:
    LoaderTaskVtable(LoadStates* pls, Task::TaskId id) : LoaderTask(pls, id) {
        pVtable = &DAT_142eca480;
    }
};

class MovieBindProcess : public LoaderTaskVtable {
public:
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

    MovieBindProcess(LoadStates* pls, MovieDefImpl* pdefImpl, LoaderImpl::LoadStackItem* ploadStack);
};

}
}

extern Scaleform::Log* FUN_1421afab0();

inline Scaleform::Log* Scaleform::GFx::LoadStates::GetLog() const {
    if (pLog) {
        return pLog->pLog ? pLog->pLog : FUN_1421afab0();
    }
    return 0;
}

// src: PC_PDB_2019 0x1421f1dc0
Scaleform::GFx::MovieBindProcess::MovieBindProcess(Scaleform::GFx::LoadStates* pls,
                                                   Scaleform::GFx::MovieDefImpl* pdefImpl,
                                                   Scaleform::GFx::LoaderImpl::LoadStackItem* ploadStack)
    : LoaderTaskVtable(pls, Task::Id_MovieBind),
      pFrameBindData(0),
      GlyphTextureIdGen(0x90000),
      pImagePacker(),
      pBindData(pdefImpl->pBindData),
      pLoadStack(ploadStack)
{
    pDataDef = pBindData->pDataDef;
    Stripped = ((pDataDef->GetSWFFlags() >> 4) & 1) != 0;

    ImagePackParamsBase* ppackParams = pls->pBindStates->pImagePackParams;
    if (ppackParams && !Stripped) {
        ImageCreateInfo icreateInfo(2);
        ImageFileHandlerRegistry* pifhr = pls->pImageFileHandlerRegistry;
        FileOpenerBase* pfo = pls->pBindStates->pFileOpener;
        Log* plog = pls->GetLog();
        icreateInfo.SetStates(plog, pfo, pifhr);
        icreateInfo.pHeap = pdefImpl->GetHeap();

        ImageCreator* pcreator = pls->pBindStates->pImageCreator;
        pImagePacker = ppackParams->Begin(&GlyphTextureIdGen, pcreator, &icreateInfo);
        pImagePacker->SetBindData(pBindData);

        pTempBindData = new TempBindData();
    } else {
        pTempBindData = 0;
    }
}
}   // namespace f4m_1421f1dc0
