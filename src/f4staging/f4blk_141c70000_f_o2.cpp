// src/f4staging/f4blk_141c70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141c7f450
namespace f4m_141c7f450 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiParticleSystem;

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* FindEntry(Entry* entries, unsigned int hash, const Key& key) const {
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = &entries[(size - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return result;
    }

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;

protected:
    bool GetAt(const Key& key, Value& value) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* entry = this->FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : BSTHashMapTraits<Key, Value>, private Table<Key, Value> {
public:
    using Table<Key, Value>::GetAt;
};

class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
    BSTHashMap<NiObject*, bool> m_kProcessMap;
};

class NiPSysModifier : public NiObject {
public:
    virtual void ProcessClone(NiCloningProcess& process);

private:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class BSPSysRecycleBoundModifier : public NiPSysModifier {
public:
    virtual void ProcessClone(NiCloningProcess& process);

private:
    NiPoint3 m_kBoundMin;
    NiPoint3 m_kBoundMax;
    NiPointer<NiAVObject> m_spBoundObject;
};

// src: PC_PDB_2019 0x141c7f450
void BSPSysRecycleBoundModifier::ProcessClone(NiCloningProcess& process) {
    static_assert(sizeof(NiPSysModifier) == 0x30, "NiPSysModifier layout");
    static_assert(sizeof(BSTHashMap<NiObject*, NiObject*>) == 0x30, "clone map layout");
    NiPSysModifier::ProcessClone(process);

    NiObject* clone = nullptr;
    process.m_kCloneMap.GetAt(this, clone);
    NiObject* boundClone = nullptr;
    process.m_kCloneMap.GetAt(m_spBoundObject, boundClone);
    static_cast<BSPSysRecycleBoundModifier*>(clone)->m_spBoundObject = static_cast<NiAVObject*>(boundClone);
}
}   // namespace f4m_141c7f450

// @f4 0x141c7f560
namespace f4m_141c7f560 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c7edc0();

void FUN_141c7f560(void)
{
    FUN_141c7edc0();
    return;
}
}   // namespace f4m_141c7f560

// @f4 0x141c7f570
namespace f4m_141c7f570 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e2cf18[];
void FUN_141c65250(Object* apThis);

