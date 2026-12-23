// src/f4staging/f4blk_1424f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1424f8060
namespace f4m_1424f8060 {
uint64_t FUN_1424ef0d0(uint64_t);
uint64_t FUN_1424f7370(uint64_t);
class DispatchInterface1424f8060_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f8060_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_14302f8c8[];
extern unsigned char DAT_14302f940[];
extern unsigned char DAT_14302f960[];
extern unsigned char DAT_14302f978[];
extern unsigned char DAT_14302f8a8[];
extern unsigned char DAT_14302f890[];
extern unsigned char DAT_146594798[];
extern unsigned char DAT_1465947a0[];

uint64_t FUN_1424f8060(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302f8c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_14302f940);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_14302f960);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_14302f978);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    if (value5 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_14302f8a8);
        const uint64_t callResult1 = FUN_1424ef0d0(arg1 + 0x28);
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_14302f890);
        const uint64_t callResult2 = FUN_1424ef0d0(arg1 + 0x20);
        return FUN_1424f7370(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1424f8060_53*>(value5)->Invoke(reinterpret_cast<uintptr_t>(DAT_146594798));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1424f8060_67*>(value8)->Invoke(reinterpret_cast<uintptr_t>(DAT_1465947a0));
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_14302f8a8);
    FUN_1424ef0d0(arg1 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_14302f890);
    FUN_1424ef0d0(arg1 + 0x20);
    return FUN_1424f7370(arg1);
}
}   // namespace f4m_1424f8060

// @f4 0x1424f8120
namespace f4m_1424f8120 {
class MovementTweenerAgentFixedDelta;

struct Source_1424f8120 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerAgentFixedDelta's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x34.
void FUN_1424f8120(MovementTweenerAgentFixedDelta* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x34) = (*reinterpret_cast<Source_1424f8120**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424f8120

// @f4 0x1424f8150
namespace f4m_1424f8150 {
// A point or vector of three floats.
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3& operator=(const NiPoint3& a_other)
	{
		x = a_other.x;
		y = a_other.y;
		z = a_other.z;
		return *this;
	}
};

// A global point every vector here is reset to (zero-initialised storage, set elsewhere).
extern NiPoint3 DAT_145c08da0;

// The object reset here. Its first 0x30 bytes are not touched by this function.
struct VectorSetOwner
{
	void* unk00;          // 00
	void* unk08;          // 08
	void* unk10;          // 10
	void* unk18;          // 18
	void* unk20;          // 20
	void* unk28;          // 28
	int m_count;          // 30
	int unk34;            // 34
	NiPoint3 m_vector38;  // 38
	NiPoint3 m_vector44;  // 44
	NiPoint3 m_vector50;  // 50
	NiPoint3 m_vector5C;  // 5C
	NiPoint3 m_vector68;  // 68
	NiPoint3 m_vector74;  // 74
	void* m_pointer80;    // 80
	void* m_pointer88;    // 88
	int m_value90;        // 90

	void FUN_1424f8150();
};

// Clears the count, sets the six vectors to the global point and clears the trailing fields.
void VectorSetOwner::FUN_1424f8150()
{
	m_count = 0;
	m_vector5C = DAT_145c08da0;
	m_vector38 = DAT_145c08da0;
	m_vector44 = DAT_145c08da0;
	m_vector50 = DAT_145c08da0;
	m_vector68 = DAT_145c08da0;
	m_vector74 = DAT_145c08da0;
	m_pointer80 = 0;
	m_pointer88 = 0;
	m_value90 = 0;
}
}   // namespace f4m_1424f8150

// @f4 0x1424f8260
namespace f4m_1424f8260 {
extern "C" void* DAT_146594798;
extern "C" void* DAT_1465947a0;

struct VTable_1424f8260 {
    void* unk00;
    void (*func08)(void*, void*, void*);
};

struct Obj_1424f8260 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
    uint8_t unk28[0x70];
    void* unk98;
};

extern "C" void FUN_1424f8260(Obj_1424f8260* self, void* arg)
{
    self->unk98 = arg;
    VTable_1424f8260* vt = *reinterpret_cast<VTable_1424f8260**>(arg);
    vt->func08(arg, &DAT_146594798, self->unk20);
    void* p = self->unk98;
    VTable_1424f8260* vt2 = *reinterpret_cast<VTable_1424f8260**>(p);
    vt2->func08(p, &DAT_1465947a0, self->unk28);
}
}   // namespace f4m_1424f8260

