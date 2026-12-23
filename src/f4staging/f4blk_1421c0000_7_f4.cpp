// src/f4staging/f4blk_1421c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421c70a0
namespace f4m_1421c70a0 {
// src: PC_PDB_2019 0x1421c70a0
// Socket::ExecuteSocketDataEvent: send a "socketData" progress event to the listeners.

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

enum BuiltinType
{
    AS3Builtin_socketData = 85
};

class StringManager
{
public:
    ASString GetBuiltin(BuiltinType t) const { return ASString(Builtins[t]); }

    ASStringNode* Builtins[AS3Builtin_socketData + 1];
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    char unk08[0x2d0 - 0x08];
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned int RefCount;
};

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    Traits* pTraits;
};

}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) == 0)
                pObject->Release();
        }
    }

    SPtr& SetPtr(T* p);
    SPtr& operator=(T* p) { return SetPtr(p); }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event : public fl::Object
{
public:
    char unk30[0x50 - 0x30];
    SPtr<fl::Object> Target;
};

class ProgressEvent : public Event
{
public:
    char unk58[0x60 - 0x58];
    unsigned __int64 BytesLoaded;
    unsigned __int64 BytesTotal;
};

class EventDispatcher : public fl::Object
{
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    SPtr<ProgressEvent> CreateProgressEventObject(const ASString& type);

protected:
    bool DispatchSingleEvent(Event* evt, bool inCapture);

public:
    char unk30[0x58 - 0x30];
};

}

namespace fl_net {

class Socket : public fl_events::EventDispatcher
{
public:
    void ExecuteSocketDataEvent(unsigned long bytesLoaded, unsigned long totalBytes);
};

void Socket::ExecuteSocketDataEvent(unsigned long bytesLoaded, unsigned long totalBytes)
{
    ASString evtName(GetVM().GetStringManager().GetBuiltin(AS3Builtin_socketData));
    if (HasEventHandler(evtName, false))
    {
        SPtr<fl_events::ProgressEvent> efe = CreateProgressEventObject(evtName);
        efe->Target = this;
        efe->BytesLoaded = bytesLoaded;
        efe->BytesTotal = totalBytes;
        DispatchSingleEvent(efe.GetPtr(), false);
    }
}

}
}
}
}
}
}   // namespace f4m_1421c70a0

// @f4 0x1421c7b20
namespace f4m_1421c7b20 {
extern const void* DAT_142ec7ea0[];

namespace Scaleform
{
    class String
    {
    public:
        String();

        void* pData;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            public:
                const void* const* vtable;
            };

            class Value
            {
            public:
                void Pick(Object* apObject);

                unsigned long Flags;
                void* Bonus;
                void* value[2];
            };

            class Traits
            {
            public:
                void* Alloc() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };

                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObjectBase;
                }

                namespace fl_events
                {
                    class EventDispatcher : public Object
                    {
                        friend class fl_net::SharedObjectBase;

                    protected:
                        EventDispatcher(InstanceTraits::Traits& t);

                    public:
                        void* unk08[10];
                    };
                }

                namespace fl_net
                {
                    // The dispatcher part of a SharedObject: its own vtable and the cleared data pointer.
                    class SharedObjectBase : public fl_events::EventDispatcher
                    {
                    public:
                        SharedObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t)
                        {
                            vtable = DAT_142ec7ea0;
                            pData = 0;
                        }

                        void* pData;
                    };

                    class SharedObject : public SharedObjectBase
                    {
                    public:
                        SharedObject(InstanceTraits::Traits& t) : SharedObjectBase(t) {}

                        String Name;
                        String LocalPath;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_events
                {
                    class EventDispatcher : public Traits
                    {
                    public:
                        virtual void MakeObject(Value& result, Traits& t);
                    };
                }

                namespace fl_net
                {
                    class SharedObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual void MakeObject(Value& result, Traits& t);
                    };
                }
            }
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421c7b20
void InstanceTraits::fl_net::SharedObject::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    result.Pick(new (t.Alloc()) Instances::fl_net::SharedObject(t));
}
}   // namespace f4m_1421c7b20

