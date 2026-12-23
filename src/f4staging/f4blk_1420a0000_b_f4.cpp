// src/f4staging/f4blk_1420a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <new>

// @f4 0x1420ab130
namespace f4m_1420ab130 {
// src: PC_PDB_2019 0x1420ab130 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            void* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) { pNode = node; }

            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and the copy constructor, the destructor, the two
        // concatenation operators)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString operator+(const char* str) const;
            ASString operator+(const ASString& str) const;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, the operation type)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                typedef void (*GcOp)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**);

                virtual void ForEachChild_GC(RefCountCollector<Id>*, GcOp) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, member Uri, GetUri); the members before and after Uri are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                    private:
                        unsigned char unknown028[0x10];
                        ASString Uri;
                        unsigned char unknown040[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, the virtual slots up to GetQualifiedName, the QName format enumeration);
            // the members are one gap
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat
                {
                    qnfWithColons,
                    qnfWithDot
                };

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;

            private:
                unsigned char unknown028[0xa0];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base, member Ns, GetNamespace, GetQualifiedName)
                class Traits : public AS3::Traits
                {
                public:
                    const Instances::fl::Namespace& GetNamespace() const { return *Ns; }

                    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const;

                    SPtr<Instances::fl::Namespace> Ns;
                };
            }

            // src: PC_PDB_2019 0x1420ab130 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            ASString InstanceTraits::Traits::GetQualifiedName(QNameFormat f) const
            {
                const ASString& uri = GetNamespace().GetUri();
                const ASString name = GetName();

                if (uri.IsEmpty())
                    return name;

                if (f == qnfWithColons)
                    return uri + "::" + name;

                return uri + "." + name;
            }
        }
    }
}
}   // namespace f4m_1420ab130

// @f4 0x1420ab330
namespace f4m_1420ab330 {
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
                ~SPtr() { Release(); }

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
                ~Value() { ReleaseIfRefCounted(); }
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

            class VMAppDomain;
            class Multiname;

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
                const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[49];
                VMAppDomain* CurrentDomain;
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
                Multiname(const VM& vm, const StringDataPtr& qname);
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

        }
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace ClassTraits
            {
                class Traits
                {
                public:
                    bool IsOfType(const Traits& other) const;
                };
            }

            // stand-in: the class object keeps its class traits
            class Class
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return *pClassTraits; }

                void* unk00[5];
                ClassTraits::Traits* pClassTraits;
            };

            // stand-in: vtable slot 10 creates the constructor (class object) on demand
            class InstanceTraitsBase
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
                virtual void InitOnDemand();

                Class& GetConstructor()
                {
                    if (!pConstructor)
                        InitOnDemand();
                    return *pConstructor;
                }

                void* unk08[16];
                Class* pConstructor;
            };

            // stand-in: an AS3 object; a ByteArray keeps its data pointer at 0x50
            class ObjectBase
            {
            public:
                InstanceTraitsBase& GetInstanceTraits() const { return *pTraits; }

                void* unk00[5];
                InstanceTraitsBase* pTraits;
                void* unk30[4];
                void* pData;
            };

            class MovieRoot
            {
            public:
                VM& GetAVM() const { return *pAVM; }

                void* unk00[9];
                VM* pAVM;
            };
        }

        class MovieImpl
        {
        public:
            void* unk00[3];
            AS3::MovieRoot* pASMovieRoot;
        };

        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                void* GetRawDataPtr(void* pdata);

                MovieImpl* pMovieRoot;
            };
        };

        // src: PC_PDB_2019 0x1420ab330
        void* Value::ObjectInterface::GetRawDataPtr(void* pdata)
        {
            AS3::ObjectBase* obj = static_cast<AS3::ObjectBase*>(pdata);
            AS3::VM& vm = pMovieRoot->pASMovieRoot->GetAVM();
            const AS3::Multiname mn(vm, StringDataPtr("flash.utils.ByteArray", 21));
            const AS3::ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(mn, vm.GetCurrentAppDomain());
            if (ctr && obj->GetInstanceTraits().GetConstructor().GetClassTraits().IsOfType(*ctr))
                return obj->pData;
            return NULL;
        }
    }
}
}   // namespace f4m_1420ab330

// @f4 0x1420ab940
namespace f4m_1420ab940 {
namespace Scaleform
{
	namespace GFx
	{
		class Resource
		{
		public:
			void AddRef();
			void Release();
		};

		template <class C> class Ptr
		{
		public:
			Ptr() : pObject(0) {}
			~Ptr()
			{
				if (pObject)
					pObject->Release();
			}
			Ptr& operator=(const Ptr& src)
			{
				if (src.pObject)
					src.pObject->AddRef();
				if (pObject)
					pObject->Release();
				pObject = src.pObject;
				return *this;
			}
			C* GetPtr() const { return pObject; }
			C* pObject;
		};

		class ResourceBinding;

		struct ResourceBindData
		{
			ResourceBindData() : pBinding(0) {}
			Ptr<Resource> pResource;
			ResourceBinding* pBinding;
		};

		class ResourceBinding
		{
		public:
			void GetResourceData(ResourceBindData* pdata, unsigned index) const
			{
				if (Frozen && index < ResourceCount) {
					*pdata = pResources[index];
				} else {
					GetResourceData_Locked(pdata, index);
				}
			}
			void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;

			void* pHeap;
			volatile unsigned int ResourceCount;
			ResourceBindData* volatile pResources;
			uint8_t ResourceLock[0x28];
			volatile bool Frozen;
		};

		class ResourceHandle
		{
		public:
			enum HandleType { RH_Pointer, RH_Index };

			Resource* GetResource(const ResourceBinding* pbinding) const;

			HandleType HType;
			union
			{
				unsigned BindIndex;
				Resource* pResource;
			};
		};

		// src: PC_PDB_2019 0x1420ab940
		Resource* ResourceHandle::GetResource(const ResourceBinding* pbinding) const
		{
			if (HType == RH_Pointer)
				return pResource;
			ResourceBindData rbd;
			pbinding->GetResourceData(&rbd, BindIndex);
			return rbd.pResource.GetPtr();
		}
	}
}
}   // namespace f4m_1420ab940
