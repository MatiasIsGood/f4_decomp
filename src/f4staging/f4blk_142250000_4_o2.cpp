// src/f4staging/f4blk_142250000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142254070
namespace f4m_142254070 {
struct Object_142254070 {
    uint8_t unk00[0x18]; 
    uint32_t* data;      
    uint64_t size;       
    uint64_t capacity;   
    void* allocator;     
};

struct Owner_142254070 {
    uint8_t unk00[0x40]; 
    Object_142254070 vector; 
};

uint8_t* FUN_1422c07e0(Object_142254070* vector, uint32_t* scratch);
void FUN_142254750(uint32_t** data, void* allocator, uint64_t newCapacity);

void FUN_142254070(Owner_142254070* owner, uint32_t value)
{
    Object_142254070* vector = &owner->vector;
    uint32_t scratch;
    if (!*FUN_1422c07e0(vector, &scratch))
        return;

    uint64_t size = vector->size;
    void* alloc = vector->allocator;
    uint64_t newSize = size + 1;
    if (newSize < size) {
        if (newSize < (vector->capacity >> 1))
            FUN_142254750(&vector->data, alloc, newSize);
    } else if (newSize > vector->capacity) {
        FUN_142254750(&vector->data, alloc, newSize + (newSize >> 2));
    }

    uint32_t* data = vector->data;
    vector->size = newSize;
    uint32_t* slot = data + (newSize - 1);
    if (slot)
        *slot = value;
}
}   // namespace f4m_142254070

// @f4 0x142254100
namespace f4m_142254100 {
extern uint8_t DAT_142250a60;

namespace Scaleform
{

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

