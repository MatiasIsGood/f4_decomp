// src/f4staging/f4blk_141760000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x14176b050
namespace f4m_14176b050 {
// FUN_14176b050: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void FUN_14176b050(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;  // src: RTTI
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

class __single_inheritance hknpConstraintCollisionFilter;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpConstraintId>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld*, hknpConstraintId)>::FUN_14176b050(hknpWorld* p0, hknpConstraintId p1);
}   // namespace f4m_14176b050

// @f4 0x14176b070
namespace f4m_14176b070 {
int FUN_14176b070(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_14176b070

// @f4 0x14176b090
namespace f4m_14176b090 {
// src: Havok (hkCommand header)
class hkCommand
{
public:
    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

class hkPrimaryCommandDispatcher;

// hkPrimaryCommandDispatcher::exec (unbound)
void FUN_1417699f0(hkPrimaryCommandDispatcher* dispatcher, const hkCommand* command);

// src: Havok (hkBlockStreamBase)
class hkBlockStreamBase
{
public:
    class Block;

    class Range
    {
    public:
        bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Reader
    {
    public:
        void setToRange(const Range* range);

        template <class T>
        const T* access()
        {
            return (const T*)m_currentByteLocation;
        }

        template <class T>
        const T* advance(int numBytes)
        {
            m_numElementsToReadInThisBlock--;
            if (m_numElementsToReadInThisBlock > 0)
            {
                const char* next = m_currentByteLocation + numBytes;
                m_currentByteLocation = next;
                return (const T*)next;
                return (const T*)m_currentByteLocation;
            }
            return (const T*)advanceToNewBlock();
        }

    protected:
        const void* advanceToNewBlock();

        const Block* m_currentBlock;
        const char* m_currentByteLocation;
        int m_numElementsToReadInOtherBlocks;
        int m_numElementsToReadInThisBlock;
        void* m_blockStream;
    };
};

// src: Havok (hkArray, reduced)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hknpGrid<T>)
template <class T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
};

// src: PC_PDB_2019 0x14176b090
void hknpCommandGrid::dispatchCommands(hkPrimaryCommandDispatcher* dispatcher)
{
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        const hkBlockStreamBase::LinkedRange* range = &m_entries[i];
        if (range->isEmpty())
        {
            continue;
        }
        do
        {
            hkBlockStreamBase::Reader reader;
            reader.setToRange(range);
            for (const hkCommand* command = reader.access<hkCommand>(); command;
                 command = reader.advance<hkCommand>(command->m_sizePaddedTo16))
            {
                FUN_1417699f0(dispatcher, command);
            }
            range = range->m_next;
        } while (range);
    }
}
}   // namespace f4m_14176b090

// @f4 0x14176b170
namespace f4m_14176b170 {
struct Object;

struct Member50_Object
{
	char data[0xf0];
};

struct Member140_Object
{
	char data[0x180];
};

struct Member2e0_Object
{
	char data[0xdc];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
	Member140_Object k140;
	void* p2c0;
	unsigned int u2c8;
	unsigned int u2cc;
	char pad2d0[0x10];
	Member2e0_Object k2e0;
	unsigned int u3bc;
	unsigned __int64 u3c0;
};

void FUN_14151ea40(void*, float);

Object* FUN_14176b170(Object* apThis)
{
	FUN_14151ea40(&apThis->k50, 0.01f);
	FUN_14151ea40(&apThis->k140, 0.01f);
	apThis->u2cc = 0x80000018;
	apThis->p2c0 = &apThis->k2e0;
	apThis->u2c8 = 0;
	apThis->u3bc = 0;
	apThis->u3c0 = 0;
	return apThis;
}
}   // namespace f4m_14176b170

// @f4 0x14176b490
namespace f4m_14176b490 {
struct Child_14176b490
{
    char pad00[0x10];
    char sub[1];                // 0x10
};

struct Owner_14176b490
{
    char pad00[0x270];
    void* field270;             // 0x270
    char pad278[0x28];
    char block2a0[8];           // 0x2a0
    uint32_t count2a8;          // 0x2a8
    char pad2ac[0xf4];
    Child_14176b490* child;     // 0x3a0

    void FUN_14176b490(void* arg);
};

void FUN_14175e740(void* sub);
void FUN_14175dba0(void* arg, void* field270, void* block);

void Owner_14176b490::FUN_14176b490(void* arg)
{
    if (child)
        FUN_14175e740(child->sub);
    if (count2a8)
        FUN_14175dba0(arg, field270, block2a0);
}
}   // namespace f4m_14176b490

// @f4 0x14176b4f0
namespace f4m_14176b4f0 {
extern "C" void FUN_14175e740(void* self);
extern "C" void FUN_14176b090(void* self, void* arg);

struct Cls_14176b4f0 {
    uint8_t unk00[0x3a0];
    void* ptr3a0;
    void* ptr3a8;
};

extern "C" void FUN_14176b4f0(Cls_14176b4f0* self, void* arg)
{
    if (self->ptr3a8 != nullptr) {
        void* p = self->ptr3a0;
        if (p != nullptr) {
            FUN_14175e740(reinterpret_cast<uint8_t*>(p) + 0x10);
        }
        if (arg == nullptr) {
            void** vtable = *reinterpret_cast<void***>(self);
            arg = vtable[0x598 / 8];
        }
        FUN_14176b090(self->ptr3a8, arg);
    }
}
}   // namespace f4m_14176b4f0

// @f4 0x14176b550
namespace f4m_14176b550 {
// The TLS slot holding the per-thread heap, and the Win32 accessor for it.
extern "C" {
    extern unsigned long DAT_145b02960;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: Havok hkAllocator vtable - deallocate is the third virtual method.
struct hkAllocator {
    virtual void reserve0() = 0;
    virtual void reserve1() = 0;
    virtual void deallocate(void* block, unsigned long size) = 0;
};

// src: Havok hkThreadMemory layout - the allocator lives at offset 0x58.
struct hkThreadMemory {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkAllocator* allocator;
};

// Releases one tracked element and frees its 0x58-byte block.
void FUN_141764f30(void* item);

// Destroys the subobject embedded at offset 0x2a0.
void FUN_14175db30(void* subobject, void* arg);

// src: vtable layout - slot 8 unregisters the tracked list from its owner.
struct UnregisterInterface {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void unregister(void* list, int flags) = 0;
};

// Owner object referenced through offset 0x30.
struct Owner {
    char unk00[0x568];
    UnregisterInterface* iface;
};

// Polymorphic object owned through offset 0x3a0.  src: RTTI
struct Owned {
    virtual ~Owned() {}
};

// Layout of the object this routine tears down.
struct Target {
    char unk00[0x30];
    Owner* owner;
    char unk38[0x238];
    void* first;
    void* last;
    void* capacity;
    char listHead[0x18];
    char subobject[0x100];
    Owned* owned;
};

// Frees a single tracked element through the thread-local allocator.
static void releaseItem(void* item)
{
    FUN_141764f30(item);
    hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
    memory->allocator->deallocate(item, 0x58);
}

void FUN_14176b550(Target* self, void* arg2, void* arg3)
{
    delete self->owned;
    self->owned = nullptr;
    FUN_14175db30(self->subobject, arg3);

    if (self->first != self->last && self->first)
        releaseItem(self->first);
    if (self->last)
        releaseItem(self->last);

    self->first = nullptr;
    self->last = nullptr;
    self->capacity = nullptr;
    self->owner->iface->unregister(&self->listHead, 3);
}
}   // namespace f4m_14176b550

// @f4 0x14176b650
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14176b650 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14176b650 (symbol map: hknpSimulationThreadContext::resetCommandStreamAndWriter,
//      hkBlockStreamBase::Stream::reset and hkBlockStreamBase::Writer::setToStartOfStream; the command writer at +0x3a0
//      is an hkBlockStreamCommandWriter whose block stream writer sits at +0x10, and the range at +0x3b0 is set to the
//      writer's start point)

class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    class Block;

    class Stream
    {
    public:
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);

        void* m_allocator;          // 00
        int m_numTotalElements;     // 08
    };

    class Writer
    {
    public:
        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);

        Stream* m_blockStream;          // 00
        Block* m_currentBlock;          // 08
        int m_currentByteLocation;      // 10
        int m_currentBlockNumElems;     // 14
    };

    class Range
    {
    public:
        void setStartPoint(const Writer* it)
        {
            // Q14: everything read from the writer before the range is written, as the game orders it
            const Stream* stream = it->m_blockStream;
            const hkUint16 byteOffset = hkUint16(it->m_currentByteLocation);
            const hkUint16 blockNumElements = hkUint16(it->m_currentBlockNumElems);
            const int numElements = -(stream->m_numTotalElements + it->m_currentBlockNumElems);
            Block* block = it->m_currentBlock;
            m_startBlock = block;
            m_startByteOffset = byteOffset;
            m_startBlockNumElements = blockNumElements;
            m_numElements = numElements;
        }

        Block* m_startBlock;                // 00
        hkUint16 m_startByteOffset;         // 08
        hkUint16 m_startBlockNumElements;   // 0a
        int m_numElements;                  // 0c
    };
};

class hkBlockStreamCommandWriter14176b650 : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;   // 10
};

