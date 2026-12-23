// src/f4staging/f4blk_141f70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141f72310
namespace f4m_141f72310 {
class hkbEvent
{
public:
    int m_id;        // 0x00
    void* m_payload; // 0x08
    void* m_sender;  // 0x10
};

template <class T>
struct hkQueue
{
    void enqueue(const T& element);
};

struct hkbCharacter
{
    uint8_t unk00[0xb8];
    hkQueue<hkbEvent>* m_eventQueue; // 0xb8
};

struct hkbSymbolIdMap
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual int getExternal(int id); // 0x20
};

struct hkbBehaviorGraph
{
    uint8_t unk00[0xf0];
    hkbSymbolIdMap* m_eventIdMap; // 0xf0
};

struct hkbContext
{
    hkbCharacter* m_character;        // 0x00
    hkbBehaviorGraph* m_rootBehavior; // 0x08
    hkbBehaviorGraph* m_behavior;     // 0x10
    uint8_t unk18[8];
    hkQueue<hkbEvent>* m_eventQueue;  // 0x20
};

struct hkbEventProperty
{
    int m_id;        // 0x58
    void* m_payload; // 0x60
};

// src: PC_PDB_2019 0x141f72310
class BSRagdollContactListenerModifier
{
public:
    virtual void update(const hkbContext& arContext, float);

    uint8_t unk08[0x50];             // hkbModifier base
    hkbEventProperty m_contactEvent; // 0x58
    uint8_t unk68[8];                // m_bones
    hkBool m_throwEvent;             // 0x70
};

void BSRagdollContactListenerModifier::update(const hkbContext& arContext, float)
{
    int m_id;
    hkQueue<hkbEvent>* m_eventQueue;
    hkbSymbolIdMap* m_pntr;
    void* m_payload;
    hkbEvent element;

    if (m_throwEvent && (m_id = m_contactEvent.m_id) != -1)
    {
        m_eventQueue = arContext.m_eventQueue;
        m_pntr = arContext.m_behavior->m_eventIdMap;
        if (m_eventQueue == nullptr)
            m_eventQueue = arContext.m_character->m_eventQueue;
        m_payload = m_contactEvent.m_payload;
        element.m_id = m_id;
        element.m_sender = this;
        element.m_payload = m_payload;
        if (m_pntr != nullptr)
            element.m_id = m_pntr->getExternal(m_id);
        m_eventQueue->enqueue(element);
        m_throwEvent = false;
    }
    else
    {
        m_throwEvent = false;
    }
}
}   // namespace f4m_141f72310

// @f4 0x141f72590
namespace f4m_141f72590 {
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
void* FUN_141f72590(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f72590

// @f4 0x141f725c0
namespace f4m_141f725c0 {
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
void FUN_141f725c0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f725c0

// @f4 0x141f72610
namespace f4m_141f72610 {
void FUN_141f71de0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRagdollContactListenerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRagdollContactListenerModifier(void* object, uint32_t flags) {
    FUN_141f71de0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f72610

// @f4 0x141f72670
namespace f4m_141f72670 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m30;
    uint8_t pad38[0x18];
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    int m5c;
    unsigned int m60;
    uint8_t pad64[0x4];
    void* m68;
    unsigned char m70;
    uint8_t pad71[0x3];
    int m74;
};

extern unsigned char DAT_142ea62e8[];
void FUN_1418bb520(void*, int);

void* FUN_141f72670(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x7b);
    apArg1->m50 = 1;
    (&apArg1->m5c)[0] = 0x3f800000;
    apArg1->m0 = DAT_142ea62e8;
    (&apArg1->m58)[0] = 0;
    apArg1->m68 = 0;
    apArg1->m60 = 0xffffffff;
    (&apArg1->m70)[0] = 0;
    apArg1->m30 |= 2;
    apArg1->m74 = 0;
    return apArg1;
}
}   // namespace f4m_141f72670

// @f4 0x141f726d0
namespace f4m_141f726d0 {
// BSRandomAlarmModifier vtable.  src: RTTI (??_7BSRandomAlarmModifier@@6B@)
extern "C" char DAT_142ea62e8[];

// The base node constructor.  src: traced callee
extern "C" void FUN_1418bb890(void* self, int nArg);

// The constructor argument record.  src: reasoned name
struct ModifierInit {
    int m_nValue;   // +0x00
};

// The random alarm modifier.  src: RTTI (BSRandomAlarmModifier)
struct BSRandomAlarmModifier {
    void* m_pVTable;          // +0x00
    uint8_t m_pad08[0x28];
    uint64_t m_uFlags30;      // +0x30
    uint8_t m_pad38[0x0b];
    uint8_t m_ucField43;      // +0x43
    uint8_t m_pad44[0x30];
    uint32_t m_uField74;      // +0x74
};

// Initialises the random alarm modifier.  src: RTTI (BSRandomAlarmModifier)
BSRandomAlarmModifier* FUN_141f726d0(BSRandomAlarmModifier* self,
                                     ModifierInit arg)
{
    FUN_1418bb890(self, arg.m_nValue);

    self->m_uFlags30 |= 2;
    self->m_pVTable = DAT_142ea62e8;
    self->m_uField74 = 0;

    if (arg.m_nValue)
        self->m_ucField43 = 0x82;

    return self;
}
}   // namespace f4m_141f726d0

// @f4 0x141f72720
namespace f4m_141f72720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f72910(void* mem, void* arg);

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
void* AllocAndConstruct_141f72720(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x78);
    return mem ? FUN_141f72910(mem, arg) : 0;
}
}   // namespace f4m_141f72720

