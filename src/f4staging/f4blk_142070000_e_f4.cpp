// src/f4staging/f4blk_142070000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <emmintrin.h>

// @f4 0x14207e100
namespace f4m_14207e100 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p = 0) : pV(p) {}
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
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
            ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr);
            ASString CreateString(const char* pstr) { return ASString(CreateStringNode(pstr)); }
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }
                void Release() const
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
                mutable unsigned RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const SPtr& o) : pObject(o.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr() { Release(); }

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

            class VMAbcFile : public GASRefCountBase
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

            namespace ClassTraits
            {
                class Traits : public GASRefCountBase
                {
                };
            }

            class Value
            {
            public:
                Value() : Flags(0), Bonus(0) {}

                static const Value& GetUndefined();

                unsigned Flags;
                void* Bonus;
                void* value[2];
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();
// Scaleform::GFx::AS3::NS_AS3
extern const char* DAT_143866658;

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
                ASStringManager* GetStringManager() const { return pStringManager; }
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr) { return pStringManager->CreateString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                Instances::fl::Namespace& GetAS3Namespace() const { return *AS3Namespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                __forceinline Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
                {
                    if (uri.IsEmpty() && kind == Abc::NS_Public)
                        return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                    InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                    return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
                }
                

                __forceinline Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const char* name) const
                {
                    
                    return MakeInternedNamespace(kind, GetStringManager().CreateString(name));
                }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[50];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                SPtr<Instances::fl::Namespace> AS3Namespace;
                void* unk1b8[5];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            namespace Abc
            {
                struct TraitInfo;
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0
                };

                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 16
                };

                SlotInfo(Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, int attrs = 0)
                    : ReadOnly(false),
                      DontEnum(false),
                      DontDelete(false),
                      Internal(false),
                      CppBinding(false),
                      BindType(BT_Unknown),
                      ValueInd(-1),
                      Padding01(0),
                      pNs(ns),
                      CTraits(ctr),
                      File(NULL),
                      TI(NULL)
                {
                    ReadOnly = (attrs & aReadOnly) != 0;
                    DontEnum = (attrs & aDontEnum) != 0;
                    DontDelete = (attrs & aDontDelete) != 0;
                    Internal = (attrs & aInternal) != 0;
                    CppBinding = (attrs & aCppBinding) != 0;
                }

                SlotInfo(const SlotInfo& o)
                    : ReadOnly(o.ReadOnly),
                      DontEnum(o.DontEnum),
                      DontDelete(o.DontDelete),
                      Internal(o.Internal),
                      CppBinding(o.CppBinding),
                      BindType(o.BindType),
                      ValueInd(o.ValueInd),
                      Padding01(0),
                      pNs(o.pNs),
                      CTraits(o.CTraits),
                      File(o.File),
                      TI(o.TI)
                {
                }

                void SetBindingType(BindingType dt) { BindType = dt; }
                void SetValueInd(AbsoluteIndex ind) { ValueInd = (SInt32)ind.Get(); }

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

            class Slots
            {
            public:
                struct Pair
                {
                    Pair(const ASString& k, const SlotInfo& v) : First(k), Prev(-1), Second(v) {}

                    ASString First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                struct PairArray
                {
                    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
                    void PushBack(const Pair& val)
                    {
                        ResizeNoConstruct(this, Size + 1);
                        ::new (Data + Size - 1) Pair(val);
                    }
                    Pair& Back() { return Data[Size - 1]; }
                    UPInt GetSize() const { return Size; }

                    Pair* Data;
                    UPInt Size;
                    UPInt Policy;
                };

                struct SetType
                {
                    struct Entry
                    {
                        SPInt NextInChain;
                        ASStringNode* Key;
                        SPInt Value;
                    };
                    struct TableType
                    {
                        UPInt EntryCount;
                        UPInt SizeMask;
                    };

                    SPInt* Find(const ASString& k)
                    {
                        if (!pTable)
                            return 0;
                        const UPInt hash = k.pNode->HashFlags & pTable->SizeMask;
                        UPInt index = hash;
                        Entry* e = (Entry*)(pTable + 1) + index;
                        if (e->NextInChain == -2 || (e->Key->HashFlags & pTable->SizeMask) != hash)
                            return 0;
                        for (;;)
                        {
                            if ((e->Key->HashFlags & pTable->SizeMask) == hash && e->Key == k.pNode)
                                return &e->Value;
                            index = e->NextInChain;
                            if (index == (UPInt)-1)
                                return 0;
                            e = (Entry*)(pTable + 1) + index;
                        }
                    }
                    void SetRawCapacity(UPInt newSize);
                    void Add(const ASString& k, SPInt v)
                    {
                        if (!pTable)
                            SetRawCapacity(8);
                        else if ((pTable->EntryCount * 5) > ((pTable->SizeMask + 1) * 4))
                            SetRawCapacity((pTable->SizeMask + 1) * 2);
                        const UPInt hash = k.pNode->HashFlags & pTable->SizeMask;
                        pTable->EntryCount++;
                        Entry* natural = (Entry*)(pTable + 1) + hash;
                        if (natural->NextInChain == -2)
                        {
                            natural->NextInChain = -1;
                            natural->Key = k.pNode;
                            k.pNode->AddRef();
                            natural->Value = v;
                        }
                        else
                        {
                            UPInt blank = hash;
                            Entry* be;
                            do
                            {
                                blank = (blank + 1) & pTable->SizeMask;
                                be = (Entry*)(pTable + 1) + blank;
                            } while (be->NextInChain != -2);
                            be->NextInChain = natural->NextInChain;
                            be->Key = natural->Key;
                            be->Value = natural->Value;
                            natural->NextInChain = blank;
                            natural->Key = k.pNode;
                            k.pNode->AddRef();
                            natural->Value = v;
                        }
                    }

                    TableType* pTable;
                };

                SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return VArray.Data[(UInt32)ind.Get() - FirstOwnSlotNum].Second; }

            protected:
                AbsoluteIndex Add(const ASString& name, const SlotInfo& v)
                {
                    const UPInt size = VArray.GetSize();
                    VArray.PushBack(Pair(name, v));
                    SPInt* pIndex = Set.Find(name);
                    if (pIndex)
                    {
                        SPInt prev = *pIndex;
                        while (prev >= 0 && (UPInt)prev >= FirstOwnSlotNum && VArray.Data[prev - FirstOwnSlotNum].Prev >= 0 && VArray.Data[prev - FirstOwnSlotNum].Second.ValueInd < 0)
                            prev = VArray.Data[prev - FirstOwnSlotNum].Prev;
                        VArray.Data[size].Prev = *pIndex;
                        *pIndex = size + FirstOwnSlotNum;
                        if (prev >= 0 && (UPInt)prev >= FirstOwnSlotNum)
                        {
                            Pair& p = VArray.Data[prev - FirstOwnSlotNum];
                            if (p.Second.BindType == 0)
                                p.Second.DontEnum = true;
                        }
                    }
                    else
                    {
                        Set.Add(name, size + FirstOwnSlotNum);
                        SPInt* pCheck = Set.Find(name);
                        if (!pCheck || *pCheck != (SPInt)(size + FirstOwnSlotNum))
                            Set.Add(name, size + FirstOwnSlotNum);
                    }
                    return AbsoluteIndex(size + FirstOwnSlotNum);
                }

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                PairArray VArray;
                SetType Set;
            };

            class GCBase
            {
            public:
                virtual ~GCBase();

                void* unk08[4];
            };

            struct MemberInfo
            {
                Abc::NamespaceKind GetNamespaceKind() const { return NsKind; }
                SlotInfo::BindingType GetBindingType() const { return BT; }
                bool IsConst() const { return Const != 0; }

                const char* Name;
                const char* NamespaceName;
                unsigned Offset : 16;
                Abc::NamespaceKind NsKind : 4;
                SlotInfo::BindingType BT : 5;
                unsigned Const : 1;
            };

            class Traits : public GCBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                void AddSlot(const MemberInfo& mi);

                static void InitSlot(SlotInfo& si, SlotInfo::BindingType dt, AbsoluteIndex offset)
                {
                    si.SetBindingType(dt);
                    si.SetValueInd(offset);
                }

            protected:
                void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_)
                {
                    const AbsoluteIndex index = Add(name, SlotInfo(ns, tr, (const_ ? SlotInfo::aReadOnly | SlotInfo::aDontEnum : SlotInfo::aDontEnum) | SlotInfo::aCppBinding));
                    SlotInfo& si = GetOwnSlotInfo(index);
                    si.SetBindingType(dt);
                    si.SetValueInd(offset);
                }

            public:
                void* unk58[5];
                VM* pVM;
            };

            // src: PC_PDB_2019 0x14207e100
            void Traits::AddSlot(const MemberInfo& mi)
            {
                VM& vm = GetVM();
                StringManager& sm = vm.GetStringManager();
                const int attrs = (mi.Const ? SlotInfo::aReadOnly | SlotInfo::aDontEnum : SlotInfo::aDontEnum) | SlotInfo::aCppBinding;
                Pickable<const Instances::fl::Namespace> ns;
                const char* nsName = mi.NamespaceName;
                if (nsName && *nsName)
                {
                    if (nsName == DAT_143866658 || strcmp(nsName, DAT_143866658) == 0)
                        ns = Pickable<const Instances::fl::Namespace>(&vm.GetAS3Namespace(), Pickable<const Instances::fl::Namespace>::AddRef);
                    else
                        ns = Pickable<const Instances::fl::Namespace>(vm.MakeInternedNamespace(mi.GetNamespaceKind(), nsName).GetPtr());
                }
                else if (mi.GetNamespaceKind() == Abc::NS_Public)
                    ns = Pickable<const Instances::fl::Namespace>(&vm.GetPublicNamespace(), Pickable<const Instances::fl::Namespace>::AddRef);
                else
                    ns = Pickable<const Instances::fl::Namespace>(vm.MakeInternedNamespace(mi.GetNamespaceKind(), sm.CreateEmptyString()).GetPtr());
                const ASString name = sm.CreateConstString(mi.Name);
                const AbsoluteIndex index = Add(name, SlotInfo(ns, NULL, attrs));
                SlotInfo& si = GetOwnSlotInfo(index);
                const SlotInfo::BindingType bt = mi.GetBindingType();
                const AbsoluteIndex offset(mi.Offset);
                si.SetBindingType(bt);
                si.SetValueInd(offset);
            }
        }
    }
}
}   // namespace f4m_14207e100

