// src/f4staging/f4blk_142250000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x142256430
namespace f4m_142256430 {
namespace Scaleform
{
	typedef unsigned long UInt32;

	namespace Render
	{
		class DIPixelProvider
		{
		public:
			virtual ~DIPixelProvider();
			virtual void WriteNextPixel(UInt32 pixel) = 0;
		};
	}

	namespace GFx
	{
		namespace AS3
		{
			class CheckResult
			{
			public:
				bool Result;
			};

			namespace ClassTraits
			{
				class Traits;
			}

			class VM
			{
			public:
				const ClassTraits::Traits& GetClassTraitsUInt() const { return *TraitsUint; }

				char pad00[0x208];
				ClassTraits::Traits* TraitsUint;
			};

			class Traits
			{
			public:
				VM& GetVM() const { return *pVM; }

				char pad00[0x80];
				VM* pVM;
			};

			class Value;
			void FUN_1420c6890(Value* v); // Value::ReleaseInternal

			class Value
			{
			public:
				enum KindType
				{
					kUInt = 3,
					kString = 9
				};

				Value(UInt32 v) : Flags(kUInt), Bonus(0) { value.VU = v; }
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > kString; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				void Release()
				{
					if (IsWeakRef())
						ReleaseWeakRef();
					else
						FUN_1420c6890(this);
				}

			private:
				void ReleaseWeakRef();

				UInt32 Flags;
				void* Bonus;
				union
				{
					UInt32 VU;
					void* VP;
				} value;
				void* pExtra;
			};

			template <class T> class VectorBase
			{
			public:
				CheckResult Set(UInt32 ind, const Value& v, const ClassTraits::Traits& tr);
			};

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_uint
					{
					public:
						const Traits& GetTraits() const { return *pTraits; }
						VM& GetVM() const { return GetTraits().GetVM(); }

						char pad00[0x28];
						Traits* pTraits;
						char pad30[0x40 - 0x30];
						VectorBase<UInt32> V;
					};
				}
			}

			class AS3Vectoruint_DIPixelProvider : public Render::DIPixelProvider
			{
			public:
				virtual void WriteNextPixel(UInt32 pixel);

				UInt32 Location;
				Instances::fl_vec::Vector_uint& PixelVector;
			};

			// src: PC_PDB_2019 0x142256430 (Scaleform 4 AS3_Obj_Display_BitmapData.cpp)
			void AS3Vectoruint_DIPixelProvider::WriteNextPixel(UInt32 pixel)
			{
				PixelVector.V.Set(Location++, Value(pixel), PixelVector.GetVM().GetClassTraitsUInt());
			}
		}
	}
}
}   // namespace f4m_142256430

// @f4 0x1422566d0
namespace f4m_1422566d0 {
// src: PC_PDB_2019 0x1422566d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (members, GetSize)
    template <class T, int Id, class Sizing>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        class AvmDisplayObjContainerBase
        {
        };

