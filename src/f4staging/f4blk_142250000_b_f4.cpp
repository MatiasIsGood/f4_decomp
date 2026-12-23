// src/f4staging/f4blk_142250000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14225b230
namespace f4m_14225b230 {
namespace Scaleform {
    typedef uint64_t UPInt;

    class MemoryHeap;

    class RefCountVImpl {
    public:
        virtual ~RefCountVImpl();

        void AddRef();
        void Release();

        int RefCount;
    };

    template <class T>
    class Ptr {
    public:
        Ptr() : pObject(NULL) {}
        explicit Ptr(T* p) : pObject(p) {}

        ~Ptr() {
            if (pObject != NULL) {
                pObject->Release();
            }
        }

        Ptr& operator=(T* p) {
            if (p != NULL) {
                p->AddRef();
            }
            if (pObject != NULL) {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    template <class T>
    class Pickable {
    public:
        Pickable() : pV(NULL) {}
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    namespace Render {
        enum FilterType {
            Filter_Blur = 0,
            Filter_Shadow = 1,
            Filter_Glow = 2,
            Filter_Bevel = 3,
            Filter_ColorMatrix = 8,
            Filter_DisplacementMap = 10
        };

        class Filter : public RefCountVImpl {
        public:
            virtual Filter* Clone(MemoryHeap* heap = NULL) const;

            FilterType GetFilterType() const { return Type; }

            FilterType Type;
        };

        class FilterSet;
    }
}

extern "C" {
    unsigned int FUN_142328b70(const Scaleform::Render::FilterSet* filterSet);
}

namespace Scaleform {
    namespace Render {
        class FilterSet {
        public:
            const Filter* GetFilter(UPInt index) const;

            unsigned int GetFilterCount() const {
                return FUN_142328b70(this);
            }
        };
    }

    namespace GFx {
        struct ASStringNode;

        class DisplayObject {
        public:
            virtual void VFunc00();
            virtual void VFunc01();
            virtual void VFunc02();
            virtual void VFunc03();
            virtual void VFunc04();
            virtual void VFunc05();
            virtual void VFunc06();
            virtual void VFunc07();
            virtual void VFunc08();
            virtual void VFunc09();
            virtual void VFunc10();
            virtual void VFunc11();
            virtual void VFunc12();
            virtual void VFunc13();
            virtual void VFunc14();
            virtual void VFunc15();
            virtual void VFunc16();
            virtual void VFunc17();
            virtual void VFunc18();
            virtual void VFunc19();
            virtual void VFunc20();
            virtual void VFunc21();
            virtual void VFunc22();
            virtual void VFunc23();
            virtual void VFunc24();
            virtual void VFunc25();
            virtual void VFunc26();
            virtual void VFunc27();
            virtual void VFunc28();
            virtual void VFunc29();
            virtual void VFunc30();
            virtual void VFunc31();
            virtual void VFunc32();
            virtual void VFunc33();
            virtual void VFunc34();
            virtual void VFunc35();
            virtual void VFunc36();
            virtual void VFunc37();
            virtual void VFunc38();
            virtual void VFunc39();
            virtual void VFunc40();
            virtual void VFunc41();
            virtual void VFunc42();
            virtual void VFunc43();
            virtual void VFunc44();
            virtual void VFunc45();
            virtual void VFunc46();
            virtual void VFunc47();
            virtual void VFunc48();
            virtual void VFunc49();
            virtual void VFunc50();
            virtual void VFunc51();
            virtual void VFunc52();
            virtual void VFunc53();
            virtual void VFunc54();
            virtual void VFunc55();
            virtual void VFunc56();
            virtual const Render::FilterSet* GetFilters() const;
        };

        namespace AS3 {
            class VM;
            class Object;

            class CheckResult {
            public:
                CheckResult(bool r) : Result(r) {}

                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountBaseGC {
            public:
                void Release() const {
                    if ((RefCount & 0x3FFFFFu) != 0) {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                uint64_t Vtable;
                uint64_t GCNext;
                uint64_t GCPrev;
                uint64_t RCC;
                mutable unsigned int RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328> {
            };

            template <class T>
            class SPtr {
            public:
                SPtr() : pObject(NULL) {}

                ~SPtr() {
                    Release();
                }

                void Release() {
                    if (pObject != NULL) {
                        if ((reinterpret_cast<uintptr_t>(pObject) & 1u) != 0) {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1u);
                        } else {
                            pObject->Release();
                        }
                    }
                }

                SPtr& operator=(Pickable<T> v) {
                    if (v.pV != pObject) {
                        Release();
                        pObject = v.pV;
                    }
                    return *this;
                }

                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Value {
            public:
                enum Kind {
                    kNumber = 9
                };

                explicit Value(ASStringNode* p);
                static Value GetNull() { return Value(static_cast<ASStringNode*>(NULL)); }

                explicit Value(Object* v) : Flags(0), Bonus(NULL) {
                    AssignUnsafe(v);
                }

                bool IsWeakRef() const {
                    return ((Flags >> 9) & 1u) != 0;
                }

                ~Value() {
                    if (static_cast<int>(Flags & 0x1Fu) > kNumber) {
                        if (IsWeakRef()) {
                            ReleaseWeakRef();
                        } else {
                            ReleaseInternal();
                        }
                    }
                }

                void AssignUnsafe(Object* v);

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned long Flags;
                void* Bonus;
                uint64_t ValLo;
                uint64_t ValHi;
            };

            class Traits : public GASRefCountBase {
            public:
                uint64_t Slots0;
                uint64_t Slots1;
                uint64_t Slots2;
                uint64_t Slots3;
                uint64_t Slots4;
                uint64_t Slots5;
                uint64_t FirstOwnSlotInd;
                uint64_t FixedValueSlotNumber;
                uint64_t MemSize;
                uint64_t Flags;
                uint64_t TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase {
            public:
                Traits* pTraits;
                uint64_t DynAttrs;
                uint64_t ObjectData;
            };

            namespace Impl {
                class SparseArray {
                public:
                    void PushBack(const Value& v);
                };
            }

            namespace Instances {
                namespace fl {
                    class Array : public Object {
                    public:
                        void PushBack(const Value& v) {
                            SA.PushBack(v);
                        }

                        Impl::SparseArray SA;
                    };
                }

                namespace fl_filters {
                    class BitmapFilter : public Object {
                    public:
                        void SetFilterData(Render::Filter* f) {
                            FilterData = f;
                        }

                        Ptr<Render::Filter> FilterData;
                    };
                }

                namespace fl_events {
                    class EventDispatcher : public Object {
                    public:
                        uint64_t EventData0;
                        uint64_t EventData1;
                        uint64_t EventData2;
                    };
                }

                namespace fl_display {
                    class LoaderInfo;
                }
            }

            class VM {
            public:
                Pickable<Instances::fl::Array> MakeArray() const;

                CheckResult ConstructBuiltinObject(
                    SPtr<Object>& result,
                    const char* name,
                    unsigned int argc = 0,
                    const Value* argv = NULL) {
                    return constructBuiltinObject(result, name, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(
                    SPtr<Object>& result,
                    const char* name,
                    unsigned int argc,
                    const Value* argv);
            };

            namespace Instances {
                namespace fl_display {
                    class DisplayObject : public fl_events::EventDispatcher {
                    public:
                        VM& GetVM() const {
                            return *pTraits->pVM;
                        }

                        void filtersGet(SPtr<fl::Array>& result);

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        void* pReleaseProxy;
                    };
                }
            }
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// src: PC_PDB_2019 0x14225b230
void DisplayObject::filtersGet(SPtr<Instances::fl::Array>& result) {
    Pickable<Instances::fl::Array> array = GetVM().MakeArray();
    const Render::FilterSet* filters = pDispObj->GetFilters();

    if (filters == NULL || filters->GetFilterCount() == 0) {
        result = array;
        return;
    }

    for (unsigned int i = 0; i < filters->GetFilterCount(); ++i) {
        const Render::Filter* filter = filters->GetFilter(i);
        SPtr<Object> as3filter;
        const char* className = NULL;

        switch (filter->GetFilterType()) {
        case Render::Filter_Blur:
            className = "flash.filters.BlurFilter";
            break;
        case Render::Filter_Shadow:
            className = "flash.filters.DropShadowFilter";
            break;
        case Render::Filter_Glow:
            className = "flash.filters.GlowFilter";
            break;
        case Render::Filter_Bevel:
            className = "flash.filters.BevelFilter";
            break;
        case Render::Filter_ColorMatrix:
            className = "flash.filters.ColorMatrixFilter";
            break;
        case Render::Filter_DisplacementMap:
            className = "flash.filters.DisplacementMapFilter";
            break;
        default:
            array->PushBack(Value::GetNull());
            continue;
        }

        if (GetVM().ConstructBuiltinObject(as3filter, className)) {
            Ptr<Render::Filter> f(filter->Clone());
            static_cast<Instances::fl_filters::BitmapFilter*>(as3filter.GetPtr())->SetFilterData(f.GetPtr());
            array->PushBack(Value(as3filter.GetPtr()));
        }
    }

    result = array;
}
}   // namespace f4m_14225b230

// @f4 0x14225b4e0
namespace f4m_14225b4e0 {
// src: PC_PDB_2019 0x14225b4e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size) { return DAT_146577eb0->Alloc(size, 0); }
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        // takes over the reference the caller hands in
        Ptr(T& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base, slots)
        class Filter : public RefCountImpl
        {
        public:
            virtual Filter* Clone(MemoryHeap* heap) const = 0;
        };

        class BlurFilterImpl : public Filter
        {
        };

        class GlowFilter : public BlurFilterImpl
        {
        };

        class BevelFilter : public BlurFilterImpl
        {
        };

        class ShadowFilter : public BlurFilterImpl
        {
        };

        class BlurFilter : public BlurFilterImpl
        {
        };

        class ColorMatrixFilter : public Filter
        {
        };

        class DisplacementMapFilter : public Filter
        {
        };

        // src: PDB 1.10.155 (base, constructor, AddFilter, SetCacheAsBitmap, operator new and delete)
        class FilterSet : public RefCountImpl
        {
        public:
            FilterSet(Filter* filter = 0);

            void AddFilter(Filter* filter);
            void SetCacheAsBitmap(bool cache);

            void* operator new(size_t size) { return Memory::Alloc(size); }
            void operator delete(void* p) { Memory::Free(p); }

            uint8_t unknown010[0x28];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (slots)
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
            virtual void SetAcceptAnimMoves(bool accept);
            virtual bool GetCacheAsBitmap() const;
            virtual void unknown1b8();
            virtual void SetFilters(const Render::FilterSet* filters);
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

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

            const char* pData;
            uint8_t unknown008[0x10];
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

        // src: PDB 1.10.155 (base, destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* str) const { return SFstrcmp(pNode->pData, str) == 0; }
        };

        namespace AS3
        {
            class Object;

            // src: PDB 1.10.155 (members, GetMemoryHeap)
            class VM
            {
            public:
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                uint8_t unknown000[0x30];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (slots, member, GetVM)
            class Traits
            {
            public:
                virtual void unknown000();
                virtual ~Traits();
                virtual void unknown010();
                virtual void unknown018();
                virtual ASString GetName() const = 0;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown008[0x78];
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

            // src: PDB 1.10.155 (members, GetObject)
            class Value
            {
            public:
                Object* GetObject() const { return VObj; }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                Object* VObj;
                uint8_t unknown018[0x8];
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (member, At, GetSize)
                class SparseArray
                {
                public:
                    const Value& At(unsigned __int64 ind) const;
                    unsigned __int64 GetSize() const { return Length; }

                    unsigned __int64 Length;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, GetSize, At)
                    class Array : public Object
                    {
                    public:
                        unsigned __int64 GetSize() const { return SA.GetSize(); }
                        const Value& At(unsigned __int64 ind) const { return SA.At(ind); }

                        Impl::SparseArray SA;
                    };
                }

                namespace fl_filters
                {
                    // src: PDB 1.10.155 (base, member, GetFilterData)
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Render::Filter* GetFilterData() const { return FilterData; }

                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter : public BitmapFilter
                    {
                    };

                    class BevelFilter : public BitmapFilter
                    {
                    };

                    class DropShadowFilter : public BitmapFilter
                    {
                    };

                    class BlurFilter : public BitmapFilter
                    {
                    };

                    class ColorMatrixFilter : public BitmapFilter
                    {
                    };

                    class DisplacementMapFilter : public BitmapFilter
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (members, filtersSet)
                    class DisplayObject : public fl::Object
                    {
                    public:
                        void filtersSet(const Value& result, fl::Array* value);

                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    void DisplayObject::filtersSet(const Value& result, fl::Array* value)
                    {
                        Ptr<Render::FilterSet> filters = *new Render::FilterSet();

                        if (value)
                        {
                            for (unsigned __int64 i = 0; i < value->GetSize(); i++)
                            {
                                const Value& entry = value->At(i);
                                ASString className = entry.GetObject()->GetTraits().GetName();
                                // the filter kinds this player renders
                                if (className == "GlowFilter")
                                {
                                    fl_filters::GlowFilter* filter = static_cast<fl_filters::GlowFilter*>(entry.GetObject());
                                    Ptr<Render::GlowFilter> data = *static_cast<Render::GlowFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "BevelFilter")
                                {
                                    fl_filters::BevelFilter* filter = static_cast<fl_filters::BevelFilter*>(entry.GetObject());
                                    Ptr<Render::BevelFilter> data = *static_cast<Render::BevelFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "DropShadowFilter")
                                {
                                    fl_filters::DropShadowFilter* filter = static_cast<fl_filters::DropShadowFilter*>(entry.GetObject());
                                    Ptr<Render::ShadowFilter> data = *static_cast<Render::ShadowFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "BlurFilter")
                                {
                                    fl_filters::BlurFilter* filter = static_cast<fl_filters::BlurFilter*>(entry.GetObject());
                                    Ptr<Render::BlurFilter> data = *static_cast<Render::BlurFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "ColorMatrixFilter")
                                {
                                    fl_filters::ColorMatrixFilter* filter = static_cast<fl_filters::ColorMatrixFilter*>(entry.GetObject());
                                    Ptr<Render::ColorMatrixFilter> data = *static_cast<Render::ColorMatrixFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "DisplacementMapFilter")
                                {
                                    fl_filters::DisplacementMapFilter* filter = static_cast<fl_filters::DisplacementMapFilter*>(entry.GetObject());
                                    Ptr<Render::DisplacementMapFilter> data = *static_cast<Render::DisplacementMapFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                            }
                        }

                        // the cacheAsBitmap state stays as it is
                        filters->SetCacheAsBitmap(pDispObj->GetCacheAsBitmap());

                        pDispObj->SetFilters(filters);
                        pDispObj->SetAcceptAnimMoves(false);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225b4e0

// @f4 0x14225b770
namespace f4m_14225b770 {
// src: PC_PDB_2019 0x14225b770 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, virtual
// slots, the header helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* memory) { Memory::Free(memory); }
    };

    // src: PDB 1.10.155 (member, the destructor in slot 0, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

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

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountWeakSupportImpl
    {
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, Release)
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        void Release()
        {
            RefCount--;
            if (RefCount == 0)
                delete this;
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, Clear, the conversion to a pointer, operator->)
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
        Ptr(const Ptr& source)
        {
            if (source.pObject)
                source.pObject->AddRef();
            pObject = source.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }

        operator Pointee*() const { return pObject; }
        Pointee* operator->() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (member, the conversion to Ptr, GetObjectThroughProxy)
    template <class Pointee>
    class WeakPtr
    {
    public:
        operator Ptr<Pointee>() const { return Ptr<Pointee>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (then the proxy is let go) or while it is being destroyed
        Pointee* GetObjectThroughProxy() const
        {
            Pointee* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<Pointee*>(pProxy->GetObject());
                    if (object->GetRefCount() == 0)
                        object = 0;
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (the destructor in slot 0, slot 1)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        // src: PDB 1.10.155 (base)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        // src: PDB 1.10.155 (base, member, GetAvmObjImpl): the Avm object sits AvmObjOffset 32-bit words into the
        // display object
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (member)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (members, GetFocusGroup, GetFocusedCharacter and their parameter)
        class MovieImpl
        {
        public:
            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            Ptr<InteractiveObject> GetFocusedCharacter(unsigned int controllerIdx)
            {
                return Ptr<InteractiveObject>(GetFocusGroup(controllerIdx).LastFocused);
            }

        private:
            uint8_t unknown000[0x2950];
            FocusGroupDescr FocusGroups[16];
            uint8_t unknown2f50[0x4];
            unsigned char FocusGroupIndexes[16];
        };

        // src: PDB 1.10.155 (member, GetMovieImpl); the base class's range is a gap here
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (enumerators)
            enum BuiltinTraitsType
            {
                Traits_InteractiveObject = 0x12,
                Traits_DisplayObjectContainer = 0x18
            };

            // src: PDB 1.10.155 (IsDisplayObjectContainer, IsInteractiveObject and their parameter)
            inline bool IsDisplayObjectContainer(BuiltinTraitsType tt) { return tt >= Traits_DisplayObjectContainer; }

            inline bool IsInteractiveObject(BuiltinTraitsType tt)
            {
                return tt == Traits_InteractiveObject || IsDisplayObjectContainer(tt);
            }

            // src: PDB 1.10.155 (slots, member, States, Increment, Decrement, IsRefCntZero, SetState, AddRef,
            // Release, ReleaseInternal); the slots this function does not call are named by their vtable offsets, the
            // count's masks (the PDB names none) come from the game's code
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }

                // the state in the count's top bits
                void SetState(States state) const
                {
                    RefCount = (RefCount & ~(0x7ul << 28)) | ((static_cast<unsigned long>(state) & 0x7) << 28);
                }

                // in use, and no longer waiting to be finalized
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000ul;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;
                    Decrement();
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, SetPtr, operator=, operator*, GetPtr, the conversion to a pointer, Release)
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr& operator=(Pointee* object) { return SetPtr(object); }

                SPtr& SetPtr(Pointee* object)
                {
                    if (object != pObject)
                    {
                        if (object)
                            object->AddRef();
                        Release();
                        pObject = object;
                    }
                    return *this;
                }

                Pointee& operator*() const { return *pObject; }
                Pointee* GetPtr() const { return pObject; }
                operator Pointee*() const { return pObject; }

            private:
                // a pointer with its lowest bit set is not counted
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

            class VM;

            // src: PDB 1.10.155 (base, members, GetVM, GetTraitsType); the range this function does not touch is a gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

            private:
                uint8_t unknown028[0x50];
                BuiltinTraitsType TraitsType;
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (class)
            class VM
            {
            };

            // src: PDB 1.10.155 (base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl); the base class's range is a gap here
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

            private:
                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, focusGet and its parameter)
                    class Stage : public DisplayObjectContainer
                    {
                    public:
                        void focusGet(SPtr<InteractiveObject>& result);
                    };
                }
            }

            // src: PDB 1.10.155 (base, members, GetAS3Obj); the range this function does not touch is a gap
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                // the raw pointer when there is one, else the counted one, without its not-counted bit
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    Instances::fl_display::DisplayObject* object = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (reinterpret_cast<unsigned __int64>(object) & 1)
                        object = reinterpret_cast<Instances::fl_display::DisplayObject*>(
                            reinterpret_cast<unsigned __int64>(object) - 1);
                    return object;
                }

            private:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                uint8_t unknown018[0x20];
            };

            // src: PDB 1.10.155 (bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj and its parameter)
            inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // ActionScript's Stage.focus getter: the interactive object that has the focus of controller 0,
                    // or none.
                    void Stage::focusGet(SPtr<InteractiveObject>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        Ptr<GFx::InteractiveObject> focus = vm.GetMovieImpl()->GetFocusedCharacter(0);
                        if (focus)
                        {
                            DisplayObject* object = ToAvmInteractiveObj(focus)->GetAS3Obj();
                            if (object != 0 && IsInteractiveObject(object->GetTraitsType()))
                            {
                                result = static_cast<InteractiveObject*>(object);
                                return;
                            }
                        }

                        result = 0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225b770

// @f4 0x14225bac0
namespace f4m_14225bac0 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount; // +0x08

    void AddRef() const { ++RefCount; }
    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(T* p = 0) : pObject(p) {}
    Ptr(const Ptr& o) {
        if (o.pObject)
            o.pObject->AddRef();
        pObject = o.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

struct MovieDef {
    virtual ~MovieDef();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual float GetFrameRate() const; // +0x48
};

struct MovieImpl : public RefCountNTSImpl {
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual MovieDef* GetMovieDef() const; // +0x210
};

struct DisplayObj {
    char pad00[0x60];
    Ptr<MovieImpl> pMovieImpl; // +0x60

    Ptr<MovieImpl> GetMovieImpl() const {
        return pMovieImpl;
    }
};

struct Stage_14225bac0 {
    char pad00[0x60];
    DisplayObj* pDispObj; // +0x60

    MovieImpl* GetMovieImpl() const {
        return pDispObj ? static_cast<MovieImpl*>(pDispObj->GetMovieImpl()) : 0;
    }

    void frameRateGet_14225bac0(double& result);
};

void Stage_14225bac0::frameRateGet_14225bac0(double& result) {
    if (pDispObj) {
        MovieImpl* pmovie = GetMovieImpl();
        result = pmovie->GetMovieDef()->GetFrameRate();
    } else {
        result = 0.0;
    }
}

}
}   // namespace f4m_14225bac0
