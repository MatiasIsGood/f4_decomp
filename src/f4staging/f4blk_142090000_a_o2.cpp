// src/f4staging/f4blk_142090000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14209a120
namespace f4m_14209a120 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {
class Traits;
}

namespace Abc {

// src: reasoned names for the qualified-name kinds and kind mask.
enum MultinameKind
{
    QName = 0,
    QNameA = 1,
    NamespaceKindMask = 3
};

// src: PC_PDB_2019 0x14209a120
class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};

// src: reasoned partial layout. Namespace sets are streams of encoded indices.
class File
{
    uintptr_t Unknown00, Unknown08, Unknown10, Unknown18, Unknown20;
    uintptr_t Unknown28, Unknown30, Unknown38, Unknown40, Unknown48;
    uintptr_t Unknown50, Unknown58, Unknown60, Unknown68, Unknown70;
    uintptr_t Unknown78, Unknown80, Unknown88, Unknown90;

public:
    const unsigned char* const* NamespaceSets;
};

// src: PC_PDB_2019 0x1421a8890
template <class T>
int ReadU30(const T*& ptr);

}

class VMFile;

class VM
{
public:
    // src: PC_PDB_2019 0x1420cc3a0
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
};

// src: reasoned partial layout from the owning VM and derived file.
class VMFile
{
    uintptr_t Unknown00, Unknown08, Unknown10, Unknown18, Unknown20;

public:
    VM* OwnerVM;

private:
    uintptr_t Unknown30, Unknown38, Unknown40, Unknown48, Unknown50;
    uintptr_t Unknown58, Unknown60, Unknown68, Unknown70, Unknown78;
    uintptr_t Unknown80, Unknown88, Unknown90;
};

// src: PC_PDB_2019 0x14209a120
class VMAbcFile : public VMFile
{
public:
    Abc::File* File;
};

// src: PC_PDB_2019 0x14209a120
const ClassTraits::Traits* FindClassTraits(VMAbcFile& file, const Abc::Multiname& mn)
{
    VM& vm = *file.OwnerVM;
    const Abc::File& abc = *file.File;
    unsigned int index = 0;

    switch (mn.Kind & Abc::NamespaceKindMask) {
    case Abc::QName:
    case Abc::QNameA:
        break;
    default: {
        const unsigned char* ptr = abc.NamespaceSets[mn.Ind];
        unsigned int count = Abc::ReadU30(ptr);
        const ClassTraits::Traits* traits;
        if (index < count) {
            Abc::Multiname qmn;
            qmn.NextIndex = -1;
            qmn.Kind = Abc::QName;
            do {
                long namespaceIndex = Abc::ReadU30(ptr);
                qmn.NameIndex = mn.NameIndex;
                qmn.Ind = namespaceIndex;
                traits = vm.Resolve2ClassTraits(file, qmn);
                if (traits)
                    break;
            } while (++index < count);
        } else {
            traits = 0;
        }
        return traits;
    }
    }
    return vm.Resolve2ClassTraits(file, mn);
}

}
}
}
}   // namespace f4m_14209a120

// @f4 0x14209a4d0
namespace f4m_14209a4d0 {
namespace Scaleform { namespace GFx {
class ASString { public: void* pNode; };
namespace AS3 {
namespace Instances { namespace fl {
class Namespace {
public:
    char base[0x28];
    long long Kind : 4;
    unsigned long long IsInterface : 1;
    void* VMRef;
    ASString Uri;
};
} }
class SlotInfo {
public:
    long Bits;
    long Padding01;
    const Instances::fl::Namespace* pNs;
    void* CTraits;
    void* File;
    const void* TI;
};
class SlotContainerType {
public:
    struct Pair {
        void* key;
        long long next;
        SlotInfo info;
    };
    unsigned long long Size;
    Pair* VArray;
    char pad[24];
    const long long* FindValues(const ASString& name) const;
};
const long long* FUN_14209c830(const SlotContainerType* sc, const ASString& name);

// src: PC_PDB_2019 0x14209a4d0
const SlotInfo* FindDynamicSlot(const SlotContainerType& sc, const ASString& name, const Instances::fl::Namespace& ns)
{
    const long long* p = sc.FindValues(name);
    if (p) {
        long long idx = *p;
        while (idx >= 0) {
            const SlotInfo& si = sc.VArray[(unsigned)idx].info;
            if (si.pNs->Uri.pNode == ns.Uri.pNode && si.pNs->Kind == ns.Kind)
                return &si;
            idx = sc.VArray[idx].next;
        }
    }
    return 0;
}
} } }
}   // namespace f4m_14209a4d0