// @f4 0x141f72770
namespace f4m_141f72770 {
class BSRandomAlarmModifier;

float FUN_141f72a00(BSRandomAlarmModifier* object);

// src: RTTI (slot 7 of BSRandomAlarmModifier's vtable); the function's name is not known. Picks the next alarm time
// with FUN_141f72a00 and stores it at +0x74.
void FUN_141f72770(BSRandomAlarmModifier* object)
{
    *reinterpret_cast<float*>(reinterpret_cast<char*>(object) + 0x74) = FUN_141f72a00(object);
}
}   // namespace f4m_141f72770

// @f4 0x141f72910
namespace f4m_141f72910 {
// Compares and exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);

// The hkbModifier vtable.  src: RTTI
extern "C" char DAT_142def588[];
// The BSRandomAlarmModifier vtable.  src: RTTI
extern "C" char DAT_142ea62e8[];

// The base copy constructor.  src: reasoned name
extern "C" void FUN_1418bb5a0(void* aSelf, const void* aOther);

// The two 16-bit halves of the reference count.  src: reasoned name
struct RefParts
{
    unsigned short m_usRefs;     // +0x00
    unsigned short m_usHandles;  // +0x02
};

// The reference-count dword.  src: reasoned name
union RefCount
{
    volatile long m_iValue;
    RefParts m_parts;
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    void** m_pVtable;  // +0x00
    RefCount m_count;  // +0x08
};

// Adds one smart reference.  src: reasoned name
static __forceinline void AddRef(RefObject* aObject)
{
    if (aObject->m_count.m_parts.m_usHandles != 0)
    {
        for (;;)
        {
            unsigned int old = (unsigned int)aObject->m_count.m_iValue;
            unsigned int next = (old & 0xFFFF0000u) | ((old + 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(&aObject->m_count.m_iValue, (long)next, (long)old) == (long)old)
                break;
        }
    }
}

// Drops one smart reference.  src: reasoned name
static __forceinline void ReleaseRef(RefObject* aObject)
{
    if (aObject->m_count.m_parts.m_usHandles != 0)
    {
        unsigned int next;
        for (;;)
        {
            unsigned int old = (unsigned int)aObject->m_count.m_iValue;
            next = (old & 0xFFFF0000u) | ((old - 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(&aObject->m_count.m_iValue, (long)next, (long)old) == (long)old)
                break;
        }
        if ((next & 0xFFFFu) == 0)
            ((void (__fastcall**)(RefObject*))aObject->m_pVtable)[3](aObject);
    }
}

// Assigns the smart pointer.  src: reasoned name
static __forceinline void AssignPtr(RefObject** aSlot, RefObject* aValue)
{
    if (aValue != NULL)
        AddRef(aValue);
    RefObject* old = *aSlot;
    if (old != NULL)
        ReleaseRef(old);
    *aSlot = aValue;
}

// The modifier being copied.  src: reasoned name
struct BSRandomAlarmModifier
{
    void* m_pVtable;                 // +0x00
    char pad08[0x30 - 0x08];
    unsigned long long m_uiFlags30;  // +0x30
    char pad38[0x50 - 0x38];
    unsigned char m_uc50;            // +0x50
    char pad51[0x58 - 0x51];
    int m_i58;                       // +0x58
    int m_i5C;                       // +0x5C
    int m_i60;                       // +0x60
    RefObject* m_p68;                // +0x68
    unsigned char m_uc70;            // +0x70
    char pad71[0x74 - 0x71];
    int m_i74;                       // +0x74
};

// Copies the modifier.
// src: reasoned name
BSRandomAlarmModifier* FUN_141f72910(BSRandomAlarmModifier* self, const BSRandomAlarmModifier* aOther, void* aUnused)
{
    FUN_1418bb5a0(self, aOther);
    self->m_pVtable = DAT_142def588;
    self->m_uc50 = aOther->m_uc50;
    self->m_pVtable = DAT_142ea62e8;
    self->m_i58 = aOther->m_i58;
    self->m_i5C = aOther->m_i5C;
    self->m_i60 = aOther->m_i60;
    self->m_p68 = NULL;
    AssignPtr(&self->m_p68, aOther->m_p68);
    self->m_uc70 = aOther->m_uc70;
    self->m_i74 = aOther->m_i74;
    self->m_uiFlags30 |= 2;
    return self;
}
}   // namespace f4m_141f72910

// @f4 0x141f72a00
namespace f4m_141f72a00 {
extern const float DAT_142c48d60;

class hkbBehaviorGraphData;
class hkbCharacterSetup;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbVariableBindingSet;
struct hkbNodeInfo;

class hkPseudoRandomGenerator
{
public:
    float getRandRange(float minimum, float maximum);
};

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
    hkBool m_enable;
    hkBool m_padModifier[3];
};

class hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkPseudoRandomGenerator* getPseudoRandomGenerator() const { return m_pseudoRandomGenerator; }

private:
    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    class hkbRagdollDriver* m_ragdollDriver;
    class hkbRagdollInterface* m_ragdollInterface;
    class hkbCharacterControllerDriver* m_characterControllerDriver;
    class hkbFootIkDriver* m_footIkDriver;
    class hkbHandIkDriver* m_handIkDriver;
    class hkbDockingDriver* m_dockingDriver;
    class hkbAiControlDriver* m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->getBehaviorGraph(); }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

class BSRandomAlarmModifier : public hkbModifier
{
protected:
    float ChooseNewRandomNumber(const hkbContext& context);

private:
    float m_minTime;
    float m_maxTime;
};

// src: PC_PDB_2019 0x141f72a00
float BSRandomAlarmModifier::ChooseNewRandomNumber(const hkbContext& context)
{
    float alarmTime = DAT_142c48d60;
    const hkbBehaviorGraph* behavior = context.getRootBehavior();
    hkPseudoRandomGenerator* random = behavior ? behavior->getPseudoRandomGenerator() : nullptr;
    if (random && m_minTime >= 0.0f && m_maxTime >= 0.0f && !(m_minTime > m_maxTime))
        alarmTime = random->getRandRange(m_minTime, m_maxTime);
    return alarmTime;
}
}   // namespace f4m_141f72a00

