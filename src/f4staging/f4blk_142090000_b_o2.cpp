// src/f4staging/f4blk_142090000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14209b0b0
namespace f4m_14209b0b0 {
// src: PC_PDB_2019 0x14209b0b0 (Scaleform/GFx/AS3/AS3_All.cpp)
// AS3::FindGOTraits: looks a class name up in the global objects, newest first. When the VM already has the class
// registered, only global objects from the same ABC file are searched.

namespace Scaleform {

// src: Scaleform SDK (ArrayLH, reduced: the data and size of its ArrayData)
template <class T>
class ArrayLH
{
public:
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 index) const { return Data[index]; }

    T* Data;                  // 00
    unsigned __int64 Size;    // 08
};

namespace GFx {
namespace AS3 {

class VM;
class VMAbcFile;
class VMAppDomain;
class Multiname;

// src: Scaleform SDK (AS3::Traits, reduced)
class Traits
{
public:
    virtual ~Traits();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual VMAbcFile* GetFilePtr() const;   // 07
};

namespace ClassTraits {
// src: Scaleform SDK
class Traits : public AS3::Traits
{
};
}

namespace Instances {
namespace fl {
// src: Scaleform SDK (Instances::fl::GlobalObject, reduced)
class GlobalObject
{
public:
    const AS3::Traits& GetTraits() const { return *pTraits; }

    char unk00[0x28];
    AS3::Traits* pTraits;   // 28
};
}
}

// src: PC_PDB_2019 (AS3::VM, reduced)
class VM
{
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);
};

const ClassTraits::Traits* FindFixedTraits(VM& vm, const Traits& tr, const Multiname& mn, VMAppDomain& appDomain);

const ClassTraits::Traits* FindGOTraits(VM& vm, const ArrayLH<Instances::fl::GlobalObject*>& go, const Multiname& mn,
                                        VMAppDomain& appDomain)
{
    const ClassTraits::Traits* result = 0;
    const ClassTraits::Traits* ctr = vm.GetRegisteredClassTraits(mn, appDomain);
    VMAbcFile* file = 0;
    if (ctr)
        file = ctr->GetFilePtr();

    for (unsigned __int64 i = go.GetSize(); i > 0; --i) {
        const Traits& tr = go[i - 1]->GetTraits();
        if (ctr == 0 || file == tr.GetFilePtr()) {
            result = FindFixedTraits(vm, tr, mn, appDomain);
            if (result)
                break;
        }
    }

    return result;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14209b0b0

// @f4 0x14209b1c0
namespace f4m_14209b1c0 {
// src: PC_PDB_2019 0x14209b1c0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the non-threadsafe reference count core: the count at 0x8)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class, the non-threadsafe reference count base: AddRef inline, Release out of line)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (class, the reference count base with a weak proxy pointer at 0x10)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        virtual ~RefCountWeakSupportImpl();

        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the weak-supporting reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
    {
    public:
        virtual ~RefCountBaseWeakSupport();
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
    template <class ElemT, int Tag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ValueType;

        ElemT* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data: the size and the subscript)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }

        const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class, the base of classes that only overload operator new)
    template <int Tag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (class template, the local-heap array)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
    {
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class InteractiveObject;

        // src: PDB 1.10.155 (class template, base of the display object)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();
            virtual bool IsVerboseActionErrors() const;
        };

        // src: PDB 1.10.155 (class, bases, members Depth, pParent and Flags, the flag tests)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
        {
        public:
            // the flag masks are literals (0x10 unloaded, 0x80 interactive object, 0x1000 unloading): the PDB lacks the
            // library's enumerators
            bool IsUnloaded() const { return (Flags & 0x10) != 0; }
            bool IsUnloadQueuedUp() const { return Depth < -1; }
            bool IsUnloading() const { return (Flags & 0x1000) != 0 || IsUnloadQueuedUp(); }
            bool IsInteractiveObject() const { return (Flags & 0x80) != 0; }
            InteractiveObject* GetParent() const { return pParent; }

            ASMovieRootBase* pASRoot;
            unsigned int Id;
            int Depth;
            unsigned char unknown030[0x8];
            InteractiveObject* pParent;
            unsigned char unknown040[0x28];
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char unknown06c[0x4];
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            unsigned char unknown070[0x20];
        };

