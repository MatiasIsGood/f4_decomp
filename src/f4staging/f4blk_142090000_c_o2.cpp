// src/f4staging/f4blk_142090000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14209c340
namespace f4m_14209c340 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned __int64 UInt64;
    typedef unsigned int UInt32;

    struct ArrayDefaultPolicy;

    // src: PC_PDB_2019 (Scaleform::ArrayDH, data pointer and size first)
    template <class T, int SID, class SizePolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;      // +00
        UPInt Size;   // +08
    };

    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class Multiname;
            class Object;
            class SlotInfo;

            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                UInt32 Flags;      // +00
                void* Bonus;       // +08
                UInt64 value[2];   // +10
            };

            // src: PC_PDB_2019
            enum FindPropAttr
            {
                FindGet,
                FindSet,
                FindCall
            };

            // src: PC_PDB_2019 (Scaleform::GFx::AS3::PropRef, 48 bytes)
            class PropRef
            {
            public:
                operator bool() const;

                const SlotInfo* pSI;   // +00
                UPInt SlotIndex;       // +08
                Value This;            // +10
            };

            void FindPropertyWith(PropRef& result, VM& vm, const Value& value, const Multiname& mn,
                                  FindPropAttr attr);

            typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;

            // src: PC_PDB_2019 0x14209c340
            void FindScopeProperty(PropRef& result, VM& vm, UInt64 baseSSInd, const ScopeStackType& scope_stack,
                                   const Multiname& mn)
            {
                for (UPInt i = scope_stack.GetSize(); i > baseSSInd; --i) {
                    FindPropertyWith(result, vm, scope_stack[i - 1], mn, FindGet);
                    if (result) {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14209c340

// @f4 0x14209c3e0
namespace f4m_14209c3e0 {
// src: PC_PDB_2019 0x14209c3e0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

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
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member pNode, operator==)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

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
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetNamespace, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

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
            // GetSlotInfoNum, FindSlotValues, GetPrevSlotIndex, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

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

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209c580 (function name, parameter names)
            // @f4-second-body 0x14209c580
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                // The namespace must match as well: one object can hold equally named slots of different namespaces
                const unsigned long* found = FindSlotValues(name);

                if (found)
                {
                    for (__int64 ind = *found; ind >= 0; ind = GetPrevSlotIndex(ind))
                    {
                        const AbsoluteIndex slot(ind);
                        const SlotInfo& record = GetSlotInfo(slot);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return slot;
                            case Abc::NS_Private:
                                if (&ns == &recordNs)
                                    return slot;
                                break;
                            default:
                                if (recordNs.GetUri() == ns.GetUri())
                                    return slot;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }

            // src: PC_PDB_2019 0x14209c3e0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            const SlotInfo* Slots::FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
            }
        }
    }
}
}   // namespace f4m_14209c3e0

// @f4 0x14209c510
namespace f4m_14209c510 {
// src: PC_PDB_2019 0x14209c510 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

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
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member pNode, operator==)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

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
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetNamespace, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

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
            // GetSlotInfoNum, FindSlotValues, GetPrevSlotIndex, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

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

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209c580 (function name, parameter names)
            // @f4-second-body 0x14209c580
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                // The namespace must match as well: one object can hold equally named slots of different namespaces
                const unsigned long* found = FindSlotValues(name);

                if (found)
                {
                    for (__int64 ind = *found; ind >= 0; ind = GetPrevSlotIndex(ind))
                    {
                        const AbsoluteIndex slot(ind);
                        const SlotInfo& record = GetSlotInfo(slot);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return slot;
                            case Abc::NS_Private:
                                if (&ns == &recordNs)
                                    return slot;
                                break;
                            default:
                                if (recordNs.GetUri() == ns.GetUri())
                                    return slot;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }

            // src: PC_PDB_2019 0x14209c510 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            const SlotInfo* Traits::FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                return Slots::FindSlotInfo(name, ns);
            }
        }
    }
}
}   // namespace f4m_14209c510

