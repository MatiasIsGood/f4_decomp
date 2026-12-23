// src/f4staging/f4blk_141f60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <type_traits>

// @f4 0x141f66250
namespace f4m_141f66250 {
class Allocator_141f66250 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141f66250 DAT_14382a4d0;

void FUN_14171ccb0(void* object);

struct LargeValueBuffer_141f66250 {
    char unk000[0x1a0];
    void* data;
    uint32_t unk1a8;
    int32_t count;
};

void FUN_141f66250(LargeValueBuffer_141f66250* object)
{
    int32_t count = object->count;
    object->unk1a8 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141f66250* allocator = &DAT_14382a4d0;
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    return FUN_14171ccb0(object);
}
}   // namespace f4m_141f66250

// @f4 0x141f662c0
namespace f4m_141f662c0 {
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
void* FUN_141f662c0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f662c0

// @f4 0x141f662f0
namespace f4m_141f662f0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f662f0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f662f0

// @f4 0x141f66360
namespace f4m_141f66360 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;ArrayStorage array;void FUN_14171ccb0();Owner* FUN_141f66360(unsigned);};
Owner* Owner::FUN_141f66360(unsigned flags){array.release(2);FUN_14171ccb0();if(flags&1){unsigned bytes=size==0xffff?0x1b0:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141f66360

// @f4 0x141f66410
namespace f4m_141f66410 {
struct Handler_141f66410 {
    virtual void Unused0();
    virtual void Handle(void* first, uint32_t second, void* third, void* fourth, void* fifth);
};

extern Handler_141f66410* DAT_145b06908;  // the registered handler

// Forwards the call and its five arguments to the registered handler DAT_145b06908, when there is one.
void FUN_141f66410(void* first, uint32_t second, void* third, void* fourth, void* fifth)
{
    if (DAT_145b06908) {
        DAT_145b06908->Handle(first, second, third, fourth, fifth);
    }
}
}   // namespace f4m_141f66410

// @f4 0x141f664a0
namespace f4m_141f664a0 {
// src: RTTI (BSDistTriggerModifier : hkbModifier : hkbNode) and Havok's class shape. Constructor: the node part for
// node type 0x6b, modifier enabled, zero target position and distances, an empty event (id -1), and bit 0 of the
// node flags at +0x30 set.

class hkbNode;
void FUN_1418bb520(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { FUN_1418bb520(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkVector4)
struct hkVector4141f664a0
{
    hkVector4141f664a0() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// src: Havok (hkbEventProperty)
struct hkbEventProperty141f664a0
{
    hkbEventProperty141f664a0() : m_id(-1), m_payload(0) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSDistTriggerModifier)
class BSDistTriggerModifier : public hkbModifier
{
public:
    BSDistTriggerModifier();
    virtual ~BSDistTriggerModifier();

    hkVector4141f664a0 targetPosition;            // 60
    uint64_t distances;                           // 70
    hkbEventProperty141f664a0 triggerEvent;       // 78
};

BSDistTriggerModifier::BSDistTriggerModifier() : hkbModifier(0x6b), distances(0)
{
    flags |= 1;
}
}   // namespace f4m_141f664a0

// @f4 0x141f664f0
namespace f4m_141f664f0 {
// src: RTTI (??_7BSDistTriggerModifier@@6B@ at DAT_142ea48b8, the vtable installed here).
extern const void* const DAT_142ea48b8;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void FUN_1418bb890(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSDistTriggerModifier: the modifier with nothing of its own touched here.
struct DistTriggerModifier_141f664f0 : HavokModifierBase
{
	DistTriggerModifier_141f664f0* FUN_141f664f0(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
DistTriggerModifier_141f664f0* DistTriggerModifier_141f664f0::FUN_141f664f0(HavokFinishLoadingFlag a_flag)
{
	FUN_1418bb890(this, a_flag);
	m_flags |= 1;
	m_vtable = &DAT_142ea48b8;
	if (a_flag.m_finishing)
		m_type = 0x6b;
	return this;
}
}   // namespace f4m_141f664f0

// @f4 0x141f66530
namespace f4m_141f66530 {
class BSDistTriggerModifier;

bool FUN_141f66530(const BSDistTriggerModifier*)
{
    return true;
}
}   // namespace f4m_141f66530

// @f4 0x141f66540
namespace f4m_141f66540 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f66700(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f66540(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? FUN_141f66700(mem, arg) : 0;
}
}   // namespace f4m_141f66540

// @f4 0x141f667e0
namespace f4m_141f667e0 {
class Shared_141f667e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct Object_141f667e0
{
    char pad00[0x80];
    Shared_141f667e0* shared;       // 0x80
};

void FUN_14171ccb0(Object_141f667e0* self);

void FUN_141f667e0(Object_141f667e0* self)
{
    Shared_141f667e0* p = self->shared;
    if (p)
        p->Release();
    self->shared = 0;
    FUN_14171ccb0(self);
}
}   // namespace f4m_141f667e0

// @f4 0x141f66840
namespace f4m_141f66840 {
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
void* FUN_141f66840(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f66840

// @f4 0x141f66870
namespace f4m_141f66870 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f66870(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f66870

// @f4 0x141f668c0
namespace f4m_141f668c0 {
struct Object_141f668c0 : public hkReferencedObject
{
    uint8_t pad00[0x70];
    hkReferencedObject* refObject;
};

extern "C" void FUN_14171ccb0(Object_141f668c0* object);

Object_141f668c0* FUN_141f668c0(Object_141f668c0* object, uint32_t flags)
{
    hkReferencedObject* ref = object->refObject;

    if (ref != 0) {
        ref->removeReference();
    }

    object->refObject = 0;
    FUN_14171ccb0(object);

    if (flags & 1) {
        int size = (object->getMemorySizeAndFlags() == 0xffff) ? 0x90 : object->getMemorySizeAndFlags();
        hkMemoryRouter::getInstance().heap().blockFree(object, size);
    }

    return object;
}
}   // namespace f4m_141f668c0

// @f4 0x141f66970
namespace f4m_141f66970 {
class hkbNode;
class hkbEventPayload;
void FUN_1418bb520(hkbNode* node, int nodeType) throw();   // hkbNode::hkbNode(hkbNodeType)

// src: Havok (hkbNode), the fields used here
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { FUN_1418bb520(this, nodeType); }
    virtual ~hkbNode();

    char m_bindingData[0x30 - 0x08];
    unsigned __int64 m_userData;       // 30
    char m_nodeInfo[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkbEventProperty : hkbEventBase)
struct hkbEventProperty
{
    hkbEventProperty() : m_id(-1), m_payload(0) {}

    int m_id;                      // 00
    hkbEventPayload* m_payload;    // 08
};

// src: PC_PDB_2019 (BSEventEveryNEventsModifier)
class BSEventEveryNEventsModifier : public hkbModifier
{
public:
    BSEventEveryNEventsModifier();
    virtual ~BSEventEveryNEventsModifier();

    hkbEventProperty m_eventToCheckFor;              // 58
    hkbEventProperty m_eventToSend;                  // 68
    char m_numberOfEventsBeforeSend;                 // 78
    char m_minimumNumberOfEventsBeforeSend;          // 79
    hkBool m_randomizeNumberOfEvents;                // 7a
    int m_numberOfEventsSeen;                        // 7c
    char m_calculatedNumberOfEventsBeforeSend;       // 80
};

// src: PC_PDB_2019 0x141f66970
BSEventEveryNEventsModifier::BSEventEveryNEventsModifier()
    : hkbModifier(0x6c), m_numberOfEventsBeforeSend(1), m_minimumNumberOfEventsBeforeSend(1), m_randomizeNumberOfEvents(false)
{
    m_userData |= 3;
    m_numberOfEventsSeen = 0;
    m_calculatedNumberOfEventsBeforeSend = 1;
}
}   // namespace f4m_141f66970

// @f4 0x141f669d0
namespace f4m_141f669d0 {
extern const void* const DAT_142ea49b8[];

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    char pad08[0x28];
    char pad30[8];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class BSEventEveryNEventsModifier : public hkbModifier
{
public:
    BSEventEveryNEventsModifier(hkFinishLoadedObjectFlag flag);
    char pad38[0x28];
    char m_eventToCheckFor[16];
    char m_eventToSend[16];
    char m_numberOfEventsBeforeSend;
    char m_minimumNumberOfEventsBeforeSend;
    char m_randomizeNumberOfEvents;
    char pad7D;
    int m_numberOfEventsSeen;
    char m_calculatedNumberOfEventsBeforeSend;
    char pad81[7];
};

// src: PC_PDB_2019 0x141f669d0
BSEventEveryNEventsModifier::BSEventEveryNEventsModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    *reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x30) |= 3;
    bool finishing = flag.m_finishing != 0;
    *reinterpret_cast<const void**>(this) = DAT_142ea49b8;
    m_calculatedNumberOfEventsBeforeSend = m_numberOfEventsBeforeSend;
    if (finishing) {
        *reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(this) + 0x43) = 0x6c;
    }
}
}   // namespace f4m_141f669d0

// @f4 0x141f66a20
namespace f4m_141f66a20 {
class BSEventEveryNEventsModifier;

void FUN_141f66c10(BSEventEveryNEventsModifier* object);

// src: RTTI (slot 7 of BSEventEveryNEventsModifier's vtable); the function's name is not known. Restarts the modifier:
// the period (+0x80) is at least 1, the event count (+0x7C) is cleared, and FUN_141f66c10 runs when +0x7A is set.
void FUN_141f66a20(BSEventEveryNEventsModifier* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (static_cast<signed char>(bytes[0x80]) <= 0) {
        bytes[0x80] = 1;
    }
    *reinterpret_cast<uint32_t*>(bytes + 0x7C) = 0;
    if (bytes[0x7A]) {
        FUN_141f66c10(object);
    }
}
}   // namespace f4m_141f66a20

// @f4 0x141f66a50
namespace f4m_141f66a50 {
struct Owner_141f66a50 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual int MapEventId(int id);     // 0x20
};

struct Holder_141f66a50 {
    uint8_t pad00[0xf0];
    Owner_141f66a50* owner;     // 0xf0
};

struct Message_141f66a50;

struct Target_141f66a50 {
    uint8_t pad00[0xb8];
    void* defaultTarget;        // 0xb8
};

struct Context_141f66a50 {
    Target_141f66a50* source;           // 0x00
    uint8_t pad08[8];
    Holder_141f66a50* holder;           // 0x10
    uint8_t pad18[8];
    void* target;                       // 0x20
};

struct Message_141f66a50 {
    int value;                  // 0x00
    uint32_t pad04;
    uint64_t data;              // 0x08
    void* sequence;             // 0x10
};

struct Modifier_141f66a50 {
    uint8_t pad00[0x58];
    int eventId;                // 0x58
    uint8_t pad5c[0xc];
    int value;                  // 0x68
    uint8_t pad6c[4];
    uint64_t data;              // 0x70
    uint8_t pad78[2];
    uint8_t notify;             // 0x7a
    uint8_t pad7b;
    int counter;                // 0x7c
    int8_t interval;            // 0x80

    void FUN_141f66a50(Context_141f66a50* ctx, const int* event);
};

void FUN_14164a090(void* target, void* message);
void FUN_141f66c10(Modifier_141f66a50* self, Context_141f66a50* ctx);

void Modifier_141f66a50::FUN_141f66a50(Context_141f66a50* ctx, const int* event)
{
    if (*event != eventId)
        return;
    counter = (counter + 1) % interval;
    if (counter != 0)
        return;
    void* target = ctx->target;
    void* resolved = target ? target : ctx->source->defaultTarget;
    if (resolved) {
        Owner_141f66a50* owner = ctx->holder->owner;
        if (!target)
            target = ctx->source->defaultTarget;
        int v = value;
        Message_141f66a50 msg;
        msg.sequence = this;
        msg.value = v;
        msg.data = data;
        if (owner)
            msg.value = owner->MapEventId(v);
        FUN_14164a090(target, &msg);
    }
    if (notify)
        FUN_141f66c10(this, ctx);
}
}   // namespace f4m_141f66a50

// @f4 0x141f66b20
namespace f4m_141f66b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f66c90(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f66b20(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x88);
    return mem ? FUN_141f66c90(mem, arg) : 0;
}
}   // namespace f4m_141f66b20

// @f4 0x141f66b70
namespace f4m_141f66b70 {
struct Object;

struct Object
{
	char pad00[0x58];
	unsigned int u58;
	char pad5c[0xc];
	unsigned int u68;
	char pad6c[0xc];
	unsigned char u78;
	unsigned char u79;
};

extern char DAT_142ea4a90[];
extern char DAT_142ea4ac8[];
extern char DAT_142ea4b10[];
extern char DAT_142ea4b70[];
extern char DAT_142ea4b98[];
void FUN_1414b01e0(unsigned __int64, void*);

unsigned char FUN_141f66b70(Object* apThis, void*, unsigned __int64 auiArg2)
{
	if ((signed char)((unsigned char)apThis->u78) <= 0)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea4a90);
	return 0;
	}
	if ((signed char)((unsigned char)apThis->u79) <= 0)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea4ac8);
	return 0;
	}
	if ((signed char)((unsigned char)apThis->u79) > (signed char)((unsigned char)apThis->u78))
	{
	FUN_1414b01e0(auiArg2, DAT_142ea4b10);
	return 0;
	}
	if (apThis->u58 == 0xffffffff)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea4b70);
	return 0;
	}
	if (apThis->u68 == 0xffffffff)
	{
	FUN_1414b01e0(auiArg2, DAT_142ea4b98);
	return 0;
	}
	return 1;
}
}   // namespace f4m_141f66b70

