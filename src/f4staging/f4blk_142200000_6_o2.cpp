// src/f4staging/f4blk_142200000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422064c0
namespace f4m_1422064c0 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t count);

namespace Scaleform {
namespace GFx {
namespace DisplayList {

class DisplayObjectBase {
    uintptr_t _pad0;
public:
    uint32_t refCount;
};

class DisplayEntry {
public:
    DisplayObjectBase* pCharacter;
    uint32_t TreeIndex;
    uint32_t MaskTreeIndex;

    DisplayEntry& operator=(const DisplayEntry& other)
    {
        pCharacter = 0;
        pCharacter = other.pCharacter;
        if (pCharacter)
            ++pCharacter->refCount;
        TreeIndex = other.TreeIndex;
        MaskTreeIndex = other.MaskTreeIndex;
        return *this;
    }
};

}
}

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorLH {};

template <class T, class A, class P>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* oldData, size_t newCount);

    T* elems;
    size_t count;
    size_t capacity;
};

template <class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P> {
    typedef T ValueType;
};

template <class D>
struct ArrayBase {
    D Data;

    void InsertAt(size_t index, const typename D::ValueType& val);
};

}

typedef Scaleform::ArrayData<
    Scaleform::GFx::DisplayList::DisplayEntry,
    Scaleform::AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>,
    Scaleform::ArrayDefaultPolicy> DisplayEntryArrayData;

void Scaleform::ArrayBase<DisplayEntryArrayData>::InsertAt(
    size_t index, const Scaleform::GFx::DisplayList::DisplayEntry& val)
{
    // src: PC_PDB_2019 0x1422064c0
    typedef Scaleform::GFx::DisplayList::DisplayEntry Entry;

    size_t oldCount = Data.count;
    size_t newCount = oldCount + 1;
    Data.ResizeNoConstruct(this, newCount);

    if (newCount > oldCount) {
        Entry* slot = Data.elems + oldCount;
        size_t remaining = newCount - oldCount;
        if (remaining == 0)
            goto afterInit;
        do {
            if (slot) {
                slot->pCharacter = 0;
                slot->TreeIndex = 0xFFFFFFFFu;
                slot->MaskTreeIndex = 0xFFFFFFFFu;
            }
            ++slot;
        } while (--remaining);
    afterInit: ;
    }

    size_t count = Data.count;
    if (index < count - 1)
        FUN_142936d6e(Data.elems + index + 1, Data.elems + index,
                      (count - index - 1) * sizeof(Entry));

    Entry* dest = &Data.elems[index];
    if (dest)
        *dest = val;
}
}   // namespace f4m_1422064c0

