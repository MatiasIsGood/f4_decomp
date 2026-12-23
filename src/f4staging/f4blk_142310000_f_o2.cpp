// src/f4staging/f4blk_142310000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14231f490
namespace f4m_14231f490 {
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
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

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
};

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
namespace GFx {
class ButtonActionBase;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14231f490
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14231f490

// @f4 0x14231f530
namespace f4m_14231f530 {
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
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { struct ButtonRecord { char data[96]; }; }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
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

	// src: PC_PDB_2019 0x14231f530
	template <>
	void ArrayDataBase<GFx::ButtonRecord, AllocatorLH<GFx::ButtonRecord, 258>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::ButtonRecord, 258> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::ButtonRecord*)Alloc::Realloc(Data, sizeof(GFx::ButtonRecord) * capacity);
			else
				Data = (GFx::ButtonRecord*)Alloc::Alloc(pheapAddr, sizeof(GFx::ButtonRecord) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_14231f530

// @f4 0x14231f5d0
namespace f4m_14231f5d0 {
struct DisplayResource;

struct DisplayEntry
{
    float transform[2][4];
    void* resourceState[4];
    DisplayResource* resource;
    uint32_t depthAndFlags;
    uint32_t characterId;
    uint32_t clipDepth;
    bool active;
    uintptr_t renderState;
};

struct DisplayEntryArray
{
    DisplayEntry* entries;
    size_t count;
    size_t capacity;

    void FUN_14231f5d0(size_t newCount);
};

void FUN_14231f6d0(DisplayEntryArray* array, const void* heapAddress, size_t newCount);
void FUN_14231e860(DisplayEntry* first, size_t count);

void DisplayEntryArray::FUN_14231f5d0(size_t newCount)
{
    const size_t oldCount = count;
    FUN_14231f6d0(this, this, newCount);
    if (newCount > oldCount)
        FUN_14231e860(entries + oldCount, newCount - oldCount);
}
}   // namespace f4m_14231f5d0

// @f4 0x14231f620
namespace f4m_14231f620 {
extern void FUN_14210ec90(void* ptr);

struct PointerArray;
extern void FUN_14231f490(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            FUN_14210ec90(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void FUN_14231f620(PointerArray* arr, void* allocator, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            FUN_14231f490(arr, allocator, newSize);
        }
    } else if (newSize > arr->capacity) {
        FUN_14231f490(arr, allocator, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace f4m_14231f620

// @f4 0x14231f6d0
namespace f4m_14231f6d0 {
extern "C" void FUN_14210ec90(void* value);
extern "C" void FUN_14231f530(void* self, void* arg, size_t capacity);

// One 0x60-byte slot of the table.  src: reasoned name
struct Slot {
    char pad00[0x40];
    void* value;            // +0x40
    char pad48[0x18];
};

// The growable table.  src: reasoned name
struct Table {
    Slot* data;             // +0x00
    size_t size;            // +0x08
    size_t capacity;        // +0x10
};

// Resizes the table, tearing down the slots above the new size.  src: reasoned name
void FUN_14231f6d0(Table* self, void* arg, size_t newSize)
{
    size_t oldSize = self->size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        Slot* slot = self->data + count + newSize - 1;
        for (; count != 0; --count) {
            if (slot->value != NULL)
                FUN_14210ec90(slot->value);
            --slot;
        }

        if (newSize < self->capacity / 2)
            FUN_14231f530(self, arg, newSize);
        self->size = newSize;
    } else if (newSize > self->capacity) {
        FUN_14231f530(self, arg, newSize + newSize / 4);
        self->size = newSize;
    } else {
        self->size = newSize;
    }
}
}   // namespace f4m_14231f6d0

// @f4 0x14231f7b0
namespace f4m_14231f7b0 {
namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 Scaleform::GFx::Stream
class Stream
{
public:
    unsigned int ReadUInt(unsigned int bitcount);  // src: PC_PDB_2019 0x1422fbc20

    void Align_14231f7b0()
    {
        UnusedBits = 0;
    }

    void EnsureBufferSize1_14231f7b0()
    {
        if (static_cast<int>(DataSize - Pos) < 1)
        {
            PopulateBuffer1();
        }
    }

    void EnsureBufferSize_14231f7b0(int size)
    {
        if (static_cast<int>(DataSize - Pos) < size)
        {
            PopulateBuffer(size);
        }
    }

    unsigned char ReadU8_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize1_14231f7b0();
        return pBuffer[Pos++];
    }

    unsigned short ReadU16_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize_14231f7b0(2);
        unsigned short value = static_cast<unsigned short>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return value;
    }

    void SkipU32_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize_14231f7b0(4);
        Pos += 4;
    }

private:
    bool PopulateBuffer1();  // src: PC_PDB_2019 0x1422fa580
    bool PopulateBuffer(int size);  // src: PC_PDB_2019 0x1422fa590

    char m_pad00[0x29];
    unsigned char UnusedBits;
    char m_pad2A[0x22];
    unsigned int Pos;
    unsigned int DataSize;
    char m_pad54[0xc];
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess
class LoadProcess
{
public:
    Stream* GetStream_14231f7b0()
    {
        return pAltStream ? pAltStream : reinterpret_cast<Stream*>(unk50);
    }

    unsigned short ReadU16_14231f7b0()
    {
        return GetStream_14231f7b0()->ReadU16_14231f7b0();
    }

private:
    char m_pad000[0x50];
    char unk50[0x3c8];
    Stream* pAltStream;
};

// src: PC_PDB_2019 0x14231f7b0
void SkipButtonSoundDef(LoadProcess* p)
{
    Stream* in = p->GetStream_14231f7b0();
    for (int i = 0; i < 4; ++i)
    {
        if (p->ReadU16_14231f7b0() == 0)
        {
            continue;
        }
        in->ReadUInt(2);
        in->ReadUInt(1);
        in->ReadUInt(1);
        bool hasEnvelope = in->ReadUInt(1) != 0;
        bool hasLoops = in->ReadUInt(1) != 0;
        bool hasOutPoint = in->ReadUInt(1) != 0;
        if (in->ReadUInt(1) != 0)
        {
            in->SkipU32_14231f7b0();
        }
        if (hasOutPoint)
        {
            in->SkipU32_14231f7b0();
        }
        if (hasLoops)
        {
            in->ReadU16_14231f7b0();
        }
        if (hasEnvelope)
        {
            int pointCount = in->ReadU8_14231f7b0();
            for (int j = 0; j < pointCount; ++j)
            {
                in->SkipU32_14231f7b0();
                in->ReadU16_14231f7b0();
                in->ReadU16_14231f7b0();
            }
        }
    }
}
}
}
}   // namespace f4m_14231f7b0

// @f4 0x14231faf0
namespace f4m_14231faf0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* DAT_142eba6e0[];
void FUN_142319250(Object* apThis);

Object* FUN_14231faf0(Object* apThis)
{
	FUN_142319250(apThis);
	apThis->pVtable = DAT_142eba6e0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_14231faf0

// @f4 0x14231fb30
namespace f4m_14231fb30 {
extern "C" {
extern char DAT_142eafc20;
extern char DAT_142eeabd0;
}

struct TargetObj {
    void* vtable;
    uint32_t counter;
    uint32_t reserved0c;
    uint64_t field10;
    uint32_t field18;
    uint32_t reserved1c;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
};

extern "C" TargetObj* FUN_14231fb30(volatile TargetObj* self)
{
    self->vtable = &DAT_142eafc20;
    (void)self->counter;
    (void)self->counter;
    self->counter = 1;
    self->field10 = 0;
    self->field18 = 0x40000;
    self->field20 = 0;
    self->vtable = &DAT_142eeabd0;
    self->field28 = 0;
    self->field30 = 0;
    return (TargetObj*)self;
}
}   // namespace f4m_14231fb30

// @f4 0x14231fb70
namespace f4m_14231fb70 {
void FUN_14231fbd0();

void FUN_14231fb70(void)
{
    FUN_14231fbd0();
    return;
}
}   // namespace f4m_14231fb70

// @f4 0x14231fb80
namespace f4m_14231fb80 {
namespace Scaleform
{
    // src: PC_PDB_2019 0x14231fb80
    namespace Render
    {
        struct StrokeStyleType;
    }

    template <class T, int Stat>
    struct AllocatorGH;

    // src: Reasoned from the array's storage size and default growth policy.
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        ~ArrayDataBase();
    };

    // src: PC_PDB_2019 0x14231fb80
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {};

    template <class DataType>
    class ArrayBase
    {
    protected:
        DataType Data;
    };

    template <class T, int Stat, class SizePolicy>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Stat>, SizePolicy> >
    {
    public:
        ~Array();
    };

    // src: PC_PDB_2019 0x14231fb80
    template <>
    Array<Render::StrokeStyleType, 2, ArrayDefaultPolicy>::~Array()
    {}
}
}   // namespace f4m_14231fb80

// @f4 0x14231fb90
namespace f4m_14231fb90 {
void FUN_14231fbd0();

void FUN_14231fb90(void)
{
    FUN_14231fbd0();
    return;
}
}   // namespace f4m_14231fb90

// @f4 0x14231fba0
namespace f4m_14231fba0 {
// src: PC_PDB_2019 0x14231fba0
namespace Scaleform {
namespace Render {
struct StrokeStyleType;
}

template <class T, int Stat>
struct AllocatorGH;

// src: reasoned from the array's pointer, size and capacity
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    ~ArrayDataBase();
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
};

template <class DataType>
class ArrayBase {
public:
    ~ArrayBase();

private:
    DataType Data;
};

typedef ArrayData<Render::StrokeStyleType, AllocatorGH<Render::StrokeStyleType, 2>,
                  ArrayDefaultPolicy> StrokeStyleData;

// src: PC_PDB_2019 0x14231fba0
template <>
ArrayBase<StrokeStyleData>::~ArrayBase()
{
}
}
}   // namespace f4m_14231fba0

