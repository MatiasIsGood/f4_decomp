// src/f4staging/f4blk_141ef0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef1050
namespace f4m_141ef1050 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
};


extern unsigned char DAT_142e591e8[];
void FUN_14171ccb0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141ef1050(Object* apArg1)
{
    apArg1->m0 = DAT_142e591e8;
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    FUN_14171ccb0(apArg1);
}
}   // namespace f4m_141ef1050

// @f4 0x141ef10c0
namespace f4m_141ef10c0 {
extern void FUN_1414b01e0(uint64_t, uint64_t);

uint8_t FUN_141ef10c0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x58) == 0) {
    FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("You must provide a child modifier."));
    return 0;
  }
  return 1;
}
}   // namespace f4m_141ef10c0

// @f4 0x141ef10f0
namespace f4m_141ef10f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ef10f0();
};

int BGSActionData::FUN_141ef10f0() {
    return 0;
}
}   // namespace f4m_141ef10f0

// @f4 0x141ef1100
namespace f4m_141ef1100 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbModifier : public hkReferencedObject
{
};

class hkbModifierWrapper : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* modifier);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141ef1100
void hkbModifierWrapper::setModifier(hkbModifier* modifier)
{
    m_modifier = modifier;
}
}   // namespace f4m_141ef1100

// @f4 0x141ef1190
namespace f4m_141ef1190 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned int m58; // +0x58
    uint8_t pad5c[0x4];
    uint8_t m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

extern unsigned char DAT_142ea01f8[];
void FUN_1414b0100(void*);
void FUN_1418bb520(void*, int);

void* FUN_141ef1190(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x53);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea01f8;
    (&apArg1->m58)[0] = 0xffffffff;
    FUN_1414b0100(&apArg1->m60);
    FUN_1414b0100(&apArg1->m68);
    return apArg1;
}
}   // namespace f4m_141ef1190

// @f4 0x141ef11e0
namespace f4m_141ef11e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142ea01f8[];
void FUN_1414b0180(void*, void*);
void FUN_1418bb5a0(void*, void*);

void* FUN_141ef11e0(Object2* apArg1, Object* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142ea01f8;
    apArg1->m58 = apArg2->m58;
    FUN_1414b0180(&apArg1->m60, &apArg2->m60);
    FUN_1414b0180(&apArg1->m68, &apArg2->m68);
    return apArg1;
}
}   // namespace f4m_141ef11e0

// @f4 0x141ef1250
namespace f4m_141ef1250 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef11e0(uint64_t, uint64_t);

void FUN_141ef1250(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  FUN_141ef11e0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef1250

// @f4 0x141ef1490
namespace f4m_141ef1490 {
struct ActivateEvent_141ef1490
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    int32_t eventType;          
    uint32_t unk5c;
    uint64_t attachment;        
    uint64_t localFrame;        
};

int FUN_1416549e0(uint64_t handle);
void FUN_1414b01e0(void* errorSink, const char* message);

bool FUN_141ef1490(ActivateEvent_141ef1490* event, void* unused, void* errorSink)
{
    if (event->eventType == -1)
    {
        FUN_1414b01e0(errorSink, "An activate event must be specified.");
        return false;
    }

    uint64_t localFrame = event->localFrame & ~1ull;
    if (localFrame == 0 || FUN_1416549e0(localFrame) < 1)
    {
        FUN_1414b01e0(errorSink, "A local frame must be specified.");
        return false;
    }

    uint64_t attachment = event->attachment & ~1ull;
    if (attachment == 0 || FUN_1416549e0(attachment) < 1)
    {
        FUN_1414b01e0(errorSink, "An attachment must be specified.");
        return false;
    }

    return true;
}
}   // namespace f4m_141ef1490

// @f4 0x141ef1510
namespace f4m_141ef1510 {
// src: PC_PDB_2019 0x141ef1510

extern char DAT_142ea01f8[];

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
    unsigned char tail[0x1c];
};

struct hkStringPtr
{
    void* data;
};

extern void FUN_1418bb890(hkbNode* node, hkFinishLoadedObjectFlag flag);
extern void FUN_1414b01b0(hkStringPtr* string, hkFinishLoadedObjectFlag flag);