// @f4 0x141f66c10
namespace f4m_141f66c10 {
typedef int32_t code_t(...);

struct ContextNode
{
    uint8_t pad[0xb8];
    uint64_t contextData; // +0xb8

    uint64_t* getContextData() const { return *(uint64_t * *)((uint8_t*)this + 0xb8); }
};

void FUN_141f66c10(uint64_t a1, uint64_t * a2)
{
  uint64_t* context;
  uint64_t* data;
  int8_t count;
  uint32_t span;
  uint64_t scratch;

  context = a2[1] ? (uint64_t*)a2[1] : *(uint64_t * *)((uint8_t*)*a2 + 0x80);
  data = context ? ((ContextNode*)context)->getContextData() : 0;

  if ((data != 0) && (count = *(char *)(a1 + 120), '\0' < count)) {
    scratch = (uint64_t)(*(uint8_t *)(a1 + 0x79));
    if (('\0' < (char)(*(uint8_t *)(a1 + 0x79))) && ((char)(*(uint8_t *)(0x79 + a1)) <= count)) {
      uint32_t seed;
      span = ((int32_t)count - (int)(char)(*(uint8_t *)(a1 + 121))) + 1;
      seed = (uint32_t)(*(int *)((uint8_t*)data + 4) * 0x19660d + 0x3c6ef35f);
      *(uint32_t *)((uint8_t*)data + 4) = seed;
      seed = (uint32_t)(seed >> 0xd);
      *(char *)((uint8_t*)a1 + 0x80) = (char)(seed % span) + *(int8_t *)((uint8_t*)a1 + 0x79);
      return;
    }
  }
  *(uint8_t *)((uint8_t*)a1 + 0x80) = 1;
}
}   // namespace f4m_141f66c10