// @f4 0x14207e430
namespace f4m_14207e430 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    template <class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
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
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }
                void Release() const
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
                mutable unsigned RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const SPtr& o) : pObject(o.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr() { Release(); }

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

            class VMAbcFile : public GASRefCountBase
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

            namespace ClassTraits
            {
                class Traits : public GASRefCountBase
                {
                };
            }

            namespace Abc
            {
                struct TraitInfo;
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0
                };

                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 16
                };

                SlotInfo(Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, int attrs = 0)
                    : ReadOnly(false),
                      DontEnum(false),
                      DontDelete(false),
                      Internal(false),
                      CppBinding(false),
                      BindType(BT_Unknown),
                      ValueInd(-1),
                      Padding01(0),
                      pNs(ns),
                      CTraits(ctr),
                      File(NULL),
                      TI(NULL)
                {
                    ReadOnly = (attrs & aReadOnly) != 0;
                    DontEnum = (attrs & aDontEnum) != 0;
                    DontDelete = (attrs & aDontDelete) != 0;
                    Internal = (attrs & aInternal) != 0;
                    CppBinding = (attrs & aCppBinding) != 0;
                }

                SlotInfo(const SlotInfo& o)
                    : ReadOnly(o.ReadOnly),
                      DontEnum(o.DontEnum),
                      DontDelete(o.DontDelete),
                      Internal(o.Internal),
                      CppBinding(o.CppBinding),
                      BindType(o.BindType),
                      ValueInd(o.ValueInd),
                      Padding01(0),
                      pNs(o.pNs),
                      CTraits(o.CTraits),
                      File(o.File),
                      TI(o.TI)
                {
                }

                void SetBindingType(BindingType dt) { BindType = dt; }
                void SetValueInd(AbsoluteIndex ind) { ValueInd = (SInt32)ind.Get(); }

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

            class Slots
            {
            public:
                struct Pair
                {
                    Pair(const ASString& k, const SlotInfo& v) : First(k), Prev(-1), Second(v) {}

                    ASString First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                struct PairArray
                {
                    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
                    void PushBack(const Pair& val)
                    {
                        ResizeNoConstruct(this, Size + 1);
                        ::new (Data + Size - 1) Pair(val);
                    }
                    Pair& Back() { return Data[Size - 1]; }
                    UPInt GetSize() const { return Size; }

                    Pair* Data;
                    UPInt Size;
                    UPInt Policy;
                };

                struct SetType
                {
                    const SPInt* Get(const ASString& k) const;
                    void Set(const ASString& k, SPInt v);

                    void* pTable;
                };

                SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return VArray.Data[(UInt32)ind.Get() - FirstOwnSlotNum].Second; }

            protected:
                AbsoluteIndex Add(const ASString& name, const SlotInfo& v)
                {
                    const UPInt size = VArray.GetSize();
                    VArray.PushBack(Pair(name, v));
                    const SPInt* pIndex = Set.Get(name);
                    if (pIndex && *pIndex >= 0)
                        VArray.Back().Prev = *pIndex;
                    Set.Set(name, size + FirstOwnSlotNum);
                    return AbsoluteIndex(size + FirstOwnSlotNum);
                }

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                PairArray VArray;
                SetType Set;
            };

            class GCBase
            {
            public:
                virtual ~GCBase();

                void* unk08[4];
            };

            class Traits : public GCBase, public Slots
            {
            protected:
                void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_);
            };

            // src: PC_PDB_2019 0x14207e430
            void Traits::AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_)
            {
                const AbsoluteIndex index = Add(name, SlotInfo(ns, tr, (const_ ? SlotInfo::aReadOnly | SlotInfo::aDontEnum : SlotInfo::aDontEnum) | SlotInfo::aCppBinding));
                SlotInfo& si = GetOwnSlotInfo(index);
                si.SetBindingType(dt);
                si.SetValueInd(offset);
            }
        }
    }
}
}   // namespace f4m_14207e430

// @f4 0x14207e640
namespace f4m_14207e640 {
namespace Scaleform {
namespace GFx {

// src: PDB 1.10.155
class ASStringNode
{
public:
    const char* pData;              // 0x00
    void* pManager;                 // 0x08
    ASStringNode* pNextAlloc;       // 0x10
    unsigned int RefCount;          // 0x18
    unsigned int HashFlags;         // 0x1C

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

// src: PDB 1.10.155
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;            // 0x00
};

namespace AS3 {
struct TypeInfo;
} } }

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebe2d0;

namespace Scaleform {
template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) { }

    T* pV;
};
}

namespace Scaleform { namespace GFx {
namespace AS3 {

class VM;
class VMAbcFile;

// src: PDB 1.10.155
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) { }

    bool Result;                    // 0x00
};

// src: PDB 1.10.155
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(unsigned __int64 ind) : Index(ind) { }
    unsigned __int64 Get() const { return Index; }

    unsigned __int64 Index;
};

// src: PDB 1.10.155
class RelativeIndex
{
public:
    explicit RelativeIndex(unsigned __int64 ind) : Index(ind) { }

    unsigned __int64 Index;
};

// src: PDB 1.10.155
class GASRefCountBase
{
public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }

    const void* VTable;             // 0x00
    void* pRCC;                     // 0x08
    GASRefCountBase* pPrev;         // 0x10
    GASRefCountBase* pNext;         // 0x18
    mutable unsigned int RefCount;  // 0x20
};

template <class T>
Pickable<T> MakePickable(T* p)
{
    if (p)
        p->AddRef();
    return Pickable<T>(p);
}

namespace Instances { namespace fl {
// src: PDB 1.10.155
class Namespace : public GASRefCountBase
{
};
} }

// src: PDB 1.10.155
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray = 1,
        BT_Value = 2,
        BT_ObjectAS = 3,
        BT_ObjectCpp = 4,
        BT_Boolean = 5,
        BT_Int = 6,
        BT_UInt = 7,
        BT_Number = 8,
        BT_String = 9,
        BT_ConstChar = 10,
        BT_Code = 11,
        BT_Get = 12
    };

    BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }

    int ReadOnly : 2;               // 0x00
    int DontEnum : 2;
    int DontDelete : 2;
    int Internal : 2;
    int CppBinding : 2;
    int BindType : 5;
    int ValueInd : 17;
    int Padding01;                  // 0x04
};

namespace Abc {

// src: PDB 1.10.155
template <class T>
class ArrayLH_POD
{
public:
    const T& operator[](unsigned __int64 index) const { return Data[index]; }
    unsigned __int64 GetSize() const { return Size; }

    T* Data;                        // 0x00
    unsigned __int64 Size;          // 0x08
    unsigned __int64 Capacity;      // 0x10
};

// src: PDB 1.10.155
class Multiname
{
public:
    int GetNameInd() const { return NameIndex; }

    int Kind;                       // 0x00
    int NamespaceIndex;             // 0x04
    int NameIndex;                  // 0x08
    int NextIndex;                  // 0x0C
};

class File;
class TraitInfo;

// src: PDB 1.10.155
class HasTraits
{
public:
    unsigned __int64 GetTraitsCount() const { return obj_traits.GetSize(); }
    const TraitInfo& GetTraitInfo(const File& file, AbsoluteIndex ind) const;

    ArrayLH_POD<long> obj_traits;   // 0x00
};

// src: PDB 1.10.155
class HasCode : public HasTraits
{
public:
    int method_info_ind;            // 0x18
};

// src: PDB 1.10.155
class Instance : public HasCode
{
public:
    unsigned char flags;            // 0x20
    int name_ind;                   // 0x24
};

// src: PDB 1.10.155
class ClassInfo
{
public:
    Instance inst_info;             // 0x00
};

// src: PDB 1.10.155
class TraitInfo
{
public:
    enum Type
    {
        tSlot = 0,
        tMethod = 1,
        tGetter = 2,
        tSetter = 3,
        tClass = 4,
        tFunction = 5,
        tConst = 6
    };

