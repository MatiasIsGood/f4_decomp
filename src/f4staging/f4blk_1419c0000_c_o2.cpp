// src/f4staging/f4blk_1419c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419cc070
namespace f4m_1419cc070 {
// Nothing to unload for a bool-variable sequenced data sample.
// src: PC_PDB_2019 0x1419cc070
void cleanupLoadedObjecthkbBoolVariableSequencedDataSample()
{
}
}   // namespace f4m_1419cc070

// @f4 0x1419cc080
namespace f4m_1419cc080 {
extern uint8_t DAT_142def228;

void FUN_1419cc080(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142def228;
    }
}
}   // namespace f4m_1419cc080

// @f4 0x1419cc0a0
namespace f4m_1419cc0a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419cc0a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cc0a0

// @f4 0x1419cc0b0
namespace f4m_1419cc0b0 {
extern unsigned char DAT_142def228[];

void* FUN_1419cc0b0()
{
    return DAT_142def228;
}
}   // namespace f4m_1419cc0b0

// @f4 0x1419cc0c0
namespace f4m_1419cc0c0 {
// Nothing to unload for a sequenced event.
// src: PC_PDB_2019 0x1419cc0c0
void cleanupLoadedObjecthkbEventSequencedDataSequencedEvent()
{
}
}   // namespace f4m_1419cc0c0

// @f4 0x1419cc0d0
namespace f4m_1419cc0d0 {
void FUN_1419cc0d0()
{
}
}   // namespace f4m_1419cc0d0

// @f4 0x1419cc0e0
namespace f4m_1419cc0e0 {
extern uint8_t DAT_142def1c8;

void FUN_1419cc0e0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142def1c8;
    }
}
}   // namespace f4m_1419cc0e0

// @f4 0x1419cc100
namespace f4m_1419cc100 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419cc100(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cc100

// @f4 0x1419cc110
namespace f4m_1419cc110 {
extern unsigned char DAT_142def1c8[];

void* FUN_1419cc110()
{
    return DAT_142def1c8;
}
}   // namespace f4m_1419cc110

// @f4 0x1419cc120
namespace f4m_1419cc120 {
void FUN_1419cc120()
{
}
}   // namespace f4m_1419cc120

// @f4 0x1419cc130
namespace f4m_1419cc130 {
extern uint8_t DAT_142def258;

void FUN_1419cc130(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142def258;
    }
}
}   // namespace f4m_1419cc130

// @f4 0x1419cc150
namespace f4m_1419cc150 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419cc150(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cc150

// @f4 0x1419cc160
namespace f4m_1419cc160 {
extern unsigned char DAT_142def258[];

void* FUN_1419cc160()
{
    return DAT_142def258;
}
}   // namespace f4m_1419cc160

// @f4 0x1419cc170
namespace f4m_1419cc170 {
void FUN_1419cc170()
{
}
}   // namespace f4m_1419cc170

// @f4 0x1419cc180
namespace f4m_1419cc180 {
void FUN_1419cc180()
{
}
}   // namespace f4m_1419cc180

// @f4 0x1419cc190
namespace f4m_1419cc190 {
extern uint8_t DAT_142def1f8;

void FUN_1419cc190(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142def1f8;
    }
}
}   // namespace f4m_1419cc190

// @f4 0x1419cc1b0
namespace f4m_1419cc1b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419cc1b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cc1b0

// @f4 0x1419cc1c0
namespace f4m_1419cc1c0 {
extern unsigned char DAT_142def1f8[];

void* FUN_1419cc1c0()
{
    return DAT_142def1f8;
}
}   // namespace f4m_1419cc1c0

// @f4 0x1419cc1d0
namespace f4m_1419cc1d0 {
void FUN_1419cc1d0()
{
}
}   // namespace f4m_1419cc1d0

// @f4 0x1419cc1e0
namespace f4m_1419cc1e0 {
class hkBaseObject {
public:
    virtual void FUN_1419cc1e0();
};

// src: PC_PDB_2019 0x1419cc1e0
void hkBaseObject::FUN_1419cc1e0() {}
}   // namespace f4m_1419cc1e0

