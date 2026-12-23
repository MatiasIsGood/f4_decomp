// src/f4staging/f4blk_142250000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1422528f0
namespace f4m_1422528f0 {
// src: PC_PDB_2019 0x1422528f0 (function name, class names)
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

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (member, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            uint8_t unknown000[0x6d];
            unsigned char AvmObjOffset;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            class VM;
            class VMAppDomain;
            class Value;
            template <int Id> class RefCountCollector;

            // src: PDB 1.10.155 (members, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>* prcc,
                                             void (*op)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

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
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, constructor, destructor, AddRef, Release, operator->, GetPtr, SetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p) : pObject(p) { AddRef(); }
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                SPtr& SetPtr(T* p);
                SPtr& operator=(T* p) { return SetPtr(p); }

                T* pObject;

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                void Release() const
                {
                    if (pObject && !(reinterpret_cast<unsigned __int64>(pObject) & 1))
                    {
                        pObject->Release();
                    }
                }
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;

            // src: PDB 1.10.155 (members, GetVM, InitInstance)
            class Object : public GASRefCountBase
            {
            public:
                virtual void InitInstance(bool extCall);

                VM& GetVM() const;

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

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits.GetPtr()->GetVM(); }

            // src: PDB 1.10.155 (members, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc = 0, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                    class Loader;
                }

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

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member, SetLoader)
                    class LoaderInfo : public fl_events::EventDispatcher
                    {
                    public:
                        void SetLoader(Loader* loader) { pLoader = loader; }

                        uint8_t unknown058[0x10];
                        SPtr<Loader> pLoader;
                    };

                    // src: PDB 1.10.155 (base, members)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (base, members)
                    class InteractiveObject : public DisplayObject
                    {
                    public:
                        uint8_t unknown070[0x8];
                    };

                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, member)
                    class Loader : public DisplayObjectContainer
                    {
                    public:
                        virtual void InitInstance(bool extCall);
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pContentLoaderInfo;
                    };
                }
            }

            // src: PDB 1.10.155 (base, members, GetAS3Obj)
            class AvmDisplayObj : public GFx::AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    Instances::fl_display::DisplayObject* obj =
                        pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    unsigned __int64 value = reinterpret_cast<unsigned __int64>(obj);
                    if (value & 1)
                    {
                        value -= 1;
                    }
                    return reinterpret_cast<Instances::fl_display::DisplayObject*>(value);
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

            // src: PDB 1.10.155 (function name)
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    void Loader::InitInstance(bool extCall)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());

                        if (!extCall)
                        {
                            SPtr<AS3::Object> loaderInfoClass =
                                vm.GetClass("flash.display.LoaderInfo", vm.GetCurrentAppDomain());
                            vm.ConstructInstance(pContentLoaderInfo, loaderInfoClass.GetPtr());
                            pContentLoaderInfo->SetLoader(this);
                            Loader::CreateStageObject();
                        }
                        else
                        {
                            if (pDispObj)
                            {
                                DisplayObject* displayObject = ToAvmDisplayObj(pDispObj)->GetAS3Obj();
                                if (displayObject && displayObject->pLoaderInfo.GetPtr())
                                {
                                    displayObject->pLoaderInfo->SetLoader(this);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422528f0

// @f4 0x142252ec0
namespace f4m_142252ec0 {
extern void* DAT_142edcc70;

namespace Scaleform {

template <typename T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {

class Traits {
public:
    void* Alloc() const;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    uint8_t pad[0xF0 - 1];
};

namespace fl {
class Object : public InstanceTraits::Traits {};
}

namespace fl_display {
class Graphics;
}
}

namespace Instances {
namespace fl {
class Object {
protected:
    Object(InstanceTraits::Traits& t);
    void* vftable;
    uint8_t pad[0x38];
};
}

namespace fl_display {
class Graphics : public fl::Object {
public:
    Graphics(InstanceTraits::Traits& t) : fl::Object(t) {
        vftable = &DAT_142edcc70;
        pDrawing = nullptr;
        pDispObj = nullptr;
    }

    void* pDrawing;
    void* pDispObj;
};
}
}

namespace InstanceTraits {
namespace fl_display {
class Graphics : public fl::Object {
public:
    static Pickable<Instances::fl_display::Graphics> MakeInstance(Graphics& t);
};

// src: PC_PDB_2019 0x142252ec0
Pickable<Instances::fl_display::Graphics> Graphics::MakeInstance(Graphics& t) {
    return Pickable<Instances::fl_display::Graphics>(new (t.Alloc()) Instances::fl_display::Graphics(t));
}
}
}

}
}
}
}   // namespace f4m_142252ec0