// src: RTTI
class hknpSimulationThreadContext
{
public:
    void resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator* tempAllocator,
                                     hkThreadLocalBlockStreamAllocator* heapAllocator);

    uint8_t unk000[0x278];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;   // 278
    uint8_t unk280[0x2a0 - 0x280];
    hkBlockStreamBase::Stream m_commandBlockStream;       // 2a0
    uint8_t unk2b0[0x3a0 - 0x2b0];
    hkBlockStreamCommandWriter14176b650* m_commandWriter;          // 3a0
    uint8_t unk3a8[0x3b0 - 0x3a8];
    hkBlockStreamBase::Range m_commandRange;              // 3b0
};

void hknpSimulationThreadContext::resetCommandStreamAndWriter(hkThreadLocalBlockStreamAllocator* tempAllocator,
                                                              hkThreadLocalBlockStreamAllocator* heapAllocator)
{
    m_commandBlockStream.reset(heapAllocator);
    if (m_commandWriter) {
        m_commandWriter->m_writer.setToStartOfStream(m_heapAllocator, &m_commandBlockStream);
        m_commandRange.setStartPoint(&m_commandWriter->m_writer);
    }
}
}   // namespace f4m_14176b650
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14176b800
namespace f4m_14176b800 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_14176b800(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14176b800

// @f4 0x14176b830
namespace f4m_14176b830 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_14176b830()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x58);
}
}   // namespace f4m_14176b830

