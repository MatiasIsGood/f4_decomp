// src/f4staging/f4blk_141c60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include <atomic>

// @f4 0x141c601d0
namespace f4m_141c601d0 {
// NiPSysGravityModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysGravityModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c601d0(NiPSysGravityModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysGravityModifier* dest = (NiPSysGravityModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c601d0

// @f4 0x141c602e0
namespace f4m_141c602e0 {
// src: PC_PDB_2019 0x141c602e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiAVObject;

class NiPSysModifier
{
protected:
    NiPSysModifier();
    virtual ~NiPSysModifier();
    uint8_t pad08[0x28];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

struct NiPSysGravityModifier_ForceType
{
    NiPSysGravityModifier_ForceType() : unk00(0) {}

    uint32_t unk00;   // 00
};

extern NiPoint3 DAT_1438487a0;

class NiPSysGravityModifier : public NiPSysModifier
{
public:
protected:
    NiPSysGravityModifier();

public:
    NiAVObject* m_pkGravityObj;   // 30
    NiPoint3 m_kGravityAxis;   // 38 NiPoint3
    float m_fDecay;   // 44
    float m_fStrength;   // 48
    NiPSysGravityModifier_ForceType m_eType;   // 4C NiPSysGravityModifier::ForceType
    float m_fTurbulence;   // 50
    float m_fScale;   // 54
    bool m_bWorldAligned;   // 58
};

NiPSysGravityModifier::NiPSysGravityModifier()
    : NiPSysModifier(), m_pkGravityObj(0), m_kGravityAxis(DAT_1438487a0), m_fDecay(0.0f), m_fStrength(1.0f), m_eType(), m_fTurbulence(0.0f), m_fScale(1.0f), m_bWorldAligned(false)
{
}
}   // namespace f4m_141c602e0

// @f4 0x141c60350
namespace f4m_141c60350 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c5f350();

void FUN_141c60350(void)
{
    FUN_141c5f350();
    return;
}
}   // namespace f4m_141c60350

// @f4 0x141c60360
namespace f4m_141c60360 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141c60360(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c60360

// @f4 0x141c60380
namespace f4m_141c60380 {
struct PositionTrackingStream141c60380 {
    typedef size_t (*Transfer)(PositionTrackingStream141c60380*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c60380(PositionTrackingStream141c60380* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c60380

// @f4 0x141c603a0
namespace f4m_141c603a0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141c603a0(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c603a0

// @f4 0x141c603d0
namespace f4m_141c603d0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void FUN_141c603d0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c603d0

// @f4 0x141c60410
namespace f4m_141c60410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c60410(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c60410

// @f4 0x141c60470
namespace f4m_141c60470 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bdd0;

class NiPSysGravityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityModifier::GetRTTI() const
{
    return &DAT_145c0bdd0;
}
}   // namespace f4m_141c60470

// @f4 0x141c60480
namespace f4m_141c60480 {
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    unsigned char unk58;
};

unsigned char FUN_141c60480(C* self)
{
    return self->unk58;
}
}   // namespace f4m_141c60480

// @f4 0x141c60490
namespace f4m_141c60490 {
void FUN_142936e40();

void FUN_141c60490(void)
{
    FUN_142936e40();
    return;
}
}   // namespace f4m_141c60490

// @f4 0x141c604a0
namespace f4m_141c604a0 {
struct C {
    long long unk00;
    long long unk08;
    unsigned char pad10;
    unsigned char pad11;
    unsigned char pad12;
    unsigned char pad13;
    float unk14;
};

float FUN_141c604a0(C* self)
{
    return self->unk14;
}
}   // namespace f4m_141c604a0

// @f4 0x141c605d0
namespace f4m_141c605d0 {
uint64_t FUN_141c65420();
class DispatchInterface141c605d0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c605d0_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c605d0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = FUN_141c65420();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value291 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value291);
        const uint64_t callResult441 = reinterpret_cast<DispatchInterface141c605d0_2c*>(value291)->Invoke(arg3);
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg2 + 0x50);
        if (!(value501 == callResult441)) {
            if (!(callResult441 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult441)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x50) = callResult441;
            if (!(value501 == 0)) {
                const uint32_t atomicValue771 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
                if (!(atomicValue771 != 0)) {
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult861 = reinterpret_cast<DispatchInterface141c605d0_56*>(value501)->Invoke();
                    return callResult861;
                } else {
                    return callResult441;
                }
            } else {
                return callResult441;
            }
        } else {
            return callResult441;
        }
    } else {
        return callResult241;
    }
}
}   // namespace f4m_141c605d0

// @f4 0x141c60640
namespace f4m_141c60640 {
void FUN_141bb9fe0(void*);
void FUN_141c654c0(void*, void*);

void FUN_141c60640(void* apArg1, void* apArg2)
{
    FUN_141c654c0(apArg1, apArg2);
    FUN_141bb9fe0(apArg2);
}
}   // namespace f4m_141c60640

// @f4 0x141c60670
namespace f4m_141c60670 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_141bba1a0(LoadSource* a_source);

class LoadedObject_141c60670;

void FUN_141c65500(LoadedObject_141c60670* a_object, LoadSource* a_source);

// Loads the first part through FUN_141c65500, then the object pointer at +0x50 from the source.
class LoadedObject_141c60670
{
public:
	void FUN_141c60670(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	void*                  unk30;     // 30
	void*                  unk38;     // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	NiPointer<NiRefObject> m_object;  // 50
};

void LoadedObject_141c60670::FUN_141c60670(LoadSource* a_source)
{
	FUN_141c65500(this, a_source);
	m_object = FUN_141bba1a0(a_source);
}
}   // namespace f4m_141c60670

// @f4 0x141c606d0
namespace f4m_141c606d0 {
struct Event_141c606d0;

struct Listener_141c606d0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void Handle(Event_141c606d0* event); // slot 29
};

struct Object_141c606d0
{
    bool FUN_141c606d0(Event_141c606d0* event);
    bool FUN_141c65640(Event_141c606d0* event); // the base class handler

    uint8_t             unk00[0x50];
    Listener_141c606d0* listener; // 0x50
};

// Runs the base handler and, when it accepts, passes the event to the listener.
bool Object_141c606d0::FUN_141c606d0(Event_141c606d0* event)
{
    bool handled = FUN_141c65640(event);
    if (handled && listener)
    {
        listener->Handle(event);
    }
    return handled;
}
}   // namespace f4m_141c606d0

// @f4 0x141c60720
namespace f4m_141c60720 {
// Writes a Havok update modifier: its base class's data, then a link to its modifier.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysMeshUpdateModifier)
class NiPSysMeshUpdateModifier : public NiObject
{
public:
    void FUN_141c656b0(NiStream& stream);   // NiPSysMeshUpdateModifier::SaveBinary, the base class's own
};

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
};

// src: RTTI (BSPSysHavokUpdateModifier); the field as the NIF format names it (NifTools nif.xml).
class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    void FUN_141c60720(NiStream& stream);

