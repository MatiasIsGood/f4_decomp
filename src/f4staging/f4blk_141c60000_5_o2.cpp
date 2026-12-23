// src/f4staging/f4blk_141c60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c65050
namespace f4m_141c65050 {
class NiPSysMeshEmitter;

void FUN_141c65050(NiPSysMeshEmitter*)
{
}
}   // namespace f4m_141c65050

// @f4 0x141c65060
namespace f4m_141c65060 {
class NiPSysMeshEmitter;

void FUN_141c65060(NiPSysMeshEmitter*)
{
}
}   // namespace f4m_141c65060

// @f4 0x141c65070
namespace f4m_141c65070 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    void* unk20;
};

void FUN_141c65070(C* self, void* value)
{
    self->unk20 = value;
}
}   // namespace f4m_141c65070

// @f4 0x141c65080
namespace f4m_141c65080 {
class NiObject_141c65080
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void SetEmitterObject(NiObject_141c65080* object);   // 0x160
};

struct CloneEntry_141c65080
{
    void* key;                          // 0x00
    NiObject_141c65080* value;          // 0x08
    CloneEntry_141c65080* next;         // 0x10
};

struct CloningProcess_141c65080
{
    char pad00[0xc];
    uint32_t capacity;                  // 0x0C
    char pad10[0x8];
    CloneEntry_141c65080* sentinel;     // 0x18
    char pad20[0x8];
    CloneEntry_141c65080* entries;      // 0x28
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);

static inline CloneEntry_141c65080* Find_141c65080(CloningProcess_141c65080* map, CloneEntry_141c65080* entries, uint32_t hash, void* key)
{
    CloneEntry_141c65080* result = 0;
    if (entries)
    {
        CloneEntry_141c65080* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

static inline bool GetAt_141c65080(CloningProcess_141c65080* map, void* key, NiObject_141c65080*& value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    CloneEntry_141c65080* entry = Find_141c65080(map, map->entries, hash, key);
    if (!entry)
        return false;
    value = entry->value;
    return true;
}

// src: RTTI (NiPSysEmitter, virtual slot 32: ProcessClone)
class NiPSysEmitter
{
public:
    char pad00[0x20];
    NiObject_141c65080* emitterObject;  // 0x20

    void FUN_141c65080(CloningProcess_141c65080* cloning);
};

void FUN_141b94ce0(NiPSysEmitter* emitter, CloningProcess_141c65080* cloning);

// ProcessClone: after the base step, points the clone at the clone of the emitter object.
void NiPSysEmitter::FUN_141c65080(CloningProcess_141c65080* cloning)
{
    FUN_141b94ce0(this, cloning);
    NiObject_141c65080* clone = 0;
    GetAt_141c65080(cloning, this, clone);
    NiObject_141c65080* destination = clone;
    GetAt_141c65080(cloning, emitterObject, clone);
    destination->SetEmitterObject(clone);
}
}   // namespace f4m_141c65080

// @f4 0x141c65180
namespace f4m_141c65180 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned char u28;
};
void FUN_141b94ee0(Object* apThis);
extern void* DAT_142e27918[];
void FUN_141b41ca0(void* apThis);

Object* FUN_141c65180(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e27918;
	FUN_141b41ca0(&apThis->k10);
	apThis->u18 = 0xbb8;
	apThis->u20 = 0;
	apThis->u28 = 1;
	return apThis;
}
}   // namespace f4m_141c65180

// @f4 0x141c651d0
namespace f4m_141c651d0 {
// vftable of NiPSysModifier.  src: RTTI
extern const void* const DAT_142e27918[];

struct FixedString141c651d0 {
    const char* data;
};
// BSFixedString constructor and assignment from a C string.
void FUN_141b41ca0(FixedString141c651d0* string);
void FUN_141b41ed0(FixedString141c651d0* string, const char* text);

// Stand-in for NiPSysModifier.
struct ParticleModifier141c651d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    FixedString141c651d0 name;   // 10
    uint32_t order;              // 18
    char pad1c[4];
    void* target;                // 20
    bool active;                 // 28

    ParticleModifier141c651d0* FUN_141c651d0(const char* name, uint32_t order);
};
// NiObject constructor.
void FUN_141b94ee0(ParticleModifier141c651d0* object);

// src: RTTI - NiPSysModifier constructor (name, order).
ParticleModifier141c651d0* ParticleModifier141c651d0::FUN_141c651d0(const char* modifierName, uint32_t modifierOrder)
{
    FUN_141b94ee0(this);
    vftable = DAT_142e27918;
    FUN_141b41ca0(&name);
    order = modifierOrder;
    target = NULL;
    active = true;
    FUN_141b41ed0(&name, modifierName);
    return this;
}
}   // namespace f4m_141c651d0