// @f4 0x1419cc1f0
namespace f4m_1419cc1f0 {
namespace hkbEventSequencedData {
// src: PC_PDB_2019 (hkbEventSequencedData::SequencedEvent), 32 bytes
struct SequencedEvent {
    uint8_t m_data[32];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419cc1f0
template void hkArrayUtil::destruct<hkbEventSequencedData::SequencedEvent>(hkbEventSequencedData::SequencedEvent* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1419cc1f0

// @f4 0x1419cc200
namespace f4m_1419cc200 {
// The duplicate entry of hkArrayUtil::destruct<hkbEventSequencedData::SequencedEvent>:
// the real decorated name belongs to 0x1419cc1f0, so this copy keeps its own name.
// src: PC_PDB_2019 0x1419cc200
extern "C" void FUN_1419cc200()
{
}
}   // namespace f4m_1419cc200

// @f4 0x1419cc210
namespace f4m_1419cc210 {
// src: PC_PDB_2019 0x1419cc210  hkArray<hkbRealVariableSequencedData::Sample,hkContainerHeapAllocator>::hkArray<hkbRealVariableSequencedData::Sample,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_1419cc210
{
    FUN_1419cc210();
};

FUN_1419cc210::FUN_1419cc210()
{
}
}   // namespace f4m_1419cc210

// @f4 0x1419cc220
namespace f4m_1419cc220 {
// src: PC_PDB_2019 0x1419cc220  hkArray<hkbIntVariableSequencedData::Sample,hkContainerHeapAllocator>::hkArray<hkbIntVariableSequencedData::Sample,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_1419cc220
{
    FUN_1419cc220();
};

FUN_1419cc220::FUN_1419cc220()
{
}
}   // namespace f4m_1419cc220

// @f4 0x1419cc230
namespace f4m_1419cc230 {
// src: PC_PDB_2019 0x1419cc230  hkArrayBase<hkbBoolVariableSequencedData::Sample>::hkArrayBase<hkbBoolVariableSequencedData::Sample>(hkFinishLoadedObjectFlag f)
struct FUN_1419cc230
{
    FUN_1419cc230();
};

FUN_1419cc230::FUN_1419cc230()
{
}
}   // namespace f4m_1419cc230

// @f4 0x1419cc240
namespace f4m_1419cc240 {
// src: PC_PDB_2019 0x1419cc240  hkArray<hkbEventSequencedData::SequencedEvent,hkContainerHeapAllocator>::hkArray<hkbEventSequencedData::SequencedEvent,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_1419cc240
{
    FUN_1419cc240();
};

FUN_1419cc240::FUN_1419cc240()
{
}
}   // namespace f4m_1419cc240

// @f4 0x1419cc250
namespace f4m_1419cc250 {
// src: PC_PDB_2019 0x1419cc250  hkArrayBase<hkbRealVariableSequencedData::Sample>::hkArrayBase<hkbRealVariableSequencedData::Sample>(hkFinishLoadedObjectFlag f)
struct FUN_1419cc250
{
    FUN_1419cc250();
};

FUN_1419cc250::FUN_1419cc250()
{
}
}   // namespace f4m_1419cc250

// @f4 0x1419cc260
namespace f4m_1419cc260 {
// src: PC_PDB_2019 0x1419cc260  hkArrayBase<hkbIntVariableSequencedData::Sample>::hkArrayBase<hkbIntVariableSequencedData::Sample>(hkFinishLoadedObjectFlag f)
struct FUN_1419cc260
{
    FUN_1419cc260();
};

FUN_1419cc260::FUN_1419cc260()
{
}
}   // namespace f4m_1419cc260

// @f4 0x1419cc270
namespace f4m_1419cc270 {
// src: PC_PDB_2019 0x1419cc270  hkbRealVariableSequencedData::Sample::Sample(hkFinishLoadedObjectFlag)
struct FUN_1419cc270
{
    FUN_1419cc270();
};

FUN_1419cc270::FUN_1419cc270()
{
}
}   // namespace f4m_1419cc270

// @f4 0x1419cc280
namespace f4m_1419cc280 {
// src: PC_PDB_2019 0x1419cc280  hkArrayBase<hkbEventSequencedData::SequencedEvent>::hkArrayBase<hkbEventSequencedData::SequencedEvent>(hkFinishLoadedObjectFlag f)
struct FUN_1419cc280
{
    FUN_1419cc280();
};

FUN_1419cc280::FUN_1419cc280()
{
}
}   // namespace f4m_1419cc280

// @f4 0x1419cc290
namespace f4m_1419cc290 {
// src: PC_PDB_2019 0x1419cc290  hkbEventSequencedData::SequencedEvent::SequencedEvent(hkFinishLoadedObjectFlag f)
struct FUN_1419cc290
{
    FUN_1419cc290();
};

FUN_1419cc290::FUN_1419cc290()
{
}
}   // namespace f4m_1419cc290

// @f4 0x1419cc2a0
namespace f4m_1419cc2a0 {
// src: PC_PDB_2019 0x1419cc2a0  hkbEventSequencedData::SequencedEvent::SequencedEvent(hkFinishLoadedObjectFlag f)
struct FUN_1419cc2a0
{
    FUN_1419cc2a0();
};

FUN_1419cc2a0::FUN_1419cc2a0()
{
}
}   // namespace f4m_1419cc2a0

// @f4 0x1419cc2b0
namespace f4m_1419cc2b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142def228[];

Object* FUN_1419cc2b0(Object* apArg1)
{
    apArg1->m0 = DAT_142def228;
    return apArg1;
}
}   // namespace f4m_1419cc2b0

// @f4 0x1419cc2c0
namespace f4m_1419cc2c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142def1c8[];

Object* FUN_1419cc2c0(Object* apArg1)
{
    apArg1->m0 = DAT_142def1c8;
    return apArg1;
}
}   // namespace f4m_1419cc2c0

// @f4 0x1419cc2d0
namespace f4m_1419cc2d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142def258[];

Object* FUN_1419cc2d0(Object* apArg1)
{
    apArg1->m0 = DAT_142def258;
    return apArg1;
}
}   // namespace f4m_1419cc2d0

// @f4 0x1419cc2e0
namespace f4m_1419cc2e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142def1f8[];

Object* FUN_1419cc2e0(Object* apArg1)
{
    apArg1->m0 = DAT_142def1f8;
    return apArg1;
}
}   // namespace f4m_1419cc2e0

