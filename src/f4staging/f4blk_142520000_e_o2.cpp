// src/f4staging/f4blk_142520000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14252e0a0
namespace f4m_14252e0a0 {
struct HashMap_14252e0a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14252ce00(HashMap_14252e0a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14252de00(HashMap_14252e0a0* map);

void FUN_14252e0a0(HashMap_14252e0a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14252ce00(map, map->entries, keyHash, key, value, &result))
        FUN_14252de00(map);
}
}   // namespace f4m_14252e0a0

// @f4 0x14252e1a0
namespace f4m_14252e1a0 {
struct Object;

struct Member40_Object
{
	char data[0x38];
};

struct Membera8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	void** pVtable20;
	void** pVtable28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	Member40_Object k40;
	unsigned int u78;
	char pad7c[0x2c];
	Membera8_Object ka8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned int uc0;
};

extern void* DAT_143032348[];
extern void* DAT_1430323c8[];
extern void* DAT_143032408[];
extern void* DAT_143032430[];
void FUN_1424fee40();
void FUN_14256a6c0(void*);
void FUN_141b10d00(void*);

Object* FUN_14252e1a0(Object* apThis)
{
	FUN_1424fee40();
	apThis->pVtable = DAT_143032348;
	apThis->pVtable18 = DAT_1430323c8;
	apThis->pVtable20 = DAT_143032408;
	apThis->u30 = 0;
	apThis->pVtable28 = DAT_143032430;
	apThis->u38 = 0;
	FUN_14256a6c0(&apThis->k40);
	apThis->u78 = 0x80000000;
	FUN_141b10d00(&apThis->ka8);
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	return apThis;
}
}   // namespace f4m_14252e1a0

