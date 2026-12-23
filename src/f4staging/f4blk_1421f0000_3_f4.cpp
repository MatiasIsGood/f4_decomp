// src/f4staging/f4blk_1421f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1421f36e0
namespace f4m_1421f36e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::DefBindingData::~DefBindingData
// src: PC_PDB_2019 0x1421f36e0
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733).

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void  Slot10() {}
    virtual void  Slot11() {}
    virtual void  Free(void* p);                    // +0x60
};

template<class T>
class AtomicPtr
{
public:
    T* volatile Value;
    inline AtomicPtr() { Value = 0; }
    inline T* Load_Acquire() const { return Value; }
    inline T* operator -> () const { return this->Load_Acquire(); }
    inline operator T* () const { return this->Load_Acquire(); }
    inline T* operator = (T* val) { Value = val; return val; }
};

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        long  RefCount;
        char  Data[1];
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)3);
        return u.pData;
    }
    ~String() { GetData()->Release(); }
};

class StringLH : public String {};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
};

template<class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) pObject->Release(); }
};

struct AllocatorLH_Symbol;

template<class T>
struct ArrayLH
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    ~ArrayLH()
    {
        DestructArray(Data, Size);
        DAT_146577eb0->Free(Data);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

namespace GFx {

class Font : public RefCountVImpl {};
struct ResourceId { unsigned Id; };

class ResourceData
{
public:
    class DataInterface
    {
    public:
        virtual ~DataInterface() { }
        virtual void AddRef(void* hdata) { }
        virtual void Release(void* hdata) { }
    };
protected:
    DataInterface* pInterface;
    void*          hData;
public:
    ~ResourceData()
    {
        if (pInterface)
            pInterface->Release(hData);
    }
};

struct FrameBindData;
class ImportData;

class ImportData
{
public:
    struct Symbol
    {
        String   SymbolName;
        int      CharacterId;
        unsigned BindIndex;
    };

    ArrayLH<Symbol> Imports;
    StringLH        SourceUrl;
    unsigned        Frame;
    unsigned        ImportIndex;
    AtomicPtr<ImportData> pNext;
};

struct ResourceDataNode
{
    ResourceData      Data;
    unsigned          BindIndex;
    AtomicPtr<ResourceDataNode> pNext;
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
    unsigned            Frame;
    unsigned            BytesLoaded;
    unsigned            FontCount;
    unsigned            ImportCount;
    unsigned            ResourceCount;
    ImportData*         pImportData;
    FontDataUseNode*    pFontData;
    ResourceDataNode*   pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};

class MovieDataDef
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>   pFrameData;
        FrameBindData*             pFrameDataLast;
        AtomicPtr<ImportData>      pImports;
        ImportData*                pImportsLast;
        AtomicPtr<FontDataUseNode> pFonts;
        FontDataUseNode*           pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*          pResourceNodesLast;

        ~DefBindingData();
    };
};

MovieDataDef::DefBindingData::~DefBindingData()
{
    // Destroy bind frames.
    FrameBindData* pframeData = pFrameData;
    pFrameData = 0;
    while (pframeData)
    {
        FrameBindData* pframeNext = pframeData->pNextFrame;
        pframeData = pframeNext;
    }

    // Destroy imports.
    while (pImports)
    {
        ImportData* pimport = pImports;
        pImports = pImports->pNext;
        pimport->~ImportData();
    }

    // Destroy bind data.
    while (pResourceNodes)
    {
        ResourceDataNode* pnode = pResourceNodes;
        pResourceNodes = pResourceNodes->pNext;
        pnode->~ResourceDataNode();
    }

    // Destroy fonts data nodes.
    while (pFonts)
    {
        FontDataUseNode* pnode = pFonts;
        pFonts = pFonts->pNext;
        pnode->~FontDataUseNode();
    }
}

}}
}   // namespace f4m_1421f36e0