// @f4 0x1419cc2f0
namespace f4m_1419cc2f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142def198[];

Object* FUN_1419cc2f0(Object* apArg1)
{
    apArg1->m0 = DAT_142def198;
    return apArg1;
}
}   // namespace f4m_1419cc2f0

// @f4 0x1419cc300
namespace f4m_1419cc300 {
// The Havok memory allocator interface.  The virtual free of a buffer is the
// fifth entry of the table.  src: PC_PDB_2019 (??_7Allocator@hkContainerHeapAllocator@@6B@)
class hkMemoryAllocator {
public:
    virtual int getAllocatedSize(const void* obj, int numBytes);
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int numBytes);
    virtual void bufFree(void* p, int numBytes);
};

// The process-wide allocator instance the container heap allocator dispatches to.
extern hkMemoryAllocator DAT_14382a4d0;

namespace hkbBoolVariableSequencedData {
struct Sample {
    float time;
    bool value;
};
}

// The element count and the heap block of an hkArray.
template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// The allocator policy of the container arrays; it carries no state of its own.
struct hkContainerHeapAllocator {};

template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x1419cc300
template <typename T, typename Alloc>
hkArray<T, Alloc>::~hkArray()
{
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0) {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.bufFree(this->m_data, (this->m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>;
}   // namespace f4m_1419cc300

// @f4 0x1419cc360
namespace f4m_1419cc360 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419cc360)

struct hkMemoryAllocator_1419cc360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419cc360 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419cc360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419cc360*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419cc360<Elem_1419cc360>;
}   // namespace f4m_1419cc360

// @f4 0x1419cc3c0
namespace f4m_1419cc3c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419cc3c0)

struct hkMemoryAllocator_1419cc3c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419cc3c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419cc3c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419cc3c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419cc3c0<Elem_1419cc3c0>;
}   // namespace f4m_1419cc3c0

// @f4 0x1419cc420
namespace f4m_1419cc420 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419cc420)

