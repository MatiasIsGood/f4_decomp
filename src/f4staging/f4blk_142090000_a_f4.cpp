// src/f4staging/f4blk_142090000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14209a550
#pragma push_macro("SF_INLINE")
namespace f4m_14209a550 {
#define SF_INLINE __forceinline

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned int UInt32;

    namespace GFx
    {
        class ASStringManager;

        // src: Scaleform SDK (ASStringNode, reference count and hash flags at +0x18)
        class ASStringNode
        {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;          // +00
            ASStringManager* pManager;  // +08
            ASStringNode* pNextAlloc;   // +10
            UInt32 RefCount;            // +18
            UInt32 HashFlags;           // +1C
        };

        // src: Scaleform SDK (ASString)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            UPInt GetHash() const { return pNode->HashFlags & 0x00FFFFFF; }
            bool operator==(const ASString& str) const { return pNode == str.pNode; }

            ASStringNode* pNode;
        };

        // src: Scaleform SDK (ASStringManager, empty string node at +0x40)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            void* pHeap;                  // +00
            void* pStringNodePage;        // +08
            void* pFreeStringNodes;       // +10
            void* pTextBufferPages;       // +18
            void* pFreeTextBuffers;       // +20
            void* pFileName;              // +28
            void* pStringSet;             // +30
            void* pLog;                   // +38
            ASStringNode EmptyStringNode; // +40
        };

        namespace AS3
        {
            class VM;
            class Object;
            class SlotInfo;

            // src: PC_PDB_2019 (CheckResult)
            class CheckResult
            {
            public:
                operator bool() const { return Result; }

                bool Result;
            };

            // src: PC_PDB_2019 (AS3::StringManager, builtin strings then the GFx string manager)
            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];     // +000
                ASStringManager* pStringManager; // +208
            };

            // src: PC_PDB_2019 (GASRefCountBase)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

                void* pRCC;       // +08
                void* pNext;      // +10
                void* pPrev;      // +18
                UInt32 RefCount;  // +20
            };

            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kObject = 12
                };

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(Object* v);

                CheckResult Convert2String(ASString& result) const;

                UInt32 Flags;     // +00
                void* Bonus;      // +08
                Object* VObj;     // +10
                UPInt VExtra;     // +18
            };

            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Multiname, 48 bytes)
            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }

                int Kind;               // +00
                GASRefCountBase* Obj;   // +08
                Value Name;             // +10
            };

            // src: PC_PDB_2019 (Scaleform::GFx::AS3::PropRef, 48 bytes)
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}
                PropRef(Object* _this, const Value* v)
                    : pValue((Value*)((UPInt)v | 1)), This(_this)
                {
                }

                union
                {
                    const SlotInfo* pSI;   // +00
                    Value* pValue;
                };
                UPInt SlotIndex;           // +08
                Value This;                // +10
            };

            // src: PC_PDB_2019 (VM, string manager reference at +0x10)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return *StringManagerRef; }

                virtual ~VM();

                void* pMovieImpl;                 // +08
                StringManager* StringManagerRef;  // +10
            };

            // src: PC_PDB_2019 (Traits, VM pointer at +0x80)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* vtable_slots[16];  // +00
                VM* pVM;                 // +80
            };

            // src: PC_PDB_2019 (Object::DynAttrsKey)
            class DynAttrsKey
            {
            public:
                explicit DynAttrsKey(const ASString& name) : Flags(0), Name(name) {}
                bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

                UPInt Flags;    // +00
                ASString Name;  // +08
            };

            // src: Scaleform SDK (HashNode<DynAttrsKey, Value>)
            struct DynAttrsNode
            {
                DynAttrsKey First;   // +00
                Value Second;        // +10
            };

            // src: Scaleform SDK (HashsetCachedNodeEntry of the DynAttrs hash, 64 bytes)
            struct DynAttrsEntry
            {
                SPInt NextInChain;   // +00
                UPInt HashValue;     // +08
                DynAttrsNode Value;  // +10
            };

            // src: Scaleform SDK (HashSetBase TableType)
            struct DynAttrsTable
            {
                UPInt EntryCount;
                UPInt SizeMask;
                DynAttrsEntry Entries[1];
            };

            // src: Scaleform SDK (HashLH<DynAttrsKey, Value>)
            class DynAttrsType
            {
            public:
                const Value* Get(const DynAttrsKey& key) const
                {
                    const DynAttrsNode* p = 0;
                    SPInt index = findIndex(key);
                    if (index >= 0)
                        p = &pTable->Entries[index].Value;
                    if (p)
                        return &p->Second;
                    return 0;
                }

                SPInt findIndex(const DynAttrsKey& key) const
                {
                    if (!pTable)
                        return -1;
                    UPInt hashValue = key.Name.GetHash() & pTable->SizeMask;
                    UPInt index = hashValue;
                    const DynAttrsEntry* e = &pTable->Entries[index];
                    if (e->NextInChain == -2 || e->HashValue != index)
                        return -1;
                    for (;;) {
                        if (e->HashValue == hashValue && e->Value.First == key)
                            return index;
                        index = e->NextInChain;
                        if (index == (UPInt)-1)
                            break;
                        e = &pTable->Entries[index];
                    }
                    return -1;
                }

                DynAttrsTable* pTable;
            };

            // src: PC_PDB_2019 (Object)
            class Object : public GASRefCountBase
            {
            public:
                virtual PropRef FindDynamicSlot(const Multiname& mn);

                VM& GetVM() const { return pTraits->GetVM(); }

                Traits* pTraits;        // +28
                DynAttrsType DynAttrs;  // +30
                void* pUserDataHolder;  // +38
            };

            inline Value::Value(Object* v) : Flags(kObject), Bonus(0), VObj(v)
            {
                v->AddRef();
            }

            // src: PC_PDB_2019 0x14209a550
            PropRef Object::FindDynamicSlot(const Multiname& mn)
            {
                ASString name(GetVM().GetStringManager().GetStringManager()->GetEmptyStringNode());
                if (!mn.GetName().Convert2String(name))
                    return PropRef();

                const DynAttrsKey key(name);
                return PropRef(this, DynAttrs.Get(key));
            }
        }
    }
}
}   // namespace f4m_14209a550
#pragma pop_macro("SF_INLINE")