// @f4 0x142206b80
namespace f4m_142206b80 {
// src: PC_PDB_2019 0x142206b80 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, helper names, layouts, base classes, enum values, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace Render
    {
        class FilterSet;

        // src: PDB 1.10.155 (enum)
        enum BlendMode
        {
            Blend_None = 0
        };

        // src: PDB 1.10.155 (size)
        class Cxform
        {
        public:
            uint8_t unknown000[0x20];
        };

        // src: PDB 1.10.155 (size)
        template <class T>
        class Matrix2x4
        {
        public:
            T unknown000[0x8];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, HasMatrix, HasCxform, HasBlendMode, HasVisibility)
        struct CharPosInfoFlags
        {
            bool HasMatrix() const { return (Flags & 0x4) != 0; }
            bool HasCxform() const { return (Flags & 0x8) != 0; }
            bool HasBlendMode() const { return (Flags & 0x80) != 0; }
            bool HasVisibility() const { return (Flags & 0x200) != 0; }

            unsigned short Flags;
        };

        // src: PDB 1.10.155 (members, HasMatrix, HasCxform, HasBlendMode, HasVisibility)
        class CharPosInfo
        {
        public:
            bool HasMatrix() const { return Flags.HasMatrix(); }
            bool HasCxform() const { return Flags.HasCxform(); }
            bool HasBlendMode() const { return Flags.HasBlendMode(); }
            bool HasVisibility() const { return Flags.HasVisibility(); }

            Render::Cxform ColorTransform;
            Render::Matrix2x4<float> Matrix_1;
            Ptr<Render::FilterSet> pFilters;
            float Ratio;
            int Depth;
            uint8_t unknown050[0x12];
            CharPosInfoFlags Flags;
            unsigned char BlendMode;
            unsigned char Visible;
            uint8_t unknown066[0xa];
        };

        // src: PDB 1.10.155 (base, members, Mask_MarkedForRemove, MarkForRemove, ClearMarkForRemove, GetDepth, SetCxform, virtual slots)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            enum FlagMasks
            {
                Mask_MarkedForRemove = 0x40
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void SetMatrix(const Render::Matrix2x4<float>& m);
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
            virtual void SetBlendMode(Render::BlendMode blend);
            virtual void unknownVirtual088();
            virtual void SetRatio(float ratio);
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual bool GetAcceptAnimMoves() const;
            virtual bool GetContinueAnimationFlag() const;
            virtual void SetAcceptAnimMoves(bool accept);
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void SetFilters(const Render::FilterSet* filters);
            virtual void unknownVirtual1c8();
            virtual void SetVisible(bool visible);

            int GetDepth() const { return Depth; }
            void SetCxform(const Render::Cxform& cx);
            void MarkForRemove(bool remove)
            {
                if (remove)
                {
                    Flags |= Mask_MarkedForRemove;
                }
                else
                {
                    Flags &= ~Mask_MarkedForRemove;
                }
            }
            void ClearMarkForRemove() { MarkForRemove(false); }

            uint8_t unknown018[0x14];
            int Depth;
            uint8_t unknown030[0x3a];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (DisplayEntry and its members and helpers, members, FindDisplayIndex, InsertIntoRenderTree)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
                void ClearMarkForRemove() { GetDisplayObject()->ClearMarkForRemove(); }
                bool IsInRenderTree() const { return TreeIndex != ~0u; }

                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 FindDisplayIndex(int depth) const;
            void MoveDisplayObject(DisplayObjectBase* owner, const CharPosInfo& pos);

        private:
            void InsertIntoRenderTree(DisplayObjectBase* owner, unsigned __int64 index);

        public:
            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            void* DepthToIndexMap;
            void* pCachedChar;
            unsigned short ModId;
            unsigned char Flags;
        };

        void DisplayList::MoveDisplayObject(DisplayObjectBase* owner, const CharPosInfo& pos)
        {
            const int wantedDepth = pos.Depth;
            const unsigned __int64 count = DisplayObjectArray.GetSize();
            const unsigned __int64 slot = FindDisplayIndex(wantedDepth);
            if (slot >= count)
            {
                return;
            }

            DisplayEntry& entry = DisplayObjectArray[slot];
            DisplayObjectBase* object = entry.GetDisplayObject();
            if (object->GetDepth() != wantedDepth)
            {
                return;
            }

            ++ModId;
            // the object stays: it is no longer to be removed
            entry.ClearMarkForRemove();
            if (!entry.IsInRenderTree())
            {
                InsertIntoRenderTree(owner, slot);
            }

            // an object that scripts have taken over ignores the timeline unless it asks to continue
            if (!object->GetAcceptAnimMoves())
            {
                if (!object->GetContinueAnimationFlag())
                {
                    return;
                }
                object->SetAcceptAnimMoves(true);
            }

            if (pos.HasCxform())
            {
                object->SetCxform(pos.ColorTransform);
            }
            if (pos.HasMatrix())
            {
                object->SetMatrix(pos.Matrix_1);
            }
            if (pos.HasBlendMode())
            {
                object->SetBlendMode(static_cast<Render::BlendMode>(pos.BlendMode));
            }
            if (pos.HasVisibility())
            {
                object->SetVisible(pos.Visible != 0);
            }
            object->SetFilters(pos.pFilters.GetPtr());
            object->SetRatio(pos.Ratio);
        }
    }
}
}   // namespace f4m_142206b80