// @f4 0x14231fbb0
namespace f4m_14231fbb0 {
void FUN_14231fbd0();

void FUN_14231fbb0(void)
{
    FUN_14231fbd0();
    return;
}
}   // namespace f4m_14231fbb0

// @f4 0x14231fbc0
namespace f4m_14231fbc0 {
void FUN_14231fc50();

void FUN_14231fbc0(void)
{
    FUN_14231fc50();
    return;
}
}   // namespace f4m_14231fbc0

// @f4 0x14231fbd0
namespace f4m_14231fbd0 {
struct Counted;
void FUN_14210ec90(Counted* object);

// A value with a counted object behind it.
struct Element {
    ~Element()
    {
        if (object) {
            FUN_14210ec90(object);
        }
    }

    uint64_t value;
    Counted* object;
};

// The heap the arrays take their memory from; its thirteenth virtual function frees a block.
class MemoryHeap {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

// Ends count elements, from the last one down to the first.
inline void DestructArray(Element* elements, size_t count)
{
    elements += count - 1;
    for (size_t i = 0; i < count; ++i, --elements) {
        elements->~Element();
    }
}

// The storage of an array: its elements and how many there are.
struct ElementArray {
    void FUN_14231fbd0();

    Element* data;
    size_t size;
};

// Ends all elements and gives the storage back.
void ElementArray::FUN_14231fbd0()
{
    DestructArray(data, size);
    if (data) {
        DAT_146577eb0->Free(data);
    }
}
}   // namespace f4m_14231fbd0

// @f4 0x14231fc50
namespace f4m_14231fc50 {
struct Allocator_14231e5d0;

struct Object_14231fc50
{
    uint8_t unk00[0x18];     
    void* unk18;             
    void* unk20;             
};

struct Owner_14231fc50
{
    Object_14231fc50* data;   
    uint64_t count;          
};

void FUN_14210ec90(void* ptr);

struct Manager_14231fc50
{
    virtual void unk00();           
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
    virtual void unk60(void* data); 
};

extern Allocator_14231e5d0* DAT_146577eb0;

void FUN_14231fc50(Owner_14231fc50* owner)
{
    uint64_t count = owner->count;
    Object_14231fc50* entry = owner->data + count - 1;
    while (count != 0)
    {
        if (entry->unk20)
            FUN_14210ec90(entry->unk20);
        if (entry->unk18)
            FUN_14210ec90(entry->unk18);
        --entry;
        --count;
    }
    if (owner->data)
        (*reinterpret_cast<Manager_14231fc50**>(&DAT_146577eb0))->unk60(owner->data);
}
}   // namespace f4m_14231fc50

// @f4 0x14231fce0
namespace f4m_14231fce0 {
// src: PC_PDB_2019 0x14231fce0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eafc20[];
extern uint8_t DAT_142eea570[];
extern uint8_t DAT_142eeabd0[];
void FUN_14210ec90(uint8_t*);

void FUN_14231fce0(uint8_t* a0)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142eeabd0;
    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
        FUN_14210ec90((uint8_t*)*(uint64_t*)(a0 + 0x30));
    }
    if ((*(uint64_t*)(a0 + 0x28) != (uint64_t)0)) {
        FUN_14210ec90((uint8_t*)*(uint64_t*)(a0 + 0x28));
    }
    *(uint64_t*)(a0) = (uint64_t)DAT_142eea570;
    if ((((uint64_t*)(a0 + 0x20))[0] != (uint64_t)0)) {
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x20) + 0x10) + 0x10))((*(uint64_t*)(a0 + 0x20) + (uint64_t)0x10));
    }
    *(uint64_t*)(a0) = (uint64_t)DAT_142eafc20;
}
}   // namespace f4m_14231fce0