// @f4 0x141c65250
namespace f4m_141c65250 {
uint64_t FUN_141b41e60(uint64_t);

extern unsigned char DAT_142e27918[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_141c65250(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e27918);
    FUN_141b41e60((arg1 + 16));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_141c65250

// @f4 0x141c65290
namespace f4m_141c65290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e27918[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

void* FUN_141c65290(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e27918;
    FUN_141b41e60(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_141c65290

// @f4 0x141c65310
namespace f4m_141c65310 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bf10;

class NiPSysModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifier::GetRTTI() const
{
    return &DAT_145c0bf10;
}
}   // namespace f4m_141c65310

// @f4 0x141c65320
namespace f4m_141c65320 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b41ed0(void*);

void FUN_141c65320(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m10);
}
}   // namespace f4m_141c65320

// @f4 0x141c65330
namespace f4m_141c65330 {
struct NiAVObject;
struct NiCloningProcess;
struct MemoryManager;

extern const void* const DAT_142e14800[];

struct MeshArray
{
    const void* const* dispatchTable;
    NiAVObject** meshes;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t count;
    uint16_t growth;

    MeshArray()
    {
        count = 0;
        growth = 1;
        capacity = 0;
        endIndex = 0;
        meshes = 0;
        dispatchTable = DAT_142e14800;
    }
};

struct NiPSysMeshUpdateModifier
{
    NiPSysMeshUpdateModifier() {}
    virtual ~NiPSysMeshUpdateModifier();
    unsigned char modifierState[0x28];
    MeshArray meshes;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141c65180(NiPSysMeshUpdateModifier* modifier);
void FUN_141c65420(const NiPSysMeshUpdateModifier* source, NiPSysMeshUpdateModifier* clone,
                   NiCloningProcess& process);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

inline NiPSysMeshUpdateModifier* InitializeMeshModifier(NiPSysMeshUpdateModifier* modifier)
{
    FUN_141c65180(modifier);
    modifier->NiPSysMeshUpdateModifier::NiPSysMeshUpdateModifier();
    return modifier;
}

NiPSysMeshUpdateModifier* FUN_141c65330(const NiPSysMeshUpdateModifier* source, NiCloningProcess& process)
{
    AllocationContext context;
    context.Enter(0x3e);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    NiPSysMeshUpdateModifier* allocation = static_cast<NiPSysMeshUpdateModifier*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysMeshUpdateModifier), 0, false));
    NiPSysMeshUpdateModifier* clone = allocation ? InitializeMeshModifier(allocation) : 0;
    FUN_141c65420(source, clone, process);

    context.Leave();
    return clone;
}
}   // namespace f4m_141c65330

// @f4 0x141c654c0
namespace f4m_141c654c0 {
// NiPSysMeshUpdateModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, sets the update order, then reads the mesh link array.

struct NiStream;

struct NiPSysMeshUpdateModifier
{
	char pad00[0x18];
	uint32_t order;  // +0x18
};

void FUN_141c64e40(NiPSysMeshUpdateModifier* self, NiStream* stream);
void FUN_141bba070(NiStream* stream);

void FUN_141c654c0(NiPSysMeshUpdateModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	self->order = 0x1964;
	FUN_141bba070(stream);
}
}   // namespace f4m_141c654c0

// @f4 0x141c65640
namespace f4m_141c65640 {
// src: modding community (Gamebryo NiObject: vtable slot 29, here the per-mesh step the modifier forwards)
class NiAVObjectMesh {
public:
    virtual ~NiAVObjectMesh();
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
    virtual bool Slot29(void* argument);
};

// src: RTTI (.?AVNiPSysMeshUpdateModifier@@); fields from this function
class NiPSysMeshUpdateModifier {
public:
    virtual ~NiPSysMeshUpdateModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiAVObjectMesh** meshes;  // 38 (array storage)
    uint16_t unk40;
    uint16_t meshCount;       // 42
};

bool FUN_141c64f10(NiPSysMeshUpdateModifier* modifier, void* argument);  // the base slot 29

// src: RTTI (slot 29 of NiPSysMeshUpdateModifier's vtable) and a reasoned name. Runs the base step, then forwards the
// same step to every mesh the modifier updates.
bool Slot29(NiPSysMeshUpdateModifier* modifier, void* argument)
{
    if (!FUN_141c64f10(modifier, argument)) {
        return false;
    }
    for (uint32_t i = 0; i < modifier->meshCount; ++i) {
        if (modifier->meshes[i]) {
            modifier->meshes[i]->Slot29(argument);
        }
    }
    return true;
}
}   // namespace f4m_141c65640