// @f4 0x14252e350
namespace f4m_14252e350 {
extern int DAT_1465949a0;
extern unsigned char DAT_146594998[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03030();

void* FUN_14252e350()
{
    if ((DAT_1465949a0 & 1) == 0)
    {
        DAT_1465949a0 = DAT_1465949a0 | 1;
        FUN_141b41d40(DAT_146594998, "Static Avoider");
        FUN_142936bcc(FUN_142c03030);
    }
    return DAT_146594998;
}
}   // namespace f4m_14252e350

// @f4 0x14252e3b0
namespace f4m_14252e3b0 {
extern int DAT_1465949a0;
extern unsigned char DAT_146594998[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03030();

void* FUN_14252e3b0()
{
    if ((DAT_1465949a0 & 1) == 0)
    {
        DAT_1465949a0 = DAT_1465949a0 | 1;
        FUN_141b41d40(DAT_146594998, "Static Avoider");
        FUN_142936bcc(FUN_142c03030);
    }
    return DAT_146594998;
}
}   // namespace f4m_14252e3b0

// @f4 0x14252e410
namespace f4m_14252e410 {
unsigned char FUN_14252e410()
{
    return 18;
}
}   // namespace f4m_14252e410

// @f4 0x14252e420
namespace f4m_14252e420 {
// Returns a small constant tag.
unsigned char FUN_14252e420()
{
    return 0x12;
}
}   // namespace f4m_14252e420

// @f4 0x14252e430
namespace f4m_14252e430 {
class MovementPathManagerAgentStaticAvoider;

struct Source_14252e430 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x30.
void FUN_14252e430(MovementPathManagerAgentStaticAvoider* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x30) = (*reinterpret_cast<Source_14252e430**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_14252e430

// @f4 0x14252e460
namespace f4m_14252e460 {
class FUN_14252e460_Interface
{
public:
    virtual void Unk00();
    virtual void Run(); // 0x08
};

// Reasoned: forwards to the interface member at 0x28.
struct FUN_14252e460_Owner
{
    void FUN_14252e460();

    uint8_t           unk00[0x28];
    FUN_14252e460_Interface part; // 0x28
};

void FUN_14252e460_Owner::FUN_14252e460()
{
    part.Run();
}
}   // namespace f4m_14252e460

// @f4 0x14252e480
namespace f4m_14252e480 {
class MovementPathManagerAgentStaticAvoider;

extern const void* DAT_146594990;  // an interface id
extern const void* DAT_146594988;  // an interface id

struct Registry_14252e480 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Keeps the
// registry at +0x38 and asks it for its two interfaces, stored at +0x20 and +0x28.
void FUN_14252e480(MovementPathManagerAgentStaticAvoider* object, Registry_14252e480* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14252e480**>(bytes + 0x38) = registry;
    registry->Find(&DAT_146594990, bytes + 0x20);
    (*reinterpret_cast<Registry_14252e480**>(bytes + 0x38))->Find(&DAT_146594988, bytes + 0x28);
}
}   // namespace f4m_14252e480

// @f4 0x14252e4d0
namespace f4m_14252e4d0 {
class MovementPathManagerAgentStaticAvoider;

extern const void* DAT_146594990;  // an interface id
extern const void* DAT_146594988;  // an interface id

struct Registry_14252e4d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Withdraws
// its two interfaces from the registry kept at +0x38 and forgets the registry.
void FUN_14252e4d0(MovementPathManagerAgentStaticAvoider* object)
{
    Registry_14252e4d0*& registry = *reinterpret_cast<Registry_14252e4d0**>(reinterpret_cast<char*>(object) + 0x38);
    if (registry) {
        registry->Remove(&DAT_146594990);
        registry->Remove(&DAT_146594988);
        registry = 0;
    }
}
}   // namespace f4m_14252e4d0

// @f4 0x14252e520
namespace f4m_14252e520 {
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Acquire(T *p) { _InterlockedIncrement(&p->uiRefCount); }
  template <class T> static void Release(T *p) {
    if (_InterlockedDecrement(&p->uiRefCount) == 0)
      delete p;
  }
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) {
    T *pNew = aRhs.pObject;
    T *pOld = pObject;
    if (pNew != pOld) {
      if (pNew)
        RefCount::Acquire(pNew);
      pObject = pNew;
      if (pOld)
        RefCount::Release(pOld);
    }
    return *this;
  }
  T *pObject;
};

class IMovementParameters {
public:
  virtual ~IMovementParameters();
  virtual float GetDefaultSpeed() const;
  virtual float GetAcceleration() const;
  virtual float GetDeceleration() const;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long uiRefCount;
  char requestData[0x100 - 0xc];
  IMovementParameters *pMovementParameters;
};
class BSPathingSolution;

namespace Movement {
struct MaxSpeeds {
  MaxSpeeds() {
    for (int i = 0; i < 7; ++i)
      for (int j = 0; j < 4; ++j)
        speeds[i][j] = 0.0f;
  }
  float speeds[7][4];
};
}
namespace MovementUtils {
float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
bool EstimateTransitionDistance(float afCurrentSpeed, float afTargetSpeed, float afAcceleration,
                                float afDeceleration, float &arOutDistance, float &arOutTime);
}

class IMovementInterface {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual float GetCurrentSpeed() const;
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void GetMaxSpeeds(Movement::MaxSpeeds &arMaxSpeeds) const;
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual float GetScale() const;
};

extern const float DAT_1438a6ef0;
extern const float DAT_1438a6ec0;

class MovementAgent {
public:
  virtual ~MovementAgent();
  long uiRefCount;
  IMovementInterface *pMovementController;
};
class IMovementPathManagerAgent {
public:
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &aspPath) = 0;
};
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {};
class IMovementQueryStaticAvoider {
public:
  virtual ~IMovementQueryStaticAvoider();
};
class IMovementSetStaticAvoider {
public:
  virtual ~IMovementSetStaticAvoider();
  virtual void UpdateAvoidance();
};
class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent,
                                              public IMovementQueryStaticAvoider,
                                              public IMovementSetStaticAvoider {
public:
  unsigned MyID;
  void *pRegisterInterface;
  char ErrorTracker[0x38];
  char AvoidNodes[0x38];
  BSTSmartPointer<BSPathingRequest> spRequest;
  float fErrorDistanceThreshold;
  float fErrorTimeThreshold;
  int eState;
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &);
};

// src: PC_PDB_2019 0x14252e520
void MovementPathManagerAgentStaticAvoider::SetNewPath(
    const BSTSmartPointer<BSPathingRequest> &aspRequest,
    const BSTSmartPointer<BSPathingSolution> &) {
  spRequest = aspRequest;
  float fScale = pMovementController->GetScale();
  float fMinDistance = DAT_1438a6ef0 * fScale;
  IMovementParameters *pParameters =
      spRequest.pObject ? spRequest.pObject->pMovementParameters : 0;
  Movement::MaxSpeeds maxSpeeds;
  pMovementController->GetMaxSpeeds(maxSpeeds);
  if (pParameters) {
    float fSpeed = MovementUtils::DenormalizeSpeed(pParameters->GetDefaultSpeed(), maxSpeeds, false);
    float fAcceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetAcceleration(), maxSpeeds);
    float fDeceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetDeceleration(), maxSpeeds);
    if (fAcceleration > 0.0f && fDeceleration > 0.0f) {
      MovementUtils::EstimateTransitionDistance(pMovementController->GetCurrentSpeed(), fSpeed,
                                                fAcceleration, fDeceleration,
                                                fErrorDistanceThreshold, fErrorTimeThreshold);
      if (fMinDistance > fErrorDistanceThreshold)
        fErrorDistanceThreshold = fMinDistance;
      if (DAT_1438a6ec0 > fErrorTimeThreshold)
        fErrorTimeThreshold = DAT_1438a6ec0;
      UpdateAvoidance();
      return;
    }
  }
  fErrorDistanceThreshold = fMinDistance;
  fErrorTimeThreshold = DAT_1438a6ec0;
  UpdateAvoidance();
}
}   // namespace f4m_14252e520

