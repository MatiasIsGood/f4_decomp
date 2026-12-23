// src/f4staging/f4blk_142190000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142198130
namespace f4m_142198130 {
namespace Scaleform
{
	template <class T> class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		struct ASStringNode
		{
			void ReleaseNode();
			void AddRef() { ++RefCount; }
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		struct ASStringManager
		{
			uint8_t unk00[0x40];
			ASStringNode EmptyStringNode;  // 40
		};

		namespace AS3
		{
			namespace Abc { enum NamespaceKind {}; }
			namespace Instances { namespace fl { class Namespace; } }

			class Value
			{
			public:
				static const Value& GetUndefined();
			};

			struct StringManager
			{
				uint8_t unk00[0x208];
				ASStringManager* pStringManager;  // 208
				ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
			};

			class VM
			{
			public:
				StringManager& GetStringManager() const { return *pStringManager; }
				Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix) const;
				Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind);
				uint8_t unk00[0x10];
				StringManager* pStringManager;  // 10
			};

			// src: PC_PDB_2019 0x142198130
			Pickable<Instances::fl::Namespace> VM::MakeNamespace(Abc::NamespaceKind kind)
			{
				return MakeNamespace(kind, GetStringManager().CreateEmptyString(), Value::GetUndefined());
			}
		}
	}
}
}   // namespace f4m_142198130

// @f4 0x1421984b0
namespace f4m_1421984b0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Value {
public:
    void Pick(Object* v);
};
class Traits {
public:
    void* Alloc() const;
};
namespace InstanceTraits { class Traits : public AS3::Traits {
}; }
namespace InstanceTraits { namespace fl { class Error; } }
namespace Instances { namespace fl {
class Error {
protected:
    Error(InstanceTraits::Traits& t);
    friend class InstanceTraits::fl::Error;
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
}}
namespace InstanceTraits { namespace fl {
class Error : public InstanceTraits::Traits {
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421984b0
void Scaleform::GFx::AS3::InstanceTraits::fl::Error::MakeObject(Value& result, InstanceTraits::Traits& t) {
    result.Pick(reinterpret_cast<Object*>(new (t.Alloc()) Instances::fl::Error(t)));
}
}   // namespace f4m_1421984b0

// @f4 0x142198d90
namespace f4m_142198d90 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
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

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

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
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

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

            class Value
            {
            public:
                unsigned GetKind() const { return Flags & 0x1F; }
                bool IsUndefined() const { return GetKind() == 0; }
                bool IsString() const { return GetKind() == 10; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }

                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& FUN_1420a8e60() const;

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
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
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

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
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }
                        Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x142198d90
                    Pickable<XMLList> XML::MakeXMLListInstance(const Multiname& mn)
                    {
                        Pickable<XMLList> result(0);
                        if (mn.GetName().IsString())
                        {
                            Namespace* ns;
                            if (mn.IsQName() && mn.Obj.GetPtr())
                            {
                                ns = &mn.FUN_1420a8e60();
                                if (ns->GetPrefix().IsUndefined())
                                {
                                    Namespace* found = FindNamespaceByURI(ns->GetUri(), 0);
                                    if (found)
                                        ns = found;
                                }
                            }
                            else
                            {
                                ns = GetVM().GetDefXMLNamespace();
                                if (ns == 0)
                                    ns = &GetVM().GetPublicNamespace();
                                else
                                {
                                    if (ns->GetPrefix().IsUndefined())
                                    {
                                        Namespace* found = FindNamespaceByURI(ns->GetUri(), 0);
                                        if (found)
                                            ns = found;
                                    }
                                }
                            }
                            result = XMLList::MakeInstance(GetVM().GetXMLSupport().GetITraitsXMLList(), *reinterpret_cast<Object*>(this), ASString(mn.GetName().AsString()), *ns);
                        }
                        else
                            result = XMLList::MakeInstance(GetVM().GetXMLSupport().GetITraitsXMLList());
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142198d90

// @f4 0x142198fc0
namespace f4m_142198fc0 {
// src: PC_PDB_2019 0x142198fc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }
        };

        namespace AS3
        {
            class VM;

            namespace Abc
            {
                // src: PDB 1.10.155 (enum values)
                enum MultinameKind
                {
                    MN_QName = 0
                };

                // src: PDB 1.10.155 (enum values)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1,
                    MN_NS_Multi = 2,
                    MN_NameLate = 4,
                    MN_Attr = 8
                };

                // src: PDB 1.10.155 (enum values)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0
                };
            }

            // src: PDB 1.10.155 (slots, layout)
            class GASRefCountBase
            {
            public:
            virtual void unknown000();
            virtual ~GASRefCountBase();
            virtual void unknown010();

                uint8_t unknown008[0x20];
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, GetPtr)
            template <>
            class SPtr<GASRefCountBase>
            {
            public:
                GASRefCountBase* GetPtr() const { return pObject; }

                GASRefCountBase* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, members, GetKind, GetUri, operator==)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                        bool operator==(const Namespace& other) const { return (Uri == other.Uri) && (Kind == other.Kind); }