// @f4 0x142206ce0
namespace f4m_142206ce0 {
namespace Scaleform {

struct RefCountNTSImpl
{
    virtual ~RefCountNTSImpl();
    void Release() const throw();
    int RefCount;                       // 0x08
    void AddRef() { ++RefCount; }
};

namespace GFx {

class EventId;

class DisplayObject : public RefCountNTSImpl
{
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual bool CanPropagateKey();     // 0x1d8
    virtual void w60();
    virtual void w61();
    virtual void w62();
    virtual void w63();
    virtual void w64();
    virtual void w65();
    virtual void w66();
    virtual void w67();
    virtual void w68();
    virtual void w69();
    virtual void w70();
    virtual void w71();
    virtual void w72();
    virtual void w73();
    virtual void w74();
    virtual void w75();
    virtual void w76();
    virtual void w77();
    virtual void w78();
    virtual void w79();
    virtual void w80();
    virtual void w81();
    virtual void w82();
    virtual void w83();
    virtual void w84();
    virtual void w85();
    virtual void w86();
    virtual void w87();
    virtual void w88();
    virtual void w89();
    virtual void w90();
    virtual void w91();
    virtual void w92();
    virtual void w93();
    virtual void w94();
    virtual void w95();
    virtual void w96();
    virtual void w97();
    virtual void w98();
    virtual void w99();
    virtual void w100();
    virtual void PropagateKeyEvent(const EventId& id, int* pkeyMask);   // 0x328

    char pad10[0x6a - 0x10];
    uint16_t Flags6a;                   // 0x6a
    bool F() const { return ((Flags6a >> 7) & 1) == 1; }
};

struct DisplayEntry
{
    DisplayObject* pCharacter;
    void* pOther;
};

class DisplayList
{
public:
    void PropagateKeyEvent(const EventId& id, int* pkeyMask);

    DisplayEntry* Data;                 // 0x00
    uint64_t Size;                      // 0x08
    uint64_t Policy;
};

// src: PC_PDB_2019 0x142206ce0
void DisplayList::PropagateKeyEvent(const EventId& id, int* pkeyMask)
{
    for (uint64_t i = 0; i < Size; i++)
    {
        DisplayObject* ch = Data[i].pCharacter;
        if (ch)
            ch->AddRef();
        if (ch->CanPropagateKey() && ch->F())
            ch->PropagateKeyEvent(id, pkeyMask);
        ch->Release();
    }
}

}}
}   // namespace f4m_142206ce0

// @f4 0x142206d80
namespace f4m_142206d80 {
// src: PC_PDB_2019 0x142206d80 (Scaleform::GFx::DisplayList::PropagateMouseEvent, GFx/GFx_DisplayList.cpp): walks the
// display list back to front and passes the mouse event to each visible interactive object.

namespace Scaleform
{
	typedef __int64 SPInt;
	typedef unsigned __int64 UPInt;

	namespace GFx
	{
		// src: PC_PDB_2019 (EventId, reduced)
		class EventId;

		// src: Scaleform (GFx/GFx_DisplayObject.h, reduced to the virtual slots used here)
		class DisplayObjectBase
		{
		public:
			virtual void VirtualSlot00();
			virtual void VirtualSlot01();
			virtual void VirtualSlot02();
			virtual void VirtualSlot03();
			virtual void VirtualSlot04();
			virtual void VirtualSlot05();
			virtual void VirtualSlot06();
			virtual void VirtualSlot07();
			virtual void VirtualSlot08();
			virtual void VirtualSlot09();
			virtual void VirtualSlot10();
			virtual void VirtualSlot11();
			virtual void VirtualSlot12();
			virtual void VirtualSlot13();
			virtual void VirtualSlot14();
			virtual void VirtualSlot15();
			virtual void VirtualSlot16();
			virtual void VirtualSlot17();
			virtual void VirtualSlot18();
			virtual void VirtualSlot19();
			virtual void VirtualSlot20();
			virtual void VirtualSlot21();
			virtual void VirtualSlot22();
			virtual void VirtualSlot23();
			virtual void VirtualSlot24();
			virtual void VirtualSlot25();
			virtual void VirtualSlot26();
			virtual void VirtualSlot27();
			virtual void VirtualSlot28();
			virtual void VirtualSlot29();
			virtual void VirtualSlot30();
			virtual void VirtualSlot31();
			virtual void VirtualSlot32();
			virtual void VirtualSlot33();
			virtual void VirtualSlot34();
			virtual void VirtualSlot35();
			virtual void VirtualSlot36();
			virtual void VirtualSlot37();
			virtual void VirtualSlot38();
			virtual void VirtualSlot39();
			virtual void VirtualSlot40();
			virtual void VirtualSlot41();
			virtual void VirtualSlot42();
			virtual void VirtualSlot43();
			virtual void VirtualSlot44();
			virtual void VirtualSlot45();
			virtual void VirtualSlot46();
			virtual void VirtualSlot47();
			virtual void VirtualSlot48();
			virtual void VirtualSlot49();
			virtual void VirtualSlot50();
			virtual void VirtualSlot51();
			virtual void VirtualSlot52();
			virtual void VirtualSlot53();
			virtual void VirtualSlot54();
			virtual void VirtualSlot55();
			virtual void VirtualSlot56();
			virtual void VirtualSlot57();
			virtual void VirtualSlot58();
			virtual bool IsInteractiveObject() const;   // slot 59
		};

