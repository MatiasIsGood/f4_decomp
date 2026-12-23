// src/f4staging/f4blk_141cc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x141cc5020
namespace f4m_141cc5020 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141cc5020(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141cc5020

// @f4 0x141cc5040
namespace f4m_141cc5040 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries_141cc5040(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x18);
    return fields;
}
}   // namespace f4m_141cc5040

// @f4 0x141cc50a0
namespace f4m_141cc50a0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142e30258[];
void FUN_141bb65f0(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Object* FUN_141cc50a0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	FUN_141bb65f0(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4);
	apThis->pVtable = DAT_142e30258;
	return apThis;
}
}   // namespace f4m_141cc50a0

// @f4 0x141cc50d0
namespace f4m_141cc50d0 {
struct DispatchObject141cc50d0 { const void* dispatch; };
extern const char DAT_142e30258[];
void FUN_141bb6640(DispatchObject141cc50d0* self);

DispatchObject141cc50d0* FUN_141cc50d0(DispatchObject141cc50d0* self)
{
    FUN_141bb6640(self);
    self->dispatch = DAT_142e30258;
    return self;
}
}   // namespace f4m_141cc50d0

// @f4 0x141cc5110
namespace f4m_141cc5110 {
class RendererResourceManager
{
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot0a() {}
    virtual void slot0b() {}
    virtual void slot0c() {}
    virtual void slot0d() {}
    virtual void slot0e() {}
    virtual void slot0f() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot1a() {}
    virtual void slot1b() {}
    virtual void slot1c() {}
    virtual void slot1d() {}
    virtual void slot1e() {}
    virtual void slot1f() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void* CreateVertexBuffer(unsigned int* size, void* source, unsigned int flags, void* reserved);
};

extern RendererResourceManager* DAT_145c08f08;
extern const unsigned char DAT_142c5b038[];

void FUN_141cc2c50(void* object);

class BSMultiStreamInstanceTriShape
{
public:
    struct InstanceGroup
    {
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible,
                      unsigned int auiNumTriangles, unsigned int auiInstanceCount,
                      unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance); // src: PC_PDB_2019 0x141cc5110

        void* vtable;
        unsigned __int64 unk08;
        unsigned __int64 unk10;
        unsigned __int64 unk18;
        NiPoint3 center;
        unsigned int unk2c;
        NiPoint3 halfExtents;
        unsigned int unk3c;
        void* pVertexStream;
        unsigned int uiNumTriangles;
        unsigned int uiInstanceCount;
        bool bVisible;
        bool bHidden;
    };
};

BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends,
                                                             bool abVisible, unsigned int auiNumTriangles,
                                                             unsigned int auiInstanceCount,
                                                             unsigned short* apfInstanceData,
                                                             unsigned int auiFloatsPerInstance)
{
    FUN_141cc2c50(this);
    this->vtable = (void*)DAT_142c5b038;
    this->center = arCenter;
    this->halfExtents = arHalfExtends;
    unsigned char* bytes = (unsigned char*)this;
    bytes[0x50] = abVisible;
    this->uiNumTriangles = auiNumTriangles;
    bytes[0x51] = false;
    this->uiInstanceCount = auiInstanceCount;
    unsigned int uisize = auiInstanceCount * auiFloatsPerInstance * 2;
    this->pVertexStream = DAT_145c08f08->CreateVertexBuffer(&uisize, apfInstanceData, 0, 0);
}
}   // namespace f4m_141cc5110