struct hkbMoveBoneAttachmentModifier
{
    hkbNode base;
    hkStringPtr attachment;
    hkStringPtr localFrame;
    unsigned char tail[0x18];

    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);
};

hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag)
{
    FUN_1418bb890(&base, flag);
    base.vtable = DAT_142ea01f8;
    FUN_1414b01b0(&attachment, flag);
    FUN_1414b01b0(&localFrame, flag);
    if (flag.m_finishing != 0)
        base.flags = 0x53;
}
}   // namespace f4m_141ef1510

// @f4 0x141ef1560
namespace f4m_141ef1560 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

void FUN_1414b01c0(void*);
void FUN_14171ccb0(void*);

void FUN_141ef1560(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m68);
    FUN_1414b01c0(&apArg1->m60);
    FUN_14171ccb0(apArg1);
}
}   // namespace f4m_141ef1560

// @f4 0x141ef1590
namespace f4m_141ef1590 {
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

void FUN_141ef1590(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef1590

// @f4 0x141ef15c0
namespace f4m_141ef15c0 {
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

void FUN_141ef15c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef15c0

// @f4 0x141ef1630
namespace f4m_141ef1630 {
struct Object_141ef1630
{
    void* vtable;                 
    uint8_t unk08[2];             
    uint16_t allocSize;           
    uint8_t unk0c[0x54];          
    void* member60;               
    uint8_t unk68[0x08];          
};

extern uint32_t DAT_145b02960;

void FUN_1414b01c0(void* member);
void FUN_14171ccb0(Object_141ef1630* object);

Object_141ef1630* FUN_141ef1630(Object_141ef1630* object, unsigned int deleteFlags)
{
    FUN_1414b01c0(&object->unk68[0]);
    FUN_1414b01c0(&object->member60);
    FUN_14171ccb0(object);
    if (deleteFlags & 1)
    {
        uint32_t size = 0x70;
        if (object->allocSize != 0xffff)
            size = object->allocSize;
        void* tls = TlsGetValue(DAT_145b02960);
        void* allocator = *(void**)((char*)tls + 0x58);
        void** vtbl = *(void***)allocator;
        ((void(__fastcall*)(void*, Object_141ef1630*, uint32_t))vtbl[2])(allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141ef1630

// @f4 0x141ef16b0
namespace f4m_141ef16b0 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
struct hkbNodeInfo;
struct hkbSyncVariableSetup;

enum hkbNodeType
{
    HKB_NODE_TYPE_MOVE_CHARACTER_MODIFIER = 0x54,
};

class hkbVariableBindingSet;

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph,
        bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    explicit hkbNode(hkbNodeType type);

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timeStep);

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
protected:
    explicit hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}

private:
    hkBool m_enable;
};

class hkbMoveCharacterModifier : public hkbModifier
{
public:
    hkbMoveCharacterModifier();
    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timeStep);

private:
    hkVector4f m_offsetPerSecondMS;
    float m_timeSinceLastModify;
};

// src: PC_PDB_2019 0x141ef16b0
hkbMoveCharacterModifier::hkbMoveCharacterModifier()
    : hkbModifier(HKB_NODE_TYPE_MOVE_CHARACTER_MODIFIER),
      m_offsetPerSecondMS(0.0f, 0.0f, 0.0f),
      m_timeSinceLastModify(0.0f)
{
}
}   // namespace f4m_141ef16b0

// @f4 0x141ef16f0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ef16f0 {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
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
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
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
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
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
class hkbNode : public hkbBindable {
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
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Whether Havok copies a type as plain memory.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        copyFromArray(a, typename hkIsPodType<T>::type());
        return *this;
    }
    // Plain elements: a new buffer when the old one is too small, then a plain copy.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsPod)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
    }
    // Elements with their own copy code: assign the overlap, construct the rest.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsClass)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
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

// Moves the character by a fixed speed.  src: PC_PDB_2019 (class name)
class hkbMoveCharacterModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ef16f0
    hkbMoveCharacterModifier(const hkbMoveCharacterModifier& mod);

    hkVector4f m_offsetPerSecondMS;   // +60
    float m_timeSinceLastModify;      // +70
};