// @f4 0x14176b860
namespace f4m_14176b860 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_14176b860(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x58);
    }
}
}   // namespace f4m_14176b860

// @f4 0x14176b9a0
namespace f4m_14176b9a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_141764f30(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_14176b9a0(void* p, uint32_t flags) {
    FUN_141764f30(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x58);
    }
    return p;
}
}   // namespace f4m_14176b9a0

// @f4 0x14176ba60
namespace f4m_14176ba60 {
class hknpModifierManager
{
public:
    unsigned char m_padding00_618[0x618];
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_padding00_150[0x150];
    hknpModifierManager* m_modifierManager;
    unsigned char m_padding158_690[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpModifierManager* getModifierManager();
};

// src: PC_PDB_2019 0x14176ba60
hknpModifierManager* hknpWorld::getModifierManager()
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    return m_modifierManager;
}
}   // namespace f4m_14176ba60

// @f4 0x14176bab0
namespace f4m_14176bab0 {
extern "C" {
void FUN_14175e860(void*, void*, void*, void*, const void*);
void* FUN_14175e7b0(void*);
const void* FUN_14175e8e0(void*);
void FUN_14175eab0(void*, const void*);
}

struct StreamObj {
    uint64_t pad0;
    int32_t numElements;
};

struct WriterObj {
    StreamObj* stream;
    char* curBlock;
    int32_t curByteLocation;
    int32_t curElementCount;
};

struct ConsumerObj {
    void* stream;
    const char* curElem;
    uint32_t pad10;
    int32_t numRemaining;
    uint8_t pad18[0x18];
};

struct RangeObj {
    char* startBlock;
    uint16_t startByte;
    uint16_t startElem;
    int32_t numElements;
};

struct TaskObj {
    uint8_t pad0[0x15];
    uint8_t flag15;
    uint16_t val16;
    uint8_t pad18[8];
    RangeObj range;
};

struct WorldObj {
    uint8_t pad0[0x278];
    void* blockAlloc;
};

struct ElemHeader {
    uint64_t f0;
    uint8_t type8;
    uint8_t sizeIn16;
    uint8_t padA[0xe];
    uint16_t f18;
    uint8_t f1a;
    uint8_t pad1b[0xd];
    uint64_t f28;
    uint16_t f30;
};

extern "C" void FUN_14176bab0(void* self, WorldObj* world, TaskObj* task, void* inStream, void* outStream, WriterObj* writer) {
    ConsumerObj consumer;
    FUN_14175e860(&consumer, world->blockAlloc, inStream, outStream, &task->range);

    RangeObj* r = &task->range;
    StreamObj* st = writer->stream;
    uint16_t startByte = (uint16_t)writer->curByteLocation;
    uint16_t startElem = (uint16_t)writer->curElementCount;
    int32_t negCount = -(st->numElements + writer->curElementCount);
    char* startBlock = writer->curBlock;
    r->startBlock = startBlock;
    r->startByte = startByte;
    r->startElem = startElem;
    r->numElements = negCount;

    const ElemHeader* elem = (const ElemHeader*)consumer.curElem;
    while (elem) {
        int32_t byteSize = (int32_t)elem->sizeIn16 << 4;
        ElemHeader* dst;
        if (writer->curByteLocation + byteSize <= 0xfe0) {
            dst = (ElemHeader*)(writer->curBlock + 0x20 + writer->curByteLocation);
        } else {
            dst = (ElemHeader*)FUN_14175e7b0(writer);
        }

        int32_t count = elem->sizeIn16;
        const __m128* src16 = (const __m128*)elem;
        __m128* dst16 = (__m128*)dst;
        do {
            *dst16++ = *src16++;
        } while (--count > 0);

        if (dst->type8 == 1 && dst->sizeIn16 > 2) {
            dst->f28 = 0;
            dst->f30 = 0;
        } else if (dst->type8 == 2) {
            dst->f1a = 0;
            dst->f18 = 0;
        }

        writer->curByteLocation += (int32_t)elem->sizeIn16 << 4;
        writer->curElementCount++;
        int32_t rem = consumer.numRemaining - 1;
        const char* nextElem = consumer.curElem + ((int32_t)elem->sizeIn16 << 4);
        consumer.numRemaining = rem;
        if (rem > 0) {
            consumer.curElem = nextElem;
            elem = (const ElemHeader*)nextElem;
        } else {
            elem = (const ElemHeader*)FUN_14175e8e0(&consumer);
        }
    }

    FUN_14175eab0(r, writer);
    task->val16 = 0;
    task->flag15 = 0;
}
}   // namespace f4m_14176bab0

