// src/f4staging/f4blk_141ef0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef60e0
namespace f4m_141ef60e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    int m70; // +0x70
};


void FUN_141ef60e0(Object* apArg1)
{
    apArg1->m70 = 0;
}
}   // namespace f4m_141ef60e0

// @f4 0x141ef60f0
namespace f4m_141ef60f0 {
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[183];
  hkBool m_stateOrTransitionChanged;
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void FUN_14164a090(void *, const hkbEvent &);
class hkbCharacter {
public:
  char m_characterData[128];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbTimerModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
  float m_alarmTimeSeconds;
  hkbEventProperty m_alarmEvent;
  float m_secondsElapsed;
  virtual void update(const hkbContext &, float);
};

// src: PC_PDB_2019 0x141ef60f0
void hkbTimerModifier::update(const hkbContext &context, float timestep)
{
  const float newElapsed = m_secondsElapsed + timestep;
  if (m_alarmTimeSeconds >= m_secondsElapsed && !(m_alarmTimeSeconds >= newElapsed) && m_alarmEvent.m_id != -1) {
    hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
    hkbBehaviorGraph *root = context.root();
    hkbEventQueue *queue = context.events();
    hkbNode *sender = root->getNodeTemplate(this);
    hkbEvent event = {m_alarmEvent.m_id, m_alarmEvent.m_payload, sender};
    if (map)
      event.m_id = map->getExternalId(m_alarmEvent.m_id);
    FUN_14164a090(queue, event);
  }
  m_secondsElapsed = newElapsed;
}
}   // namespace f4m_141ef60f0

// @f4 0x141ef61e0
namespace f4m_141ef61e0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef6000(uint64_t, uint64_t);

void FUN_141ef61e0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  if (value1 == 0) {
    return;
  }
  FUN_141ef6000((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef61e0

// @f4 0x141ef6230
namespace f4m_141ef6230 {
// src: PC_PDB_2019 141ef6230 hkbTimerModifier::hkbTimerModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbTimerModifier : public hkbModifier {
public:
  virtual ~hkbTimerModifier();
  hkbTimerModifier(hkFinishLoadedObjectFlag f);
};
hkbTimerModifier::hkbTimerModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x59;
}
}   // namespace f4m_141ef6230

// @f4 0x141ef62c0
namespace f4m_141ef62c0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ef62c0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef62c0

// @f4 0x141ef62f0
namespace f4m_141ef62f0 {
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

void FUN_141ef62f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef62f0

// @f4 0x141ef6340
namespace f4m_141ef6340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class Shared_141ef6340
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	uint16_t count;               // 0x08
	uint16_t extra;               // 0x0A

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = *(long*)&count;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange((long*)&count, desired, old) != old);
			if ((desired & 0xffff) == 0)
				Destroy();
		}
	}
};

class hkReferencedObject_141ef6340
{
public:
	virtual ~hkReferencedObject_141ef6340() throw() {}

	void operator delete(void* p, size_t nbytes)
	{
		hkReferencedObject_141ef6340* object = static_cast<hkReferencedObject_141ef6340*>(p);
		hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
	}

	uint16_t m_referenceCount;      // 0x08
	uint16_t m_memSizeAndFlags;     // 0x0A
};

class hkbTimerModifier : public hkReferencedObject_141ef6340
{
public:
	void* FUN_141ef6340(uint32_t flags);

	char pad10[0x58];
	Shared_141ef6340* shared;       // 0x68
	char pad70[8];
};

void FUN_14171ccb0(hkbTimerModifier* self) throw();

void* hkbTimerModifier::FUN_141ef6340(uint32_t flags)
{
	Shared_141ef6340* s = shared;
	if (s)
		s->Release();
	shared = 0;
	FUN_14171ccb0(this);
	if (flags & 1)
		operator delete(this, sizeof(*this));
	return this;
}
}   // namespace f4m_141ef6340

// @f4 0x141ef63f0
namespace f4m_141ef63f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    int ma0; // +0xa0
};


extern __m128 DAT_143828470;
extern __m128 DAT_143828650;
extern unsigned char DAT_142ea0e58[];
void FUN_1418bb520(void*, int);

void* FUN_141ef63f0(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x5a);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea0e58;
    apArg1->m60 = DAT_143828650;
    apArg1->m70 = DAT_143828470;
    apArg1->m80 = DAT_143828470;
    apArg1->m90 = DAT_143828470;
    (&apArg1->ma0)[0] = 0x10000;
    return apArg1;
}
}   // namespace f4m_141ef63f0