// @f4 0x141f66e10
namespace f4m_141f66e10 {
extern "C" void FUN_14171ccb0(void* self);

struct Cls_141f66e10 {
    uint8_t unk00[0x60];
    void* unk60;
    uint8_t unk68[8];
    void* unk70;
};

struct RefCounted_141f66e10 {
    uint8_t unk00[8];
    volatile long refCount;
};

static inline void DecRef_141f66e10(void* ptr)
{
    if (ptr == nullptr) {
        return;
    }
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(ptr) + 0xa) == 0) {
        return;
    }
    RefCounted_141f66e10* rc = reinterpret_cast<RefCounted_141f66e10*>(ptr);
    long old;
    long next;
    do {
        old = rc->refCount;
        next = (old - 1) ^ old;
        next = (next & 0xffffL) ^ old;
    } while (_InterlockedCompareExchange(&rc->refCount, next, old) != old);
    if ((next & 0xffffL) == 0) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*)>(vtbl[3])(ptr);
    }
}

extern "C" void FUN_141f66e10(Cls_141f66e10* self)
{
    void* p70 = self->unk70;
    DecRef_141f66e10(p70);
    self->unk70 = nullptr;
    void* p60 = self->unk60;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    DecRef_141f66e10(p60);
    self->unk60 = nullptr;
    FUN_14171ccb0(self);
}
}   // namespace f4m_141f66e10

