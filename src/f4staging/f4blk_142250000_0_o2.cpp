// src/f4staging/f4blk_142250000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142250350
namespace f4m_142250350 {
struct RefCounted_142255760;

struct Result_142250350;
struct Source_142250350;
struct Worker_142250350;
struct Owner_142250350;

struct Factory_142250350 {
    virtual void unk00_142250350() = 0; 
    virtual void unk08_142250350() = 0; 
    virtual void unk10_142250350() = 0; 
    virtual void unk18_142250350() = 0; 
    virtual void unk20_142250350() = 0; 
    virtual void unk28_142250350() = 0; 
    virtual void unk30_142250350() = 0; 
    virtual void unk38_142250350() = 0; 
    virtual void unk40_142250350() = 0; 
    virtual void unk48_142250350() = 0; 
    virtual void* create_142250350(uint32_t size, int zero) = 0; 
};

struct Accessor_142250350 {
    uint8_t unk00_142250350[0x40]; 
    Factory_142250350* factory; 
    void* parameter; 
};

struct Worker_142250350 {
    uint8_t unk00_142250350[0x10]; 
    Accessor_142250350* accessor; 
};

struct Subsystem_142250350 {
    uint8_t unk00_142250350[0x2d0]; 
    Worker_142250350* worker; 
};

struct Source_142250350 {
    uint8_t unk00_142250350[0x80]; 
    Subsystem_142250350* subsystem; 
};

struct Result_142250350 {
    uint32_t entries[1]; 
    uint8_t unk04_142250350[0x69]; 
    uint8_t selector; 
};

struct Owner_142250350 {
    uint8_t unk00_142250350[0x28]; 
    Source_142250350* source; 
    uint8_t unk30_142250350[0x30]; 
    Result_142250350* cached; 
};

Result_142250350* FUN_14205ec60(void* created, Worker_142250350* context, void* parameter, int zero, uint32_t* flags);
void FUN_14210ecb0(RefCounted_142255760*);
void FUN_142081360(void* target, Owner_142250350* owner);
void* FUN_1420a1cf0(Source_142250350* source);
void FUN_1420ce570(void* target, void* value);
void FUN_14207dbd0(Worker_142250350* worker, Result_142250350* cached);

Result_142250350* FUN_142250350(Owner_142250350* owner)
{
    if (owner->cached != 0)
        goto done;

    Worker_142250350* worker = owner->source->subsystem->worker;

    void* target;
    Result_142250350* result;

    void* created = worker->accessor->factory->create_142250350(0x160, 0);

    target = 0;
    if (created != 0) {
        uint32_t flags = 0x40000;
        void* parameter = worker->accessor->parameter;
        result = FUN_14205ec60(created, worker, parameter, 0, &flags);
    } else {
        result = (Result_142250350*)target;
    }

    Result_142250350* previous = owner->cached;
    if (previous != 0)
        FUN_14210ecb0((RefCounted_142255760*)previous);
    owner->cached = result;

    if (result != 0)
        target = &result->entries[result->selector];

    FUN_142081360(target, owner);
    FUN_1420ce570(target, FUN_1420a1cf0(owner->source));
    FUN_14207dbd0(worker, owner->cached);

done:
    return owner->cached;
}
}   // namespace f4m_142250350

// @f4 0x142250440
namespace f4m_142250440 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class ResourceId {
public:
    ResourceId(uint32_t id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    uint32_t Id;
};

struct CharacterCreateInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class DisplayObject : public RefCountNTSImpl {
public:
    uint32_t unk00[0x1b];
    uint8_t unk6c;
    uint8_t AvmObjOffset;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    MovieDefImpl* pMainMovieDef;
};

class ASSupport {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual DisplayObject* CreateCharacterInstance(MovieImpl* pmovieImpl, const CharacterCreateInfo& ccinfo, void* pparent, ResourceId rid, uint32_t type) = 0;
};

class ASMovieRootBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace AS3 {

class VMAppDomain;
class Traits {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    struct VM {
        uint64_t unk00[0x5a];
        ASMovieRootBase* pMovieRoot;
    };
    VM* pVM;