		// src: Scaleform (GFx/GFx_InteractiveObject.h, reduced)
		class InteractiveObject : public DisplayObjectBase
		{
		public:
			virtual void VirtualSlot60();
			virtual void VirtualSlot61();
			virtual void VirtualSlot62();
			virtual void VirtualSlot63();
			virtual void VirtualSlot64();
			virtual void VirtualSlot65();
			virtual void VirtualSlot66();
			virtual void VirtualSlot67();
			virtual void VirtualSlot68();
			virtual void VirtualSlot69();
			virtual void VirtualSlot70();
			virtual void VirtualSlot71();
			virtual void VirtualSlot72();
			virtual void VirtualSlot73();
			virtual void VirtualSlot74();
			virtual void VirtualSlot75();
			virtual void VirtualSlot76();
			virtual void VirtualSlot77();
			virtual void VirtualSlot78();
			virtual void VirtualSlot79();
			virtual void VirtualSlot80();
			virtual void VirtualSlot81();
			virtual void VirtualSlot82();
			virtual void VirtualSlot83();
			virtual void VirtualSlot84();
			virtual void VirtualSlot85();
			virtual void VirtualSlot86();
			virtual void VirtualSlot87();
			virtual void VirtualSlot88();
			virtual void VirtualSlot89();
			virtual void VirtualSlot90();
			virtual void VirtualSlot91();
			virtual void VirtualSlot92();
			virtual void VirtualSlot93();
			virtual void VirtualSlot94();
			virtual void VirtualSlot95();
			virtual void VirtualSlot96();
			virtual void VirtualSlot97();
			virtual void VirtualSlot98();
			virtual void PropagateMouseEvent(const EventId& id);   // slot 99

			enum { Mask_Visible = 0x80 };

			bool GetVisible() const { return (Flags & Mask_Visible) != 0; }

			char Unk08[0x62];
			unsigned short Flags;         // 6a
		};

		// src: PC_PDB_2019 (DisplayList)
		class DisplayList
		{
		public:
			struct DisplayEntry
			{
				DisplayObjectBase* pCharacter;   // 00 Ptr<DisplayObjectBase>
				UPInt Depth;                     // 08
			};

			UPInt GetCount() const { return DisplayObjectArray.Size; }
			DisplayObjectBase* GetDisplayObject(UPInt index) const { return DisplayObjectArray.Data[index].pCharacter; }

			void PropagateMouseEvent(const EventId& id);

			struct
			{
				DisplayEntry* Data;   // 00
				UPInt Size;           // 08
				UPInt Policy;         // 10
			} DisplayObjectArray;
		};

		void DisplayList::PropagateMouseEvent(const EventId& id)
		{
			for (SPInt i = (SPInt)GetCount() - 1; i >= 0; i--)
			{
				DisplayObjectBase* ch = GetDisplayObject(i);
				if (ch->IsInteractiveObject())
				{
					InteractiveObject* pch = static_cast<InteractiveObject*>(ch);
					if (pch->GetVisible())
						pch->PropagateMouseEvent(id);
					if (i >= (SPInt)GetCount())
						i = GetCount();
				}
			}
		}
	}
}
}   // namespace f4m_142206d80

