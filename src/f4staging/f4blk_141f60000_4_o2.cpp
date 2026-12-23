// src/f4staging/f4blk_141f60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141f64310
namespace f4m_141f64310 {
// BSCyclicBlendTransitionGenerator::handleEvent
// src: PC_PDB_2019 0x141f64310

extern unsigned char DAT_142dc26c1;

struct hkbEvent
{
	int m_id; // 0x0
};

struct hkbContext
{
	unsigned char pad0[0x40];		// 0x0
	mutable unsigned char m_flags;	// 0x40
};

struct BSCyclicBlendTransitionGenerator
{
	unsigned char pad0[0x98];	// 0x0
	int m_eventIdA;				// 0x98
	unsigned char pad9c[0x0c];	// 0x9c
	int m_eventIdB;				// 0xa8
	unsigned char padac[0x0c];	// 0xac
	int m_eventIdC;				// 0xb8
	unsigned char padbc[0x0c];	// 0xbc
	int m_eventIdD;				// 0xc8
	unsigned char padcc[0x44];	// 0xcc
	unsigned char m_state;		// 0x110

	void FUN_141f64310(const hkbContext& arContext, const hkbEvent* aEvent);
};

void BSCyclicBlendTransitionGenerator::FUN_141f64310(const hkbContext& arContext, const hkbEvent* aEvent)
{
	if ( ( m_state == 1 && aEvent->m_id == m_eventIdB ) ||
		 ( m_state == 4 && aEvent->m_id == m_eventIdD ) )
	{
		m_state = 2;
	}
	else if ( ( m_state == 0 || m_state == 2 ) && aEvent->m_id == m_eventIdA )
	{
		m_state = 1;
	}
	else if ( aEvent->m_id == m_eventIdC )
	{
		m_state = ( m_state == 3 || m_state == 5 ) ? 5 : 4;
	}
	else
	{
		return;
	}
	arContext.m_flags |= DAT_142dc26c1;
}
}   // namespace f4m_141f64310

// @f4 0x141f643b0
namespace f4m_141f643b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f647f0(void* mem, void* arg);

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
void* AllocAndConstruct_141f643b0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x120);
    return mem ? FUN_141f647f0(mem, arg) : 0;
}
}   // namespace f4m_141f643b0

// @f4 0x141f64400
namespace f4m_141f64400 {
void FUN_141f647d0();

void FUN_141f64400(void)
{
    FUN_141f647d0();
    return;
}
}   // namespace f4m_141f64400

// @f4 0x141f64410
namespace f4m_141f64410 {
// src: PC_PDB_2019 0x141f64410

class hkbGenerator;

struct hkbNodeChildInfo
{
    hkbGenerator* m_generator;
    unsigned __int64 pad8;
    unsigned short pad10;
    unsigned char m_isActive;
    unsigned char pad13;
    unsigned char pad14[4];

    hkbNodeChildInfo()
        : m_generator(0), pad8(0), pad10(0), m_isActive(0), pad13(0)
    {
    }
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& m_childInfos;
    };
};

class BSCyclicBlendTransitionGenerator
{
public:
    void FUN_141f64410(int aFlags, hkbNode::ChildrenInfo& arChildrenInfo);

private:
    int GetCurrentNumberOfChildren() const;

    unsigned char pad0[0x90];
    hkbGenerator* m_generator;
};

void BSCyclicBlendTransitionGenerator::FUN_141f64410(
    int aFlags,
    hkbNode::ChildrenInfo& arChildrenInfo)
{
    int flags = aFlags;
    arChildrenInfo.m_childInfos.setSize(GetCurrentNumberOfChildren());

    if (m_generator)
    {
        arChildrenInfo.m_childInfos[0].m_generator = m_generator;
        arChildrenInfo.m_childInfos[0].m_isActive = static_cast<unsigned char>((flags & 1) != 0);
    }
}
}   // namespace f4m_141f64410