// @f4 0x14209c580
namespace f4m_14209c580 {
// src: PC_PDB_2019 0x14209c580 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, operator[])
    template <class Element, int Id, class Sizing>
    class ArrayLH
    {
    public:
        const Element& operator[](unsigned __int64 position) const { return Data[position]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (member)
    template <class Pointee>
    class Ptr
    {
    private:
        Pointee* pObject;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (member, the comparison of two strings)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enumerators)
                enum NamespaceKind
                {
                    NS_Protected = 1,
                    NS_Private = 3
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (members, GetKind, GetUri); the base class's range and the one this function
                    // does not touch are gaps
                    class Namespace
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        uint8_t unknown000[0x28];
                        __int64 Kind : 4;
                        uint8_t unknown030[0x8];
                        ASString Uri;
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

            private:
                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (members, GetNamespace); the flags' range is a gap here
            class SlotInfo
            {
            public:
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }

            private:
                uint8_t unknown000[0x8];
                SPtr<const Instances::fl::Namespace> pNs;
                uint8_t unknown010[0x18];
            };

            // src: PDB 1.10.155 (member, constructor, the assignment, the comparison with a count)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 position) : Index(position) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& source)
                {
                    Index = source.Index;
                    return *this;
                }

                // a negative index lies before every count
                bool operator<(unsigned __int64 count) { return Index < 0 ? true : (unsigned __int64)Index < count; }

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (members, the nested Pair, GetSlotInfo, FindSlotValues, GetPrevSlotIndex,
            // FindSlotInfoIndex and its parameters); the hash set's range is a gap here
            class Slots
            {
            public:
                struct Pair;

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
                const unsigned long* FindSlotValues(const ASString& name) const;
                __int64 GetPrevSlotIndex(__int64 ind) const;

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                uint8_t unknown028[0x8];
            };

            // defined out of the class: the shared headers' own Pair takes the bare name (board L0660)
            struct Slots::Pair
            {
                Ptr<ASStringNode> Key;
                __int64 Prev;
                SlotInfo Value;
            };

            inline const SlotInfo& Slots::GetSlotInfo(AbsoluteIndex ind) const
            {
                if (ind < FirstOwnSlotNum)
                    return Parent->GetSlotInfo(ind);

                return VArray[ind.Get() - FirstOwnSlotNum].Value;
            }

            inline __int64 Slots::GetPrevSlotIndex(__int64 ind) const
            {
                if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                    return Parent->GetPrevSlotIndex(ind);

                return VArray[ind - FirstOwnSlotNum].Prev;
            }

            // The index of the slot called name in ns, or -1. Slots of the same name are chained from the newest
            // back; the namespaces must be of the same kind, and also the same object (private) or of the same URI
            // (all but protected).
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                const unsigned long* newest = FindSlotValues(name);
                if (newest)
                {
                    for (__int64 position = *newest; position >= 0; position = GetPrevSlotIndex(position))
                    {
                        const AbsoluteIndex candidate(position);
                        const SlotInfo& info = GetSlotInfo(candidate);
                        const Instances::fl::Namespace& current = info.GetNamespace();

                        if (current.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return candidate;
                            case Abc::NS_Private:
                                if (&ns == &current)
                                    return candidate;
                                break;
                            default:
                                if (current.GetUri() == ns.GetUri())
                                    return candidate;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }
        }
    }
}
}   // namespace f4m_14209c580

// @f4 0x14209c690
namespace f4m_14209c690 {
namespace Scaleform
{
template <typename T>
class Ptr
{
public:
    T* pObject;

    Ptr(T* p = 0)
    {
        if (p)
        {
            p->AddRef();
        }
        pObject = p;
    }

    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    T* GetPtr() const
    {
        return pObject;
    }
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;

    void AddRef()
    {
        ++RefCount;
    }

    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3
{
class ASStringNodePtrHashFunc
{
public:
    static unsigned int Hash(const Ptr<ASStringNode>& key)
    {
        return key.GetPtr()->HashFlags;
    }
};
}  // namespace AS3
}  // namespace GFx

template <typename C, typename HashF>
class HashSetBase
{
public:
    struct Entry
    {
        intptr_t NextInChain;
        C Value;

        bool IsEmpty() const
        {
            return NextInChain == -2;
        }
    };

    struct TableType
    {
        uintptr_t EntryCount;
        uintptr_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    template <typename K>
    __forceinline intptr_t findIndexCore(const K& key, uintptr_t hashValue) const
    {
        const TableType* table = pTable;
        if (table == 0)
        {
            return -1;
        }

        uintptr_t sizeMask = table->SizeMask;
        uintptr_t index = hashValue & sizeMask;
        intptr_t idx = static_cast<intptr_t>(index);
        const Entry* pEntry = &table->Entries[index];
        if (pEntry->IsEmpty() || (HashF::Hash(pEntry->Value.First) & sizeMask) != index)
        {
            return -1;
        }

        for (;;)
        {
            if ((HashF::Hash(pEntry->Value.First) & sizeMask) == index &&
                pEntry->Value.First.GetPtr() == key.GetPtr())
            {
                return idx;
            }
            idx = pEntry->NextInChain;
            if (idx == -1)
            {
                break;
            }
            pEntry = &table->Entries[idx];
        }
        return -1;
    }

    template <typename K>
    __forceinline const C* Get(const K& key) const
    {
        intptr_t index = findIndexCore(key, HashF::Hash(key));
        return (index >= 0) ? &pTable->Entries[index].Value : 0;
    }
};

template <typename C, typename U, typename HashF, int SID>
class HashUncachedLH
{
public:
    struct Node
    {
        C First;
        U Second;
    };

