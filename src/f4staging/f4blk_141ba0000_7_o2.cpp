// src/f4staging/f4blk_141ba0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141ba7020
namespace f4m_141ba7020 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141ba7020(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141ba7020(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141ba7020

// @f4 0x141ba7080
namespace f4m_141ba7080 {
extern "C" void* DAT_142e15458;
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

typedef void (*FUN_VTABLE_DTOR_141ba7080)(void*);

struct NiRefObject_141ba7080 {
    void** vtable;
    volatile long refCount;
};

struct NiTimeController_141ba7080 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    NiRefObject_141ba7080* ref40;
};

extern "C" void* FUN_141ba7080(NiTimeController_141ba7080* self, uint32_t flags)
{
    self->vtable = &DAT_142e15458;
    NiRefObject_141ba7080* ref = self->ref40;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            FUN_VTABLE_DTOR_141ba7080 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_141ba7080>(ref->vtable[1]);
            dtor(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141ba7080

// @f4 0x141ba7160
namespace f4m_141ba7160 {
struct NiRTTI;
extern const NiRTTI DAT_145c08fe8;

class NiTimeController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTimeController::GetRTTI() const
{
    return &DAT_145c08fe8;
}
}   // namespace f4m_141ba7160

// @f4 0x141ba7170
namespace f4m_141ba7170 {
void FUN_142936d50();

void FUN_141ba7170(void)
{
    FUN_142936d50();
    return;
}
}   // namespace f4m_141ba7170

// @f4 0x141ba7180
namespace f4m_141ba7180 {
// src: reasoned layout: 16-bit flags at +0x10
struct Object_141ba7180 {
    char unk00[0x10];
    unsigned short flags;  // 10
};

// src: reasoned; stores the two-bit value in bits 1-2 of the flags. Name unknown.
void FUN_141ba7180(Object_141ba7180* object, unsigned short value)
{
    object->flags &= 0xfff9;
    object->flags |= value << 1;
}
}   // namespace f4m_141ba7180

// @f4 0x141ba71a0
namespace f4m_141ba71a0 {
// FUN_141ba71a0: sets or clears flag 0x80 of the 16-bit flags at +0x10.
// src: reasoned (name unknown)
struct Object_141ba71a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint16_t flags;  // 10

    void FUN_141ba71a0(bool a_set);
};

void Object_141ba71a0::FUN_141ba71a0(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80;
    }
}
}   // namespace f4m_141ba71a0

// @f4 0x141ba71c0
namespace f4m_141ba71c0 {
// An object with 16-bit flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    void FUN_141ba71c0(bool on);
};

// Turns flag 0x10 on or off.
void Flags::FUN_141ba71c0(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}
}   // namespace f4m_141ba71c0

// @f4 0x141ba72e0
namespace f4m_141ba72e0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
	char pad142[0x2];
	unsigned int u144;
	char pad148[0x1a];
	unsigned short u162;
};

struct Member150_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x140];
	unsigned short u140;
	char pad142[0x2];
	unsigned int u144;
	char pad148[0x8];
	Member150_Arg1 k150;
};

void FUN_140137090(void*, unsigned int);
void FUN_141b984c0(Object*, Arg1*, unsigned __int64);

void FUN_141ba72e0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	FUN_140137090(&apArg1->k150, apThis->u162);
	FUN_141b984c0(apThis, apArg1, auiArg2);
	apArg1->u140 = (unsigned short)apThis->u140;
	unsigned int v0 = apThis->u144;
	apArg1->u144 = v0;
}
}   // namespace f4m_141ba72e0

// @f4 0x141ba7350
namespace f4m_141ba7350 {
uint64_t FUN_141b98560();
class DispatchInterface141ba7350_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba7350_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141ba7350(uint64_t arg1, uint64_t arg2)
{
    FUN_141b98560();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ba7350_39*>(value2)->Invoke(arg1 + 0x140, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141ba7350_5a*>(value6)->Invoke(arg1 + 0x144, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    *reinterpret_cast<uint16_t*>(arg1 + 0x140) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x140) | 2);
    return callResult3;
}
}   // namespace f4m_141ba7350