        // src: PDB 1.10.155 (slots up to ToAvmDispContainerBase)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
        };

        class DisplayObjContainer;

        // src: PDB 1.10.155 (members, GetAvmObjImpl, CharToDisplayObjContainer_Unsafe)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            DisplayObjContainer* CharToDisplayObjContainer_Unsafe();

            uint8_t unknown008[0x65];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (member, GetCount)
        class DisplayList
        {
        public:
            struct DisplayEntry;

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
        };

        // src: PDB 1.10.155 (base, member, GetNumChildren)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            unsigned int GetNumChildren() const { return static_cast<unsigned int>(mDisplayList.GetCount()); }

            DisplayList mDisplayList;
        };

        inline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer_Unsafe()
        {
            return static_cast<DisplayObjContainer*>(this);
        }

        namespace AS3
        {
            // src: PDB 1.10.155 (bases' size, AddChildAt)
            class AvmInteractiveObj : public AvmDisplayObjBase
            {
            public:
                uint8_t unknown008[0x40];
            };

            // src: PDB 1.10.155 (bases, AddChildAt)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                void AddChildAt(DisplayObjectBase* ch, unsigned int index);

                uint8_t unknown048[0x8];
            };

            // src: PDB 1.10.155 (ToAvmDisplayObjContainer); forced inline, as the library declares it
            __forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* container)
            {
                if (!container)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObjContainer*>(container->GetAvmObjImpl()->ToAvmDispContainerBase());
            }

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

            // src: PDB 1.10.155 (member, operator*, operator=, SetPtr, Release)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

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

                T* pObject;
            };

            // src: PDB 1.10.155 (ErrorID, Error, throw helpers)
            class VM
            {
            public:
                enum ErrorID
                {
                    eParamRangeError = 0x7d6,
                    eNullPointerError = 0x7d7,
                    eAddObjectItselfError = 0x7e8
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d8800(const Error& error);   // VM::ThrowTypeError (src: PDB 1.10.155)
                void FUN_1420d83e0(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
                void FUN_1420d87c0(const Error& error);   // VM::ThrowRangeError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members, slot CreateStageObject)
                    class DisplayObject : public AS3::Object
                    {
                    public:
                        virtual void unknownVirtual018();
                        virtual void unknownVirtual020();
                        virtual void unknownVirtual028();
                        virtual void unknownVirtual030();
                        virtual void unknownVirtual038();
                        virtual void unknownVirtual040();
                        virtual void unknownVirtual048();
                        virtual void unknownVirtual050();
                        virtual void unknownVirtual058();
                        virtual void unknownVirtual060();
                        virtual void unknownVirtual068();
                        virtual void unknownVirtual070();
                        virtual void unknownVirtual078();
                        virtual void unknownVirtual080();
                        virtual void unknownVirtual088();
                        virtual void unknownVirtual090();
                        virtual void unknownVirtual098();
                        virtual GFx::DisplayObject* CreateStageObject();

                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (bases, addChildAt)
                    class DisplayObjectContainer : public DisplayObject
                    {
                    public:
                        void addChildAt(SPtr<DisplayObject>& result, DisplayObject* child, long index);
                    };

                    void DisplayObjectContainer::addChildAt(SPtr<DisplayObject>& result, DisplayObject* child, long index)
                    {
                        if (!child)
                        {
                            return GetVM().FUN_1420d8800(VM::Error(VM::eNullPointerError, GetVM()));
                        }
                        if (child == this)
                        {
                            return GetVM().FUN_1420d83e0(VM::Error(VM::eAddObjectItselfError, GetVM()));
                        }

                        GFx::DisplayObjContainer* container = pDispObj->CharToDisplayObjContainer_Unsafe();

                        // the child needs its stage object before it can be placed
                        if (!child->pDispObj)
                        {
                            child->CreateStageObject();
                        }

                        result = 0;
                        if (index < 0 || index > static_cast<long>(container->GetNumChildren()))
                        {
                            GetVM().FUN_1420d87c0(VM::Error(VM::eParamRangeError, GetVM()));
                        }
                        else
                        {
                            ToAvmDisplayObjContainer(container)->AddChildAt(child->pDispObj, index);
                            result = child;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422566d0

// @f4 0x1422568f0
namespace f4m_1422568f0 {
// src: PC_PDB_2019 0x1422568f0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const void*) = 0;
    virtual void* Alloc(size_t, size_t, const void*) = 0;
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

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    unsigned int GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }

    ASStringNode* SubstringNode(int start, int end) const;
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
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
class VM;
class StringManager;
class Multiname;
class AbsoluteIndex;

template <int Id>
class RefCountCollector;

namespace Instances
{
namespace fl
{
class XMLList;
}
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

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
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
// with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr& SetPtr(T* object);

    SPtr& operator=(T* object) { return SetPtr(object); }

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

public:
    T* pObject;
};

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

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}
    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
// weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
// AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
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

    Value() : Flags(0), Bonus() {}
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }

    CheckResult Convert2Int32(long& result) const;
    Value(const ASString& v);
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }

    Value& operator=(const ASString& v)
    {
        Assign(v);
        return *this;
    }

    Value& operator=(const Value& v)
    {
        Assign(v);
        return *this;
    }

    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

    void SetNull()
    {
        Release();
        SetKind(kObject);
        value = static_cast<Object*>(0);
    }

    static const Value& GetUndefined();
    CheckResult ToStringValue(StringManager& sm);

    void Assign(const ASString& v);
    void Assign(const Value& other);
    void AssignUnsafe(const Value& other);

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
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }

        operator ASStringNode*() const { return VS._1.VStr; }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();

    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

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

// src: PDB 1.10.155 (class)
class StringManager
{
};


}
}
}

namespace Scaleform
{
// src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity, GetGranularity)
struct ArrayDefaultPolicy
{
    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return false; }

