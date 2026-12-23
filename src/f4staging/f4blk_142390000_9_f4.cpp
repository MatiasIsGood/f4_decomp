// src/f4staging/f4blk_142390000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142399270
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142399270 {
#define SF_NOVTABLE __declspec(novtable)

// vftables of Bundle, UserDataPrimitive (two parts) and its interface base (unnamed in the symbol map)
extern const void* const DAT_142f00910[];
extern const void* const DAT_142f00880[];
extern const void* const DAT_142f00888[];
extern const void* const DAT_142eeb0a8[];

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void FUN_14210ead0(void* pthis);
// Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore (unnamed in the symbol map)
void FUN_14210eae0(void* pthis);

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace Render
    {
        class UserDataState : public RefCountVImpl
        {
        };

        // stand-ins for the bases of UserDataPrimitive: their destructors only reset vftables / run the core destructor
        struct UserDataPrimitiveCore
        {
            ~UserDataPrimitiveCore() { FUN_14210ead0(this); }

            const void* const* vfptr;
            int RefCount;
        };

        struct UserDataPrimitiveNotify
        {
            ~UserDataPrimitiveNotify() { vfptr = DAT_142eeb0a8; }

            const void* const* vfptr;
        };

        struct UserDataPrimitive : public UserDataPrimitiveCore, public UserDataPrimitiveNotify
        {
            ~UserDataPrimitive()
            {
                UserDataPrimitiveCore::vfptr = DAT_142f00880;
                UserDataPrimitiveNotify::vfptr = DAT_142f00888;
            }

            Ptr<UserDataState> pData;
        };

        class SF_NOVTABLE BundleCore
        {
        public:
            virtual ~BundleCore() { FUN_14210eae0(this); }

            int RefCount;
        };

        class SF_NOVTABLE Bundle : public BundleCore
        {
        public:
            struct BundleEntry;
            struct EntryArray
            {
                ~EntryArray()
                {
                    BundleEntry** p = Data + Size - 1;
                    for (unsigned __int64 i = Size; i; --i, --p)
                        p->~PtrT();
                    DAT_146577eb0->Free(Data);
                }
                typedef BundleEntry* PtrT;

                BundleEntry** Data;
                unsigned __int64 Size;
                unsigned __int64 Capacity;
            };

            virtual ~Bundle() { *reinterpret_cast<const void* const**>(this) = DAT_142f00910; }

            EntryArray Entries;
            void* unk28[2];
        };

        class SF_NOVTABLE UserDataBundle : public Bundle
        {
        public:
            virtual ~UserDataBundle();

            UserDataPrimitive Prim;
        };

        // src: PC_PDB_2019 0x142399270
        UserDataBundle::~UserDataBundle()
        {
        }
    }
}
}   // namespace f4m_142399270
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142399940
namespace f4m_142399940 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unk08();
        virtual void unk10();
        virtual void unk18();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;
extern void* DAT_142f00910[];  // Scaleform::Render::Bundle vftable

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;  // 08
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        static void checkInvalidDelete(RefCountNTSImpl*) {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        void operator delete(void* p)
        {
            Base::checkInvalidDelete((Base*)p);
            Memory::Free(p);
        }
    };

    template <class C, int Stat>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
    {
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template <class T>
    class ArrayLH_POD
    {
    public:
        ~ArrayLH_POD() { Memory::Free(Data); }

        T* Data;
        size_t Size;
        size_t Capacity;
    };

    namespace Render
    {
        class BundleEntry;

        class FilterSet : public RefCountVImpl
        {
        };

        class CacheablePrimitive
        {
        public:
            virtual ~CacheablePrimitive();

            uint64_t uiUnk08[9];  // 08
        };

        class FilterPrimitive : public CacheablePrimitive
        {
        public:
            Ptr<FilterSet> Filters;  // 50
        };

        // Bundle's own destructor (a vftable store, then its members and base) is written out in the
        // scalar deleting destructor below; its vftable is only known by address.
        class Bundle : public RefCountBaseNTS<Bundle, 0>
        {
        public:
            ArrayLH_POD<BundleEntry*> Entries;  // 10
            BundleEntry* pTop;                  // 28
            bool NeedUpdate;                    // 30
        };

        class FilterBundle : public Bundle
        {
        public:
            void* FUN_142399940(unsigned int flags);

            FilterPrimitive Prim;  // 38
        };

        // src: PC_PDB_2019 0x142399940
        // Q14: the compiler-generated scalar deleting destructor, written by hand.
        void* FilterBundle::FUN_142399940(unsigned int flags)
        {
            Prim.FilterPrimitive::~FilterPrimitive();
            *reinterpret_cast<void**>(this) = DAT_142f00910;  // Q14: ~Bundle's vftable store, written by hand
            Entries.~ArrayLH_POD();
            this->RefCountNTSImplCore::~RefCountNTSImplCore();
            if (flags & 1)
                operator delete(this);
            return this;
        }
    }
}
}   // namespace f4m_142399940