// @f4 0x14231fd40
namespace f4m_14231fd40 {
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_14231fd40(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        FUN_14210ec90(value1);
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    return arg1;
}
}   // namespace f4m_14231fd40

// @f4 0x14231fd90
namespace f4m_14231fd90 {
struct ConstShapeWithStyles;
struct ShapeBaseCharacterDef;
struct GFxObjectInterface;
struct GCInterface;

struct ConstShapeWithStyles
{
    void* vfptr;
};

struct ShapeBaseCharacterDef
{
    void* vfptr;
    uint8_t pad08[0x18];
    GFxObjectInterface* pObject;
};

struct Scaleform_GFx_MorphCharacterDef
{
    ShapeBaseCharacterDef base;
    ConstShapeWithStyles* __restrict pShape1;
    ConstShapeWithStyles* pShape2;
};

struct GFxObjectInterface
{
    void* vfptr;
};

struct GCInterface
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf11();
    virtual void vf10();
    virtual void* vf12(void*);
};

extern void* DAT_142eeabd0;
extern void* __restrict DAT_142eea570;
extern void* DAT_142eafc20;
extern GCInterface* DAT_146577eb0;
extern "C" void FUN_14210ec90(ConstShapeWithStyles*);

// src: PC_PDB_2019 0x14231fd90
void* Scaleform_GFx_MorphCharacterDef_ScalarDeletingDestructor(Scaleform_GFx_MorphCharacterDef* __restrict self, unsigned int flags)
{
    self->base.vfptr = &DAT_142eeabd0;
    if (self->pShape2 != nullptr)
        FUN_14210ec90(self->pShape2);
    if (self->pShape1 != nullptr)
        FUN_14210ec90(self->pShape1);
    (&self->base.vfptr)[0] = &DAT_142eea570;
    if (self->base.pObject != nullptr)
    {
        void** vfptr = (void**)self->base.pObject;
        void* __restrict target = (int8_t*)self->base.pObject + 0x10;
        ((void(__fastcall*)(void*))((void**)vfptr[2])[2])(target);
    }
    self->base.vfptr = &DAT_142eafc20;
    if ((flags & 1) != 0)
        DAT_146577eb0->vf12(self);
    return self;
}
}   // namespace f4m_14231fd90

// @f4 0x14231fee0
namespace f4m_14231fee0 {
// Returns zero.
int FUN_14231fee0() { return 0; }
}   // namespace f4m_14231fee0
