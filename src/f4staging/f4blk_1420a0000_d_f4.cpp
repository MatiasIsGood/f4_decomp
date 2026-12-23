// src/f4staging/f4blk_1420a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ad6c0
namespace f4m_1420ad6c0 {
// src: PC_PDB_2019 0x1420ad6c0 (function name, parameter names, the locals index and v)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and struct, named only)
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots; the nested descriptor and limit handler are named only)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        struct LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };


    template <class Picked>
    class Pickable;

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

        // src: PDB 1.10.155 (class, member pNode, the constructor from a node and from another string, the destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Value;
            class VSBase;
            class Traits;
            namespace InstanceTraits
            {
                class Traits;
            }
            namespace ClassTraits
            {
                class Traits;
            }
            class VM;
            class Multiname;
            class VTable;
            namespace Abc
            {
                class TraitInfo;
            }
            class SlotInfo;
            class Class;
            class VMAbcFile;
            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObjectScript;
                }
            }
            struct ThunkInfo;
            struct TypeInfo;

            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;

            template <class Pointee>
            class SPtr;
            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
            // one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };
            // src: PDB 1.10.155 (struct, the native method record a thunk value points at)
            struct ThunkInfo
            {
                unsigned char unknown000[0x10];
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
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

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a pointer,
            // operator*, operator->, GetPtr, SetPtr, the destructor); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* newObject)
                {
                    return SetPtr(newObject);
                }

                Pointee& operator*() const { return *pObject; }
                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }
                Pointee* GetPtr() const { return pObject; }

                SPtr& SetPtr(Pointee* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the destructor, the kind enumerators, GetKind, Swap, the release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0) {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void Swap(Value& other);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    const ThunkInfo* VThunk;
                    long VInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                    InstanceTraits::Traits* ITr;
                    ClassTraits::Traits* CTr;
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
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                void ReleaseInternal();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (enumeration, the one enumerator Traits_XML with the PDB's value)
            enum BuiltinTraitsType
            {
                Traits_XML = 13
            };

            // src: PDB 1.10.155 (class, members Flags, TraitsType, pConstructor and pParent, the virtual slots up to InitOnDemand,
            // HasConstructorSetup, GetConstructor, GetParent, GetVT, GetTraitsType); the members between are gaps
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat : int;

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat fmt) const = 0;
                virtual unsigned GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;
                virtual CheckResult SetupSlotValues(Object& obj) const;
                virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
                virtual void InitOnDemand() const;

                bool HasConstructorSetup() const { return pConstructor.GetPtr() != 0; }

                Class& GetConstructor() const
                {
                    if (!HasConstructorSetup())
                        InitOnDemand();

                    return *pConstructor.GetPtr();
                }

                VTable& GetVT() const;

                const Traits* GetParent() const { return pParent.GetPtr(); }

                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

            private:
                unsigned char unknown028[0x48];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                SPtr<Class> pConstructor;
                SPtr<const Traits> pParent;
                unsigned char unknown098[0x30];
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetSlotValueUnsafe with the value target)
            class SlotInfo
            {
            public:
                enum ValTarget
                {
                    valGet = 0,
                    valExecute = 1
                };

                CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt, ValTarget vtt) const;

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

            // src: PDB 1.10.155 (class, GetValueTraits)
            class VM
            {
            public:
                Traits& GetValueTraits(const Value& v) const;
            };

            const SlotInfo* FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, unsigned __int64& index, Object* obj);

            // src: PC_PDB_2019 0x1420ad6c0
            CheckResult GetSuperProperty(VM& vm, const Traits* ot, Value& result, const Value& _this, const Multiname& mn, SlotInfo::ValTarget vtt)
            {
                const Traits& traits = (ot ? *ot : vm.GetValueTraits(_this));

                if (traits.GetParent())
                {
                    unsigned __int64 index = 0;
                    const Traits& parentTraits = *traits.GetParent();

                    const SlotInfo* slot = FindFixedSlot(vm, parentTraits, mn, index, 0);

                    if (slot)
                    {
                        Value v;
                        if (slot->GetSlotValueUnsafe(vm, v, _this, &parentTraits.GetVT(), vtt))
                        {
                            result.Swap(v);
                            return true;
                        }
                    }
                }

                return false;
            }

            // src: PC_PDB_2019 0x1420d7cb0 (function name, parameter name)
            // @f4-second-body 0x1420d7cb0
            // The two values trade places, field by field
            void Value::Swap(Value& other)
            {
                const unsigned long savedFlags = other.Flags;
                const Extra savedBonus = other.Bonus;
                const VU savedValue = other.value;

                other.Flags = Flags;
                other.Bonus = Bonus;
                other.value = value;

                Flags = savedFlags;
                Bonus = savedBonus;
                value = savedValue;
            }
        }
    }
}
}   // namespace f4m_1420ad6c0