// @f4 0x142206e20
namespace f4m_142206e20 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
class DisplayList
{
public:
    struct DepthToIndexMapElem
    {
        int Depth;
        unsigned int Index;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142206e20
template <>
void ArrayData<Scaleform::GFx::DisplayList::DepthToIndexMapElem, AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::DisplayList::DepthToIndexMapElem const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_142206e20

// @f4 0x142206ea0
namespace f4m_142206ea0 {
void* FUN_142936d6e(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const throw();
};

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorLH {};

namespace GFx { namespace DisplayList {
    class DisplayEntry {
    public:
        ~DisplayEntry() throw() { if (pCharacter) pCharacter->Release(); }
        RefCountNTSImpl* pCharacter;
        void* pOther;
    };
} }

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
    void ResizeNoConstruct(const void* pheapAddr, unsigned long long newSize) throw();
};

template <class T, class Allocator, class Policy>
struct ArrayData : public ArrayDataBase<T, Allocator, Policy> {};

template <class Data>
class ArrayBase {
public:
    Data data;
    void FUN_142206ea0(unsigned long long index);
};

typedef ArrayData<GFx::DisplayList::DisplayEntry, AllocatorLH<GFx::DisplayList::DisplayEntry, 2>, ArrayDefaultPolicy> DisplayEntryArrayData;

// src: PC_PDB_2019 0x142206ea0
template <class Data>
void ArrayBase<Data>::FUN_142206ea0(unsigned long long index)
{
    if (data.Size == 1)
    {
        data.ResizeNoConstruct(this, 0);
    }
    else
    {
        data.Data[index].~DisplayEntry();
        FUN_142936d6e(data.Data + index, data.Data + index + 1, (data.Size - index - 1) * sizeof(GFx::DisplayList::DisplayEntry));
        --data.Size;
    }
}

template class ArrayBase<DisplayEntryArrayData>;

}
}   // namespace f4m_142206ea0

// @f4 0x142206f20
namespace f4m_142206f20 {
namespace Scaleform
{
// src: PC_PDB_2019 0x14210ecb0
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

private:
    mutable int RefCount;
};

// src: PC_PDB_2019 0x142206f20
class WeakPtrProxy;
template <class T, int Stat>
class RefCountBaseWeakSupport : public RefCountNTSImpl
{
    WeakPtrProxy* pWeakProxy;
};

namespace GFx
{
// src: PC_PDB_2019 0x142206f20
class ResourceId
{
public:
    enum { InvalidId = 0x40000 };

    ResourceId(const ResourceId& other) : Id(other.Id) {}
    unsigned long GetId() const { return Id; }

private:
    unsigned long Id;
};

class ASMovieRootBase;
class DisplayObject;

// src: PC_PDB_2019 0x142206f20
template <class T>
class LogBase
{
protected:
    virtual ~LogBase();
};

// src: PC_PDB_2019 0x142206f20
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>,
                          public LogBase<DisplayObjectBase>
{
public:
    ResourceId GetId() const { return Id; }
    int GetDepth() const { return Depth; }

private:
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
};

// src: PC_PDB_2019 0x142206f20
class DisplayList
{
public:
    void RemoveDisplayObject(DisplayObjectBase* owner, int depth, ResourceId id);
    size_t FindDisplayIndex(int depth) const;
    bool UnloadDisplayObjectAtIndex(DisplayObjectBase* owner, size_t index);

private:
    // src: reasoned from the display entry's object pointer and render tree indices
    class DisplayEntry
    {
    public:
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    // src: reasoned from the display array's data, size, and capacity
    struct DisplayArray
    {
        DisplayEntry* Data;
        size_t Size;
        size_t Capacity;

        const DisplayEntry& operator[](size_t index) const { return Data[index]; }
    };

    struct DepthToIndexContainer;

    DisplayArray DisplayObjectArray;
    DepthToIndexContainer* DepthToIndexMap;
    DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x142206f20
void DisplayList::RemoveDisplayObject(DisplayObjectBase* owner, int depth, ResourceId id)
{
    const size_t size = DisplayObjectArray.Size;
    size_t index = FindDisplayIndex(depth);
    if (index < size)
    {
        DisplayObjectBase* character = DisplayObjectArray[index].pCharacter;
        if (character)
            character->AddRef();

        if (character->GetDepth() == depth)
        {
            ++ModId;
            pCachedChar = nullptr;
            if (id.GetId() != ResourceId::InvalidId)
            {
                const DisplayEntry* entry = &DisplayObjectArray[index];
                while (entry->pCharacter->GetId().GetId() != id.GetId())
                {
                    const size_t nextIndex = index + 1;
                    if (nextIndex >= size || entry[1].pCharacter->GetDepth() != depth)
                        goto releaseCharacter;
                    index = nextIndex;
                    entry = &DisplayObjectArray[index];
                }
            }
            UnloadDisplayObjectAtIndex(owner, index);
        }

    releaseCharacter:
        character->Release();
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142206f20
