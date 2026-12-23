// src/f4staging/f4blk_1421c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1421c80f0
namespace f4m_1421c80f0 {
// src: PC_PDB_2019 0x1421c80f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* chars, unsigned __int64 length) : pStr(chars), Size(length) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (members, HeapType, GetData, ToCStr, GetLength)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };

        DataDesc* GetData() const
        {
            DataDescUnion bits;
            bits.pData = pData;
            bits.HeapTypeBits = bits.HeapTypeBits & ~(unsigned __int64)HT_Mask;
            return bits.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const Elem& copyFrom) { ::new (where) Elem(copyFrom); }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, int StatId>
    struct AllocatorGH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* heapOwner, unsigned __int64 capacity);

        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 count)
        {
            unsigned __int64 currentSize = Size;
            if (count < currentSize)
            {
                if (count < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapOwner, count);
                }
            }
            else if (count > Policy.GetCapacity())
            {
                Reserve(heapOwner, count + (count >> 2));
            }
            Size = count;
        }

        Elem* Data;
        unsigned __int64 Size;
        CapacityPolicy Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayData : ArrayDataBase<Elem, ElemAllocator, CapacityPolicy>
    {
        void PushBack(const Elem& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            ElemAllocator::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack, Back)
    template <class Elem, int StatId, class CapacityPolicy>
    class Array
    {
    public:
        void PushBack(const Elem& item) { Data.PushBack(item); }
        Elem& Back() { return Data.Data[Data.Size - 1]; }

        ArrayData<Elem, AllocatorGH<Elem, StatId>, CapacityPolicy> Data;
    };

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class Elem>
    class Pickable
    {
    public:
        explicit Pickable(Elem* ptr) : pV(ptr) {}

        Elem* GetPtr() const { return pV; }

        Elem* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (layout)
        class SharedObjectVisitor
        {
        public:
            virtual ~SharedObjectVisitor();

            uint8_t unknown008[0x8];
        };

        namespace AS3
        {
            template <int StatId> class RefCountCollector;

            namespace Abc
            {
                // src: PDB 1.10.155 (enum)
                enum MultinameKind
                {
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            template <int StatId> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, Release, IsRefCntZero, Decrement)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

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

            // src: PDB 1.10.155 (member, constructors, destructor, Release, GetPtr, conversion)
            template <class Elem>
            class SPtr
            {
            public:
                SPtr(Pickable<Elem> picked) : pObject(picked.GetPtr()) {}
                ~SPtr() { Release(); }

                Elem* GetPtr() const { return pObject; }
                operator Elem*() const { return pObject; }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Elem*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Elem* pObject;
            };

            class Multiname;
            class Value;
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (base, virtual slot 3, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& name, const Value& newValue);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (members, constructor, destructor, AssignUnsafe, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                template <class Held>
                explicit Value(const SPtr<Held>& held) : Flags(kUndefined)
                {
                    AssignUnsafe(held.GetPtr());
                }
                ~Value() { Release(); }

                void AssignUnsafe(Object* obj);

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& text);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (PushBack)
                class SparseArray
                {
                public:
                    void PushBack(const Value& item);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, PushBack)
                    class Array : public Object
                    {
                    public:
                        void PushBack(const Value& item) { SA.PushBack(item); }

                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (MakeObject)
            class VM
            {
            public:
                Pickable<Instances::fl::Object> MakeObject() const;
            };

            // src: PDB 1.10.155 (base, members, Begin, PushObject)
            class ASSharedObjectLoader : public GFx::SharedObjectVisitor
            {
            public:
                virtual void Begin();
                virtual void PushObject(const String& name);

                VM* pVM;
                Instances::fl::Object* pData;
                Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
                bool bArrayIsTop;
            };

            // a new empty object goes into the array or under the given name of the object on top, then on the stack
            void ASSharedObjectLoader::PushObject(const String& name)
            {
                AS3::Object* top = ObjectStack.Back();
                SPtr<Instances::fl::Object> newObject = pVM->MakeObject();

                if (bArrayIsTop)
                {
                    Instances::fl::Array* topArray = static_cast<Instances::fl::Array*>(top);
                    topArray->PushBack(Value(newObject));
                }
                else
                {
                    top->SetProperty(Multiname(*pVM, StringDataPtr(name.ToCStr(), name.GetLength())), Value(newObject))
                        .DoNotCheck();
                }

                bArrayIsTop = false;
                ObjectStack.PushBack(newObject);
            }
        }
    }
}
}   // namespace f4m_1421c80f0

// @f4 0x1421c86f0
namespace f4m_1421c86f0 {
// src: PC_PDB_2019 0x1421c86f0

namespace Scaleform {

template <class T, int SID, class Policy>
class ArrayPOD
{
public:
    const T* GetDataPtr() const { return pData; }
    size_t GetSize() const { return Size; }

private:
    T* pData;       // 0x00
    size_t Size;    // 0x08
    Policy PolicyData;
};

struct ArrayDefaultPolicy
{
};

namespace GFx { namespace AS3 {

class ASVM;
class VMAppDomain;
class Object;
class Class;
class Value;
class RefCountBaseGC;

// A string that carries its own length, the form a class lookup takes.
struct StringDataPtr
{
    StringDataPtr(const char* str, size_t size) : pStr(str), Size(size) {}

    const char* pStr;   // 0x00
    size_t Size;        // 0x08
};

// Base of every reference-counted ActionScript object. The low 22 bits of RefCount hold
// the count, the upper bits the collector state.
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

    void* vfptr;        // 0x00
    void* unk08;        // 0x08
    void* unk10;        // 0x10
    void* unk18;        // 0x18
    unsigned RefCount;  // 0x20
    unsigned unk24;     // 0x24
};

// Common base of the trait objects; the VM pointer is the field this unit needs.
class Traits
{
public:
    void* vfptr;        // 0x00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    ASVM* pVM;          // 0x80
};

class Object : public RefCountBaseGC
{
public:
    Traits* pTraits;    // 0x28
};

class Class : public Object
{
};

// The virtual machine keeps the application domain it resolves classes in.
class ASVM
{
    unsigned char m_state[0x1a0];

public:
    VMAppDomain* pAppDomain;    // 0x1a0
};

class Value
{
public:
    unsigned Flags;     // 0x00
    uint64_t Data0;     // 0x08
    uint64_t Data1;     // 0x10
    uint64_t Data2;     // 0x18
};

void FUN_1420c6790(Object* object);

// A counted reference to an ActionScript object. The pointer's low bit marks a static
// instance, so dropping such a reference only clears the bit.
template <class T>
class SPtr
{
public:
    SPtr() : pPtr(0) {}
    SPtr(T* p) : pPtr(p) { if (pPtr) pPtr->AddRef(); }
    ~SPtr() { Release(); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

private:
    void Release()
    {
        T* p = pPtr;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pPtr = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3fffff)
            {
                p->RefCount = p->RefCount - 1;
                FUN_1420c6790(p);
            }
        }
    }

    T* pPtr;
};

namespace Instances { namespace fl_events {

class EventDispatcher : public Object
{
public:
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

}}

namespace Instances { namespace fl_net {

class URLLoader : public fl_events::EventDispatcher
{
public:
    void SetBinaryData(const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>& binaryData);

    unsigned bytesLoaded;   // 0x58
    unsigned bytesTotal;    // 0x5C
    Value data;             // 0x60
};

}}

Class* FUN_1420a2ef0(ASVM* vm, const StringDataPtr& name, VMAppDomain& appDomain);
bool FUN_1420dbef0(ASVM* vm, SPtr<Object>& instance, Object* pClass, unsigned argc, const Value* argv);
void FUN_1422a45f0(Object* byteArray, const void* pData, size_t size);
void FUN_1420812d0(Value* value, Object* object);

namespace Instances { namespace fl_net {

void URLLoader::SetBinaryData(const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>& binaryData)
{
    ASVM* vm = pTraits->pVM;

    SPtr<Class> pClass = FUN_1420a2ef0(vm, StringDataPtr("flash.utils.ByteArray", 21), *vm->pAppDomain);

    SPtr<Object> arrObj;
    if (FUN_1420dbef0(vm, arrObj, pClass, 0, 0))
    {
        FUN_1422a45f0(arrObj.GetPtr(), binaryData.GetDataPtr(), binaryData.GetSize());
        FUN_1420812d0(&data, arrObj.GetPtr());
    }
}

}}

}}}
}   // namespace f4m_1421c86f0