// @f4 0x141c656b0
namespace f4m_141c656b0 {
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

class NiObject;

// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class MeshUpdateStream {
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
    virtual void Slot09();
    virtual void Slot10();
    virtual void SaveLinkID(NiObject* object);  // slot 11

    uint8_t unk008[0x3a0 - 8];
    PairBinaryStream* output;  // 3A0
};

// src: RTTI (.?AVNiPSysMeshUpdateModifier@@, a NiPSysModifier); fields from this function, names from the modding
// community (Gamebryo NiTObjectArray of meshes: storage at +0x38, size at +0x42)
struct MeshUpdateModifierSaveView {
    uint8_t unk00[0x38];
    NiObject** meshes;      // 38
    uint16_t maxSize;       // 40
    uint16_t meshCount;     // 42
};

void FUN_141c64f60(MeshUpdateModifierSaveView* modifier, MeshUpdateStream& stream);  // NiPSysModifier::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPSysMeshUpdateModifier) and RTTI. Saves the
// base modifier, the mesh count, and a link to each mesh.
void SaveBinary(MeshUpdateModifierSaveView* modifier, MeshUpdateStream& stream)
{
    FUN_141c64f60(modifier, stream);
    unsigned int count = modifier->meshCount;
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&count, sizeof(count));
    for (unsigned int i = 0; i < count; ++i) {
        stream.SaveLinkID(modifier->meshes[i]);
    }
}
}   // namespace f4m_141c656b0

// @f4 0x141c65730
namespace f4m_141c65730 {
// NiPSysMeshUpdateModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both hold the same number of equal meshes.
struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};
struct NiMeshArray
{
	void* vtbl;           // +0x00
	NiObject** data;      // +0x08
	uint16_t capacity;    // +0x10
	uint16_t size;        // +0x12

	uint16_t GetSize() const { return size; }
	NiObject* GetAt(unsigned int i) const { return i < size ? data[i] : 0; }
};

struct NiPSysMeshUpdateModifier
{
	char pad00[0x30];
	NiMeshArray meshes;   // +0x30
};

bool FUN_141c64ff0(NiPSysMeshUpdateModifier* self, NiPSysMeshUpdateModifier* other);

bool FUN_141c65730(NiPSysMeshUpdateModifier* self, NiPSysMeshUpdateModifier* other)
{
	if (!FUN_141c64ff0(self, other))
		return false;
	if (self->meshes.GetSize() != other->meshes.GetSize())
		return false;
	for (unsigned int i = 0; i < self->meshes.GetSize(); ++i) {
		NiObject* mine = self->meshes.data[i];
		NiObject* theirs = other->meshes.GetAt(i);
		if (mine) {
			if (!theirs || !mine->IsEqual(theirs))
				return false;
		} else if (theirs)
			return false;
	}
	return true;
}
}   // namespace f4m_141c65730

// @f4 0x141c65d00
namespace f4m_141c65d00 {
uint64_t FUN_141c65080();
class DispatchInterface141c65d00_35 {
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

void FUN_141c65d00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = FUN_141c65080();
    const uint16_t value281 = *reinterpret_cast<const uint16_t*>(arg1 + 0x42);
    uint64_t loopValue1 = callResult211;
    uint32_t loopValue2 = 0;
    if (!(static_cast<uint16_t>(0) >= value281)) {
        for (;;) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
            loopValue1 = value341;
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1 + (static_cast<uint64_t>(loopValue2) * 8));
            if (!(value381 == 0)) {
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
                loopValue1 = value471;
                const uint64_t callResult531 = reinterpret_cast<DispatchInterface141c65d00_35*>(value381)->Invoke(arg2);
                loopValue1 = callResult531;
            }
            const uint16_t value591 = *reinterpret_cast<const uint16_t*>(arg1 + 0x42);
            loopValue1 = static_cast<uint64_t>(static_cast<uint32_t>(value591));
            loopValue2 = (loopValue2 + 1);
            if (!(loopValue2 < static_cast<uint32_t>(loopValue1))) {
                break;
            }
        }
    }
}
}   // namespace f4m_141c65d00