Object* FUN_141c7f570(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e2cf18;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	FUN_141c65250(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141c7f570

// @f4 0x141c7f5f0
namespace f4m_141c7f5f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c370;

class BSPSysRecycleBoundModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysRecycleBoundModifier::GetRTTI() const
{
    return &DAT_145c0c370;
}
}   // namespace f4m_141c7f5f0

// @f4 0x141c7f600
namespace f4m_141c7f600 {
void FUN_141c62c90();

void FUN_141c7f600(void)
{
    FUN_141c62c90();
    return;
}
}   // namespace f4m_141c7f600

// @f4 0x141c7f610
namespace f4m_141c7f610 {
// NiPSysVolumeEmitter::LoadBinary (vtable slot 27): loads the base emitter data, then reads
// the link id of the emitter object.

struct NiPSysVolumeEmitter;
struct NiStream;

void FUN_141c62d10(NiPSysVolumeEmitter* self, NiStream* stream);
void FUN_141bb9fe0(NiStream* stream);

void FUN_141c7f610(NiPSysVolumeEmitter* self, NiStream* stream)
{
	FUN_141c62d10(self, stream);
	FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c7f610

// @f4 0x141c7f640
namespace f4m_141c7f640 {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

unsigned __int64 FUN_141c62e90();
unsigned __int64 FUN_141bba1a0(unsigned __int64);

void FUN_141c7f640(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141c62e90();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141bba1a0(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u70 = v1;
}
}   // namespace f4m_141c7f640

// @f4 0x141c7f680
namespace f4m_141c7f680 {
void FUN_141c62ea0();

void FUN_141c7f680(void)
{
    FUN_141c62ea0();
    return;
}
}   // namespace f4m_141c7f680

// @f4 0x141c7f690
namespace f4m_141c7f690 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

void FUN_141c62eb0();

void FUN_141c7f690(Object* apThis, Arg1* apArg1)
{
	FUN_141c62eb0();
	apArg1->V11(apThis->u70);
}
}   // namespace f4m_141c7f690

// @f4 0x141c7f6d0
namespace f4m_141c7f6d0 {
// NiPSysVolumeEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches and both either have or lack an emitter object.

struct NiPSysVolumeEmitter
{
	char pad00[0x70];
	void* emitterObj;  // +0x70
};

bool FUN_141c63020(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* other);

bool FUN_141c7f6d0(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* other)
{
	if (!FUN_141c63020(self, other))
		return false;
	if (self->emitterObj && !other->emitterObj || !self->emitterObj && other->emitterObj)
		return false;
	return true;
}
}   // namespace f4m_141c7f6d0

// @f4 0x141c7f730
namespace f4m_141c7f730 {
// ProcessClone (vtable slot 32): the clone takes the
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

struct Owner_141c7f730 {
    char pad00[0x70];
    NiObject* fieldObj; // +0x70
};

void FUN_141c7f730(Owner_141c7f730* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c7f730* dest = (Owner_141c7f730*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c7f730

// @f4 0x141c7f840
namespace f4m_141c7f840 {
class NiColorA
{
public:
    float r, g, b, a;
};

class NiAVObject_141c7f840;

// src: RTTI
class NiPSysEmitter
{
public:
    virtual void Unk00();
    char pad[0x68];

protected:
    NiPSysEmitter(const char* name, uint32_t id, float f1, float f2, float f3, float f4, float f5, float f6,
                  NiColorA color, float g1, float g2, float g3, float g4);
};

// src: RTTI
class NiPSysVolumeEmitter : public NiPSysEmitter
{
public:
    NiPSysVolumeEmitter(const char* name, NiAVObject_141c7f840* emitterObject, float f1, float f2, float f3,
                        float f4, float f5, float f6, NiColorA color, float g1, float g2, float g3, float g4);
    virtual void Unk08();

    NiAVObject_141c7f840* emitterObject;    // 0x70
};

NiPSysVolumeEmitter::NiPSysVolumeEmitter(const char* name, NiAVObject_141c7f840* object, float f1, float f2,
                                         float f3, float f4, float f5, float f6, NiColorA color, float g1,
                                         float g2, float g3, float g4)
    : NiPSysEmitter(name, 1000, f1, f2, f3, f4, f5, f6, color, g1, g2, g3, g4)
{
    emitterObject = object;
}
}   // namespace f4m_141c7f840

// @f4 0x141c7f930
namespace f4m_141c7f930 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned __int64 uiValue;
};
extern void* DAT_142e2d0a8[];
void FUN_141c63650(Object* apThis);

Object* FUN_141c7f930(Object* apThis)
{
	FUN_141c63650(apThis);
	apThis->pVtable = DAT_142e2d0a8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141c7f930

// @f4 0x141c7fc00
namespace f4m_141c7fc00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Particle-system volume emitter (NiPSysVolumeEmitter).
struct ParticleVolumeEmitter
{
    ParticleVolumeEmitter* FUN_141c7fc00(uint32_t flags);
};

void FUN_141c65250(ParticleVolumeEmitter* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ParticleVolumeEmitter* ParticleVolumeEmitter::FUN_141c7fc00(uint32_t flags)
{
    FUN_141c65250(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141c7fc00

// @f4 0x141c7fc60
namespace f4m_141c7fc60 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c388;

class NiPSysVolumeEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVolumeEmitter::GetRTTI() const
{
    return &DAT_145c0c388;
}
}   // namespace f4m_141c7fc60

// @f4 0x141c7fc70
namespace f4m_141c7fc70 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct Point_145c08da0 {
    float x;
    float y;
    float z;
};

extern Point_145c08da0 DAT_145c08da0;

struct Value_141c7fc70 {
    Point_145c08da0 point;  // 00
    int a;                  // 0c
    int b;                  // 10
    int c;                  // 14
    int d;                  // 18
};

// src: reasoned; fills *result with the global point and four zeros and returns result. Name unknown.
Value_141c7fc70* FUN_141c7fc70(Value_141c7fc70* result)
{
    result->point.x = DAT_145c08da0.x;
    result->point.y = DAT_145c08da0.y;
    result->point.z = DAT_145c08da0.z;
    memset(&result->a, 0, 16);
    return result;
}
}   // namespace f4m_141c7fc70

// @f4 0x141c7fcb0
namespace f4m_141c7fcb0 {
extern "C" void FUN_141b8f960(void* self, void* arg);

struct Cls_141c7fcb0 {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint16_t unk1a;
};

struct Writer_141c7fcb0 {
    uint8_t unk00[8];
    uint64_t unk08;
};

struct Ctx_141c7fcb0 {
    uint8_t unk00[0x200];
    uint32_t unk200;
    uint8_t unk204[0x194];
    Writer_141c7fcb0* unk398;
};

extern "C" void FUN_141c7fcb0(Cls_141c7fcb0* self, Ctx_141c7fcb0* ctx)
{
    FUN_141b8f960(self, ctx);
    if (ctx->unk200 < 0xa030005U) {
        uint8_t tmp[0x10];
        FUN_141b8f960(tmp, ctx);
    }

    Writer_141c7fcb0* w = ctx->unk398;
    void** vtbl = *reinterpret_cast<void***>(w);
    uint64_t r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->unk0c, 4);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->unk10, 4);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->unk14, 4);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint16_t*, uint32_t)>(vtbl[5])(w, &self->unk18, 2);
    w->unk08 += r;

    w = ctx->unk398;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer_141c7fcb0*, uint16_t*, uint32_t)>(vtbl[5])(w, &self->unk1a, 2);
    w->unk08 += r;
}
}   // namespace f4m_141c7fcb0

// @f4 0x141c7fd90
namespace f4m_141c7fd90 {
// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class StreamWriter_141c7fd90 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c7fd90 {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    StreamWriter_141c7fd90* writer;
};

static inline void WriteBytes(Stream_141c7fd90* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141c7fd90* writer = stream->writer;
    writer->unk08 += writer->Write(buffer, size);
}

struct Record_141c7fd90 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint16_t fourth;
    uint16_t fifth;
};

void FUN_141b8f9f0(Record_141c7fd90* record, Stream_141c7fd90* stream);

void FUN_141c7fd90(Record_141c7fd90* record, Stream_141c7fd90* stream)
{
    FUN_141b8f9f0(record, stream);
    WriteBytes(stream, &record->first, 4);
    WriteBytes(stream, &record->second, 4);
    WriteBytes(stream, &record->third, 4);
    WriteBytes(stream, &record->fourth, 2);
    WriteBytes(stream, &record->fifth, 2);
}
}   // namespace f4m_141c7fd90

