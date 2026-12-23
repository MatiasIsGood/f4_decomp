// src/f4staging/f4blk_1420d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420d7b20
namespace f4m_1420d7b20 {
extern uint64_t FUN_1421acc00(uint64_t, uint64_t, uint64_t);

int64_t * FUN_1420d7b20(uint64_t argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4)
{
  int64_t value1;

  value1 = FUN_1421acc00((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_1420d7b20

// @f4 0x1420d7b50
namespace f4m_1420d7b50 {
// src: PC_PDB_2019 0x1420d7b50
// Scaleform::GFx::AS3::InstanceTraits::CTraits::SupportsInterface

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname {
public:
    bool IsAnyType() const;
    char reserved[0x30];
};

namespace ClassTraits {
class Traits;
}

class VMAppDomain {
public:
    ClassTraits::Traits** GetClassTrait(const Multiname& name);
};

template <class T, int N>
class MultinameHash {
public:
    T* Get(const Multiname& name);
};

namespace InstanceTraits {

class Traits {
public:
    virtual bool v00() const;
    virtual bool v01() const;
    virtual bool v02() const;
    virtual bool v03() const;
    virtual bool v04() const;
    virtual bool v05() const;
    virtual bool v06() const;
    virtual bool v07() const;
    virtual bool v08() const;
    virtual bool v09() const;
    virtual bool v10() const;
    virtual bool v11() const;
    virtual bool v12() const;
    virtual bool compare(const Traits& other) const;
};

} // namespace InstanceTraits

namespace ClassTraits {

class Traits {
public:
    char reserved[0xc8];
    InstanceTraits::Traits* instanceTraits;
};

} // namespace ClassTraits

struct DomainData {
    char reserved[0x28];
    VMAppDomain* domain;
    MultinameHash<ClassTraits::Traits*, 329> hash;
};

struct DomainHolder {
    char reserved[0x30];
    DomainData* data;
};

struct VM {
    char reserved0[0x198];
    DomainData* defaultData;
    char reserved1[0x30];
    ClassTraits::Traits* anyTypeTrait;
};

namespace InstanceTraits {

class CTraits {
public:
    virtual bool c00() const;
    virtual bool c01() const;
    virtual bool c02() const;
    virtual bool c03() const;
    virtual bool c04() const;
    virtual bool c05() const;
    virtual bool c06() const;
    virtual DomainHolder* domainHolder() const = 0;

    virtual bool SupportsInterface(const Traits& itraits) const;

    char reserved0[0x78];
    VM* vm;
    char reserved1[0x50];
    Multiname* implementsInterfaces;
    uint64_t implementsInterfacesCount;
};

bool CTraits::SupportsInterface(const Traits& itraits) const
{
    VM* vm = this->vm;
    for (uint64_t i = 0; i < this->implementsInterfacesCount; ++i) {
        DomainHolder* holder = this->domainHolder();
        DomainData* data;
        if (holder)
            data = holder->data;
        else
            data = this->vm->defaultData;

        const Multiname& name = this->implementsInterfaces[i];
        ClassTraits::Traits* trait = 0;
        if (name.IsAnyType()) {
            trait = vm->anyTypeTrait;
        } else {
            ClassTraits::Traits** found = 0;
            if (data->domain)
                found = data->domain->GetClassTrait(name);
            if (!found)
                found = data->hash.Get(name);
            if (found)
                trait = *found;
        }
        if (!trait)
            continue;
        InstanceTraits::Traits* instanceTraits = trait->instanceTraits;
        if (instanceTraits == &itraits || instanceTraits->compare(itraits))
            return true;
    }
    return false;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420d7b50

// @f4 0x1420d7c60
namespace f4m_1420d7c60 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420d7c60()
{
    return false;
}
}   // namespace f4m_1420d7c60

// @f4 0x1420d7c70
namespace f4m_1420d7c70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class ASRefCountCollector
{
public:
    uint8_t unknown000[0xe4];
    uint8_t SuspendCnt;

    void FUN_1420d7c70(bool suspend);
};

}
}
}

void Scaleform::GFx::AS3::ASRefCountCollector::FUN_1420d7c70(bool suspend)
{
    if (suspend)
        ++SuspendCnt;
    else
        --SuspendCnt;
}
}   // namespace f4m_1420d7c70

// @f4 0x1420d7c90
namespace f4m_1420d7c90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct GCState
{
    uint8_t unknown000[0xe4];
    uint8_t suspendCount;
};

struct MemContextHolder
{
    uint8_t unknown000[0x20];
    GCState* gcState;
};

class MovieRoot
{
public:
    uint8_t unknown000[0x40];
    MemContextHolder* MemContext;
    uint8_t unknown048[0x460];
};

void FUN_1420d7c90(MovieRoot* const object, bool suspend)
{
    GCState* state = object->MemContext->gcState;
    if (suspend)
        ++state->suspendCount;
    else
        --state->suspendCount;
}

} } }
}   // namespace f4m_1420d7c90

// @f4 0x1420d7cb0
namespace f4m_1420d7cb0 {
// src: Scaleform/GFx/AS3/AS3_All.cpp
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                union Extra
                {
                    uint64_t uiValue;
                    void* pvValue;
                };

                union VU
                {
                    uint64_t auValue[2];
                    void* apvValue[2];
                };

                Value()
                {
                }

                Value(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;
                }

                Value& operator=(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;
                    return *this;
                }

                void Swap(Value& other);

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420d7cb0
void Scaleform::GFx::AS3::Value::Swap(Value& other)
{
    Value t = other;
    other = *this;
    *this = t;
}
}   // namespace f4m_1420d7cb0

// @f4 0x1420d7d00
namespace f4m_1420d7d00 {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjectBase;