    VMAppDomain& GetAppDomain() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();
    uint64_t unk08, unk10, unk18, unk20;
    Traits* pTraits;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58;
    GFx::DisplayObject* pDispObj;
};

class Shape : public DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

} // namespace fl_display
} // namespace Instances

class AvmDisplayObj {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
    void SetAppDomain(VMAppDomain& appDomain);
};

namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x142250440
GFx::DisplayObject* Shape::CreateStageObject() {
    if (!pDispObj) {
        ASMovieRootBase* proot = pTraits->pVM->pMovieRoot;
        CharacterCreateInfo ccinfo = proot->pMovieImpl->pMainMovieDef->GetCharacterCreateInfo(ResourceId(0x10004));
        GFx::DisplayObject* pobj = proot->pASSupport->CreateCharacterInstance(
            proot->pMovieImpl, ccinfo, 0, ResourceId(0x10001), 1);

        if (pDispObj) {
            pDispObj->Release();
        }
        pDispObj = pobj;

        AvmDisplayObj* pavm = reinterpret_cast<AvmDisplayObj*>(pobj);
        if (pobj) {
            pavm = reinterpret_cast<AvmDisplayObj*>(&pobj->unk00[pobj->AvmObjOffset]);
        }
        pavm->AssignAS3Obj(this);
        pavm->SetAppDomain(pTraits->GetAppDomain());
    }
    return pDispObj;
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142250440

// @f4 0x142250520
namespace f4m_142250520 {
// src: PC_PDB_2019 0x142250520 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the assignment from a reference, which takes over a
    // reference the caller already holds)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr& operator=(ObjT& src)
        {
            if (pObject)
                pObject->Release();
            pObject = &src;
            return *this;
        }

        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (class, Release)
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    namespace GFx
    {
        class CharacterDef;
        class Resource;
        class MovieImpl;
        class MovieDefImpl;

        // src: PDB 1.10.155 (class, member Id, the constructors; the default id is the invalid-id literal 0x40000)
        class ResourceId
        {
        public:
            ResourceId() : Id(0x40000) {}
            ResourceId(const ResourceId& other) : Id(other.Id) {}
            ResourceId(unsigned long id) : Id(id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (struct, members, the default constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (class, GetCharacterCreateInfo); the members are one gap
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);

        private:
            unsigned char unknown000[0x40];
        };

        // src: PDB 1.10.155 (class, base, member AvmObjOffset); the members before it are one gap
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown000[0x6d];
            unsigned char AvmObjOffset;
            unsigned char unknown06e[2];
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, base, CreateCharacters)
        class Button : public InteractiveObject
        {
        public:
            void CreateCharacters();
        };

        // src: PDB 1.10.155 (class, the virtual slots up to CreateCharacterInstance; the first four named by the PDB, the types of
        // their parameters are incomplete here)
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void CreateMovie(void* memoryContext) = 0;
            virtual void CreateASIMEManager() = 0;
            virtual void CreateMemoryContext() = 0;
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* proot, const CharacterCreateInfo& ccinfo, InteractiveObject* parent,
                                                               ResourceId rid, int type) = 0;

            unsigned char unknown008[0x10];
        };

        // src: PDB 1.10.155 (class, members pMovieImpl and pASSupport, GetMovieImpl, GetASSupport); the members before them are one gap
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
            ASSupport* pASSupport;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }

            class Class;
            class VMAppDomain;
            class VMAbcFile;

            namespace Abc
            {
                // src: PDB 1.10.155 (class, the members are one gap)
                class File
                {
                    unsigned char unknown000[0x170];
                };
            }

            template <int Id>
            class RefCountCollector;

            // the character type of a button: a literal, the PDB lacks the enumerator
            namespace CharacterTypes
            {
                enum { Button = 6, EmptyButton = 0x10003 };
            }

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots, AddRef, Release); the
            // collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, the members up to the file pointer, GetFile)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

            private:
                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            // src: PDB 1.10.155 (class template, members Size and Pages, GetSize, Back, operator[]); the pages hold
            // sixty-four frames each
            template <class Elem, int PageBits>
            class ArrayPagedCC
            {
            public:
                unsigned __int64 GetSize() const { return Size; }
                Elem& operator[](unsigned __int64 i) const { return Pages[i >> PageBits][i & ((1u << PageBits) - 1)]; }
                Elem& Back() const { return (*this)[Size - 1]; }

                unsigned char unknown000[8];
                unsigned __int64 Size;
                unsigned __int64 NumPages;
                unsigned __int64 MaxPages;
                Elem** Pages;
            };

            // src: PDB 1.10.155 (class, member CallStack, GetCallStack, GetCurrCallFrame); the members between are gaps
            class VM
            {
            public:
                const ArrayPagedCC<CallFrame, 6>& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }

            private:
                unsigned char unknown000[0xe8];
                ArrayPagedCC<CallFrame, 6> CallStack;
                unsigned char unknown110[0x1c0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetResourceMovieDef, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                // the nested class holding the movie definition of a loaded file
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* obj) const;
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

            private:
                MovieRoot* pMovieRoot;
                unsigned char unknown2d8[0xf0];
            };

            // src: PDB 1.10.155 (class, member File; the base before it is one gap; GetAbcFile)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.GetPtr(); }

            private:
                unsigned char unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (class, members up to the application domain, SetAppDomain, AssignAS3Obj)
            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                }
            }

            class AvmDisplayObj
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* obj);
                void SetAppDomain(VMAppDomain& domain);
            };

            // the AS3 object of a stage object: the avm part lives a fixed number of words after the display object
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* obj)
            {
                if (!obj)
                    return 0;
                return reinterpret_cast<AvmDisplayObj*>(reinterpret_cast<unsigned*>(obj) + obj->AvmObjOffset);
            }

            // src: PDB 1.10.155 (class, base, member pVM, GetVM, GetAppDomain); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, member pTraits, GetVM, GetInstanceTraits)
                    class Object : public GASRefCountBase
                    {
                    public:
                        VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }
                        const Traits& GetInstanceTraits() const { return *pTraits.GetPtr(); }

                        SPtr<Traits> pTraits;

                    private:
                        unsigned char unknown030[0x10];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj, FindLibarySymbol, CreateStageObject); the members before
                    // the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        bool FindLibarySymbol(CharacterCreateInfo* ccinfo, MovieDefImpl* pdefImpl) const;

                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();

                        unsigned char unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[8];
                    };

                    // src: PDB 1.10.155 (class, base, CreateStageObject)
                    class SimpleButton : public DisplayObject
                    {
                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };

                    // written after the Scaleform GFx 4.3 source: makes the stage object of a button the first time it is wanted: the
                    // library symbol of the script class, else the empty button, bound to the movie definition of the running call frame (or of the
                    // resource when no code runs), instanced through the script support, tied to this script object and given its application domain
                    GFx::DisplayObject* SimpleButton::CreateStageObject()
                    {
                        if (!pDispObj.GetPtr())
                        {
                            ASVM& asvm = static_cast<ASVM&>(GetVM());
                            MovieRoot* proot = static_cast<const ASVM&>(GetVM()).GetMovieRoot();
                            MovieDefImpl* pdefImpl = asvm.GetResourceMovieDef(this);

                            if (pdefImpl)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                FindLibarySymbol(&ccinfo, pdefImpl);

                                if (!ccinfo.pCharDef)
                                {
                                    ccinfo = pdefImpl->GetCharacterCreateInfo(ResourceId(CharacterTypes::EmptyButton));

                                    if (GetVM().GetCallStack().GetSize() > 0)
                                    {
                                        const VMAbcFile& abcFile = GetVM().GetCurrCallFrame().GetFile();
                                        ccinfo.pBindDefImpl = static_cast<const ASVM::AbcFileWithMovieDef&>(abcFile.GetAbcFile()).pDefImpl.GetPtr();
                                    }
                                    else
                                        ccinfo.pBindDefImpl = pdefImpl;
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(proot->GetASSupport()->CreateCharacterInstance(
                                    proot->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterTypes::Button));
                                AvmDisplayObj* pAvmObj = ToAvmDisplayObj(pDispObj.GetPtr());
                                pAvmObj->AssignAS3Obj(this);
                                pAvmObj->SetAppDomain(GetInstanceTraits().GetAppDomain());
                                static_cast<Button*>(pDispObj.GetPtr())->CreateCharacters();
                            }
                        }
                        return pDispObj.GetPtr();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142250520

// @f4 0x1422506f0
namespace f4m_1422506f0 {
// src: PC_PDB_2019 0x1422506f0 (function name, local name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, virtual
// slots, the header helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, the destructor in slot 0)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (member, the assignment that takes over a reference, operator*, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        const Ptr& operator=(Pointee& object)
        {
            if (pObject)
                pObject->Release();
            pObject = &object;
            return *this;
        }

        Pointee& operator*() const { return *pObject; }
        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class); its range is a gap here
    template <class Element, int Id>
    class AllocatorPagedCC
    {
    private:
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, GetSize, At, Back)
    template <class Element, int Shift, int Growth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        const Element& At(unsigned __int64 index) const
        {
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        const Element& Back() const { return At(Size - 1); }

    private:
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Element** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Shift, int Growth, int Id>
    class ArrayPagedCC : public ArrayPagedBase<Element, Shift, Growth, AllocatorPagedCC<Element, Id> >
    {
    };

    namespace GFx
    {
        class MovieImpl;
        class MovieDefImpl;
        class CharacterDef;
        class Resource;
        class InteractiveObject;

        // src: PDB 1.10.155 (member, constructors)
        class ResourceId
        {
        public:
            // InvalidId (src: PDB 1.10.155)
            ResourceId() { Id = 0x40000; }
            explicit ResourceId(unsigned long id) { Id = id; }
            ResourceId(const ResourceId& source) { Id = source.Id; }

        private:
            unsigned long Id;
        };

        // src: PDB 1.10.155 (enumerator)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Sprite = 3
            };
        };

        // src: PDB 1.10.155 (members, constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (GetCharacterCreateInfo and its parameter)
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (base, member, GetAvmObjImpl): the Avm object sits AvmObjOffset 32-bit words into the
        // display object; the range this function does not touch is a gap
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown010[0x5d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (the destructor in slot 0, slot 4 CreateCharacterInstance); the other slots are named by
        // their vtable offsets
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movie, const CharacterCreateInfo& createInfo,
                                                               InteractiveObject* parent, ResourceId resourceId,
                                                               CharacterDef::CharacterDefType defType) = 0;
        };

        // src: PDB 1.10.155 (members, GetMovieImpl, GetASSupport); the base class's range is a gap here
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        // src: PDB 1.10.155 (the destructor in slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Abc
            {
                // src: PDB 1.10.155 (class)
                class File
                {
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile); the range this function does not touch is a gap
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File; }

            private:
                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (member, GetFile); the ranges this function does not touch are gaps
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

            private:
                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
                uint8_t unknown030[0x58];
            };

            // src: PDB 1.10.155 (slots, member); the slots are named by their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

            private:
                mutable Pointee* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (base, member, GetVM, GetAppDomain); the range this function does not touch is a gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (base, member, both GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base, GetInstanceTraits)
            class Instance : public Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() { return static_cast<InstanceTraits::Traits&>(GetTraits()); }
            };

            // src: PDB 1.10.155 (member, GetCallStack, GetCurrCallFrame); the range this function does not touch is a
            // gap
            class VM
            {
            public:
                typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;

                const CallStackType& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }

            private:
                uint8_t unknown000[0xe8];
                CallStackType CallStack;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member, FindLibarySymbol and its parameters, virtual slot 20); the
                    // slots this function does not call are named by their vtable offsets, the range it does not
                    // touch is a gap
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual void unknown018();
                        virtual void unknown020();
                        virtual void unknown028();
                        virtual void unknownVirtual030();
                        virtual void unknown038();
                        virtual void unknown040();
                        virtual void unknown048();
                        virtual void unknown050();
                        virtual void unknown058();
                        virtual void unknown060();
                        virtual void unknown068();
                        virtual void unknown070();
                        virtual void unknown078();
                        virtual void unknown080();
                        virtual void unknown088();
                        virtual void unknown090();
                        virtual void unknown098();
                        virtual GFx::DisplayObject* CreateStageObject();

                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const;

                    protected:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, CreateStageObject)
                    class Sprite : public DisplayObjectContainer
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };
                }
            }

            // src: PDB 1.10.155 (base, FindLibrarySymbolInAllABCs and its parameters)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                bool FindLibrarySymbolInAllABCs(const Instances::fl_display::DisplayObject* dobj,
                                                CharacterCreateInfo* pccinfo);
            };

            // src: PDB 1.10.155 (base, member, the nested AbcFileWithMovieDef, GetMovieRoot, GetResourceMovieDef and
            // its parameter); the base class's range is a gap here
            class ASVM : public VM
            {
            public:
                // src: PDB 1.10.155 (base, member); the base class's range is a gap here
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    uint8_t unknown000[0x170];
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

            private:
                uint8_t unknown110[0x1c0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (base, AssignAS3Obj, SetAppDomain and their parameters)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
                void SetAppDomain(VMAppDomain& appDomain);
            };

            // src: PDB 1.10.155 (ToAvmDisplayObj and its parameter)
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // The display object of this sprite, created on first use: the library symbol linked to its
                    // class, from its movie or from any movie's code, or else an empty movie clip bound to the movie
                    // of the code now running. It is then tied to this sprite and its application domain.
                    GFx::DisplayObject* Sprite::CreateStageObject()
                    {
                        if (!pDispObj)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            MovieRoot* root = vm.GetMovieRoot();

                            MovieDefImpl* movieDef = vm.GetResourceMovieDef(this);

                            if (movieDef)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                FindLibarySymbol(&ccinfo, movieDef);

                                if (!ccinfo.pCharDef)
                                {
                                    if (!root->FindLibrarySymbolInAllABCs(this, &ccinfo))
                                    {
                                        // the empty movie clip's internal character id
                                        ccinfo = movieDef->GetCharacterCreateInfo(ResourceId(0x10001));
                                        if (GetVM().GetCallStack().GetSize() > 0)
                                        {
                                            const VMAbcFile& file = GetVM().GetCurrCallFrame().GetFile();
                                            ccinfo.pBindDefImpl = static_cast<const ASVM::AbcFileWithMovieDef&>(
                                                file.GetAbcFile()).pDefImpl;
                                        }
                                        else
                                        {
                                            ccinfo.pBindDefImpl = movieDef;
                                        }
                                    }
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
                                    root->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterDef::Sprite));
                                AvmDisplayObj* avmObject = ToAvmDisplayObj(pDispObj);
                                avmObject->AssignAS3Obj(this);
                                avmObject->SetAppDomain(GetInstanceTraits().GetAppDomain());
                            }
                        }
                        return pDispObj;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422506f0

