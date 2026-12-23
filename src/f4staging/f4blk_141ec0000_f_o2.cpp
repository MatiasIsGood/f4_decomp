// src/f4staging/f4blk_141ec0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x141ecf090
namespace f4m_141ecf090 {
// src: PC_PDB_2019 0x141ecf090

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbDelayedModifier : public hkbNode
{
public:
    hkbDelayedModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x2C];
};

hkbDelayedModifier::hkbDelayedModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = 0x48;
    }
}
}   // namespace f4m_141ecf090

// @f4 0x141ecf0d0
namespace f4m_141ecf0d0 {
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

void FUN_141ecf0d0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecf0d0

// @f4 0x141ecf100
namespace f4m_141ecf100 {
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

void FUN_141ecf100(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecf100

// @f4 0x141ecf160
namespace f4m_141ecf160 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef1050(void* self);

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

hkObj* target_141ecf160(hkObj* self, uint32_t flags) {
    FUN_141ef1050(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecf160

// @f4 0x141ecf1c0
namespace f4m_141ecf1c0 {
enum hkbNodeType { HKB_NODE_TYPE_DETECT_CLOSE_TO_GROUND_MODIFIER = 0x5c };

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbEventPayload;

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    T* m_pntr;
};

class hkbEventBase
{
public:
    enum SystemEventIds { EVENT_ID_NULL = -1 };
    hkbEventBase() {}

    int m_id;                               // 0x00
    hkRefPtr<hkbEventPayload> m_payload;    // 0x08
};

class hkbEventProperty : public hkbEventBase
{
public:
    hkbEventProperty() { m_id = EVENT_ID_NULL; }
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody[0x48];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: RTTI
class hkbDetectCloseToGroundModifier : public hkbModifier {
public:
    hkbDetectCloseToGroundModifier();
private:
    hkbEventProperty m_closeToGroundEvent;  // 0x58
    float m_closeToGroundHeight;            // 0x68
    float m_raycastDistanceDown;            // 0x6c
    uint32_t m_collisionFilterInfo;         // 0x70
    short m_boneIndex;                      // 0x74
    short m_animBoneIndex;                  // 0x76
    hkBool m_isCloseToGround;               // 0x78
};

// src: PC_PDB_2019 0x141ecf1c0
hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier()
    : hkbModifier(HKB_NODE_TYPE_DETECT_CLOSE_TO_GROUND_MODIFIER),
      m_closeToGroundHeight(0.5f),
      m_raycastDistanceDown(0.8f),
      m_collisionFilterInfo(3),
      m_boneIndex(-1),
      m_animBoneIndex(-1),
      m_isCloseToGround(false)
{
}
}   // namespace f4m_141ecf1c0

// @f4 0x141ecf220
namespace f4m_141ecf220 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x1f];
    unsigned char m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

struct Object3
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9e2a8[];
void FUN_1416550a0(Object3*, void*, int);
void FUN_1418bb5a0(void*, void*);

void* FUN_141ecf220(Object* apArg1, Object2* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142e9e2a8;
    Object3* sub = (Object3*)&apArg1->m58;
    sub->m0 = 0xffffffff;
    sub->m8 = 0;
    apArg1->m78 = 0;
    FUN_1416550a0(sub, &apArg2->m58, 0x20);
    return apArg1;
}
}   // namespace f4m_141ecf220

// @f4 0x141ecf290
namespace f4m_141ecf290 {
class hkbContext;
class hkbDetectCloseToGroundModifier {
public:
    virtual void activate(class hkbContext const &);
};

void hkbDetectCloseToGroundModifier::activate(class hkbContext const &)
{
    *reinterpret_cast<unsigned char*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x78) = 0;
}
}   // namespace f4m_141ecf290

// @f4 0x141ecf2a0
namespace f4m_141ecf2a0 {
class hkbNode {
public:
    virtual void v0();
};
class hkbEventPayload;

class hkbEvent {
public:
    int32_t m_id;
    uint32_t pad04;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

struct hkbEventProperty {
    int32_t m_id;
    uint32_t pad04;
    hkbEventPayload* m_payload;
};

template <class T>
class hkQueue {
public:
    void enqueue(const T& element);
};

class hkbEventQueue {
public:
    hkQueue<hkbEvent> m_queue;
};

class hkbSymbolIdMap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int32_t getExternal(int32_t internalId) const;
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;

    uint64_t unk00[30];
    hkbSymbolIdMap* m_eventIdMap;
};

class hkbCharacter {
public:
    uint64_t unk00[16];
    hkbBehaviorGraph* m_behaviorGraph;
    uint64_t unk88[6];
    hkbEventQueue* m_eventQueue;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
};

class hkbModifier : public hkbNode {
public:
    virtual void v0();
    virtual void update(const hkbContext& context, float timestep);