    HashSetBase<Node, HashF> mHash;

    template <typename K>
    __forceinline const U* Get(const K& key) const
    {
        const Node* p = mHash.Get(key);
        return p ? &p->Second : 0;
    }
};

template <typename T, int SID, typename P>
class ArrayLH
{
public:
    T* Data;
    uintptr_t Size;
    uintptr_t PolicyCapacity;
};

class ArrayDefaultPolicy
{
};

namespace GFx
{
namespace AS3
{
class Slots
{
public:
    struct SlotPair
    {
        unsigned long Value;
        Ptr<ASStringNode> Key;
    };

    unsigned __int64 FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair, 332, ArrayDefaultPolicy> VArray;
    HashUncachedLH<Ptr<ASStringNode>, unsigned long, ASStringNodePtrHashFunc, 333> Set;

    unsigned long const* FindSlotValues(GFx::ASString const& name) const;
};
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14209c690
unsigned long const* Scaleform::GFx::AS3::Slots::FindSlotValues(Scaleform::GFx::ASString const& name) const
{
    const unsigned long* pResult = Set.Get(Ptr<GFx::ASStringNode>(name.pNode));
    return pResult;
}
}   // namespace f4m_14209c690

// @f4 0x14209c750
namespace f4m_14209c750 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14209c750();
};

int BGSActionData::FUN_14209c750() {
    return 0;
}
}   // namespace f4m_14209c750

// @f4 0x14209c760
namespace f4m_14209c760 {
// src: PC_PDB_2019 0x14209c760
typedef unsigned int UInt32;
typedef unsigned long long UInt64;

extern "C" int strcmp(const char*, const char*);

struct BSFixedStringData
{
	char _pad0[0x18];
	UInt64 uiPtr;
};

struct FindItem
{
	char _pad0[0x20];
	UInt32 uiFlags;
	char _pad1[0xc];
	void* pOwner;
	char _pad2[0x60];
	BSFixedStringData* pName;
};

struct FindOwner
{
	char _pad0[0x2b8];
	FindItem** pArray;
	UInt64 uiCount;
};

extern "C" FindItem** FUN_14209c760(FindOwner* pObj, FindItem** ppOut, const char* pName, void* pOwner)
{
	UInt64 uiCount = pObj->uiCount;

	for (UInt64 i = 0; i < uiCount; ++i)
	{
		FindItem* pItem = pObj->pArray[i];
		const char* pText = (const char*)((pItem->pName->uiPtr & 0xfffffffffffffffcULL) + 0xc);

		if (strcmp(pText, pName) == 0 && pItem->pOwner == pOwner)
		{
			FindItem* pFound = pObj->pArray[i];
			*ppOut = pFound;

			if (pFound)
				pFound->uiFlags = (pFound->uiFlags + 1) & 0x8fbfffff;

			return ppOut;
		}
	}

	*ppOut = 0;
	return ppOut;
}
}   // namespace f4m_14209c760

// @f4 0x14209c830
namespace f4m_14209c830 {
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    unsigned __int64 unk10;
    unsigned int RefCount;
    unsigned int HashFlags;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

struct ASStringNodeHashFunc
{
    unsigned __int64 operator()(ASStringNode* node) const { return node->HashFlags; }
};

struct SlotPair
{
    ASStringNode* First;
    __int64 Second;
};

struct SlotEntry
{
    __int64 NextInChain;
    SlotPair Value;

    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return ASStringNodeHashFunc()(Value.First) & mask; }
};

struct SlotTableType
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct SlotHashSet
{
    SlotTableType* pTable;

    SlotEntry& E(unsigned __int64 index) const { return ((SlotEntry*)(pTable + 1))[index]; }
};

class SlotContainerType
{
public:
    const __int64* FindValues(const ASString& k) const;

    unsigned __int64 Size;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    SlotHashSet KVHashSet;
};

// src: PC_PDB_2019 0x14209c830
const __int64* SlotContainerType::FindValues(const ASString& k) const
{
    SlotTableType* table = KVHashSet.pTable;
    ASStringNode* key = k.pNode;
    if (!table)
        return 0;
    unsigned __int64 hashValue = ASStringNodeHashFunc()(key) & table->SizeMask;
    unsigned __int64 index = hashValue;
    const SlotEntry* e = &KVHashSet.E(index);
    if (e->IsEmpty() || e->GetCachedHash(table->SizeMask) != index)
        return 0;
    for (;;)
    {
        if (e->GetCachedHash(table->SizeMask) == hashValue && e->Value.First == key)
        {
            if ((__int64)index < 0)
                return 0;
            const SlotPair* r = &KVHashSet.E(index).Value;
            return r ? &r->Second : 0;
        }
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            return 0;
        e = &KVHashSet.E(index);
    }
}

}}}
}   // namespace f4m_14209c830
