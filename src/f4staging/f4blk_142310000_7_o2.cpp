// src/f4staging/f4blk_142310000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142317070
namespace f4m_142317070 {
namespace Scaleform {
namespace GFx {

struct SnapshotElement  // src: PDB 1.10.155
{
    SnapshotElement* prev;  // +0x00
    SnapshotElement* next;  // +0x08
    char pad10[4];          // +0x10
    int32_t depth;          // +0x14
};

struct TimelineSnapshot  // src: PDB 1.10.155
{
    char snapshotHeap[0x18];          // +0x00
    SnapshotElement* firstEmptySlot;  // +0x18
    char heapTail[8];                 // +0x20
    SnapshotElement** sortedData;     // +0x28
    int64_t sortedCount;              // +0x30
    char tail[0x30];                  // +0x38

    void Remove(int depth);  // src: PC_PDB_2019 0x142317070
};

}  // namespace GFx
}  // namespace Scaleform

void FUN_142317110(Scaleform::GFx::SnapshotElement*** array, int64_t index);

void Scaleform::GFx::TimelineSnapshot::Remove(int depth)  // src: PC_PDB_2019 0x142317070
{
    int64_t size = sortedCount;
    int64_t low = 0;
    if (size > 0)
    {
        SnapshotElement** data = sortedData;
        do
        {
            int64_t half = size >> 1;
            int64_t mid = half + low;
            SnapshotElement* node = data[mid];
            if (depth < node->depth)
                size = half;
            else
            {
                low = mid + 1;
                size += -1 - half;
            }
        } while (size > 0);

        if (low != 0)
        {
            int64_t index = low - 1;
            SnapshotElement* found = data[index];
            if (found->depth == depth)
            {
                if (data[index] != nullptr)
                {
                    found->prev->next = found->next;
                    found->next->prev = found->prev;
                    FUN_142317110(&sortedData, index);
                    found->prev = firstEmptySlot;
                    firstEmptySlot = found;
                }
            }
        }
    }
}
}   // namespace f4m_142317070

// @f4 0x142317110
namespace f4m_142317110 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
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
    virtual void unknown060(void* pointer);
};