// @f4 0x1421c7c10
namespace f4m_1421c7c10 {
extern "C++" {
extern const void* DAT_142ec8980[];
}

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t RefCount;
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* node) : pNode(node)
    {
        pNode->RefCount++;
    }

    void operator=(const char* str);
};

struct ASStringManagerBlock64 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class ASStringManager {
public:
    ASStringManagerBlock64 unk00;
    ASStringNode EmptyStringNode;

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
};

namespace AS3 {

class Object;

class StringManager {
public:
    ASStringManagerBlock64 unk000;
    ASStringManagerBlock64 unk040;
    ASStringManagerBlock64 unk080;
    ASStringManagerBlock64 unk0c0;
    ASStringManagerBlock64 unk100;
    ASStringManagerBlock64 unk140;
    ASStringManagerBlock64 unk180;
    ASStringManagerBlock64 unk1c0;
    uint64_t unk200;
    ASStringManager* pStrMgr;

    ASString CreateEmptyString()
    {
        return ASString(pStrMgr->GetEmptyStringNode());
    }
};

class VM {
public:
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;
};

class Value {
public:
    void Pick(Object* obj);
};

class Traits {
public:
    ASStringManagerBlock64 unk00;
    ASStringManagerBlock64 unk40;
    VM* pVM;

    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
};
}

namespace fl_net {
class URLLoader : public fl_events::EventDispatcher {
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}

} // namespace InstanceTraits

class Object {
public:
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    InstanceTraits::Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;

    StringManager& GetStringManager() const
    {
        return *pTraits->pVM->pStringManager;
    }
};

namespace Instances {

namespace fl_events {
class EventDispatcher : public Object {
protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_net {
class URLLoader : public fl_events::EventDispatcher {
public:
    uint64_t unk58;
    uint32_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    ASString DataFormat;

    URLLoader(InstanceTraits::Traits& t)
        : fl_events::EventDispatcher(t)
        , unk58((vtable = DAT_142ec8980, 0))
        , unk60(0)
        , unk68(0)
        , DataFormat(GetStringManager().CreateEmptyString())
    {
        DataFormat = "text";
    }
};

template <class T>
class Pickable {
public:
    explicit Pickable(T* object) : pObject(object) {}

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};
}

} // namespace Instances

namespace InstanceTraits {
namespace fl_net {

inline Instances::fl_net::Pickable<Instances::fl_net::URLLoader> MakeInstance(InstanceTraits::Traits& trait)
{
    typedef Instances::fl_net::URLLoader Loader;
    return Instances::fl_net::Pickable<Loader>(::new (trait.Alloc()) Loader(trait));
}

// src: PC_PDB_2019 0x1421c7c10
void URLLoader::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    result.Pick(MakeInstance(t).GetPtr());
}

} // namespace fl_net
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c7c10

// @f4 0x1421c7e70
namespace f4m_1421c7e70 {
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

            // src: PDB 1.10.155 (MakeArray)
            class VM
            {
            public:
                Pickable<Instances::fl::Array> MakeArray() const;
            };

            // src: PDB 1.10.155 (base, members, Begin, PushObject)
            class ASSharedObjectLoader : public GFx::SharedObjectVisitor
            {
            public:
                virtual void Begin();
                virtual void PushArray(const String& name);

                VM* pVM;
                Instances::fl::Object* pData;
                Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
                bool bArrayIsTop;
            };

            // src: PC_PDB_2019 0x1421c7e70
            // a new empty array goes into the array or under the given name of the object on top, then on the stack
            void ASSharedObjectLoader::PushArray(const String& name)
            {
                AS3::Object* top = ObjectStack.Back();
                SPtr<Instances::fl::Array> newObject = pVM->MakeArray();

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

                bArrayIsTop = true;
                ObjectStack.PushBack(newObject);
            }
        }
    }
}
}   // namespace f4m_1421c7e70