struct hkMemoryAllocator_1419cc420 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419cc420 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1419cc420 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419cc420*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419cc420<Elem_1419cc420>;
}   // namespace f4m_1419cc420

// @f4 0x1419cc4c0
namespace f4m_1419cc4c0 {
// src: RTTI
class Allocator;

class Allocator_1419cc4c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct Object_1419cc4c0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_1419cc4c0(Object_1419cc4c0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1419cc4c0* allocator = reinterpret_cast<Allocator_1419cc4c0*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1419cc4c0

// @f4 0x1419cc520
namespace f4m_1419cc520 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_1419cc520(Object* apArg1)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419cc520

// @f4 0x1419cc580
namespace f4m_1419cc580 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

// hkbSequencedData's vtable
extern unsigned char DAT_142c4a7c0[];
// the container heap allocator instance
extern unsigned char DAT_14382a4d0[];

class hkbIntVariableSequencedData
{
public:
    struct Sample;
    ~hkbIntVariableSequencedData();
    void* vtable;
    uint8_t pad8[0x8];
    Sample* m_samplesData; // hkArray<Sample> m_samples
    int m_samplesSize;
    int m_samplesCapacityAndFlags;
    int m_variableIndex;
};

// src: PC_PDB_2019 0x1419cc580
hkbIntVariableSequencedData::~hkbIntVariableSequencedData()
{
    int capacityAndFlags = m_samplesCapacityAndFlags;
    m_samplesSize = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_samplesData, (capacityAndFlags & 0x3fffffff) * 8);
    }
    m_samplesData = 0;
    m_samplesCapacityAndFlags = 0x80000000;
    vtable = DAT_142c4a7c0;
}
}   // namespace f4m_1419cc580

// @f4 0x1419cc5e0
namespace f4m_1419cc5e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];

void* FUN_1419cc5e0(Object* apArg1)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value & 0x3fffffff) * 8);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419cc5e0

// @f4 0x1419cc6b0
namespace f4m_1419cc6b0 {
// src: PC_PDB_2019 0x1419cc6b0
// hkbBoolVariableSequencedData::operator delete
// Returns the class's blocks to the thread's memory router.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
};

// The per-thread allocator state reached through the thread's TLS slot.
class hkThreadMemory
{
public:
	unsigned char m_state[0x58];
	hkMemoryAllocator* m_memoryRouter;   // 0x58
};

// TLS slot of the thread's hkThreadMemory.
extern uint32_t DAT_145b02960;

class hkbBoolVariableSequencedData
{
public:
	static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbBoolVariableSequencedData::operator delete(void* p, unsigned __int64 nbytes)
{
	// The class allocator records the block's size in the two bytes at offset 0xa;
	// 0xFFFF means it recorded none and the caller's size is used.
	const uint16_t recordedSize = *reinterpret_cast<const uint16_t*>(static_cast<const char*>(p) + 0xa);
	unsigned __int64 size = nbytes;
	if (recordedSize != 0xffff)
	{
		size = recordedSize;
	}
	hkThreadMemory* threadMemory = static_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
	threadMemory->m_memoryRouter->blockFree(p, static_cast<int>(size));
}
}   // namespace f4m_1419cc6b0

// @f4 0x1419cc700
namespace f4m_1419cc700 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419cc700(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419cc700

// @f4 0x1419cc750
namespace f4m_1419cc750 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419cc750(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419cc750

// @f4 0x1419cc7a0
namespace f4m_1419cc7a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419cc7a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419cc7a0

// @f4 0x1419cc7f0
namespace f4m_1419cc7f0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hkbSequencedData : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1419cc7f0
void hkbSequencedData::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
	router->heap->blockFree(p, numBytes);
}
}   // namespace f4m_1419cc7f0

// @f4 0x1419cc980
namespace f4m_1419cc980 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