        // src: PDB 1.10.155 (class, base, members pPlayNext and pPlayPrev, IsInPlayList)
        class InteractiveObject : public DisplayObject
        {
        public:
            bool IsInPlayList() const;

            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            unsigned char unknown0a0[0x18];
            unsigned long Flags;
            unsigned char unknown0bc[0x1c];
        };

        // src: PDB 1.10.155 (class, the display list of a container: the entry array)
        class DisplayList : public NewOverrideBase<322>
        {
        public:
            struct DepthToIndexContainer;

            // src: PDB 1.10.155 (struct, one display list entry: 16 bytes)
            struct DisplayEntry
            {
                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            size_t GetCount() const { return DisplayObjectArray.GetSize(); }

            DisplayObjectBase* GetDisplayObject(size_t pos) const { return DisplayObjectArray[pos].pCharacter; }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            DepthToIndexContainer* DepthToIndexMap;
            DisplayObject* pCachedChar;
            unsigned short ModId;
            unsigned char Flags;
        };

        // src: PDB 1.10.155 (class, base, member mDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList mDisplayList;
            void* pRootNode;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, base, members pDispObj, pClassName, AppDomain and Flags; the members before
            // pDispObj are one gap)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                unsigned char unknown008[0x10];
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases, the virtual FindInsertToPlayList)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                virtual GFx::InteractiveObject* FindInsertToPlayList(GFx::InteractiveObject* ch);
            };

            // src: PC_PDB_2019 0x14209b1c0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            GFx::InteractiveObject* AvmDisplayObjContainer::FindInsertToPlayList(GFx::InteractiveObject* ch)
            {
                GFx::DisplayObjContainer* container = static_cast<GFx::DisplayObjContainer*>(pDispObj);

                if (pDispObj->IsUnloaded() || container->IsUnloading())
                    return 0;

                GFx::InteractiveObject* insertAfter = 0;

                unsigned childCount = (unsigned)container->mDisplayList.GetCount();
                if (childCount == 0)
                {
                    insertAfter = container->pPlayPrev;
                }
                else
                {
                    GFx::InteractiveObject* lastLive = 0;
                    unsigned childIdx = 0;

                    for (; childIdx < childCount; childIdx++)
                    {
                        GFx::DisplayObjectBase* entry = container->mDisplayList.GetDisplayObject(childIdx);
                        if (entry == ch)
                            break;
                        if (entry->IsInteractiveObject() && static_cast<GFx::InteractiveObject*>(entry)->IsInPlayList())
                            lastLive = static_cast<GFx::InteractiveObject*>(entry);
                    }

                    if (!lastLive)
                    {
                        insertAfter = container->pPlayPrev;
                    }
                    else
                    {
                        bool foundNext = false;
                        for (childIdx++; childIdx < childCount; childIdx++)
                        {
                            GFx::DisplayObjectBase* entry = container->mDisplayList.GetDisplayObject(childIdx);
                            if (entry->IsInteractiveObject() && static_cast<GFx::InteractiveObject*>(entry)->IsInPlayList())
                            {
                                insertAfter = static_cast<GFx::InteractiveObject*>(entry);
                                foundNext = true;
                                break;
                            }
                        }

                        if (!foundNext)
                        {
                            GFx::DisplayObjContainer* top = static_cast<GFx::DisplayObjContainer*>(pDispObj);
                            GFx::InteractiveObject* topParent = top->GetParent();
                            GFx::InteractiveObject* cursor = lastLive;
                            do
                            {
                                bool inside = false;
                                GFx::DisplayObjectBase* climb = cursor;
                                do
                                {
                                    if (climb == top)
                                    {
                                        inside = true;
                                        break;
                                    }
                                    if (climb == topParent)
                                        break;
                                    climb = climb->GetParent();
                                } while (climb);

                                if (!inside)
                                {
                                    insertAfter = cursor;
                                    break;
                                }
                                cursor = cursor->pPlayPrev;
                            } while (cursor);
                        }
                    }
                }

                return insertAfter;
            }
        }
    }
}
}   // namespace f4m_14209b1c0

// @f4 0x14209b360
namespace f4m_14209b360 {
namespace Scaleform {
namespace GFx {
class InteractiveObject;

class DisplayObjectBase {
    struct ClipState {
        unsigned ClipDepth : 16;
        unsigned Flags : 16;
    };