// @f4 0x141ef6460
namespace f4m_141ef6460 {
extern "C" uint8_t DAT_142def588;
extern "C" uint8_t DAT_142ea0e58;

void FUN_1418bb5a0(void* dest, const void* source);
void FUN_1416550a0(void* dest, const void* source, size_t count);

struct Data_141ef6460 {
    uint32_t unk00;          
    uint32_t unk04;          
    uint32_t unk08;          
    uint32_t unk0c;          
    uint32_t unk10;          
    uint32_t unk14;          
    uint32_t unk18;          
    uint32_t unk1c;          
    uint32_t unk20;          
    uint32_t unk24;          
    uint32_t unk28;          
    uint32_t unk2c;          
    __m128 vec;              
    uint32_t unk40;          
};

struct Object_141ef6460 {
    void* vtable;            
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    uint64_t unk48;          
    uint8_t flag;            
    uint8_t unk51;           
    uint16_t unk52;          
    uint32_t unk54;          
    uint64_t unk58;          
    Data_141ef6460 data;     
};

void* FUN_141ef6460(Object_141ef6460* dest, const Object_141ef6460* source)
{
    FUN_1418bb5a0(dest, source);
    dest->vtable = &DAT_142def588;
    dest->flag = source->flag;
    dest->vtable = &DAT_142ea0e58;
    FUN_1416550a0(&dest->data, &source->data, 0x44);
    dest->data.vec = _mm_setzero_ps();
    return dest;
}
}   // namespace f4m_141ef6460

// @f4 0x141ef64d0
namespace f4m_141ef64d0 {
struct Object_141ef6540;

struct Object_141ef64d0
{
    uint8_t unk00[0x90];       
    float unk90;               
    float unk94;               
    float unk98;               
    float unk9c;               
    uint8_t unkA0[2];          
    uint8_t flagA2;            
};
void FUN_141fd4560(Object_141ef6540*);

void FUN_141ef64d0(Object_141ef64d0* object)
{
    if (object->flagA2 != 0)
    {
        FUN_141fd4560((Object_141ef6540*)object);
        return;
    }
    __m128 zero = _mm_setzero_ps();
    *(__m128*)&object->unk90 = zero;
}
}   // namespace f4m_141ef64d0

// @f4 0x141ef64f0
namespace f4m_141ef64f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef6460(uint64_t, uint64_t);