// @f4 0x141f644f0
namespace f4m_141f644f0 {
class hkbCharacter;

// Only the members this function reads are named. Unnamed gaps hold fields the function never touches.
class hkbGenerator {
public:
    virtual void UnknownVirtual0();
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint16_t uiUnknown40;
    uint8_t m_cloneState;
    uint8_t m_type;           // guessed name: node type, 3 = blender generator
    uint32_t uiUnknown44;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
};

class hkbBlenderGenerator : public hkbGenerator {
public:
    uint64_t uiUnknown90;
    uint8_t ucUnknown98;
    uint8_t ucUnknown99;
    uint16_t m_flags;         // guessed name: blender flags, bit 0x10 required here
};

class hkbEventProperty {
public:
    int m_id;
    uint64_t uiUnknown08;
};

class BSCyclicBlendTransitionGenerator : public hkbGenerator {
public:
    hkbGenerator* m_pBlenderGenerator;
    hkbEventProperty m_EventToFreezeBlendValue;
    hkbEventProperty m_EventToCrossBlend;
    hkbEventProperty m_TransitionOutEvent;
    hkbEventProperty m_TransitionInEvent;
    float m_fBlendParameter;
    float m_fTransitionDuration;

    virtual bool isValid(const hkbCharacter*, hkStringPtr& arErrorString) const;
};

extern const char DAT_142ea44a0[];
extern const char DAT_142ea44e0[];
extern const char DAT_142ea4518[];
extern const char DAT_142ea4558[];
extern const float DAT_142c4b18c;

// src: PC_PDB_2019 0x141f644f0
bool BSCyclicBlendTransitionGenerator::isValid(const hkbCharacter*, hkStringPtr& arErrorString) const
{
    hkBool bValid = false;
    if (!m_pBlenderGenerator) {
        arErrorString = "Blender Generator not set.";
    } else if (m_pBlenderGenerator->m_type != 3) {
        arErrorString = "Attached a non blender generator.";
    } else if (!(m_fTransitionDuration > 0.0f)) {
        arErrorString = DAT_142ea44a0;
    } else if (m_EventToCrossBlend.m_id == -1 || m_EventToFreezeBlendValue.m_id == -1) {
        arErrorString = DAT_142ea44e0;
    } else if (!(static_cast<hkbBlenderGenerator*>(m_pBlenderGenerator)->m_flags & 0x10)) {
        arErrorString = DAT_142ea4518;
    } else if (!(m_fTransitionDuration > DAT_142c4b18c)) {
        arErrorString = DAT_142ea4558;
    } else {
        bValid = true;
    }
    return bValid;
}
}   // namespace f4m_141f644f0

// @f4 0x141f645f0
namespace f4m_141f645f0 {
struct BehaviorAllocator;
struct EventIdMap;
struct EventPayload;
struct BlenderGenerator;

extern BehaviorAllocator DAT_14382a4d0;
void FUN_1416dca50(EventIdMap* events, BehaviorAllocator* allocator, intptr_t eventId, size_t value);

struct BehaviorEvent
{
    int32_t id;
    EventPayload* payload;

    void Collect(EventIdMap* events) const
    {
        if (id >= 0)
        {
            FUN_1416dca50(events, &DAT_14382a4d0, id, 1);
        }
    }
};

struct BehaviorNode
{
    const void* vtable;
    uint32_t referenceState;
    const void* variableBindingSet;
    const void* bindables;
    int32_t bindableCount;
    uint32_t bindableCapacity;
    uint16_t bindingFlags;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    uint8_t cloneState;
    uint8_t nodeType;
    const void* nodeState;
};

struct BehaviorGenerator : BehaviorNode
{
    uint64_t partitionMask[4];
    uint32_t partitionCount;
    uint32_t partitionFlags;
    void* outputCache;
    uint64_t outputState;
    uint64_t synchronizationState;
};

struct BSCyclicBlendTransitionGenerator : BehaviorGenerator
{
    BlenderGenerator* blender;
    BehaviorEvent events[4];

    void FUN_141f645f0(EventIdMap* usedEvents) const;
};

void BSCyclicBlendTransitionGenerator::FUN_141f645f0(EventIdMap* usedEvents) const
{
    events[0].Collect(usedEvents);
    events[1].Collect(usedEvents);
    events[2].Collect(usedEvents);
    events[3].Collect(usedEvents);
}
}   // namespace f4m_141f645f0