    uint64_t unk08[10];
};

class hkbDetectCloseToGroundModifier : public hkbModifier {
public:
    virtual void update(const hkbContext& context, float timestep);

    hkbEventProperty m_closeToGroundEvent;
    float m_closeToGroundHeight;
    float m_raycastDistanceDown;
    uint32_t m_collisionFilterInfo;
    int16_t m_boneIndex;
    int16_t m_animBoneIndex;
    bool m_isCloseToGround;
};

// src: PC_PDB_2019 0x141ecf2a0
void hkbDetectCloseToGroundModifier::update(const hkbContext& context, float timestep) {
    (void)timestep;
    if (m_isCloseToGround && m_closeToGroundEvent.m_id != -1) {
        hkbSymbolIdMap* eventIdMap = context.m_behavior->m_eventIdMap;
        hkbBehaviorGraph* rootBehavior = context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph;
        hkbEventQueue* eventQueue = context.m_eventQueue ? context.m_eventQueue : context.m_character->m_eventQueue;

        hkbNode* sender = rootBehavior->getNodeTemplate(this);
        hkbEvent ev;
        ev.m_id = m_closeToGroundEvent.m_id;
        ev.m_payload = m_closeToGroundEvent.m_payload;
        ev.m_sender = sender;

        if (eventIdMap) {
            ev.m_id = eventIdMap->getExternal(ev.m_id);
        }
        eventQueue->m_queue.enqueue(ev);
    }
}
}   // namespace f4m_141ecf2a0

// @f4 0x141ecf350
namespace f4m_141ecf350 {
struct Resolver_141ecf350
{
    uint8_t unk00[0x10];          
    void* holder;                 
    uint8_t unk18[0x5c];          
    int16_t boneIndexField;       
    int16_t animBoneIndexField;   
};

extern const char DAT_142ddd6d8[];
extern const char DAT_142e4ec68[];
extern uint8_t DAT_142e9e380;
extern uint8_t DAT_142e9e3c0;

void* FUN_1419b65e0(void* holder, const char* name);
void FUN_1414b01e0(void*,const char*);

bool FUN_141ecf350(Resolver_141ecf350* object, void* unused, void* target)
{
    void* holder = object->holder;
    bool hasBone = object->boneIndexField >= 0
        || (holder != 0 && FUN_1419b65e0(holder, DAT_142ddd6d8) != 0);
    bool hasAnimBone = object->animBoneIndexField >= 0
        || (holder != 0 && FUN_1419b65e0(holder, DAT_142e4ec68) != 0);

    if (!hasBone)
    {
        if (!hasAnimBone)
        {
            FUN_1414b01e0(target, (const char*)&DAT_142e9e380);
            return false;
        }
    }
    else
    {
        if (hasAnimBone)
        {
            FUN_1414b01e0(target, (const char*)&DAT_142e9e3c0);
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141ecf350

// @f4 0x141ecf460
namespace f4m_141ecf460 {
class hkaSkeleton;
class hkbGeneratorOutput {
public:
    enum { worldFromModelTrack = 0, poseTrack = 2, invalidTrack = 0x10 };
    // The track headers start on a 16-byte boundary.
    struct __declspec(align(16)) TrackMasterHeader {
        uint32_t numBytes;
        int numTracks;
    };
    // Track field names describe their use.
    struct TrackHeader {
        short capacity, numData, dataOffset, elementSizeBytes;
        float onFraction;
        hkUint8 flags, type;
    };
    struct Tracks {
        TrackMasterHeader masterHeader;
        TrackHeader trackHeaders[1]; // variable length
    };
    Tracks* m_tracks;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkArray<class hkaSkeletonMapper*> m_retargetingSkeletonMappers;
    hkRefPtr<hkaSkeleton> m_animationSkeleton;
};

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface* clone() const;
    virtual void scaleBy(float);
    virtual hkReferencedObject* getRigidBodyOfBone(int) const;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
    virtual hkBool castRay(const hkVector4f&, const hkVector4f&, float&, hkVector4f&);
    virtual hkBool castRay(const hkVector4f&, const hkVector4f&, unsigned, float&, hkVector4f&);
    virtual void getNearbyRigidBodies(const hkVector4f&, float, unsigned, hkArray<hkReferencedObject*>&) const;
    virtual void lock();
    virtual void unlock();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup*, const class hkRootLevelContainer&) const;
    virtual class hkbCharacterController* createCharacterController(const struct hkbCharacterControllerSetup&, const struct hkbCharacterControllerInstanceSetup&) const;
    virtual class hkbRagdollController* createRagdollController(const struct hkbRagdollControllerSetup&, const struct hkbRagdollControllerInstanceSetup&) const;
    virtual hkBool isRigidBodyInWorld(hkReferencedObject*) const;
    virtual hkBool isCollisionEnabled(unsigned, unsigned) const;
    virtual void getGravity(hkVector4f&) const;
    virtual void step(float);
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject*, hkVector4f&) const;
    virtual void setRigidBodyTransformImpl(hkReferencedObject*, const hkQsTransformf&) const;
    virtual void getRigidBodyTransformImpl(hkReferencedObject*, hkQsTransformf&) const;
};

class hkbCharacter : public hkReferencedObject {
public:
    hkbSpatialQueryInterface* getSpatialQueryInterface() const;
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod, m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<class hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<class hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<class hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<class hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<class hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbPhysicsInterface* getPhysicsInterface() const;
    const hkVector4f& getWorldUpWS() const;
};
class hkbGeneratorOutputUtils {
public:
    static bool isBoneWithinRange(const hkbGeneratorOutput&, const hkaSkeleton&, short, short);
};
class hkbLodUtils {
public:
    static void transformLocalBoneToModelBone(int, const hkbGeneratorOutput&, const hkaSkeleton*, hkQsTransformf&);
};

// Base-class member names follow the reflected class members.
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    class hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
    hkBool m_enable;
};
class hkbEventBase {
public:
    int m_id;
    class hkbEventPayload* m_payload;
};
class hkbEventProperty : public hkbEventBase {};
class hkbDetectCloseToGroundModifier : public hkbModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    hkbEventProperty m_closeToGroundEvent;
    float m_closeToGroundHeight, m_raycastDistanceDown;
    unsigned m_collisionFilterInfo;
    short m_boneIndex, m_animBoneIndex;
    hkBool m_isCloseToGround;
};

// src: PC_PDB_2019 0x141ecf460
void hkbDetectCloseToGroundModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbSpatialQueryInterface* __restrict query = context.m_character->getSpatialQueryInterface();
    if (!query || inOut.m_tracks->masterHeader.numTracks <= hkbGeneratorOutput::poseTrack ||
        ((&inOut.m_tracks)[0]->trackHeaders[hkbGeneratorOutput::poseTrack].flags & hkbGeneratorOutput::invalidTrack))
        return;