// @f4 0x1424f82b0
namespace f4m_1424f82b0 {
extern "C" void* DAT_146594798;
extern "C" void* DAT_1465947a0;

struct FUN_1424f82b0_Struct {
    uint8_t unk00[0x98];
    void* unk98;
};

extern "C" void FUN_1424f82b0(FUN_1424f82b0_Struct* self)
{
    void* obj = self->unk98;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*VFunc)(void*, void*);
        reinterpret_cast<VFunc>(vtable[4])(obj, &DAT_146594798);
        void* obj2 = self->unk98;
        void** vtable2 = *reinterpret_cast<void***>(obj2);
        reinterpret_cast<VFunc>(vtable2[4])(obj2, &DAT_1465947a0);
        self->unk98 = nullptr;
    }
}
}   // namespace f4m_1424f82b0

// @f4 0x1424f8300
namespace f4m_1424f8300 {
extern int DAT_1465947b0;
extern unsigned char DAT_1465947a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c026b0();

void* FUN_1424f8300()
{
    if ((DAT_1465947b0 & 1) == 0)
    {
        DAT_1465947b0 = DAT_1465947b0 | 1;
        FUN_141b41d40(DAT_1465947a8, "Fixed Delta");
        FUN_142936bcc(FUN_142c026b0);
    }
    return DAT_1465947a8;
}
}   // namespace f4m_1424f8300

// @f4 0x1424f8360
namespace f4m_1424f8360 {
extern int DAT_1465947b0;
extern unsigned char DAT_1465947a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c026b0();

void* FUN_1424f8360()
{
    if ((DAT_1465947b0 & 1) == 0)
    {
        DAT_1465947b0 = DAT_1465947b0 | 1;
        FUN_141b41d40(DAT_1465947a8, "Fixed Delta");
        FUN_142936bcc(FUN_142c026b0);
    }
    return DAT_1465947a8;
}
}   // namespace f4m_1424f8360

// @f4 0x1424f83c0
namespace f4m_1424f83c0 {
// Returns the agent's fixed delta index.
unsigned char FUN_1424f83c0()
{
    return 0x13;
}
}   // namespace f4m_1424f83c0

// @f4 0x1424f83d0
namespace f4m_1424f83d0 {
// Returns the agent's fixed delta index.
unsigned char FUN_1424f83d0()
{
    return 0x13;
}
}   // namespace f4m_1424f83d0

// @f4 0x1424f86c0
namespace f4m_1424f86c0 {
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	char pad34[0x4];
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	float f5c;
	float f60;
	float f64;
	float f68;
	float f6c;
	float f70;
	float f74;
	float f78;
	float f7c;
	float f80;
	float f84;
	float f88;
	float f8c;
	float f90;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};



void FUN_1424f86c0(Object* apThis, Arg1* apArg1)
{
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V1(apThis->f5c);
	apArg1->V1(apThis->f60);
	apArg1->V1(apThis->f64);
	apArg1->V1(apThis->f68);
	apArg1->V1(apThis->f6c);
	apArg1->V1(apThis->f70);
	apArg1->V1(apThis->f74);
	apArg1->V1(apThis->f78);
	apArg1->V1(apThis->f7c);
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f88);
	apArg1->V1(apThis->f8c);
}
}   // namespace f4m_1424f86c0

// @f4 0x1424f8840
namespace f4m_1424f8840 {
// The reading side of a pathing stream.
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool DoRead(float& arValue);  // slot 1
};

namespace BSPathingStream {
    template <class T>
    struct Trait;

    // src: PC_PDB_2019 0x140024da0
    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue)
        {
            return arStream.DoRead(arValue);
        }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };

    template <class T>
    bool Read(BSPathingStreamRead& arStream, T& arValue)
    {
        return Trait<T>::Read(arStream, arValue);
    }
}

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void LoadGame(BSPathingStreamRead& arStream);
    void* unk08;
    void* unk10;
    void* unk18;
};

class MovementTweenerAgent : public MovementAgent {
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState();
};

class IMovementControllerRegisterInterface;

class MovementTweenerAgentFixedDelta : public MovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    struct StateData {
        float fCurrentTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;                // +0x30
    uint32_t MyID;                  // +0x34
    NiPoint3 NormalizedTranslation; // +0x38
    NiPoint3 StartVelocity;         // +0x44
    NiPoint3 EndVelocity;           // +0x50
    NiPoint3 NormalizedRotation;    // +0x5c
    NiPoint3 StartRotSpeed;         // +0x68
    NiPoint3 EndRotSpeed;           // +0x74
    float fStartTime;               // +0x80
    float fEndTime;                 // +0x84
    float fStartRotateTime;         // +0x88
    float fEndRotateTime;           // +0x8c
    float fClipTime;                // +0x90
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98
};