// @f4 0x141c7fec0
namespace f4m_141c7fec0 {
void FUN_141c647e0();

void FUN_141c7fec0(void)
{
    FUN_141c647e0();
    return;
}
}   // namespace f4m_141c7fec0

// @f4 0x141c7fed0
namespace f4m_141c7fed0 {
// NiPSysModifierFloatCtlr::LoadBinary (vtable slot 27): loads the base modifier-controller
// data; files older than 10.1.0.104 also carry an interpolator link id.

struct NiPSysModifierFloatCtlr;

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
};

void FUN_141c64820(NiPSysModifierFloatCtlr* self, NiStream* stream);
void FUN_141bb9fe0(NiStream* stream);

void FUN_141c7fed0(NiPSysModifierFloatCtlr* self, NiStream* stream)
{
	FUN_141c64820(self, stream);
	if (stream->fileVersion < 0x0A010068)
		FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c7fed0

// @f4 0x141c7ff10
namespace f4m_141c7ff10 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Ref{virtual void v0();virtual void DeleteThis();long count;Ref* FUN_141c1ded0(void*);};struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;unsigned version;void* FUN_141bba1a0();};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Ref* reference;void FUN_141c64870(Stream*);void FUN_141c7ff10(Stream*);};void Object::FUN_141c7ff10(Stream* stream){FUN_141c64870(stream);if(stream->version>=0xa010068)return;void* source=stream->FUN_141bba1a0();if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);Ref* result=(Ref*)DAT_1438cc980.FUN_141b0efd0(0x30,0,false);if(result)result=result->FUN_141c1ded0(source);Ref* old=reference;if(old!=result){if(result)_InterlockedIncrement(&result->count);reference=result;if(old && !_InterlockedDecrement(&old->count))old->DeleteThis();}}
}   // namespace f4m_141c7ff10