class __declspec(novtable) hkbSequencedData : public hkReferencedObject
{
public:
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hkbIntVariableSequencedData : public hkbSequencedData
{
public:
    struct Sample
    {
        float time;
        int value;
    };

    virtual ~hkbIntVariableSequencedData() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkbIntVariableSequencedData* object = static_cast<hkbIntVariableSequencedData*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_1419cc980(uint32_t flags);

    hkArray<Sample> m_samples;          // 0x10
    int m_variableIndex;                // 0x20
};

// src: PC_PDB_2019 0x1419cc980
void* hkbIntVariableSequencedData::FUN_1419cc980(uint32_t flags)
{
    this->hkbIntVariableSequencedData::~hkbIntVariableSequencedData();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1419cc980

// @f4 0x1419cca20
namespace f4m_1419cca20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

class __declspec(novtable) hkbSequencedData : public hkReferencedObject
{
public:
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hkbRealVariableSequencedData : public hkbSequencedData
{
public:
    struct Sample
    {
        float time;
        float value;
    };

    virtual ~hkbRealVariableSequencedData() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkbRealVariableSequencedData* object = static_cast<hkbRealVariableSequencedData*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_1419cca20(uint32_t flags);

    hkArray<Sample> m_samples;          // 0x10
    int m_variableIndex;                // 0x20
};

// src: PC_PDB_2019 0x1419cca20
void* hkbRealVariableSequencedData::FUN_1419cca20(uint32_t flags)
{
    this->hkbRealVariableSequencedData::~hkbRealVariableSequencedData();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1419cca20

// @f4 0x1419ccac0
namespace f4m_1419ccac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419ccac0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419ccac0

// @f4 0x1419ccb20
namespace f4m_1419ccb20 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419ccb20(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419ccb20

// @f4 0x1419ccb80
namespace f4m_1419ccb80 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419ccb80(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419ccb80

// @f4 0x1419ccbe0
namespace f4m_1419ccbe0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419ccbe0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419ccbe0

// @f4 0x1419ccc40
namespace f4m_1419ccc40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419ccc40)

struct hkMemoryAllocator_1419ccc40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419ccc40 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1419ccc40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419ccc40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419ccc40<Elem_1419ccc40>;
}   // namespace f4m_1419ccc40

// @f4 0x1419ccce0
namespace f4m_1419ccce0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ccce0)

struct hkMemoryAllocator_1419ccce0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419ccce0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419ccce0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ccce0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ccce0<Elem_1419ccce0>;
}   // namespace f4m_1419ccce0

// @f4 0x1419ccd40
namespace f4m_1419ccd40 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ccd40)

struct hkMemoryAllocator_1419ccd40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419ccd40 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419ccd40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ccd40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ccd40<Elem_1419ccd40>;
}   // namespace f4m_1419ccd40

// @f4 0x1419ccda0
namespace f4m_1419ccda0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ccda0)

struct hkMemoryAllocator_1419ccda0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419ccda0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419ccda0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ccda0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ccda0<Elem_1419ccda0>;
}   // namespace f4m_1419ccda0

// @f4 0x1419cce00
namespace f4m_1419cce00 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419cce00)

struct hkMemoryAllocator_1419cce00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419cce00 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1419cce00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419cce00*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419cce00<Elem_1419cce00>;
}   // namespace f4m_1419cce00

// @f4 0x1419cceb0
namespace f4m_1419cceb0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142def528;

void FUN_1419cceb0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142def528;
    }
}
}   // namespace f4m_1419cceb0

// @f4 0x1419cced0
namespace f4m_1419cced0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419cced0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cced0

// @f4 0x1419ccee0
namespace f4m_1419ccee0 {
extern unsigned char DAT_142def528[];

void* FUN_1419ccee0()
{
    return DAT_142def528;
}
}   // namespace f4m_1419ccee0

// @f4 0x1419ccef0
namespace f4m_1419ccef0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142def528[];

Object* FUN_1419ccef0(Object* apArg1)
{
    apArg1->m0 = DAT_142def528;
    return apArg1;
}
}   // namespace f4m_1419ccef0

// @f4 0x1419ccf00
namespace f4m_1419ccf00 {
// src: PC_PDB_2019 0x1419ccf00

class __declspec(novtable) hkbSequenceStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;      // +0x10
    hkArray<hkStringPtr> m_variableNames;   // +0x20
    virtual ~hkbSequenceStringData() throw();
};

hkbSequenceStringData::~hkbSequenceStringData() throw()
{
}
}   // namespace f4m_1419ccf00