extern Allocator* DAT_146577eb0;
extern void* FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_142317110(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = DAT_146577eb0;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        FUN_142936d6e(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_142317110

// @f4 0x142317190
namespace f4m_142317190 {
uint64_t FUN_142317110(uint64_t, uint64_t, uint64_t);

uint64_t FUN_142317190(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (arg2 * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value2);
    *reinterpret_cast<uint64_t*>(value6) = value7;
    FUN_142317110((arg1 + 0x28), arg2, value6);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value2) = value10;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value2;
    return value10;
}
}   // namespace f4m_142317190

// @f4 0x1423171e0
namespace f4m_1423171e0 {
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
struct AllocatorDH_POD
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
namespace GFx {
class TimelineSnapshot
{
public:
    struct SnapshotElement;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1423171e0
template <>
void ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, 2> Allocator;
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
            Data = (Scaleform::GFx::TimelineSnapshot::SnapshotElement**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TimelineSnapshot::SnapshotElement*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TimelineSnapshot::SnapshotElement**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TimelineSnapshot::SnapshotElement*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1423171e0

// @f4 0x142317290
namespace f4m_142317290 {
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

	namespace GFx { namespace TimelineDef { struct Frame { char data[16]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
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

	// src: PC_PDB_2019 0x142317290
	template <>
	void ArrayDataBase<GFx::TimelineDef::Frame, AllocatorLH<GFx::TimelineDef::Frame, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::TimelineDef::Frame, 264> Alloc;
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
				Data = (GFx::TimelineDef::Frame*)Alloc::Realloc(Data, sizeof(GFx::TimelineDef::Frame) * capacity);
			else
				Data = (GFx::TimelineDef::Frame*)Alloc::Alloc(pheapAddr, sizeof(GFx::TimelineDef::Frame) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_142317290

// @f4 0x142317340
namespace f4m_142317340 {
// Stand-in for the engine's dynamic array: 16-byte elements, data/size/capacity at 0/8/0x10.
struct ArrayElement {
    uint64_t field0;
    uint32_t field1;
};

struct Array {
    ArrayElement* data;   // 0x00
    size_t size;          // 0x08
    size_t capacity;      // 0x10

    void FUN_142317340(size_t newSize);
};

void FUN_142317290(Array* array, Array* owner, size_t newCapacity);

// Resize the array to newSize, zero-initialising any new elements.
void Array::FUN_142317340(size_t newSize) {
    size_t size = this->size;
    if (newSize < size) {
        if (newSize < this->capacity / 2) {
            size_t newCap = newSize;
            FUN_142317290(this, this, newCap);
        }
    } else {
        if (newSize > this->capacity) {
            size_t newCap = newSize + newSize / 4;
            FUN_142317290(this, this, newCap);
        }
    }
    this->size = newSize;
    if (newSize > size) {
        ArrayElement* p = this->data + size;
        size_t count = newSize - size;
        while (count != 0) {
            if (p != nullptr) {
                p->field0 = 0;
                p->field1 = 0;
            }
            ++p;
            --count;
        }
    }
}
}   // namespace f4m_142317340

// @f4 0x1423173d0
namespace f4m_1423173d0 {
uint64_t FUN_1423171e0(uint64_t, uint64_t, uint64_t);

void FUN_1423173d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg2 >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg2 >= (value3 >> 1))) {
            const uint64_t callResult1 = FUN_1423171e0(arg1, value1, arg2);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg2 <= value3)) {
        const uint64_t callResult1 = FUN_1423171e0(arg1, value1, ((arg2 >> 2) + arg2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    return;
}
}   // namespace f4m_1423173d0

// @f4 0x142317440
namespace f4m_142317440 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142317440
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void FUN_1423171e0(GrowBuffer_142317440* buffer, void* context, unsigned long long newCapacity);

void FUN_142317440(GrowBuffer_142317440* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            FUN_1423171e0(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        FUN_1423171e0(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142317440

// @f4 0x1423174a0
namespace f4m_1423174a0 {
// Container of 0x10-byte items: the item block at +0, the item count at +8 and the
// allocated capacity (in items, rounded up to a multiple of four by the allocator)
// at +0x10.
struct Container {
    void* data;         // +0x00
    uint64_t size;      // +0x08
    uint64_t capacity;  // +0x10
};

// Grows or frees the item block to hold `count` items.
void FUN_142317290(Container* self, void* allocator, uint64_t count);

// Sets the item count, reallocating the block when the new count leaves too little
// room (below half the capacity) or does not fit (above the capacity; the block then
// grows by 25%).
void FUN_1423174a0(Container* self, void* allocator, uint64_t newSize)
{
    if (newSize < self->size) {
        if (newSize < (self->capacity >> 1))
            FUN_142317290(self, allocator, newSize);
    } else if (newSize > self->capacity) {
        FUN_142317290(self, allocator, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1423174a0

// @f4 0x142317500
namespace f4m_142317500 {
uint32_t FUN_142317500(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1) = 0;
    *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    return static_cast<uint32_t>(value1);
}
}   // namespace f4m_142317500

// @f4 0x142317510
namespace f4m_142317510 {
void FUN_142314250(uint64_t* object, uint64_t* other, uint64_t* values);

void FUN_142317510(uint64_t* object, uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    FUN_142314250(object, object, values);
}
}   // namespace f4m_142317510

// @f4 0x142317530
namespace f4m_142317530 {
class DispatchInterface142317530_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_142317530(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142317530_17*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x2f80) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x2f80) | 0x20000);
    return callResult1;
}
}   // namespace f4m_142317530

// @f4 0x142317610
namespace f4m_142317610 {
extern const char DAT_142eea390[];

namespace Scaleform {

class Log
{
public:
    void LogError(const char* fmt, ...);
};

Log* FUN_1421afab0();   // Log::GetGlobalLog

namespace GFx {

class ExecuteTag;

struct TimelineDef
{
    struct Frame
    {
        ExecuteTag** pTagPtrList;
        unsigned int TagCount;
    };
};

class LogState
{
public:
    Log* GetLog() const
    {
        return pLog ? pLog : FUN_1421afab0();
    }

    char pad00[0x20];
    Log* pLog;              // 0x20
};

class TimelineIODef
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();

    char pad08[0x18];
};

class SpriteDef : public TimelineIODef
{
public:
    virtual void SetLoadingPlaylistFrame(const TimelineDef::Frame& frame, LogState* plog);

    void* pMovieDef;                        // 0x20
    void* NamedFrames;                      // 0x28
    int FrameCount;                         // 0x30
    int LoadingFrame;                       // 0x34
    TimelineDef::Frame* PlaylistData;       // 0x38
    uint64_t PlaylistSize;                  // 0x40
};

// src: PC_PDB_2019 0x142317610
void SpriteDef::SetLoadingPlaylistFrame(const TimelineDef::Frame& frame, LogState* plog)
{
    if ((int)PlaylistSize <= LoadingFrame)
    {
        if (plog && plog->GetLog())
        {
            uint64_t count = PlaylistSize;
            plog->GetLog()->LogError(DAT_142eea390, LoadingFrame + 1, (unsigned int)count);
        }
        return;
    }
    TimelineDef::Frame& dst = PlaylistData[LoadingFrame];
    dst.pTagPtrList = frame.pTagPtrList;
    dst.TagCount = frame.TagCount;
}

} }
}   // namespace f4m_142317610

// @f4 0x142317720
namespace f4m_142317720 {
// Does nothing (an empty override or callback).
void FUN_142317720()
{
}
}   // namespace f4m_142317720

// @f4 0x142317730
namespace f4m_142317730 {
// Does nothing (an empty override or callback).
void FUN_142317730()
{
}
}   // namespace f4m_142317730

// @f4 0x142317740
namespace f4m_142317740 {
// Does nothing (an empty override or callback).
void FUN_142317740()
{
}
}   // namespace f4m_142317740

// @f4 0x142317750
namespace f4m_142317750 {
// Does nothing (an empty override or callback).
void FUN_142317750()
{
}
}   // namespace f4m_142317750

// @f4 0x142317760
namespace f4m_142317760 {
// Does nothing (an empty override or callback).
void FUN_142317760()
{
}
}   // namespace f4m_142317760

// @f4 0x142317770
namespace f4m_142317770 {
// Does nothing (an empty override or callback).
void FUN_142317770()
{
}
}   // namespace f4m_142317770

// @f4 0x142317780
namespace f4m_142317780 {
// src: PC_PDB_2019 0x142317780
// Records the place-object tag as the source of every property its flags say it carries.

namespace Scaleform
{
namespace GFx
{
    struct PlaceFlags
    {
        enum
        {
            Flag_Move = 0x01,
            Flag_HasCharacter = 0x02,
            Flag_HasMatrix = 0x04,
            Flag_HasCxform = 0x08,
            Flag_HasRatio = 0x10,
            Flag_HasName = 0x20,
            Flag_HasClipDepth = 0x40,
            Flag_HasClipActions = 0x80,
            Flag_HasFilterList = 0x100
        };

        PlaceFlags() : Flags(0) {}

        bool Test(int shift) const { return (static_cast<uint8_t>(Flags >> shift) & 1) != 0; }

        uint16_t Flags;
    };

    class ExecuteTag
    {
    public:
        virtual ~ExecuteTag();
        virtual void Execute1();
        virtual void Execute2();
        virtual void Execute3();
        virtual void Execute4();
        virtual void Execute5();
        virtual void Execute6();
        virtual void Execute7();
        virtual void Execute8();
        virtual void Execute9();
        virtual PlaceFlags GetFlags() const;
    };

    class GFxPlaceObjectBase : public ExecuteTag
    {
    };

    class TimelineSnapshot
    {
    public:
        struct SourceTags
        {
            GFxPlaceObjectBase* pMainTag;
            GFxPlaceObjectBase* pMatrixTag;
            GFxPlaceObjectBase* pCxFormTag;
            GFxPlaceObjectBase* pFiltersTag;
            GFxPlaceObjectBase* pBlendModeTag;
            GFxPlaceObjectBase* pDepthTag;
            GFxPlaceObjectBase* pClipDepthTag;
            GFxPlaceObjectBase* pRatioTag;
            GFxPlaceObjectBase* pCharIdTag;
            GFxPlaceObjectBase* pClassNameTag;

            void Union(GFxPlaceObjectBase* ptag);
        };
    };

    void TimelineSnapshot::SourceTags::Union(GFxPlaceObjectBase* ptag)
    {
        PlaceFlags flags = ptag->GetFlags();
        if (flags.Test(2))
            pMatrixTag = ptag;
        if (flags.Test(3))
            pCxFormTag = ptag;
        if (flags.Test(5))
            pFiltersTag = ptag;
        if (flags.Test(7))
            pBlendModeTag = ptag;
        if (flags.Test(0))
            pDepthTag = ptag;
        if (flags.Test(6))
            pClipDepthTag = ptag;
        if (flags.Test(4))
            pRatioTag = ptag;
        if (flags.Test(1))
            pCharIdTag = ptag;
        if (flags.Test(8))
            pClassNameTag = ptag;
    }
}
}
}   // namespace f4m_142317780

// @f4 0x142317c50
namespace f4m_142317c50 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142317c50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform {
namespace GFx {
using Render::Cxform;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;
    StreamContext(const UByte* pdata, UPInt sz = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) :
    pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}
    UInt16      ReadU16();
    void        ReadMatrix(Render::Matrix2F *pm);
    void        ReadCxformRgb(Render::Cxform *pcxform);
    void        Align();
};
inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}
inline UInt16 StreamContext::ReadU16()
{
    Align();
    UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
    CurByteIndex += sizeof(UInt16);
    return v;
}
}}
namespace Scaleform { namespace GFx {
struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100,
        Flags_HasVisibility     = 0x200,
    };
    UInt16               Flags;
    inline void SetMatrixFlag()        { Flags |= Flags_HasMatrix; }
    inline void SetCxFormFlag()        { Flags |= Flags_HasCxform; }
    inline void SetDepthFlag()         { Flags |= Flags_HasDepth; }
    inline void SetCharacterIdFlag()   { Flags |= Flags_HasCharacterId; }
};
class CharPosInfo
{
public:
    Cxform              ColorTransform;
    Matrix2F            Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float               Ratio;
    int                 Depth;
    ResourceId          CharacterId;
    const char*         ClassName;
    UInt16              ClipDepth;
    CharPosInfoFlags    Flags;
    inline void SetMatrixFlag()        { Flags.SetMatrixFlag(); }
    inline void SetCxFormFlag()        { Flags.SetCxFormFlag(); }
    inline void SetDepthFlag()         { Flags.SetDepthFlag(); }
    inline void SetCharacterIdFlag()   { Flags.SetCharacterIdFlag(); }
};
}}
namespace Scaleform {
namespace GFx {
class SwfEvent;
class ExecuteTag
{
};
class GFxPlaceObjectBase : public ExecuteTag
{
public:
    typedef ArrayLH<SwfEvent*, StatMD_Tags_Mem> EventArrayType;
    enum PlaceActionType
    {
        Place_Add       = 0x00,
        Place_Move      = 0x01,
        Place_Replace   = 0x02,
    };
    struct UnpackedData
    {
        CharPosInfo         Pos;
        EventArrayType*     pEventHandlers;
        const char*         Name;
        PlaceActionType     PlaceType;
    };
    virtual void                Unpack(UnpackedData& data) = 0;
};
class PlaceObjectTag : public GFxPlaceObjectBase
{
public:
    bool            HasCxForm;
    UByte           pData[1];
    void            Unpack(GFxPlaceObjectBase::UnpackedData& data);
};
}}
namespace Scaleform { namespace GFx {
void PlaceObjectTag::Unpack(GFxPlaceObjectBase::UnpackedData& data)
{
    StreamContext    sc(pData);
    data.Name           = 0;
    data.pEventHandlers = 0;
    data.PlaceType      = Place_Add;
    data.Pos.SetCharacterIdFlag();
    data.Pos.CharacterId= ResourceId(sc.ReadU16());
    data.Pos.SetDepthFlag();
    data.Pos.Depth      = sc.ReadU16();
    data.Pos.SetMatrixFlag();
    sc.ReadMatrix(&data.Pos.Matrix_1);
    if (HasCxForm)
    {
        data.Pos.SetCxFormFlag();
        sc.ReadCxformRgb(&data.Pos.ColorTransform);
    }
}
}}
}   // namespace f4m_142317c50