// @f4 0x141cc53d0
namespace f4m_141cc53d0 {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cc53d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::FUN_141cc53d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cc53d0

// @f4 0x141cc5410
namespace f4m_141cc5410 {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cc5410();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMultiStreamInstanceTriShape_GroupAttachTaskArray::FUN_141cc5410()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cc5410

// @f4 0x141cc5460
namespace f4m_141cc5460 {
extern "C" void* DAT_145c08f08;
extern "C" long DAT_145c08e70;
extern "C" void* DAT_142c4cc38;

extern "C" void FUN_141cc5460(void* self)
{
    void* obj = DAT_145c08f08;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*);
    Func func = reinterpret_cast<Func>(vtable[0x148 / 8]);
    func(obj, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40));
    *reinterpret_cast<void**>(self) = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141cc5460

// @f4 0x141cc54d0
namespace f4m_141cc54d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb6680(void*, int);

void* FUN_141cc54d0(void* apArg1, int apArg2)
{
    FUN_141bb6680(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc54d0

// @f4 0x141cc5530
namespace f4m_141cc5530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cc3270(void*, int);

void* FUN_141cc5530(void* apArg1, int apArg2)
{
    FUN_141cc3270(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cc5530

// @f4 0x141cc5590
namespace f4m_141cc5590 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* vf41(void*);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};


extern Object* DAT_145c08f08;
extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141cc5590(Object2* apArg1, int apArg2)
{
    DAT_145c08f08->vf41(apArg1->m40);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cc5590

// @f4 0x141cc5610
namespace f4m_141cc5610 {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSMultiStreamInstanceTriShape_InstanceGroup* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::Add(BSMultiStreamInstanceTriShape_InstanceGroup* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSMultiStreamInstanceTriShape_InstanceGroup*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSMultiStreamInstanceTriShape_InstanceGroup**>(data)[index]) BSMultiStreamInstanceTriShape_InstanceGroup*(item);
    }
    return index;
}
}   // namespace f4m_141cc5610

// @f4 0x141cc5670
namespace f4m_141cc5670 {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMultiStreamInstanceTriShape_InstanceGroup*));
}
}   // namespace f4m_141cc5670

// @f4 0x141cc56b0
namespace f4m_141cc56b0 {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMultiStreamInstanceTriShape_GroupAttachTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSMultiStreamInstanceTriShape::GroupAttachTask) */);
}
}   // namespace f4m_141cc56b0

// @f4 0x141cc56f0
namespace f4m_141cc56f0 {
struct BSMultiStreamInstanceTriShape_InstanceGroup;  // BSMultiStreamInstanceTriShape::InstanceGroup

// BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_InstanceGroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMultiStreamInstanceTriShape_InstanceGroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cc56f0

// @f4 0x141cc5720
namespace f4m_141cc5720 {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMultiStreamInstanceTriShape_GroupAttachTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cc5720

// @f4 0x141cc5760
namespace f4m_141cc5760 {
// Does nothing (an empty override or callback).
void FUN_141cc5760()
{
}
}   // namespace f4m_141cc5760

// @f4 0x141cc5770
namespace f4m_141cc5770 {
struct NiRTTI;
extern const NiRTTI DAT_14609be50;

class BSInstanceTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSInstanceTriShape::GetRTTI() const
{
    return &DAT_14609be50;
}
}   // namespace f4m_141cc5770

// @f4 0x141cc5780
namespace f4m_141cc5780 {
struct NiRTTI;
extern const NiRTTI DAT_146098d20;

class BSMultiStreamInstanceTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiStreamInstanceTriShape::GetRTTI() const
{
    return &DAT_146098d20;
}
}   // namespace f4m_141cc5780

// @f4 0x141cc5790
namespace f4m_141cc5790 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141cc5790(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141cc5790(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_141cc5790

// @f4 0x141cc57d0
namespace f4m_141cc57d0 {
struct BSMultiStreamInstanceTriShape_GroupAttachTask;  // BSMultiStreamInstanceTriShape::GroupAttachTask

// BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator>
struct BSMultiStreamInstanceTriShape_GroupAttachTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSMultiStreamInstanceTriShape_GroupAttachTaskArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BSMultiStreamInstanceTriShape::GroupAttachTask) */);
}
}   // namespace f4m_141cc57d0

// @f4 0x141cc5820
namespace f4m_141cc5820 {
void FUN_141cc5820(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 24);
    array->elements.size -= count;
}
}   // namespace f4m_141cc5820