    unsigned char unknown010[0x40];
    NiPSysModifier* modifier;
};

void BSPSysHavokUpdateModifier::FUN_141c60720(NiStream& stream)
{
    NiPSysMeshUpdateModifier::FUN_141c656b0(stream);
    stream.SaveLinkID(modifier);
}
}   // namespace f4m_141c60720

// @f4 0x141c60760
namespace f4m_141c60760 {
// Reference-counted root of the scene-graph objects; only its vtable and the reference count are needed here.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual bool IsEqual(NiObject* apObject);   // slot 31

    uint32_t m_uiRefCount;                      // 0x08
};

// Base of every particle modifier: name, order, flags and the object it acts on.
class NiPSysModifier : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    const char* m_pcName;        // 0x10
    uint32_t m_uiOrder;          // 0x18
    uint32_t m_uiFlags;          // 0x1C
    NiObject* m_pkTarget;        // 0x20
    void* m_pkUnk28;             // 0x28
    void* m_pkUnk30;             // 0x30
    void* m_pkUnk38;             // 0x38
    void* m_pkUnk40;             // 0x40
};

// A modifier that keeps a set of meshes in step with the particle system.
class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

// A modifier that rotates particles over their lifetime.
class NiPSysRotationModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

// The Havok update modifier: it hands collisions to a handler and can borrow the rotation settings of another
// modifier.
class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    virtual bool IsEqual(NiObject* apObject);

    NiObject* pCollisionObjectHandler;              // 0x48
    NiPSysRotationModifier* spRotationModifier;     // 0x50
};

