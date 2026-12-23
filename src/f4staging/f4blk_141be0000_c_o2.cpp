// src/f4staging/f4blk_141be0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x141bec4e0
namespace f4m_141bec4e0 {
// src: PC_PDB_2019 0x141bec4e0

extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct BoxData
{
    NiPoint3 m_kCenter;     // 0x00
    float m_afAxes[8];      // 0x0c
    unsigned int m_uiUnk2c;      // 0x2c
    unsigned char m_abUnk30[8];  // 0x30
    unsigned int m_uiUnk38;      // 0x38
};

class NiBoxBV
{
public:
    NiBoxBV(const NiBoxBV& arOther);

    virtual void Unused();

private:
    BoxData m_kData;
};

NiBoxBV::NiBoxBV(const NiBoxBV& arOther)
{
    m_kData.m_kCenter.x = DAT_145c08da0;
    m_kData.m_kCenter.y = DAT_145c08da4;
    m_kData.m_kCenter.z = DAT_145c08da8;
    for (int i = 0; i < 8; ++i)
        m_kData.m_afAxes[i] = 0.0f;
    m_kData.m_uiUnk2c = 0;
    *(unsigned __int64*)&m_kData.m_abUnk30[0] = 0;
    m_kData.m_uiUnk38 = 0;

    m_kData = arOther.m_kData;
}
}   // namespace f4m_141bec4e0

// @f4 0x141bec590
namespace f4m_141bec590 {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* FUN_141bec590(Object* apThis)
{
	apThis->f0 = DAT_145c08da0;
	apThis->f4 = DAT_145c08da4;
	apThis->f8 = DAT_145c08da8;
	apThis->fc = DAT_145c08da0;
	float v0 = DAT_145c08da4;
	apThis->f10 = v0;
	apThis->f14 = DAT_145c08da8;
	return apThis;
}
}   // namespace f4m_141bec590

// @f4 0x141bec5f0
namespace f4m_141bec5f0 {
// The destructor of NiBoundingVolume: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

NiBoundingVolume::~NiBoundingVolume()
{
}
}   // namespace f4m_141bec5f0

// @f4 0x141bec600
namespace f4m_141bec600 {
extern void* DAT_142e1bf18[];

void FUN_141bec600(void** apObject)
{
	*apObject = DAT_142e1bf18;
}
}   // namespace f4m_141bec600

// @f4 0x141bec610
namespace f4m_141bec610 {
void FUN_141bfbc90();

void FUN_141bec610(void)
{
    FUN_141bfbc90();
    return;
}
}   // namespace f4m_141bec610

// @f4 0x141bec620
namespace f4m_141bec620 {
void FUN_141bfbc90();

void FUN_141bec620(void)
{
    FUN_141bfbc90();
    return;
}
}   // namespace f4m_141bec620

// @f4 0x141bec630
namespace f4m_141bec630 {
extern void* DAT_142e1bf18[];

void FUN_141bec630(void** apObject)
{
	*apObject = DAT_142e1bf18;
}
}   // namespace f4m_141bec630

// @f4 0x141bec640
namespace f4m_141bec640 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};



Object* FUN_141bec640(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	return apThis;
}
}   // namespace f4m_141bec640

// @f4 0x141bec6a0
namespace f4m_141bec6a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* FUN_141bec6a0(unsigned int flags);
};