// @f4 0x141f72a60
namespace f4m_141f72a60 {
// A reference-counted object: a virtual table, then one 32-bit word that packs the
// reference count in its low half and the allocation flags in its high half.
// src: reasoned name (Havok-style reference count word)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases the object when the last reference goes

    union RefCountWord {
        uint32_t value;                 // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0A allocation size and flags, zero for static objects
        };
    };
    RefCountWord refCount;   // +0x08
};

// The owner keeps its reference-counted child at offset 0x68.
class Owner {
public:
    uint8_t unk00[0x68];
    RefCountedObject* child;   // +0x68
};

// Releases the owner after the child reference is dropped.  src: reasoned name
void FUN_14171ccb0(Owner* owner);

extern "C" long _InterlockedCompareExchange(long volatile* value, long exchange, long comparand);

void FUN_141f72a60(Owner* owner)
{
    RefCountedObject* child = owner->child;
    if (child != 0) {
        if (child->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = child->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&child->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                child->Destroy();
        }
    }
    owner->child = nullptr;
    FUN_14171ccb0(owner);
}
}   // namespace f4m_141f72a60

// @f4 0x141f72ac0
namespace f4m_141f72ac0 {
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
void* FUN_141f72ac0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f72ac0

// @f4 0x141f72af0
namespace f4m_141f72af0 {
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
void FUN_141f72af0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f72af0

// @f4 0x141f72b40
namespace f4m_141f72b40 {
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

class Shared_141f72b40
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
			if ((desired & 0xffff) == 0)
				Destroy();
		}
	}
};