// @f4 0x1420ad8d0
namespace f4m_1420ad8d0 {
namespace Scaleform
{
// src: reasoned names for the heap interface and its deallocation operation.
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* memory) throw(); // Q14: Heap deallocation does not throw.
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class MovieRoot;
}

class MovieImpl
{
public:
    uint64_t Unk00;
    uint64_t Unk08;
    uint64_t Unk10;
    AS3::MovieRoot* pASMovieRoot; // src: reasoned name for the AS3 movie root.
};

// src: PC_PDB_2019 0x1420ad8d0
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetText(void* pdata, Value* pval, bool reqHtml) const;
        bool GetMember(void* pdata, const char* name, Value* pval, bool isDisplayObject) const; // src: PC_PDB_2019 0x1420a8060

    private:
        virtual ~ObjectInterface();
        MovieImpl* pMovieRoot;
    };

private:
    enum ValueType : unsigned;
    union ValueUnion
    {
        double Number;
        void* pObject;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00 for the node type and ReleaseNode.
// src: reasoned names for the string data, manager, lowercase node, and reference count.
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    int RefCount;
    unsigned HashFlags;

    void ReleaseNode() throw(); // Q14: Releasing the string node does not throw.
    void AddRef() { ++RefCount; }
    void Release() throw()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASStringManager
{
public:
    uint64_t Unk00;
    uint64_t Unk08;
    uint64_t Unk10;
    uint64_t Unk18;
    uint64_t Unk20;
    uint64_t Unk28;
    uint64_t Unk30;
    uint64_t Unk38;
    uint64_t Unk40;
    uint64_t Unk48;
    uint64_t Unk50;
    uint64_t Unk58;
    uint64_t Unk60;
    ASStringNode NullStringNode; // src: reasoned name for the node that represents null.
};

// src: PC_PDB_2019 0x142293cd0 for the string type.
// src: reasoned name for the reference-counted node.
class ASString
{
public:
    ASString(const ASString& other) throw() : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() throw() { pNode->Release(); }

    ASStringNode* GetNode() const { return pNode; }

private:
    ASStringNode* pNode;
};

class CharacterDef
{
public:
    enum CharacterDefType
    {
        Text = 4 // src: reasoned name for the type checked before TextField calls.
    };
};

// src: PC_PDB_2019 0x142295070 for TextField::GetType.
class TextField
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual CharacterDef::CharacterDefType GetType() const;
    ASString GetHtml() const throw(); // Q14: Preserve the conditional temporary lifetime.
    // src: PC_PDB_2019 0x142293cd0
    ASString GetText(bool includeLineBreaks) const throw(); // Q14: Preserve the conditional temporary lifetime.
    // src: PC_PDB_2019 0x142294760
};

namespace AS3
{
// src: reasoned names for the traits data used to identify display object instances.
class Traits
{
public:
    enum Kind : unsigned
    {
        FirstDisplayObjectKind = 17,
        LastDisplayObjectKind = 28
    };

    uint64_t Unk00;
    uint64_t Unk08;
    uint64_t Unk10;
    uint64_t Unk18;
    uint64_t Unk20;
    uint64_t Unk28;
    uint64_t Unk30;
    uint64_t Unk38;
    uint64_t Unk40;
    uint64_t Unk48;
    uint64_t Unk50;
    uint64_t Unk58;
    uint64_t Unk60;
    uint64_t Unk68;
    uint8_t Flags;
    unsigned Unk74;
    unsigned KindId;

    bool IsDisplayObject() const
    {
        return KindId - FirstDisplayObjectKind < LastDisplayObjectKind - FirstDisplayObjectKind + 1;
    }

