// src/f4staging/f4blk_1407d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1407d8500
namespace f4m_1407d8500 {
// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventHandlerInput;
struct hknpEvent;

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};

// src: PC_PDB_2019 0x141d7f7c0
struct hknpBodyId {
    hknpBodyId();

    unsigned int index; // src: reasoned name for the body identifier
};

// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};

hknpWorld* FUN_141d7f860(const bhkNPCollisionObject* collisionObject);
hknpWorld* FUN_141d7f880(bhkNPCollisionObject* collisionObject);

// src: reasoned intrusive reference count from the water update smart pointers
struct BSIntrusiveRefCounted {
protected:
    unsigned int refCount;
};

// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkPlaceableWater : public BGSWaterUpdateI {
public:
    bhkPlaceableWater(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && FUN_141d7f860(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        FUN_141d7f880(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkPlaceableWater");
    }
}
}   // namespace f4m_1407d8500

// @f4 0x1407d85b0
namespace f4m_1407d85b0 {
namespace BGSWaterCollisionManager
{
class bhkPlaceableWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void FUN_1407d7ac0();
void FUN_1407d78d0(void* self);
void* FUN_141d7f860(void* p);
int* FUN_141d7f7c0(void* p, int* out);
void* FUN_141d7f880(void* p);
void* FUN_1414c1bb0(void* z, int zero, int index);
void* FUN_1407d9e10(void* set, bool* found, void* key, WaterCallback cb);

void FUN_1407d85b0(BGSWaterCollisionManager::bhkPlaceableWater* self)
{
    self->BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater();
    if (self->unk40 != 0)
    {
        if (FUN_141d7f860(self->unk40) != 0)
        {
            WaterCallback cb = { &FUN_1407d7ac0, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            FUN_1407d9e10(
                FUN_1414c1bb0(FUN_141d7f880(p), 0, *FUN_141d7f7c0(p, &out48)),
                &out40, self, cb);
        }
    }
    FUN_1407d78d0(self);
}
}   // namespace f4m_1407d85b0

// @f4 0x1407d8660
namespace f4m_1407d8660 {
// Returns the node that owns the water plane.  src: traced callee
extern "C" void* FUN_141d7f660(void* pObject);

// The component mask for the water plane's third lane.  src: data in the
// executable (0, 0, -1, 0)
extern "C" __declspec(align(16)) const float DAT_142d025c0[4];

// The placeable water object.  src: RTTI
// (BGSWaterCollisionManager::bhkPlaceableWater)
struct bhkPlaceableWater {
    uint8_t m_pad00[0x40];
    void* m_pField40;   // +0x40
};

// Returns the masked plane vector with its third lane broadcast.
// src: RTTI (bhkPlaceableWater, virtual function slot 1)
//
// `_mm_load_ps` on the aligned mask forces the mask into xmm0 first and leaves
// the plane vector as the `andps` memory operand, which is the game's order.
__m128 FUN_1407d8660(bhkPlaceableWater* self)
{
    void* pNode = FUN_141d7f660(self->m_pField40);

    __m128 kMask = _mm_load_ps(DAT_142d025c0);
    __m128 kValue = _mm_and_ps(kMask, *(const __m128*)((char*)pNode + 0x30));

    __m128 kPairs = _mm_or_ps(kValue, _mm_shuffle_ps(kValue, kValue, 0x4e));
    return _mm_or_ps(kPairs, _mm_shuffle_ps(kPairs, kPairs, 0xb1));
}
}   // namespace f4m_1407d8660

// @f4 0x1407d86a0
namespace f4m_1407d86a0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407d86a0() {}
}   // namespace f4m_1407d86a0

// @f4 0x1407d86b0
namespace f4m_1407d86b0 {
// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventHandlerInput;
struct hknpEvent;

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};

// src: PC_PDB_2019 0x141d7f7c0
struct hknpBodyId {
    hknpBodyId();