class hkReferencedObject_141f72b40
{
public:
	virtual ~hkReferencedObject_141f72b40() throw() {}

	void operator delete(void* p, size_t nbytes)
	{
		hkReferencedObject_141f72b40* object = static_cast<hkReferencedObject_141f72b40*>(p);
		hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
	}

	uint16_t m_referenceCount;      // 0x08
	uint16_t m_memSizeAndFlags;     // 0x0A
};

class BSRandomAlarmModifier : public hkReferencedObject_141f72b40
{
public:
	void* FUN_141f72b40(uint32_t flags);

	char pad10[0x58];
	Shared_141f72b40* shared;       // 0x68
	char pad70[8];
};

void FUN_14171ccb0(BSRandomAlarmModifier* self) throw();

void* BSRandomAlarmModifier::FUN_141f72b40(uint32_t flags)
{
	Shared_141f72b40* s = shared;
	if (s)
		s->Release();
	shared = 0;
	FUN_14171ccb0(this);
	if (flags & 1)
		operator delete(this, sizeof(*this));
	return this;
}
}   // namespace f4m_141f72b40

// @f4 0x141f72bf0
namespace f4m_141f72bf0 {
// Havok node type tags.  src: PC_PDB_2019 (hkbNodeType)
enum hkbNodeType
{
    HKB_NODE_TYPE_GENERATOR = 0x17
};

// Per-generator partition data.  src: PC_PDB_2019
class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo() throw();
    char m_pad000[0x28];
};

// The base node.  src: PC_PDB_2019 (hkbNode)
class hkbNode
{
public:
    hkbNode(hkbNodeType eType);

    virtual ~hkbNode() {}

    char m_pad008[0x28];
    uint64_t m_uFlags;      // 0x30
    char m_pad038[0x18];
};

// A generator node.  src: PC_PDB_2019 (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkbNodeType eType) : hkbNode(eType)
    {
        m_pSomething78 = NULL;
        m_uFlags |= 1;
    }

    virtual ~hkbGenerator() {}

    hkbGeneratorPartitionInfo m_PartitionInfo;   // 0x50
    void* m_pSomething78;                        // 0x78
    char m_pad080[0x10];                         // 0x80
};

// A retargeting generator.  src: PC_PDB_2019 (BSRetargetBodyBlend)
class BSRetargetBodyBlend : public hkbGenerator
{
public:
    BSRetargetBodyBlend();

    virtual ~BSRetargetBodyBlend() {}

    hkbGenerator* m_pDefaultGenerator;   // 0x90
    void* m_pad098;                      // 0x98
    hkbGenerator* m_pTargetGenerator;    // 0xa0
    char m_pad0a8[8];
};

// src: PC_PDB_2019 0x141f72bf0
BSRetargetBodyBlend::BSRetargetBodyBlend()
    : hkbGenerator(HKB_NODE_TYPE_GENERATOR)
{
    m_pDefaultGenerator = NULL;
    m_pTargetGenerator = NULL;
}
}   // namespace f4m_141f72bf0