    size_t Capacity;
};

// src: PDB 1.10.155 (struct, member StatId, the constructor from an id, a file name and a line)
struct AllocInfo
{
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}

    unsigned StatId;
};

// src: PDB 1.10.155 (class template, Alloc and Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    static void* Alloc(const void*, size_t size, const char*, unsigned)
    {
        AllocInfo info(StatTag, 0, 0);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* ptr)
    {
        if (ptr)
            Memory::Free(ptr);
    }
};

// src: PDB 1.10.155 (struct template, Construct, Destruct, DestructArray)
template <class T>
struct ConstructorCPP
{
    static bool IsMovable() { return false; }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, size_t count)
    {
        T* q = p + (count - 1);
        for (size_t i = 0; i < count; ++i, --q)
            q->~T();
    }
};

// src: PDB 1.10.155 (struct template, the bases)
template <class T, int StatTag>
struct AllocatorGH_CPP : public AllocatorBaseGH<StatTag>, public ConstructorCPP<T>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor, Reserve, ResizeNoConstruct)
template <class T, class AllocType, class Policy>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0) { Policy_.Capacity = 0; }
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    // sets the storage to at least the capacity (rounded to the granularity); the elements move over
    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy_.NeverShrinking() && newCapacity < Policy_.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocType::Free(Data);
                Data = 0;
            }
            Policy_.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy_.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                T* newData = static_cast<T*>(AllocType::Alloc(pheapAddr, sizeof(T) * newCapacity, 0, 0));
                size_t i, s = (Size < newCapacity) ? Size : newCapacity;
                for (i = 0; i < s; ++i)
                {
                    AllocType::Construct(&newData[i], Data[i]);
                    AllocType::Destruct(&Data[i]);
                }
                for (i = s; i < Size; ++i)
                    AllocType::Destruct(&Data[i]);
                AllocType::Free(Data);
                Data = newData;
            }
            else
            {
                Data = static_cast<T*>(AllocType::Alloc(pheapAddr, sizeof(T) * newCapacity, 0, 0));
            }
            Policy_.SetCapacity(newCapacity);
        }
    }

    // resizes the storage; elements past the new size are destroyed, none are made
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            AllocType::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy_.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy_.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    size_t Size;
    Policy Policy_;
};

// src: PDB 1.10.155 (class template, member Data, operator[], PushBack)
template <class T, int StatTag, class Policy>
class ArrayCPP
{
public:
    T& operator[](size_t index) { return Data.Data[index]; }

    // grows by one and builds the element in place
    void PushBack(const T& val)
    {
        Data.ResizeNoConstruct(this, Data.Size + 1);
        AllocatorGH_CPP<T, StatTag>::Construct(Data.Data + Data.Size - 1, val);
    }

    ArrayDataBase<T, AllocatorGH_CPP<T, StatTag>, Policy> Data;
};

namespace GFx
{
class Sprite;

namespace AS3
{
class AvmDisplayObj;
}

// src: PDB 1.10.155 (class, the timeline definition: its virtual table up to GetFrameCount; the slots before are named by their offset)
class TimelineDef
{
public:
    virtual ~TimelineDef();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual unsigned GetFrameCount() const = 0;
};

// src: PDB 1.10.155 (class, the display object base: its virtual table up to slot 0x350, the sprite flag word and the
// offset of the AVM object; the slots and members between are named by their offset)
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual void unknown010();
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
    virtual void unknown098();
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
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();

    // the sprite flag is 0x400 (a literal, the PDB lacks the enumerator)
    bool IsSprite() const { return (Flags & 0x400) != 0; }

    Sprite* CharToSprite();

    // the AVM object sits a number of words after the display object (the offset counts four-byte words)
    AS3::AvmDisplayObj* GetAvmObjImpl() { return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset); }

    unsigned char gap008[0x62];
    unsigned short Flags;
    unsigned char gap06c;
    unsigned char AvmObjOffset;
};

// src: PDB 1.10.155 (class, the interactive object: IsInPlayList and AddToOptimizedPlayList)
class InteractiveObject : public DisplayObjectBase
{
public:
    bool IsInPlayList() const;
    void AddToOptimizedPlayList();
};

// src: PDB 1.10.155 (class, GetFrameCount through pDef, GetCurrentFrame)
class Sprite : public InteractiveObject
{
public:
    virtual unsigned GetCurrentFrame() const;