// @f4 0x141ba73e0
namespace f4m_141ba73e0 {
void FUN_141b985b0();

void FUN_141ba73e0(void)
{
    FUN_141b985b0();
    return;
}
}   // namespace f4m_141ba73e0

// @f4 0x141ba73f0
namespace f4m_141ba73f0 {
void FUN_141b98650();

void FUN_141ba73f0(void)
{
    FUN_141b98650();
    return;
}
}   // namespace f4m_141ba73f0

// @f4 0x141ba7400
namespace f4m_141ba7400 {
class BinaryStream_141ba7400
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;                // 0x08
};

struct Stream_141ba7400
{
    char pad000[0x3a0];
    BinaryStream_141ba7400* binary; // 0x3a0
};

class NiSwitchNode_FUN_141b986e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void FUN_141ba7400(Stream_141ba7400* stream);

    void FUN_141b986e0(Stream_141ba7400* stream);

    char pad08[0x140 - 0x8];
    uint16_t index;                 // 0x140
    uint16_t pad142;
    uint32_t updateFlags;           // 0x144
};

void NiSwitchNode_FUN_141b986e0::FUN_141ba7400(Stream_141ba7400* stream)
{
    FUN_141b986e0(stream);
    BinaryStream_141ba7400* out = stream->binary;
    out->position += out->Write(&index, 2);
    out = stream->binary;
    out->position += out->Write(&updateFlags, 4);
}
}   // namespace f4m_141ba7400

// @f4 0x141ba7480
namespace f4m_141ba7480 {
// Compares a switch node with another: equal when their node data are equal, they select the same child and bit
// 0 of their flags agrees.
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

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    bool FUN_141b98770(NiObject* object);   // NiNode::IsEqual, the base class's own
};

// src: RTTI (NiSwitchNode); a private stand-in until include/ has the type.
class NiSwitchNode : public NiNode
{
public:
    bool FUN_141ba7480(NiObject* object);

    unsigned char unknown010[0x130];
    uint16_t flags;
    unsigned char unknown142[0x2];
    int32_t index;
};

bool NiSwitchNode::FUN_141ba7480(NiObject* object)
{
    if (NiNode::FUN_141b98770(object))
    {
        NiSwitchNode* other = static_cast<NiSwitchNode*>(object);
        if (index == other->index && !((other->flags ^ flags) & 1))
            return true;
    }
    return false;
}
}   // namespace f4m_141ba7480

// @f4 0x141ba7570
namespace f4m_141ba7570 {
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc

// src: RTTI (vtable ??_7?$NiTMallocInterface@I@@)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(uint16_t initialSize, uint16_t grow) throw()
        : maxSize(initialSize), size(0), usedSize(0), growBy(grow)
    {
        if (initialSize)
            base = (T*)FUN_141b3d6c0(initialSize * sizeof(T));
        else
            base = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(uint16_t initialSize, uint16_t grow) throw()
        : NiTArray<T, NiTMallocInterface<T> >(initialSize, grow)
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

template class NiTPrimitiveArray<uint32_t>;

// base class NiNode (ctor at 0x141b98920)
class __declspec(align(16)) NiNode_FUN_141b98920
{
public:
    explicit NiNode_FUN_141b98920(uint32_t childCount) throw();
    virtual ~NiNode_FUN_141b98920() throw();

    char data08[0x140 - 0x8];
};

struct NiTFlags_u16
{
    NiTFlags_u16() throw() : m_uiFlags(0) {}
    uint16_t m_uiFlags;
};

class NiSwitchNode : public NiNode_FUN_141b98920
{
public:
    NiSwitchNode() throw();
    virtual ~NiSwitchNode() throw();

    NiTFlags_u16 m_uFlags;                      // 0x140
    int m_iIndex;                               // 0x144
    float m_fSavedTime;                         // 0x148
    unsigned int m_uiRevID;                     // 0x14c
    NiTPrimitiveArray<uint32_t> m_kChildRevID;  // 0x150
};

// src: PC_PDB_2019 0x141ba7570
NiSwitchNode::NiSwitchNode() throw()
    : NiNode_FUN_141b98920(0), m_iIndex(-1), m_fSavedTime(0.0f), m_uiRevID(1), m_kChildRevID(1, 1)
{
    m_uFlags.m_uiFlags |= 3;
}
}   // namespace f4m_141ba7570

// @f4 0x141ba7600
namespace f4m_141ba7600 {
class NiAVObject;

// src: modding community (Gamebryo NiTPrimitiveArray<unsigned int>: base, max size, size, used count, grow by)
struct NiUIntArray {
    void* vtable;            // 00
    uint32_t* base;          // 08
    uint16_t maxSize;        // 10
    uint16_t size;           // 12
    uint16_t usedCount;      // 14
    uint16_t growBy;         // 16