// @f4 0x14176bc40
namespace f4m_14176bc40 {
// Havok types (not in shared headers, flagged Q5)

struct hknpCollisionCacheDestructReason {
    enum Enum {};
};

struct hknpCollisionCache {
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_type;
    unsigned char m_sizeDiv16;
    unsigned char m_scratch;
    unsigned short m_linearTim;
    unsigned short m_qualityFlagsOrTriggerFlags;
};

struct hknpCollisionCacheStream {};

struct hknpCdBodyBase {
    void *m_body;
    void *m_quality;
    void *m_motion;
    void *m_rootShape;
    void *m_material;
    unsigned int m_shapeKey;
    char pad_2c[4];
};

struct hknpModifierManager {};

struct hknpSimulationThreadContext {
    char pad_0[0x30];
    hknpModifierManager *m_modifierManager;
};

struct hknpModifierSharedData {};

struct hknpCollisionDetector {
    virtual ~hknpCollisionDetector() {}
    virtual void destructCollisionCache() {}
    virtual void collideWithChildren() = 0;
    virtual void destructAndKillJacobian(
        const hknpSimulationThreadContext *tl,
        const hknpModifierSharedData *sharedData,
        hknpCollisionCache *cacheToDestruct,
        hknpCollisionCacheStream *childCdCacheStream,
        hknpCollisionCacheStream *childCdCacheStreamPpu,
        hknpCdBodyBase *cdBodyA,
        hknpCdBodyBase *cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason) = 0;
};

struct hknpCompositeCollisionDetector : hknpCollisionDetector {
    virtual void destructAndKillJacobian(
        const hknpSimulationThreadContext *tl,
        const hknpModifierSharedData *sharedData,
        hknpCollisionCache *cacheToDestruct,
        hknpCollisionCacheStream *childCdCacheStream,
        hknpCollisionCacheStream *childCdCacheStreamPpu,
        hknpCdBodyBase *cdBodyA,
        hknpCdBodyBase *cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

struct hkBlockStreamBase {
    struct Range {
        const void *m_start;
        const void *m_end;
        unsigned int m_numElements;
        unsigned int m_elementSize;
    };
    struct Reader {
        void *pad_0;
        const void *m_currentByteLocation;
        char pad_10[4];
        int m_numElementsToReadInThisBlock;
    };
};

extern "C" void FUN_14175e560(hkBlockStreamBase::Reader *reader, const hkBlockStreamBase::Range *range);
extern "C" const void *FUN_14175e5b0(hkBlockStreamBase::Reader *reader);

void hknpCompositeCollisionDetector::destructAndKillJacobian(  // src: PC_PDB_2019 0x14176bc40
    const hknpSimulationThreadContext *tl,
    const hknpModifierSharedData *sharedData,
    hknpCollisionCache *cacheToDestruct,
    hknpCollisionCacheStream *childCdCacheStream,
    hknpCollisionCacheStream *childCdCacheStreamPpu,
    hknpCdBodyBase *cdBodyA,
    hknpCdBodyBase *cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    hkBlockStreamBase::Reader childReader;
    FUN_14175e560(&childReader, (const hkBlockStreamBase::Range *)&cacheToDestruct[2]);
    const void *m_currentByteLocation = childReader.m_currentByteLocation;
    while (m_currentByteLocation != nullptr) {
        unsigned char type = ((const unsigned char *)m_currentByteLocation)[8];
        if (type == 1) {
            cdBodyB->m_shapeKey = *(const unsigned int *)m_currentByteLocation;
        }
        else if (type == 2) {
            cdBodyA->m_shapeKey = *(const unsigned int *)m_currentByteLocation;
        }
        hknpCollisionDetector *detector = ((hknpCollisionDetector **)((const char *)tl->m_modifierManager + 0x5a8))[type];
        detector->destructAndKillJacobian(tl, sharedData, (hknpCollisionCache *)m_currentByteLocation,
            childCdCacheStream, childCdCacheStreamPpu, cdBodyA, cdBodyB, reason);
        int stride = 16 * ((const unsigned char *)m_currentByteLocation)[9];
        if (--childReader.m_numElementsToReadInThisBlock > 0) {
            m_currentByteLocation = (const char *)childReader.m_currentByteLocation + stride;
            childReader.m_currentByteLocation = m_currentByteLocation;
        }
        else {
            m_currentByteLocation = FUN_14175e5b0(&childReader);
        }
    }
}
}   // namespace f4m_14176bc40

// @f4 0x14176bd80
namespace f4m_14176bd80 {
struct hknpSimulationThreadContext;
struct hknpCollisionCache;

struct __declspec(align(16)) CacheLine
{
    float x, y, z, w;
};

class hkBlockStreamBase
{
public:
    class Writer;