// @f4 0x141f646a0
namespace f4m_141f646a0 {
class BSCyclicBlendTransitionGenerator;

void FUN_14188b200(void* node, void* other);

// src: RTTI (slot 23 of BSCyclicBlendTransitionGenerator's vtable); the function's name is not known. Hands the node in
// the slot and the other node to FUN_14188b200 when the slot holds a node other than that one.
void FUN_141f646a0(BSCyclicBlendTransitionGenerator* object, void* unused, void* const* slot, void* other)
{
    void* node = *slot;
    if (other != node && node) {
        FUN_14188b200(node, other);
    }
}
}   // namespace f4m_141f646a0

// @f4 0x141f646c0
namespace f4m_141f646c0 {
class BSCyclicBlendTransitionGenerator;

bool FUN_141f646c0(const BSCyclicBlendTransitionGenerator*)
{
    return true;
}
}   // namespace f4m_141f646c0

// @f4 0x141f646d0
namespace f4m_141f646d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* FUN_14173d880(void* a, void* b);
extern "C" SubObj* FUN_1418bba60(void* mem);
extern "C" void FUN_1416550a0(SubObj* dst, void* src, uint32_t sz);
extern "C" void FUN_1418a4e30(Host* self);

void FUN_141f646d0(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = FUN_14173d880(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? FUN_1418bba60(mem) : 0;
        }
        SubObj* dst = self->obj78;
        FUN_1416550a0(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        FUN_1418a4e30(self);
    }
}
}   // namespace f4m_141f646d0

// @f4 0x141f64780
namespace f4m_141f64780 {
extern "C" void* FUN_14173d880(void* self, void* arg);

struct Obj_141f64780 {
    uint8_t unk00[0x43];
    uint8_t unk43;
};

extern "C" void* FUN_141f64780(void* self, void* a2, Obj_141f64780* a3)
{
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a2) + 8);
    if (rcx == nullptr) {
        void* rax = *reinterpret_cast<void**>(a2);
        rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x80);
        if (rcx == nullptr) {
            goto fail;
        }
    }
    if (a3 == nullptr) {
        goto fail;
    }
    if (a3->unk43 != 3) {
        goto fail;
    }
    {
        void* rax = FUN_14173d880(rcx, a3);
        if (rax == nullptr) {
            rax = a3;
        }
        return rax;
    }
fail:
    return nullptr;
}
}   // namespace f4m_141f64780

// @f4 0x141f647d0
namespace f4m_141f647d0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool FUN_141f647d0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141f647d0