// @f4 0x142250910
namespace f4m_142250910 {
struct Item_142250910
{
    uint32_t flags;               
    uint8_t unk04[0x24];          
};

void FUN_1420c6b30(Item_142250910* item);
void FUN_1420c6890(Item_142250910* item);

void FUN_142250910(Item_142250910* items, uint64_t count)
{
    Item_142250910* item = &items[count - 1];

    if (count == 0)
        return;

    while (count != 0)
    {
        uint32_t flags = item->flags;
        if ((int)(flags & 0x1F) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
                FUN_1420c6b30(item);
            else
                FUN_1420c6890(item);
        }
        --item;
        --count;
    }
}
}   // namespace f4m_142250910

// @f4 0x1422509a0
namespace f4m_1422509a0 {
struct Object_1422509a0 {
    char pad00[0x78];
    void* pTarget;
};

void FUN_1422509b0(void* target);

void FUN_1422509a0(Object_1422509a0* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_1422509b0(target);
}
}   // namespace f4m_1422509a0

// @f4 0x1422509b0
namespace f4m_1422509b0 {
void FUN_1420c6790(__int64);          // ReleaseInternal
void FUN_1420d1b30(__int64, __int64); // SPtr<Object>::SetPtr
void FUN_1421aca00(__int64);          // ASStringNode::ReleaseNode
void FUN_14221f1a0(__int64, __int64, __int64, bool, bool);
void FUN_142220bc0(__int64, __int64, bool);
bool FUN_142222300(__int64, __int64, bool);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class ASStringNode  // src: PDB 1.10.155
{
public:
    char pad00[0x18];
    int RefCount;  // 0x18
};

class ASString  // src: PDB 1.10.155
{
public:
    ASStringNode* pNode;
};

template <class T>
class SPtr  // src: PDB 1.10.155
{
public:
    T* pObject;
};

class VM;  // src: PDB 1.10.155

class RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad00[0x20];
    unsigned int RefCount;  // 0x20
};