// @f4 0x14209a9f0
namespace f4m_14209a9f0 {
// src: PC_PDB_2019 0x14209a9f0 (function name, parameter names)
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

            // src: PDB 1.10.155 (members, the nested Pair, GetSlotInfo, FindSlotValues, GetPrevSlotIndex and their
            // parameters); the hash set's range is a gap here
            class Slots
            {
            public:
                struct Pair;

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
                const unsigned long* FindSlotValues(const ASString& name) const;
                __int64 GetPrevSlotIndex(__int64 ind) const;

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

            // src: PDB 1.10.155 (bases, GetSlotInfo)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
            };

            // src: PDB 1.10.155 (base, virtual slot 19 InitializeOnDemand); the slots this function does not call are
            // named by their vtable offsets
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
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
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name,
                                                           const Instances::fl::Namespace& ns, unsigned __int64& index);
            };

            // The fixed slot of t called name in ns (index set to its index), or none; then obj, when given, may
            // provide it on demand. Slots of the same name are chained from the newest back; the namespaces must be of
            // the same kind, and also the same object (private) or of the same URI (all but protected).
            const SlotInfo* FindFixedSlot(const Traits& t, const ASString& name, const Instances::fl::Namespace& ns,
                                          unsigned __int64& index, Object* obj)
            {
                const SlotInfo* result = 0;

                const unsigned long* newest = t.FindSlotValues(name);

                if (newest != 0)
                {
                    for (__int64 position = *newest; position >= 0; position = t.GetPrevSlotIndex(position))
                    {
                        index = static_cast<unsigned __int64>(position);
                        const SlotInfo& info = t.GetSlotInfo(AbsoluteIndex(position));
                        const Instances::fl::Namespace& current = info.GetNamespace();

                        if (current.GetKind() == ns.GetKind())
                        {
                            bool matches = false;

                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                matches = true;
                                break;
                            case Abc::NS_Private:
                                matches = (&ns == &current);
                                break;
                            default:
                                matches = (current.GetUri() == ns.GetUri());
                                break;
                            }

                            if (matches)
                            {
                                result = &info;
                                break;
                            }
                        }
                    }
                }

                if (obj)
                    result = obj->InitializeOnDemand(result, name, ns, index);

                return result;
            }
        }
    }
}
}   // namespace f4m_14209a9f0

// @f4 0x14209af50
namespace f4m_14209af50 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

void* FUN_14209a9f0(void*, void*, void*, void*, __int64);
void* FUN_1420a3f20(void*, void*);

void* FUN_14209af50(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* result = FUN_14209a9f0(apArg1, apArg2, apArg3, apArg4, 0);
    if (result != 0)
    {
        return FUN_1420a3f20(result, apArg1->m80);
    }
    return result;
}
}   // namespace f4m_14209af50

// @f4 0x14209af90
namespace f4m_14209af90 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07();
};
typedef __int64 (*Callback)(__int64);

unsigned char FUN_142073a70(__int64);
void FUN_14209bef0(__int64, __int64, __int64, __int64, int);
void FUN_1420c6790(__int64);

void FUN_14209af90(__int64 value, __int64 value2, __int64 obj, __int64 value3, __int64 obj2)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
        __int64 fourth;
    } locals;
    __int64 value4;
    __int64 value5;
    __int64 index;
    __int64 ptr;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    value4 = 0;
    if (obj2 != 0) {
        value4 = ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x38))(obj2);
    }
    value5 = *(__int64*)((char*)obj + 8);
    index = 0;
    if (value5 != 0) {
        do {
            ptr = *(__int64*)((char*)*(__int64*)obj + index * 8);
            if (obj2 != 0) {
                if (value4 != ((VObject*)*(__int64*)((char*)ptr + 0x28))->Unk_07()) goto done;
            }
            locals.first = 12;
            locals.third = 0;
            locals.fourth = ptr;
            if (ptr != 0) {
                *(int*)((char*)ptr + 0x20) = ((unsigned int)*(int*)((char*)ptr + 0x20) + 1) & -1883242497;
            }
            FUN_14209bef0(value, value2, (__int64)&locals, value3, 0);
            if (((unsigned char)ptr & 1) == 0) {
                if (ptr != 0) {
                    value6 = *(int*)((char*)ptr + 0x20);
                    if ((value6 & 4194303) != 0) {
                        value7 = value6 - 1;
                        value8 = ptr;
                        *(int*)((char*)ptr + 0x20) = value7;
                        FUN_1420c6790(value8);
                    }
                }
            }
            if (FUN_142073a70(value) != 0) goto done2;
            done:
            ++index;
        } while ((unsigned __int64)index < (unsigned __int64)value5);
        done2:;
    }
}
}   // namespace f4m_14209af90