    bool HasSlot() const
    {
        const Type type = GetType();
        switch (type)
        {
        case tSlot:
        case tClass:
        case tFunction:
        case tConst:
            return true;
        default:
            return false;
        }
    }

    Type GetType() const { return static_cast<Type>(kind & 0xF); }

    unsigned char kind;             // 0x00
    int name_ind;                   // 0x04
    int SlotId;                     // 0x08
    int Ind;                        // 0x0C
};

// src: PDB 1.10.155
class StringDataPtr
{
public:
    const char* pStr;               // 0x00
    unsigned __int64 Size;          // 0x08
};

// src: PDB 1.10.155
class NamespaceInfo
{
public:
    int Kind;                       // 0x00
    StringDataPtr NameURI;          // 0x08
};

// src: PDB 1.10.155
class ConstPool
{
public:
    unsigned int DoubleCount;                   // 0x00
    const unsigned char* Doubles;               // 0x08
    ArrayLH_POD<int> ConstInt;                  // 0x10
    ArrayLH_POD<unsigned int> ConstUInt;        // 0x28
    ArrayLH_POD<StringDataPtr> ConstStr;        // 0x40
    ArrayLH_POD<NamespaceInfo> ConstNamespace;  // 0x58
    ArrayLH_POD<int> const_ns_set;              // 0x70
    ArrayLH_POD<Multiname> const_multiname;     // 0x88
    NamespaceInfo any_namespace;                // 0xA0
};

// src: PDB 1.10.155
class RefCountImpl
{
public:
    const void* VTable;                         // 0x00
    volatile int RefCount;                      // 0x08
};

// src: PDB 1.10.155
class File : public RefCountImpl
{
public:
    unsigned int DataSize;                      // 0x10
    const char* Source;                         // 0x18
    unsigned short MinorVersion;                // 0x20
    unsigned short MajorVersion;                // 0x22
    ConstPool Const_Pool;                       // 0x28
    ArrayLH_POD<void*> Methods;                 // 0xE0
    ArrayLH_POD<void*> Metadata;                // 0xF8
    ArrayLH_POD<TraitInfo*> Traits;             // 0x110
    ArrayLH_POD<ClassInfo*> AS3_Classes;        // 0x128
};

inline const TraitInfo& HasTraits::GetTraitInfo(const File& file, AbsoluteIndex ind) const
{
    return *file.Traits[obj_traits[ind.Get()]];
}

} // Abc

// src: PDB 1.10.155
class VM
{
public:
    enum ErrorID { eIllegalOverrideError = 1053 };

    // src: PDB 1.10.155
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;                 // 0x00
        ASString Message;           // 0x08
    };

    void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
};

// src: PDB 1.10.155
class VMFile : public GASRefCountBase
{
public:
    VM& GetVM() const { return *VMRef; }
    // Q14: The returned string stays local. Assume the call does not retain its storage.
    __declspec(noalias) ASString GetInternedString(unsigned __int64 ind);
    Instances::fl::Namespace& GetInternedNamespace(const Abc::Multiname& mn);

    VM* VMRef;                      // 0x28
    void* IntNamespaces;            // 0x30
    void* IntNamespaceSets;         // 0x38
    Abc::ArrayLH_POD<ASString> IntStrings;      // 0x40
    Abc::ArrayLH_POD<void*> IntNamespaceArray;  // 0x58
    Abc::ArrayLH_POD<void*> IntNsSetArray;      // 0x70
    void* pLoadingFile;             // 0x88
    void* pAppDomain;               // 0x90
};

// src: PDB 1.10.155
class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File; }

    Abc::File* File;                // 0x98
};

// src: PC_PDB_2019 0x14207e640
class Traits : public GASRefCountBase
{
protected:
    SlotInfo::BindingType GetBindingType(VMAbcFile& file, const Abc::Multiname& mn) const;
public:
    // Q14: Assume the slot table keeps the interned node and never the local name object.
    __declspec(noalias) SlotInfo& AddSetSlot(RelativeIndex ind, const ASString& name, Pickable<const Instances::fl::Namespace> ns,
                         VMAbcFile& file, const Abc::TraitInfo& ti, bool isConst);
private:
    CheckResult AddSlotsWithID(const Abc::HasTraits& traits, VMAbcFile& file);
};

} // AS3
} // GFx
} // Scaleform


namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14207e640
CheckResult Traits::AddSlotsWithID(const Abc::HasTraits& traits, VMAbcFile& file)
{
    VM& vm = file.GetVM();

    // Q14: Keep the absolute index wrapper and use its low 32 bits for trait lookups.
    for (AbsoluteIndex i(0); static_cast<unsigned>(i.Index) < traits.GetTraitsCount(); ++i.Index)
    {
        const Abc::File& abc = file.GetAbcFile();
        const Abc::TraitInfo& ti = traits.GetTraitInfo(abc, AbsoluteIndex(static_cast<unsigned>(i.Index)));
        const Abc::TraitInfo::Type kind = ti.GetType();

        if (!ti.HasSlot())
            continue;

        const Abc::Multiname& mn = abc.Const_Pool.const_multiname[ti.name_ind];
        const unsigned int slotId = ti.SlotId;
        if (slotId == 0)
            continue;

        bool isConst = false;
        SlotInfo::BindingType bt = SlotInfo::BT_ValueArray;
        switch (kind)
        {
        case Abc::TraitInfo::tClass:
        case Abc::TraitInfo::tConst:
            isConst = true;
            // fall through
        case Abc::TraitInfo::tSlot:
            {
                const Abc::File& abcFile = file.GetAbcFile();
                __int64 typeInd;
                if (kind == Abc::TraitInfo::tSlot || kind == Abc::TraitInfo::tConst)
                    typeInd = ti.Ind;
                else
                    typeInd = abcFile.AS3_Classes[ti.Ind]->inst_info.name_ind;
                bt = GetBindingType(file, abcFile.Const_Pool.const_multiname[typeInd]);
            }
            break;
        case Abc::TraitInfo::tFunction:
            bt = SlotInfo::BT_Value;
            break;
        default:
            break;
        }

        ASString mn_name = file.GetInternedString(mn.GetNameInd());
        RelativeIndex ind(slotId - 1);
        Pickable<const Instances::fl::Namespace> ns = MakePickable<const Instances::fl::Namespace>(&file.GetInternedNamespace(mn));
        SlotInfo& si = AddSetSlot(ind, mn_name, ns, file, ti, isConst);
        if (si.GetBindingType() != SlotInfo::BT_Unknown)
        {
            vm.ThrowVerifyError(VM::Error(VM::eIllegalOverrideError, vm));
            return false;
        }

        si.BindType = bt;
        si.ValueInd = -1;
    }

    return true;
}

} // AS3
} // GFx
} // Scaleform
}   // namespace f4m_14207e640

// @f4 0x14207e850
namespace f4m_14207e850 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (preprocessed with Shipping x64 defines and reduced for this function)
// src: PC_PDB_2019 0x14207e850 (SF_AS3_NAME_IN_SLOTINFO off in SlotInfo, AS3_Slot.h:26)
// Note: __forceinline is Scaleform's SF_INLINE (Kernel/SF_Types.h:388) on Value::Release (AS3_Value.h:1549).
// Note: 18 required same-TU .cpp sibling bodies tagged as second-body below (all 18 byte-exact at their own addresses).
extern "C" const unsigned char DAT_142ebe2d0[]; // Scaleform::GFx::AS3::fl::VerifyErrorTI (not in symbol map)
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { typedef double  Double; }
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues { Stat_Default_Mem = 2 };
enum StatGroup
{};
}
namespace Scaleform {
template<class T> struct ListNode { };
}
namespace Scaleform {
class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { };
}
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
  struct HeapDesc { };
  struct LimitHandler { };
protected:
  virtual ~MemoryHeap() ;