class VM  // src: PDB 1.10.155
{
public:
    char pad00[0x298];
    ASStringNode* pEventName;  // 0x298, vtable slot 83
};

namespace fl
{
class Object : public RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad24[0x2C];
    SPtr<Object> Target;  // 0x50
    char pad58[0x278];
    VM* pVM;  // 0x2d0
};
}  // namespace fl

namespace fl_events
{
class Event : public fl::Object  // src: PDB 1.10.155
{
};
}  // namespace fl_events

class VMPTraits  // src: PDB 1.10.155
{
public:
    char pad00[0x80];
    fl::Object* pObject;  // 0x80
};

namespace fl_net
{
class URLLoader_1422509b0  // src: PDB 1.10.155
{
public:
    char pad00[0x28];
    VMPTraits* pTraits;  // 0x28

    void ExecuteCompleteEvent();  // src: PC_PDB_2019 0x1422509b0
};

// Dispatches the complete event when the loader has a listener.
void URLLoader_1422509b0::ExecuteCompleteEvent()
{
    ASString evtName;
    evtName.pNode = this->pTraits->pObject->pVM->pEventName;
    ++evtName.pNode->RefCount;
    if (FUN_142222300((__int64)this, (__int64)&evtName, false))
    {
        SPtr<fl_events::Event> efe;
        FUN_14221f1a0((__int64)this, (__int64)&efe, (__int64)&evtName, false, false);
        FUN_1420d1b30((__int64)&efe.pObject->Target, (__int64)this);
        FUN_142220bc0((__int64)this, (__int64)efe.pObject, false);
        fl_events::Event* pObject = efe.pObject;
        if (pObject != nullptr && ((__int64)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                FUN_1420c6790((__int64)pObject);
            }
        }
    }
    ASStringNode* pNode = evtName.pNode;
    if (--evtName.pNode->RefCount == 0)
        FUN_1421aca00((__int64)pNode);
}
}  // namespace fl_net
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422509b0