// @f4 0x141f72c50
namespace f4m_141f72c50 {
// Vtables of the base and derived behaviour classes.  src: reasoned name
extern "C" char DAT_142dc2218[];   // ??_7hkbGenerator@@6B@
extern "C" char DAT_142ea64b8[];   // ??_7BSRetargetBodyBlend@@6B@

// Base constructor.  src: reasoned name
void FUN_1418bb890(void* self);

// Constructs the generator data at +0x50.  src: reasoned name
void FUN_141872490(void* data);

// Options passed to the constructor.  src: reasoned name
struct BlendOptions {
    uint32_t value;
};

// Body-blend behaviour attached to a character.  src: reasoned name
struct RetargetBodyBlend {
    void** vtable;      // +0
    char pad008[0x28];
    uint64_t flags30;   // +0x30
    char pad038[0xb];
    uint8_t mode43;     // +0x43
    char pad044[0xc];
    char generator50[1];// +0x50
};

// Constructs the retarget body blend; the mode byte is set for non-zero flags.  src: reasoned name
RetargetBodyBlend* FUN_141f72c50(RetargetBodyBlend* self, BlendOptions flags)
{
    FUN_1418bb890(self);
    self->vtable = (void**)DAT_142dc2218;
    FUN_141872490(self->generator50);
    self->flags30 |= 1;
    self->vtable = (void**)DAT_142ea64b8;
    if (flags.value)
        self->mode43 = 0x17;
    return self;
}
}   // namespace f4m_141f72c50

// @f4 0x141f72ca0
namespace f4m_141f72ca0 {
struct DispatchObject141f72ca0 { const void* dispatch; };
extern const char DAT_142ea64b8[];
void FUN_1418a4df0(DispatchObject141f72ca0* self);

void FUN_141f72ca0(DispatchObject141f72ca0* self)
{
    self->dispatch = DAT_142ea64b8;
    FUN_1418a4df0(self);
}
}   // namespace f4m_141f72ca0

// @f4 0x141f72cc0
namespace f4m_141f72cc0 {
class Allocator_141f74370;

extern Allocator_141f74370 DAT_14382a4d0;

struct HashTable_141f72cc0 {
    int unk00;       
    int unk04;       
    int unk08;       
    uint32_t count;  
};

struct HashSlot_141f72cc0 {
    uint32_t value;  
};

struct Container_141f72cc0 {
    HashTable_141f72cc0* table;  
};

struct State_141f72cc0 {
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
    virtual int unk58();
    uint64_t unk08_;  
    uint64_t unk10_;  
    uint64_t unk18_;  
    uint64_t unk20_;  
    uint64_t unk28_;  
    uint64_t unk30_;  
    uint64_t unk38_;  
    uint64_t unk40_;  
    uint64_t unk48_;  
    uint64_t unk50_;  
    uint64_t unk58_;  
    uint64_t unk60_;  
    uint64_t unk68_;  
    uint64_t unk70_;  
    uint64_t unk78_;  
    uint64_t unk80_;  
    uint64_t unk88_;  
    void* unk90;      
    void* unk98;      
    void* unkA0;      
};

void FUN_1414d7140(HashSlot_141f72cc0* slot, void* key, HashTable_141f72cc0* table, int capacity, int mode);
void* FUN_141f72ec0(Container_141f72cc0* container, void* value);

void* FUN_141f72cc0(State_141f72cc0* state, void* unused, Container_141f72cc0* container)
{
    int capacity = state->unk58();
    HashTable_141f72cc0* table = container->table;
    int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        int doubled = count * 2;
        int adjusted = capacity < doubled ? doubled : capacity;
        HashSlot_141f72cc0 slot;
        FUN_1414d7140(&slot, &DAT_14382a4d0, table, adjusted, 24);
    }
    FUN_141f72ec0(container, state->unk90);
    return FUN_141f72ec0(container, state->unkA0);
}
}   // namespace f4m_141f72cc0

// @f4 0x141f72d40
namespace f4m_141f72d40 {
uint64_t FUN_1414b0240(uint64_t);
uint64_t FUN_1414b01e0(uint64_t, uint64_t);

extern unsigned char DAT_142ea65e0[];
extern unsigned char DAT_142ea65a8[];

bool FUN_141f72d40(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    if (!(value101 != 0)) {
        FUN_1414b01e0(arg3, reinterpret_cast<uintptr_t>(DAT_142ea65a8));
    }
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa0);
    if (!(value411 != 0)) {
        FUN_1414b01e0(arg3, reinterpret_cast<uintptr_t>(DAT_142ea65e0));
    }
    const uint64_t callResult691 = FUN_1414b0240(arg3);
    return static_cast<uint32_t>(callResult691) == 0;
}
}   // namespace f4m_141f72d40