    void SetAt(uint32_t index, uint32_t element)
    {
        if (index >= size) {
            size = (uint16_t)(index + 1);
            if (element != 0) {
                ++usedCount;
            }
        } else if (element != 0) {
            if (base[index] == 0) {
                ++usedCount;
            }
        } else if (base[index] != 0) {
            --usedCount;
        }
        base[index] = element;
    }
};

void FUN_140137090(NiUIntArray* array, uint32_t maxSize);  // NiTPrimitiveArray::SetSize

// src: RTTI (.?AVNiSwitchNode@@); fields from this function, names from the modding community (Gamebryo)
class NiSwitchNode {
public:
    virtual ~NiSwitchNode();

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
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    uint32_t unk148;
    uint32_t updateControllers;    // 14C
    NiUIntArray childUpdateTimes;  // 150
};

void FUN_141b98a10(NiSwitchNode* node, NiAVObject* child, bool firstAvailable);  // NiNode::AttachChild

// src: modding community (NiNode::AttachChild, slot 58, overridden by NiSwitchNode) and RTTI. Attaches the child,
// then grows the per-child update-time array by one cleared entry.
void AttachChild(NiSwitchNode* node, NiAVObject* child, bool firstAvailable)
{
    FUN_141b98a10(node, child, firstAvailable);
    node->updateControllers = 1;
    NiUIntArray& times = node->childUpdateTimes;
    uint32_t index = times.size;
    if (index >= times.maxSize) {
        FUN_140137090(&times, index + times.growBy);
    }
    times.SetAt(index, 0);
}
}   // namespace f4m_141ba7600

// @f4 0x141ba7680
namespace f4m_141ba7680 {
typedef uint64_t (*MemberCallback141ba7680_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba7680_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141ba7680(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141ba7680_15*>(value41 + 0x1e0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141ba7680_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141ba7680

// @f4 0x141ba7800
namespace f4m_141ba7800 {
typedef uint64_t (*MemberCallback141ba7800_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba7800_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141ba7800(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141ba7800_15*>(value41 + 0x1f0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141ba7800_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141ba7800

// @f4 0x141ba7840
namespace f4m_141ba7840 {
// src: PC_PDB_2019 0x141ba7840

struct RefObject {
    void** vtbl;
    volatile long refCount;
};
struct NiAVObject { void** vtbl; volatile long refCount; };

static void ReleaseObj(NiAVObject* p)
{
    if (p) {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&p->refCount);
        if (newRefCount == 0)
            ((void(**)(NiAVObject*))p->vtbl)[1](p);
    }
}

struct NiPointer {
    NiAVObject* p;
    NiPointer() : p(0) {}
    ~NiPointer() { ReleaseObj(p); }
    NiPointer& operator=(const NiPointer& other)
    {
        NiAVObject* old = p;
        if (old != other.p) {
            if (other.p) _InterlockedIncrement(&other.p->refCount);
            p = other.p;
            ReleaseObj(old);
        }
        return *this;
    }
};

struct SwitchNode {
    char pad0[0x128];
    NiAVObject** children;
    char pad130[2];
    unsigned short childCount;
    char pad134[0x10];
    int index;
    char pad148[4];
    int revID;
    char pad150[8];
    unsigned int* revData;
    char pad160[2];
    unsigned short revCount;
    unsigned short revCapacity;
};

extern "C" void FUN_141b98cf0(SwitchNode* self, unsigned int i, NiPointer& spObject);

extern "C" void FUN_141ba7840(SwitchNode* self, unsigned int i, NiPointer& out)
{
    unsigned short* pCap = &self->revCapacity;
    unsigned short* pCnt = &self->revCount;
    self->revID = 1;
    if (i < self->childCount && i < self->revCount) {
        unsigned int id = self->revData[i];
        self->revData[i] = 0;
        if (id != 0)
            *pCap = (unsigned short)(*pCap - 1);
        unsigned short last = (unsigned short)(*pCnt - 1);
        if (i == last)
            *pCnt = (unsigned short)(*pCnt - 1);
    }

    NiPointer spObject;
    FUN_141b98cf0(self, i, spObject);

    if (self->index > -1) {
        if (self->index >= (int)self->childCount || self->children[(unsigned int)self->index] == 0)
            self->index = -1;
    }
    NiAVObject* oldOut = out.p;
    if (oldOut != spObject.p) {
        NiAVObject* newOut = spObject.p;
        if (newOut) _InterlockedIncrement(&newOut->refCount);
        out.p = newOut;
        ReleaseObj(oldOut);
    }
}
}   // namespace f4m_141ba7840

// @f4 0x141ba7960
namespace f4m_141ba7960 {
typedef uint64_t (*MemberCallback141ba7960_15)(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba7960_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141ba7960(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141ba7960_15*>(value41 + 0x200))(arg1, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141ba7960_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141ba7960

// @f4 0x141ba79a0
namespace f4m_141ba79a0 {
// Per-child reference bookkeeping kept inside NiSwitchNode at offset 0x150.
struct SwitchChildCounts {
    char reserved[8];
    int* counts;
    uint16_t count1;
    uint16_t active;
    uint16_t total;
    uint16_t bias;
};

// NiSwitchNode, virtual function slot 64.  src: RTTI (NiSwitchNode vtable at 0x142e15628);
// reasoned from the per-child counts array and the total-reference counter it maintains.
class NiSwitchNode {
    char reserved[0x14c];
public:
    int reentrant;
    SwitchChildCounts children;

    void clearChildCount(uint32_t index, uint64_t arg3, uint64_t arg4);
};

void FUN_140137090(void* counts, uint32_t count);
void FUN_141b98ee0(NiSwitchNode* node, uint32_t index, uint64_t arg3, uint64_t arg4);

void NiSwitchNode::clearChildCount(uint32_t index, uint64_t arg3, uint64_t arg4)
{
    SwitchChildCounts& kids = children;
    reentrant = 1;
    if (index >= kids.count1)
        FUN_140137090(&kids, index + kids.bias);
    if (index >= kids.active)
        kids.active = (uint16_t)(index + 1);
    else if (kids.counts[index] != 0)
        kids.total = (uint16_t)(kids.total - 1);
    kids.counts[index] = 0;
    FUN_141b98ee0(this, index, arg3, arg4);
}
}   // namespace f4m_141ba79a0

// @f4 0x141ba7a50
namespace f4m_141ba7a50 {
// src: reasoned layout. The culling process (bit 0 of +0x10 asks for controller callbacks).
struct SwitchCullingProcess {
    void* unk00;
    void* unk08;
    uint8_t flags;  // 10
};

// src: RTTI (.?AVNiAVObject@@) seen through its visibility callback, vtable slot 40.
class SwitchChild {
public:
    virtual ~SwitchChild();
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
    virtual void OnVisible(SwitchCullingProcess& culler);
};

// src: reasoned. One entry of the node's controller list (next at +0x40); vtable slot 42 is told about visibility.
class SwitchController {
public:
    virtual ~SwitchController();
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
    virtual void OnVisible(SwitchCullingProcess& culler);

    void* unk08[7];
    SwitchController* next;  // 40
};

// src: RTTI (.?AVNiSwitchNode@@) seen through the members this function reads; a separate stand-in name because
// another function of this file declares NiSwitchNode for AttachChild.
struct NiSwitchNodeView {
    void* vtable;
    void* unk08;
    void* unk10;
    SwitchController* controllers;  // 18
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
    SwitchChild** children;         // 128
    void* unk130;
    void* unk138;
    uint16_t switchFlags;           // 140
    uint16_t unk142;
    int32_t index;                  // 144
};

void FUN_141b99170(NiSwitchNodeView* node, SwitchCullingProcess& culler);  // NiNode::OnVisible

// src: modding community (NiAVObject::OnVisible, slot 40, overridden by NiSwitchNode) and RTTI. When only the active
// child is shown, tells the controllers (if asked) and then just that child; otherwise the plain node pass runs.
void OnVisible(NiSwitchNodeView* node, SwitchCullingProcess& culler)
{
    if (node->switchFlags & 1) {
        if (node->index >= 0) {
            if (culler.flags & 1) {
                for (SwitchController* controller = node->controllers; controller; controller = controller->next) {
                    controller->OnVisible(culler);
                }
            }
            SwitchChild* child = node->children[(uint32_t)node->index];
            if (child) {
                child->OnVisible(culler);
            }
        }
    } else {
        FUN_141b99170(node, culler);
    }
}
}   // namespace f4m_141ba7a50

// @f4 0x141ba7af0
namespace f4m_141ba7af0 {
// Updates a switch node in a downward pass: records whether this update is a selective one (flag bit 1) and the
// update time; a switch node that shows only its selected child (flag bit 0) updates its controllers, its world
// data and that child, then takes the child's world bound; otherwise it updates as a plain node.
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
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    unsigned char unknown008[0x8];
};

class NiUpdateData
{
public:
    float time;
    unsigned char unknown004[0xC];
    uint8_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0x90];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

class RevisionTable
{
public:
    void FUN_140136d80(int32_t index, uint32_t* revision);
};

// src: RTTI (NiSwitchNode); flags and index as the NIF format names them (NifTools nif.xml), the update time and
// revision fields in own words.
class NiSwitchNode : public NiAVObject
{
public:
    void FUN_141ba7af0(NiUpdateData& data, uint32_t updateFlags);
    void FUN_141b99210(NiUpdateData& data, uint32_t updateFlags);   // NiNode::UpdateDownwardPass, the base class's own

    unsigned char unknown0C0[0x60];
    NiTArray<NiAVObject*> m_children;    // src: F4SE NiNodes.h
    unsigned char unknown138[0x8];
    uint16_t flags;
    unsigned char unknown142[0x2];
    int32_t index;
    float lastUpdateTime;
    uint32_t revision;
    RevisionTable childRevisions;
};

void NiSwitchNode::FUN_141ba7af0(NiUpdateData& data, uint32_t updateFlags)
{
    if (data.flags & 1)
        flags |= 2;
    else
        flags &= ~2;
    lastUpdateTime = data.time;
    if (flags & 1)
    {
        ++revision;
        if (data.flags & 1)
        {
            for (NiTimeController* controller = controllers; controller; controller = controller->next)
                controller->unknown150(data);
        }
        UpdateWorldData(&data);
        int32_t selected = index;
        if (selected >= 0)
        {
            NiAVObject* child = m_children.m_data[static_cast<uint32_t>(selected)];
            if (child)
            {
                child->UpdateDownwardPass(data, updateFlags);
                childRevisions.FUN_140136d80(index, &revision);
                worldBound.SetCenterAndRadius(child->worldBound.center, child->worldBound.radius);
            }
        }
    }
    else
    {
        FUN_141b99210(data, updateFlags);
    }
}
}   // namespace f4m_141ba7af0

// @f4 0x141ba7c40
namespace f4m_141ba7c40 {
// Updates a switch node in a selective downward pass: records the update time; a switch node that shows only its
// selected child (switch flag bit 0) updates its controllers under its own flag bit 3, its world data when the update
// asks for it and flag bit 2 is set, and that child by the child's own update kind, then takes the child's world
// bound; otherwise it updates as a plain node.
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
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    unsigned char unknown008[0x8];
};

class NiUpdateData
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    bool IsFlagClear(uint32_t bit) const { return ((flags >> bit) & 1) ? false : true; }

    float time;
    unsigned char unknown004[0xC];
    uint32_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0x90];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
    unsigned char unknown0C0[0x48];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

class RevisionTable
{
public:
    void FUN_140136d80(int32_t index, uint32_t* revision);
};

// src: RTTI (NiSwitchNode); flags and index as the NIF format names them (NifTools nif.xml), the update time and
// revision fields in own words.
class NiSwitchNode : public NiAVObject
{
public:
    void FUN_141ba7c40(NiUpdateData& data, uint32_t updateFlags);
    void FUN_141b99400(NiUpdateData& data, uint32_t updateFlags);   // NiNode::UpdateSelectedDownwardPass, the base class's own

    unsigned char unknown110[0x10];
    NiTArray<NiAVObject*> m_children;    // src: F4SE NiNodes.h
    unsigned char unknown138[0x8];
    uint16_t switchFlags;
    unsigned char unknown142[0x2];
    int32_t index;
    float lastUpdateTime;
    uint32_t revision;
    RevisionTable childRevisions;
};

void NiSwitchNode::FUN_141ba7c40(NiUpdateData& data, uint32_t updateFlags)
{
    lastUpdateTime = data.time;
    if (switchFlags & 1)
    {
        ++revision;
        bool selective = (data.flags & 1) != 0;
        if (TestFlag(3))
            data.flags |= 1;
        else
            data.flags &= ~1;
        if (data.flags & 1)
        {
            for (NiTimeController* controller = controllers; controller; controller = controller->next)
                controller->unknown150(data);
        }
        if (selective)
            data.flags |= 1;
        else
            data.flags &= ~1;
        if (data.IsFlagClear(1) && TestFlag(2))
            UpdateWorldData(&data);
        int32_t selected = index;
        if (selected >= 0)
        {
            NiAVObject* child = m_children.m_data[static_cast<uint32_t>(selected)];
            if (child)
            {
                if (child->TestFlag(1))
                {
                    if (child->TestFlag(4))
                        child->UpdateRigidDownwardPass(data, updateFlags);
                    else
                        child->UpdateSelectedDownwardPass(data, updateFlags);
                }
                childRevisions.FUN_140136d80(index, &revision);
                worldBound.SetCenterAndRadius(child->worldBound.center, child->worldBound.radius);
            }
        }
    }
    else
    {
        FUN_141b99400(data, updateFlags);
    }
}
}   // namespace f4m_141ba7c40

// @f4 0x141ba7dd0
namespace f4m_141ba7dd0 {
// Updates a switch node in a rigid downward pass: records the update time; a switch node that shows only its
// selected child (switch flag bit 0) updates its controllers under its own flag bit 3, its world data and that child
// (when the child takes part, its flag bit 1), then takes the child's world bound; otherwise it updates as a plain
// node.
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
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    unsigned char unknown008[0x8];
};

class NiUpdateData
{
public:
    float time;
    unsigned char unknown004[0xC];
    uint32_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0x90];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
    unsigned char unknown0C0[0x48];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

class RevisionTable
{
public:
    void FUN_140136d80(int32_t index, uint32_t* revision);
};

// src: RTTI (NiSwitchNode); flags and index as the NIF format names them (NifTools nif.xml), the update time and
// revision fields in own words.
class NiSwitchNode : public NiAVObject
{
public:
    void FUN_141ba7dd0(NiUpdateData& data, uint32_t updateFlags);
    void FUN_141b997a0(NiUpdateData& data, uint32_t updateFlags);   // NiNode::UpdateRigidDownwardPass, the base class's own

    unsigned char unknown110[0x10];
    NiTArray<NiAVObject*> m_children;    // src: F4SE NiNodes.h
    unsigned char unknown138[0x8];
    uint16_t switchFlags;
    unsigned char unknown142[0x2];
    int32_t index;
    float lastUpdateTime;
    uint32_t revision;
    RevisionTable childRevisions;
};

void NiSwitchNode::FUN_141ba7dd0(NiUpdateData& data, uint32_t updateFlags)
{
    lastUpdateTime = data.time;
    if (switchFlags & 1)
    {
        ++revision;
        bool selective = (data.flags & 1) != 0;
        if (TestFlag(3))
            data.flags |= 1;
        else
            data.flags &= ~1;
        if (data.flags & 1)
        {
            for (NiTimeController* controller = controllers; controller; controller = controller->next)
                controller->unknown150(data);
        }
        if (selective)
            data.flags |= 1;
        else
            data.flags &= ~1;
        UpdateWorldData(&data);
        int32_t selected = index;
        if (selected >= 0)
        {
            NiAVObject* child = m_children.m_data[static_cast<uint32_t>(selected)];
            if (child)
            {
                if (child->TestFlag(1))
                    child->UpdateRigidDownwardPass(data, updateFlags);
                childRevisions.FUN_140136d80(index, &revision);
                worldBound.SetCenterAndRadius(child->worldBound.center, child->worldBound.radius);
            }
        }
    }
    else
    {
        FUN_141b997a0(data, updateFlags);
    }
}
}   // namespace f4m_141ba7dd0

// @f4 0x141ba7f30
namespace f4m_141ba7f30 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct SceneBound
{
    Point3 center;
    float radius;

    void CopyFrom(const SceneBound& other)
    {
        const float newRadius = other.radius;
        center = other.center;
        radius = newRadius;
    }
};

struct SceneObject
{
    unsigned char objectState[0xb0];
    SceneBound worldBound;
};

struct NiSwitchNode : SceneObject
{
    unsigned char nodeState[0x68];
    SceneObject** children;
    uint32_t childCapacity;
    uint32_t childCount;
    uint64_t childStorageState;
    uint32_t switchFlags;
    int32_t activeChild;
};

void FUN_141b996a0(NiSwitchNode* node);

void FUN_141ba7f30(NiSwitchNode* node)
{
    if (node->switchFlags & 1)
    {
        SceneObject* child = node->activeChild >= 0 ? node->children[static_cast<uint32_t>(node->activeChild)] : 0;
        if (child)
            node->worldBound.CopyFrom(child->worldBound);
        else
            node->worldBound.radius = 0.0f;
    }
    else
        return FUN_141b996a0(node);
}
}   // namespace f4m_141ba7f30

// @f4 0x141ba7fb0
namespace f4m_141ba7fb0 {
struct UpdateTarget;
struct UpdateOptions
{
    float weight;
    void* context;
    uint32_t enabled;
    uint32_t startOffset;
    uint32_t endOffset;
};

struct Animation;
struct AnimationDispatch
{
    void (*baseMethods[48])();
    void (*update)(Animation*, const UpdateOptions*, bool);
};

struct Animation
{
    AnimationDispatch* dispatch;
};

struct VersionArray
{
    void* allocator;
    uint32_t* values;
};

struct AnimationController
{
    unsigned char inheritedState[0x128];
    Animation** animations;
    uint64_t animationCapacity;
    uint64_t animationCount;
    uint16_t flags;
    int32_t activeIndex;
    float weight;
    uint32_t version;
    VersionArray versions;
};

void FUN_140136d80(VersionArray* versions, uint32_t index, const uint32_t& version);
void FUN_141ba4740(Animation* animation, UpdateTarget* target);

void FUN_141ba7fb0(AnimationController* controller, UpdateTarget* target)
{
    uint32_t index = controller->activeIndex;
    if (static_cast<int32_t>(index) < 0)
        return;

    Animation* animation = controller->animations[index];
    if (!animation)
        return;

    if (controller->versions.values[index] != controller->version)
    {
        FUN_140136d80(&controller->versions, index, controller->version);
        UpdateOptions options;
        options.weight = controller->weight;
        options.context = 0;
        options.enabled = (controller->flags & 2) ? true : false;
        options.startOffset = 0;
        options.endOffset = 0;
        animation->dispatch->update(animation, &options, false);
    }
    FUN_141ba4740(animation, target);
}
}   // namespace f4m_141ba7fb0