    class Range
    {
    public:
        uint64_t m_data;
        uint16_t m_startBlock;
        uint16_t m_endBlock;
        uint32_t m_bytesInLastBlock;

    public:
        void setEndPoint(Writer const* __restrict writer);
    };

    class Reader
    {
    public:
        uint8_t pad0[0x18];
        void setToRange(const Range* range);

    protected:
        const void* advanceToNewBlock();
        friend class hknpCompositeCollisionDetector;
    };

    class Writer
    {
    public:
        uint8_t pad0[0x10];

    protected:
        void* allocateAndAccessNewBlock();
        friend class hknpCompositeCollisionDetector;
    };
};

struct hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

struct hknpCollisionCacheWriter
{
    void* m_curBlock;           // +0x00
    uint64_t m_startOfRange;    // +0x08
    int32_t m_blockOffset;      // +0x10
    uint32_t m_numEntries;      // +0x14
    uint8_t pad18[0x18];
};

struct hknpCompositeCollisionCache
{
    uint8_t pad0[0x20];
    hknpCollisionCacheRange m_childCacheRange;
    uint8_t pad30[0x10];
};

class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
};

class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
    virtual void moveChildCachesWithoutConsuming(hknpSimulationThreadContext const& tl, hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheWriter* childCdCacheWriter);
};

// src: PC_PDB_2019 0x14176bd80
void hknpCompositeCollisionDetector::moveChildCachesWithoutConsuming(hknpSimulationThreadContext const& tl, hknpCompositeCollisionCache* compositeCdCache, hknpCollisionCacheWriter* childCdCacheWriter)
{
    hkBlockStreamBase::Reader childReader;
    childReader.setToRange(&compositeCdCache->m_childCacheRange);

    hknpCollisionCacheRange* range = &compositeCdCache->m_childCacheRange;
    int32_t blockSize = *(int32_t*)((uint8_t*)childCdCacheWriter->m_curBlock + 8);
    uint16_t startBlock = *(uint16_t*)&childCdCacheWriter->m_blockOffset;
    uint16_t endBlock = *(uint16_t*)&childCdCacheWriter->m_numEntries;
    uint64_t writerData = childCdCacheWriter->m_startOfRange;
    const uint8_t* cursor = *(const uint8_t**)((uint8_t*)&childReader + 8);
    blockSize += childCdCacheWriter->m_numEntries;

    *(uint64_t*)range = writerData;
    *(uint16_t*)((uint8_t*)range + 8) = startBlock;
    *(uint16_t*)((uint8_t*)range + 0xa) = endBlock;
    *(uint32_t*)((uint8_t*)range + 0xc) = (uint32_t)-blockSize;

    if (cursor)
    {
        do
        {
            uint32_t cacheSize = (uint32_t)cursor[9] << 4;
            int64_t offset = childCdCacheWriter->m_blockOffset;
            const uint8_t* nextCache = cursor + 9;

            uint8_t* destination;
            if ((int32_t)(offset + (int64_t)cacheSize) <= 0xfe0)
            {
                uint8_t* rangeStart = (uint8_t*)childCdCacheWriter->m_startOfRange;
                destination = rangeStart + offset + 0x20;
            }
            else
            {
                destination = (uint8_t*)((hkBlockStreamBase::Writer*)childCdCacheWriter)->allocateAndAccessNewBlock();
            }

            int count = (int32_t)cacheSize >> 4;
            __m128* src = (__m128*)cursor;
            __m128* dst = (__m128*)destination;
            do
            {
                *dst++ = *src++;
            } while (--count > 0);
            cursor = (const uint8_t*)src;

            int32_t remaining = *(int32_t*)((uint8_t*)&childReader + 0x14) - 1;
            childCdCacheWriter->m_blockOffset += cacheSize;
            ++childCdCacheWriter->m_numEntries;
            uint32_t advance = nextCache[0] << 4;
            *(int32_t*)((uint8_t*)&childReader + 0x14) = remaining;

            if (remaining > 0)
            {
                const uint8_t* advanced = *(const uint8_t**)((uint8_t*)&childReader + 8) + (int64_t)(int32_t)advance;
                *(const uint8_t**)((uint8_t*)&childReader + 8) = advanced;
                cursor = advanced;
            }
            else
            {
                cursor = (const uint8_t*)childReader.advanceToNewBlock();
            }
        } while (cursor);
    }

    ((hkBlockStreamBase::Range*)range)->setEndPoint((const hkBlockStreamBase::Writer*)childCdCacheWriter);
}
}   // namespace f4m_14176bd80