void* NiBoundingVolume::FUN_141bec6a0(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bec6a0

// @f4 0x141bec6f0
namespace f4m_141bec6f0 {
extern const unsigned char DAT_142e1bf18[];  // NiBoundingVolume vftable
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

extern void FUN_141b0f450(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// NiBoxBV::`scalar deleting destructor'  // src: PDB 1.10.155
void *NiBoxBV_ScalarDeletingDestructor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = DAT_142e1bf18;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_141bec6f0

// @f4 0x141bec740
namespace f4m_141bec740 {
class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;
extern const NiPoint3 DAT_1438487a0;
extern const NiPoint3 DAT_1438487b0;
extern const NiPoint3 DAT_1438487c0;
extern const NiPoint3 DAT_1438487d0;

class NiBox {
public:
    NiBox() : center(DAT_145c08da0), axes()
    {
        const uint64_t zero = 0;
        memcpy(extents.components, &zero, sizeof(zero));
        extents.components[2] = 0.0f;
    }

    NiPoint3 center;
    struct { float vectors[3][3]; } axes;
    struct { float components[3]; } extents;
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual NiBoundingVolume* Create() const = 0;
};

class NiBoxBV : public NiBoundingVolume {
public:
    __forceinline NiBoxBV() throw()
    {
        box.center = DAT_145c08da0;
        box.extents.components[0] = DAT_1438487d0.x;
        box.extents.components[1] = DAT_1438487d0.y;
        box.extents.components[2] = DAT_1438487d0.z;
        CopyAxis(box.axes.vectors[0], DAT_1438487a0);
        CopyAxis(box.axes.vectors[1], DAT_1438487b0);
        CopyAxis(box.axes.vectors[2], DAT_1438487c0);
    }

    virtual ~NiBoxBV();
    virtual NiBoundingVolume* Create() const;

private:
    static void CopyAxis(float (&axis)[3], const NiPoint3& source)
    {
        axis[0] = source.x;
        axis[1] = source.y;
        axis[2] = source.z;
    }

    NiBox box;
};

// src: PC_PDB_2019 0x141bec740
NiBoundingVolume* NiBoxBV::Create() const
{
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(NiBoxBV), 0, false);
    return storage ? new (storage) NiBoxBV : 0;
}
}   // namespace f4m_141bec740

// @f4 0x141beca10
namespace f4m_141beca10 {
int FUN_141beca10()
{
    return -1;
}
}   // namespace f4m_141beca10

// @f4 0x141beca20
namespace f4m_141beca20 {
class NiBoxBV;

unsigned int FUN_141beca20(const NiBoxBV*)
{
    return 1u;
}
}   // namespace f4m_141beca20

// @f4 0x141beca30
namespace f4m_141beca30 {
class NiBoundingVolume;

int FUN_141beca30(const NiBoundingVolume*)
{
    return 0;
}
}   // namespace f4m_141beca30

// @f4 0x141beca40
namespace f4m_141beca40 {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// A heap-allocated 64-byte object built from two scalars and two points, then initialised with its owner.
class PointPairObject
{
public:
    virtual void Init(void* owner);
};

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned);
PointPairObject* FUN_141becc40(void* memory, float scaleA, float scaleB, const NiPoint3& offset, const NiPoint3& direction);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern NiPoint3 DAT_1438487a0;
extern NiPoint3 DAT_145c08da0;

// src: reasoned name (allocates and constructs the object with unit scales, then initialises it with the owner)
PointPairObject* FUN_141beca40(void* owner)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false);
    PointPairObject* object;
    if (memory) {
        NiPoint3 direction = DAT_1438487a0;
        NiPoint3 offset = DAT_145c08da0;
        object = FUN_141becc40(memory, 1.0f, 1.0f, offset, direction);
    } else {
        object = nullptr;
    }
    object->Init(owner);
    return object;
}
}   // namespace f4m_141beca40