// @f4 0x141cc5880
namespace f4m_141cc5880 {
// src: PC_PDB_2019 0x141cc5880

namespace BSResource {
    enum ErrorCode { ERROR_OK = 0 };
    class Stream;
    class Location;
}

struct BSTSmartPointerIntrusiveRefCount {};

template <typename T, typename Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer() throw() : m_pObject(0) {}
};

class BSFixedString {
public:
    char const* m_data;
    BSFixedString(char const* text) throw();
    BSFixedString() throw() {}
};

namespace BSResource {
ErrorCode GetOrCreateStream(char const* name,
                            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& out,
                            bool writeable,
                            Location* location) throw();
}

namespace BSResource {
class Location {
public:
    void** vtbl;
    bool bMounted;
};
}

namespace BSResource {
class Stream {
public:
    void** m_vtable;
    unsigned int m_pad08;
    volatile long m_refCount;

    int lockAndQuery() throw()
    {
        typedef int (*Fn)(Stream*);
        return ((Fn)m_vtable[1])(this);
    }
};
}

struct BSIOStreamTraits {
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    unsigned char pad[7];
    BSFixedString FileName;

    BSIOStreamTraits(char const* apNameText, bool abWriteable,
                     BSResource::Location* apOptionalStart, bool abFullReadHint) throw();
};

// src: PC_PDB_2019 0x141cc5880
BSIOStreamTraits::BSIOStreamTraits(char const* apNameText, bool abWriteable,
                                   BSResource::Location* apOptionalStart, bool abFullReadHint) throw()
    : spStream(), bValid(false), FileName(apNameText)
{
    BSResource::ErrorCode e = BSResource::GetOrCreateStream(apNameText, spStream, abWriteable, apOptionalStart);
    if (e == BSResource::ERROR_OK)
    {
        bool addHint;
        if (!abWriteable && abFullReadHint != abWriteable)
            addHint = true;
        else
            addHint = false;

        BSResource::Stream* pStream = spStream.m_pObject;
        unsigned int mask = addHint ? 14 : 10;

        long oldVal, newVal;
        do
        {
            oldVal = pStream->m_refCount;
            newVal = oldVal | mask;
        } while (_InterlockedCompareExchange(&pStream->m_refCount, newVal, oldVal) != oldVal);

        bValid = (pStream->lockAndQuery() == 0);
    }
}
}   // namespace f4m_141cc5880

// @f4 0x141cc5940
namespace f4m_141cc5940 {
class BSFixedString
{
public:
    BSFixedString();

    const char* pData;
};

namespace BSResource
{
    enum ErrorCode
    {
        kErrorNone = 0,
        kErrorInvalidParameter = 6
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;

        void IncRef()
        {
            long iOld = (long)uiFlags;
            long iExpected;
            do
            {
                iExpected = iOld;
                iOld = _InterlockedCompareExchange((long*)&uiFlags, iExpected + 0x1000, iExpected);
            } while (iOld != iExpected);
        }

        void SetFlags(unsigned int auiFlags)
        {
            long iOld;
            do
            {
                iOld = (long)uiFlags;
            } while (_InterlockedCompareExchange((long*)&uiFlags, iOld | auiFlags, iOld) != iOld);
        }

        bool QWritable() const { return (uiFlags & 1) != 0; }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        virtual void v02();
        virtual void v03();
        virtual void v04();
        virtual void v05();
        virtual void v06();
        virtual void v07();
        virtual void v08();
        virtual void v09();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual bool GetName(BSFixedString& aName) const;

        ErrorCode Open(bool abWriteable, bool abFullReadHint)
        {
            if ((uiFlags & 1) != (unsigned int)abWriteable)
                return kErrorInvalidParameter;
            bool bFullRead = !abWriteable && abFullReadHint;
            unsigned int uiOpenFlags = bFullRead ? 0xe : 0xa;
            SetFlags(uiOpenFlags);
            return DoOpen();
        }
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        T* p = arPtr.pPtr;
        if (p)
            p->IncRef();
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIOStreamTraits
{
public:
    BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, bool abWriteable, bool abFullReadHint);

    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;   // 00
    bool bValid;                                                                       // 08
    BSFixedString FileName;                                                            // 10
};

// src: PC_PDB_2019 0x141cc5940
BSIOStreamTraits::BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, bool abWriteable, bool abFullReadHint)
    : spStream(arspStream), bValid(spStream && spStream->Open(abWriteable, abFullReadHint) == BSResource::kErrorNone)
{
    if (spStream)
        spStream->GetName(FileName);
}
}   // namespace f4m_141cc5940