                        __int64 Kind : 4;
                        uint8_t unknown030[0x8];
                        ASString Uri;
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Instances::fl::Namespace>
            {
            public:
                Instances::fl::Namespace& operator*() const { return *pObject; }
                Instances::fl::Namespace* GetPtr() const { return pObject; }

                Instances::fl::Namespace* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetNamespaces)
            class NamespaceSet : public GASRefCountBase
            {
            public:
                const ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy>& GetNamespaces() const { return Namespaces; }

                ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;
            };

            // src: PDB 1.10.155 (members, KindType, IsString, AsString)
            class Value
            {
            public:
                enum KindType
                {
                    kString = 10
                };

                union V1U
                {
                    ASStringNode* VStr;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsString() const { return GetKind() == kString; }
                ASString AsString() const { return ASString(value.VS._1.VStr); }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, kind tests, GetName, GetNamespace, GetNamespaceSet, ContainsNamespace)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                Abc::MultinameKindBits getNamespaceBits() const
                {
                    return static_cast<Abc::MultinameKindBits>(static_cast<unsigned int>(Kind) &
                                                               static_cast<unsigned int>(Abc::MN_NS_Mask));
                }

                bool IsAttr() const { return (static_cast<unsigned int>(GetKind()) & static_cast<unsigned int>(Abc::MN_Attr)) != 0; }
                bool IsQName() const
                {
                    const Abc::MultinameKindBits bits = getNamespaceBits();
                    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
                }
                bool IsAnyType() const;
                bool IsAnyNamespace() const { return IsQName() && Obj.GetPtr() == 0; }
                bool ContainsNamespace(const Instances::fl::Namespace& space) const;

                const Value& GetName() const { return Name; }
                Instances::fl::Namespace& FUN_1420a8e60() const;   // Multiname::GetNamespace (src: PDB 1.10.155)
                NamespaceSet& GetNamespaceSet() const { return *static_cast<NamespaceSet*>(Obj.GetPtr()); }

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (members, GetPublicNamespace, GetDefXMLNamespace)
            class VM
            {
            public:
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.GetPtr(); }

                uint8_t unknown000[0x1a8];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                uint8_t unknown1b0[0xd0];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, slots, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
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

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (base, slots, Matches)
                    class XML : public Object
                    {
                    public:
                        virtual void unknown0a0();
                        virtual void unknown0a8();
                        virtual void unknown0b0();
                        virtual void unknown0b8();
                        virtual void unknown0c0();
                        virtual void unknown0c8();
                        virtual void unknown0d0();
                        virtual void unknown0d8();
                        virtual void unknown0e0();
                        virtual void unknown0e8();
                        virtual const ASString& GetName() const;
                        virtual const Namespace& GetNamespace() const;

                        bool Matches(const Multiname& prop_name) const;
                    };

                    bool XML::Matches(const Multiname& prop_name) const
                    {
                        bool result = false;

                        if (prop_name.GetName().IsString())
                        {
                            const ASString name = prop_name.GetName().AsString();

                            if (GetName() == name || prop_name.IsAnyType())
                            {
                                if (prop_name.IsQName())
                                {
                                    if (prop_name.IsAnyNamespace())
                                    {
                                        result = true;
                                    }
                                    else
                                    {
                                        // an unqualified element name stands for the default namespace
                                        const Namespace& qualifier = prop_name.FUN_1420a8e60();
                                        VM& vm = GetVM();
                                        Namespace* defaultNs = vm.GetDefXMLNamespace();
                                        const ASString& defaultUri = defaultNs ? defaultNs->GetUri() : vm.GetPublicNamespace().GetUri();

                                        const ASString& uri = qualifier.GetKind() == Abc::NS_Public && (prop_name.IsAttr() || !qualifier.GetUri().IsEmpty())
                                                                  ? qualifier.GetUri()
                                                                  : defaultUri;

                                        if (uri == GetNamespace().GetUri())
                                        {
                                            result = true;
                                        }
                                    }
                                }
                                else if (prop_name.IsAnyType())
                                {
                                    result = true;
                                }
                                else
                                {
                                    VM& vm = GetVM();
                                    const Namespace& currentNs = GetNamespace();

                                    // attributes do not use the default namespace
                                    Namespace* defaultNs = 0;
                                    if (!prop_name.IsAttr())
                                    {
                                        defaultNs = vm.GetDefXMLNamespace();
                                    }

                                    if (defaultNs == 0)
                                    {
                                        defaultNs = &vm.GetPublicNamespace();
                                    }

                                    if (prop_name.ContainsNamespace(vm.GetPublicNamespace()))
                                    {
                                        const NamespaceSet& set = prop_name.GetNamespaceSet();
                                        const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy>& namespaces = set.GetNamespaces();
                                        const unsigned __int64 count = namespaces.GetSize();

                                        for (unsigned __int64 j = 0; j < count; ++j)
                                        {
                                            const Namespace& candidate = *namespaces[j];
                                            if (candidate.GetKind() == Abc::NS_Public)
                                            {
                                                if (candidate.GetUri().IsEmpty())
                                                {
                                                    // no URI: compare with the default namespace
                                                    if (defaultNs->GetUri() == currentNs.GetUri())
                                                    {
                                                        result = true;
                                                        break;
                                                    }
                                                }
                                                else
                                                {
                                                    if (candidate.GetUri() == currentNs.GetUri())
                                                    {
                                                        result = true;
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (*defaultNs == currentNs)
                                        {
                                            result = true;
                                        }
                                    }
                                }
                            }
                        }

                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142198fc0