    const hkaSkeleton* skeleton = context.m_character->m_setup->m_animationSkeleton;
    if (!hkbGeneratorOutputUtils::isBoneWithinRange(inOut, *skeleton, m_animBoneIndex, 0))
        return;

    float hitFraction = 3.40282e38f;
    hkVector4f fromWS;
    if (m_boneIndex != -1) {
        hkbRagdollInterface* ragdoll = context.m_character ? context.m_character->m_ragdollInterface.val() : 0;
        hkbPhysicsInterface* __restrict physics = context.getPhysicsInterface();
        if (!ragdoll || !ragdoll->getRigidBodyOfBone(m_boneIndex) || !physics) {
            m_isCloseToGround = false;
            return;
        }
        hkQsTransformf transform;
        hkReferencedObject* body = ragdoll->getRigidBodyOfBone(m_boneIndex);
        physics->getRigidBodyTransformImpl(body, transform);
        fromWS = transform.getTranslation();
    } else {
        hkQsTransformf boneMS;
        hkbLodUtils::transformLocalBoneToModelBone(m_animBoneIndex, inOut, skeleton, boneMS);
        const hkQsTransformf* worldFromModel = reinterpret_cast<const hkQsTransformf*>(
            hkAddByteOffsetConst(inOut.m_tracks, inOut.m_tracks->trackHeaders[hkbGeneratorOutput::worldFromModelTrack].dataOffset));
        fromWS.setTransformedPos(*worldFromModel, boneMS.getTranslation());
    }
    hkVector4f toWS = fromWS;
    float distance = -m_raycastDistanceDown;
    const hkVector4f& up = context.getWorldUpWS();
    toWS.m_quad = _mm_add_ps(_mm_mul_ps(up.m_quad, _mm_set1_ps(distance)), toWS.m_quad);
    hkVector4f surfaceNormalWS;
    query->lock();
    bool hit = query->castRay(fromWS, toWS, m_collisionFilterInfo, hitFraction, surfaceNormalWS);
    query->unlock();
    m_isCloseToGround = false;
    if (hit && !(hitFraction * m_raycastDistanceDown >= m_closeToGroundHeight))
        m_isCloseToGround = true;
}
}   // namespace f4m_141ecf460

// @f4 0x141ecf660
namespace f4m_141ecf660 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_FUN_1418bb890
{
public:
    hkbNode_FUN_1418bb890(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

// src: RTTI.
class hkbModifier : public hkbNode_FUN_1418bb890
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) throw() : hkbNode_FUN_1418bb890(flag) {}
    virtual void Update();
protected:
    unsigned char modifierData[0x58 - 0x50];
};