// @f4 0x1421c8ab0
namespace f4m_1421c8ab0 {
// src: PC_PDB_2019 0x1421c8ab0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* str);

            ASString CreateString(const char* str) { return ASString(CreateStringNode(str)); }
        };

        // src: PDB 1.10.155 (members, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* str) const { return pStringManager->CreateString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            class VM;
            class VMAppDomain;
            class WeakProxy;

            // src: PDB 1.10.155 (member, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                    {
                        return;
                    }
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            protected:
                uint8_t unknown000[0x20];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, constructor, destructor, AddRef, Release, GetPtr, operator->, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p = 0) : pObject(p) { AddRef(); }
                ~SPtr() { Release(); }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;

            // src: PDB 1.10.155 (members, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const;

                uint8_t unknown024[0x4];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown024[0x5c];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits->GetVM(); }

            // src: PDB 1.10.155 (members, KindType, constructor, destructor, operator=, Assign, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                explicit Value(const ASString& v);
                ~Value() { Release(); }

                Value& operator=(Object* v)
                {
                    Assign(v);
                    return *this;
                }
                void Assign(Object* v);

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members, GetStringManager, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_net
                {
                    class URLVariables : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, SetVariablesDataString)
                    class URLLoader : public fl_events::EventDispatcher
                    {
                    public:
                        void SetVariablesDataString(const char* source);

                        unsigned long bytesLoaded;
                        unsigned long bytesTotal;
                        Value data;
                    };

                    // the variables class built from the text and kept as the loader's data
                    void URLLoader::SetVariablesDataString(const char* source)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());

                        SPtr<AS3::Object> varsClass = machine.GetClass("flash.net.URLVariables", machine.GetCurrentAppDomain());

                        ASString text(GetVM().GetStringManager().CreateString(source));
                        Value arg(text);
                        SPtr<URLVariables> vars;
                        if (machine.ConstructInstance(vars, varsClass, 1, &arg))
                        {
                            data = vars.GetPtr();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421c8ab0

// @f4 0x1421c8d00
namespace f4m_1421c8d00 {
namespace Scaleform
{
	typedef unsigned long UInt32;

	namespace GFx
	{
		namespace AS3
		{
			class VMAppDomain;
			class Value;
			void FUN_1420c6890(Value* v); // Value::ReleaseInternal

			namespace Instances
			{
				namespace fl_net
				{
					class Socket;
				}
			}

			class Value
			{
			public:
				enum KindType
				{
					kUndefined = 0,
					kString = 10,
					kObject = 12,
					kThunkFunction = 15
				};

				Value() : Flags(kUndefined), Bonus(0) {}
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				bool IsUndefined() const { return GetKind() == kUndefined; }
				bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
				bool IsNull() const { return (IsObject() || GetKind() == kString) && value.VP == 0; }
				bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

				void Assign(const Value& other);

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

			class VM
			{
				friend class Instances::fl_net::Socket;

			public:
				bool IsException() const { return HandleException; }
				void Throw(const Value& e)
				{
					HandleException = true;
					ExceptionObj.Assign(e);
				}
				VMAppDomain& GetFrameAppDomain() const { return *FrameAppDomain; }

			private:
				bool Construct(const char* gname, VMAppDomain& appDomain, Value& result, unsigned argc = 0, const Value* argv = 0, bool extCall = false);

				char pad00[0xa8];
				bool HandleException;
				Value ExceptionObj;
				char padD0[0x1a0 - 0xd0];
				VMAppDomain* FrameAppDomain;
			};

			class Traits
			{
			public:
				VM& GetVM() const { return *pVM; }

				char pad00[0x80];
				VM* pVM;
			};

			namespace Instances
			{
				namespace fl_events
				{
					class EventDispatcher
					{
					public:
						const Traits& GetTraits() const { return *pTraits; }
						VM& GetVM() const { return GetTraits().GetVM(); }

						char pad00[0x28];
						Traits* pTraits;
						char pad30[0x58 - 0x30];
					};
				}

				namespace fl_net
				{
					class Socket : public fl_events::EventDispatcher
					{
					protected:
						void ThrowIOError();

						UInt32 Encoding;
					};

					// src: PC_PDB_2019 0x1421c8d00 (Scaleform 4 AS3_Obj_Net_Socket.cpp)
					void Socket::ThrowIOError()
					{
						Value v;
						VM& vm = GetVM();
						vm.Construct("flash.errors.IOError", vm.GetFrameAppDomain(), v, 0, 0, true);
						if (!vm.IsException() && !v.IsNullOrUndefined())
							GetVM().Throw(v);
					}
				}
			}
		}
	}
}
}   // namespace f4m_1421c8d00