void FUN_141ef64f0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb0));
  if (value1 == 0) {
    return;
  }
  FUN_141ef6460((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef64f0

// @f4 0x141ef6540
namespace f4m_141ef6540 {
struct Object_141ef6540 {
    char pad00[0xa3];
    uint8_t flag;
};

void FUN_141fd4560(Object_141ef6540* object);

void FUN_141ef6540(Object_141ef6540* object)
{
    if (object->flag != 0)
        FUN_141fd4560(object);
}
}   // namespace f4m_141ef6540

// @f4 0x141ef6560
namespace f4m_141ef6560 {
// src: PC_PDB_2019 0x141ef6560

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkVector4f
{
public:
    float m_quad[4];
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    void* m_unk08;
    void* m_unk10;
    void* m_unk18[4];
    void* m_name;
    unsigned char m_unk40[3];
    unsigned char m_nodeType;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    unsigned char m_unk44[0x1C];
};

class hkbTransformVectorModifier : public hkbModifier
{
public:
    hkbTransformVectorModifier(hkFinishLoadedObjectFlag flag);

    hkQuaternionf m_rotation;
    hkVector4f m_translation;
    hkVector4f m_vectorIn;
    hkVector4f m_vectorOut;
    bool m_rotateOnly;
    bool m_inverse;
    bool m_computeOnActivate;
    bool m_computeOnModify;
};

hkbTransformVectorModifier::hkbTransformVectorModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x5A;
}
}   // namespace f4m_141ef6560

// @f4 0x141ef65a0
namespace f4m_141ef65a0 {
// src: PC_PDB_2019 0x141ef65a0
// Allocates the modifier from the heap allocator of the calling thread's
// memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);   // +0x08
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

// src: PC_PDB_2019, Havok Behavior (hkbTransformVectorModifier.obj)
class hkbTransformVectorModifier
{
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkbTransformVectorModifier::operator new(unsigned __int64 nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
}
}   // namespace f4m_141ef65a0

// @f4 0x141ef65d0
namespace f4m_141ef65d0 {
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

void FUN_141ef65d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef65d0

// @f4 0x141ef6620
namespace f4m_141ef6620 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14171ccb0(void* self);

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

hkObj* target_141ef6620(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef6620

// @f4 0x141ef66a0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ef66a0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_TWIST_MODIFIER = 0x5b
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
// Twists a chain of bones about an axis.  src: PC_PDB_2019 (class name, field names and types of 0x141ef66a0)
class hkbTwistModifier : public hkbModifier {
public:
    // src: reasoned
    enum SetAngleMethod { LINEAR = 0, RAMPED = 1 };
    // src: reasoned
    enum RotationAxisCoordinates { ROTATION_AXIS_IN_MODEL_COORDINATES = 0, ROTATION_AXIS_IN_PARENT_COORDINATES = 1, ROTATION_AXIS_IN_LOCAL_COORDINATES = 2 };

    hkbTwistModifier();

    hkVector4f m_axisOfRotation;                                          // +60
    float m_twistAngle;                                                   // +70
    short m_startBoneIndex;                                               // +74
    short m_endBoneIndex;                                                 // +76
    hkEnum<SetAngleMethod, signed char> m_setAngleMethod;                 // +78
    hkEnum<RotationAxisCoordinates, signed char> m_rotationAxisCoordinates;  // +79
    hkBool m_isAdditive;                                                  // +7A
    hkArray<short, hkContainerHeapAllocator> m_boneChainIndices;          // +80
    hkArray<short, hkContainerHeapAllocator> m_parentBoneIndices;         // +90
};

// Sets a twist about +X with no bones chosen yet; the modifier is marked as one that keeps internal state.
// src: PC_PDB_2019 0x141ef66a0
hkbTwistModifier::hkbTwistModifier() :
    hkbModifier(HKB_NODE_TYPE_TWIST_MODIFIER), m_axisOfRotation(1.0f, 0.0f, 0.0f, 0.0f), m_twistAngle(0.0f),
    m_startBoneIndex(-1), m_endBoneIndex(-1), m_setAngleMethod(LINEAR),
    m_rotationAxisCoordinates(ROTATION_AXIS_IN_MODEL_COORDINATES), m_isAdditive(true)
{
    m_userData |= 1;
}
}   // namespace f4m_141ef66a0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef6730
namespace f4m_141ef6730 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
    void* m90; // +0x90
    int m98; // +0x98
    unsigned int m9c; // +0x9c
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142ea0f38[];
void FUN_1416550a0(void*, void*, int);
void FUN_1418bb5a0(void*, void*);

void* FUN_141ef6730(Object2* apArg1, Object* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142ea0f38;
    (&apArg1->m8c)[0] = 0x80000000;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->m9c = 0x80000000;
    FUN_1416550a0(&apArg1->m60, &apArg2->m60, 0 + 0x1b);
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace f4m_141ef6730

// @f4 0x141ef67c0
namespace f4m_141ef67c0 {
class hkaSkeleton
{
public:
    const short* parents() const { return *reinterpret_cast<const short* const*>(reinterpret_cast<const char*>(this) + 24); }
};
class hkbCharacter
{
public:
    const hkaSkeleton* skeleton() const
    {
        const char* setup = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(this) + 120);
        return *reinterpret_cast<const hkaSkeleton* const*>(setup + 32);
    }
};
class hkbContext
{
public:
    hkbCharacter* m_character;
};
class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, short startBone, short endBone, hkArray<short>& chain);
};
class hkbTwistModifier
{
protected:
    void getBonesForChain(short& startBoneIndex, short& endBoneIndex) const;
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x141ef67c0
void hkbTwistModifier::activate(const hkbContext& context)
{
    if (*reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 116) >= 0 &&
        *reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 118) >= 0)
    {
        unsigned short startBoneIndex, endBoneIndex;
        {
            short start, end;
            getBonesForChain(start, end);
            startBoneIndex = static_cast<unsigned short>(start);
            endBoneIndex = static_cast<unsigned short>(end);
        }
        const hkaSkeleton* skeleton = context.m_character->skeleton();
        hkArray<short>& chain = *reinterpret_cast<hkArray<short>*>(reinterpret_cast<char*>(this) + 128);
        if (hkaSkeletonUtils::getBoneChain(*skeleton, static_cast<short>(startBoneIndex), static_cast<short>(endBoneIndex), chain))
        {
            int parent = skeleton->parents()[static_cast<short>(startBoneIndex)];
            while (parent > -1)
            {
                hkArray<short>& ancestors = *reinterpret_cast<hkArray<short>*>(reinterpret_cast<char*>(this) + 144);
                ancestors.pushBack(static_cast<short>(parent));
                parent = skeleton->parents()[parent];
            }
        }
    }
}
}   // namespace f4m_141ef67c0