// @f4 0x14209a7c0
namespace f4m_14209a7c0 {
// src: PC_PDB_2019 0x14209a7c0 (function name, parameter names, the local name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template; members Data, Size and Policy, GetSize, operator[])
    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASStringManager;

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
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, member pNode, the constructors from a node and from another string, the destructor, operator==)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }

        private:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;
            class PropRef;
            class Multiname;
            class NamespaceSet;
            struct SlotIndex;
            class GlobalSlotIndex;

            namespace Abc
            {
                struct TraitInfo;

                // src: PDB 1.10.155 (enumeration and enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public,
                    NS_Protected,
                    NS_StaticProtected,
                    NS_Private,
                    NS_Explicit,
                    NS_PackageInternal
                };

                // src: PDB 1.10.155 (enumeration, enumerators: the namespace bits of a multiname kind)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 0x03,
                    MN_NS_Qualified = 0x00,
                    MN_NS_Runtime = 0x01,
                    MN_NS_Multi = 0x02
                };

                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, the first slots, member RefCount; the gap holds the collector links and the state word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetUri); the
                    // members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown048[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, member Namespaces, the container type, GetNamespaces)
            class NamespaceSet : public GASRefCountBase
            {
            public:
                typedef ArrayLH<SPtr<Instances::fl::Namespace>, 328, ArrayDefaultPolicy> TContainer;

                const TContainer& GetNamespaces() const { return Namespaces; }

            private:
                TContainer Namespaces;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetNamespace)
            class SlotInfo
            {
            public:
                const Instances::fl::Namespace& GetNamespace() const { return *pNs.GetPtr(); }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // FindSlotValues, GetPrevSlotIndex)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, the rest as a gap)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                unsigned char unknown060[0x68];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, the virtual slots up to InitializeOnDemand)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& name, bool checkProto);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& name);
                virtual CheckResult DeleteProperty(const Multiname& name);
                virtual void Call(const Value& thisVal, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall) = 0;
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& name, const Value& value, int attr);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& name);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name,
                    const Instances::fl::Namespace& ns, unsigned __int64& index);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, the conversion to a string)
            class Value
            {
            public:
                CheckResult Convert2String(ASString& result) const;

            private:
                unsigned long Flags;
                unsigned char unknown004[0x4];
                unsigned char unknown008[0x10];
            };

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_: the first built-in string)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, member StringManagerRef, GetStringManager); the members around it are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, GetName, IsQName, GetNamespace, GetNamespaceSet)
            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }

                Abc::MultinameKindBits getNamespaceBits() const
                {
                    return static_cast<Abc::MultinameKindBits>(Kind & Abc::MN_NS_Mask);
                }

                // MN_NS_Runtime is a qualified name as well: the antonym of MN_NS_Multi
                bool IsQName() const
                {
                    const Abc::MultinameKindBits bits = getNamespaceBits();

                    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
                }

                Instances::fl::Namespace& GetNamespace() const
                {
                    return *static_cast<Instances::fl::Namespace*>(Obj.GetPtr());
                }

                NamespaceSet& GetNamespaceSet() const { return *static_cast<NamespaceSet*>(Obj.GetPtr()); }

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            const SlotInfo* FindFixedSlot(const Traits& t, const ASString& name, const Instances::fl::Namespace& ns,
                unsigned __int64& index, Object* obj);

            // src: PC_PDB_2019 0x14209a7c0 (function name, parameter names, the local name)
            // written after the Scaleform GFx 4.3 source
            const SlotInfo* FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, unsigned __int64& index, Object* obj)
            {
                const Value& vn = mn.GetName();
                StringManager& sm = vm.GetStringManager();
                ASString name = sm.GetBuiltin(AS3Builtin_empty_);

                if (!vn.Convert2String(name))
                    return 0;

                const SlotInfo* si_ptr = 0;

                // A qualified name: the slot of that name in that namespace
                if (mn.IsQName())
                    return AS3::FindFixedSlot(t, name, mn.GetNamespace(), index, obj);

                // A multiname: the first namespace of its set that holds a slot of the name
                const NamespaceSet::TContainer& namespaces = mn.GetNamespaceSet().GetNamespaces();

                const unsigned long* values = t.FindSlotValues(name);
                const unsigned __int64 size = namespaces.GetSize();

                for (unsigned __int64 i = 0; i < size; ++i)
                {
                    const Instances::fl::Namespace& ns = *namespaces[i].GetPtr();

                    if (values != 0)
                    {
                        for (__int64 ind = *values; ind >= 0; ind = t.GetPrevSlotIndex(ind))
                        {
                            index = static_cast<unsigned __int64>(ind);
                            const SlotInfo& si = t.GetSlotInfo(AbsoluteIndex(ind));
                            const Instances::fl::Namespace& cur_ns = si.GetNamespace();

                            if (cur_ns.GetKind() == ns.GetKind())
                            {
                                bool found = false;

                                switch (ns.GetKind())
                                {
                                case Abc::NS_Protected:
                                    found = true;
                                    break;
                                case Abc::NS_Private:
                                    found = (&ns == &cur_ns);
                                    break;
                                default:
                                    found = (cur_ns.GetUri() == ns.GetUri());
                                    break;
                                }

                                if (found)
                                {
                                    si_ptr = &si;
                                    break;
                                }
                            }
                        }
                    }

                    if (obj)
                        si_ptr = obj->InitializeOnDemand(si_ptr, name, ns, index);

                    if (si_ptr)
                        break;
                }

                return si_ptr;
            }
        }
    }
}
}   // namespace f4m_14209a7c0
