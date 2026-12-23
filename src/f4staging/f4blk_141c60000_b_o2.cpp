// src/f4staging/f4blk_141c60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <type_traits>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c6b210
namespace f4m_141c6b210 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.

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

struct Owner_141c6b210 {
    char pad00[0x30];
    NiObject* field;   // +0x30
};

void FUN_141c6b210(Owner_141c6b210* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c6b210* dest = (Owner_141c6b210*)clone;
    NiObject* fieldClone;
    bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
    dest->field = cloned ? fieldClone : self->field;
}
}   // namespace f4m_141c6b210

// @f4 0x141c6b320
namespace f4m_141c6b320 {
// The engine modifier constructor this type derives from.  src: reasoned name
extern "C" void FUN_141c65180(void* self);

// The vtable of NiPSysBombModifier.  src: RTTI
extern "C" char DAT_142e289a8[];

// The unit-X components.  src: reasoned name
extern "C" const float DAT_1438487a0[];

// A particle-system bomb modifier.  src: reasoned name
struct NiPSysBombModifier {
    void* vtable;       // +0x00
    char pad08[0x28];   // +0x08
    void* target;       // +0x30
    float positionX;    // +0x38
    float positionY;    // +0x3c
    float positionZ;    // +0x40
    float radius;       // +0x44
    float strength;     // +0x48
    int32_t decayType;  // +0x4c
    int32_t symmType;   // +0x50
};

// Builds a bomb modifier with its default position and no target.  src: reasoned name
NiPSysBombModifier* BuildBombModifier(NiPSysBombModifier* self)
{
    FUN_141c65180(self);
    self->vtable = DAT_142e289a8;
    self->target = NULL;
    float* position = &self->positionX;
    position[0] = DAT_1438487a0[0];
    position[1] = DAT_1438487a0[1];
    position[2] = DAT_1438487a0[2];
    self->radius = 0.0f;
    self->strength = 0.0f;
    self->decayType = 0;
    self->symmType = 0;
    return self;
}
}   // namespace f4m_141c6b320

// @f4 0x141c6b380
namespace f4m_141c6b380 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6aa80();

void FUN_141c6b380(void)
{
    FUN_141c6aa80();
    return;
}
}   // namespace f4m_141c6b380

