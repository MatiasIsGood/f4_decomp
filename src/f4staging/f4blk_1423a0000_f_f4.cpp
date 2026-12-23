// src/f4staging/f4blk_1423a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423af550
namespace f4m_1423af550 {
// src: PC_PDB_2019 0x1423af550 (function name, class names)
// src: PDB 1.10.155 (member names, parameter and local names, layouts, base classes, virtual slots, enum values)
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
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, HeapType, GetData)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    DAT_146577eb0->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String(const char* text);
        ~String() { GetData()->Release(); }
        void operator=(const String& src);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        class MovieDefImpl;

        class ResourceKey;
        class ResourceLibBase;
        class ResourceBinding;

        // src: PDB 1.10.155 (members, slots, ResourceType)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Font = 2,
                RT_TypeCode_Mask = 0xff00,
                RT_TypeCode_Shift = 8
            };

            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;

            void Release();
            ResourceType GetResourceType() const
            {
                return ResourceType((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
            }

            long RefCount;
            ResourceLibBase* pLib;
        };

        class FontResource;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::Resource>
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        GFx::Resource* operator->() const { return pObject; }
        GFx::Resource* GetPtr() const { return pObject; }

        GFx::Resource* pObject;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl
    {
    public:
        void FUN_14210ebf0();   // RefCountImpl::AddRef (src: PDB 1.10.155)
        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    namespace Render
    {
        class Font : public RefCountImpl
        {
        };
    }

    namespace GFx
    {
        template <class Owner>
        class LogBase;
        class LogState;

        // src: PDB 1.10.155 (base)
        class State : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (LogScriptWarning)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogScriptWarning(const char* format, ...) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };
    }

    // src: PDB 1.10.155 (member, destructor, conversion)
    template <>
    class Ptr<GFx::LogState>
    {
    public:
        __forceinline ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        __forceinline operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    // src: PDB 1.10.155 (member, operator=, conversion)
    template <>
    class Ptr<Render::Font>
    {
    public:
        __forceinline Ptr& operator=(Render::Font* p)
        {
            if (p)
            {
                p->FUN_14210ebf0();
            }
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
            pObject = p;
            return *this;
        }

        operator Render::Font*() const { return pObject; }

        Render::Font* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, member, GetFont)
        class FontResource : public Resource
        {
        public:
            Render::Font* GetFont() const { return pFont; }

            Ptr<Render::Font> pFont;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;

            ResourceBindData() : pBinding(0) {}
        };

        // src: PDB 1.10.155 (GetLogState)
        class StateBag
        {
        public:
            Ptr<LogState> GetLogState() const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class Movie;

        template <class Owner, int HeapId>
        class RefCountBase;

        // src: PDB 1.10.155 (base)
        template <>
        class RefCountBase<Movie, 327> : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x10];
        };

        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base, FindExportedResource)
        class MovieImpl : public Movie
        {
        public:
            bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* presBindData, const String& symbol);
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class VM;
            class Traits;
            template <int> class RefCountCollector;
            namespace InstanceTraits { class Traits; }
            namespace Instances { namespace fl { class Object; } }

            template <class> class SPtr;

            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            template <int> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (slots, members, IsUserDefined, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat
                {
                    qnfWithColons = 0,
                    qnfWithDot = 1
                };

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat format) const = 0;

                // bit 4 of the flags marks a class written in the movie's own script
                bool IsUserDefined() const { return (Flags & 0x10) != 0; }
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x48];
                __int64 Flags;
                uint8_t unknown078[0x8];
                VM* pVM;
                uint8_t unknown088[0x40];
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (members, GetTraits, GetInstanceTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                InstanceTraits::Traits& GetInstanceTraits() const
                {
                    return static_cast<InstanceTraits::Traits&>(GetTraits());
                }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class VM
            {
            };

            // src: PDB 1.10.155 (base, GetMovieImpl, GetLogState)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline LogState* GetLogState() const { return pMovieImpl->GetLogState(); }
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetMovieImpl, GetResourceMovieDef)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, members, slot 20)
                    class Font : public fl::Object
                    {
                    protected:
                        virtual bool CreateLibraryObject();

                    public:
                        Ptr<Render::Font> pFont;
                        ASString fontName;
                        ASString fontStyle;
                        ASString fontType;
                    };

                    bool Font::CreateLibraryObject()
                    {
                        if (!pFont)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            MovieDefImpl* movieDef = vm.GetResourceMovieDef(this);

                            // only a class the movie's script defines can name an exported font
                            if (movieDef && GetTraits().IsUserDefined())
                            {
                                ASString className = GetInstanceTraits().GetQualifiedName(Traits::qnfWithDot);

                                ResourceBindData resBindData;
                                if (!vm.GetMovieImpl()->FindExportedResource(movieDef, &resBindData,
                                                                                className.ToCStr()))
                                {
                                    MovieRoot* root = vm.GetMovieRoot();
                                    if (root->GetLogState())
                                    {
                                        root->GetLogState()->LogScriptWarning(
                                            "Attaching a font with class '%s' failed", className.ToCStr());
                                    }
                                    return false;
                                }

                                if (resBindData.pResource.GetPtr() &&
                                    (resBindData.pResource->GetResourceType() & Resource::RT_Font))
                                {
                                    pFont = static_cast<FontResource*>(resBindData.pResource.GetPtr())->GetFont();
                                }
                            }
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423af550
