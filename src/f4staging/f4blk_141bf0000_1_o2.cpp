// src/f4staging/f4blk_141bf0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141bf1d50
namespace f4m_141bf1d50 {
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

	void* FUN_141bf1d50(unsigned int flags);
};

void* NiBoundingVolume::FUN_141bf1d50(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bf1d50

// @f4 0x141bf1da0
namespace f4m_141bf1da0 {
extern const void* const DAT_142e1c0a8[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern float DAT_145c08da0[3];

extern "C" void FUN_141b0f450(void* manager, int* initState);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

struct NiSphere {
    float center[3];
    float radius;
};

class NiSphereBV : public NiBoundingVolume {
public:
    NiSphere m_kSphere;
    virtual NiBoundingVolume* Create() const;
};

// src: PC_PDB_2019 0x141bf1da0
NiBoundingVolume* NiSphereBV::Create() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    NiSphereBV* sphereBV = static_cast<NiSphereBV*>(
        FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false));
    if (sphereBV) {
        *reinterpret_cast<const void* const**>(sphereBV) = DAT_142e1c0a8;
        sphereBV->m_kSphere.center[0] = DAT_145c08da0[0];
        sphereBV->m_kSphere.center[1] = DAT_145c08da0[1];
        sphereBV->m_kSphere.center[2] = DAT_145c08da0[2];
        sphereBV->m_kSphere.radius = 0.0f;
        sphereBV->m_kSphere.center[0] = DAT_145c08da0[0];
        sphereBV->m_kSphere.center[1] = DAT_145c08da0[1];
        sphereBV->m_kSphere.center[2] = DAT_145c08da0[2];
        sphereBV->m_kSphere.radius = 1.0f;
        return sphereBV;
    }
    return 0;
}
}   // namespace f4m_141bf1da0

// @f4 0x141bf1e80
namespace f4m_141bf1e80 {
class NiSphereBV;

int FUN_141bf1e80(const NiSphereBV*)
{
    return 0;
}
}   // namespace f4m_141bf1e80

// @f4 0x141bf1f50
namespace f4m_141bf1f50 {
struct Reader{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual size_t Read(void*,unsigned);size_t read;};struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;Reader* reader;void* FUN_141bf3500();};struct Object{void FUN_141bf3570(Stream*);void FUN_141bf2110(void*);void FUN_141bf1f50(Stream*);};void Object::FUN_141bf1f50(Stream* stream){FUN_141bf3570(stream);unsigned count;Reader* reader=stream->reader;reader->read+=reader->Read(&count,4);for(unsigned i=0;i<count;++i)FUN_141bf2110(stream->FUN_141bf3500());}
}   // namespace f4m_141bf1f50

// @f4 0x141bf1fd0
namespace f4m_141bf1fd0 {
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

struct NiTransform;

// src: modding community (Gamebryo NiBoundingVolume: UpdateWorldData is slot 5)
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void UpdateWorldData(const NiBoundingVolume& model, const NiTransform& world);
};

// src: RTTI (.?AVNiUnionBV@@); fields from this function, names from the modding community (Gamebryo)
class NiUnionBV {
public:
    virtual ~NiUnionBV();

    void* unk08;
    NiBoundingVolume** volumes;  // 10 (array storage)
    uint16_t unk18;
    uint16_t volumeCount;        // 1A
};

// src: modding community (Gamebryo NiBoundingVolume: slot 1 saves the volume to a stream)
class UnionMemberVolume {
public:
    virtual void Slot00();
    virtual void SaveBinary(PairStream& stream);  // slot 1
};

void FUN_141bf3580(NiUnionBV* volume, PairStream& stream);  // NiBoundingVolume's version of this slot

// src: modding community (NiBoundingVolume::SaveBinary, slot 1, overridden by NiUnionBV) and RTTI. Saves the base
// part, the member count, and each member volume.
void SaveBinary(NiUnionBV* volume, PairStream& stream)
{
    FUN_141bf3580(volume, stream);
    unsigned int count = volume->volumeCount;
    PairSaveBinary(stream, count);
    for (unsigned int i = 0; i < volume->volumeCount; ++i) {
        UnionMemberVolume* member = reinterpret_cast<UnionMemberVolume*>(volume->volumes[i]);
        if (member) {
            member->SaveBinary(stream);
        }
    }
}
}   // namespace f4m_141bf1fd0
