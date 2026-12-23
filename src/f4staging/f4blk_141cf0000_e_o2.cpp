// src/f4staging/f4blk_141cf0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141cfe0d0
namespace f4m_141cfe0d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e34678[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141cfe0d0();
};
// Base class constructor.
void FUN_141c65180(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141cfe0d0()
{
    FUN_141c65180(this);
    vftable = DAT_142e34678;
    return this;
}
}   // namespace f4m_141cfe0d0

// @f4 0x141cfe100
namespace f4m_141cfe100 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfde40();

void FUN_141cfe100(void)
{
    FUN_141cfde40();
    return;
}
}   // namespace f4m_141cfe100

// @f4 0x141cfe120
namespace f4m_141cfe120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141cfe120(void* apArg1, int apArg2)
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
}   // namespace f4m_141cfe120

// @f4 0x141cfe180
namespace f4m_141cfe180 {
struct NiRTTI;
extern const NiRTTI DAT_14609bf08;

class BSPSysSubTexModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysSubTexModifier::GetRTTI() const
{
    return &DAT_14609bf08;
}
}   // namespace f4m_141cfe180

// @f4 0x141cfe280
namespace f4m_141cfe280 {
uint64_t FUN_141c64e00();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cfe280_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141cfe280(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64e00();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value211 == value251)) {
        if (!(value251 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value251)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x30) = value251;
        if (!(value211 == 0)) {
            const uint32_t atomicValue521 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value211)->value));
            if (!(atomicValue521 != 0)) {
                const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value211);
                reinterpret_cast<DispatchInterface141cfe280_3d*>(value211)->Invoke();
            }
        }
    }
}
}   // namespace f4m_141cfe280

// @f4 0x141cfe2e0
namespace f4m_141cfe2e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141c64e40(void*, void*);
Object2* FUN_141d094b0(void*);
void FUN_141d09600(void*, void*);

void FUN_141cfe2e0(Object* apArg1, void* apArg2)
{
    FUN_141c64e40(apArg1, apArg2);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0);
    Object2* value5 = (Object2*)result3;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)FUN_141d094b0(result3);
        value5 = result4;
    }
    if ((void*)apArg1->m30 != (void*)value5)
    {
        Object3* value7 = apArg1->m30;
        if (value5 != 0)
        {
            void* value6 = apArg1->m30;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (Object3*)value6;
        }
        apArg1->m30 = (Object3*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m8);
            if (count0 == 0)
            {
                value7->vf1();
            }
        }
    }
    FUN_141d09600(apArg1->m30, apArg2);
}
}   // namespace f4m_141cfe2e0