    unsigned GetFrameCount() const { return pDef->GetFrameCount(); }

    unsigned char gap070[0x110 - 0x70];
    TimelineDef* pDef;
};

inline Sprite* DisplayObjectBase::CharToSprite() { return IsSprite() ? static_cast<Sprite*>(this) : 0; }

namespace AS3
{
// src: PDB 1.10.155 (class, member pDispObj and the flag byte, FUN_1420a7010)
class AvmDisplayObj
{
public:
    MemoryHeap* FUN_1420a7010() const;

    unsigned char gap000[0x18];
    InteractiveObject* pDispObj;
    unsigned char gap020[0x68 - 0x20];
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, SetNeedExecuteFrameFlag)
class AvmSprite : public AvmDisplayObj
{
public:
    // the execute-frame flag is bit 1 of the flag byte (a literal, the PDB lacks the enumerator)
    void SetNeedExecuteFrameFlag()
    {
        Flags |= 2;
        if (pDispObj->IsInPlayList())
            pDispObj->AddToOptimizedPlayList();
    }
};

inline AvmSprite* ToAvmSprite(InteractiveObject* po) { return static_cast<AvmSprite*>(po->GetAvmObjImpl()); }

namespace Instances
{
namespace fl_display
{
// src: PDB 1.10.155 (class, the movie clip: the display object pointer, the frame script table and
// CreateStageObject; the slots and members between are named by their offset)
class MovieClip
{
public:
    virtual ~MovieClip();
virtual void unknown008();
virtual void unknown010();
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
virtual void unknown098();

    virtual void CreateStageObject();

    struct FrameScript
    {
        // src: PDB 1.10.155 (struct, members Method and Frame, the constructors)
        struct Descr
        {
            Descr(unsigned f, const Value& frMethod) : Method(frMethod), Frame(f) {}
            Descr(const Descr& o) : Method(o.Method), Frame(o.Frame) {}

            Value Method;
            unsigned Frame;
        };

        void Set(MemoryHeap* pheap, unsigned frameCount, unsigned n, const Descr* pdescr);
        const Descr* Get(unsigned frameNum);
    };

    void addFrameScript(Value& result, unsigned argc, const Value* const argv);

    unsigned char gap008[0x58];
    GFx::DisplayObjectBase* pDispObj;
    unsigned char gap068[0x80 - 0x68];
    FrameScript mFrameScript;
};

void MovieClip::addFrameScript(Value& result, unsigned argc, const Value* const argv)
{
    if (!pDispObj)
        CreateStageObject();

    GFx::Sprite* pspr = pDispObj->CharToSprite();
    if (pspr)
    {
        AvmSprite* avmSpr = ToAvmSprite(pspr);
        int n = argc / 2;
        ArrayCPP<FrameScript::Descr, 2, ArrayDefaultPolicy> frames;
        for (int i = 0, k = 0; i < n; ++i)
        {
            long frameNum;
            if (!argv[k++].Convert2Int32(frameNum))
                continue;

            FrameScript::Descr fr(frameNum, argv[k++]);
            frames.PushBack(fr);
        }
        mFrameScript.Set(avmSpr->FUN_1420a7010(), pspr->GetFrameCount(), n, &frames[0]);

        const FrameScript::Descr* pd = mFrameScript.Get(pspr->GetCurrentFrame());
        if (pd)
        {
            avmSpr->SetNeedExecuteFrameFlag();
        }
    }
}
}
}
}
}
}
}   // namespace f4m_1422568f0

