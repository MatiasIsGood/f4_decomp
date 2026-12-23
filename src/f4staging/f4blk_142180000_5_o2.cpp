// src/f4staging/f4blk_142180000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142185080
namespace f4m_142185080 {
void FUN_14208b990(void*, void*);

void* FUN_142185080(void* apArg1, void* apArg2)
{
    FUN_14208b990(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142185080

// @f4 0x1421850a0
namespace f4m_1421850a0 {
// src: PC_PDB_2019 0x1421850a0 (function name, class names)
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

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool Result;
            };

            // src: PDB 1.10.155 (member, GetKind, IsAttr)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                // 8: the attribute flag of the kind
                bool IsAttr() const { return (static_cast<unsigned int>(GetKind()) & 0x8) != 0; }

                Abc::MultinameKind Kind;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(T* p) { return SetPtr(p); }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                operator T*() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (base, slots, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknownVirtual028();
                virtual void unknown030();
                virtual void unknown038();

            protected:
                virtual CheckResult DeleteProperty(const Multiname& prop_name);

            public:
                uint8_t unknown028[0x18];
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

                    // src: PDB 1.10.155 (base, members, SetParent, Matches)
                    class XML : public Object
                    {
                    public:
                        void SetParent(XML* parent) { Parent = parent; }
                        bool Matches(const Multiname& prop_name) const;

                        uint8_t unknown040[0x8];
                        SPtr<XML> Parent;
                    };

                    class XMLAttr : public XML
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetAttr, DeleteProperty)
                    class XMLElement : public XML
                    {
                    public:
                        XMLAttr* GetAttr(unsigned __int64 index) const { return Attrs[index]; }

                        uint8_t unknown050[0x20];
                        ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;

                    protected:
                        virtual CheckResult DeleteProperty(const Multiname& prop_name);
                    };

                    CheckResult XMLElement::DeleteProperty(const Multiname& prop_name)
                    {
                        // an attribute name deletes matching attributes
                        if (prop_name.IsAttr())
                        {
                            // removing one moves the rest down, so the index only advances past a kept one
                            for (unsigned __int64 index = 0; index < Attrs.GetSize();)
                            {
                                XMLAttr* attribute = GetAttr(index);
                                if (attribute->Matches(prop_name))
                                {
                                    attribute->SetParent(0);
                                    Attrs.RemoveAt(index);
                                }
                                else
                                {
                                    ++index;
                                }
                            }
                            return true;
                        }

                        // any other name deletes matching children
                        for (unsigned __int64 index = 0; index < Children.GetSize();)
                        {
                            XML* node = Children[index];
                            if (node->Matches(prop_name))
                            {
                                node->SetParent(0);
                                Children.RemoveAt(index);
                            }
                            else
                            {
                                ++index;
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421850a0

// @f4 0x142185460
namespace f4m_142185460 {
namespace Scaleform {

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();

    char pad00[0x18];
    uint32_t RefCount;      // 0x18
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

namespace Impl {

template <class T1, class T2, class T3>
struct Triple
{
    T1 first;
    T2 second;
    T3 third;
};

}
}
}

template <class T> struct ConstructorMov { static void DestructArray(T* p, size_t count); };

// src: PC_PDB_2019 0x142185460
template <>
void ConstructorMov<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long> >::DestructArray(
    GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>* p, size_t count)
{
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~Triple();
}
}
}   // namespace f4m_142185460

// @f4 0x1421854b0
namespace f4m_1421854b0 {
struct RefCounted_142084670;
void FUN_1420c6790(RefCounted_142084670*);

struct RefCounted_1421854b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;     
};

void FUN_1421854b0(uint64_t* slots, uint64_t count)
{
    uint64_t* slot = slots + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                RefCounted_1421854b0* object = (RefCounted_1421854b0*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    FUN_1420c6790((RefCounted_142084670*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace f4m_1421854b0

// @f4 0x1421855f0
namespace f4m_1421855f0 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T, int StatId> struct AllocatorDH_POD;

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    void Resize(uint64_t newSize);

    T* pData;
    uint64_t size;
};

namespace GFx { namespace AS3 {

class XMLParser
{
public:
    enum Kind { Kind_Unknown };
    typedef ArrayDataDH<Kind, AllocatorDH_POD<Kind, 2>, ArrayDefaultPolicy> KindStack;

    void EndDoctypeDecl() { elementKinds.Resize(elementKinds.size - 1); }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    KindStack elementKinds;     // 0x48: what the parser is inside of, innermost last
};

} }

}

// expat calls this at the end of the document type declaration: the parser leaves it again.
void FUN_1421855f0(void* userData)
{
    static_cast<Scaleform::GFx::AS3::XMLParser*>(userData)->EndDoctypeDecl();
}
}   // namespace f4m_1421855f0

// @f4 0x142185600
namespace f4m_142185600 {
struct RefCounted_142084670;

struct Object2_142185600
{
    const char* text;                                       
};

struct Object_142185600
{
    uint64_t unk00;                                         
    uint64_t unk08;                                         
    uint64_t unk10;                                         
    Object_142185600* head;                                 
    uint32_t refCount;                                      
    uint8_t unk24[0x1c];                                    
    Object2_142185600* name;                            
    Object_142185600* next;                                 
    uint64_t count;                                         
};

void FUN_14219e310(Object_142185600* object, int value);
void FUN_14219c820(Object_142185600** list, uint64_t index);
void FUN_1420c6790(RefCounted_142084670*);

static inline void IncRef_142185600(Object_142185600* object)
{
    uint32_t count = object->refCount;
    object->refCount = (count + 1) & 0x8fbfffff;
}

static inline void Release_142185600(Object_142185600* object)
{
    uint32_t count = object->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    object->refCount = count - 1;
    FUN_1420c6790((RefCounted_142084670*)object);
}

void FUN_142185600(Object_142185600* local, const char* name)
{
    FUN_14219e310(local, 1);
    FUN_14219c820(&local->next, local->count - 1);

    Object_142185600** slot = &local->head;
    while (*slot != 0)
    {
        Object_142185600* node = *slot;
        Object_142185600* next = node->next;
        if (next == 0)
            break;

        IncRef_142185600(next);
        if (&local != slot)
        {
            IncRef_142185600(next);
            Object_142185600* old = *slot;
            if (old != 0)
            {
                if (((uintptr_t)old & 1) != 0)
                    *slot = (Object_142185600*)((uintptr_t)old - 1);
                else
                    Release_142185600(old);
            }
            *slot = next;
        }

        if (strcmp(node->name->text, name) == 0)
        {
            if (((uintptr_t)next & 1) == 0)
                Release_142185600(next);
            return;
        }
        if (((uintptr_t)next & 1) == 0)
            Release_142185600(next);
    }
}
}   // namespace f4m_142185600

// @f4 0x142185750
namespace f4m_142185750 {
int FUN_142182760();

bool FUN_142185750()
{
    return (FUN_142182760() == 0);
}
}   // namespace f4m_142185750

// @f4 0x142185770
namespace f4m_142185770 {
namespace Scaleform
{
    template<class T1, class T2>
    struct Pair
    {
        T1 First;
        T2 Second;
    };

    struct ArrayDefaultPolicy;

    template<class T, int SID, class SizePolicy>
    class ArrayDH;

    namespace GFx { namespace AS3
    {
        typedef double Number;

        class Value;
        class VM;

        namespace Impl
        {
            class CompareOn
            {
            public:
                bool Equal(const Pair<const Value*, unsigned long>& a, const Pair<const Value*, unsigned long>& b) const;

            private:
                Number Compare(const Value& a, const Value& b) const;

                VM&                                                Vm;
                const ArrayDH<Value, 2, ArrayDefaultPolicy>&         Fields;
                const ArrayDH<unsigned long, 2, ArrayDefaultPolicy>& Flags;
            };

            // src: PC_PDB_2019 0x142185770
            bool CompareOn::Equal(const Pair<const Value*, unsigned long>& a, const Pair<const Value*, unsigned long>& b) const
            {
                return Compare(*a.First, *b.First) == 0;
            }
        }
    } }
}
}   // namespace f4m_142185770

// @f4 0x1421857a0
namespace f4m_1421857a0 {
// src: PC_PDB_2019 0x1421857a0
namespace Scaleform
{
	template <class T1, class T2>
	struct Pair
	{
		T1	first;
		T2	second;
	};

	namespace GFx
	{
		namespace AS3
		{
			class Value;
			class VM;

			namespace Impl
			{
				// Orders a pair of values; a result of zero means the two values are equal.
				struct CompareValuePtr
				{
					const bool	Desc;
					VM&			Vm;
					const Value& Func;

					bool	Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& a,
								const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& b) const;

				private:
					int		Compare(const Value& a, const Value& b) const;
				};

				bool CompareValuePtr::Equal(const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& a,
											const Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>& b) const
				{
					return Compare(*a.first, *b.first) == 0;
				}
			}
		}
	}
}
}   // namespace f4m_1421857a0

// @f4 0x1421859b0
namespace f4m_1421859b0 {
struct Object_1421859b0
{
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();

    uint8_t field08[0x38];
    void* field40;
};

int FUN_1421859b0(Object_1421859b0* a, Object_1421859b0* b)
{
    if (a == b)
        return 1;

    int bKind = b->unkd0();
    int aKind = a->unkd0();
    if (aKind != bKind)
        return 2;

    return a->field40 != b->field40 ? 2 : 0;
}
}   // namespace f4m_1421859b0

// @f4 0x142185a30
namespace f4m_142185a30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            enum Boolean3
            {
                boolean_undefined = 0,
                boolean_true = 1,
                boolean_false = 2
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        virtual Boolean3 EqualsInternal(const XML& other);

                        uint8_t unknown008[0x50];
                        uint64_t unknown058;
                    };

                    class XMLAttr : public XML
                    {
                    };
                }
            }
        }
    }
}