// @f4 0x141f66ec0
namespace f4m_141f66ec0 {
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
void* FUN_141f66ec0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f66ec0

// @f4 0x141f66ef0
namespace f4m_141f66ef0 {
struct AllocationBlock
{
    void* nextBlock;
    uint16_t flags;
    uint16_t storedSize;

    void FUN_141f66ef0(size_t size);
};

struct ThreadAllocator
{
    virtual void* Allocate(uint32_t size);
    virtual void* Resize(void* block, uint32_t size);
    virtual void Free(void* block, uint32_t size);
};

struct ThreadMemoryContext
{
    std::aligned_storage<0x58, 8>::type allocatorState;
    ThreadAllocator* allocator;
};

extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

void AllocationBlock::FUN_141f66ef0(size_t size)
{
    const uint16_t blockSize = storedSize;
    if (blockSize != 0xffff)
        size = blockSize;

    ThreadMemoryContext* context = static_cast<ThreadMemoryContext*>(TlsGetValue(DAT_145b02960));
    return context->allocator->Free(this, static_cast<uint32_t>(size));
}
}   // namespace f4m_141f66ef0

// @f4 0x141f66f40
namespace f4m_141f66f40 {
void FUN_141f66e10(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSEventEveryNEventsModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSEventEveryNEventsModifier(void* object, uint32_t flags) {
    FUN_141f66e10(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 136 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f66f40

// @f4 0x141f66fa0
namespace f4m_141f66fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned int m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
};

extern unsigned char DAT_142ea4bc8[];
void FUN_1418bb520(void*, int) throw();
void* FUN_141f66fa0(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x6d);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea4bc8;
    (&apArg1->m58)[0] = 0xffffffff;
    (&apArg1->m60)[0] = 0;
    apArg1->m30 |= 3;
    return apArg1;
}
}   // namespace f4m_141f66fa0

// @f4 0x141f66ff0
namespace f4m_141f66ff0 {
// src: RTTI (??_7BSEventOnDeactivateModifier@@6B@ at DAT_142ea4bc8, the vtable installed here).
extern const void* const DAT_142ea4bc8;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void FUN_1418bb890(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSEventOnDeactivateModifier: the modifier with nothing of its own touched here.
struct EventOnDeactivateModifier_141f66ff0 : HavokModifierBase
{
	EventOnDeactivateModifier_141f66ff0* FUN_141f66ff0(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
EventOnDeactivateModifier_141f66ff0* EventOnDeactivateModifier_141f66ff0::FUN_141f66ff0(HavokFinishLoadingFlag a_flag)
{
	FUN_1418bb890(this, a_flag);
	m_flags |= 3;
	m_vtable = &DAT_142ea4bc8;
	if (a_flag.m_finishing)
		m_type = 0x6d;
	return this;
}
}   // namespace f4m_141f66ff0