// @f4 0x14252ebb0
namespace f4m_14252ebb0 {
// src: modding community (a reference-counted object, deleting destructor in slot 0)
struct Object_14252ebb0
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: RTTI
class MovementPathManagerAgentStaticAvoider
{
public:
    void FUN_14252ebb0();

    uint8_t           unk00[0x98];
    Object_14252ebb0* path; // 0x98
};

// Virtual slot 6: drops the path.
void MovementPathManagerAgentStaticAvoider::FUN_14252ebb0()
{
    Object_14252ebb0* old = path;
    if (old)
    {
        path = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
}
}   // namespace f4m_14252ebb0

// @f4 0x14252ebf0
namespace f4m_14252ebf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_14252ebf0(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14252ebf0

// @f4 0x14252ec00
namespace f4m_14252ec00 {
class MovementPathManagerAgentStaticAvoider;

extern const float DAT_1438a6f08;  // a scale factor (0.9)

// src: RTTI (slot 2 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Answers true
// while the value at +0x9C is below +0x3C and the scaled value at +0x48 is below +0x40.
bool FUN_14252ec00(MovementPathManagerAgentStaticAvoider* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    if (fields[0x9C / 4] >= fields[0x3C / 4] || DAT_1438a6f08 * fields[0x48 / 4] >= fields[0x40 / 4]) {
        return false;
    }
    return true;
}
}   // namespace f4m_14252ec00

// @f4 0x14252ec30
namespace f4m_14252ec30 {
struct Getter14252ec30 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int f50;
    unsigned char value54;
};

unsigned char FUN_14252ec30(Getter14252ec30* self) {
    return self->value54;
}
}   // namespace f4m_14252ec30

// @f4 0x14252ec40
namespace f4m_14252ec40 {
extern const float DAT_1438a6ed8;  // the extra avoidance radius

struct Owner_14252ec40 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void GetPosition(__m128* position);
};

void FUN_14256a760(void* avoider, const __m128* position, float radius);

// src: RTTI (slot 1 of MovementPathManagerAgentStaticAvoider's vtable, a base at +0x18); the function's name is not
// known. Restarts the avoidance at the owner's position with the radius (+0x94 plus DAT_1438a6ed8).
void FUN_14252ec40(char* base)
{
    __m128 position;
    (*reinterpret_cast<Owner_14252ec40**>(base - 0x18))->GetPosition(&position);
    FUN_14256a760(base + 0x18, &position, DAT_1438a6ed8 + *reinterpret_cast<float*>(base + 0x94));
    *reinterpret_cast<uint32_t*>(base + 0x98) = 0;
}
}   // namespace f4m_14252ec40