// Equal when the mesh-update part is equal and both modifiers reference the same rotation modifier, or reference
// none at all, or their rotation modifiers are equal themselves.
// src: PC_PDB_2019 0x141c60760
bool BSPSysHavokUpdateModifier::IsEqual(NiObject* apObject)
{
    BSPSysHavokUpdateModifier* pkObject = (BSPSysHavokUpdateModifier*)apObject;

    bool bEqual = NiPSysMeshUpdateModifier::IsEqual(apObject);
    if (bEqual)
        bEqual &= ((!spRotationModifier && !pkObject->spRotationModifier) ||
                   (spRotationModifier && pkObject->spRotationModifier &&
                    spRotationModifier->IsEqual(pkObject->spRotationModifier)));
    return bEqual;
}
}   // namespace f4m_141c60760

// @f4 0x141c608c0
namespace f4m_141c608c0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
	unsigned __int64 u50;
};

extern char DAT_145c0bdf8[];
extern void* DAT_142e265b8[];
unsigned __int64 FUN_141b41fe0(void*);
void FUN_141c658d0(Object*, unsigned __int64);

Object* FUN_141c608c0(Object* apThis)
{
	unsigned __int64 r0 = FUN_141b41fe0(DAT_145c0bdf8);
	FUN_141c658d0(apThis, r0);
	apThis->pVtable = DAT_142e265b8;
	apThis->u48 = 0;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_141c608c0

// @f4 0x141c60910
namespace f4m_141c60910 {
uint64_t FUN_1401c8800(uint64_t);
uint64_t FUN_141c65250(uint64_t);
class DispatchInterface141c60910_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141c60910_24 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142e265b8[];
extern unsigned char DAT_142e147f0[];

uint64_t FUN_141c60910(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e265b8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
        if (value3 == 0) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
            const uint64_t callResult1 = FUN_1401c8800(value4);
            return FUN_141c65250(arg1);
        }
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue4 != 0) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
            const uint64_t callResult1 = FUN_1401c8800(value5);
            return FUN_141c65250(arg1);
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c60910_40*>(value3)->Invoke();
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
        const uint64_t callResult2 = FUN_1401c8800(value7);
        return FUN_141c65250(arg1);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c60910_24*>(value2)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value6 == 0) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
        const uint64_t callResult2 = FUN_1401c8800(value7);
        return FUN_141c65250(arg1);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
        const uint64_t callResult2 = FUN_1401c8800(value8);
        return FUN_141c65250(arg1);
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c60910_40*>(value6)->Invoke();
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
    FUN_1401c8800(value10);
    return FUN_141c65250(arg1);
}
}   // namespace f4m_141c60910

// @f4 0x141c60980
namespace f4m_141c60980 {
class DispatchInterface141c60980_26 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_141c60980(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value131 == arg2)) {
        if (!(value131 == 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c60980_26*>(value131)->Invoke(1);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg2;
    }
}
}   // namespace f4m_141c60980

// @f4 0x141c60a00
namespace f4m_141c60a00 {
// src: modding community (Gamebryo NiUpdateData: time, culler, flags)
struct NiUpdateData {
    float time;        // 00
    uint32_t unk04;
    void* culler;      // 08
    uint64_t flags;    // 10
    uint32_t unk18;    // 18
};

// src: RTTI (.?AVNiAVObject@@) seen through its vtable slot 48, Update(NiUpdateData&, flags) (reasoned); a separate
// stand-in name because another function of this file declares NiAVObject with a different slot list.
class ParticleMeshObject {
public:
    virtual ~ParticleMeshObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Update(NiUpdateData& data, uint32_t flags);
};

// src: reasoned layout. The node holding the particle meshes (its child array storage at +0x128, NiNode's).
struct HavokParticleMeshNode {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ParticleMeshObject** children;  // 128
};

// src: reasoned layout. One particle of a particle system (32 bytes).
struct ParticleRecord {
    float unk00;
    float unk04;
    float unk08;
    float age;         // 0C
    float unk10;
    float lastUpdate;  // 14
    float unk18;
    float unk1C;
};

// src: reasoned layout. The mesh particle data the modifier updates.
struct ParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;       // 14
    uint16_t unk16;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    ParticleRecord* particles;  // 90
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    HavokParticleMeshNode* meshes;   // B0
};

