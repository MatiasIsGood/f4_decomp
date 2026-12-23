// src/f4staging/f4blk_142200000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142209110
namespace f4m_142209110 {
// Scaleform::AmpMovieObjectDesc vftable
extern const void* const DAT_142eaf370[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, UPInt align);
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}

        void AddRef();
        // the out-of-line release reached here has no symbol-map name
        void FUN_14210ec90();
        void Release() { FUN_14210ec90(); }
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2>
    class ArrayLH
    {
    public:
        ArrayLH() { Data.Data = 0; Data.Size = 0; Data.Policy.Capacity = 0; }

        UPInt GetSize() const { return Data.Size; }
        void PushBack(const T& val)
        {
            Data.ResizeNoConstruct(&Data, Data.Size + 1);
            ::new (&Data.Data[Data.Size - 1]) T(val);
        }

        ArrayDataBase<T, AllocatorLH<T, SID>, ArrayDefaultPolicy> Data;
    };

    class String
    {
    public:
        void operator=(const char* pstr);

        void* pData;
    };

    class StringLH : public String
    {
    public:
        StringLH();
        using String::operator=;
    };

    class AmpMovieObjectDesc;

    // The AmpMovieObjectDesc vftable (DAT_142eaf370, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<AmpMovieObjectDesc, 2>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142eaf370;
    }

    class __declspec(novtable) AmpMovieObjectDesc : public RefCountBase<AmpMovieObjectDesc, 2>
    {
    public:
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* heap);

        StringLH Name;
        ArrayLH<Ptr<AmpMovieObjectDesc> > Children;
    };

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* unk08[2];
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class DisplayObject;
        class DisplayObjContainer;

        // stand-in: only the flags are reached here
        class DisplayObjectBase
        {
        public:
            enum
            {
                Mask_DisplayObject = 0x100,
                Mask_DisplayObjContainer = 0x200
            };

            bool IsDisplayObject() const { return (Flags & Mask_DisplayObject) != 0; }
            bool IsDisplayObjContainer() const { return (Flags & Mask_DisplayObjContainer) != 0; }
            DisplayObject* CharToDisplayObject() { return IsDisplayObject() ? reinterpret_cast<DisplayObject*>(this) : 0; }

            char unk00[0x6a];
            unsigned short Flags;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASString GetName() const;
        };

        struct DisplayEntry
        {
            DisplayObjectBase* pCharacter;
            void* unk08;
        };

        class DisplayList
        {
        public:
            UPInt GetCount() const { return Count; }
            DisplayObjectBase* GetDisplayObject(UPInt index) const { return Entries[index].pCharacter; }

            DisplayEntry* Entries;
            UPInt Count;
        };

        // stand-in: only the display list is reached here
        class DisplayObjContainer
        {
        public:
            void GetChildDescTree(AmpMovieObjectDesc* parent, MemoryHeap* heap) const;

            char unk00[0xd8];
            DisplayList mDisplayList;
        };

        // src: PC_PDB_2019 0x142209110
        void DisplayObjContainer::GetChildDescTree(AmpMovieObjectDesc* parent, MemoryHeap* heap) const
        {
            for (UPInt i = 0; i < mDisplayList.GetCount(); ++i)
            {
                DisplayObjectBase* pch = mDisplayList.GetDisplayObject(i);
                AmpMovieObjectDesc* childDesc = new (heap) AmpMovieObjectDesc();
                DisplayObject* pdo = pch->CharToDisplayObject();
                if (pdo)
                    childDesc->Name = pdo->GetName().ToCStr();
                else
                    childDesc->Name = "Unnamed";
                parent->Children.PushBack(*childDesc);
                if (pch->IsDisplayObjContainer())
                    reinterpret_cast<DisplayObjContainer*>(pch)->GetChildDescTree(childDesc, heap);
            }
        }
    }
}
}   // namespace f4m_142209110