// @f4 0x14252ec90
namespace f4m_14252ec90 {
struct Cls_14252ec90 {
    void* vtable;
    uint8_t unk00[0x90];
    uint32_t unk98;
};

extern "C" void FUN_14252ec90(Cls_14252ec90* self, uint8_t flag)
{
    uint8_t cur = (self->unk98 == 0) ? 1 : 0;
    if (flag != cur) {
        reinterpret_cast<void(*)(Cls_14252ec90*)>(reinterpret_cast<void**>(self->vtable)[1])(self);
        self->unk98 = (flag == 0) ? 1 : 0;
    }
}
}   // namespace f4m_14252ec90

// @f4 0x14252ece0
namespace f4m_14252ece0 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value, 12 a
// handle)
class StaticAvoiderSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void WriteHandle(const void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoiderView {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float unkB8;           // B8
    float unkBC;           // BC
    uint32_t unkC0;        // C0
};

void FUN_14256ab30(void* value, StaticAvoiderSaveStream* stream);   // saves the member at +0x40
void FUN_14252f6d0(StaticAvoiderSaveStream* stream, void* value);   // saves the member at +0x78

// src: RTTI (slot 11 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Saves the
// members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at +0xC0.
void FUN_14252ece0(MovementPathManagerAgentStaticAvoiderView* agent, StaticAvoiderSaveStream* stream)
{
    FUN_14256ab30(agent->unk40, stream);
    FUN_14252f6d0(stream, agent->unk78);
    stream->WriteHandle(agent->unkB0);
    stream->WriteFloat(agent->unkB8);
    stream->WriteFloat(agent->unkBC);
    stream->WriteUInt32(agent->unkC0);
}
}   // namespace f4m_14252ece0

// @f4 0x14252ed60
namespace f4m_14252ed60 {
// src: reasoned layout from this function: the load stream's virtual readers (slot 1 a float, 4 a 32-bit value,
// 13 a handle)
class StaticAvoiderLoadStream {
public:
    virtual void v00();
    virtual void ReadFloat(float* value);
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void ReadHandle(void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoiderLoadView {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float unkB8;           // B8
    float unkBC;           // BC
    uint32_t unkC0;        // C0
};

void FUN_14256abb0(void* value, StaticAvoiderLoadStream* stream);   // loads the member at +0x40
void FUN_14252f560(StaticAvoiderLoadStream* stream, void* value);   // loads the member at +0x78

// src: RTTI (slot 12 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Loads what
// slot 11 saves: the members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at
// +0xC0.
void FUN_14252ed60(MovementPathManagerAgentStaticAvoiderLoadView* agent, StaticAvoiderLoadStream* stream)
{
    FUN_14256abb0(agent->unk40, stream);
    FUN_14252f560(stream, agent->unk78);
    stream->ReadHandle(agent->unkB0);
    stream->ReadFloat(&agent->unkB8);
    stream->ReadFloat(&agent->unkBC);
    uint32_t value;
    stream->ReadUInt32(&value);
    agent->unkC0 = value;
}
}   // namespace f4m_14252ed60

// @f4 0x14252ee10
namespace f4m_14252ee10 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14252ee10 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_14252ee10(Source14252ee10* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14252ee10

// @f4 0x14252ee50
namespace f4m_14252ee50 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentStaticAvoider;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14252ee50

// @f4 0x14252eea0
namespace f4m_14252eea0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentStaticAvoider;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_14252eea0

// @f4 0x14252eef0
namespace f4m_14252eef0 {
// Vtables stored into the object during construction.
extern void* DAT_1430325a0;
extern void* DAT_1430325e0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14252eef0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430325a0;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_1430325e0;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14252eef0

// @f4 0x14252ef60
namespace f4m_14252ef60 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_14252ef60(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_14252ef60

// @f4 0x14252efa0
namespace f4m_14252efa0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_14252efa0(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_14252efa0