class BSPSysHavokUpdateModifier;

// src: RTTI (slot 40 of BSPSysHavokUpdateModifier's vtable) and a reasoned name. Updates every active particle's mesh
// for the particle's age and stamps the particle with the current time.
bool Update(BSPSysHavokUpdateModifier* modifier, float time, ParticleData* data)
{
    for (uint16_t i = 0; i < data->activeCount; ++i) {
        ParticleRecord* particle = &data->particles[i];
        ParticleMeshObject* mesh = data->meshes->children[i];
        NiUpdateData update;
        update.time = particle->age;
        update.culler = 0;
        update.flags = 1;
        update.unk18 = 0;
        mesh->Update(update, 0);
        particle->lastUpdate = time;
    }
    return true;
}
}   // namespace f4m_141c60a00

// @f4 0x141c60cb0
namespace f4m_141c60cb0 {
struct Target_141c60cb0;

struct Listener_141c60cb0
{
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03();
    virtual void unk04(); virtual void unk05(); virtual void unk06(); virtual void unk07();
    virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F();
    virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17();
    virtual void unk18(); virtual void unk19(); virtual void unk1A(); virtual void unk1B();
    virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23();
    virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B();
    virtual void Notify(Target_141c60cb0* target); // slot 44
};

struct Object_141c60cb0
{
    void FUN_141c60cb0();
    void FUN_141c65d60(); // the base class update

    uint8_t             unk00[0x20];
    Target_141c60cb0*   target;   // 0x20
    uint8_t             unk28[0x28];
    Listener_141c60cb0* listener; // 0x50
};

// Runs the base update, then notifies the listener about the target.
void Object_141c60cb0::FUN_141c60cb0()
{
    FUN_141c65d60();
    if (listener)
    {
        listener->Notify(target);
    }
}
}   // namespace f4m_141c60cb0

// @f4 0x141c60cf0
namespace f4m_141c60cf0 {
uint64_t FUN_141c65d00();
class DispatchInterface141c60cf0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_141c60cf0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141c65d00();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value2 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c60cf0_24*>(value2)->Invoke(arg2);
    return callResult2;
}
}   // namespace f4m_141c60cf0