// src: RTTI.
class hkbDetectCloseToGroundModifier : public hkbModifier
{
public:
    hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char fields[0x80 - 0x58];
};

// src: PC_PDB_2019 0x141ecf660
hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag flag) throw()
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0x5c;
}
}   // namespace f4m_141ecf660

// @f4 0x141ecf690
namespace f4m_141ecf690 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};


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

void FUN_141ecf690(Object* apArg1)
{
    if (apArg1->m60 != 0)
    {
        HkRemoveReference(apArg1->m60);
    }
    apArg1->m60 = 0;
    FUN_14171ccb0(apArg1);
}
}   // namespace f4m_141ecf690

// @f4 0x141ecf6f0
namespace f4m_141ecf6f0 {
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

void FUN_141ecf6f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecf6f0

// @f4 0x141ecf720
namespace f4m_141ecf720 {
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

void FUN_141ecf720(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecf720

// @f4 0x141ecfa20
namespace f4m_141ecfa20 {
extern float DAT_143863e80;     // HK_INTERVAL_UNINITALIZED

class hkbContext;

class hkbGenerator_Base
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad08[0xc0 - 0x8];
};

// src: RTTI
class hkbDockingGenerator : public hkbGenerator_Base
{
public:
    virtual void activate(const hkbContext& context);

    int m_intervalStart;                // 0xc0
    int m_intervalEnd;                  // 0xc4
    float m_localTime;                  // 0xc8
    float m_previousLocalTime;          // 0xcc
    float m_intervalStartLocalTime;     // 0xd0
    float m_intervalEndLocalTime;       // 0xd4
};

// src: PC_PDB_2019 0x141ecfa20
void hkbDockingGenerator::activate(const hkbContext& context)
{
    m_localTime = 0.0f;
    m_previousLocalTime = 0.0f;
    m_intervalStartLocalTime = DAT_143863e80;
    m_intervalEndLocalTime = DAT_143863e80;
}
}   // namespace f4m_141ecfa20

// @f4 0x141ecfac0
namespace f4m_141ecfac0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_141ecfac0()
{
    return 1;
}
}   // namespace f4m_141ecfac0

// @f4 0x141ecfad0
namespace f4m_141ecfad0 {
extern "C" {
extern void* DAT_14382a4d0;
void __fastcall FUN_1414d7140(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141ecfad0 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141ecfad0() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141ecfad0(ChildInfo_141ecfad0* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141ecfad0();
    }
}

struct ChildInfoArray_141ecfad0 {
    ChildInfo_141ecfad0* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            FUN_1414d7140(&res, &DAT_14382a4d0, this, newCap, (int)sizeof(ChildInfo_141ecfad0));
        }
        construct_141ecfad0(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141ecfad0 {
    ChildInfoArray_141ecfad0* m_childInfos;
};

struct Node_141ecfad0 {
    uint8_t pad00[0xb8];
    void* m_child;

    void getChildren(int flags, ChildrenInfo_141ecfad0& childrenInfo);
};

// Populates the child info list with the node's single child generator.
// src: PC_PDB_2019 0x141ecfad0
void Node_141ecfad0::getChildren(int flags, ChildrenInfo_141ecfad0& childrenInfo) {
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace f4m_141ecfad0

// @f4 0x141ecfbc0
namespace f4m_141ecfbc0 {
extern float DAT_142c4b194;
extern const char DAT_142e9e518[];
extern const char DAT_142e9e548[];
extern const char DAT_142e9e578[];

struct GeneratorData_141ecfbc0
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    float position[3];          
    float unk9c;
    float rotation[4];          
    uint64_t unkB0;
    void* childGenerator;       
};

void FUN_1414b01e0(void* context, const char* message);
int FUN_14169ba60(float* rotation, float tolerance);

bool FUN_141ecfbc0(GeneratorData_141ecfbc0* data, void* unused, void* context)
{
    __m128 position = _mm_load_ps(data->position);
    if ((_mm_movemask_ps(_mm_cmpord_ps(position, position)) & 7) != 7) {
        FUN_1414b01e0(context, DAT_142e9e518);
        return false;
    }

    if (!FUN_14169ba60(data->rotation, DAT_142c4b194)) {
        FUN_1414b01e0(context, DAT_142e9e548);
        return false;
    }

    if (data->childGenerator == 0) {
        FUN_1414b01e0(context, DAT_142e9e578);
        return false;
    }

    return true;
}
}   // namespace f4m_141ecfbc0

// @f4 0x141ecfc70
namespace f4m_141ecfc70 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ecf900(uint64_t, uint64_t);

void FUN_141ecfc70(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  FUN_141ecf900((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecfc70