// @f4 0x141c6b390
namespace f4m_141c6b390 {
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

void FUN_141c6b390(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c6b390

// @f4 0x141c6b3b0
namespace f4m_141c6b3b0 {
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

void FUN_141c6b3b0(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c6b3b0

// @f4 0x141c6b3d0
namespace f4m_141c6b3d0 {
struct PositionTrackingStream141c6b3d0 {
    typedef size_t (*Transfer)(PositionTrackingStream141c6b3d0*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c6b3d0(PositionTrackingStream141c6b3d0* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c6b3d0

// @f4 0x141c6b3f0
namespace f4m_141c6b3f0 {
struct PositionTrackingStream141c6b3f0 {
    typedef size_t (*Transfer)(PositionTrackingStream141c6b3f0*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c6b3f0(PositionTrackingStream141c6b3f0* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c6b3f0

// @f4 0x141c6b410
namespace f4m_141c6b410 {
struct DataStream {
    virtual ~DataStream();
    virtual bool IsOpen() const;
    virtual bool Seek(size_t position);
    virtual size_t GetLength() const;
    virtual void Flush();
    virtual size_t Read(void* buffer, uint32_t bytes);

    size_t position;
};

struct DataReader {
    std::aligned_storage<0x398, 8>::type readerState;
    DataStream* stream;

    void FUN_141c6b410(uint32_t* value);
};

void DataReader::FUN_141c6b410(uint32_t* value)
{
    DataStream* input = stream;
    input->position += input->Read(value, sizeof(*value));
}
}   // namespace f4m_141c6b410

// @f4 0x141c6b440
namespace f4m_141c6b440 {
// A data stream that reads through a virtual function and tracks its position.
struct Stream141c6b440 {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t position;
};

struct Reader141c6b440 {
    uint8_t unk000[0x398];
    Stream141c6b440* stream;

    void FUN_141c6b440(void* value);
};

// Reads a 4-byte value from the stream and advances its position by the amount read.
void Reader141c6b440::FUN_141c6b440(void* value)
{
    Stream141c6b440* source = stream;
    source->position += source->Read(value, 4);
}
}   // namespace f4m_141c6b440

// @f4 0x141c6b470
namespace f4m_141c6b470 {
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

void FUN_141c6b470(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c6b470

// @f4 0x141c6b4a0
namespace f4m_141c6b4a0 {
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

void FUN_141c6b4a0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c6b4a0

// @f4 0x141c6b4e0
namespace f4m_141c6b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c6b4e0(void* apArg1, int apArg2)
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
}   // namespace f4m_141c6b4e0

// @f4 0x141c6b540
namespace f4m_141c6b540 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bfe8;

class NiPSysBombModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBombModifier::GetRTTI() const
{
    return &DAT_145c0bfe8;
}
}   // namespace f4m_141c6b540

// @f4 0x141c6b550
namespace f4m_141c6b550 {
// NiPSysBoundUpdateModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base modifier members, then
// sets the update skip count through its setter.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct NiObject;
struct NiCloningProcess;

struct NiPSysBoundUpdateModifier
{
	void* vtbl;
	char pad08[0x28];
	uint16_t updateSkip;    // +0x30
	uint16_t updateCount;   // +0x32
	char pad34[4];
	void* system;           // +0x38
};

extern void* DAT_142e28b38;  // NiPSysBoundUpdateModifier vtable

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c65180(void* memory);
void FUN_141c64e00(void* self, void* clone, void* cloning);
void FUN_141c6c740(NiPSysBoundUpdateModifier* self, uint16_t updateSkip);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c6b550
{
	explicit ContextSave_FUN_141c6b550(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c6b550(NiPSysBoundUpdateModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c6b550 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysBoundUpdateModifier), 0, false);
	NiPSysBoundUpdateModifier* clone;
	if (memory) {
		FUN_141c65180(memory);
		clone = (NiPSysBoundUpdateModifier*)memory;
		clone->vtbl = &DAT_142e28b38;
		clone->updateSkip = 0;
		clone->updateCount = 0;
		clone->system = 0;
	} else
		clone = 0;
	FUN_141c64e00(self, clone, cloning);
	FUN_141c6c740(clone, self->updateSkip);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c6b550

// @f4 0x141c6b630
namespace f4m_141c6b630 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned short u30;
};

void FUN_141c64e00();
void FUN_141c6c740(unsigned __int64, unsigned int);

void FUN_141c6b630(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c64e00();
	FUN_141c6c740(auiArg1, apThis->u30);
}
}   // namespace f4m_141c6b630

// @f4 0x141c6b670
namespace f4m_141c6b670 {
// NiPSysBoundUpdateModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, then the update skip count and applies it.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

void FUN_141c64e40(NiPSysBoundUpdateModifier* self, NiStream* stream);
void FUN_141c6c740(NiPSysBoundUpdateModifier* self, uint16_t skip);

void FUN_141c6b670(NiPSysBoundUpdateModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	if (stream->fileVersion <= 0x0A010064) {
		uint16_t skip;
		StreamRead(stream, &skip, 2);
		FUN_141c6c740(self, skip);
	} else {
		StreamRead(stream, &self->updateSkip, 2);
		FUN_141c6c740(self, self->updateSkip);
	}
}
}   // namespace f4m_141c6b670

// @f4 0x141c6b700
namespace f4m_141c6b700 {
void FUN_141c64ee0();

void FUN_141c6b700(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141c6b700

// @f4 0x141c6b710
namespace f4m_141c6b710 {
// src: PC_PDB_2019 0x141c6b710
class NiStream;

class NiPSysModifier
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c6b710
bool NiPSysBoundUpdateModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
}   // namespace f4m_141c6b710

// @f4 0x141c6b720
namespace f4m_141c6b720 {
uint64_t FUN_141c64f60();
class DispatchInterface141c6b720_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c6b720(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64f60();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c6b720_2c*>(value2)->Invoke(arg1 + 0x30, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141c6b720

// @f4 0x141c6b770
namespace f4m_141c6b770 {
// NiPSysBoundUpdateModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both use the same update skip count.

struct NiPSysBoundUpdateModifier
{
	char pad00[0x30];
	uint16_t updateSkip;  // +0x30
};

bool FUN_141c64ff0(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* other);

bool FUN_141c6b770(NiPSysBoundUpdateModifier* self, NiPSysBoundUpdateModifier* other)
{
	if (!FUN_141c64ff0(self, other))
		return false;
	if (other->updateSkip != self->updateSkip)
		return false;
	return true;
}
}   // namespace f4m_141c6b770

// @f4 0x141c6b7b0
namespace f4m_141c6b7b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141c6b7b0
{
    explicit ScopedMemoryContext_141c6b7b0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c6b7b0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiObject
{
public:
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class NiPSysModifier_FUN_141c65180 : public NiObject
{
protected:
    NiPSysModifier_FUN_141c65180() throw();
public:
    char pad10[0x20];
};

class NiBound;

class NiPSysBoundUpdateModifier : public NiPSysModifier_FUN_141c65180
{
public:
    NiPSysBoundUpdateModifier() throw() : m_sUpdateSkip(0), m_usUpdateCount(0), m_pkSkipBounds(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    short m_sUpdateSkip;            // 0x30
    uint16_t m_usUpdateCount;       // 0x32
    NiBound* m_pkSkipBounds;        // 0x38
};

// src: PC_PDB_2019 0x141c6b7b0
NiObject* NiPSysBoundUpdateModifier::CreateObject()
{
    ScopedMemoryContext_141c6b7b0 context(0x3e);
    return new NiPSysBoundUpdateModifier;
}
}   // namespace f4m_141c6b7b0

// @f4 0x141c6b870
namespace f4m_141c6b870 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for NiPSysModifier (src: RTTI); its constructor is FUN_141c651d0.
class NiPSysModifier_FUN_141c651d0
{
public:
	NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
	virtual ~NiPSysModifier_FUN_141c651d0();

	char pad08[0x30 - 0x8];
};

// src: RTTI (class name)
class NiPSysBoundUpdateModifier : public NiPSysModifier_FUN_141c651d0
{
public:
	NiPSysBoundUpdateModifier(const char* name, uint16_t order) throw();
	virtual ~NiPSysBoundUpdateModifier();

	uint16_t updateSkip;	// 0x30
	uint16_t counter;		// 0x32
	char pad34[4];
	void* bound;			// 0x38
};

void FUN_141c6c740(NiPSysBoundUpdateModifier* self, uint16_t order) throw();

NiPSysBoundUpdateModifier::NiPSysBoundUpdateModifier(const char* name, uint16_t order) throw()
	: NiPSysModifier_FUN_141c651d0(BSFixedString(name), 0x1b58)
{
	counter = 0;
	bound = 0;
	updateSkip = order;
	FUN_141c6c740(this, order);
}
}   // namespace f4m_141c6b870

// @f4 0x141c6b8e0
namespace f4m_141c6b8e0 {
// The vftable stamped onto this object.  src: RTTI (??_7NiPSysBoundUpdateModifier@@6B@)
extern "C" char DAT_142e28b38;
// The shared scrap heap and its one-time initialisation state.  src: reasoned name
extern "C" char DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* heap, uint32_t* state);
extern "C" void FUN_141b0f2e0(void* heap, void* member, uint32_t zero);
extern "C" void FUN_141c65250(void* self);

// NiPSysBoundUpdateModifier.  src: RTTI
struct NiPSysBoundUpdateModifier {
    void* vtable;                 // 0x00
    uint8_t pad08[0x30];          // 0x08 .. 0x37
    void* member38;               // 0x38
};

// Destroy: restore the vftable, ensure the scrap heap is up, deregister the
// bound object, then chain to the base destructor.  src: reasoned name
void DestroyNiPSysBoundUpdateModifier(NiPSysBoundUpdateModifier* self)
{
    void* member = self->member38;
    self->vtable = &DAT_142e28b38;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, member, 0);
    FUN_141c65250(self);
}
}   // namespace f4m_141c6b8e0

// @f4 0x141c6bdf0
namespace f4m_141c6bdf0 {
// Sets the modifier's particle system: clears the byte at +0x19D of the old system, sets it on the new one, then
// sets the system as any particle-system modifier.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiParticleSystem)
class NiParticleSystem : public NiObject
{
public:
    unsigned char unknown010[0x18D];
    bool unknown19D;   // 19D
};

// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Target).
class NiPSysModifier : public NiObject
{
public:
    void FUN_141c65070(NiParticleSystem* system);   // sets the modifier's particle system

    unsigned char unknown010[0x10];
    NiParticleSystem* target;   // 020
};

// src: RTTI (NiPSysBoundUpdateModifier)
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    void FUN_141c6bdf0(NiParticleSystem* system);
};

void NiPSysBoundUpdateModifier::FUN_141c6bdf0(NiParticleSystem* system)
{
    if (target)
        target->unknown19D = false;
    if (system)
        system->unknown19D = true;
    NiPSysModifier::FUN_141c65070(system);
}
}   // namespace f4m_141c6bdf0

// @f4 0x141c6be20
namespace f4m_141c6be20 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
};
extern void* DAT_142e28b38[];
void FUN_141c65180(Object* apThis);

Object* FUN_141c6be20(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e28b38;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141c6be20