// @f4 0x142256b80
namespace f4m_142256b80 {
// src: PC_PDB_2019 0x142256b80 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrlen)
    inline unsigned __int64 SFstrlen(const char* str)
    {
        return strlen(str);
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor, Append, operator+=)
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            void Append(const ASString& str);
            void operator+=(const ASString& str) { Append(str); }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);

            ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0)); }
        };

        // src: PDB 1.10.155 (AlignType, slots)
        class Movie
        {
        public:
            enum AlignType
            {
                Align_Center = 0,
                Align_TopCenter = 1,
                Align_BottomCenter = 2,
                Align_CenterLeft = 3,
                Align_CenterRight = 4,
                Align_TopLeft = 5,
                Align_TopRight = 6,
                Align_BottomLeft = 7,
                Align_BottomRight = 8
            };

            virtual ~Movie();
            virtual void unknown008();
            virtual void unknown010();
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
            virtual AlignType GetViewAlignment() const = 0;
        };

        class MovieImpl : public Movie
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (members, CreateConstString)
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }

                uint8_t unknown000[0x208];
                ASStringManager* pStringManager;
            };

            // src: PDB 1.10.155 (member, GetMovieImpl)
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                uint8_t unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x2b8];
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (alignGet)
                    class Stage : public Object
                    {
                    public:
                        void alignGet(ASString& result);
                    };

                    void Stage::alignGet(ASString& result)
                    {
                        const char* letters;
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        // the letters of the stage's alignment, in the player's order
                        switch (vm.GetMovieImpl()->GetViewAlignment())
                        {
                        case MovieImpl::Align_TopCenter:
                            letters = "T";
                            break;
                        case MovieImpl::Align_BottomCenter:
                            letters = "B";
                            break;
                        case MovieImpl::Align_CenterLeft:
                            letters = "L";
                            break;
                        case MovieImpl::Align_CenterRight:
                            letters = "R";
                            break;
                        case MovieImpl::Align_TopLeft:
                            letters = "LT";
                            break;
                        case MovieImpl::Align_TopRight:
                            letters = "TR";
                            break;
                        case MovieImpl::Align_BottomLeft:
                            letters = "LB";
                            break;
                        case MovieImpl::Align_BottomRight:
                            letters = "RB";
                            break;
                        default:
                            letters = "";
                        }
                        result += GetStringManager().CreateConstString(letters);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142256b80

// @f4 0x142256ca0
namespace f4m_142256ca0 {
// src: PC_PDB_2019 0x142256ca0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetLength, GetCharAt, ToUpperNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetLength() const;
            unsigned long GetCharAt(unsigned int index) const;
            ASStringNode* ToUpperNode() const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor, ToUpper)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString ToUpper() const { return ASString(ToUpperNode()); }
        };

        // src: PDB 1.10.155 (AlignType, slot SetViewAlignment)
        class Movie
        {
        public:
            enum AlignType
            {
                Align_Center = 0,
                Align_TopCenter = 1,
                Align_BottomCenter = 2,
                Align_CenterLeft = 3,
                Align_CenterRight = 4,
                Align_TopLeft = 5,
                Align_TopRight = 6,
                Align_BottomLeft = 7,
                Align_BottomRight = 8
            };

            virtual ~Movie();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void SetViewAlignment(AlignType align) = 0;
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, GetMovieImpl)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            };

            class VM
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            class Value;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (bases, alignSet)
                    class Stage : public Object
                    {
                    public:
                        void alignSet(const Value& result, const ASString& value);
                    };

                    void Stage::alignSet(const Value& result, const ASString& value)
                    {
                        ASString alignStr = value.ToUpper();
                        unsigned long first = 0;
                        unsigned long second = 0;
                        int length = alignStr.GetLength();
                        if (length >= 1)
                        {
                            first = alignStr.GetCharAt(0);
                            if (length >= 2)
                            {
                                second = alignStr.GetCharAt(1);
                            }
                        }

                        // two letters name a corner in either order; one letter names an edge's middle
                        Movie::AlignType align;
                        if ((first == 'T' && second == 'L') || (first == 'L' && second == 'T'))
                        {
                            align = Movie::Align_TopLeft;
                        }
                        else if ((first == 'T' && second == 'R') || (first == 'R' && second == 'T'))
                        {
                            align = Movie::Align_TopRight;
                        }
                        else if ((first == 'B' && second == 'L') || (first == 'L' && second == 'B'))
                        {
                            align = Movie::Align_BottomLeft;
                        }
                        else if ((first == 'B' && second == 'R') || (first == 'R' && second == 'B'))
                        {
                            align = Movie::Align_BottomRight;
                        }
                        else if (first == 'T')
                        {
                            align = Movie::Align_TopCenter;
                        }
                        else if (first == 'B')
                        {
                            align = Movie::Align_BottomCenter;
                        }
                        else if (first == 'L')
                        {
                            align = Movie::Align_CenterLeft;
                        }
                        else if (first == 'R')
                        {
                            align = Movie::Align_CenterRight;
                        }
                        else
                        {
                            align = Movie::Align_Center;
                        }

                        static_cast<ASVM&>(GetVM()).GetMovieImpl()->SetViewAlignment(align);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142256ca0
