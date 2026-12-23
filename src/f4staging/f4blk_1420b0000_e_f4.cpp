// src/f4staging/f4blk_1420b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <new>

// @f4 0x1420be180
namespace f4m_1420be180 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }
        SPInt FindLastChar(char c, UPInt initialPos = ~UPInt(0)) const;
        StringDataPtr GetTrimLeft(UPInt size) const
        {
            const UPInt lsize = Alg::Min(Size, size);
            return StringDataPtr(pStr + lsize, Size - lsize);
        }

        const char* pStr;
        UPInt Size;
    };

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        enum AddRefType { AddRef };
        Pickable(T* p, AddRefType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) {}

            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* SubstringNode(int start, int end) const;

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : ASConstString(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                SPtr& operator=(const Pickable<T>& v) { return Pick(v.GetPtr()); }
                // SPtr<T>::SetPtr: the symbol map only names the identical-code-folded SPtr<GASRefCountBase> copy
                SPtr& FUN_1420d1930(T* p);
                SPtr& operator=(T* p) { return FUN_1420d1930(p); }
                SPtr& SetPtr(T* p);
                SPtr& Pick(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class NamespaceSet : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Traits
            {
            public:
                // Traits flag bit 5 clear: an instance (not a class) traits
                bool IsInstanceTraits() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_QName = 12 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            // stand-in: only the traits pointer is reached here
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                void* unk00[5];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                Value() : Flags(kUndefined), Bonus() {}

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                // object-kind test written as a switch (compiles to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                Object* GetObject() const { return (Object*)value.VS.p1; }
                void AssignUnsafe(const Value& other);
                // copies other without an AddRef; other is left as is
                void PickUnsafe(const Value& other)
                {
                    Flags = other.Flags;
                    Bonus = other.Bonus;
                    value = other.value;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();

            public:
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(value.VS.p1); }
                __declspec(noalias) void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_RTNS = 2,
                    MN_RTName = 4,
                    // set when the name was written with a leading '@'
                    MN_Attr = 8
                };
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // stand-in: only the instance traits pointer is reached here
                    class Namespace
                    {
                    public:
                        InstanceTraits::fl::Namespace& GetInstanceTraits() const { return *ITraits; }

                        void* unk00[25];
                        InstanceTraits::fl::Namespace* ITraits;
                    };
                }
            }

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct TypeInfo
            {
                void* unk00[2];
                const char* Name;
                const char* PkgName;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[50];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[6];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            inline Pickable<Instances::fl::Namespace> MakePickable(Instances::fl::Namespace* p)
            {
                if (p)
                    p->AddRef();
                return Pickable<Instances::fl::Namespace>(p);
            }

            inline Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty())
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int GetKind() const { return Kind; }
                    int GetNameInd() const { return NameIndex; }
                    int GetNamespaceInd() const { return NamespaceIndex; }
                    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && NamespaceIndex == 0; }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    int Kind;
                };
            }

            // stand-in: the value stack keeps a pointer to its top value
            class VSBase
            {
            public:
                Value& Top() const { return *pCurrent; }
                __forceinline void PopBack()
                {
                    Top().ReleaseIfRefCounted();
                    --pCurrent;
                }
                // drops the top without releasing it (its reference was picked)
                __forceinline void Drop() { --pCurrent; }

                Value* pCurrent;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the local name and the namespace are reached here
                    class QName : public AS3::Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }
                        Namespace* GetNamespace() const { return pNamespace; }

                        void* unk30[2];
                        ASString LocalName;
                        Namespace* pNamespace;
                    };
                }
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                NamespaceSet& GetInternedNamespaceSet(UPInt ind);
            };

            class Multiname
            {
            public:
                void PickRTNameUnsafe(VSBase& vs);

                __forceinline void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        const ASString str = Name.AsString();
                        if (!str.IsEmpty() && str.ToCStr()[0] == '@')
                        {
                            Kind |= Abc::MN_Attr;
                            ASStringNode* node = str.SubstringNode(1, (int)str.GetSize());
                            node->AddRef();
                            {
                                ASStringNode* view = node;
                                Name.Assign(reinterpret_cast<const ASString&>(view));
                            }
                            node->Release();
                        }
                    }
                }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            inline bool IsQNameObject(const Value& v)
            {
                return v.IsObjectKind() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits::Traits_QName &&
                       v.GetObject()->GetTraits().IsInstanceTraits();
            }

            // src: PC_PDB_2019 0x1420be180
            void Multiname::PickRTNameUnsafe(VSBase& vs)
            {
                if (IsQNameObject(vs.Top()))
                {
                    const Instances::fl::QName* qn = static_cast<const Instances::fl::QName*>(vs.Top().GetObject());
                    Name.Assign(qn->GetLocalName());
                    Obj.SetPtr(qn->GetNamespace());
                    Kind &= ~(Abc::MN_RTNS | Abc::MN_RTName);
                    vs.PopBack();
                }
                else
                {
                    Name.PickUnsafe(vs.Top());
                    vs.Drop();
                    PostProcessName();
                }
            }
        }
    }
}
}   // namespace f4m_1420be180

// @f4 0x1420bee50
namespace f4m_1420bee50 {
// src: PC_PDB_2019 0x1420bee50
namespace Scaleform { namespace GFx {
struct ASStringNode {
    const char* text; void* manager; void* next; unsigned refs,hash,length;
    void ReleaseNode();
    void Release() { if (--refs == 0) ReleaseNode(); }
};
class ASConstString { public: ASStringNode* node; ASStringNode* SubstringNode(int,int) const; };
class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode* value) { node=value; ++value->refs; }

};
namespace AS3 {
class ScopedString : public ASString { public: ScopedString(ASStringNode* p) : ASString(p) {} ~ScopedString() { node->Release(); } };
class Value {
public:
    unsigned flags; void* state; ASStringNode* node;
    void Assign(const ASString&);
};
class Multiname {
    unsigned kind; void* ns; Value nameValue;
    void PostProcessName(bool);
};
void Multiname::PostProcessName(bool fromQName) {
    if ((nameValue.flags & 31) == 10 && !fromQName) {
        ScopedString name(nameValue.node);
        if (name.node->length && name.node->text[0] == '@') {
            kind |= 8;
            ASStringNode* substring = name.SubstringNode(1,name.node->length);
            nameValue.Assign(ASString(substring));
            substring->Release();
        }
    }
}
} } }
}   // namespace f4m_1420bee50