		class DisplayList
		{
		public:
			intptr_t FindDisplayIndex(const DisplayObjectBase* pchar) const;
		};

		struct DisplayObjContainer
		{
			uint8_t unk00[0xD8];
			DisplayList mDisplayList;  // D8
		};

		namespace AS3
		{
			class AvmDisplayObjContainer
			{
			public:
				bool SwapChildren(DisplayObjectBase* ch1, DisplayObjectBase* ch2);
				bool SwapChildrenAt(unsigned i1, unsigned i2);

				uint8_t unk00[0x18];
				DisplayObjContainer* pDispObj;  // 18
			};

			// src: PC_PDB_2019 0x1420d7d00
			bool AvmDisplayObjContainer::SwapChildren(DisplayObjectBase* ch1, DisplayObjectBase* ch2)
			{
				DisplayList& dl = pDispObj->mDisplayList;
				const intptr_t i1 = dl.FindDisplayIndex(ch1);
				const intptr_t i2 = dl.FindDisplayIndex(ch2);
				return SwapChildrenAt(static_cast<unsigned>(i1), static_cast<unsigned>(i2));
			}
		}
	}
}
}   // namespace f4m_1420d7d00

// @f4 0x1420d7d60
namespace f4m_1420d7d60 {
// src: PC_PDB_2019 0x1420d7d60 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        // src: PDB 1.10.155 (members, FlagMasks value, slots, SetDepth, SetCreateFrame, IsInteractiveObject,
        // CharToInteractiveObject_Unsafe, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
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

            void SetDepth(int depth) { Depth = depth; }
            void SetCreateFrame(unsigned int frame) { CreateFrame = frame; }
            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            InteractiveObject* CharToInteractiveObject_Unsafe();

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            uint8_t unknown008[0x24];
            int Depth;
            unsigned int CreateFrame;
            uint8_t unknown034[0x36];
            unsigned short Flags;
            uint8_t unknown06c[0x1];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // the caller has checked that this is an interactive object
        inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
        {
            return static_cast<InteractiveObject*>(this);
        }

        // src: PDB 1.10.155 (members, DisplayEntry, GetCount, GetDisplayObject, SwapEntriesAtIndexes, InvalidateDepthMappings)
        class DisplayList
        {
        public:
            struct DisplayEntry
            {
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                uint8_t unknown008[0x8];
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }
            bool SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 first, unsigned __int64 second);

            // 1 | 2: the depth map is out of date and the list may hold foreign entries
            void InvalidateDepthMappings() { Flags |= 0x3; }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            uint8_t unknown018[0x12];
            unsigned char Flags;
        };

        // src: PDB 1.10.155 (base, member, GetDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList& GetDisplayList() { return mDisplayList; }

            DisplayList mDisplayList;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, members, GetDispObj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                DisplayObject* GetDispObj() const { return pDispObj; }

                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases, layout, MoveBranchInPlayList)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                void MoveBranchInPlayList();

                uint8_t unknown040[0x8];
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj); forced inline, as the library declares it
            __forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(object->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            // src: PDB 1.10.155 (bases, GetDisplayObjContainer, GetDisplayList, SwapChildrenAt)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(GetDispObj()); }
                DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }

                bool SwapChildrenAt(unsigned int i1, unsigned int i2);
            };

            bool AvmDisplayObjContainer::SwapChildrenAt(unsigned int i1, unsigned int i2)
            {
                DisplayList& list = GetDisplayList();
                if (i1 >= list.GetCount())
                {
                    return false;
                }
                if (i2 >= list.GetCount())
                {
                    return false;
                }
                if (!list.SwapEntriesAtIndexes(GetDisplayObjContainer(), i1, i2))
                {
                    return false;
                }

                // a swapped child leaves the timeline's control: no frame, no depth
                DisplayObjectBase* first = list.GetDisplayObject(i1);
                DisplayObjectBase* second = list.GetDisplayObject(i2);
                if (first)
                {
                    first->SetAcceptAnimMoves(false);
                    first->SetCreateFrame(0);
                    first->SetDepth(-1);
                }
                if (second)
                {
                    second->SetAcceptAnimMoves(false);
                    second->SetCreateFrame(0);
                    second->SetDepth(-1);
                }
                list.InvalidateDepthMappings();

                if (first->IsInteractiveObject())
                {
                    ToAvmInteractiveObj(first->CharToInteractiveObject_Unsafe())->MoveBranchInPlayList();
                }
                if (second->IsInteractiveObject())
                {
                    ToAvmInteractiveObj(second->CharToInteractiveObject_Unsafe())->MoveBranchInPlayList();
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_1420d7d60

// @f4 0x1420d7fa0
namespace f4m_1420d7fa0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned int Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct Payload {
        uintptr_t first, second;
    } value;
public:
    enum PickType { PickValue };
    Value(Value& other, PickType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.Flags = 0;
    }

    void PickUnsafe(Value& other);
};

template<class T>
inline void PrefetchObj(const T* object) {
    for (size_t offset = 0; offset < sizeof(T); offset += 32)
        _mm_prefetch(reinterpret_cast<const char*>(object) + offset, _MM_HINT_T1);
}

inline void Value::PickUnsafe(Value& other) {
    PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}

class VSBase {
    Value* pCurrent;
    Value* pStack;
    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return pCurrent[-1]; }
public:
    void SwapTop();
};

// src: PC_PDB_2019 0x1420d7fa0
void VSBase::SwapTop() {
    Value saved(Top0(), Value::PickValue);
    Top0().PickUnsafe(Top1());
    Top1().PickUnsafe(saved);
}

}}}
}   // namespace f4m_1420d7fa0