public:
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name,
                  const HeapDesc& desc) = 0;
  virtual void    SetLimitHandler(LimitHandler* handler) = 0;
  virtual void    SetLimit(UPInt newLimit) = 0;
  virtual void    AddRef() = 0;
  virtual void    Release() = 0;
  virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
  virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
  virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory {
public:
  static MemoryHeap *pGlobalHeap;
  static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat> class NewOverrideBase {
public:
       void operator delete(void *p) { Scaleform::Memory::Free(p); }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem> class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseDH { };
template<class T> class ConstructorPOD { };
template<class T> class ConstructorMov {
public:
  static void Construct(void* p, const T& source) { ::new(p) T(source); }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T                                           ValueType;
  void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
  ValueType*  Data;
  UPInt       Size;
  SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> {
  typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
  void PushBack(const ValueType& val) {
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
  }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> { const MemoryHeap* pHeap; };
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType       ValueType;
  UPInt   GetSize()       const       { return Data.Size;  }
  ValueType& operator [] (UPInt index) { return Data.Data[index]; }
  const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
  void    PushBack(const ValueType& val) { Data.PushBack(val); }
  ValueType& PushDefault();
protected:
  ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { };
}
namespace Scaleform {
template<typename T> class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator {
public:
  typedef T                                                   ValueType;
private:
  UPInt Size;
  UPInt NumPages;
  UPInt MaxPages;
  T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem> class ArrayPagedCC :
  public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
private:
  ValueType DefaultValue;
};
}
namespace Scaleform {
class String {
protected:
  struct DataDesc { };
  union {
    DataDesc* pData;
    UPInt     HeapTypeBits;
  };
};
class StringDataPtr {
protected:
  const char* pStr;
  UPInt       Size;
};
}
namespace Scaleform {
template<class C> class FixedSizeHash { };
template<class C, class HashF> class HashsetEntry { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase {
public:
  typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
  template<class CRef> inline void Add(void* pmemAddr, const CRef& key) {
    UPInt hashValue = HashF()(key);
    add(pmemAddr, key, hashValue);
  }
  void CheckExpand(void* pmemAddr);
  struct ConstIterator {
    bool    IsEnd() const {
      return (pHash == 0) ||
        (pHash->pTable == 0) ||
        (Index > (SPInt)pHash->pTable->SizeMask);
    }
  public:
    ConstIterator(const SelfType* h, SPInt index)
      : pHash(h), Index(index)
    { }
  protected:
    const SelfType* pHash;
    SPInt           Index;
  };
  struct Iterator : public ConstIterator {
    C&  operator*() const { return const_cast<SelfType*>(ConstIterator::pHash)->E(ConstIterator::Index).Value; }
    C*  operator->() const { return &(operator*()); }
  public:
    Iterator(const SelfType* h, SPInt index)
      : ConstIterator(h, index)
    { }
  };
  template<class K> Iterator FindAlt(const K& key) {
    SPInt index = findIndexAlt(key);
    if (index >= 0)
      return Iterator(this, index);
    return Iterator(0, 0);
  }
private:
  template<class K> SPInt findIndexAlt(const K& key) const {
    if (pTable == 0)
      return -1;
    UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
  }
  template<class K> SPInt findIndexCore(const K& key, UPInt hashValue) const {
    UPInt           index = hashValue;
    const Entry*    e     = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
      return -1;
    while(1) {
      if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) { return index; }
      index = e->NextInChain;
      if (index == (UPInt)-1)
        break;
      e = &E(index);
    }
    return -1;
  }
  template<class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue) {
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    SPInt   index        = hashValue;
    Entry*  naturalEntry = &(E(index));
    if (naturalEntry->IsEmpty()) { new (naturalEntry) Entry(key, -1); }
    else {
      SPInt blankIndex = index;
      do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
      } while(!E(blankIndex).IsEmpty());
      Entry*  blankEntry = &E(blankIndex);
      if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index) {
        new (blankEntry) Entry(*naturalEntry);
        naturalEntry->Value       = key;
        naturalEntry->NextInChain = blankIndex;
      }
      else {
        SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
        for (;;) {
          Entry*  e = &E(collidedIndex);
          if (e->NextInChain == index) {
            new (blankEntry) Entry(*naturalEntry);
            e->NextInChain = blankIndex;
            break;
          }
          collidedIndex = e->NextInChain;
        }
        naturalEntry->Value       = key;
        naturalEntry->NextInChain = -1;
      }
    }
    naturalEntry->SetCachedHash(hashValue);
  }
  Entry& E(UPInt index) { return *(((Entry*) (pTable + 1)) + index); }
  const Entry& E(UPInt index) const { return *(((Entry*) (pTable + 1)) + index); }
  struct TableType {
    UPInt EntryCount;
    UPInt SizeMask;
  };
  TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
public:
  typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
  template<class CRef> inline void Add(const CRef& key) {
    BaseType::Add(this, key);
  }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > { };
template<class C, class U, class HashF> struct HashNode {
  C   First;
  U   Second;
  struct NodeRef {
    const C*   pFirst;
    const U*   pSecond;
    NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    inline UPInt GetHash() const            { return HashF()(*pFirst); }
  };
   HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
  template<class K> bool operator == (const K& src) const   { return (First == src); }
  template<class K> static UPInt CalcHash(const K& data)   { return HashF()(data); }
  inline UPInt GetHash() const           { return HashF()(First); }
  struct NodeHashF {
    template<class K> UPInt operator()(const K& data) const { return data.GetHash(); }
  };
  struct NodeAltHashF {
    template<class K> UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
  };
};
template<class C, class HashF> class HashsetNodeEntry {
public:
  SPInt NextInChain;
  C     Value;
  HashsetNodeEntry(const C& key, SPInt next);
  bool    IsEmpty() const             { return NextInChain == -2;  }
  UPInt   GetCachedHash(UPInt maskValue) const  { return HashF()(Value) & maskValue; }
  void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class HashF> class HashsetCachedNodeEntry { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     class Allocator = AllocatorGH<C>,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
     class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
       typename HashNode::NodeAltHashF, Allocator,
       Entry> >
class Hash {
public:
  typedef U                                                           ValueType;
  Container   mHash;
public:
  inline void    Add(const C& key, const U& value) {
    typename HashNode::NodeRef e(key, value);
    mHash.Add(e);
  }
  typedef typename Container::Iterator        Iterator;
  Iterator        Find(const C& key)          { return mHash.FindAlt(key);  }
};
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     int SID = Stat_Default_Mem,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem> class HashUncachedLH
  : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
          HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
}
namespace Scaleform {
class RefCountImplCore {
protected:
  int    RefCount;
public:
   virtual ~RefCountImplCore();
};
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType> class RefCountBaseStatImpl : public Base { };
template<class C, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
enum PickType { PickValue };
template <typename T> class Pickable {
public:
  Pickable(T* p, PickType) : pV(p) {
    if (pV)
      pV->AddRef();
  }
  template <typename OT> Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
public:
  T* GetPtr() const { return pV; }
private:
  T* pV;
};
template<class C> class Ptr {
protected:
  C   *pObject;
public:
  inline Ptr(C *pobj) {
    if (pobj) pobj->AddRef();
    pObject = pobj;
  }
  inline Ptr(const Ptr<C> &src) {
    if (src.pObject) src.pObject->AddRef();
    pObject = src.pObject;
  }
  inline ~Ptr() { if (pObject) pObject->Release(); }
  inline C* operator -> ()  const        { return pObject; }
  inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
 StatMV_VM = 328, StatMV_VM_VM_Mem = 329, StatMV_VM_CallFrame_Mem = 330, StatMV_VM_VTable_Mem = 331,
 StatMV_VM_SlotInfo_Mem = 332, StatMV_VM_SlotInfoHash_Mem = 333, StatMV_VM_AbcFile_Mem = 338,
 StatMV_VM_AbcConstPool_Mem = 339, StatMV_VM_VMAbcFile_Mem = 340
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode {
  const char*         pData;
  ASStringManager*    pManager;
  union {
    ASStringNode*   pLower;
    ASStringNode*   pNextAlloc;
  };
  UInt32              RefCount;
  UInt32              HashFlags;
  void    AddRef() { RefCount++; }
  void    Release() {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void    ReleaseNode();
};
struct ASStringNodeHolder { ASStringNode*  pNode; };
class ASConstString : protected ASStringNodeHolder {
public:
  ASStringNode*       GetNode() const    { return pNode; }
};
class ASString : public ASConstString {
public:
  ~ASString() { pNode->Release(); }
  bool        operator == (const ASString& str) const { return pNode == str.pNode; }
};
template<class Builtin_Type, unsigned Builtin_Count> class ASStringBuiltinManagerT { };
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType { AS3BuiltinConst_Count_ = 65 };
class StringManager
  : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { };
}}}
namespace Scaleform { enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T> class SPtr {
public:
  typedef T       ObjType;
public:
  SPtr(ObjType* v = 0)
    : pObject(v) { AddRef(); }
  SPtr(const SPtr<ObjType>& other)
    : pObject(other.pObject) { AddRef(); }
  ~SPtr() { Release(); }
public:
  SPtr(Pickable<ObjType> v)
    : pObject(v.GetPtr()) { }
public:
  operator ObjType*() const { return pObject; }
private:
  void AddRef() const {
    if (pObject)
      pObject->AddRef();
  }
  void Release() {
    if (pObject) {
      if ((Scaleform::UPInt)pObject & 1)
        pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
      else { pObject->Release(); }
    }
  }
private:
  mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; }
struct TypeInfo { };
struct ThunkInfo;
namespace Abc {
  enum NamespaceKind { NS_Protected = 1, NS_Private = 3 };
  typedef SInt32 SInd;
  class MiInd {
  public:
    explicit MiInd(SInd ind = -1) : Ind(ind) {}
  public:
    SInd Get() const { return Ind; }
  private:
    SInd    Ind;
  };
  class MbiInd { };
}
}}}
namespace Scaleform { namespace SIMD {
namespace SSE {
class InstructionSet {
public:
  static void Prefetch(const void * p, int offset) { return _mm_prefetch( (const char*)p + offset, 2 ); }
  template<class T> static void PrefetchObj( const T * obj ) {
    static const int cacheLineSize = 32;
    switch((sizeof(T)-1)/cacheLineSize) {
      default:
      case 7: Prefetch(obj, 7*cacheLineSize);
      case 6: Prefetch(obj, 6*cacheLineSize);
      case 5: Prefetch(obj, 5*cacheLineSize);
      case 4: Prefetch(obj, 4*cacheLineSize);
      case 3: Prefetch(obj, 3*cacheLineSize);
      case 2: Prefetch(obj, 2*cacheLineSize);
      case 1: Prefetch(obj, 1*cacheLineSize);
      case 0: Prefetch(obj, 0*cacheLineSize);
    }
  }
};
}
typedef SSE::InstructionSet IS;
}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Traits;
class WeakProxy;
namespace Instances {
  class Function;
  class ThunkFunction;
}
namespace Instances {
  namespace fl {
    class GlobalObject;
    class Namespace;
  }
}
namespace InstanceTraits { class Traits; }
class CheckResult {
public:
  CheckResult(bool r)
    : Result(r) { }
  ~CheckResult() { }
public:
  operator bool() const { return Result; }
private:
  bool Result;
};
class Value {
public:
  typedef Double Number;
  enum KindType {
 kUndefined = 0, kInt = 2, kMethodInd = 6, kClassTraits = 9, kString = 10, kNamespace = 11, kObject = 12,
 kClass = 13, kFunction = 14, kThunkFunction = 15, kThunkClosure = 16, kVTableIndClosure = 17
};
public:
  inline Value(SInt32 v, const Traits& tr, KindType k)
  : Flags(k)
  , value(v, tr) { }
  inline explicit Value(SInt32 v)
  : Flags(kInt)
  , value(v) { }
  ~Value() { Release(); }
public:
  void Assign(const Value& other);
public:
  Value& operator =(const Value& other) { Assign(other); return *this; }
public:
  inline void SetWeakRef(bool v = true) {
    Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
  }
public:
  SInt32 AsInt() const { return value; }
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1f, weakRefMask = 0x200 };
  inline KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
public:
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
  inline void AddRefString() const {
    value.VS._1.VStr->AddRef();
  }
  void AddRefObject() const;
  void AddRefClosure() const;
  void AddRefInternal() const;
  void ReleaseInternal();
  void AddRefWeakRef() const;
  void ReleaseWeakRef();
  inline void AddRef() const {
    if (IsRefCounted()) {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  __forceinline
  void Release() {
    if (IsRefCounted()) {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
private:
  inline void SetKind(KindType v) {
    Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
  }
private:
  union Extra {
    Extra() : pWeakProxy(0) {}
    Extra(WeakProxy* v) : pWeakProxy(v) {}
    WeakProxy* pWeakProxy;
  };
  union V1U {
    bool VBool;
    SInt32 VInt;
    UInt32 VUInt;
    ASStringNode* VStr;
    Object* VObj;
    Class* VClass;
    Instances::Function* VFunct;
    const ThunkInfo* VThunk;
    Instances::ThunkFunction* VThunkFunct;
    Instances::fl::Namespace* VNs;
    InstanceTraits::Traits* ITr;
    ClassTraits::Traits* CTr;
  };
  union V2U {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  union VU {
  public:
    VU() {}
    VU(bool v) { VS._1.VBool = v; }
    VU(SInt32 v) { VS._1.VInt = v; }
    VU(UInt32 v) { VS._1.VUInt = v; }
    VU(float v) { VNumber = v; }
    VU(Number v) { VNumber = v; }
    VU(ASStringNode* v) { VS._1.VStr = v; }
    VU(Object* v) { VS._1.VObj = v; }
    VU(Class* v) { VS._1.VClass = v; }
    VU(Instances::Function* v) { VS._1.VFunct = v; }
    VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
    VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
    VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
    VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
    VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
    VU(Object* p, const ThunkInfo& f) {
      VS._2.VObj = p;
      VS._1.VThunk = &f;
    }
    VU(Object* p, SInt32 v) {
      VS._2.VObj = p;
      VS._1.VInt = v;
    }
    VU(SInt32 v, const Traits& tr) {
      VS._2.pTraits = &tr;
      VS._1.VInt = v;
    }
  public:
    operator bool&() { return VS._1.VBool; }
    operator bool() const { return VS._1.VBool; }
    operator SInt32&() { return VS._1.VInt; }
    operator SInt32() const { return VS._1.VInt; }
    operator UInt32&() { return VS._1.VUInt; }
    operator UInt32() const { return VS._1.VUInt; }
    operator UPInt() const { return VS._1.VUInt; }
    operator Number&() { return reinterpret_cast<Number&>(VNumber); }
    operator Number() const { return VNumber; }
    operator ASStringNode*() const { return VS._1.VStr; }
    operator Object*() const { return VS._1.VObj; }
    operator Class*() const { return VS._1.VClass; }
    operator Instances::Function*() const { return VS._1.VFunct; }
    operator const ThunkInfo&() const { return *VS._1.VThunk; }
    operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
    operator Instances::fl::Namespace*() const { return VS._1.VNs; }
    Instances::Function* GetFunct() const { return VS._1.VFunct; }
    const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
    const Traits& GetTraits() const { return *VS._2.pTraits; }
  public:
    double  VNumber;
    VStruct VS;
  };
private:
  UInt32  Flags;
  Extra   Bonus;
  VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
public:
	typedef AbsoluteIndex SelfType;
  explicit AbsoluteIndex(SPInt ind)
  : Index(ind) { }
public:
  SelfType& operator =(const SelfType& other) {
    Index = other.Index;
    return *this;
  }
  bool operator <(UPInt other) { return Index < 0 ? true : (UPInt)Index < other; }
  SelfType& operator ++() {
    ++Index;
    return *this;
  }
public:
  UInt32 Get() const { return static_cast<UInt32>(Index); }
  SPInt GetRaw() const { return Index; }
  bool IsValid() const { return Index >= 0; }
protected:
  SPInt Index;
};
class SlotIndex {
public:
  explicit SlotIndex(UInt32 ind)
  : Index(ind) { }
public:
  bool IsValid() const { return Index > 0; }
protected:
  UInt32 Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem> class RefCountBaseGC : public NewOverrideBase<Stat> {
  friend class Value;
  template <typename T> friend class SPtr;
  template <typename T> friend class Scaleform::Pickable;
public:
  typedef class RefCountCollector<Stat> Collector;
  typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
  enum { Mask_State = 0x7, Shift_State = 28, Flag_ToBeFinalized = 0x400000, Mask_RefCount = 0x3fffff };
  enum States { State_InUse = 0 };
  union {
    mutable Collector*            _pRCC;
    mutable UPInt                 pRCCRaw;
  };
  union {
    mutable const RefCountBaseGC* pNext;
    mutable const RefCountBaseGC* pNextRoot;
  };
  union {
    mutable const RefCountBaseGC* pPrev;
    mutable const RefCountBaseGC* pPrevRoot;
  };
  mutable UInt32                    RefCount;
  void Increment() const { ++RefCount; }
  unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
private:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
  bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
  void SetState(States c) const {
    RefCount = (RefCount & ~(Mask_State << Shift_State)) |
          (((UInt32)c & Mask_State) << Shift_State);
  }
  void ReleaseInternal() const;
private:
  void AddRef() const {
    Increment();
    SetState(State_InUse);
    RefCount &= ~Flag_ToBeFinalized;
  }
private:
  void Release() const;
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578, RefCountBaseGC::Release
template <int Stat> inline void RefCountBaseGC<Stat>::Release() const {
  if (IsRefCntZero())
    return;
  Decrement();
  ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy : public NewOverrideBase<Mem_Stat> {
public:
  void AddRef() const { ++RefCount; }
  void Release() const {
    if (--RefCount == 0)
      delete this;
  }
private:
  mutable int      RefCount;
};
class GASRefCountBase : public GASRefCountBaseType { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class NamespaceInfo {
private:
  NamespaceKind   Kind;
  StringDataPtr   NameURI;
};
class NamespaceSetInfo { };
enum MultinameKindBits
{};
enum MultinameKind
{};
class Multiname {
public:
  SInd GetNameInd() const { return NameIndex; }
public:
  SInd            Ind;
  SInd            NextIndex;
  SInd            NameIndex;
  MultinameKind   Kind;
};
class StringView { };
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem> {
public:
  typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
  typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
  typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
  typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
  typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
  typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
public:
  const Multiname& GetMultiname(UPInt ind) const { return const_multiname[ind]; }
private:
  UInt32              DoubleCount;
  const UInt8*        Doubles;
  IntType             ConstInt;
  UIntType            ConstUInt;
  StringsType         ConstStr;
  NamespaceType       ConstNamespace;
  NamespaceSetType    const_ns_set;
  MultinamesType      const_multiname;
  const NamespaceInfo any_namespace;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
  typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
private:
  ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MetadataInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class MetadataTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
private:
  ArrayLH_POD<MetadataInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class File;
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  enum Type {
    tSlot = 0,
    tMethod = 1,
    tGetter = 2,
    tSetter = 3,
    tClass = 4,
    tFunction = 5,
    tConst = 6
  };
public:
  Type GetType() const { return static_cast<Type>(kind & 0xF); }
  bool IsData() const {
    Type type = GetType();
    return (type == tSlot ||
        type == tConst ||
        type == tClass ||
        type == tFunction
        );
  }
  bool IsSlotOrConst() const {
    Type type = GetType();
    return (type == tSlot || type == tConst);
  }
  bool HasMethodInd() const {
    Type type = GetType();
    return (type == tMethod ||
        type == tGetter ||
        type == tSetter
        );
  }
  bool HasSlotID() const { return IsData(); }
  SInt32 GetSlotID() const { return SlotId; }
  MiInd GetMethodInd() const { return MiInd(Ind); }
  const Multiname& GetTypeName(const File& f) const;
public:
  const Multiname& GetName(const ConstPool& cp) const;
private:
  UInt8       kind;
  SInd        name_ind;
  SInd        SlotId;
  SInd        Ind;
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  const TraitInfo& Get(UPInt num) const { return *TraitInfos[num]; }
private:
  ArrayLH_POD<TraitInfo*, StatMV_VM_AbcFile_Mem> TraitInfos;
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
public:
  UPInt GetTraitsCount() const { return obj_traits.GetSize(); }
  const TraitInfo& GetTraitInfo(const TraitTable& t, AbsoluteIndex ind) const {
    return t.Get(obj_traits[ind.Get()]);
  }
private:
  ObjectTraits obj_traits;
};
class HasCode : public HasTraits {
private:
  SInd    method_info_ind;
};
class Instance : public HasCode {
public:
  const Multiname& GetName(const ConstPool& cp) const;
private:
  UInt8       flags;
  SInd        name_ind;
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  const Instance& GetInstanceInfo() const { return inst_info; }
private:
  Instance    inst_info;
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  const ClassInfo& Get(UPInt num) const { return *Info[num]; }
private:
  ArrayLH_POD<ClassInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl {
public:
  const ConstPool& GetConstPool() const { return Const_Pool; }
  const TraitTable& GetTraits() const { return Traits; }
  const ClassTable& GetClasses() const { return AS3_Classes; }
private:
  UInt32          DataSize;
  String          Source;
  UInt16          MinorVersion;
  ConstPool       Const_Pool;
  MethodTable     Methods;
  MetadataTable   Metadata;
  TraitTable      Traits;
  ClassTable      AS3_Classes;
};
inline const Multiname& TraitInfo::GetTypeName(const File& f) const {
  if (IsSlotOrConst())
    return f.GetConstPool().GetMultiname(Ind);
  return f.GetClasses().Get(Ind).GetInstanceInfo().GetName(f.GetConstPool());
}
inline const Multiname& Instance::GetName(const ConstPool& cp) const {
  const Multiname& result = cp.GetMultiname(name_ind);
  return result;
}
inline const Multiname& TraitInfo::GetName(const ConstPool& cp) const {
  const Multiname& result = cp.GetMultiname(name_ind);
  return result;
}
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable;
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.h, SlotInfo
// src: PC_PDB_2019 (SF_AS3_NAME_IN_SLOTINFO off in Fallout 4; no Name member)
class SlotInfo {
  friend class Traits;
public:
  enum {
    aReadOnlyOffset     = 0,
    aDontEnumOffset     = 1,
    aDontDeleteOffset   = 2,
    aInternalOffset     = 3,
    aCppBindingOffset   = 4,
    aBindingTypeOffset  = 5,
    aValueIndOffset     = 9
  };
  enum Attribute {
    aNone       = 0,
    aReadOnly   = 1 << aReadOnlyOffset,
    aDontEnum   = 1 << aDontEnumOffset,
    aDontDelete = 1 << aDontDeleteOffset,
    aInternal   = 1 << aInternalOffset,
    aCppBinding = 1 << aCppBindingOffset
  };
public:
  enum BindingType {
 BT_Unknown = 0, BT_ValueArray = 1, BT_Value = 2, BT_Code = 11, BT_Get = 12, BT_Set = 13, BT_GetSet = 14
};
public:
  SlotInfo(const SlotInfo& other);
  ~SlotInfo();
private:
  SlotInfo(
    Pickable<const Instances::fl::Namespace> ns,
    VMAbcFile& file,
    const Abc::TraitInfo& ti,
    int a = aDontEnum,
    const Ptr<ASStringNode>& name = 0
    );
public:
  static
  bool IsValidCodeBT(SlotInfo::BindingType bt) { return bt == BT_Unknown || bt >= BT_Code; }
private:
  void Bind(BindingType dt, AbsoluteIndex offset) {
    SetBindingType(dt);
    SetValueInd(offset);
  }
public:
  const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
  BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
  AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }
private:
  void SetBindingType(BindingType bt) { BindType = bt; }
  void SetValueInd(AbsoluteIndex offset) { ValueInd = offset.GetRaw(); }
  void SetFlagsFromInt(int a);
private:
  SInt32  ReadOnly:2;
  SInt32  DontEnum:2;
  SInt32  DontDelete:2;
  SInt32  Internal:2;
  SInt32  CppBinding:2;
  SInt32  BindType:5;
  SInt32  ValueInd:17;
  SInt32  Padding01;
  SPtr<const Instances::fl::Namespace>    pNs;
  mutable SPtr<const ClassTraits::Traits> CTraits;
  SPtr<VMAbcFile>                         File;
  const Abc::TraitInfo*                   TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class NamespaceSet : public GASRefCountBase { };
enum BuiltinTraitsType
{};
class Object : public GASRefCountBase { };
inline void Value::AddRefObject() const {
  if (value.VS._1.VObj)
    value.VS._1.VObj->AddRef();
}
inline void Value::AddRefClosure() const {
  if (value.VS._2.VObj)
    value.VS._2.VObj->AddRef();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc {
public:
  UPInt operator()(const Ptr<ASStringNode>& data) const
  { return (UPInt) data->HashFlags; }
};
class Slots {
public:
  typedef SlotInfo ValueType;
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
public:
  const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
    if (ind < FirstOwnSlotNum) { return Parent->GetSlotInfo(ind); }
    return VArray[ind.Get() - FirstOwnSlotNum].Value;
  }
public:
  const SetType::ValueType* FindSlotValues(const ASString& name) const;
  SPInt GetPrevSlotIndex(SPInt ind) const {
    if (static_cast<UPInt>(ind) < FirstOwnSlotNum) { return Parent->GetPrevSlotIndex(ind); }
    return VArray[ind - FirstOwnSlotNum].Prev;
  }
protected:
  AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;
  SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return VArray[ind.Get() - FirstOwnSlotNum].Value; }
protected:
  AbsoluteIndex Add(const ASString& k, const ValueType& v);
private:
  struct Pair {
    Pair(const ValueType& _1, const Ptr<ASStringNode>& _2)
      : Key(_2)
      , Prev(-1)
      , Value(_1) { }
    Ptr<ASStringNode>   Key;
    SPInt               Prev;
    ValueType           Value;
  };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt           FirstOwnSlotNum;
  const Slots*    Parent;
  VArrayType      VArray;
  SetType         Set;
};
class Traits : public GASRefCountBase, public Slots {
public:
  VM& GetVM() const { return *pVM; }
  VTable& GetVT() const;
public:
  const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
protected:
  SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return Slots::GetOwnSlotInfo(ind); }
protected:
  SlotInfo::BindingType GetBindingType(VMAbcFile& file, const Abc::Multiname& mn) const;
protected:
  CheckResult RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt);
private:
  void Add2VT(
    SlotInfo& si,
    const Value& v,
    SlotInfo::BindingType new_bt
    );
  void Add2VT(
    const ASString& mn_name,
    const Instances::fl::Namespace& mn_ns,
    const SlotInfo& nsi,
    const Value& v,
    SlotInfo::BindingType bt
    );
  void UpdateVT(
    const SlotInfo& si,
    const Value& v,
    SlotInfo::BindingType new_bt
    );
  void UpdateVT4IM(
    const ASString& mn_name,
    const Instances::fl::Namespace& mn_ns,
    const Value& v,
    SlotInfo::BindingType bt
    );
  static SlotInfo::BindingType GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt);
  CheckResult AddSlotsWithoutID(const Abc::HasTraits& traits, VMAbcFile& file, bool members);
protected:
  AbsoluteIndex       FirstOwnSlotInd;
  UPInt               FixedValueSlotNumber;
private:
  unsigned            MemSize;
  mutable SPInt       Flags;
  BuiltinTraitsType   TraitsType;
  VM*                 pVM;
};
namespace ClassTraits { class Traits : public AS3::Traits { }; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Traits : public AS3::Traits { };
  class CTraits : public Traits { };
}
class Instance : public AS3::Object { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl {
  class Object : public CTraits { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase {
  public:
    const ASString& GetUri() const      { return Uri; }
    Abc::NamespaceKind GetKind() const      { return static_cast<Abc::NamespaceKind>(Kind); }
    bool GetIsInterface() const { return IsInterface; }
  private:
    SPInt                           Kind:4;
    UPInt                           IsInterface:1;
    VM&                             VMRef;
    ASString                        Uri;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class FlashUI { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VSBase {
public:
  typedef Value ValueType;
protected:
  ValueType*  pCurrent;
  ValueType*  pStack;
};
class ValueStack : public VSBase {
public:
  struct Page { };
private:
  Page*   pCurrentPage;
  Page*   pReserved;
};
class VRFBase {
public:
  typedef Value ValueType;
protected:
  UInt16      ReservedNum;
  ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase {
public:
  struct Page { };
private:
  UInt16      MaxAllocatedPageSize;
  Page*       pCurrentPage;
  Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template<class C, int SID = Stat_Default_Mem> class AbcMultinameHash { };
class VMFile : public GASRefCountBase {
public:
  Instances::fl::Namespace&   GetInternedNamespace(const Abc::Multiname& mn);
  ASString                GetInternedString(UPInt strIndex);
public:
  VM& GetVM() const { return VMRef; }
private:
  typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
  typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
  VM& VMRef;
  SPtr<VMAppDomain> AppDomain;
  AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
  ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
  ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
  TActivationTraitsCache ActivationTraitsCache;
  ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
  TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile {
public:
  const Abc::File&            GetAbcFile() const    { return *File; }
  const Abc::ConstPool&       GetConstPool() const  { return File->GetConstPool(); }
  const Abc::TraitTable&      GetTraits() const     { return File->GetTraits(); }
private:
  Ptr<Abc::File>  File;
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> {
private:
  bool                        DiscardResult;
  UPInt                       ScopeStackBaseInd;
  mutable Abc::TOpCodeVTP     CP;
  RegistersType*              pRegisterFile;
  MemoryHeap*                 pHeap;
  VMAbcFile*                  pFile;
  Abc::MbiInd                 MBIIndex;
  const ScopeStackType*       pSavedScope;
  const Traits*               OriginationTraits;
  ScopeStackType*             pScopeStack;
  Value*                      PrevInitialStackPos;
  SPtr<Instances::fl::Namespace>  DefXMLNamespace;
  Value*                          PrevFirstStackPos;
  Value                           Invoker;
};
class XMLSupport : public GASRefCountBase { };
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
public:
  virtual ~VM();
public:
  enum ErrorID { eIllegalOverrideError = 1053 };
public:
  class Error {
  public:
    Error(VM::ErrorID id, VM& vm);
  private:
    VM::ErrorID ID;
    ASString Message;
  };
public:
  typedef ValueStack OpStackType;
  typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
  void ThrowVerifyError(const Error& e);
public:
  Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
private:
  void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
private:
  class GCGuard { };
private:
  bool                Initialized;
  AS3::StringManager& StringManagerRef;
  GCGuard             GC;
  FlashUI&            UI;
  int                 InInitializer;
  MemoryHeap* const   MHeap;
  SPtr<XMLSupport>    XMLSupport_;
  OpStackType         OpStack;
  RegistersType       RegisterFile;
  ScopeStackType      ScopeStack;
  bool                HandleException;
  Value               ExceptionObj;
  TGlobalObjects      GlobalObjects;
  CallStackType       CallStack;
  SPtr<VMAppDomain> SystemDomain;
  SPtr<VMAppDomain> CurrentDomain;
  SPtr<Instances::fl::Namespace>          PublicNamespace;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree { };
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP { };
}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem> {
  friend class Traits;
public:
  Traits& GetTraits() const { return *pTraits; }
private:
  void SetMethod(
    AbsoluteIndex ind,
    const Value& m,
    SlotInfo::BindingType dt
    );
  AbsoluteIndex AddMethod(
    const Value& m,
    SlotInfo::BindingType dt
    );
private:
  typedef ArrayLH<Value, StatMV_VM_VTable_Mem>    MethodsT;
  Traits*         pTraits;
  MethodsT        VTMethods;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl_events {
  class EventDispatcher : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::AddRefInternal
// @f4-second-body 0x14207dae0
void Value::AddRefInternal() const {
  KindType k = GetKind();
  switch(k) {
  case kString:
    ((void)0);
    AddRefString();
    break;
  case kClass:
  case kFunction:
  case kThunkFunction:
  case kObject:
  case kNamespace:
    AddRefObject();
    break;
  case kThunkClosure:
  case kVTableIndClosure:
    AddRefClosure();
    break;
  default:
    break;
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::AddRefWeakRef
// @f4-second-body 0x14207db50
void Value::AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::ReleaseWeakRef
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef() {
  Bonus.pWeakProxy->Release();
  Bonus.pWeakProxy = 0;
  value.VS._1.VObj = 0;
  value.VS._2.VObj = 0;
  SetWeakRef(false);
  SetKind(kUndefined);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::ReleaseInternal
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal() {
  const Value::KindType kind = GetKind();
  switch(kind) {
  case kString:
    ((void)0);
    value.VS._1.VStr->Release();
    break;
  case kNamespace: {
      Instances::fl::Namespace* ns = value.VS._1.VNs;
      if ((UPInt)ns & 1)
        value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
      else if (ns)
        ns->Release();
    }
    break;
  case kClass:
  case kFunction:
  case kThunkFunction:
  case kObject: {
      Object* obj = value.VS._1.VObj;
      if ((UPInt)obj & 1)
        value.VS._1.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  case kThunkClosure:
  case kVTableIndClosure: {
      Object* obj = value.VS._2.VObj;
      if ((UPInt)obj & 1)
        value.VS._2.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  default:
    ((void)0);
    break;
  }
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.cpp:75, SlotInfo::SlotInfo
// Q14: inline on verbatim SDK .cpp ctor fully inlined into target (no standalone VA in game)
inline SlotInfo::SlotInfo(
   Pickable<const Instances::fl::Namespace> ns,
   VMAbcFile& file,
   const Abc::TraitInfo& ti,
   int a,
   const Ptr<ASStringNode>& name
   )
: ReadOnly(false)
, DontEnum(false)
, DontDelete(false)
, Internal(false)
, CppBinding(false)
, BindType(BT_Unknown)
, ValueInd(-1)
, Padding01(0)
, pNs(ns)
, File(&file)
, TI(&ti) { SetFlagsFromInt(a); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.cpp:102, SlotInfo::SlotInfo
// @f4-second-body 0x142063420
SlotInfo::SlotInfo(const SlotInfo& other)
: ReadOnly(other.ReadOnly)
, DontEnum(other.DontEnum)
, DontDelete(other.DontDelete)
, Internal(other.Internal)
, CppBinding(other.CppBinding)
, BindType(other.BindType)
, ValueInd(other.ValueInd)
, Padding01(0)
, pNs(other.pNs)
, CTraits(other.CTraits)
, File(other.File)
, TI(other.TI) { }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.cpp:123, SlotInfo::~SlotInfo
// @f4-second-body 0x14206dde0
SlotInfo::~SlotInfo() { }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.cpp:127, SlotInfo::SetFlagsFromInt
// @f4-second-body 0x1420cfc70
void SlotInfo::SetFlagsFromInt(int a) {
  ReadOnly = (a & aReadOnly) != 0;
  DontEnum = (a & aDontEnum) != 0;
  DontDelete = (a & aDontDelete) != 0;
  Internal = (a & aInternal) != 0;
  CppBinding = (a & aCppBinding) != 0;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <typename A0> struct DefArgs1 { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:106, Slots::Add
// @f4-second-body 0x14207a930
Scaleform::GFx::AS3::AbsoluteIndex Slots::Add(const ASString& k, const ValueType& v) {
  UPInt result;
  result = VArray.GetSize();
  VArray.PushBack(VArrayType::ValueType(v, k.GetNode()));
  ASStringNode* node = k.GetNode();
  const SPInt index = static_cast<SPInt>(result);
  SetType::Iterator it = Set.Find(node);
  if (it.IsEnd()) {
    Set.Add(node, static_cast<UInt32>(index + FirstOwnSlotNum));
    VArray[index].Prev = -1;
  }
  else {
    const SPInt cur_ind = it->Second;
    VArray[index].Prev = cur_ind;
    it->Second = static_cast<UInt32>(index + FirstOwnSlotNum);
  }
  return AbsoluteIndex(result + FirstOwnSlotNum);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:132, Slots::FindSlotInfoIndex
// @f4-second-body 0x14209c580
AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const {
  const SetType::ValueType *values = FindSlotValues(name);
  if (values) {
    for (SPInt ind = *values; ind >= 0; ind = GetPrevSlotIndex(ind)) {
      const AbsoluteIndex index(ind);
      const SlotInfo& si = GetSlotInfo(index);
      const Instances::fl::Namespace& cur_ns = si.GetNamespace();
      if (cur_ns.GetKind() == ns.GetKind()) {
        switch (ns.GetKind()) {
        case Abc::NS_Protected:
          return index;
        case Abc::NS_Private:
          if (&ns == &cur_ns)
            return index;
          break;
        default:
          if (cur_ns.GetUri() == ns.GetUri())
            return index;
          break;
        }
      }
    }
  }
  return AbsoluteIndex(-1);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:547, Traits::AddSlotsWithoutID
CheckResult Traits::AddSlotsWithoutID(const Abc::HasTraits& traits, VMAbcFile& file, bool members) {
  bool result = true;
  VM& vm = file.GetVM();
  for(AbsoluteIndex i(0); i.Get() < traits.GetTraitsCount(); ++i) {
    const Abc::TraitInfo& trait_info = traits.GetTraitInfo(file.GetTraits(), i);
    if (trait_info.HasSlotID()) {
      if (!members)
        continue;
      const SlotIndex slot_id(trait_info.GetSlotID());
      if (slot_id.IsValid())
        continue;
    }
    else {
      if (members)
        continue;
    }
    SlotInfo::BindingType binding_type = SlotInfo::BT_ValueArray;
    const Abc::Multiname& mn = trait_info.GetName(file.GetConstPool());
    const AbsoluteIndex offset(trait_info.HasMethodInd() ? -1 : static_cast<SPInt>(FixedValueSlotNumber++));
    bool _const = false;
    const Abc::TraitInfo::Type type = trait_info.GetType();
    switch(type) {
    case Abc::TraitInfo::tClass:
    case Abc::TraitInfo::tConst:
      _const = true;
    case Abc::TraitInfo::tSlot:
      binding_type = GetBindingType(file, trait_info.GetTypeName(file.GetAbcFile()));
      break;
    case Abc::TraitInfo::tMethod:
      binding_type = SlotInfo::BT_Code;
      break;
    case Abc::TraitInfo::tGetter:
      binding_type = SlotInfo::BT_Get;
      break;
    case Abc::TraitInfo::tSetter:
      binding_type = SlotInfo::BT_Set;
      break;
    case Abc::TraitInfo::tFunction:
      binding_type = SlotInfo::BT_Value;
      break;
    default:
      ((void)0);
      break;
    }
    const ASString mn_name = file.GetInternedString(mn.GetNameInd());
    Instances::fl::Namespace& mn_ns = file.GetInternedNamespace(mn);
    AbsoluteIndex ind(-1);
    SlotInfo nsi(
      Pickable<Instances::fl::Namespace>(&mn_ns, PickValue),
      file,
      trait_info,
      (_const ? (SlotInfo::aDontEnum | SlotInfo::aReadOnly) : SlotInfo::aDontEnum)
      );
    if (trait_info.HasMethodInd())
      result = RegisterWithVT(mn_name, nsi, Value(trait_info.GetMethodInd().Get()), binding_type);
    else {
      ind = Add(mn_name, nsi);
      SlotInfo& si = GetOwnSlotInfo(ind);
      if (si.GetBindingType() == SlotInfo::BT_Unknown)
        si.Bind(binding_type, offset);
      else
        result = false;
    }
    if (!result) {
      vm.ThrowVerifyError(VM::Error(VM::eIllegalOverrideError, vm
        ));
      break;
    }
  }
  return result;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:688, Traits::GetNewBT
// @f4-second-body 0x1420a8f50
SlotInfo::BindingType Traits::GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt) {
  if ((bt == SlotInfo::BT_Get && new_bt == SlotInfo::BT_Set) || (bt == SlotInfo::BT_Set && new_bt == SlotInfo::BT_Get))
    bt = SlotInfo::BT_GetSet;
  return bt;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:697, Traits::Add2VT
// @f4-second-body 0x142079630
void Traits::Add2VT(SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt) {
  VTable& vt = GetVT();
  AbsoluteIndex method_ind = si.GetAValueInd();
  si.CppBinding = true;
  if (method_ind.IsValid()) {
    const SlotInfo::BindingType bt = si.GetBindingType();
    if (bt == SlotInfo::BT_Code && new_bt != bt) {
      return;
    } else if ((bt == SlotInfo::BT_GetSet || bt == SlotInfo::BT_Get || bt == SlotInfo::BT_Set) && new_bt == SlotInfo::BT_Code) { }
    vt.SetMethod(method_ind, v, new_bt );
    new_bt = GetNewBT(bt, new_bt);
    if (new_bt != bt)
      si.Bind(new_bt, method_ind);
  } else { si.Bind(new_bt, vt.AddMethod(v, new_bt )); }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:748, Traits::UpdateVT
// @f4-second-body 0x1420dacb0
void Traits::UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt) {
  VTable& vt = GetVT();
  AbsoluteIndex method_ind = si.GetAValueInd();
  const SlotInfo::BindingType bt = si.GetBindingType();
  if (bt == SlotInfo::BT_Code && new_bt != bt) {
    return;
  } else if ((bt == SlotInfo::BT_GetSet || bt == SlotInfo::BT_Get || bt == SlotInfo::BT_Set) && new_bt == SlotInfo::BT_Code) { }
  vt.SetMethod(method_ind, v, new_bt );
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:1160, Traits::UpdateVT4IM
// @f4-second-body 0x1420daba0
void Traits::UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt) {
  VM& vm = GetVM();
  if (&mn_ns == &vm.GetPublicNamespace()) {
    const SetType::ValueType *values = FindSlotValues(mn_name);
    for (SPInt ind = *values; ind >= 0; ind = GetPrevSlotIndex(ind)) {
      const AbsoluteIndex index(ind);
      const SlotInfo& si = GetSlotInfo(index);
      const Instances::fl::Namespace& ns = si.GetNamespace();
      if (ns.GetIsInterface()) {
        UpdateVT(si, v, bt);
        break;
      }
    }
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:1186, Traits::Add2VT
// @f4-second-body 0x142079710
void Traits::Add2VT(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt) {
  const AbsoluteIndex ind = Add(mn_name, nsi);
  SlotInfo& si = GetOwnSlotInfo(ind);
  UpdateVT4IM(mn_name, mn_ns, v, bt);
  Add2VT(si, v, bt);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:1198, Traits::RegisterWithVT
// @f4-second-body 0x1420c5860
CheckResult Traits::RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt) {
  bool result = false;
  const Instances::fl::Namespace& mn_ns = nsi.GetNamespace();
  AbsoluteIndex ind = FindSlotInfoIndex(mn_name, mn_ns);
  if (ind.IsValid()) {
    const SlotInfo& si = GetSlotInfo(ind);
    const SlotInfo::BindingType cur_bt = si.GetBindingType();
    if (SlotInfo::IsValidCodeBT(cur_bt)) {
      const SlotInfo::BindingType new_bt = GetNewBT(cur_bt, bt);
      if (new_bt != bt)
        Add2VT(mn_name, mn_ns, si, v, bt);
      else {
        UpdateVT4IM(mn_name, mn_ns, v, bt);
        UpdateVT(si, v, bt);
      }
      result = true;
    }
  }
  else {
    Add2VT(mn_name, mn_ns, nsi, v, bt);
    result = true;
  }
  return result;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:223, Value::Assign
// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other) {
  if (&other != this) {
    Release();
    SIMD::IS::PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    AddRef();
  }
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl {  }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5869, VM::ThrowVerifyError
// Q14: inline on verbatim 1-line SDK .cpp helper (fully inlined; no standalone VA in game)
inline void VM::ThrowVerifyError(const Error& e) {
  ThrowErrorInternal(e, *reinterpret_cast<const TypeInfo*>(f4m_14207e850::DAT_142ebe2d0));
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VTable.cpp:132, VTable::SetMethod
// @f4-second-body 0x1420d0b10
void VTable::SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType dt ) {
  Value* vt_value = 0;
  switch(dt) {
  case SlotInfo::BT_Code:
  case SlotInfo::BT_Get:
    vt_value = &VTMethods[ind.Get()];
    break;
  case SlotInfo::BT_Set:
    vt_value = &VTMethods[ind.Get() + 1];
    break;
  default:
    ((void)0);
    break;
  }
  if (m.GetKind() == Value::kInt) { *vt_value = Value(m.AsInt(), GetTraits(), Value::kMethodInd); }
  else
    *vt_value = m;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VTable.cpp:161, VTable::AddMethod
// @f4-second-body 0x14207d190
AbsoluteIndex VTable::AddMethod(const Value& m, SlotInfo::BindingType dt ) {
  UPInt ind;
  switch(dt) {
  case SlotInfo::BT_Code:
    ind = VTMethods.GetSize();
    VTMethods.PushDefault();
    break;
  case SlotInfo::BT_Get:
    ind = VTMethods.GetSize();
    VTMethods.PushDefault();
    VTMethods.PushDefault();
    break;
  case SlotInfo::BT_Set:
    VTMethods.PushDefault();
    ind = VTMethods.GetSize();
    VTMethods.PushDefault();
    break;
  default:
    ((void)0);
    ind = 0;
    break;
  }
  if (m.GetKind() == Value::kInt) { VTMethods[ind] = Value(m.AsInt(), GetTraits(), Value::kMethodInd); }
  else
    VTMethods[ind] = m;
  return AbsoluteIndex(VTMethods.GetSize() - (dt == SlotInfo::BT_Code ? 1 : 2));
}
}}}
}   // namespace f4m_14207e850
