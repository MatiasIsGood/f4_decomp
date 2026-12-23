// src/f4staging/f4blk_140400000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x14040c190
namespace f4m_14040c190 {
extern "C" void FUN_14040c060(void* self, float* vec);

extern "C" void FUN_14040c190(void* self, float z)
{
    float* p = reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0xD0);
    float vec[3];
    vec[0] = p[0];
    vec[1] = p[1];
    vec[2] = z;
    FUN_14040c060(self, vec);
}
}   // namespace f4m_14040c190

// @f4 0x14040c1d0
namespace f4m_14040c1d0 {
extern "C" void FUN_14040c060(void* self, void* vec);

struct Cls_14040c1d0 {
    uint8_t unk00[0xd0];
    float field_d0;
    float field_d4;
    float field_d8;
};

extern "C" void FUN_14040c1d0(Cls_14040c1d0* self, float value)
{
    self->field_d0 = value;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    float y = self->field_d4;
    float z = self->field_d8;
    float vec[4];
    vec[1] = y;
    vec[2] = z;
    vec[0] = value;
    FUN_14040c060(self, vec);
}
}   // namespace f4m_14040c1d0

// @f4 0x14040c220
namespace f4m_14040c220 {
struct NiPoint3
{
    volatile float x;
    volatile float y;
    volatile float z;
};

struct OBJ_REFR
{
    uint8_t pad0[0x10];
    NiPoint3 loc;
};

struct TESObjectREFR
{
    uint8_t pad0[0xc0];
    OBJ_REFR data;
    void FUN_14040c220(float afY);
};

extern "C" void FUN_14040c060(TESObjectREFR*, const NiPoint3&);

void TESObjectREFR::FUN_14040c220(float afY)
{
    data.loc.y = afY;
    float xValue = data.loc.x;
    float zValue = data.loc.z;
    NiPoint3 loc;
    loc.x = xValue;
    loc.z = zValue;
    loc.y = afY;
    FUN_14040c060(this, loc);
}
}   // namespace f4m_14040c220

// @f4 0x14040c4c0
namespace f4m_14040c4c0 {
void FUN_141d81150(void* object, uint8_t value);

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void* unknown460();
};

void FUN_14040c4c0(Object* object, uint8_t value)
{
    void* result = object->unknown460();
    FUN_141d81150(result, value);
}
}   // namespace f4m_14040c4c0

// @f4 0x14040c6d0
namespace f4m_14040c6d0 {
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
enum EXTRA_FLAGS_ENUM { kBlockActivation = 1 };
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    bool GetExtraFlag(EXTRA_FLAGS_ENUM) const;
};
extern "C" BGSKeyword* DAT_1459d74b8;
class TESObjectREFR {
public:
    const IKeywordFormBase& KeywordForm() const { return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x50); }
    const ExtraDataList* ExtraData() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    bool IsActivationBlocked() const;
};

// src: PC_PDB_2019 0x14040c6d0
bool TESObjectREFR::IsActivationBlocked() const
{
    const BGSKeyword* keyword = DAT_1459d74b8;
    bool blockedByKeyword;
    if (keyword) {
        const TBO_InstanceData* instance = ExtraData()->GetInstanceData();
        blockedByKeyword = KeywordForm().HasKeyword(keyword, instance);
    } else {
        blockedByKeyword = false;
    }
    return ExtraData()->GetExtraFlag(kBlockActivation) || blockedByKeyword;
}
}   // namespace f4m_14040c6d0