// @f4 0x141c65d60
namespace f4m_141c65d60 {
// src: modding community (Gamebryo NiObject: vtable slot 29, here the per-mesh step the modifier forwards)
class NiAVObjectMesh {
public:
    virtual ~NiAVObjectMesh();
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
    virtual bool Slot29(void* argument);
};

// src: RTTI (.?AVNiPSysMeshUpdateModifier@@); fields from this function
class NiPSysMeshUpdateModifier {
public:
    virtual ~NiPSysMeshUpdateModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiAVObjectMesh** meshes;  // 38 (array storage)
    uint16_t unk40;
    uint16_t meshCount;       // 42
};

class NiStream;

// src: reasoned layout. The particle data of the modifier's system: whether it uses meshes (+0xB8) and how many
// particles it holds (+0xD2).
struct MeshParticleData {
    void* unk00;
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
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    bool usesMeshes;          // B8
    uint8_t unkB9;
    uint8_t unkBA;
    uint8_t unkBB;
    uint8_t unkBC;
    uint8_t unkBD;
    uint8_t unkBE;
    uint8_t unkBF;
    uint8_t unkC0;
    uint8_t unkC1;
    uint8_t unkC2;
    uint8_t unkC3;
    uint8_t unkC4;
    uint8_t unkC5;
    uint8_t unkC6;
    uint8_t unkC7;
    uint8_t unkC8;
    uint8_t unkC9;
    uint8_t unkCA;
    uint8_t unkCB;
    uint8_t unkCC;
    uint8_t unkCD;
    uint8_t unkCE;
    uint8_t unkCF;
    uint8_t unkD0;
    uint8_t unkD1;
    uint16_t particleCount;   // D2
};

// src: reasoned layout. The particle system the modifier targets (its data at +0x160).
struct MeshParticleSystem {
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
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    MeshParticleData* data;   // 160
};

void FUN_141b94e70(NiPSysMeshUpdateModifier* modifier, NiStream& stream);  // NiPSysModifier::PostLinkObject
void FUN_141c65eb0(MeshParticleData* data, uint32_t index, NiAVObjectMesh* mesh);  // sets the mesh of a particle

// src: modding community (NiObject::PostLinkObject, slot 33, overridden by NiPSysMeshUpdateModifier) and RTTI. Once
// linked, gives every particle of a mesh-using system the matching mesh of the modifier.
void PostLinkObject(NiPSysMeshUpdateModifier* modifier, NiStream& stream)
{
    FUN_141b94e70(modifier, stream);
    MeshParticleData* data = ((MeshParticleSystem*)modifier->unk20)->data;
    if (data->usesMeshes) {
        for (uint32_t i = 0; i < data->particleCount; ++i) {
            if (i < modifier->unk40 && modifier->meshes[i]) {
                FUN_141c65eb0(data, i, modifier->meshes[i]);
            }
        }
    }
}
}   // namespace f4m_141c65d60

// @f4 0x141c65de0
namespace f4m_141c65de0 {
// The modifier's vtable.  src: RTTI (??_7NiPSysMeshUpdateModifier@@6B@)
extern "C" char DAT_142e27ab8[];

// The object-array vtable.  src: RTTI
// (??_7?$NiTObjectArray@V?$NiPointer@VNiAVObject@@@@@@6B@)
extern "C" char DAT_142e14800[];

// Constructs the particle-system base modifier.  src: reasoned name
extern "C" void FUN_141c65180(void* self);

// A mesh-update modifier with an array of object pointers.  src: reasoned name
struct NiPSysMeshUpdateModifier {
    void* vtable;        // +0x00
    char pad08[0x28];    // +0x08
    void* arrayVtable;   // +0x30
    void* arrayData;     // +0x38
    uint32_t arraySize;  // +0x40
    uint32_t arrayCap;   // +0x44
};

// Builds a mesh-update modifier.  src: reasoned name
NiPSysMeshUpdateModifier* BuildMeshUpdateModifier(NiPSysMeshUpdateModifier* self)
{
    FUN_141c65180(self);

    self->vtable = DAT_142e27ab8;
    self->arraySize = 0;
    self->arrayVtable = DAT_142e14800;
    self->arrayCap = 0x10000;
    self->arrayData = NULL;

    return self;
}
}   // namespace f4m_141c65de0

// @f4 0x141c65e30
namespace f4m_141c65e30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c65800();

void FUN_141c65e30(void)
{
    FUN_141c65800();
    return;
}
}   // namespace f4m_141c65e30

