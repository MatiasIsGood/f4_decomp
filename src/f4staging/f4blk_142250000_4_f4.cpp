// src/f4staging/f4blk_142250000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422541e0
namespace f4m_1422541e0 {
// src: PC_PDB_2019 0x1422541e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl
    {
    public:
        void FUN_14210ebf0();   // RefCountImpl::AddRef (src: PDB 1.10.155)
        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace GFx
    {
        class DisplayObject : public RefCountNTSImpl
        {
        };

        namespace AS3
        {
            class NotifyLoadInitC : public RefCountImpl
            {
            };
        }
    }

    // src: PDB 1.10.155 (member, operator=, conversion)
    template <>
    class Ptr<GFx::DisplayObject>
    {
    public:
        Ptr& operator=(GFx::DisplayObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::DisplayObject*() const { return pObject; }

        GFx::DisplayObject* pObject;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator=)
    template <>
    class Ptr<GFx::AS3::NotifyLoadInitC>
    {
    public:
        Ptr(const Ptr& src) : pObject(src.pObject)
        {
            if (pObject)
            {
                pObject->FUN_14210ebf0();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        Ptr& operator=(GFx::AS3::NotifyLoadInitC* p)
        {
            if (p)
            {
                p->FUN_14210ebf0();
            }
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
            pObject = p;
            return *this;
        }

        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->FUN_14210ebf0();
            }
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
            pObject = src.pObject;
            return *this;
        }

        GFx::AS3::NotifyLoadInitC* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class VM;

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                    class LoaderInfo;
                }
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl_display::DisplayObject>
            {
            public:
                SPtr& operator=(Instances::fl_display::DisplayObject* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl_display::DisplayObject* p);

                Instances::fl_display::DisplayObject* pObject;
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Instances::fl_display::LoaderInfo>
            {
            public:
                operator Instances::fl_display::LoaderInfo*() const { return pObject; }

                Instances::fl_display::LoaderInfo* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, SetUndefined, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | kind; }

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

                void SetUndefined()
                {
                    Release();
                    SetKind(kUndefined);
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                uint8_t unknown004[0x1c];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (ActionLevel, ActionEntry, ActionQueueType, InsertEmptyAction)
            class MovieRoot
            {
            public:
                enum ActionLevel
                {
                    AL_Manual = 6
                };

                struct ActionEntry
                {
                    enum EntryType
                    {
                        Entry_None = 0,
                        Entry_Event = 1,
                        Entry_Function = 2,
                        Entry_CFunction = 3
                    };

                    typedef void (*CFunctionPtr)(const ActionEntry& entry);

                    // forced inline, as the library declares it
                    __forceinline void SetAction(DisplayObject* pcharacter, Instances::fl_display::DisplayObject* pas3, CFunctionPtr func)
                    {
                        Type = Entry_CFunction;
                        pCharacter = pcharacter;
                        pAS3Obj = pas3;
                        CFunction = func;
                        Function.SetUndefined();
                        pNLoadInitCL = 0;
                    }

                    ActionEntry* pNextEntry;
                    EntryType Type;
                    Ptr<DisplayObject> pCharacter;
                    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
                    uint8_t unknown020[0x18];
                    Value Function;
                    CFunctionPtr CFunction;
                    Ptr<NotifyLoadInitC> pNLoadInitCL;
                };

                class ActionQueueType
                {
                public:
                    ActionEntry* InsertEntry(ActionLevel lvl);
                };

                ActionEntry* InsertEmptyAction(ActionLevel lvl) { return ActionQueue.InsertEntry(lvl); }

                uint8_t unknown000[0x88];
                ActionQueueType ActionQueue;
            };

            // src: PDB 1.10.155 (member)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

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

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x30];
            };

            namespace Instances
            {
                namespace fl_display
                {
                    void FUN_142250cb0(const MovieRoot::ActionEntry& entry);   // ExecuteInitEventCFunc (src: PDB 1.10.155)

                    // src: PDB 1.10.155 (member)
                    class DisplayObject : public Object
                    {
                    public:
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    class DisplayObjectContainer : public DisplayObject
                    {
                    public:
                        uint8_t unknown068[0x10];
                    };

                    // src: PDB 1.10.155 (base, member, QueueInitEvent)
                    class Loader : public DisplayObjectContainer
                    {
                    public:
                        void QueueInitEvent(GFx::DisplayObject* obj, Ptr<NotifyLoadInitC> pnLoadInitCL);

                        SPtr<LoaderInfo> pContentLoaderInfo;
                    };

                    void Loader::QueueInitEvent(GFx::DisplayObject* obj, Ptr<NotifyLoadInitC> pnLoadInitCL)
                    {
                        if (pContentLoaderInfo)
                        {
                            MovieRoot* root = static_cast<const ASVM&>(GetVM()).GetMovieRoot();
                            MovieRoot::ActionEntry* entry = root->InsertEmptyAction(MovieRoot::AL_Manual);
                            if (entry)
                            {
                                entry->SetAction(pDispObj, this, FUN_142250cb0);
                                entry->pCharacter = obj;
                                entry->pNLoadInitCL = pnLoadInitCL;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422541e0

// @f4 0x142254350
namespace f4m_142254350 {
extern void FUN_1420c6890(void* value);
extern void FUN_1420c6b30(void* value);

namespace Scaleform {
namespace Render {
struct DIPixelProvider {
    virtual ~DIPixelProvider() {}
    virtual unsigned long ReadNextPixel() = 0;
};
} // namespace Render

namespace GFx {
namespace AS3 {

struct Value {
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kLastNonRefCounted = 9
    };

    struct VU {
        union {
            uint32_t VUInt;
            uint64_t VPtr1;
        };
        uint64_t VPtr2;

        VU() {}
        explicit VU(uint32_t v) : VUInt(v) {}
    };

    uint32_t Flags;
    uint32_t Pad4;
    void* pWeakProxy;
    VU value;

    Value() : Flags(kUndefined), pWeakProxy(0) {}

    ~Value() {
        Release();
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsRefCounted() const {
        return GetKind() > kLastNonRefCounted;
    }

    bool IsWeakRef() const {
        return ((Flags >> 9) & 1) != 0;
    }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    void SetUInt32(uint32_t n) {
        Release();
        Flags = kUInt;
        value = VU(n);
    }

    uint32_t AsUInt() const {
        return value.VUInt;
    }
};

namespace Instances {
namespace fl_vec {

struct Vector_uint {
    uint8_t pad0[0x58];
    uint32_t* Data;
    uint32_t Size;

    void Get(uint32_t ind, Value& v) const {
        if (ind < Size) {
            v.SetUInt32(Data[ind]);
        }
    }
};

} // namespace fl_vec
} // namespace Instances

class AS3Vectoruint_DIPixelProvider : public Render::DIPixelProvider {
public:
    unsigned long Location;
    Instances::fl_vec::Vector_uint& PixelVector;

    // src: PC_PDB_2019 0x142254350
    virtual unsigned long ReadNextPixel();
};

unsigned long AS3Vectoruint_DIPixelProvider::ReadNextPixel() {
    Value v;
    PixelVector.Get(Location++, v);
    return v.AsUInt();
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142254350