// src: PC_PDB_2019 0x141ef16f0
hkbMoveCharacterModifier::hkbMoveCharacterModifier(const hkbMoveCharacterModifier& mod) :
    hkbModifier(mod), m_offsetPerSecondMS(mod.m_offsetPerSecondMS), m_timeSinceLastModify(0.0f)
{
}
}   // namespace f4m_141ef16f0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef1750
namespace f4m_141ef1750 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    int m70; // +0x70
};


void FUN_141ef1750(Object* apArg1)
{
    apArg1->m70 = 0;
}
}   // namespace f4m_141ef1750

// @f4 0x141ef1760
namespace f4m_141ef1760 {
struct Record_141ef1760
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    float value;
};
void FUN_141ef1760(Record_141ef1760* record, unsigned int context, float value)
{
    record->value = value;
}
}   // namespace f4m_141ef1760

// @f4 0x141ef1770
namespace f4m_141ef1770 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef16f0(uint64_t, uint64_t);

void FUN_141ef1770(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  FUN_141ef16f0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef1770

// @f4 0x141ef17c0
namespace f4m_141ef17c0 {
class hkbContext;
class hkbGeneratorOutput;

// A modifier that moves the character by an offset that integrates over time.
class hkbMoveCharacterModifier {
public:
    virtual void predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset);
};

// The shared implementation the move-character modifiers delegate to.
class hkbMoveCharacterModifierUtils {
public:
    static void modifyInternal(hkbMoveCharacterModifier& modifier, hkbGeneratorOutput& inOut, float timeStep);
};

// src: PC_PDB_2019 0x141ef17c0
void hkbMoveCharacterModifier::predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut,
                                                float timeOffset)
{
    hkbMoveCharacterModifierUtils::modifyInternal(*this, inOut, 0.0f);
}
}   // namespace f4m_141ef17c0

// @f4 0x141ef17e0
namespace f4m_141ef17e0 {
// src: PC_PDB_2019 0x141ef17e0

class hkbContext
{
};

class hkbGeneratorOutput
{
};

class hkbMoveCharacterModifier;

class hkbMoveCharacterModifierUtils
{
public:
    static void modifyInternal(hkbMoveCharacterModifier& modifier, hkbGeneratorOutput& inOut, float timeOffset);
};

class hkbMoveCharacterModifier
{
public:
    virtual void FUN_141ef17e0(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset);
};

void hkbMoveCharacterModifier::FUN_141ef17e0(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset)
{
    hkbMoveCharacterModifierUtils::modifyInternal(*this, inOut, timeOffset);
}
}   // namespace f4m_141ef17e0

// @f4 0x141ef1800
namespace f4m_141ef1800 {
// src: PC_PDB_2019 0x141ef1800
// hkbMoveCharacterModifier's load-finish constructor: it calls the hkbNode
// base constructor, installs the vtable, then marks the object during
// deserialization by writing 0x54 into a flag byte when the load is finishing.

struct hkFinishLoadedObjectFlag { int m_finishing; };

void FUN_1418bb890(void* self, hkFinishLoadedObjectFlag flag);
extern unsigned char DAT_142ea0358[8];

struct hkbMoveCharacterModifier {
    void* vtablePtr;
    long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    struct FlagBytes { unsigned char b0, b1, b2, b3, b4, b5, b6, b7; } m_flags40;
    hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag);
};

hkbMoveCharacterModifier::hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag) {
    FUN_1418bb890(this, flag);
    this->vtablePtr = DAT_142ea0358;
    if (flag.m_finishing != 0)
        m_flags40.b3 = 0x54;
}
}   // namespace f4m_141ef1800