// @f4 0x141f72da0
namespace f4m_141f72da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f72e50(void* mem, void* arg);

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
void* AllocAndConstruct_141f72da0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xb0);
    return mem ? FUN_141f72e50(mem, arg) : 0;
}
}   // namespace f4m_141f72da0

// @f4 0x141f72df0
namespace f4m_141f72df0 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void FUN_14188b200(unsigned __int64, unsigned __int64);
void FUN_14200d320(unsigned __int64, unsigned __int64, Arg2*, unsigned __int64);

void FUN_141f72df0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	FUN_14188b200(apArg2->u0, auiArg3);
	FUN_14200d320(auiArg1, auiArg0, apArg2, auiArg3);
}
}   // namespace f4m_141f72df0

// @f4 0x141f72e50
namespace f4m_141f72e50 {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	Member50_Object k50;
	unsigned __int64 u78;
	char pad80[0x10];
	unsigned __int64 u90;
	char pad98[0x8];
	unsigned __int64 ua0;
};

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	char pad98[0x8];
	unsigned __int64 ua0;
};

extern void* DAT_142dc2218[];
extern void* DAT_142ea64b8[];
void FUN_1418bb5a0();
void FUN_141872490(void*);

Object* FUN_141f72e50(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142dc2218;
	FUN_141872490(&apThis->k50);
	apThis->pVtable = DAT_142ea64b8;
	apThis->u78 = 0;
	apThis->u90 = apArg1->u90;
	unsigned __int64 v0 = apArg1->ua0;
	apThis->u30 = apThis->u30 | 1;
	apThis->ua0 = v0;
	return apThis;
}
}   // namespace f4m_141f72e50

// @f4 0x141f72ec0
namespace f4m_141f72ec0 {
extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

void FUN_141f72ec0(int64_t *argument1,int64_t argument2)



{

  uint64_t *destination1;

  int64_t *destination2;

  

  if (argument2 != 0) {

    argument1 = (int64_t *)*argument1;

    if (*(uint32_t *)(argument1 + 1) == (*(uint32_t *)((int64_t)argument1 + 0xc) & 0x3fffffff)) {

      FUN_1414d7200((uint64_t)(reinterpret_cast<uintptr_t>(DAT_14382a4d0)),(uint64_t)(argument1),(uint64_t)(0x18));

    }

    destination1 = (uint64_t *)(*argument1 + (int64_t)(int)argument1[1] * 0x18);

    if (destination1 != (uint64_t *)0x0) {

      *destination1 = 0;

      destination1[1] = 0;

      *(uint32_t *)(destination1 + 2) = 0;

    }

    destination2 = (int64_t *)(*argument1 + (int64_t)(int)argument1[1] * 0x18);

    *(int *)(argument1 + 1) = (int)argument1[1] + 1;

    *destination2 = argument2;

    *(uint8_t *)((int64_t)destination2 + 0x12) = 0;

  }

  return;

}
}   // namespace f4m_141f72ec0

// @f4 0x141f72f40
namespace f4m_141f72f40 {
struct ThreadAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t size);
};

struct ThreadMemoryRouter
{
    void* temporaryAllocator;
    void* heapAllocator;
    void* debugAllocator;
    void* solverAllocator;
    void* frameAllocator;
    uint64_t allocationState[6];
    ThreadAllocator* activeAllocator;
};

extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

void* FUN_141f72f40(size_t size)
{
    ThreadMemoryRouter* router = static_cast<ThreadMemoryRouter*>(TlsGetValue(DAT_145b02960));
    return router->activeAllocator->Allocate(static_cast<int32_t>(size));
}
}   // namespace f4m_141f72f40

// @f4 0x141f72f70
namespace f4m_141f72f70 {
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
void FUN_141f72f70(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f72f70

// @f4 0x141f72fc0
namespace f4m_141f72fc0 {
void FUN_141f72ca0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRetargetBodyBlend; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRetargetBodyBlend(void* object, uint32_t flags) {
    FUN_141f72ca0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f72fc0