// @f4 0x142250a60
namespace f4m_142250a60 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
class URLLoader_1422509b0 { public: void ExecuteCompleteEvent(); };
}}}}}
struct LoaderContext { unsigned char unknown[0x78]; Scaleform::GFx::AS3::Instances::fl_net::URLLoader_1422509b0* loader; };
struct LoaderTask { unsigned char unknown[0x18]; LoaderContext* context; };

void FUN_142250a60(LoaderTask* task)
{
    if (task->context->loader)
        task->context->loader->ExecuteCompleteEvent();
}
}   // namespace f4m_142250a60

// @f4 0x142250b40
namespace f4m_142250b40 {
struct Node_142250b40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void FUN_14221f7b0(void* owner, Node_142250b40** out, void* arg);
extern "C" void FUN_1420d1b30(void* ptr, void* owner);
extern "C" void FUN_142220bc0(void* owner, void* node, uint32_t flags);
void FUN_1420c6790();

void FUN_142250b40(void* owner, void* arg)
{
    Node_142250b40* node;
    FUN_14221f7b0(owner, &node, arg);
    FUN_1420d1b30((char*)node + 0x50, owner);
    FUN_142220bc0(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            FUN_1420c6790();
        }
    }
}
}   // namespace f4m_142250b40

// @f4 0x142250ba0
namespace f4m_142250ba0 {
namespace Scaleform
{
namespace GFx
{

class DisplayObject
{
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{

class LoaderPrefix
{
public:
    void* m_unknown00; // 0x00
    void* m_unknown08; // 0x08
    void* m_unknown10; // 0x10
    void* m_unknown18; // 0x18
    void* m_unknown20; // 0x20
    void* m_unknown28; // 0x28
    void* m_unknown30; // 0x30
    void* m_unknown38; // 0x38
    void* m_unknown40; // 0x40
    void* m_unknown48; // 0x48
    void* m_unknown50; // 0x50
    void* m_unknown58; // 0x58
    void* m_unknown60; // 0x60
    void* m_unknown68; // 0x68
    void* m_unknown70; // 0x70
};

class Loader : public LoaderPrefix
{
public:
    // src: PC_PDB_2019 0x142250ba0
    void ExecuteInitEvent(Scaleform::GFx::DisplayObject* apObject);

private:
    void* m_pContentLoaderInfo; // 0x78
};

}
}
}
}
}