    enum { UnloadedBit = 4, Unloading = 0x1000 };

    const ClipState& GetClipState() const
    {
        return *reinterpret_cast<const ClipState*>(reinterpret_cast<const char*>(this) + 0x68);
    }

public:
    bool IsUnloaded() const
    {
        return (static_cast<unsigned char>(GetClipState().Flags >> UnloadedBit) & 1) != 0;
    }

    unsigned short GetUnloadingFlag() const { return GetClipState().Flags & Unloading; }

    int GetDepth() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x2c);
    }

    InteractiveObject* GetParent() const
    {
        return *reinterpret_cast<InteractiveObject* const*>(reinterpret_cast<const char*>(this) +
                                                             0x38);
    }
};

class DisplayObject : public DisplayObjectBase {};

class InteractiveObject : public DisplayObject {
public:

    InteractiveObject* GetPlayPrev() const
    {
        return *reinterpret_cast<InteractiveObject* const*>(reinterpret_cast<const char*>(this) +
                                                             0x98);
    }
};

namespace AS3 {
class AvmInteractiveObj {
    const DisplayObject* GetDisplayObject() const
    {
        return *reinterpret_cast<DisplayObject* const*>(reinterpret_cast<const char*>(this) + 0x18);
    }

public:
    virtual InteractiveObject* FindInsertToPlayList(InteractiveObject* child);
};

// src: PC_PDB_2019 0x14209b360
InteractiveObject* AvmInteractiveObj::FindInsertToPlayList(InteractiveObject* child)
{
    const DisplayObject* display = GetDisplayObject();
    if (display->IsUnloaded() || display->GetUnloadingFlag() || display->GetDepth() < -1)
        return 0;

    if (InteractiveObject* parent = child->GetParent()) {
        if (InteractiveObject* previous = parent->GetPlayPrev())
            return previous;
    }
    return 0;
}
}
}
}
}   // namespace f4m_14209b360

// @f4 0x14209b3a0
namespace f4m_14209b3a0 {
struct Node_14209b3a0 {
    uint8_t unk00[0x10];
    Node_14209b3a0* parent;   
    uint8_t unk18[0x8];
    void* unk20;              
};

struct Owner_14209b3a0 {
    uint8_t unk00[0x10];
    uint8_t* unk10;           
};

bool FUN_142250ea0(void* a, void* b, void* c);

bool FUN_14209b3a0(Owner_14209b3a0* owner, void* arg1, void* arg2)
{
    Node_14209b3a0* node = *(Node_14209b3a0**)(owner->unk10 + 0x78);
    while (true) {
        uint8_t* base = owner->unk10 + 0x70;
        uint8_t* end = base ? base - 8 : 0;
        if (node == (Node_14209b3a0*)end)
            return false;
        if (FUN_142250ea0(arg1, arg2, node->unk20))
            return true;
        node = node->parent;
    }
}
}   // namespace f4m_14209b3a0

// @f4 0x14209b6e0
namespace f4m_14209b6e0 {
// src: PC_PDB_2019 0x14209b6e0
namespace Scaleform {
template <class T> class WeakPtr { public: int ref; T* pObject; };
template <class T, int N, class P> class ArrayLH { public: T** data; size_t size; size_t capacity; };
struct ArrayDefaultPolicy {};
namespace GFx {
class DisplayObject { public: char pad0[8]; unsigned int key; };
namespace AS3 {
extern "C" { extern void* DAT_146577eb0; }
class EventChains {
private:
    unsigned __int64 FindObjectIndexInChain(ArrayLH<WeakPtr<DisplayObject>,2,ArrayDefaultPolicy>* chain, DisplayObject* obj);
};
unsigned __int64 EventChains::FindObjectIndexInChain(ArrayLH<WeakPtr<DisplayObject>,2,ArrayDefaultPolicy>* chain, DisplayObject* obj)
{
    size_t n = chain->size;
    size_t i = 0;
    struct FP { DisplayObject* p; };
    FP found;
    if (n)
    {
        do {
            WeakPtr<DisplayObject>** data = chain->data;
            found.p = 0;
            WeakPtr<DisplayObject>* p = data[i];
            WeakPtr<DisplayObject>** slot = &data[i];
            if (p)
            {
                DisplayObject* o = p->pObject;
                if (o)
                {
                    found.p = o;
                    if (o->key == 0) found.p = 0;
                }
                else
                {
                        if (--p->ref == 0)
                        {
                            void** mgr = (void**)DAT_146577eb0;
                            void*** vt = (void***)*mgr;
                            ((void (*)(void*, WeakPtr<DisplayObject>*))vt[0xC])(mgr, p);
                        }
                        *slot = 0;
                }
            }
            if (found.p == obj) return i;
        } while (++i < n);
    }
    return (unsigned __int64)-1;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14209b6e0

// @f4 0x14209bdd0
namespace f4m_14209bdd0 {
// src: PC_PDB_2019 0x14209bdd0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, helpers)
namespace Scaleform
{
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (members, GetSize, IsEmpty)
    template <class T, int Id, class Policy>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        bool IsEmpty() const { return GetSize() == 0; }

        T* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x10];
    };

    // src: PDB 1.10.155 (members)
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        T* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, GetSize, At, Back)
    template <class T, int PageBits, int Growth, int Id>
    class ArrayPagedCC
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& At(unsigned __int64 i) const { return Pages[i >> PageBits][i & ((1 << PageBits) - 1)]; }
        const T& Back() const { return At(Size - 1); }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
        uint8_t unknown028[0x88];
    };

