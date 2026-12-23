// src/f4staging/f4blk_1423b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423b7320
namespace f4m_1423b7320 {
// src: PC_PDB_2019 0x1423b7320 (function name, class names)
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

        String(const char* pdata);
        ~String() { GetData()->Release(); }
        void operator=(const String& src);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        class MovieDef
        {
        };

        class MovieDefImpl : public MovieDef
        {
        };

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

        class FontResource : public Resource
        {
        };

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

    template <>
    class Ptr<GFx::MovieDefImpl>
    {
    public:
        operator GFx::MovieDefImpl*() const { return pObject; }

        GFx::MovieDefImpl* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;

            ResourceBindData() : pBinding(0) {}
        };

        class MovieImpl
        {
        public:
            bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* presBindData, const String& symbol);
            bool RegisterFont(MovieDef* md, FontResource* fontRes);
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
            class Value;
            class VM;
            class Traits;
            class VMAbcFile;
            template <int> class RefCountCollector;

            namespace ClassTraits { class Traits; }
            namespace InstanceTraits { class Traits; }

            namespace Abc
            {
                // src: PDB 1.10.155 (members)
                class File
                {
                public:
                    const String& GetName() const { return Source; }

                    uint8_t unknown000[0x18];
                    String Source;
                };
            }
        }
    }

    template <>
    class Ptr<GFx::AS3::Abc::File>
    {
    public:
        GFx::AS3::Abc::File& operator*() const { return *pObject; }

        GFx::AS3::Abc::File* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            template <class> class SPtr;

            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            template <>
            class SPtr<InstanceTraits::Traits>
            {
            public:
                InstanceTraits::Traits& operator*() const { return *pObject; }

                InstanceTraits::Traits* pObject;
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

            // src: PDB 1.10.155 (slots, members)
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
                virtual unsigned int GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
                uint8_t unknown088[0x40];
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (member)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PDB 1.10.155 (members)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (base, members)
            class Class : public Object
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
                InstanceTraits::Traits& GetInstanceTraits() const { return GetClassTraits().GetInstanceTraits(); }

                uint8_t unknown040[0x10];
            };

            // src: PDB 1.10.155 (members, ErrorID)
            class VM
            {
            public:
                enum ErrorID
                {
                    eSWFHasInvalidData = 0x858
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d83e0(const Error& e);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, members)
            class ASVM : public VM
            {
            public:
                // src: PDB 1.10.155 (base, member)
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    uint8_t unknown020[0x150];
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File; }

                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            namespace Classes
            {
                namespace fl_text
                {
                    class Font : public Class
                    {
                    public:
                        void registerFont(const Value& result, Class* font);
                    };

                    void Font::registerFont(const Value& result, Class* font)
                    {
                        if (font && GetClassTraits().IsParentTypeOf(font->GetClassTraits()))
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            ASString className = font->GetInstanceTraits().GetQualifiedName(Traits::qnfWithDot);
                            VMAbcFile* file = font->GetTraits().GetFilePtr();
                            if (file)
                            {
                                const ASVM::AbcFileWithMovieDef& abcFile =
                                    static_cast<const ASVM::AbcFileWithMovieDef&>(file->GetAbcFile());
                                MovieDefImpl* movieDef = abcFile.pDefImpl;
                                ResourceBindData resBindData;
                                if (vm.GetMovieImpl()->FindExportedResource(movieDef, &resBindData,
                                                                             className.ToCStr()))
                                {
                                    if (resBindData.pResource.GetPtr() &&
                                        (resBindData.pResource->GetResourceType() & Resource::RT_Font))
                                    {
                                        FontResource* fontResource =
                                            static_cast<FontResource*>(resBindData.pResource.GetPtr());
                                        vm.GetMovieImpl()->RegisterFont(movieDef, fontResource);
                                    }
                                }
                            }
                        }
                        else
                        {
                            String name("unknown");
                            if (font)
                            {
                                VMAbcFile* file = font->GetTraits().GetFilePtr();
                                if (file)
                                {
                                    name = file->GetAbcFile().GetName();
                                }
                            }
                            VM& vm = GetVM();
                            vm.FUN_1420d83e0(VM::Error(VM::eSWFHasInvalidData, vm));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423b7320

// @f4 0x1423b7a70
namespace f4m_1423b7a70 {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    size_t HeapTypeBits;

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
    }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();
};

class ASStringManager {
public:
    char pad00[0x68];
    ASStringNode NullStringNode;

    ASStringNode* CreateStringNode(const char* pstr, size_t length);
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) {
        pNode = pnode;
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    ASString& operator=(const ASString& src) {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
    void SetNull() {
        ASStringNode* pnull = &pNode->pManager->NullStringNode;
        pnull->AddRef();
        pNode->Release();
        pNode = pnull;
    }
};

class TextField {
public:
    const String* GetRestrict() const;
};

namespace AS3 {

class StringManager {
public:
    char pad00[0x208];
    ASStringManager* pStringManager;

    ASStringNode* CreateStringNode(const String& str) {
        return pStringManager->CreateStringNode(str.ToCStr(), str.GetSize());
    }
};

class VM {
public:
    char pad00[0x10];
    StringManager* StringManagerRef;
};

namespace InstanceTraits {
class Traits {
public:
    char pad00[0x80];
    VM* pVM;
};
}

namespace Instances {
namespace fl_text {

class TextField {
public:
    char pad00[0x28];
    InstanceTraits::Traits* pTraits;
    char pad30[0x30];
    GFx::TextField* pTextField;

    void restrictGet(ASString& result);
};

// src: PC_PDB_2019 0x1423b7a70
void TextField::restrictGet(ASString& result) {
    const String* r = pTextField->GetRestrict();
    if (r) {
        StringManager* sm = pTraits->pVM->StringManagerRef;
        ASString tmp(sm->CreateStringNode(*r));
        result = tmp;
    } else {
        result.SetNull();
    }
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b7a70