// @f4 0x141ef1840
namespace f4m_141ef1840 {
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

void FUN_141ef1840(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef1840

// @f4 0x141ef1870
namespace f4m_141ef1870 {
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

void FUN_141ef1870(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef1870

// @f4 0x141ef18c0
namespace f4m_141ef18c0 {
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

hkObj* target_141ef18c0(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef18c0

// @f4 0x141ef1920
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ef1920 {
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
    HKB_NODE_TYPE_POWERED_RAGDOLL_CONTROLS_MODIFIER = 0x55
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
class hkbBoneWeightArray : public hkReferencedObject {
};
// How hard the powered ragdoll drives toward the pose.  src: modding community (Havok headers)
struct __declspec(align(16)) hkbPoweredRagdollControlData {
    HK_FORCE_INLINE hkbPoweredRagdollControlData() :
        m_maxForce(50.0f), m_tau(0.8f), m_damping(1.0f), m_proportionalRecoveryVelocity(2.0f),
        m_constantRecoveryVelocity(1.0f)
    {
    }
    float m_maxForce;                         // +00
    float m_tau;                              // +04
    float m_damping;                          // +08
    float m_proportionalRecoveryVelocity;     // +0C
    float m_constantRecoveryVelocity;         // +10
};
// How the world-from-model transform is found for a ragdoll.  src: modding community (Havok headers)
struct hkbWorldFromModelModeData {
    // src: reasoned
    enum WorldFromModelMode {
        WORLD_FROM_MODEL_MODE_USE_OLD = 0,
        WORLD_FROM_MODEL_MODE_USE_INPUT = 1,
        WORLD_FROM_MODEL_MODE_COMPUTE = 2,
        WORLD_FROM_MODEL_MODE_NONE = 3,
        WORLD_FROM_MODEL_MODE_RAGDOLL = 4
    };
    HK_FORCE_INLINE hkbWorldFromModelModeData() {}
    short m_poseMatchingBone0;                            // +00
    short m_poseMatchingBone1;                            // +02
    short m_poseMatchingBone2;                            // +04
    hkEnum<WorldFromModelMode, signed char> m_mode;       // +06
};

// Drives the powered ragdoll toward the incoming pose.
// src: PC_PDB_2019 (class name, field names and types of 0x141ef1920)
class hkbPoweredRagdollControlsModifier : public hkbModifier {
public:
    hkbPoweredRagdollControlsModifier();

    hkbPoweredRagdollControlData m_controlData;                         // +60
    hkRefPtr<hkbBoneIndexArray> m_bones;                                // +80
    hkbWorldFromModelModeData m_worldFromModelModeData;                 // +88
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;                         // +90
    float m_animationBlendFraction;                                     // +98
};

// Sets the default drive; the modifier is marked as one that keeps internal state.
// src: PC_PDB_2019 0x141ef1920
hkbPoweredRagdollControlsModifier::hkbPoweredRagdollControlsModifier() :
    hkbModifier(HKB_NODE_TYPE_POWERED_RAGDOLL_CONTROLS_MODIFIER), m_bones(0), m_boneWeights(0),
    m_animationBlendFraction(0.0f)
{
    m_userData |= 1;
    m_worldFromModelModeData.m_mode = hkbWorldFromModelModeData::WORLD_FROM_MODEL_MODE_NONE;
    m_worldFromModelModeData.m_poseMatchingBone0 = -1;
    m_worldFromModelModeData.m_poseMatchingBone1 = -1;
    m_worldFromModelModeData.m_poseMatchingBone2 = -1;
}
}   // namespace f4m_141ef1920
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef1c90
namespace f4m_141ef1c90 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x78];
    void* m80;
    uint8_t pad88[0x8];
    void* m90;
};

extern unsigned char DAT_142ea0438[];
void FUN_14171ccb0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141ef1c90(Object* apArg1)
{
    apArg1->m0 = DAT_142ea0438;
    void* p90 = (&apArg1->m90)[0];
    if (p90 != 0)
    {
        HkRemoveReference(p90);
    }
    apArg1->m90 = 0;
    void* p80 = (&apArg1->m80)[0];
    if (p80 != 0)
    {
        HkRemoveReference(p80);
    }
    apArg1->m80 = 0;
    FUN_14171ccb0(apArg1);
}
}   // namespace f4m_141ef1c90

// @f4 0x141ef1d60
namespace f4m_141ef1d60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x8];
    Object3* m90; // +0x90
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void FUN_141ef1d60(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m90 != 0)
    {
        apArg1->m90->vf4(apArg2);
    }
    if (apArg1->m80 != 0)
    {
        apArg1->m80->vf4(apArg2);
    }
}
}   // namespace f4m_141ef1d60

// @f4 0x141ef1dc0
namespace f4m_141ef1dc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x68];
    Object2* m80; // +0x80
    short m88; // +0x88
    short m8a; // +0x8a
    short m8c; // +0x8c
    unsigned char m8e; // +0x8e
    uint8_t pad8f[0x1];
    Object3* m90; // +0x90
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