// @f4 0x141cc5a20
namespace f4m_141cc5a20 {
namespace BSResource
{
    enum ErrorCode { kSuccess = 0 };

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;   // slot 6

        uint32_t uiTotalSize;       // 0x08
        uint32_t uiFlags;           // 0x0c

    };
}

template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

struct BSIOStreamTraits
{
    unsigned int Read(void* apDest, unsigned int auiBytes);

    BSTSmartPointer<BSResource::Stream> spStream;   // 0x00
    bool bValid;                                    // 0x08
    char pad09[7];
    void* FileName;                                 // 0x10
};

// src: PC_PDB_2019 0x141cc5a20
unsigned int BSIOStreamTraits::Read(void* apDest, unsigned int auiBytes)
{
    uint64_t uiread = 0;
    bValid = spStream && !(spStream->uiFlags & 1) && spStream->DoRead(apDest, auiBytes, uiread) == BSResource::kSuccess && uiread != 0;
    return (unsigned int)uiread;
}
}   // namespace f4m_141cc5a20

// @f4 0x141cc5a80
namespace f4m_141cc5a80 {
namespace BSResource
{
enum ErrorCode
{
    kNone = 0
};

class Stream
{
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* aInfo);
    virtual ErrorCode DoClone(void* aspOut) const;
    virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;
    virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
    virtual ErrorCode DoWrite(const void* apBuffer, uint64_t auiBytes, uint64_t& auiWrite) const;

    bool IsWritable() const { return (iFlags & 1) != 0; }

    uint32_t uiTotalSize;
    uint32_t iFlags;
};
}

template <class T, class RefManager>
struct BSTSmartPointer
{
    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

struct BSIOStreamTraits
{
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    BSFixedString FileName;

    unsigned int Write(const void* apSource, unsigned int auiBytes);
};

// src: PC_PDB_2019 0x141cc5a80
unsigned int BSIOStreamTraits::Write(const void* apSource, unsigned int auiBytes)
{
    uint64_t uiwrite = 0;
    BSResource::Stream* stream = spStream.pObject;
    bValid = stream && stream->IsWritable() && stream->DoWrite(apSource, auiBytes, uiwrite) == BSResource::kNone && uiwrite != 0;
    return static_cast<unsigned int>(uiwrite);
}
}   // namespace f4m_141cc5a80

// @f4 0x141cc5ae0
namespace f4m_141cc5ae0 {
// The interface the stored object exposes; the tenth slot is queried.
struct Object
{
    virtual void slot0();                                  // 0x00
    virtual void slot1();                                  // 0x08
    virtual void slot2();                                  // 0x10
    virtual void slot3();                                  // 0x18
    virtual void slot4();                                  // 0x20
    virtual void slot5();                                  // 0x28
    virtual void slot6();                                  // 0x30
    virtual void slot7();                                  // 0x38
    virtual void slot8();                                  // 0x40
    virtual int32_t slot9(int64_t index, int32_t mode, int64_t* out);   // 0x48
};

// The lookup state.
struct Self
{
    Object* object;           // 0x00
    uint8_t found;            // 0x08
};

// Asks the stored object to resolve the index and records whether it did.
extern "C" int32_t FUN_141cc5ae0(Self* self, int32_t index, int32_t mode)
{
    int64_t out = 0;
    if (self->object != 0 && self->object->slot9(index, mode, &out))
    {
        self->found = 1;
        return (int32_t)out;
    }
    self->found = 0;
    return (int32_t)out;
}
}   // namespace f4m_141cc5ae0