// @f4 0x141ef68b0
namespace f4m_141ef68b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    int m88; // +0x88
    uint8_t pad8c[0xc];
    int m98; // +0x98
};


int FUN_141ef68b0(Object* apArg1)
{
    apArg1->m88 = 0;
    apArg1->m98 = 0;
    return 0;
}
}   // namespace f4m_141ef68b0

// @f4 0x141ef6a90
namespace f4m_141ef6a90 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef6730(uint64_t, uint64_t);

void FUN_141ef6a90(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa0));
  if (value1 == 0) {
    return;
  }
  FUN_141ef6730((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef6a90

// @f4 0x141ef6ae0
namespace f4m_141ef6ae0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x78];
    Object3* m78; // +0x78
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141fd4690(void*, void*);

void FUN_141ef6ae0(void* apArg1, Object* apArg2)
{
    FUN_141fd4690(apArg1, apArg2->m0->m78->m20);
}
}   // namespace f4m_141ef6ae0

// @f4 0x141ef6b00
namespace f4m_141ef6b00 {
struct Object;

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
};


void FUN_141ef6b00(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_141ef6b00

// @f4 0x141ef6b10
namespace f4m_141ef6b10 {
struct RangeSource_141ef6b10
{
    char pad00[0x74];
    uint16_t low;   
    uint16_t high;  
};

void FUN_141ef6b10(RangeSource_141ef6b10* source, uint16_t* outLow, uint16_t* outHigh)
{
    *outLow = source->low;
    *outHigh = source->high;
    if ((int16_t)*outLow > (int16_t)*outHigh)
    {
        *outLow = source->high;
        *outHigh = source->low;
    }
}
}   // namespace f4m_141ef6b10

// @f4 0x141ef6b40
namespace f4m_141ef6b40 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray(hkFinishLoadedObjectFlag flag)
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

class hkbTwistModifier : public hkbModifier
{
public:
    hkbTwistModifier(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding60_80[0x80 - 0x60];
    hkArray<short> m_boneChainIndices;
    hkArray<short> m_parentBoneIndices;
};

// src: PC_PDB_2019 0x141ef6b40
hkbTwistModifier::hkbTwistModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_boneChainIndices(flag)
    , m_parentBoneIndices(flag)
{
    if (flag.m_finishing)
        m_flagsByte = 0x5b;
    m_flags |= 1;
}
}   // namespace f4m_141ef6b40

// @f4 0x141ef6bf0
namespace f4m_141ef6bf0 {
struct Object_141ef1630;

class Allocator_141ef6bf0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0;
void FUN_14171ccb0(Object_141ef1630*);

struct BufferPair_141ef6bf0 {
    uint8_t unk000[0x80];
    void* dataLow;
    uint32_t flagLow;
    int32_t countLow;
    void* dataHigh;
    uint32_t flagHigh;
    int32_t countHigh;
};

void FUN_141ef6bf0(BufferPair_141ef6bf0* object)
{
    int32_t highCount = object->countHigh;
    object->flagHigh = 0;
    if (highCount >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(highCount & 0x3fffffff) * 2;
        Allocator_141ef6bf0* allocator = reinterpret_cast<Allocator_141ef6bf0*>(&DAT_14382a4d0);
        allocator->unk20(object->dataHigh, bytes);
    }
    object->dataHigh = 0;
    int32_t* highCountSlot = &object->countHigh;
    *highCountSlot = static_cast<int32_t>(0x80000000u);
    int32_t lowCount = highCountSlot[-4];
    object->flagLow = 0;
    if (lowCount >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(lowCount & 0x3fffffff) * 2;
        Allocator_141ef6bf0* allocator = reinterpret_cast<Allocator_141ef6bf0*>(&DAT_14382a4d0);
        allocator->unk20(object->dataLow, bytes);
    }
    object->dataLow = 0;
    object->countLow = static_cast<int32_t>(0x80000000u);
    FUN_14171ccb0(reinterpret_cast<Object_141ef1630*>(object));
}
}   // namespace f4m_141ef6bf0

// @f4 0x141ef6ca0
namespace f4m_141ef6ca0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ef6ca0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef6ca0

// @f4 0x141ef6cd0
namespace f4m_141ef6cd0 {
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

void FUN_141ef6cd0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef6cd0

// @f4 0x141ef6d20
namespace f4m_141ef6d20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef6bf0(void* self);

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

hkObj* target_141ef6d20(hkObj* self, uint32_t flags) {
    FUN_141ef6bf0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef6d20

// @f4 0x141ef6d80
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ef6d80 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

// The base of the motors that drive constraints.  src: modding community (Buffout 4 PDB)
class hkpConstraintMotor : public hkReferencedObject {
public:
    // src: modding community (Havok headers)
    enum MotorType {
        TYPE_INVALID = 0,
        TYPE_POSITION = 1,
        TYPE_VELOCITY = 2,
        TYPE_SPRING_DAMPER = 3,
        TYPE_CALLBACK = 4,
        TYPE_MAX = 5
    };
    // src: PC_PDB_2019 (bound name)
    virtual hkpConstraintMotor* clone() const;
    unsigned char m_type;    // +10
};

// A motor whose force is clamped to a range.  src: modding community (Buffout 4 PDB)
class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    float m_minForce;    // +18
    float m_maxForce;    // +1C
};

// A motor that drives toward a target velocity.  src: modding community (Buffout 4 PDB)
class hkpVelocityConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    // src: PC_PDB_2019 (bound name)
    virtual hkpConstraintMotor* clone() const;
    float m_tau;                                          // +20
    float m_velocityTarget;                               // +24
    hkBool m_useVelocityTargetFromConstraintTargets;      // +28
};

// Makes a new motor with the same settings.  src: PC_PDB_2019 0x141ef6d80
hkpConstraintMotor* hkpVelocityConstraintMotor::clone() const
{
    hkpVelocityConstraintMotor* vcm = new hkpVelocityConstraintMotor(*this);
    return vcm;
}
}   // namespace f4m_141ef6d80
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef6e60
namespace f4m_141ef6e60 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ef6e60(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef6e60

// @f4 0x141ef6e90
namespace f4m_141ef6e90 {
// src: PC_PDB_2019 0x141ef6e90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct unsigned_int_16B
{
    unsigned_int_16B(uint32_t aunk00, uint32_t aunk04, uint32_t aunk08, uint32_t aunk0C) : unk00(aunk00), unk04(aunk04), unk08(aunk08), unk0C(aunk0C) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkUuid
{
public:
    hkUuid(unsigned int, unsigned int, unsigned int, unsigned int);

    unsigned_int_16B m_data;   // 00 unsigned int[16B]
};

hkUuid::hkUuid(unsigned int d0, unsigned int d1, unsigned int d2, unsigned int d3)
    : m_data((uint32_t)d0, (uint32_t)d1, (uint32_t)d2, (uint32_t)d3)
{
}
}   // namespace f4m_141ef6e90

// @f4 0x141ef6eb0
namespace f4m_141ef6eb0 {
// src: PC_PDB_2019 0x141ef6eb0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkUuid {
public:
    hkUuid(class hkFinishLoadedObjectFlag);
};

hkUuid::hkUuid(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141ef6eb0

// @f4 0x141ef6ec0
namespace f4m_141ef6ec0 {
extern unsigned char DAT_1465773b8[];

void* FUN_141ef6ec0()
{
    return DAT_1465773b8;
}
}   // namespace f4m_141ef6ec0

// @f4 0x141ef6ed0
namespace f4m_141ef6ed0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x4];
    unsigned char md; // +0xd
    uint8_t pade[0x4];
    unsigned char m12; // +0x12
    uint8_t pad13[0x4];
    unsigned char m17; // +0x17
};

int FUN_1416549e0(void*);
extern "C" __declspec(dllimport) int __stdcall isxdigit(int);

bool FUN_141ef6ed0(Object* apArg1)
{
    if (FUN_1416549e0(apArg1) != 0x24)
    {
        return false;
    }
    __int64 cur = 0;
    do
    {
        if ((isxdigit(((signed char*)apArg1)[cur])) == 0)
        {
            return false;
        }
        cur = cur + 1;
    } while ((cur) <= 7);
    __int64 value8 = cur;
    if (apArg1->m8 == 0x2d)
    {
        __int64 cur2 = 9;
        do
        {
            if ((isxdigit(((signed char*)apArg1)[cur2])) == 0)
            {
                return false;
            }
            cur2 = cur2 + 1;
        } while ((cur2) <= 0xc);
        __int64 value7 = cur2;
        if (apArg1->md == 0x2d)
        {
            __int64 cur3 = 0xe;
            do
            {
                if ((isxdigit(((signed char*)apArg1)[cur3])) == 0)
                {
                    return false;
                }
                cur3 = cur3 + 1;
            } while ((cur3) <= 0x11);
            __int64 value6 = cur3;
            if (apArg1->m12 == 0x2d)
            {
                __int64 cur4 = 0x13;
                do
                {
                    if ((isxdigit(((signed char*)apArg1)[cur4])) == 0)
                    {
                        return false;
                    }
                    cur4 = cur4 + 1;
                } while ((cur4) <= 0x16);
                if (apArg1->m17 == 0x2d)
                {
                    __int64 cur5 = 0x18;
                    do
                    {
                        if ((isxdigit(((signed char*)apArg1)[cur5])) == 0)
                        {
                            return false;
                        }
                        cur5 = cur5 + 1;
                    } while ((cur5) <= 0x23);
                    return true;
                }
                value6 = cur4;
            }
            value7 = value6;
        }
        value8 = value7;
    }
    return false;
}
}   // namespace f4m_141ef6ed0