void FUN_142250bb0(void* apLoaderInfo, Scaleform::GFx::DisplayObject* apObject);

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteInitEvent(Scaleform::GFx::DisplayObject* apObject)
{
    if (m_pContentLoaderInfo != 0)
        FUN_142250bb0(m_pContentLoaderInfo, apObject);
}
}   // namespace f4m_142250ba0

// @f4 0x142250cb0
namespace f4m_142250cb0 {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_display {

class LoaderInfo {
public:
    void ExecuteInitEvent(DisplayObject* obj);
};

struct CallbackObject {
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void Invoke() = 0;
};

struct LoaderHost {
    char pad_00[0x78];
    LoaderInfo* loaderInfo;
};

struct ActionEntry {
    char pad_00[0x10];
    DisplayObject* displayObj;
    LoaderHost* host;
    char pad_20[0x40];
    CallbackObject* callback;
};

// src: PC_PDB_2019 0x142250cb0
void ExecuteInitEventCFunc(ActionEntry* ae) {
    LoaderInfo* loaderInfo = ae->host->loaderInfo;
    if (loaderInfo) {
        loaderInfo->ExecuteInitEvent(ae->displayObj);
    }
    if (ae->callback) {
        ae->callback->Invoke();
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142250cb0

// @f4 0x142250cf0
namespace f4m_142250cf0 {
// src: PC_PDB_2019 0x142250cf0
//
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteOpenEvent: when the
// loader already has its loader info, the event is forwarded to it.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// A reference-counted pointer to an AS3 object.
			template <class T>
			class SPtr
			{
			public:
				T* operator->() const
				{
					return m_pObject;
				}
				operator T*() const
				{
					return m_pObject;
				}

				T* m_pObject;
			};

			namespace Instances
			{
				namespace fl_display
				{
					class LoaderInfo
					{
					public:
						void ExecuteOpenEvent();
					};

					// The inherited half of a display object container.
					class DisplayObjectContainer
					{
					public:
						unsigned char m_reserved[0x78];
					};

					class Loader : public DisplayObjectContainer
					{
					public:
						void ExecuteOpenEvent();

						SPtr<LoaderInfo> pContentLoaderInfo;   // +0x78
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteOpenEvent()
{
	if (pContentLoaderInfo)
		pContentLoaderInfo->ExecuteOpenEvent();
}
}   // namespace f4m_142250cf0

// @f4 0x142250db0
namespace f4m_142250db0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

class LoaderInfo
{
public:
    void ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes);
};

class LoaderPrefix
{
public:
    void* m_unknown00; // 0x00
    void* m_unknown08; // 0x08
    void* m_unknown10; // 0x10
    void* m_unknown18; // 0x18
    void* m_unknown20; // 0x20
    void* m_unknown28; // 0x28
    void* m_unknown30; // 0x30
    void* m_unknown38; // 0x38
    void* m_unknown40; // 0x40
    void* m_unknown48; // 0x48
    void* m_unknown50; // 0x50
    void* m_unknown58; // 0x58
    void* m_unknown60; // 0x60
    void* m_unknown68; // 0x68
    void* m_unknown70; // 0x70
};

class Loader : public LoaderPrefix
{
public:
    // src: PC_PDB_2019 0x142250db0
    void ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes);

private:
    LoaderInfo* m_pContentLoaderInfo; // 0x78
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes)
{
    if (m_pContentLoaderInfo != 0)
        m_pContentLoaderInfo->ExecuteProgressEvent(ullBytesLoaded, ullTotalBytes);
}
}   // namespace f4m_142250db0
