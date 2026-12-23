// src/f4staging/f4blk_1410d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1410d0650
namespace f4m_1410d0650 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_1410cc620(void*, unsigned __int64);

void FUN_1410d0650(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_1410cc620(&apThis->k10, auiArg1);
}
}   // namespace f4m_1410d0650

// @f4 0x1410d0690
namespace f4m_1410d0690 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_1410cc760(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +0x10, both set from one source by FUN_1410d0690.
struct PointerAndMember_1410d0690
{
	NiPointer<NiRefObject> m_pointer;  // 00
	void*                  m_unk08;    // 08
	Member08               m_member;   // 10

	void FUN_1410d0690(void* a_source);
};

void PointerAndMember_1410d0690::FUN_1410d0690(void* a_source)
{
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	FUN_1410cc760(&m_member, a_source);
}
}   // namespace f4m_1410d0690

// @f4 0x1410d0710
namespace f4m_1410d0710 {
// src: reasoned names for the portions of the object layouts used here.
template <unsigned Size>
struct UnmappedRegion {
    UnmappedRegion<Size / 2> first;
    UnmappedRegion<Size - Size / 2> second;
};

template <>
struct UnmappedRegion<1> {
    unsigned char storage;
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 result;
        result.z = z - other.z;
        result.y = y - other.y;
        result.x = x - other.x;
        return result;
    }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float GetZAngleFromVector() const;
};

struct CombatHeadingDirection {
    NiPoint3 kDirection;
    float fUnused0c;
};

class Actor;

struct ActorVirtuals {
    UnmappedRegion<0x638> precedingVirtuals;
    float (*GetHeading)(Actor* actor);
    UnmappedRegion<0x188> interveningVirtuals;
    void (*ExitFurniture)(Actor* actor);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    ActorVirtuals* virtuals;
    UnmappedRegion<0x18> formData;
    BSHandleRefObject handleRef;
    UnmappedRegion<0xa0> referenceData;
    NiPoint3 position;

    float GetHeading() { return virtuals->GetHeading(this); }
    float GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction);
    void ExitFurniture() { virtuals->ExitFurniture(this); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}

    void Release() const {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(uint32_t handle) : value(handle) {}
    operator bool() const { return value != 0; }
    uint32_t NativeHandle() const { return value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;
extern const NiPoint3 DAT_145c08da0;
extern float DAT_145ac7a08;
extern const float DAT_145ad8af8;
extern SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold;
extern SettingT<GameSettingCollection> fCombatUseTurretUpdateTime;

template <class T>
struct CombatHandlePtrProxy {
    T* actor;
    BSPointerHandle<T> handle;

    CombatHandlePtrProxy(T* actor, BSPointerHandle<T> handle)
        : actor(actor), handle((actor ? DAT_1438cce04 : handle).NativeHandle()) {}
};

template <class T>
class CombatHandlePtr {
public:
    T* Resolve(const CombatHandlePtrProxy<T>& reference) {
        T* selectedActor = reference.actor;
        if (reference.handle) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(reference.handle, resolvedActor);
            selectedActor = resolvedActor.get();
        }
        actor = selectedActor;
        return selectedActor;
    }

    T* getResolvedActor() const { return resolvedActor.get(); }

    NiPointer<T> resolvedActor;
    T* volatile actor;
};

class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& location) const;
};

class CombatInventory {
public:
    UnmappedRegion<0x98> inventoryData;
    uint32_t itemCount;
};

class CombatController {
public:
    UnmappedRegion<0x40> controllerData;
    CombatInventory* inventory;
    CombatState* state;
    UnmappedRegion<0x18> targetingData;
    BSPointerHandle<Actor> attackerHandle;
    UnmappedRegion<0x10c> behaviorData;
    Actor* attacker;

    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtrProxy<Actor>(attacker, attackerHandle);
    }

};

class CombatBehaviorController {
public:
    UnmappedRegion<0x68> behaviorData;
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    UnmappedRegion<0x158> threadData;
    CombatBehaviorController* controller;

    CombatController* GetCombatController() const { return controller->combatController; }
    CombatState* GetCombatState() const { return GetCombatController()->state; }
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct ActionInput {
    struct Data {
        float value;

        explicit Data(float value) : value(value) {}
    };
};

class CombatAnimation {
public:
    enum ANIM {
        ANIM_EXIT_TURRET = 0x23
    };

    static bool Execute(Actor* actor, ANIM animation, ActionInput::Data data);
};

float GetAngleDelta(float angle, float heading);

inline float Actor::GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction) {
    direction.kDirection = target - position;
    return GetAngleDelta(direction.kDirection.GetZAngleFromVector(), GetHeading());
}