// @f4 0x141ef6fd0
namespace f4m_141ef6fd0 {
// Havok 2014.1 hkMT19937RandomGenerator.h
class hkMT19937RandomGenerator
{
public:
	hkUint32 getRand();

protected:
	hkUint16 m_index;
	hkUint32* m_state;
};

class hkUuidPseudoRandomGenerator : public hkReferencedObject, public hkSingleton<hkUuidPseudoRandomGenerator>
{
public:
	hkMT19937RandomGenerator m_generator;
};

extern hkUuidPseudoRandomGenerator* DAT_1465773b0;   // hkSingleton<hkUuidPseudoRandomGenerator>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkUuid.h
class hkUuid
{
public:
	void setRandom();

protected:
	hkUint32 m_data[4];
};

// RFC-4122 field view of the 128 bits
struct hkUuidFields
{
	hkUint32 m_timeLow;
	hkUint16 m_timeMid;
	hkUint16 m_timeHiAndVersion;
	hkUint8 m_node[8];
};
union hkUuidView
{
	hkUint64 m_quad[2];
	hkUuidFields m_fields;
};

// src: PC_PDB_2019 0x141ef6fd0
void hkUuid::setRandom()
{
	hkReferencedObject::lockAll();
	hkUint32 r0 = DAT_1465773b0->m_generator.getRand();
	hkUint32 r1 = DAT_1465773b0->m_generator.getRand();
	hkUint32 r2 = DAT_1465773b0->m_generator.getRand();
	hkUint32 r3 = DAT_1465773b0->m_generator.getRand();
	hkUuidView r;
	hkUuidFields& f = r.m_fields;
	f.m_timeLow = r0;
	f.m_timeMid = hkUint16(r1 >> 16);
	f.m_timeHiAndVersion = hkUint16(r1);
	f.m_node[0] = hkUint8(r2 >> 24);
	f.m_node[1] = hkUint8(r2 >> 16);
	f.m_node[2] = hkUint8(r2 >> 8);
	f.m_node[3] = hkUint8(r2);
	f.m_node[4] = hkUint8(r3 >> 24);
	f.m_node[5] = hkUint8(r3 >> 16);
	f.m_node[6] = hkUint8(r3 >> 8);
	f.m_node[7] = hkUint8(r3);
	// RFC-4122 variant bits
	f.m_node[0] = (f.m_node[0] & 0x3f) | 0x80;
	// RFC-4122 version 4
	f.m_timeHiAndVersion = (f.m_timeHiAndVersion & 0x0fff) | 0x4000;
	*reinterpret_cast<hkUuidView*>(m_data) = r;
	hkReferencedObject::unlockAll();
}
}   // namespace f4m_141ef6fd0