// @f4 0x141cfe380
namespace f4m_141cfe380 {
void FUN_141c64ee0();

void FUN_141cfe380(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141cfe380

// @f4 0x141cfe390
namespace f4m_141cfe390 {
void FUN_141c64f10();

void FUN_141cfe390(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141cfe390

// @f4 0x141cfe3a0
namespace f4m_141cfe3a0 {
// The effect modifier that owns the emitter this virtual slot forwards to.
// src: RTTI (BSPSysScaleModifier, virtual function slot 30)
struct BSPSysScaleModifier {
    char pad00[0x30];  // +0x00
    void* emitter;     // +0x30
};

// Sets up the modifier from its creation data.  src: reasoned name
extern "C" void FUN_141c64f60(BSPSysScaleModifier* self, void* data);

// Forwards the creation data to the modifier's emitter.  src: reasoned name
extern "C" void FUN_141d096d0(void* emitter, void* data);

// Initialises the scale modifier.  src: reasoned name
void InitializeScaleModifier(BSPSysScaleModifier* self, void* data)
{
    FUN_141c64f60(self, data);
    FUN_141d096d0(self->emitter, data);
}
}   // namespace f4m_141cfe3a0

// @f4 0x141cfe3e0
namespace f4m_141cfe3e0 {
extern uint64_t FUN_141c64ff0(void);

uint8_t FUN_141cfe3e0(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = FUN_141c64ff0();
  if ((char)value1 == '\0') {
    return (uint8_t)(value1);
  }
  return (*(int64_t *)(argument2 + 0x30) == *(int64_t *)(argument1 + 0x30));
}
}   // namespace f4m_141cfe3e0

// @f4 0x141cfe420
namespace f4m_141cfe420 {
// BSPSysScaleModifier::CreateObject  // src: PDB 1.10.155
// Creates a scale modifier through the game's memory manager.

extern unsigned DAT_1467347b4;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;    // thread-local memory-manager marker  // src: PDB 1.10.155

extern const unsigned char DAT_142e347e8[];     // BSPSysScaleModifier vftable  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];           // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                  // MemoryManager init fence  // src: PDB 1.10.155

void FUN_141b0f450(unsigned char* buffer, unsigned* fence);              // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void FUN_141c65180(void* object);                                        // NiPSysModifier::NiPSysModifier  // src: PDB 1.10.155

struct BSPSysScaleModifier
{
    const void* volatile vftable;       // 0x00
    char pad[0x28];                     // 0x08
    void* volatile tableCurveObject;    // 0x30  NiPointer<BSTableCurve>::m_pObject
};

// Saves the thread-local memory-manager marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3b; }
};

void* FUN_141cfe420()
{
    Marker marker;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    BSPSysScaleModifier* object = (BSPSysScaleModifier*)FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (object != nullptr)
    {
        FUN_141c65180(object);
        object->vftable = DAT_142e347e8;
        object->tableCurveObject = nullptr;
        DAT_146a8c9c0 = marker.saved;
        return object;
    }

    DAT_146a8c9c0 = marker.saved;
    return object;
}
}   // namespace f4m_141cfe420

// @f4 0x141cfe4e0
namespace f4m_141cfe4e0 {
extern uint8_t DAT_142e347e8[];
uint64_t FUN_141b41d40(uint64_t);
void FUN_141c651d0(uint64_t, uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

uint64_t * FUN_141cfe4e0(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  value1 = FUN_141b41d40((uint64_t)(auStackX_8));
  FUN_141c651d0((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(3000));
  FUN_141b41e60((uint64_t)(auStackX_8));
  *argument1 = (uint64_t)DAT_142e347e8;
  argument1[6] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  return argument1;
}
}   // namespace f4m_141cfe4e0

// @f4 0x141cfe540
namespace f4m_141cfe540 {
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

// src: RTTI (??_7BSPSysScaleModifier@@6B@ at DAT_142e347e8, the vtable this teardown installs).
extern const void* DAT_142e347e8;

// A BSPSysScaleModifier: the base part (torn down by FUN_141c65250) up to +0x30, then a reference-counted pointer of its own.
struct BSPSysScaleModifier
{
	const void* m_vtable;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	NiPointer<NiRefObject> m_object30;  // 30

	void* FUN_141cfe540();
	void* FUN_141c65250();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x30 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* BSPSysScaleModifier::FUN_141cfe540()
{
	m_vtable = &DAT_142e347e8;
	NiRefObject* old = m_object30.m_object;
	if (old) {
		m_object30.m_object = 0;
		old->DecRefCount();
	}
	m_object30.Release();
	return FUN_141c65250();
}
}   // namespace f4m_141cfe540

// @f4 0x141cfe5b0
namespace f4m_141cfe5b0 {
// src: reasoned layout. One particle of a particle system (32 bytes): its age and life span.
struct ParticleRecord {
    float unk00;
    float unk04;
    float unk08;
    float age;       // 0C
    float lifeSpan;  // 10
    float unk14;
    float unk18;
    float unk1C;
};

// src: reasoned layout. The particle data a modifier updates.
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
    float* sizes;               // 50
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    ParticleRecord* particles;  // 90
};

class BSScaleCurve;
float FUN_141d09570(BSScaleCurve* curve, float time);  // samples the scale curve

// src: RTTI (.?AVBSPSysScaleModifier@@); fields from this function
class BSPSysScaleModifier {
public:
    virtual ~BSPSysScaleModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSScaleCurve* scales;  // 30
};

// src: RTTI (slot 40 of BSPSysScaleModifier's vtable) and a reasoned name. Sets every active particle's size from the
// scale curve at the particle's relative age.
bool Update(BSPSysScaleModifier* modifier, float time, ParticleData* data)
{
    float* sizes = data->sizes;
    if (sizes) {
        uint32_t count = data->activeCount;
        for (uint32_t i = 0; i < count; ++i) {
            const ParticleRecord& particle = data->particles[i];
            sizes[i] = FUN_141d09570(modifier->scales, particle.age / particle.lifeSpan);
        }
    }
    return true;
}
}   // namespace f4m_141cfe5b0

// @f4 0x141cfe650
namespace f4m_141cfe650 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142e347e8[];
void FUN_141c65180(Object* apThis);

Object* FUN_141cfe650(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e347e8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141cfe650

// @f4 0x141cfe680
namespace f4m_141cfe680 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfe420();

void FUN_141cfe680(void)
{
    FUN_141cfe420();
    return;
}
}   // namespace f4m_141cfe680

// @f4 0x141cfe6d0
namespace f4m_141cfe6d0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141cfe6d0(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141cfe6d0

// @f4 0x141cfe710
namespace f4m_141cfe710 {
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
RefCell42a* FUN_141cfe710(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141cfe710

// @f4 0x141cfe770
namespace f4m_141cfe770 {
extern "C" const void* const DAT_142e347e8[];
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

struct RefCountedHandle_141cfe770
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                            
};

struct ScaleModifier_141cfe770
{
    const void* const* vtable;                
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint64_t unk18;                           
    uint64_t unk20;                           
    uint64_t unk28;                           
    RefCountedHandle_141cfe770* unk30;        
};

extern "C" void FUN_141c65250(ScaleModifier_141cfe770* object);
void FUN_141b0f450(void*, int*);
extern "C" void FUN_141b0f2e0(uint64_t* heap, ScaleModifier_141cfe770* object, int mode);

void* FUN_141cfe770(ScaleModifier_141cfe770* object, uint32_t flags)
{
    object->vtable = DAT_142e347e8;

    RefCountedHandle_141cfe770* handle = object->unk30;
    if (handle)
    {
        object->unk30 = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->unk30;
    if (handle)
    {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    FUN_141c65250(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<uint64_t*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<uint64_t*>(&DAT_1438cc980), object, 0);
    }

    return object;
}
}   // namespace f4m_141cfe770

// @f4 0x141cfe820
namespace f4m_141cfe820 {
struct NiRTTI;
extern const NiRTTI DAT_14609bf18;

class BSPSysScaleModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysScaleModifier::GetRTTI() const
{
    return &DAT_14609bf18;
}
}   // namespace f4m_141cfe820

// @f4 0x141cfe830
namespace f4m_141cfe830 {
// FUN_141cfe830: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141cfe830 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141cfe830 {
    uint64_t unk00;  // 00

    void FUN_141cfe830(Inner_141cfe830* a_object);
};

void Object_141cfe830::FUN_141cfe830(Inner_141cfe830* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141cfe830

// @f4 0x141cfe9e0
namespace f4m_141cfe9e0 {
extern const float DAT_142e34af8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class NiStream;

class NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);
    uint8_t pad8[0x40];
};

class NiBinaryStream
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

struct NiStreamLocal
{
    uint8_t pad0[0x398];
    NiBinaryStream* stream;
};

class BSLagBoneController : public NiTimeController
{
public:
    virtual void LoadBinary(NiStream& arStream);

    uint8_t pad48[0x1c];
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};

// src: PC_PDB_2019 0x141cfe9e0
void BSLagBoneController::LoadBinary(NiStream& arStream)
{
    struct SavedContext { uint32_t previousState; };
    SavedContext saved;
    saved.previousState = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x74;

    NiTimeController::LoadBinary(arStream);

    NiBinaryStream* stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fLinVelocity, 4);

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fRotVelocity, 4);

    float minimum = DAT_142e34af8;
    fRotVelocity = fRotVelocity > minimum ? minimum : fRotVelocity;

    stream = ((NiStreamLocal*)&arStream)->stream;
    stream->unk08 += stream->Read(&fMaxDistance, 4);

    DAT_146a8c9c0 = saved.previousState;
}
}   // namespace f4m_141cfe9e0

// @f4 0x141cfead0
namespace f4m_141cfead0 {
void FUN_141ba6680(void*);
void FUN_141cff370(void*);

void FUN_141cfead0(void* apArg1)
{
    FUN_141ba6680(apArg1);
    FUN_141cff370(apArg1);
}
}   // namespace f4m_141cfead0

// @f4 0x141cfeb00
namespace f4m_141cfeb00 {
void FUN_141ba66e0();

void FUN_141cfeb00(void)
{
    FUN_141ba66e0();
    return;
}
}   // namespace f4m_141cfeb00

// @f4 0x141cfeb10
namespace f4m_141cfeb10 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLagBoneController@@); the fields this function streams
struct BSLagBoneControllerStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint32_t value64;  // 64
    uint32_t value68;  // 68
    uint32_t value6C;  // 6C
};

void FUN_141ba6730(BSLagBoneControllerStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLagBoneController) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(BSLagBoneControllerStreamView* object, PairStream& stream)
{
    FUN_141ba6730(object, stream);
    PairSaveBinary(stream, object->value64);
    PairSaveBinary(stream, object->value68);
    PairSaveBinary(stream, object->value6C);
}
}   // namespace f4m_141cfeb10

// @f4 0x141cfec90
namespace f4m_141cfec90 {
// src: modding community (NiQuaternion)
struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
};

extern NiQuaternion DAT_143848c00; // NiQuaternion::IDENTITY
extern float DAT_145c08da0;        // NiPoint3::ZERO
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class BSLagBoneController;
void FUN_141ba68d0(BSLagBoneController* controller) throw(); // base class constructor (NiTimeController)

// src: RTTI
class BSLagBoneController
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and members.
    BSLagBoneController() : lastRotation(DAT_143848c00)
    {
        lastPosition[0] = DAT_145c08da0;
        lastPosition[1] = DAT_145c08da4;
        lastPosition[2] = DAT_145c08da8;
        linearVelocity = 10.0f;
        maxDistance = 1.57f;
        rotationalVelocity = -1.0f;
    }
    virtual void unk00();

    BSLagBoneController* FUN_141cfec90();

    uint8_t      unk08[0x40];
    NiQuaternion lastRotation;      // 0x48
    float        lastPosition[3];   // 0x58
    float        linearVelocity;    // 0x64
    float        maxDistance;       // 0x68
    float        rotationalVelocity; // 0x6C
};

// Constructor.
BSLagBoneController* BSLagBoneController::FUN_141cfec90()
{
    FUN_141ba68d0(this);
    this->BSLagBoneController::BSLagBoneController();
    return this;
}
}   // namespace f4m_141cfec90