    namespace GFx
    {
        namespace AS3
        {
            class Multiname;
            class Object;
            class VMAppDomain;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Instances
            {
                namespace fl
                {
                    class GlobalObject;
                }
            }

            // src: PDB 1.10.155 (members, GetKind, IsUndefined)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
                bool IsUndefined() const { return GetKind() == kUndefined; }

                unsigned long Flags;
                uint8_t unknown008[0x18];
            };

            // src: PDB 1.10.155 (members, operator bool, IsFound, IsAsValue, IsAsObject, GetAsValue, GetAsObject)
            class PropRef
            {
            public:
                operator bool() const { return IsFound(); }

                bool IsFound() const
                {
                    // nothing found: no owner, or a tagged pointer without its target
                    return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == nullptr) ||
                             (IsAsObject() && GetAsObject() == nullptr));
                }

                bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pValue) & 1) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pValue) & 2) != 0; }
                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~1ull); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pValue) & ~2ull); }

                union { Value* pValue; uint8_t unknown000[0x8]; };
                unsigned __int64 SlotIndex;
                Value This;
            };

            // src: PDB 1.10.155 (member)
            class CallFrame
            {
            public:
                unsigned __int64 GetScopeStackBaseInd() const { return ScopeStackBaseInd; }

                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                uint8_t unknown010[0x78];
            };

            class VM;

            void FindScopeProperty(PropRef& result, VM& vm, unsigned __int64 baseIndex,
                                   const ArrayDH<Value, 2, ArrayDefaultPolicy>& stack, const Multiname& mn);
            void FindGOProperty(PropRef& result, VM& vm,
                                const ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy>& objects,
                                const Multiname& mn, const ClassTraits::Traits* ctr);

            // src: PDB 1.10.155 (members, FindProperty, GetRegisteredClassTraits, helpers)
            class VM
            {
            public:
                void FindProperty(PropRef& result, const Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss, VMAppDomain& appDomain);
                const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);

                unsigned __int64 GetScopeStackBaseInd() const
                {
                    if (CallStack.GetSize() == 0)
                        return 0;
                    return GetCurrCallFrame().GetScopeStackBaseInd();
                }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }
                const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetScopeStack() const { return ScopeStack; }
                const ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy>& GetGlobalObjects() const
                {
                    return GlobalObjects;
                }

                uint8_t unknown000[0x88];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                uint8_t unknown0a8[0x28];
                ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
            };

            void VM::FindProperty(PropRef& result, const Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss, VMAppDomain& appDomain)
            {
                // the current scope stack first
                FindScopeProperty(result, *this, GetScopeStackBaseInd(), GetScopeStack(), mn);

                // then the saved scope
                if (!result && !ss.IsEmpty())
                    FindScopeProperty(result, *this, 0, ss, mn);

                // then the global objects
                if (!result)
                {
                    const ClassTraits::Traits* ctr = GetRegisteredClassTraits(mn, appDomain);
                    FindGOProperty(result, *this, GetGlobalObjects(), mn, ctr);
                }
            }
        }
    }
}
}   // namespace f4m_14209bdd0