// @f4 0x1421f39f0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f39f0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca290[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void Release();
        virtual void vf48();
        virtual void vf50();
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
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    public:
        void operator delete(void* p) { DAT_146577eb0->Free(p); }
    };

    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { DAT_146577eb0->Free(p); }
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

    template <class C>
    class AutoPtr
    {
    public:
        ~AutoPtr()
        {
            if (pObject)
            {
                if (Owner)
                {
                    Owner = false;
                    delete pObject;
                }
                pObject = 0;
            }
            Owner = false;
        }

        C* pObject;
        bool Owner;
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            volatile long RefCount;
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    class Lock
    {
    public:
        ~Lock();
        void DoLock() const { ::EnterCriticalSection(&cs); }
        void Unlock() const { ::LeaveCriticalSection(&cs); }

        mutable CRITICAL_SECTION cs;
    };

    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock, bool doLock)
            {
                pLock = 0;
                if (doLock)
                {
                    pLock = plock;
                    pLock->DoLock();
                }
            }
            ~Locker()
            {
                if (pLock)
                    pLock->Unlock();
            }

            Lock* pLock;
        };
    };
    template <class T>
    struct ConstructorMov
    {
        static void DestructArray(T* prange, UPInt count);
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class T, int SID>
    struct AllocatorLH_Mov
    {
        static void DestructArray(T* prange, UPInt count) { ConstructorMov<T>::DestructArray(prange, count); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ~ArrayLH() { AllocatorLH<T, SID>::Free(Data); }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH_Mov : public NewOverrideBase<SID>
    {
    public:
        ~ArrayLH_Mov()
        {
            AllocatorLH_Mov<T, SID>::DestructArray(Data, Size);
            AllocatorLH_Mov<T, SID>::Free(Data);
        }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();

        void* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned BindIndex;
            };
        };

        // HashUncachedLH<ResourceId, ResourceHandle, FixedSizeHash<ResourceId> > (inlined clear)
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Free()
                {
                    Value.~ResourceHandle();
                    NextInChain = -2;
                }

                SPInt NextInChain;
                ResourceId Key;
                ResourceHandle Value;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
            };

            ~ResourceHash() { Clear(); }
            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Free();
                    }
                    AllocatorLH<ResourceId, 2>::Free(pTable);
                    pTable = 0;
                }
            }
            Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

            TableType* pTable;
        };

        typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NamedFrameNode;
        typedef HashSetBase<NamedFrameNode, NamedFrameNode::NodeHashF, NamedFrameNode::NodeAltHashF, AllocatorLH<unsigned int, 2>,
                            HashsetCachedNodeEntry<NamedFrameNode, NamedFrameNode::NodeHashF> >
            NamedFrameHash;
        typedef StringLH_HashNode<ResourceHandle, String::NoCaseHashFunctor> ExportNode;
        typedef HashSetBase<ExportNode, ExportNode::NodeHashF, ExportNode::NodeAltHashF, AllocatorLH<ResourceHandle, 2>,
                            HashsetCachedNodeEntry<ExportNode, ExportNode::NodeHashF> >
            ExportHash;
        typedef HashNode<ResourceId, StringLH, FixedSizeHash<ResourceId> > InvExportNode;
        typedef HashSetBase<InvExportNode, InvExportNode::NodeHashF, InvExportNode::NodeAltHashF, AllocatorLH<ResourceId, 2>,
                            HashsetCachedNodeEntry<InvExportNode, InvExportNode::NodeHashF> >
            InvExportHash;

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            ~PathAllocator();

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            ~DataAllocator()
            {
                while (pAllocations)
                {
                    void* pnext = *reinterpret_cast<void**>(pAllocations);
                    DAT_146577eb0->Free(pAllocations);
                    pAllocations = pnext;
                }
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            struct ExporterInfoImpl
            {
                ~ExporterInfoImpl()
                {
                    if (pCodeOffsets)
                        DAT_146577eb0->Free(pCodeOffsets);
                }

                StringLH Prefix;
                StringLH SWFName;
                unsigned* pCodeOffsets;
                UPInt CodeOffsetsSize;
                UPInt CodeOffsetsCap;
            };

            char Data[0x50];
            ExporterInfoImpl mExporterInfo;
            char Pad[8];
        };

        class MovieDef;
        class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        };

        class TimelineDef
        {
        public:
            class Frame
            {
            public:
                void DestroyTags();

                void* pTagPtrList;
                UPInt TagCount;
            };
        };

        class MovieDataDef
        {
        public:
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
                ~DefBindingData();

                void* Data[8];
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                class ResourceLocker
                {
                public:
                    ResourceLocker(const LoadTaskData* ptaskData)
                    {
                        pTaskData = 0;
                        if (ptaskData->LoadState < LS_LoadFinished)
                        {
                            pTaskData = ptaskData;
                            pTaskData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pTaskData)
                            pTaskData->ResourceLock.Unlock();
                    }

                    const LoadTaskData* pTaskData;
                };

                ~LoadTaskData();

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
                Ptr<Resource> pExtMovieDef;
                ResourceHash Resources;
                ExportHash Exports;
                InvExportHash InvExports;
                Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2> Playlist;
                ArrayLH<TimelineDef::Frame, 2> InitActionList;
                int InitActionsCnt;
                NamedFrameHash NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH_Mov<SceneInfo, 2> > Scenes;
            };
        };

        // src: PC_PDB_2019 0x1421f39f0
        MovieDataDef::LoadTaskData::~LoadTaskData()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142eca290;

            {
                ResourceLocker lock(this);

                for (unsigned i = 0; i < Playlist.Size; i++)
                    Playlist.Data[i].DestroyTags();
                for (unsigned i = 0; i < InitActionList.Size; i++)
                    InitActionList.Data[i].DestroyTags();

                if (pPathAllocator)
                    delete pPathAllocator;
                if (pMetadata)
                {
                    DAT_146577eb0->Free(pMetadata);
                    pMetadata = 0;
                }

            }
        }
    }
}
}   // namespace f4m_1421f39f0
#pragma pop_macro("SF_NOVTABLE")