void FUN_1414b01e0(void*, const char*);
void* FUN_1419b65e0(void*, const char*);

unsigned char FUN_141ef1dc0(Object* apArg1, void* apArg2, void* apArg3)
{
    void* value2;
    void* value7;
    unsigned char value8;
    unsigned char value9;
    void* value;
    unsigned char value11;
    if (apArg1->m8e == 2)
    {
        unsigned char value3;
        void* value4;
        if (apArg1->m88 < 0)
        {
            value = apArg1->m10;
            if (!(apArg1->m10 == 0 || (FUN_1419b65e0(apArg1->m10, "worldFromModelModeData/poseMatchingBone0")) == 0))
            {
                value2 = value;
                goto L_58;
            }
            value3 = 0;
            value4 = value;
        }
        else
        {
            value2 = apArg1->m10;
            L_58: ;
            value3 = 1;
            value4 = value2;
        }
        unsigned char value5;
        if (apArg1->m8a < 0)
        {
            if (!(value4 == 0 || (FUN_1419b65e0(value4, "worldFromModelModeData/poseMatchingBone1")) == 0))
            {
                goto L_83;
            }
            value5 = 0;
        }
        else
        {
            L_83: ;
            value5 = 1;
        }
        unsigned char value6;
        if (apArg1->m8c < 0)
        {
            if (!(value4 == 0 || (FUN_1419b65e0(value4, "worldFromModelModeData/poseMatchingBone2")) == 0))
            {
                goto L_ad;
            }
            value6 = 0;
        }
        else
        {
            L_ad: ;
            value6 = 1;
        }
        if (((value6 + value5) + value3) < 3)
        {
            FUN_1414b01e0(apArg3, "You must specify all three pose matching bones.");
            return false;
        }
        if (apArg1->m88 == -1 || apArg1->m88 != apArg1->m8a)
        {
            if (apArg1->m8a == -1 || apArg1->m8a != apArg1->m8c)
            {
                if (!(apArg1->m8c != -1 && apArg1->m8c == apArg1->m88))
                {
                    value7 = value4;
                    goto L_132;
                }
            }
        }
        FUN_1414b01e0(apArg3, "Each pose matching bone must be unique.");
        value11 = 0;
    }
    else
    {
        value7 = apArg1->m10;
        L_132: ;
        if (apArg1->m80 == 0 || apArg1->m80->m38 <= 0)
        {
            if (!(value7 != 0 && (FUN_1419b65e0(value7, "bones")) != 0))
            {
                goto L_162;
            }
        }
        value8 = 1;
        goto L_165;
        L_162: ;
        value8 = 0;
        L_165: ;
        if (apArg1->m90 == 0 || apArg1->m90->m38 <= 0)
        {
            if (!(value7 != 0 && (FUN_1419b65e0(value7, "boneWeights")) != 0))
            {
                goto L_194;
            }
        }
        value9 = 1;
        goto L_196;
        L_194: ;
        value9 = 0;
        L_196: ;
        unsigned char value10;
        if (value8 != 0 && value9 != 0)
        {
            FUN_1414b01e0(apArg3, "You cannot specify both m_bones and m_boneWeights.  Note that m_boneWeights is deprecated.");
            value10 = 0;
        }
        else
        {
            value10 = 1;
        }
        value11 = value10;
    }
    return value11;
}
}   // namespace f4m_141ef1dc0

// @f4 0x141ef1f90
namespace f4m_141ef1f90 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef19b0(uint64_t, uint64_t);

void FUN_141ef1f90(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa0));
  if (value1 == 0) {
    return;
  }
  FUN_141ef19b0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef1f90

// @f4 0x141ef1fe0
namespace f4m_141ef1fe0 {
void FUN_141fcc500(void*, void*, void*);

void FUN_141ef1fe0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141fcc500(apArg1, apArg3, apArg3);
}
}   // namespace f4m_141ef1fe0

// @f4 0x141ef1ff0
namespace f4m_141ef1ff0 {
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

class hkbPoweredRagdollControlsModifier : public hkbModifier
{
public:
    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141ef1ff0
hkbPoweredRagdollControlsModifier::hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x55;
    }
    m_flags |= 1;
}
}   // namespace f4m_141ef1ff0