// @f4 0x141f64b60
namespace f4m_141f64b60 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141f64b60(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f64b60

// @f4 0x141f64bd0
namespace f4m_141f64bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern unsigned DAT_145b02960;
extern void* DAT_142dc2f38[];extern void* DAT_142c4a7c0[];
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;
struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Ref {virtual void Delete(unsigned);virtual void v1();virtual void v2();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
inline void Reset(Ref*& p){if(p)p->Drop();p=0;}
struct Pool {virtual void v0();virtual void v1();virtual void Free(void*,unsigned);};struct TLS {void* fields[11];Pool* pool;};
inline void PoolFree(void* p,unsigned bytes){((TLS*)TlsGetValue(DAT_145b02960))->pool->Free(p,bytes);}
extern Heap DAT_14382a4c8;
struct Object{char fields0[0xa0];Ref* pa0;void* pa8;Ref* pb0;void* pb8;Ref* pc0;void* pc8;Ref* pd0;void* pd8;void* pe0;Array ae8,af8;void FUN_1418a4df0();void FUN_141f64bd0();};
void Object::FUN_141f64bd0(){af8.Clear(2);ae8.Clear(8);Reset(pd0);Reset(pc0);Reset(pb0);Reset(pa0);FUN_1418a4df0();}
}   // namespace f4m_141f64bd0

// @f4 0x141f64db0
namespace f4m_141f64db0 {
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
void* FUN_141f64db0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f64db0

// @f4 0x141f64de0
namespace f4m_141f64de0 {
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
void FUN_141f64de0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f64de0

// @f4 0x141f64e60
namespace f4m_141f64e60 {
// src: RTTI (owner tag: BSCyclicBlendTransitionGenerator, virtual function slot 0)

extern "C" unsigned long DAT_145b02960;                 // TLS slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" void FUN_141f64bd0(void* object, unsigned int flag);

class BSCyclicBlendTransitionGenerator;

// Per-thread manager obtained from the engine's TLS block.
struct ThreadManager {
    virtual void track0() = 0;
    virtual void track1() = 0;
    virtual void notify(BSCyclicBlendTransitionGenerator* generator, unsigned int value) = 0;
};

struct ThreadTlsBlock {
    unsigned char reserved[0x58];
    ThreadManager* manager;                             // offset 0x58
};

class BSCyclicBlendTransitionGenerator {
public:
    BSCyclicBlendTransitionGenerator* Reset(unsigned int flag);
private:
    void* vftable;                                      // offset 0x00
    uint16_t field8;                                    // offset 0x08
    uint16_t fieldA;                                    // offset 0x0a, 0xffff = default
    unsigned char reserved[0x40];
};

BSCyclicBlendTransitionGenerator* BSCyclicBlendTransitionGenerator::Reset(unsigned int flag)
{
    FUN_141f64bd0(this, flag);
    if (flag & 1) {
        unsigned int value = 0x120;
        if (fieldA != 0xffff)
            value = fieldA;
        ThreadTlsBlock* tls = (ThreadTlsBlock*)TlsGetValue(DAT_145b02960);
        tls->manager->notify(this, value);
    }
    return this;
}
}   // namespace f4m_141f64e60

// @f4 0x141f64ec0
namespace f4m_141f64ec0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141f64ec0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141f64ec0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141f64ec0

// @f4 0x141f64f30
namespace f4m_141f64f30 {
// Forward declarations // src: PDB 1.10.155
struct hkbBlenderGenerator; // src: PDB 1.10.155

// Havok array layout // src: PDB 1.10.155
struct hkArray_hkbBlenderGenerator {
    hkbBlenderGenerator* m_data;              // offset 0x0 // src: PDB 1.10.155
    uint32_t m_size;                          // offset 0x8 // src: PDB 1.10.155
    int m_capacityAndFlags;                   // offset 0xC // src: PDB 1.10.155
};

// hkContainerHeapAllocator singleton data // src: reasoned
extern __int64 DAT_14382a4d0[];

// hkArray<hkbBlenderGenerator*,hkContainerHeapAllocator>::clearAndDeallocate // src: PDB 1.10.155
void FUN_141f64f30(hkArray_hkbBlenderGenerator* thisPtr)
{
    int capacityAndFlags = thisPtr->m_capacityAndFlags;
    thisPtr->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        void* vtable = (void*)DAT_14382a4d0[0];
        void* data = thisPtr->m_data;
        ((void(__fastcall*)(__int64*, void*, uint32_t))((void**)vtable)[4])((__int64*)DAT_14382a4d0, data, (capacityAndFlags & 0x3FFFFFFF) * 8);
        thisPtr->m_data = nullptr;
        thisPtr->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        thisPtr->m_data = nullptr;
        thisPtr->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_141f64f30

// @f4 0x141f64fa0
namespace f4m_141f64fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    void* m70; // +0x70
    void* m78; // +0x78
};


extern unsigned char DAT_142ea4598[];
void FUN_1418bb520(void*, int);

void* FUN_141f64fa0(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x69);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea4598;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    apArg1->m70 = 0;
    apArg1->m30 |= 2;
    (&apArg1->m78)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141f64fa0

// @f4 0x141f64ff0
namespace f4m_141f64ff0 {
// src: RTTI (??_7BSDecomposeVectorModifier@@6B@ at DAT_142ea4598, the vtable installed here).
extern const void* const DAT_142ea4598;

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

// BSDecomposeVectorModifier: the modifier with nothing of its own touched here.
struct DecomposeVectorModifier_141f64ff0 : HavokModifierBase
{
	DecomposeVectorModifier_141f64ff0* FUN_141f64ff0(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
DecomposeVectorModifier_141f64ff0* DecomposeVectorModifier_141f64ff0::FUN_141f64ff0(HavokFinishLoadingFlag a_flag)
{
	FUN_1418bb890(this, a_flag);
	m_flags |= 2;
	m_vtable = &DAT_142ea4598;
	if (a_flag.m_finishing)
		m_type = 0x69;
	return this;
}
}   // namespace f4m_141f64ff0