inline float AbsoluteAngle(float angle) {
    return angle < 0.0f ? -angle : angle;
}

class AITimer {
public:
    bool IsFinished() const { return DAT_145ac7a08 - startTime >= duration; }

    void Start(float interval) {
        startTime = DAT_145ac7a08;
        duration = interval;
    }

private:
    float startTime;
    float duration;
};

class CombatBehaviorAction {};

class CombatBehaviorUseTurret : public CombatBehaviorAction {
public:
    void Update();

private:
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x1410d0710
void CombatBehaviorUseTurret::Update() {
    if (!UpdateTimer.IsFinished()) {
        return;
    }

    const CombatHandlePtrProxy<Actor> attackerReference = DAT_146a8c8f0->GetCombatController()->GetAttacker();
    CombatHandlePtr<Actor> spattacker;
    Actor* attacker = spattacker.Resolve(attackerReference);
    Actor* ownedAttacker = spattacker.getResolvedActor();
    NiPoint3 targetLastSuspectedLocation = DAT_145c08da0;
    CombatHeadingDirection direction;

    if (!DAT_146a8c8f0->GetCombatState()->GetTargetLastSuspectedLocation(targetLastSuspectedLocation) ||
        AbsoluteAngle(attacker->GetHeadingAngleTo(targetLastSuspectedLocation, direction)) >
            fCombatUseTurretTargetAngleThreshold.uValue.f * DAT_145ad8af8 ||
        DAT_146a8c8f0->GetCombatController()->inventory->itemCount > 0) {
        if (!CombatAnimation::Execute(attacker, CombatAnimation::ANIM_EXIT_TURRET, ActionInput::Data(0.0f))) {
            attacker->ExitFurniture();
        }
        DAT_146a8c8f0->Ascend();
    }

    UpdateTimer.Start(fCombatUseTurretUpdateTime.uValue.f);
    if (ownedAttacker) {
        ownedAttacker->handleRef.DecRefCount();
    }
}
}   // namespace f4m_1410d0710

// @f4 0x1410d0970
namespace f4m_1410d0970 {
struct TESObjectREFR
{
    const NiPoint3& GetPosition() const
    {
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(this) + 0xD0);
    }
};

struct CombatTargetKey
{
    uint32_t unk00;
    uint32_t unk04;
};

extern long DAT_145c08e70;
extern NiPoint3 DAT_145c08da0;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject;

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

struct SearchArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

// src: RTTI
class CombatAcquireSearchDebugData : public CombatObject
{
public:
    CombatAcquireSearchDebugData(const TESObjectREFR* searcher, const TESObjectREFR* target, const CombatTargetKey& key);

    SearchArray searches;
    NiPoint3 searcherPosition;
    NiPoint3 targetPosition;
    CombatTargetKey targetKey;
};

CombatAcquireSearchDebugData::CombatAcquireSearchDebugData(const TESObjectREFR* searcher, const TESObjectREFR* target, const CombatTargetKey& key)
{
    searches.Construct();
    searcherPosition = searcher ? searcher->GetPosition() : DAT_145c08da0;
    targetPosition = target ? target->GetPosition() : DAT_145c08da0;
    targetKey = key;
}
}   // namespace f4m_1410d0970

// @f4 0x1410d0a40
namespace f4m_1410d0a40 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142d66910[];
void FUN_1410d5e10(void* apThis);
void FUN_14108a530(Object* apThis);

void FUN_1410d0a40(Object* apThis)
{
	apThis->pVtable = DAT_142d66910;
	FUN_1410d5e10(&apThis->k10);
	FUN_14108a530(apThis);
}
}   // namespace f4m_1410d0a40

// @f4 0x1410d0a70
namespace f4m_1410d0a70 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fMin;
    float fMax;
};

// src: PC_PDB_2019 (CombatAcquireObject)
class CombatAcquireObject
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (CombatAcquireSearchDebugData)
class CombatAcquireSearchDebugData : public CombatObjectSaved
{
public:
    // src: PC_PDB_2019 (CombatAcquireSearchDebugData::ObjectData)
    struct ObjectData
    {
        enum RESULT
        {
        };