// @f4 0x141becb20
namespace f4m_141becb20 {
uint64_t FUN_141bf3570();
uint64_t FUN_141b8f960(uint64_t, uint64_t);
class DispatchInterface141becb20_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141becb20_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141bee2e0(uint64_t);

uint64_t FUN_141becb20(uint64_t arg1, uint64_t arg2)
{
    FUN_141bf3570();
    FUN_141b8f960(arg1 + 0x8, arg2);
    FUN_141b8f960(arg1 + 0x14, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141becb20_49*>(value4)->Invoke(arg1 + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141becb20_67*>(value8)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult5);
    return FUN_141bee2e0(arg1);
}
}   // namespace f4m_141becb20

// @f4 0x141becbb0
namespace f4m_141becbb0 {
// The binary stream a save writes through.  src: reasoned name
struct SaveStream;

struct SaveStreamVtbl {
    void* pUnk00[6];  // 0x00
    size_t (*Write)(SaveStream* apStream, const void* apData, uint32_t aSize);  // 0x30
};

struct SaveStream {
    SaveStreamVtbl* vtbl;  // 0x00
    size_t position;       // 0x08
};

// The writer handed to a save.  src: reasoned name
struct SaveWriter {
    unsigned char unknown00[0x3a0];
    SaveStream* stream;  // +0x3a0
};

// A capsule bounding volume and its base class.  src: RTTI (NiCapsuleBV)
struct NiCapsuleBV {
    unsigned char unknown00[0x08];
    float vector1[3];    // +0x08
    float vector2[3];    // +0x14
    uint32_t value20;    // +0x20
    unsigned char pad24[0x18];
    uint32_t value3c;    // +0x3c
};

extern "C" void FUN_141bf3580(NiCapsuleBV* apSelf, SaveWriter* apWriter);
extern "C" void FUN_141b8f9f0(float* apVector, SaveWriter* apWriter);

inline void SaveWriter_Write(SaveWriter* apWriter, const void* apData, uint32_t aSize)
{
    SaveStream* stream = apWriter->stream;
    stream->position += stream->vtbl->Write(stream, apData, aSize);
}

// Saves the capsule: the base record, the two capsule vectors and two scalars.
// src: reasoned name
void NiCapsuleBV_Save(NiCapsuleBV* self, SaveWriter* apWriter)
{
    FUN_141bf3580(self, apWriter);
    FUN_141b8f9f0(self->vector1, apWriter);
    FUN_141b8f9f0(self->vector2, apWriter);
    SaveWriter_Write(apWriter, &self->value20, 4);
    SaveWriter_Write(apWriter, &self->value3c, 4);
}
}   // namespace f4m_141becbb0

// @f4 0x141bece80
namespace f4m_141bece80 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x18];
	unsigned int u3c;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x18];
	unsigned int u3c;
};

void FUN_141bee2e0();

void FUN_141bece80(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u3c = apArg1->u3c;
	FUN_141bee2e0();
}
}   // namespace f4m_141bece80

// @f4 0x141becec0
namespace f4m_141becec0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141bedfa0(void*, void*);

void FUN_141becec0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 64, 0, 0);
    if (result != 0) {
        FUN_141bedfa0(result, object);
    }
}
}   // namespace f4m_141becec0

// @f4 0x141becf20
namespace f4m_141becf20 {
// Two bounding volumes are the same when the other is also a capsule volume and its capsule equals this one's.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the volume types and fields as the NIF format names them
// (NifTools nif.xml: BoundVolumeType, BoundingVolume), virtual slots no allowed source names by their offset.
class CapsuleBV
{
public:
    bool FUN_141bfe310(const CapsuleBV& other) const;   // compares the two capsulees
};

// src: RTTI (NiBoundingVolume)
class NiBoundingVolume
{
public:
    enum
    {
        kBoxBV = 1,
        kCapsuleBV = 2
    };

    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual int unknownVirtual018() const;   // the volume's type
};

// src: RTTI (NiCapsuleBV)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    bool FUN_141becf20(const NiBoundingVolume& volume) const;

    unsigned char unknown008[0x1C];
    CapsuleBV capsule;
};

bool NiCapsuleBV::FUN_141becf20(const NiBoundingVolume& volume) const
{
    return volume.unknownVirtual018() == kCapsuleBV && static_cast<const NiCapsuleBV&>(volume).capsule.FUN_141bfe310(capsule);
}
}   // namespace f4m_141becf20

// @f4 0x141becf70
namespace f4m_141becf70 {
class Object_141becf70 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9. Name unknown.
bool FUN_141becf70(Object_141becf70* object)
{
    return !object->Slot09();
}
}   // namespace f4m_141becf70
