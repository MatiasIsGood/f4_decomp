// src/f4staging/f4blk_1420c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420c1160
namespace f4m_1420c1160 {
// src: PC_PDB_2019 0x1420c1160 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, the destructor in slot 0)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    // src: PDB 1.10.155 (member, the constructor from a pointer, destructor, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* object)
        {
            if (object)
                object->AddRef();
            pObject = object;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Element, int Id, class Sizing>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Element& operator[](unsigned __int64 position) const { return Data[position]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    namespace GFx
    {
        class DisplayObject;
        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (base, members, IsScriptableObject, CharToScriptableObject, GetAvmObjImpl): the Avm
        // object sits AvmObjOffset 32-bit words into the display object; the ranges this function does not touch are
        // gaps, and the scriptable bit (the PDB names no masks) comes from the game's code
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            bool IsScriptableObject() const { return (Flags & 0x100) != 0; }
            DisplayObject* CharToScriptableObject();

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown010[0x5a];
            unsigned short Flags;
            uint8_t unknown06c[0x1];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        inline DisplayObject* DisplayObjectBase::CharToScriptableObject()
        {
            return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
        }

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (members, the nested DisplayEntry, GetCount, GetDisplayObject, GetCurModId,
        // FindDisplayIndex and its parameter); the range this function does not touch is a gap
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

            private:
                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const
            {
                return DisplayObjectArray[index].GetDisplayObject();
            }
            unsigned GetCurModId() const { return ModId; }

            __int64 FindDisplayIndex(const DisplayObjectBase* ch) const;

        private:
            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            uint8_t unknown018[0x10];
            unsigned short ModId;
        };

        // src: PDB 1.10.155 (base, member, GetNumChildren, GetDisplayList); the range this function does not touch is
        // a gap
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            unsigned GetNumChildren() const { return (unsigned)mDisplayList.GetCount(); }
            const DisplayList& GetDisplayList() const { return mDisplayList; }

        private:
            uint8_t unknown070[0x68];
            DisplayList mDisplayList;
        };

        // src: PDB 1.10.155 (the destructor in slot 0); the other slots are named by their vtable offsets
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class Event;
                }
            }

            // src: PDB 1.10.155 (base, member, virtual slot 18 PropagateEvent and its parameters); the slots this
            // function does not call are named by their vtable offsets, the range it does not touch is a gap
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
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
                virtual void PropagateEvent(const Instances::fl_events::Event& evtProto, bool inclChildren = true);

            protected:
                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
            };

            // src: PDB 1.10.155 (base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            };

            // src: PDB 1.10.155 (base, GetDisplayObjContainer, PropagateEvent)
            class AvmDisplayObjContainer : public AvmInteractiveObj
            {
            public:
                DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<DisplayObjContainer*>(pDispObj); }

                virtual void PropagateEvent(const Instances::fl_events::Event& evtProto, bool inclChildren = true);
            };

            // src: PDB 1.10.155 (ToAvmDisplayObj and its parameter)
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // The event for this container, then, when asked, for each of its children in display order. A child's
            // handler may change the display list: the walk then goes on from the current child's new place, and ends
            // when the current child is gone.
            void AvmDisplayObjContainer::PropagateEvent(const Instances::fl_events::Event& evtProto, bool inclChildren)
            {
                AvmInteractiveObj::PropagateEvent(evtProto);

                if (inclChildren)
                {
                    DisplayObjContainer* container = GetDisplayObjContainer();
                    unsigned position;
                    const DisplayList& list = container->GetDisplayList();

                    for (position = 0; position < container->GetNumChildren(); ++position)
                    {
                        Ptr<DisplayObjectBase> current = list.GetDisplayObject(position);
                        AvmDisplayObj* script = ToAvmDisplayObj(list.GetDisplayObject(position)->CharToScriptableObject());
                        unsigned modification = list.GetCurModId();
                        script->PropagateEvent(evtProto);
                        if (list.GetCurModId() != modification)
                        {
                            __int64 found = list.FindDisplayIndex(current);
                            if (found < 0)
                                break;

                            position = unsigned(found);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1420c1160

// @f4 0x1420c1f60
namespace f4m_1420c1f60 {
namespace Scaleform {
namespace Render {
struct ComplexFill;
}
}
void FUN_14210ebf0(Scaleform::Render::ComplexFill* fill);

namespace Scaleform {
template<class T> struct Ptr {
    T* pObject;
    Ptr(const Ptr& other) {
        if (other.pObject) FUN_14210ebf0(other.pObject);
        pObject = other.pObject;
    }
};
namespace Render {
struct FillStyleType {
    unsigned long Color;
    Ptr<ComplexFill> pFill;
};
}
template<class T, int Stat> struct AllocatorLH {};
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, class Alloc, class Policy> struct ArrayDataBase {
    T* Data;
    size_t Size;
    Policy policy;
    void ResizeNoConstruct(const void* heapAddress, size_t size);
};
template<class T, class Alloc, class Policy> struct ArrayData : ArrayDataBase<T, Alloc, Policy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        new (this->Data + this->Size - 1) T(val);
    }
};
// src: PC_PDB_2019 0x1420c1f60
template void ArrayData<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy>::PushBack(const Render::FillStyleType&);
}
}   // namespace f4m_1420c1f60