// @f4 0x141c65e40
namespace f4m_141c65e40 {
struct NiAVObject;
struct MemoryManager;

struct ModifierObjectArray
{
    const void* vtable;
    NiAVObject** objects;
    uint16_t capacity;
    uint16_t size;
    uint16_t occupied;
    uint16_t growBy;
};

struct ParticleModifier
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    uint32_t updateOrder;
    void* particleSystem;
    bool active;
};

struct ParticleObjectModifier : ParticleModifier
{
    ModifierObjectArray targets;
};

extern const void* const DAT_142e147f0[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1401c8800(NiAVObject** objects);
void FUN_141c65250(ParticleModifier* modifier);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ParticleObjectModifier* FUN_141c65e40(ParticleObjectModifier* modifier, uint32_t deletionFlags)
{
    modifier->targets.vtable = DAT_142e147f0;
    FUN_1401c8800(modifier->targets.objects);
    FUN_141c65250(modifier);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, modifier, false);
    }
    return modifier;
}
}   // namespace f4m_141c65e40

// @f4 0x141c65eb0
namespace f4m_141c65eb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    uint8_t padd0[0x2];
    unsigned short md2; // +0xd2
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


Object3* FUN_141b94b00(void*);
void* FUN_141b9a460(Object2*, int, void*);

void FUN_141c65eb0(Object* apArg1, int apArg2, void* apArg3)
{
    void* tmp;
    if ((unsigned int)apArg2 < (unsigned int)apArg1->md2)
    {
        Object2* value8 = (Object2*)(((void**)apArg1->mc8)[(unsigned int)apArg2]);
        if ((((void**)apArg1->mc8)[(unsigned int)apArg2]) != 0)
        {
            Object2* sub = (Object2*)(((void**)apArg1->mc8)[(unsigned int)apArg2]);
            int value7 = 0;
            if (0 < sub->m10)
            {
                int cur = 0;
                Object3* result;
                do
                {
                    result = (Object3*)FUN_141b94b00(apArg3);
                    tmp = result;
                    if (result != 0)
                    {
                        _InterlockedIncrement((long*)&result->m8);
                    }
                    FUN_141b9a460(sub, cur, &tmp);
                    if (result != 0)
                    {
                        long count0 = _InterlockedDecrement((long*)&result->m8);
                        if (count0 == 0)
                        {
                            result->vf1();
                        }
                    }
                    cur = cur + 1;
                } while (((unsigned int)(cur)) < (unsigned int)sub->m10);
                value7 = cur;
            }
            value8 = sub;
        }
    }
}
}   // namespace f4m_141c65eb0

// @f4 0x141c65f80
namespace f4m_141c65f80 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bf28;

class NiPSysMeshUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysMeshUpdateModifier::GetRTTI() const
{
    return &DAT_145c0bf28;
}
}   // namespace f4m_141c65f80

// @f4 0x141c65f90
namespace f4m_141c65f90 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    void* unk58;
};

void* FUN_141c65f90(C* self)
{
    return self->unk58;
}
}   // namespace f4m_141c65f90

// @f4 0x141c65fa0
namespace f4m_141c65fa0 {
struct C {
    long long unk00;
    long long unk08;
    unsigned char pad10;
    unsigned char pad11;
    unsigned short unk12;
};

unsigned short FUN_141c65fa0(C* self)
{
    return self->unk12;
}
}   // namespace f4m_141c65fa0

// @f4 0x141c65fb0
namespace f4m_141c65fb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Object_141c65fb0
{
public:
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Ptr_141c65fb0
{
    Object_141c65fb0* p;
};

struct Stack_141c65fb0
{
    char pad00[8];
    Object_141c65fb0** data;    // 0x08
    uint16_t pad10;
    uint16_t size;              // 0x12
    uint16_t count;             // 0x14
};

Ptr_141c65fb0* FUN_141c65fb0(Stack_141c65fb0* self, Ptr_141c65fb0* out, void* unused1, void* unused2)
{
    if (self->size == 0)
    {
        out->p = 0;
        return out;
    }
    Object_141c65fb0* top = self->data[--self->size];
    if (top)
        _InterlockedIncrement(&top->refCount);
    Object_141c65fb0** slot = &self->data[self->size];
    Object_141c65fb0* old = *slot;
    if (old)
    {
        *slot = 0;
        if (AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    if (top)
        self->count = self->count - 1;
    out->p = top;
    if (top)
        _InterlockedIncrement(&top->refCount);
    out->p = top;
    if (top && AtomicDecrement(&top->refCount) == 0)
        top->Destroy();
    return out;
}
}   // namespace f4m_141c65fb0