    int32_t RefCount;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr& operator=(T* p)
    {
        if (p)
            ++p->RefCount;
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    uint32_t Flags;
    uint32_t Unk04;
    uint64_t Unk08;
    uint64_t Unk10;
    uint64_t Unk18;

    void SetUndefined()
    {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1f) > 9)
        {
            if (static_cast<uint8_t>(f >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
        Flags &= ~0x1fu;
    }
};

namespace Instances
{
namespace fl_display
{

class DisplayObject;
class LoaderInfo;

}
}

template <class T>
class SPtr
{
public:
    T* pObject;

    SPtr& SetPtr(T* p);
};

class MovieRoot
{
public:
    enum ActionLevel
    {
        AL_Frame = 6
    };

    struct ActionEntry
    {
        uint64_t Unk00;
        uint32_t Type;
        uint32_t Unk0c;
        Ptr<RefCountNTSImpl> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        uint64_t Unk20;
        uint64_t Unk28;
        uint64_t Unk30;
        Value Function;
        void* pCFunction;
        Ptr<RefCountVImpl> pEvent;
    };

    struct ActionQueueType
    {
        ActionEntry* InsertEntry(ActionLevel level);
    };

    uint8_t Unk00[0x88];
    ActionQueueType ActionQueue;
};

struct VM
{
    uint8_t Unk00[0x2d0];
    MovieRoot* pMovieRoot;
};

struct Traits
{
    uint8_t Unk00[0x80];
    VM* pVM;
};

namespace Instances
{
namespace fl_display
{

class DisplayObject
{
public:
    uint8_t Unk00[0x28];
    Traits* pTraits;
    uint8_t Unk30[0x30];
    RefCountNTSImpl* pDispObj;
    uint8_t Unk68[0x10];
};

class DisplayObjectContainer : public DisplayObject
{
};

class Loader : public DisplayObjectContainer
{
public:
    SPtr<LoaderInfo> pContentLoaderInfo;

    void QueueCompleteEvent();
};

// src: PC_PDB_2019 0x142254100
void Loader::QueueCompleteEvent()
{
    if (pContentLoaderInfo.pObject)
    {
        MovieRoot::ActionEntry* pEntry = pTraits->pVM->pMovieRoot->ActionQueue.InsertEntry(MovieRoot::AL_Frame);
        if (pEntry)
        {
            RefCountNTSImpl* pChar = pDispObj;
            pEntry->Type = 3;
            pEntry->pCharacter = pChar;
            pEntry->pAS3Obj.SetPtr(this);
            pEntry->pCFunction = &DAT_142250a60;
            pEntry->Function.SetUndefined();
            pEntry->pEvent.Clear();
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142254100

// @f4 0x142254330
namespace f4m_142254330 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_1422a5ff0(void*, void*);

int FUN_142254330(Object* apArg1)
{
    int tmp;
    FUN_1422a5ff0(apArg1->m8, &tmp);
    return tmp;
}
}   // namespace f4m_142254330

// @f4 0x142254750
namespace f4m_142254750 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142254750
	template <>
	void ArrayDataBase<long, AllocatorDH<long, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<long, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (long*)AllocatorDH<long, 2>::Realloc(Data, sizeof(long) * capacity);
			else
				Data = (long*)AllocatorDH<long, 2>::Alloc(pheapAddr, sizeof(long) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_142254750

// @f4 0x142254800
namespace f4m_142254800 {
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

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x142254800
template <>
void ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<double, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (double*)Allocator::Realloc(Data, sizeof(double) * newCapacity);
        } else {
            Data = (double*)Allocator::Alloc(pheapAddr, sizeof(double) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142254800

// @f4 0x1422548b0
namespace f4m_1422548b0 {
// src: PC_PDB_2019 0x1422548b0
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp (template from Scaleform/Kernel/SF_ArrayUnsafe.h / SF_Allocator.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void FUN_1420c6890(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            FUN_1420c6890(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_display
                {
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            // Layout from Reserve (0x28 bytes: a Value, then 8 bytes); member names are placeholders.
                            struct Descr
                            {
                                Value Method;
                                unsigned __int64 Frame;
                            };
                        };
                    };
                }
            }
        }
    }
}

namespace Scaleform
{
    template <int SID>
    struct AllocatorBaseGH
    {
        static void* Alloc(const void*, UPInt size)
        {
            AllocInfo info(SID);
            return DAT_146577eb0->Alloc(size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                DAT_146577eb0->Free(p);
        }
    };

    template <class T>
    struct ConstructorCPP
    {
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
        static void Destruct(T* p) { p->~T(); }
    };

    template <class T, int SID>
    struct AllocatorGH_CPP : AllocatorBaseGH<SID>, ConstructorCPP<T>
    {
        static bool IsMovable() { return false; }
    };

    struct ArrayDefaultPolicy
    {
        enum
        {
            Granularity = 4
        };

        bool NeverShrinking() const { return 0; }
        UPInt GetGranularity() const { return Granularity; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };
}

typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr DescrT;

template <>
void Scaleform::ConstructorCPP<DescrT>::Construct(void* p, const DescrT& source);

typedef Scaleform::ArrayDataBase<DescrT, Scaleform::AllocatorGH_CPP<DescrT, 2>, Scaleform::ArrayDefaultPolicy> ArrayType;

template <>
void ArrayType::Reserve(const void* pheapAddr, Scaleform::UPInt newCapacity)
{
    typedef Scaleform::AllocatorGH_CPP<DescrT, 2> Allocator;
    typedef DescrT T;

    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;

    if (newCapacity == 0)
    {
        if (Data)
        {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    }
    else
    {
        Scaleform::UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data)
        {
            if (Allocator::IsMovable())
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Scaleform::UPInt i, s;
                s = (Size < newCapacity) ? Size : newCapacity;
                for (i = 0; i < s; ++i)
                {
                    Allocator::Construct(&newData[i], Data[i]);
                    Allocator::Destruct(&Data[i]);
                }
                for (i = s; i < Size; ++i)
                {
                    Allocator::Destruct(&Data[i]);
                }
                Allocator::Free(Data);
                Data = newData;
            }
        }
        else
        {
            Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}   // namespace f4m_1422548b0

// @f4 0x142254a20
namespace f4m_142254a20 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SPtr& operator=(T* p) {
        if (p != pObject) {
            Release();
            pObject = p;
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace Instances { namespace fl_display {
class DisplayObject : public Object {};
class LoaderInfo : public Object {
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    SPtr<DisplayObject> pContent;   // 60
};
class Loader : public Object {
public:
    void ResetContent();
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    SPtr<LoaderInfo> pContentLoaderInfo;   // 78
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142254a20
void Instances::fl_display::Loader::ResetContent() {
    pContentLoaderInfo.GetPtr()->pContent = 0;
}
}   // namespace f4m_142254a20

// @f4 0x142254a70
namespace f4m_142254a70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    volatile uintptr_t m60;
    void FUN_142254a70();
};

struct Object2
{
    int8_t pad0[0x20];
    int m20;
};

extern "C" void FUN_1420c6790(void*);

void Object::FUN_142254a70()
{
    uintptr_t oldPtr;
    oldPtr = (&this->m60)[0];
    if (0 != oldPtr)
    {
        if ((oldPtr & 1) != 0)
        {
            this->m60 = oldPtr - 1;
            this->m60 = 0;
            return;
        }
        Object2* oldObj = (Object2*)oldPtr;
        int32_t count = oldObj->m20;
        if (0 != (count & 0x3fffffu))
        {
            oldObj->m20 = count - 1;
            FUN_1420c6790(oldObj);
        }
        this->m60 = 0;
    }
}
}   // namespace f4m_142254a70

// @f4 0x142254ac0
namespace f4m_142254ac0 {
void FUN_1421fd6a0(void* array, void* self, uint64_t count);
void FUN_142122ec0(void* element);

struct Object_142254ac0
{
    void** data;      
    uint64_t size;    
};

void FUN_142254ac0(Object_142254ac0* self, uint64_t count)
{
    uint64_t oldSize = self->size;
    FUN_1421fd6a0(self, self, count);

    if (count > oldSize)
    {
        void** element = &self->data[oldSize];
        uint64_t remaining = count - oldSize;
        while (remaining != 0)
        {
            if (element != 0)
                FUN_142122ec0(element);
            ++element;
            --remaining;
        }
    }
}
}   // namespace f4m_142254ac0

// @f4 0x142254b20
namespace f4m_142254b20 {
struct Array_142254b20 {
    uint32_t* data;
    uint64_t count;
};

struct Object_142254b20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Array_142254b20 array;
};

uint8_t* FUN_1422c07e0(Object_142254b20* object, uint8_t* local, uint64_t count);
void FUN_14219c7b0(Array_142254b20* array, uint64_t count);

bool* FUN_142254b20(Object_142254b20* object, bool* result, uint64_t count)
{
    uint8_t local;
    uint8_t* status = FUN_1422c07e0(object, &local, count);
    if (*status != 0)
    {
        uint64_t oldCount = object->array.count;
        FUN_14219c7b0(&object->array, count);
        for (uint64_t index = oldCount; index < count; ++index)
            object->array.data[index] = 0;
        *result = true;
    }
    else
    {
        *result = false;
    }
    return result;
}
}   // namespace f4m_142254b20

// @f4 0x142254bc0
namespace f4m_142254bc0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_142254750(ArrData* self, void* heap, uint64_t newCap);

void target_142254bc0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_142254750(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_142254750(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142254bc0

// @f4 0x142254c20
namespace f4m_142254c20 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_142254800(ArrData* self, void* heap, uint64_t newCap);

void target_142254c20(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_142254800(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_142254800(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142254c20

// @f4 0x142254c80
namespace f4m_142254c80 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GASRefCountBase;
class Value;
extern "C" void FUN_1420c6890(Value* value);

class Value // src: PC_PDB_2019 0x1420c6b30
{
public:
    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > LastUncountedKind)
        {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

private:
    // src: reasoned from the value kind and weak reference tests
    enum KindType
    {
        LastUncountedKind = 9
    };

    enum
    {
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    void ReleaseWeakRef(); // src: PC_PDB_2019 0x1420c6b30

    // src: reasoned from the value kind, closure payload, and weak reference storage
    unsigned long Flags;
    union
    {
        double Number;
        const void* Object;
    } Payload;
    const void* ClosureContext;
    GASRefCountBase* WeakProxy;
};

namespace Instances
{
namespace fl_display
{
class MovieClip // src: PC_PDB_2019 0x142246df0
{
public:
    struct FrameScript
    {
        struct Descr
        {
            // src: reasoned from the descriptor constructor and element stride
            Value Method;
            unsigned int Frame;
        };
    };
};
}
}
}
}

template <class T, int Stat>
struct AllocatorGH_CPP // src: PC_PDB_2019 0x142254c80
{
    static void DestructArray(T* elements, size_t count) // src: reasoned from reverse destruction
    {
        T* element = elements + count - 1;
        for (; count; --element, --count)
            element->~T();
    }
};

struct ArrayDefaultPolicy // src: PC_PDB_2019 0x142254c80
{
    size_t Capacity; // src: reasoned from the reserve checks
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase // src: PC_PDB_2019 0x142254c80
{
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t capacity); // src: PC_PDB_2019 0x1422548b0
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

// src: PC_PDB_2019 0x142254c80
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    const size_t oldSize = Size;
    if (newSize < oldSize)
    {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);

        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }

    Size = newSize;
}

typedef GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameScriptDescr;
template void ArrayDataBase<FrameScriptDescr, AllocatorGH_CPP<FrameScriptDescr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void*, size_t);
}
}   // namespace f4m_142254c80

// @f4 0x142254d50
namespace f4m_142254d50 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_142254d50(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254d50

// @f4 0x142254dc0
namespace f4m_142254dc0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_142254dc0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254dc0

// @f4 0x142254e30
namespace f4m_142254e30 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_142254e30(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254e30

// @f4 0x142254ea0
namespace f4m_142254ea0 {
namespace Scaleform {

template <int Stat> class NewOverrideBase {};

namespace GFx {
namespace AS3 {

template <int Stat> class RefCountBaseGC : public NewOverrideBase<Stat> {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20

private:
    void ReleaseInternal() const;
};

class Object : public RefCountBaseGC<328> {};

namespace Instances {
namespace fl_display {
class LoaderInfo : public Object {};
} // namespace fl_display
} // namespace Instances

template <class T> class SPtr {
public:
    SPtr& Set(const SPtr& other);

    T* pObject;
};

// Takes a reference on the other object, drops this one (a tagged pointer is only untagged) and copies the pointer.
template <> SPtr<Instances::fl_display::LoaderInfo>& SPtr<Instances::fl_display::LoaderInfo>::Set(const SPtr& other)
// src: PC_PDB_2019 0x142254ea0
{
    if (&other != this) {
        if (other.pObject) {
            other.pObject->AddRef();
        }
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<Instances::fl_display::LoaderInfo*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
        pObject = other.pObject;
    }
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142254ea0

// @f4 0x142254f10
namespace f4m_142254f10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_142254f10(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254f10

// @f4 0x142254f80
namespace f4m_142254f80 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_142254f80(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254f80

// @f4 0x142254ff0
namespace f4m_142254ff0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_142254ff0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254ff0