// @f4 0x141c60d30
namespace f4m_141c60d30 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual __int64 s26(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

struct SmartPtr {
    __int64 m_p; // +0x0
    __forceinline operator bool() const { return m_p != 0; }
    __forceinline vc1* operator->() const { return (vc1*)m_p; }
};

extern unsigned char DAT_1436d8ca8[];
extern unsigned char DAT_1436d8cac[];
extern unsigned char DAT_1438488fc[];
extern unsigned char DAT_145c08ea0[];
void FUN_140195230(__int64);
void FUN_1401952f0(__int64);
void FUN_141c61100(__int64, int, __int64, __int64);

void FUN_141c60d30(__int64 a0, __int64 a1)
{
    unsigned int v1008;
    struct { __int64 q[15]; } lframe;
    
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    
    unsigned int v1015;
    unsigned int v1014;
    unsigned int v1016;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1020;
    __int64 v1019;
    __int64 v1021;
    __int64 v1022;
    __int64 v1027;
    __int64 v1036;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1039;
    __declspec(align(16)) SmartPtr v_lh2;
    __int64 v1070;
    
    __int64 v1084;
    
    v1008 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a1)) + 0x42));
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)DAT_1436d8ca8);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 12) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 20) = (int)((unsigned int)(v1009));
    v1011 = (__int64)((__int64)DAT_1436d8cac);
    v1012 = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1011);
    v1014 = (unsigned int)((int)(*(int*)DAT_145c08ea0));
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 96) = (int)(v1014);
    v1015 = (unsigned int)((unsigned char)(*(bool*)DAT_1438488fc));
    *(__int64*)((char*)((__int64)&lframe) + 60) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 68) = (int)((unsigned int)(v1009));
    *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 112) = (int)((int)0x3f800000u);
    *(unsigned char*)((char*)((__int64)&lframe) + 100) = (unsigned char)((unsigned char)(v1015));
    *(int*)((char*)((__int64)&lframe) + 108) = (int)((int)1065353216);
    *(int*)((char*)((__int64)&lframe) + 104) = (int)((int)1065353216);
    v1016 = (unsigned int)((unsigned int)(v1009));
    if (v1008 != (unsigned int)0) {
        v1017 = (unsigned int)((unsigned int)(v1009));
        do {
            v1018 = (unsigned int)(*(unsigned short*)((char*)(v1012) + 66));
            if (v1016 < v1018) {
                v1019 = (__int64)(*(__int64*)((char*)(v1012) + 56));
                v1020 = (__int64)(*(__int64*)((char*)(v1017) + v1019));
                if (v1020 != (__int64)0) {
                    v1021 = (__int64)(*(__int64*)((char*)(v1020)));
                    v1022 = (__int64)((__int64)&lframe);
                    v1027 = (__int64)((vc0*)(v1020))->s26((__int64)(v1022));
                    v1036 = (__int64)((__int64)&v_lh2);
                    v1037 = (unsigned int)(v1016);
                    v1038 = (__int64)(((__int64)((__int64)(a0))));
                    v1039 = (__int64)(v1027);
                    v_lh2.m_p = v1009;
                    FUN_141c61100((__int64)(v1038), (int)((unsigned int)(v1037)), (__int64)(v1039), (__int64)&v_lh2);
                    if (v_lh2) {
                        long cnt = _InterlockedDecrement((long*)((char*)v_lh2.operator->() + 8));
                        if (cnt == 0) {
                            v_lh2.operator->()->s1();
                        }
                    }
                }
            }
            v1016 = (unsigned int)(v1016 + (unsigned int)1);
            v1017 = (__int64)(v1017 + (__int64)8);
        } while (v1008 > v1016);
    }
    v1070 = (__int64)((__int64)&lframe + (__int64)56);
    FUN_1401952f0((__int64)(v1070));
    v1084 = (__int64)((__int64)&lframe + (__int64)8);
    FUN_140195230((__int64)(v1084));
    return;
}
}   // namespace f4m_141c60d30

// @f4 0x141c60e60
namespace f4m_141c60e60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c607f0();

void FUN_141c60e60(void)
{
    FUN_141c607f0();
    return;
}
}   // namespace f4m_141c60e60

// @f4 0x141c60ea0
namespace f4m_141c60ea0 {
struct Object;

struct Object
{
	char pad00[0x30];
	void** pVtable30;
	unsigned __int64 u38;
};

extern void* DAT_142e147f0[];
void FUN_1401c8800(unsigned __int64);
void FUN_141c65250(Object*);

void FUN_141c60ea0(Object* apThis)
{
	apThis->pVtable30 = DAT_142e147f0;
	FUN_1401c8800(apThis->u38);
	FUN_141c65250(apThis);
}
}   // namespace f4m_141c60ea0

// @f4 0x141c60ed0
namespace f4m_141c60ed0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c60ed0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c60ed0

// @f4 0x141c60f10
namespace f4m_141c60f10 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c60f10(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c60f10

// @f4 0x141c60f70
namespace f4m_141c60f70 {
// The modifier's virtual table and the pointer array's virtual table.
extern const void* const DAT_142e265b8[];
extern const void* const DAT_142e147f0[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct DeletingMember
{
    virtual ~DeletingMember();
};

struct RefCountedHandle
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;      // 0x08
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);

// src: RTTI (class name; this is its virtual function slot 0)
class BSPSysHavokUpdateModifier
{
public:
    const void* const* vtable;  // 0x00
    uint64_t unk08, unk10, unk18, unk20, unk28;
    const void* const* unk30;
    void* unk38;
    uint64_t unk40;
    DeletingMember* unk48;
    RefCountedHandle* unk50;

    void* FUN_141c60f70(uint32_t flags);
};

void FUN_1401c8800(void* array);
void FUN_141c65250(BSPSysHavokUpdateModifier* object);

void* BSPSysHavokUpdateModifier::FUN_141c60f70(uint32_t flags)
{
    vtable = DAT_142e265b8;

    if (unk48) {
        delete unk48;
        unk48 = 0;
    }

    RefCountedHandle* handle = unk50;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->DeleteThis();

    unk30 = DAT_142e147f0;
    FUN_1401c8800(unk38);
    FUN_141c65250(this);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c60f70
