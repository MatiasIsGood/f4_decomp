// src/f4staging/f4blk_1421a0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1421a08f0
namespace f4m_1421a08f0 {
// src: PC_PDB_2019 0x1421a08f0

extern "C" {
    struct XML_ParserStruct;
    int __cdecl XML_StopParser(XML_ParserStruct* parser, int resumable);
}

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap() {}
        virtual void v08() {}
        virtual void v10() {}
        virtual void v18() {}
        virtual void v20() {}
        virtual void v28() {}
        virtual void v30() {}
        virtual void v38() {}
        virtual void v40() {}
        virtual void v48() {}
        virtual void* Alloc(UPInt size, const void* info = 0) { return 0; }
        virtual void* AllocAlign(UPInt size, UPInt align, const void* info = 0) { return 0; }
        virtual void Free(void* ptr) {}
        virtual void* Realloc(void* oldPtr, UPInt newSize) { return 0; }
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info = 0) { return 0; }

        char _pad[200 - 8];
    };

    class Memory
    {
    public:
        static MemoryHeap* pGlobalHeap;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl() {}
        volatile int RefCount;
        void AddRef();
    };

    template <typename T>
    class Ptr
    {
    public:
        T* pObject;
        Ptr() : pObject(0) {}
        Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        ~Ptr() {}
        T* GetPtr() const { return pObject; }
        operator T*() const { return pObject; }
    };

    template <class T>
    class Pickable
    {
    public:
        T* pV;
        Pickable() : pV(0) {}
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
    };

    template <int SID>
    class NewOverrideBase
    {
    public:
    };

    class MemAddressStub {};
    typedef MemAddressStub* MemAddress;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
        ArrayDefaultPolicy() : Capacity(0) {}
        UPInt GetMinSize() const { return 0; }
        UPInt GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
    };

    template <class T>
    inline void Construct(void* p, const T& source)
    {
        ::new (p) T(source);
    }

    template <class T, int SID = 2>
    struct AllocatorDH_POD
    {
        static void Free(void* p) { Memory::pGlobalHeap->Free(p); }
        static void Construct(void* p, const T& source) { *(T*)p = source; }
        static void ConstructArray(void* p, UPInt count) {}
        static void Destruct(T*) {}
        static void DestructArray(T*, UPInt) {}
    };

    template <class T, int SID = 2>
    struct AllocatorDH
    {
        static void Free(void* p) { Memory::pGlobalHeap->Free(p); }
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template <class T, int SID = 2>
    struct AllocatorLH
    {
        static void Free(void* p) { Memory::pGlobalHeap->Free(p); }
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        typedef T ValueType;
        typedef Allocator AllocatorType;
        typedef SizePolicy SizePolicyType;

        T* Data;
        UPInt Size;
        SizePolicy Policy;

        ArrayDataBase() : Data(0), Size(0), Policy() {}
        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity < Policy.GetMinSize())
                newCapacity = Policy.GetMinSize();
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = Policy.GetGranularity();
                UPInt cap = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    Data = (T*)Memory::pGlobalHeap->Realloc(Data, cap * sizeof(T));
                }
                else
                {
                    unsigned int stat = 2;
                    Data = (T*)Memory::pGlobalHeap->AllocAutoHeap(pheapAddr, cap * sizeof(T), &stat);
                }
                Policy.SetCapacity(cap);
            }
        }
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        const MemoryHeap* pHeap;
        ArrayDataDH(const MemoryHeap* pheap) : pHeap(pheap) {}
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        ArrayData() {}
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        ArrayData Data;
        ArrayBase() : Data() {}
        ArrayBase(const MemoryHeap* pheap) : Data(pheap) {}

        UPInt GetSize() const { return Data.Size; }
        const typename ArrayData::ValueType& operator[](UPInt i) const { return Data.Data[i]; }
        typename ArrayData::ValueType& operator[](UPInt i) { return Data.Data[i]; }
        void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    public:
        ArrayDH(const MemoryHeap* pheap) : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >(pheap) {}
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
    {
    public:
        ArrayDH_POD(const MemoryHeap* pheap) : ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >(pheap) {}
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    public:
        ArrayLH() : ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >() {}
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        class ASStringManager
        {
        public:
            char _pad0[64];
            ASStringNode EmptyStringNode; // +0x40
            ASStringNode NullStringNode;  // +0x68
            char _pad1[16];

            ASStringNode* CreateStringNode(const char* pstr);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        };

        class ASConstString
        {
        public:
            ASStringNode* pNode;

            ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASConstString(const ASConstString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASConstString() { pNode->Release(); }

            void AssignNode(ASStringNode* pnode)
            {
                pnode->AddRef();
                pNode->Release();
                pNode = pnode;
            }
            ASConstString& operator=(const ASConstString& src)
            {
                AssignNode(src.pNode);
                return *this;
            }
            bool operator==(const ASConstString& str) const { return pNode == str.pNode; }
            UPInt GetSize() const { return pNode->Size; }
            ASStringNode* GetNode() const { return pNode; }
        };

        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* pnode) : ASConstString(pnode) {}
            ASString(const ASString& src) : ASConstString(src) {}
            ASString& operator=(const ASString& src)
            {
                AssignNode(src.pNode);
                return *this;
            }
        };

        template <class E, int N>
        class ASStringBuiltinManagerT
        {
        public:
            char _pad[520];
            ASStringManager* pStringManager; // +0x208
            const char** pStaticStrings;

            ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
            ASString CreateString(const char* pstr) { return ASString(pStringManager->CreateStringNode(pstr)); }
            ASString CreateString(const char* pstr, UPInt len) { return ASString(pStringManager->CreateStringNode(pstr, len)); }
        };

        namespace AS3
        {
            enum BuiltinType {};
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65> {};

            class VM;
            class Object;
            class Class;
            class Traits;
            class NamespaceInstanceFactory : public RefCountVImpl {};
            class XMLSupport;

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0
                };
            }

            enum PickType { PickValue };

            template <class T>
            class SPtr
            {
            public:
                T* pObject;

                SPtr(T* p = 0) : pObject(p) { if (p) p->AddRef(); }
                SPtr(T* p, PickType) : pObject(p) {}
                template <class U>
                SPtr(Pickable<U> p) : pObject(p.GetPtr()) {}
                SPtr(const SPtr<T>& src) : pObject(src.pObject) { if (pObject) pObject->AddRef(); }
                ~SPtr() { Release(); }

                void AddRef() const { if (pObject) pObject->AddRef(); }
                void Release() const
                {
                    if (pObject)
                    {
                        if (((UPInt)pObject & 1) != 0)
                            const_cast<SPtr<T>*>(this)->pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr<T>& SetPick(Pickable<T> p)
                {
                    if (p.GetPtr() != pObject)
                    {
                        Release();
                        pObject = p.GetPtr();
                    }
                    return *this;
                }

                SPtr<T>& operator=(Pickable<T> p) { return SetPick(p); }
                SPtr<T>& operator=(const SPtr<T>& src)
                {
                    if (&src != this)
                    {
                        src.AddRef();
                        Release();
                        pObject = src.pObject;
                    }
                    return *this;
                }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }
            };

            template <int Stat>
            class RefCountBaseGC : public NewOverrideBase<Stat>
            {
            public:
                void* _pRCC;
                const void* pNext;
                const void* pPrev;
                unsigned long RefCount;

                virtual ~RefCountBaseGC() {}

                RefCountBaseGC(void* rcc) : _pRCC(rcc), RefCount(1) {}

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) != 0)
                    {
                        const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                GASRefCountBase(void* rcc) : RefCountBaseGC<328>(rcc) {}
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                    class XML;
                    class XMLElement;
                    class XMLAttr;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }
            namespace InstanceTraits
            {
                class Traits;
                namespace fl
                {
                    class Namespace;
                    class XML;
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = -1,
                    kString = 10,
                    kKindMask = 0x1f
                };
                union Extra { void* pWeakProxy; };
                union V1U
                {
                    ASStringNode* VStr;
                    void* ptr;
                };
                union V2U
                {
                    Object* VObj;
                };
                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };
                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;

                Value(const ASString& v);
                Value(const Value& other)
                    : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    other.AddRef();
                }
                ~Value()
                {
                    Release();
                }

                KindType GetKind() const { return (KindType)(Flags & kKindMask); }
                bool IsString() const { return GetKind() == kString; }
                bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
                ASString AsString() const { return ASString(value.VS._1.VStr); }

                void AddRef() const
                {
                    if ((int)GetKind() > 9)
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }
                void Release()
                {
                    if ((int)GetKind() > 9)
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eXMLPrefixNotBound = 0x43b,
                    eXMLParserError = 0x43c
                };

                class Error
                {
                public:
                    ErrorID ID;
                    ASString Message;
                    Error(ErrorID id, VM& vm);
                };

                virtual ~VM() {}
                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef; // +0x10
                void* GC; // +0x18
                void* UI; // +0x20
                int InInitializer; // +0x28
                MemoryHeap* MHeap; // +0x30
                char _pad1[424 - 56];
                SPtr<Instances::fl::Namespace> PublicNamespace; // +0x1a8
                char _pad2[480 - 432];
                SPtr<ClassTraits::Traits> TraitsNamespace; // +0x1e0
                char _pad3[640 - 488];
                SPtr<Instances::fl::Namespace> DefXMLNamespace; // +0x280

                StringManager& GetStringManager() const { return StringManagerRef; }
                void* GetGC() const { return GC; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }
                Instances::fl::Namespace* GetPublicNamespace() const { return PublicNamespace; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }

                Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix) const;
                void ThrowUninitializedError(const Error& err);
            };

            class Traits : public GASRefCountBase
            {
            public:
                char _pad[128 - 40];
                VM* pVM; // +0x80
                char _pad2[200 - 136];

                VM& GetVM() const { return *pVM; }
            };

            namespace ClassTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<InstanceTraits::Traits> ITraits; // +0xc8
                };
            }

            namespace ClassTraits
            {
                class Traits;
            }
            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns; // +0xc8
                };

                namespace fl
                {
                    class Object : public Traits
                    {
                    public:
                        char _pad[240 - 208];
                    };

                    class Namespace : public Object
                    {
                    public:
                        Ptr<NamespaceInstanceFactory> pNamespaceFactory; // +0xf0

                        Pickable<Instances::fl::Namespace> MakeInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };

                    class XML : public Object
                    {
                    };
                }
            }

            class Object : public GASRefCountBase
            {
            public:
                SPtr<Traits> pTraits; // +0x28
                void* DynAttrs; // +0x30
                void* pUserDataHolder; // +0x38

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
            };

            class Instance : public Object
            {
            public:
                Instance(InstanceTraits::Traits& t);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                    };

                    class Namespace : public GASRefCountBase
                    {
                    public:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef; // +0x30
                        ASString Uri; // +0x38
                        Ptr<NamespaceInstanceFactory> pFactory; // +0x40
                        Value Prefix; // +0x48

                        __forceinline Namespace(VM& vm, NamespaceInstanceFactory* pfactory, Abc::NamespaceKind kind, const ASString& uri, const Value& prefix, bool isInterface = false)
                            : GASRefCountBase(vm.GetGC())
                            , Kind(kind)
                            , IsInterface(isInterface)
                            , VMRef(vm)
                            , Uri(uri)
                            , pFactory(pfactory)
                            , Prefix(prefix)
                        {}

                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }
                    };

                    class XML : public Object
                    {
                    public:
                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1
                        };

                        ASString Text; // +0x40
                        SPtr<XML> Parent; // +0x48

                        XML(InstanceTraits::Traits& t, const ASString& n, XML* p = 0)
                            : Object(t), Text(n), Parent(p)
                        {}

                        virtual void v08() {}
                        virtual void v10() {}
                        virtual void v18() {}
                        virtual void v20() {}
                        virtual void v28() {}
                        virtual void v30() {}
                        virtual void v38() {}
                        virtual void v40() {}
                        virtual void v48() {}
                        virtual void v50() {}
                        virtual void v58() {}
                        virtual void v60() {}
                        virtual void v68() {}
                        virtual void v70() {}
                        virtual void v78() {}
                        virtual void v80() {}
                        virtual void v88() {}
                        virtual void v90() {}
                        virtual void v98() {}
                        virtual void va0() {}
                        virtual void va8() {}
                        virtual void vb0() {}
                        virtual void AppendChild(const SPtr<XML>& child) {} // +0xb8
                        virtual void vc0() {}
                        virtual void vc8() {}
                        virtual Kind GetType() const { return kNone; } // +0xd0
                        virtual void vd8() {}
                        virtual void ve0() {}
                        virtual void ve8() {}
                        virtual void vf0() {}
                        virtual void vf8() {}
                        virtual void v100() {}
                        virtual void v108() {}
                        virtual void v110() {}
                        virtual void v118() {}
                        virtual void v120() {}
                        virtual void v128() {}
                        virtual void v130() {}
                        virtual void v138() {}
                        virtual void v140() {}
                        virtual void v148() {}
                        virtual void v150() {}
                        virtual void v158() {}
                        virtual void v160() {}
                        virtual void v168() {}
                        virtual void v170() {}
                        virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, bool inherit = false) const { return 0; } // +0x178
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, bool inherit = false) const { return 0; } // +0x180
                    };

                    class XMLElement : public XML
                    {
                    public:
                        SPtr<Namespace> Ns; // +0x50
                        ArrayLH<SPtr<Namespace>, 2> Namespaces; // +0x58
                        ArrayLH<SPtr<XMLAttr>, 2> Attrs; // +0x70
                        ArrayLH<SPtr<XML>, 2> Children; // +0x88

                        XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p = 0);
                    };

                    class XMLAttr : public XML
                    {
                    public:
                        SPtr<Namespace> Ns; // +0x50
                        ASString Data; // +0x58

                        XMLAttr(InstanceTraits::Traits& t, const ASString& n, XML* p, const Namespace& ns, const ASString& v)
                            : XML(t, n, p), Ns(0), Data(v)
                        {
                            Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix());
                        }
                    };
                }
            }

            // src: PC_PDB_2019 0x142168280. In this file in the original, so the compiler sees that the name does not escape.
            Instances::fl::XMLElement::XMLElement(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, XML* p)
                : XML(t, n, p)
            {
                Ns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), ns.GetPrefix());
            }

            __forceinline Pickable<Instances::fl::Namespace> InstanceTraits::fl::Namespace::MakeInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
            {
                unsigned int allocStat = 328;
                void* mem = Memory::pGlobalHeap->AllocAutoHeap(this, sizeof(Instances::fl::Namespace), &allocStat);
                return Pickable<Instances::fl::Namespace>(
                    mem ? ::new (mem) Instances::fl::Namespace(GetVM(), pNamespaceFactory, kind, uri, prefix) : 0
                );
            }

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone = 0,
                    kElement = 1
                };

                const char NsSep; // +0x00
                Kind NodeKind; // +0x04
                InstanceTraits::fl::XML& ITr; // +0x08
                XML_ParserStruct* Parser; // +0x10
                SPtr<Instances::fl::XML> pCurrElem; // +0x18
                ArrayDH<SPtr<Instances::fl::XML>, 2> RootElements; // +0x20
                ASString Text; // +0x40
                ArrayDH_POD<Kind, 2> KindStack; // +0x48

            private:
                void SetNodeKind(Kind k);
                static void StartElementExpatCallback(void* userData, const char* name, const char** atts);
            };
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void XMLParser::StartElementExpatCallback(void* userData, const char* name, const char** atts)
{
    XMLParser* pThis = static_cast<XMLParser*>(userData);
    pThis->SetNodeKind(kElement);
    pThis->KindStack.PushBack(kElement);

    InstanceTraits::fl::XML& itr = pThis->ITr;
    VM& vm = itr.GetVM();
    StringManager& sm = vm.GetStringManager();
    ArrayDH<SPtr<Instances::fl::Namespace>, 2> namespaces(vm.GetMemoryHeap());

    for (UInt32 i = 0; atts[i]; ++i)
    {
        const char* attr = atts[i];
        UPInt len = strlen(attr);

        if (len > 0 && attr[0] == pThis->NsSep)
        {
            vm.ThrowUninitializedError(VM::Error(VM::eXMLParserError, vm));
            XML_StopParser(pThis->Parser, 0);
            return;
        }

        if (len > 4 &&
            attr[0] == 'x' && attr[1] == 'm' && attr[2] == 'l' && attr[3] == 'n' && attr[4] == 's')
        {
            ASString prefix = sm.CreateEmptyString();
            if (len > 5 && attr[5] == pThis->NsSep)
                prefix = sm.CreateString(attr + 6);

            ASString uri = sm.CreateString(atts[++i]);
            Instances::fl::Namespace* pNs;
            {
                InstanceTraits::fl::Namespace& nsTraits =
                    static_cast<InstanceTraits::fl::Namespace&>(*vm.TraitsNamespace->ITraits);
                Value prefixVal(prefix);
                unsigned int allocStat = 328;
                void* mem = Memory::pGlobalHeap->AllocAutoHeap(&nsTraits, sizeof(Instances::fl::Namespace), &allocStat);
                pNs = mem ? ::new (mem) Instances::fl::Namespace(nsTraits.GetVM(), nsTraits.pNamespaceFactory, Abc::NS_Public, uri, prefixVal) : 0;
            }
            SPtr<Instances::fl::Namespace> spNs(pNs, PickValue);
            namespaces.PushBack(spNs);
        }
        else
        {
            ++i;
        }
    }

    const char* dot = strchr(name, pThis->NsSep);
    if (dot == name)
    {
        vm.ThrowUninitializedError(VM::Error(VM::eXMLParserError, vm));
        XML_StopParser(pThis->Parser, 0);
        return;
    }

    ASString ns_prefix = sm.CreateEmptyString();
    ASString el_name = sm.CreateEmptyString();
    if (dot)
    {
        ns_prefix = sm.CreateString(name, dot - name);
        el_name = sm.CreateString(dot + 1);
    }
    else
    {
        el_name = sm.CreateString(name);
    }

        Instances::fl::Namespace* ns = 0;
        for (UPInt i = 0; i < namespaces.GetSize(); ++i)
        {
            Instances::fl::Namespace* pCur = namespaces[i];
            if (pCur->GetPrefix().IsString() && pCur->GetPrefix().AsString() == ns_prefix)
            {
                ns = pCur;
                break;
            }
        }

        if (!ns)
        {
            if (pThis->pCurrElem)
                ns = pThis->pCurrElem->FindNamespaceByPrefix(ns_prefix, false);

            if (!ns)
            {
                if (ns_prefix.GetSize() == 0)
                {
                    ns = vm.GetDefXMLNamespace();
                    if (ns)
                    {
                        struct UriLoopIdx { UPInt i; } uIdx = { 0 };
                        for (; uIdx.i < namespaces.GetSize(); ++uIdx.i)
                        {
                            if (namespaces[uIdx.i]->GetUri() == ns->GetUri())
                            {
                                ns = namespaces[uIdx.i];
                                goto ns_resolved;
                            }
                        }
                        if (pThis->pCurrElem)
                        {
                            Instances::fl::Namespace* found = pThis->pCurrElem->FindNamespaceByURI(ns->GetUri(), false);
                            if (found)
                                ns = found;
                        }
                    }
                    else
                    {
                        ns = vm.GetPublicNamespace();
                    }
                }
                else
                {
                    vm.ThrowUninitializedError(VM::Error(VM::eXMLPrefixNotBound, vm));
                    XML_StopParser(pThis->Parser, 0);
                    return;
                }
            }
        }
ns_resolved:

        Instances::fl::XML* pCurr = pThis->pCurrElem.GetPtr();
        void* elMem = itr.GetVM().GetMemoryHeap()->Alloc(sizeof(Instances::fl::XMLElement), 0);
        Instances::fl::XMLElement* xmlEl = elMem
            ? ::new (elMem) Instances::fl::XMLElement(itr, *ns, el_name, pCurr)
            : 0;
    SPtr<Instances::fl::XML> ptr_el(xmlEl, PickValue);

    if (pThis->pCurrElem && pThis->pCurrElem->GetType() == Instances::fl::XML::kElement)
        pThis->pCurrElem->AppendChild(ptr_el);
    else
        pThis->RootElements.PushBack(ptr_el);

    for (UPInt i = 0; i < namespaces.GetSize(); ++i)
    {
        if (namespaces[i]->GetPrefix().IsString())
            xmlEl->Namespaces.PushBack(namespaces[i]);
    }

    ASString attr_name = sm.CreateEmptyString();
    for (UInt32 i = 0; atts[i]; ++i)
    {
        const char* attrStr = atts[i];
        UPInt len = strlen(attrStr);

        if (len > 4 &&
            attrStr[0] == 'x' && attrStr[1] == 'm' && attrStr[2] == 'l' && attrStr[3] == 'n' && attrStr[4] == 's')
        {
            ++i;
            continue;
        }

        const char* attrDot = strchr(attrStr, pThis->NsSep);
        ASString attrVal = sm.CreateString(atts[++i]);
        Instances::fl::Namespace* attrNs;
        if (!attrDot)
        {
            attr_name = sm.CreateString(attrStr);
            attrNs = vm.GetPublicNamespace();
        }
        else
        {
            ASString attrPrefix = sm.CreateString(attrStr, attrDot - attrStr);
            attr_name = sm.CreateString(attrDot + 1);
            Instances::fl::Namespace* found = ptr_el->FindNamespaceByPrefix(attrPrefix, false);
            attrNs = found ? found : vm.GetPublicNamespace();
        }

        InstanceTraits::Traits* attrTraits = static_cast<InstanceTraits::Traits*>(xmlEl->pTraits.GetPtr());
        void* attrMem = attrTraits->GetVM().GetMemoryHeap()->Alloc(sizeof(Instances::fl::XMLAttr), 0);
        Instances::fl::XMLAttr* attrObj = attrMem
            ? ::new (attrMem) Instances::fl::XMLAttr(*attrTraits, attr_name, xmlEl, *attrNs, attrVal)
            : 0;
        SPtr<Instances::fl::XMLAttr> spAttr(attrObj, PickValue);
        xmlEl->Attrs.PushBack(spAttr);
    }

    pThis->pCurrElem = ptr_el;
}
}   // namespace f4m_1421a08f0