    bool IsInstance() const
    {
        const uint8_t interfaceFlag = Flags >> 5;
        return static_cast<uint8_t>(~interfaceFlag) & 1;
    }
};

// src: reasoned layout for the instance data that carries the traits and display object.
class DisplayObjectInstance
{
public:
    uint64_t Unk00;
    uint64_t Unk08;
    uint64_t Unk10;
    uint64_t Unk18;
    uint64_t Unk20;
    Traits* pTraits;
    uint64_t Unk30;
    uint64_t Unk38;
    uint64_t Unk40;
    uint64_t Unk48;
    uint64_t Unk50;
    uint64_t Unk58;
    TextField* pDisplayObject;
};

// src: PC_PDB_2019 0x1420c6890 for the value type and ReleaseInternal.
// src: reasoned names for value kinds and reference-counted payloads.
class Value
{
public:
    explicit Value(const ASString& string) throw()
    {
        ASStringNode* node = string.GetNode();
        ASStringManager* manager = node->pManager;
        Type.Flags = kString;
        ExtraNumbers.First = 0.0f;
        ExtraNumbers.Second = 0.0f;
        Data.pString = node;
        if (node == &manager->NullStringNode)
        {
            Data.Object.pObject = 0;
            Type.Flags = kObject;
            memcpy(&Data.Object.Aux, &Extra, sizeof(Extra)); // Q14: Copy the auxiliary storage by representation.
        }
        else
        {
            node->AddRef();
        }
    }

    ~Value() throw()
    {
        const unsigned flags = Type.Flags;
        const Kind kind = static_cast<Kind>(flags & kKindMask);
        if (kind > kLastPrimitiveKind)
        {
            const uint8_t payloadFlags = static_cast<uint8_t>(flags >> kCountedPayloadBit);
            if (payloadFlags & 1)
            {
                CountedPayload* payload = pCountedPayload;
                if (--payload->RefCount == 0)
                    DAT_146577eb0->Free(payload);
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

private:
    enum Kind
    {
        kLastPrimitiveKind = 9,
        kString = 10,
        kObject = 12
    };

    enum
    {
        kKindMask = 31,
        kCountedPayloadBit = 9
    };

    struct CountedPayload
    {
        int RefCount;
    };

    void ReleaseInternal() throw(); // Q14: Releasing the value does not throw.

    union ValueType
    {
        unsigned Flags;
        struct
        {
            unsigned Kind : 5;
            unsigned UnkBits : 4;
            unsigned HasCountedPayload : 1;
        } Bits;
    } Type;
    union
    {
        uint64_t Extra;
        struct
        {
            float First;
            float Second;
        } ExtraNumbers;
        CountedPayload* pCountedPayload;
    };
    union
    {
        ASStringNode* pString;
        struct
        {
            void* pObject;
            CountedPayload* Aux;
        } Object;
    } Data;
};

// src: PC_PDB_2019 0x142078190
class MovieRoot
{
public:
    void ASValue2GFxValue(const AS3::Value& value, GFx::Value* result) const throw(); // Q14: Conversion uses the game’s non-unwinding call path.
};
}

// src: PC_PDB_2019 0x1420ad8d0
bool Value::ObjectInterface::GetText(void* pdata, Value* pval, bool reqHtml) const
{
    AS3::MovieRoot* root = pMovieRoot->pASMovieRoot;
    AS3::DisplayObjectInstance* instance = static_cast<AS3::DisplayObjectInstance*>(pdata);
    const AS3::Traits* traits = instance->pTraits;
    if (!traits->IsDisplayObject() || !traits->IsInstance())
        return false;

    TextField* field = instance->pDisplayObject;
    if (field->GetType() != CharacterDef::Text)
        return GetMember(pdata, reqHtml ? "htmlText" : "text", pval, true);

    ASString text(reqHtml ? field->GetHtml() : field->GetText(false));
    AS3::Value value(text);
    root->ASValue2GFxValue(value, pval);
    return true;
}
}
}
}   // namespace f4m_1420ad8d0

// @f4 0x1420adf00
namespace f4m_1420adf00 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* ptr);       // 0x60
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { RefCount++; }
    void Release() const;
    mutable int RefCount;   // 0x08
};

class WeakPtrProxy
{
public:
    void* GetObject() const { return pObject; }
    bool IsAlive() const { return pObject != 0; }
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }
    int RefCount;
    RefCountNTSImpl* pObject;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C* pObject;
};

template <class C>
class WeakPtr
{
public:
    operator Ptr<C>() const
    {
        C* pobject = 0;
        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->RefCount == 0)
                    pobject = 0;
            }
            else
            {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return Ptr<C>(pobject);
    }
    mutable WeakPtrProxy* pProxy;
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
};

class MouseState
{
public:
    Ptr<InteractiveObject> GetTopmostEntity() const;

    WeakPtr<InteractiveObject> TopmostEntity;       // 0x00
    WeakPtr<InteractiveObject> PrevTopmostEntity;   // 0x08
    WeakPtr<InteractiveObject> ActiveEntity;        // 0x10
};

// src: PC_PDB_2019 0x1420adf00
Ptr<InteractiveObject> MouseState::GetTopmostEntity() const
{
    Ptr<InteractiveObject> entity = TopmostEntity;
    return entity;
}

}
}
}   // namespace f4m_1420adf00