Scaleform::GFx::AS3::Boolean3 FUN_142185a30(
    Scaleform::GFx::AS3::Instances::fl::XMLAttr* object,
    const Scaleform::GFx::AS3::Instances::fl::XML& other)
{
    Scaleform::GFx::AS3::Boolean3 result =
        object->Scaleform::GFx::AS3::Instances::fl::XML::EqualsInternal(other);
    if (result == Scaleform::GFx::AS3::boolean_undefined)
    {
        result = (object->unknown058 == other.unknown058)
            ? Scaleform::GFx::AS3::boolean_true
            : Scaleform::GFx::AS3::boolean_false;
    }
    return result;
}
}   // namespace f4m_142185a30

// @f4 0x142185a70
namespace f4m_142185a70 {
int FUN_1421859b0();

int FUN_142185a70()
{
    int result = FUN_1421859b0();
    return (result == 0 ? 1 : result);
}
}   // namespace f4m_142185a70

// @f4 0x142185a90
namespace f4m_142185a90 {
namespace Scaleform {

// src: PC_PDB_2019 array type; capacity follows the size.
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PC_PDB_2019 type of the XML element arrays.
template <class T, int Stat, class Policy>
class ArrayLH
{
public:
    const T& operator[](size_t index) const { return Data[index]; }
    size_t GetSize() const { return Size; }
    const T* GetDataPtr() const { return Data; }

private:
    T* Data;
    size_t Size;
    Policy PolicyData;
};

namespace GFx {

struct ASStringNode;

// src: PC_PDB_2019 type name; equality compares interned string nodes.
class ASString
{
public:
    bool operator==(const ASString& other) const { return pNode == other.pNode; }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Traits;
class VM;

// src: reasoned names for the common object state preceding the XML fields.
class Object
{
public:
    virtual ~Object();

private:
    Object* pNext;
    Object* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    Traits* pTraits;
    Object* pPrototype;
    void* pDynamicSlots;
};

// src: PC_PDB_2019 enum type; values inferred from the comparison paths.
enum Boolean3
{
    Boolean3_Undefined,
    Boolean3_True,
    Boolean3_False
};

// src: PC_PDB_2019 pointer type in the XML layouts.
template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

// src: PC_PDB_2019 return type of AbstractEqual.
class CheckResult
{
public:
    explicit CheckResult(bool succeeded) : Succeeded(succeeded) {}

private:
    bool Succeeded;
};

// src: PC_PDB_2019 member names; type and weak-reference masks identify retained values.
class Value
{
public:
    Value() : Flags(0), pWeakProxy(0) {}