// @f4 0x141c7ffc0
namespace f4m_141c7ffc0 {
void FUN_141c64880();

void FUN_141c7ffc0(void)
{
    FUN_141c64880();
    return;
}
}   // namespace f4m_141c7ffc0

// @f4 0x141c7ffd0
namespace f4m_141c7ffd0 {
void FUN_141c64890();

void FUN_141c7ffd0(void)
{
    FUN_141c64890();
    return;
}
}   // namespace f4m_141c7ffd0

// @f4 0x141c7ffe0
namespace f4m_141c7ffe0 {
void FUN_141c648d0();

void FUN_141c7ffe0(void)
{
    FUN_141c648d0();
    return;
}
}   // namespace f4m_141c7ffe0

// @f4 0x141c7fff0
namespace f4m_141c7fff0 {
// src: PC_PDB_2019 0x141c7fff0
// Gamebryo/CoreLibs/NiParticle/NiPSysModifierFloatCtlr.cpp: samples the float interpolator at the scaled time and
// hands the value to the modifier.

// NiTimeController::INVALID_TIME (-FLT_MAX).
extern const float DAT_142e1cc08;

class NiObjectNET;

// src: PC_PDB_2019 (NiUpdateData)
class NiUpdateData
{
public:
    float fTime;                 // 00
    void* pCamera;               // 08
    unsigned int Flags;          // 10
    unsigned int RenderObjects;  // 14
    unsigned int FadeNodeDepth;  // 18
};

// src: PC_PDB_2019 (NiInterpolator, reduced: vslots 44 and 57)
class NiInterpolator
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);   // 44
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56();
    virtual bool AlwaysUpdate() const;                                                // 57
};

// src: PC_PDB_2019 (NiTimeController, reduced)
class NiTimeController
{
public:
    enum
    {
        MANAGERCONTROLLED_MASK = 0x0020,
        MANAGERCONTROLLED_POS = 5
    };

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Update(NiUpdateData& UpdateData);   // 42
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();

    bool GetManagerControlled() const
    {
        return ((m_uFlags & MANAGERCONTROLLED_MASK) >> MANAGERCONTROLLED_POS) != 0;
    }

    bool DontDoUpdate(float fTime);

    // src: PC_PDB_2019 (NiRefObject)
    volatile long m_uiRefCount;        // 08
    // src: PC_PDB_2019 (NiObject: 8-byte member slot)
    unsigned int m_uiNiObjectPad;      // 0c
    unsigned short m_uFlags;           // 10
    float m_fFrequency;                // 14
    float m_fPhase;                    // 18
    float m_fLoKeyTime;                // 1c
    float m_fHiKeyTime;                // 20
    float m_fStartTime;                // 24
    float m_fLastTime;                 // 28
    float m_fWeightedLastTime;         // 2c
    float m_fScaledTime;               // 30
    NiObjectNET* m_pkTarget;           // 38
    NiTimeController* m_spNext;        // 40
};

class NiInterpController : public NiTimeController
{
};

// src: PC_PDB_2019 (NiSingleInterpController, reduced)
class NiSingleInterpController : public NiInterpController
{
public:
    NiInterpolator* m_spInterpolator;  // 48
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
};

// src: PC_PDB_2019 (NiPSysModifierFloatCtlr)
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr
{
public:
    virtual void Update(NiUpdateData& UpdateData);
    virtual void SetModifierValue(float fValue) = 0;   // 66
};

void NiPSysModifierFloatCtlr::Update(NiUpdateData& UpdateData)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = DAT_142e1cc08;
    }
    else if (DontDoUpdate(UpdateData.fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, fValue))
        {
            SetModifierValue(fValue);
        }
    }
}
}   // namespace f4m_141c7fff0