    unsigned int index; // src: reasoned name for the body identifier
};

// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};

hknpWorld* FUN_141d7f860(const bhkNPCollisionObject* collisionObject);
hknpWorld* FUN_141d7f880(bhkNPCollisionObject* collisionObject);

// src: reasoned intrusive reference count from the water update smart pointers
struct BSIntrusiveRefCounted {
protected:
    unsigned int refCount;
};

// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkWaterfall : public BGSWaterUpdateI {
public:
    bhkWaterfall(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkWaterfall::bhkWaterfall(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && FUN_141d7f860(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        FUN_141d7f880(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkWaterfall");
    }
}
}   // namespace f4m_1407d86b0

// @f4 0x1407d8810
namespace f4m_1407d8810 {
// Clears the vector result and returns zero.
float FUN_1407d8810()
{
    return 0.0f;
}
}   // namespace f4m_1407d8810

// @f4 0x1407d8820
namespace f4m_1407d8820 {
class ActionArray;
struct hknpBodyId {
    uint32_t value;
};

// Reference-counted handle target; its vtable and count live in the subobject at +0x20.
class RefCountBase {
public:
    virtual void Release();
    virtual void DeleteThis();
    uint32_t refCount;  // +8
};

class TESObjectREFR {
public:
    void* vtable;              // +0
    uint64_t unk08;            // +8
    uint64_t unk10;            // +0x10
    uint64_t unk18;            // +0x18
    RefCountBase handleRef;    // +0x20
};

struct SmartPtr {
    TESObjectREFR* object;
};

class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI {
    public:
        virtual ~BGSWaterUpdateI();
        virtual void Update(float afDeltaTime) = 0;
        uint64_t unk08;
    };

    class bhkWaterfall : public BGSWaterUpdateI {
    public:
        virtual void Update(float afDeltaTime);  // src: PC_PDB_2019 0x1407d8820

        struct WaterBodyList {
            uint32_t capacityAndFlags;  // +0
            union {
                hknpBodyId inlineBody;
                hknpBodyId* bodyIds;
            };  // +8
            uint32_t bodyCount;  // +0x10
        };

        struct WaterUpdate {
            WaterBodyList bodies;  // +0
            uint32_t objectHandle; // +0x18
        };

        WaterUpdate** updates;      // +0x10
        uint64_t unk18;             // +0x18
        uint32_t updateCount;       // +0x20
        uint32_t unk24;             // +0x24
        uint64_t unk28;             // +0x28
        uint64_t unk30;             // +0x30
        const ActionArray* current; // +0x38
    };
};

extern "C" void FUN_14000ac90(const uint32_t* handle, SmartPtr* out);
extern "C" void FUN_1407d9070(float delta, TESObjectREFR* target, hknpBodyId bodyId, const ActionArray& current);

void BGSWaterCollisionManager::bhkWaterfall::Update(float afDeltaTime) {
    uint32_t iSize = updateCount;
    if (iSize != 0) {
        int64_t remaining = iSize;
        uint64_t byteOffset = 0;
        do {
            WaterUpdate* update = *(WaterUpdate**)((char*)updates + byteOffset);
            const ActionArray* current = this->current;
            if (current != nullptr) {
                SmartPtr smart;
                smart.object = nullptr;
                FUN_14000ac90(&update->objectHandle, &smart);
                SmartPtr held = smart;
                if (held.object != nullptr) {
                    for (uint32_t bodyIndex = 0; bodyIndex < update->bodies.bodyCount; ++bodyIndex) {
                        const hknpBodyId* ids = (update->bodies.capacityAndFlags & 0x80000000u) != 0
                                                    ? &update->bodies.inlineBody
                                                    : update->bodies.bodyIds;
                        FUN_1407d9070(afDeltaTime, held.object, ids[bodyIndex], *current);
                    }

                    RefCountBase* ref = &held.object->handleRef;
                    if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3ff) == 0) {
                        ref->DeleteThis();
                    }
                }
            }
            byteOffset += 8;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1407d8820

// @f4 0x1407d8930
namespace f4m_1407d8930 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407d8930() {}
}   // namespace f4m_1407d8930

// @f4 0x1407d8940
namespace f4m_1407d8940 {
// Returns false.
bool FUN_1407d8940() { return false; }
}   // namespace f4m_1407d8940

// @f4 0x1407d8d80
namespace f4m_1407d8d80 {
namespace BGSWaterCollisionManager
{
class AutoWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void FUN_1407d7ac0();
void FUN_1407d78d0(void* self);
void* FUN_141d7f860(void* p);
int* FUN_141d7f7c0(void* p, int* out);
void* FUN_141d7f880(void* p);
void* FUN_1414c1bb0(void* z, int zero, int index);
void* FUN_1407d9df0(void* set, bool* found, void* key, WaterCallback cb);

void FUN_1407d8d80(BGSWaterCollisionManager::AutoWater* self)
{
    self->BGSWaterCollisionManager::AutoWater::AutoWater();
    if (self->unk40 != 0)
    {
        if (FUN_141d7f860(self->unk40) != 0)
        {
            WaterCallback cb = { &FUN_1407d7ac0, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            FUN_1407d9df0(
                FUN_1414c1bb0(FUN_141d7f880(p), 0, *FUN_141d7f7c0(p, &out48)),
                &out40, self, cb);
        }
    }
    FUN_1407d78d0(self);
}
}   // namespace f4m_1407d8d80

// @f4 0x1407d8e30
namespace f4m_1407d8e30 {
extern __declspec(align(16)) const float DAT_142d025c0[4];

struct MaskedState_1407d8e30 {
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
    __m128 mask;
};

__m128 FUN_1407d8e30(const MaskedState_1407d8e30* state)
{
    const __m128 constant = _mm_load_ps(DAT_142d025c0);
    __m128 result = _mm_and_ps(constant, state->mask);
    __m128 shifted = _mm_shuffle_ps(result, result, 0x4e);
    result = _mm_or_ps(shifted, result);
    shifted = _mm_shuffle_ps(result, result, 0xb1);
    result = _mm_or_ps(shifted, result);
    return result;
}
}   // namespace f4m_1407d8e30

// @f4 0x1407d8e60
namespace f4m_1407d8e60 {
// src: reasoned name
struct Object {
    char unknown000[0xc];
    uint8_t flags;
    char unknown00d[0x33];
    void* data;

    bool FUN_1407d8e60() const;
};

// True when flag 1 is clear and there is data.
bool Object::FUN_1407d8e60() const
{
    return !(flags & 1) && data != 0;
}
}   // namespace f4m_1407d8e60