    ~Value()
    {
        const uint32_t flags = Flags;
        const int kind = flags & KindMask;
        if (kind > LastPrimitiveKind)
        {
            const unsigned char weakRef = static_cast<unsigned char>(flags >> WeakRefShift);
            if (weakRef & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void AssignUnsafe(Object* object) throw(); // Q14: These operations use the runtime's nonthrowing path.

private:
    enum
    {
        LastPrimitiveKind = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    void ReleaseWeakRef() throw(); // Q14: These operations use the runtime's nonthrowing path.
    void ReleaseInternal() throw(); // Q14: These operations use the runtime's nonthrowing path.

    uint32_t Flags;
    void* pWeakProxy;
    uint64_t ValueData;
    uint64_t ExtraData;
};

CheckResult AbstractEqual(bool& result, const Value& left, const Value& right) throw(); // Q14: These operations use the runtime's nonthrowing path.

namespace Instances {
namespace fl {

// src: PC_PDB_2019 XML base class.
class Object : public AS3::Object
{
};

// src: PC_PDB_2019 type name; namespace equality compares the URI and kind.
class Namespace
{
public:
    bool operator==(const Namespace& other) const
    {
        return Uri == other.Uri && ((Flags ^ other.Flags) & KindMask) == 0;
    }

private:
    enum { KindMask = 0xf };

    virtual ~Namespace();

    Namespace* pNext;
    Namespace* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    unsigned char Flags;
    unsigned UriHash;
    void* pFactory;
    ASString Uri;
};

// src: PC_PDB_2019 layout
class XML : public Object
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

// src: PC_PDB_2019 type name; content equality compares the name, namespace and text.
class XMLAttr : public XML
{
public:
    bool operator==(const XMLAttr& other) const
    {
        return Text == other.Text &&
               ((!Ns.GetPtr() && Ns.GetPtr() == other.Ns.GetPtr()) ||
                (Ns.GetPtr() && other.Ns.GetPtr() && *Ns == *other.Ns)) &&
               Data == other.Data;
    }

private:
    SPtr<Namespace> Ns;
    ASString Data;
};

// src: PC_PDB_2019 layout
class XMLElement : public XML
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x142185a90
Boolean3 XMLElement::EqualsInternal(const XML& other)
{
    Boolean3 result = XML::EqualsInternal(other);
    if (result == Boolean3_Undefined)
    {
        const XMLElement& element = static_cast<const XMLElement&>(other);
        if (!(*Ns == *element.Ns))
            return Boolean3_False;

        const size_t attrCount = Attrs.GetSize();
        if (attrCount != element.Attrs.GetSize())
            return Boolean3_False;
        const size_t childCount = Children.GetSize();
        if (childCount != element.Children.GetSize())
            return Boolean3_False;

        for (size_t index = 0; index < attrCount; ++index)
        {
            const XMLAttr& attr = *Attrs[index];
            bool found = false;
            for (size_t match = 0; match < attrCount; ++match)
            {
                if (attr == *element.Attrs[match])
                {
                    found = true;
                    break;
                }
            }

            if (!found)
                return Boolean3_False;
        }

        for (size_t childIndex = 0; childIndex < childCount; ++childIndex)
        {
            bool equal;
            {
                Value right;
                right.AssignUnsafe(element.Children[childIndex].GetPtr());
                Value left;
                left.AssignUnsafe(Children[childIndex].GetPtr());
                AbstractEqual(equal, left, right);
            }
            if (!equal)
                return Boolean3_False;
        }

        result = Boolean3_True;
    }
    return result;

}

}
}
}
}
}
}   // namespace f4m_142185a90

// @f4 0x142185c90
namespace f4m_142185c90 {
namespace Scaleform { namespace GFx { namespace AS3 {
enum Boolean3 { undefined3, true3, false3 };
namespace Instances { namespace fl {
class XML {
public:
    virtual ~XML();
    virtual Boolean3 EqualsInternal(const XML& other);
};
class XMLProcInstr : public XML {
public:
    virtual Boolean3 EqualsInternal(const XML& other);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* Target;   // 50 (ASString node)
};
}}
}}}

// src: PC_PDB_2019 0x142185c90
Scaleform::GFx::AS3::Boolean3 Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::EqualsInternal(const XML& other) {
    Boolean3 result = XML::EqualsInternal(other);
    if (result == undefined3)
        result = Target == static_cast<const XMLProcInstr&>(other).Target ? true3 : false3;
    return result;
}
}   // namespace f4m_142185c90

// @f4 0x142185cd0
namespace f4m_142185cd0 {
struct TextBuffer_142185cd0
{
    const char* data;            
    uint8_t unk08[0x18];         
    uint32_t length;             
};

struct TextHolder_142185cd0
{
    TextBuffer_142185cd0* text;  
};

struct XmlOutput_142185cd0;

uint32_t FUN_14211cf90(const char** position);
void FUN_142124340(XmlOutput_142185cd0* output, const char* entity, uint32_t length);
void FUN_1421240c0(XmlOutput_142185cd0* output, uint32_t codepoint);

void FUN_142185cd0(XmlOutput_142185cd0* output, TextHolder_142185cd0* source)
{
    const TextBuffer_142185cd0* text = source->text;
    const char* position = text->data;
    const char* end = position + text->length;

    while (position < end)
    {
        uint32_t codepoint = FUN_14211cf90(&position);
        switch (codepoint)
        {
        case 9:
            FUN_142124340(output, "&#x9;", 5);
            break;
        case 10:
            FUN_142124340(output, "&#xA;", 5);
            break;
        case 13:
            FUN_142124340(output, "&#xD;", 5);
            break;
        case 60:
            FUN_142124340(output, "&lt;", 4);
            break;
        case 34:
            FUN_142124340(output, "&quot;", 6);
            break;
        case 39:
            FUN_142124340(output, "&apos;", 6);
            break;
        case 38:
            FUN_142124340(output, "&amp;", 5);
            break;
        default:
            FUN_1421240c0(output, codepoint);
            break;
        }
    }
}
}   // namespace f4m_142185cd0

// @f4 0x142185e50
namespace f4m_142185e50 {
namespace Scaleform {

class StringBuffer
{
public:
    void AppendChar(unsigned long uchar);
    void AppendString(const char* putf8str, long long lenInBytes = -1);
};

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}

namespace GFx {

struct ASStringNode
{
    const char* pData;
    char pad08[0x18];
    unsigned long Size;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    static void EscapeElementValue(StringBuffer& buf, const ASString& v);
};

}}}}}

// src: PC_PDB_2019 0x142185e50
void Scaleform::GFx::AS3::Instances::fl::XML::EscapeElementValue(Scaleform::StringBuffer& buf, const Scaleform::GFx::ASString& v)
{
    const char* psrc = v.pNode->pData;
    const char* pend = psrc + v.pNode->Size;
    while (psrc < pend)
    {
        unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(&psrc);
        switch (c)
        {
        case '"':
            buf.AppendString("&quot;", 6);
            break;
        case '&':
            buf.AppendString("&amp;", 5);
            break;
        case '\'':
            buf.AppendString("&apos;", 6);
            break;
        case '<':
            buf.AppendString("&lt;", 4);
            break;
        case '>':
            buf.AppendString("&gt;", 4);
            break;
        default:
            buf.AppendChar(c);
            break;
        }
    }
}
}   // namespace f4m_142185e50

// @f4 0x142185f20
namespace f4m_142185f20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x20];
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void* FUN_1420a3550(void*, void*);
extern "C" bool FUN_1420b4e80(void*, void*);
extern "C" void FUN_1420d8800(void*, void*);
extern "C" void FUN_1421866b0(Object*, void*, int, void*, bool);
extern "C" void FUN_1421aca00(void*);

void FUN_142185f20(Object* apArg1, void* apArg2, int apArg3, void* apArg4, bool apArg5)
{
    StackObj30 tmp;
    Object2* dataType = apArg1->m50;
    void* value = dataType->m28;
    Object3* vmHolder = apArg1->m28;
    void* vm = vmHolder->m80;
    void* traits = FUN_1420a3550(vm, apArg2);
    bool result2 = FUN_1420b4e80(value, traits);
    if (!result2)
    {
        Object3* vmHolder2 = apArg1->m28;
        void* vm2 = vmHolder2->m80;
        void* result3 = FUN_14205fb80(&tmp, 0x40a, vm2);
        FUN_1420d8800(vm2, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        FUN_1421aca00(ref);
    }
    else
    {
        FUN_1421866b0(apArg1, apArg2, apArg3, apArg4, apArg5);
    }
}
}   // namespace f4m_142185f20