        CombatAcquireObject Object;         // 00 src: reasoned name
        CombatAcquireObject BestObject;     // 30 src: reasoned name
        float fScore;                       // 60 src: reasoned name
        RESULT eResult;                     // 64 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTArray<ObjectData> ObjectDataArray;   // 10
    NiPoint3 AttackerLocation;              // 28
    NiPoint3 TargetLocation;                // 34
    CombatRange AcquireRange;               // 40
};

// src: PC_PDB_2019 0x1410d0a70
void CombatAcquireSearchDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectSaved::SaveGame(apSaveGameBuffer);
    const BSTArray<ObjectData>* objects = &ObjectDataArray;
    const uint32_t count = objects ? ObjectDataArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const ObjectData& data = (*objects)[i];
        data.Object.SaveGame(apSaveGameBuffer);
        data.BestObject.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
    apSaveGameBuffer->Write(AttackerLocation);
    apSaveGameBuffer->Write(TargetLocation);
    AcquireRange.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1410d0a70

// @f4 0x1410d0c10
namespace f4m_1410d0c10 {
struct Buffer{unsigned FUN_140d06dc0();void FUN_140009f10(unsigned*);void FUN_140d06e20(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void FUN_1402f7cf0(Buffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void FUN_1410d9180(unsigned);};struct Range{float min,max;void FUN_1408aaae0(Buffer*);};
struct Object{void* vtable;unsigned long long unk08;Array entries;Vec attacker,target;Range range;void FUN_14108b4c0(Buffer*);void FUN_1410d0c10(Buffer*);};
// src: PC_PDB_2019 0x1410d0c10
void Object::FUN_1410d0c10(Buffer* buffer){FUN_14108b4c0(buffer);unsigned count=buffer->FUN_140d06dc0();entries.FUN_1410d9180(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];buffer->FUN_140009f10(&data.first.handle);unsigned h=data.first.handle;data.first.instance.FUN_1402f7cf0(buffer,&h);buffer->FUN_140d06e20(&data.first.field18,4,4);buffer->FUN_140d06e20(&data.first.position,12,4);buffer->FUN_140d06e20(&data.first.radius,4,4);buffer->FUN_140009f10(&data.second.handle);h=data.second.handle;data.second.instance.FUN_1402f7cf0(buffer,&h);buffer->FUN_140d06e20(&data.second.field18,4,4);buffer->FUN_140d06e20(&data.second.position,12,4);buffer->FUN_140d06e20(&data.second.radius,4,4);buffer->FUN_140d06e20(&data.field60,4,4);buffer->FUN_140d06e20(&data.field64,4,4);++i;}while(--remaining);}buffer->FUN_140d06e20(&attacker,12,4);buffer->FUN_140d06e20(&target,12,4);range.FUN_1408aaae0(buffer);}
}   // namespace f4m_1410d0c10

// @f4 0x1410d0dc0
namespace f4m_1410d0dc0 {
extern uint32_t DAT_145ad8b74, DAT_145ad8b70;
extern const char DAT_142d66938[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t FUN_1410d0dc0() {
    if (!(DAT_145ad8b74 & 1)) {
        DAT_145ad8b74 |= 1;
        return DAT_145ad8b70 = FUN_14108a550(DAT_142d66938);
    }
    return DAT_145ad8b70;
}
}   // namespace f4m_1410d0dc0

// @f4 0x1410d0e40
namespace f4m_1410d0e40 {
struct Node_1410d0e40
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410d0e40* a_node, Node_1410d0e40* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410d0e40
{
    Node_1410d0e40* node;
};

uint32_t FUN_1410d0e40(NodeRef_1410d0e40* a_this, Node_1410d0e40* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410d0e40

// @f4 0x1410d0eb0
namespace f4m_1410d0eb0 {
struct Node_1410d0eb0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410d0eb0* a_node, Node_1410d0eb0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410d0eb0
{
    Node_1410d0eb0* node;
};

uint32_t FUN_1410d0eb0(NodeRef_1410d0eb0* a_this, Node_1410d0eb0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410d0eb0

// @f4 0x1410d0f20
namespace f4m_1410d0f20 {
struct Node_1410d0f20 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1410d0f20)(Node_1410d0f20*, Node_1410d0f20*);
extern PredFn_1410d0f20** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_1410d0f20(Node_1410d0f20** a, Node_1410d0f20* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1410d0f20* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410d0f20

// @f4 0x1410d0f90
namespace f4m_1410d0f90 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1410d0f90(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1410d0f90

// @f4 0x1410d0fc0
namespace f4m_1410d0fc0 {
void FUN_1400115b0(void* object);

// Releases the object held by the handle and reports success.
uint32_t FUN_1410d0fc0(void** handle)
{
    FUN_1400115b0(*handle);
    return 1;
}
}   // namespace f4m_1410d0fc0