// src: PC_PDB_2019 0x1424f8840
void MovementTweenerAgentFixedDelta::LoadGame(BSPathingStreamRead& arStream)
{
    BSPathingStream::Read(arStream, NormalizedTranslation);
    BSPathingStream::Read(arStream, StartVelocity);
    BSPathingStream::Read(arStream, EndVelocity);
    BSPathingStream::Read(arStream, NormalizedRotation);
    BSPathingStream::Read(arStream, StartRotSpeed);
    BSPathingStream::Read(arStream, EndRotSpeed);
    BSPathingStream::Read(arStream, fStartTime);
    BSPathingStream::Read(arStream, fEndTime);
    BSPathingStream::Read(arStream, State.fCurrentTime);
    BSPathingStream::Read(arStream, fClipTime);
    BSPathingStream::Read(arStream, fStartRotateTime);
    BSPathingStream::Read(arStream, fEndRotateTime);
}
}   // namespace f4m_1424f8840

// @f4 0x1424f89c0
namespace f4m_1424f89c0 {
struct MovementCorrectionData
{
    NiPoint3 TargetLocation;
    NiPoint3 TargetRotation;
    NiPoint3 TranslationCorrection;
    NiPoint3 RotationCorrection;
    NiPoint3 StartVelocity;
    NiPoint3 EndVelocity;
    NiPoint3 StartRotSpeed;
    NiPoint3 EndRotSpeed;
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

// MovementTweenerAgentFixedDelta::SetCorrection // src: PDB 1.10.155
extern "C" void FUN_1424f8ab0(
    void* agent,
    const NiPoint3* translationCorrection,
    const NiPoint3* rotationCorrection,
    const NiPoint3* startVelocity,
    const NiPoint3* endVelocity,
    const NiPoint3* startRotSpeed,
    const NiPoint3* endRotSpeed,
    float correctionStartTime,
    float correctionEndTime,
    float correctionStartRotateTime,
    float correctionEndRotateTime,
    float totalTime);

// MovementTweenerAgentFixedDelta::SetCorrectionData // src: PDB 1.10.155
extern "C" void FUN_1424f89c0(void* thisPtr, const MovementCorrectionData* arCorrection)
{
    FUN_1424f8ab0(
        (char*)thisPtr - 32,
        &arCorrection->TranslationCorrection,
        &arCorrection->RotationCorrection,
        &arCorrection->StartVelocity,
        &arCorrection->EndVelocity,
        &arCorrection->StartRotSpeed,
        &arCorrection->EndRotSpeed,
        arCorrection->fCorrectionStartTime,
        arCorrection->fCorrectionEndTime,
        arCorrection->fCorrectionStartRotateTime,
        arCorrection->fCorrectionEndRotateTime,
        arCorrection->fTotalTime);
}
}   // namespace f4m_1424f89c0

// @f4 0x1424f8a80
namespace f4m_1424f8a80 {
class MovementTweenerAgentFixedDelta;

// src: RTTI (slot 2 of MovementTweenerAgentFixedDelta's vtable); the function's name is not known. Returns how far the
// later of the two end times (+0x5C, +0x64) lies past the current time (+0x8), or 0 when it does not.
float FUN_1424f8a80(MovementTweenerAgentFixedDelta* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float second = fields[0x64 / 4];
    float first = fields[0x5C / 4];
    float end = first > second ? first : second;
    float left = end - fields[2];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}
}   // namespace f4m_1424f8a80

// @f4 0x1424f8e70
namespace f4m_1424f8e70 {
class BSFixedString;
class MovementAgent;
class MovementTweenerAgentFixedDelta;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void FUN_140282840(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140282470();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::FUN_140282470()->factories.FUN_140282840(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_1424f8e70(const BSFixedString& key);
};

typedef AutoRegisterCreator<MovementTweenerAgentFixedDelta,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > FixedDeltaCreator;

template <>
FixedDeltaCreator* FixedDeltaCreator::FUN_1424f8e70(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1424f8e70

// @f4 0x1424f8ec0
namespace f4m_1424f8ec0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentFixedDelta;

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
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_1424f8ec0

// @f4 0x1424f8f10
namespace f4m_1424f8f10 {
// Vtables stored into the object during construction.
extern void* DAT_14302f9b8;
extern void* DAT_14302f9f8;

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
CreatorObject* FUN_1424f8f10(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_14302f9b8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_14302f9f8;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_1424f8f10