// @f4 0x14176beb0
namespace f4m_14176beb0 {
// src: PC_PDB_2019 0x14176beb0

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase {
class Stream;
class Range;

struct Consumer {
    uint64_t unk00;
    const uint8_t* cur;
    uint32_t unk10;
    int32_t numLeft;
    uint8_t unk18[0x18];

    void setToRange(hkThreadLocalBlockStreamAllocator* alloc, Stream* s1, Stream* s2, const Range* range);

    const uint8_t* advance(int32_t stride) {
        int32_t rem = --numLeft;
        const uint8_t* next = cur + stride;
        if (rem > 0) {
            cur = next;
            return next;
        }
        return (const uint8_t*)freeAndAdvanceToNewBlock();
    }

protected:
    const void* freeAndAdvanceToNewBlock();
};
} // namespace hkBlockStreamBase

struct Out_176b {
    uint8_t unk00[0x28];
    uint32_t f28;
};

struct Handler_176b {
    virtual void v0();
    virtual void v1();
    virtual void v2(void* ctx, void* arg2, const void* p, uint64_t z1, uint64_t z2, Out_176b* o1, Out_176b* o2, int arg8);
};

struct Table30_176b {
    uint8_t unk00[0x5a8];
    Handler_176b* handlers[16];
};

struct Context_176b {
    uint8_t unk00[0x30];
    Table30_176b* f30;
    uint8_t unk38[0x240];
    hkThreadLocalBlockStreamAllocator* alloc;
};

void target_14176beb0(void* unused, Context_176b* ctx, void* arg2, uint8_t* arg3,
                      hkBlockStreamBase::Stream* s1, hkBlockStreamBase::Stream* s2,
                      Out_176b* o1, Out_176b* o2, int arg8) {
    hkBlockStreamBase::Consumer c;
    c.setToRange(ctx->alloc, s1, s2, (const hkBlockStreamBase::Range*)(arg3 + 0x20));
    const uint8_t* p = c.cur;
    while (p != 0) {
        uint8_t kind = p[8];
        if (kind == 1) {
            o2->f28 = *(const uint32_t*)p;
        } else if (kind == 2) {
            o1->f28 = *(const uint32_t*)p;
        }
        ctx->f30->handlers[kind]->v2(ctx, arg2, p, 0, 0, o1, o2, arg8);
        p = c.advance(p[9] << 4);
    }
}
}   // namespace f4m_14176beb0
