// src/f4staging/f4blk_1402f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1402f06b0
namespace f4m_1402f06b0 {
// src: PC_PDB_2019 0x1402f06b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern long DAT_145c08e70;

class NiRefObject
{
public:
    NiRefObject() : unk08(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct BSLensFlareSpriteData
{
    BSLensFlareSpriteData() : unk00((uint32_t)0x3f800000), unk04((uint32_t)0x3f800000), unk08((uint32_t)0x3f800000), unk0C((uint32_t)0x3dcccccd), unk10((uint32_t)0x3dcccccd), unk14((uint32_t)0x3f800000), unk18(0), unk1C((uint32_t)0x3f800000), unk20((uint32_t)0x1) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    uint32_t unk18;   // 18
    uint32_t unk1C;   // 1C
    uint32_t unk20;   // 20
    uint8_t pad24[0x4];
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    uint8_t data[0x8];
};

struct BSResource_RHandleType_BSResource_Entry_NiPointe_7fd5
{
    BSResource_RHandleType_BSResource_Entry_NiPointe_7fd5() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct NiPointer_NiTexture
{
    NiPointer_NiTexture() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSLensFlareSpriteRenderData : public NiRefObject
{
public:
    BSLensFlareSpriteRenderData();

    BSLensFlareSpriteData Data;   // 10 BSLensFlareSpriteData
    BSFixedString TextureName;   // 38
    BSResource_RHandleType_BSResource_Entry_NiPointe_7fd5 hTexture;   // 40 BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits> >
    NiPointer_NiTexture spLoadedTexture;   // 48 NiPointer<NiTexture>
};

BSLensFlareSpriteRenderData::BSLensFlareSpriteRenderData()
    : Data(), TextureName(), hTexture(), spLoadedTexture()
{
}
}   // namespace f4m_1402f06b0

// @f4 0x1402f0da0
namespace f4m_1402f0da0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    void __fastcall FUN_140154520(void* form, void* file);
    int32_t __fastcall FUN_1401316e0(void* file);
    void __fastcall FUN_1401600f0(void* modl, void* file);
    void __fastcall FUN_140154230(void* form, void* file);
    void __fastcall FUN_1401317f0(void* file, void* dst, uint32_t sz);
    void* __fastcall FUN_141b0ecc0(void* outBuf, uint32_t sz, uint32_t align);
    void __fastcall FUN_141b0ed40(void* buf);
    void __fastcall FUN_1401544d0(void* form, void* file);
    void __fastcall FUN_140051400(void* obj, void* file);
    bool __fastcall FUN_140131730(void* file);
    void __fastcall FUN_1401523a0(void* form, void* file, void* dst, uint32_t flag);
    void __fastcall FUN_1401b2cf0(void* s);
    void __fastcall FUN_1401b30b0(void* s, void* file);
    void __fastcall FUN_140159b90(void* form, void* s);
    void __fastcall FUN_141b427e0(void* s);
    void __fastcall FUN_140054e20(void* o, void* file);
    void __fastcall FUN_1401410d0(void* kw, void* file);
    void __fastcall FUN_140139650(void* dst, void* file);
}

struct _1402f0da0_Model {
    uint8_t pad00[0x30];
    uint64_t f30;
    float f38;
    uint32_t pad3C;
};

struct _1402f0da0_File {
    uint8_t pad00[0x2b8];
    uint32_t chunkSize;
};

struct _1402f0da0_TlsGuard {
    uint32_t saved;
    _1402f0da0_TlsGuard(uint32_t v) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~_1402f0da0_TlsGuard() { DAT_146a8c9c0 = saved; }
};

struct _1402f0da0_Buf {
    void* p;
    _1402f0da0_Buf(uint32_t sz) { FUN_141b0ecc0(this, sz, 8); }
    ~_1402f0da0_Buf() { FUN_141b0ed40(this); }
};
struct _1402f0da0_FullStr {
    uint64_t p;
    _1402f0da0_FullStr() { FUN_1401b2cf0(this); }
    ~_1402f0da0_FullStr() { FUN_141b427e0(this); }
};

struct _1402f0da0_Form {
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void __fastcall Call158(void* f) {}
    virtual void v160() {}
    virtual void __fastcall Call168(void* f) {}
    virtual void v170() {}
    virtual void v178() {}
    virtual void v180() {}
    virtual void v188() {}
    virtual void v190() {}
    virtual void v198() {}
    virtual void v1a0() {}
    virtual void v1a8() {}
    virtual void v1b0() {}
    virtual void v1b8() {}
    virtual void v1c0() {}
    virtual void v1c8() {}
    virtual void v1d0() {}
    virtual void __fastcall Call1D8(void* edid) {}
    virtual void v1e0() {}
    virtual void v1e8() {}
    virtual void v1f0() {}
    virtual void v1f8() {}
    virtual void v200() {}
    virtual void v208() {}
    virtual void v210() {}
    virtual void v218() {}
    virtual void* __fastcall Call220() { return 0; }
    uint8_t pad08[96];
    _1402f0da0_Model modl;
    uint8_t fA8[0x40];
    uint8_t fE8[0x10];
    uint8_t fF8[0x20];
    uint64_t f118;
    uint8_t f120[0x10];

    // src: reasoned name
    bool __fastcall Load(_1402f0da0_File* file);
};

bool __fastcall _1402f0da0_Form::Load(_1402f0da0_File* file) {
    FUN_140154520(this, file);
    for (int32_t tag = FUN_1401316e0(file); tag != 0; tag = FUN_140131730(file) ? FUN_1401316e0(file) : 0) {
        switch (tag) {
        case 0x44444f4d:
        case 0x44534f4d:
        case 0x4c444f4d:
        case 0x54444f4d:
            FUN_1401600f0(this ? &modl : 0, file);
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x43444f4d: {
            float v = 0.0f;
            FUN_1401317f0(file, &v, 4);
            _1402f0da0_Model* m = this ? &modl : 0;
            m->f38 = v;
            break;
        }
        case 0x44494445: {
            _1402f0da0_TlsGuard guard(0x62);
            _1402f0da0_Buf buf(file->chunkSize);
            void* p = buf.p;
            FUN_1401317f0(file, p, file->chunkSize);
            Call1D8(p);
            break;
        }
        case 0x444e424f:
            Call158(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            void* o = Call220();
            if (o) FUN_140051400(o, file);
            break;
        }
        case 0x4e525450:
            Call168(file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        case 0x53444f4d: {
            uint32_t v = 0;
            FUN_1401317f0(file, &v, 4);
            _1402f0da0_Model* m = this ? &modl : 0;
            m->f30 = v;
            break;
        }
        case 0x41544144:
            FUN_1401523a0(this, file, f120, 1);
            break;
        case 0x434d4144:
        case 0x44545344:
        case 0x54534544:
            FUN_140139650(this ? fE8 : 0, file);
            break;
        case 0x4c4c5546: {
            _1402f0da0_FullStr s;
            FUN_1401b30b0(&s, file);
            FUN_140159b90(this, &s);
            break;
        }
        case 0x4d414e53: {
            uint32_t v = 0;
            FUN_1401317f0(file, &v, 4);
            f118 = v;
            break;
        }
        case 0x53505250:
            FUN_140054e20(this ? fA8 : 0, file);
            break;
        case 0x5a49534b:
            FUN_1401410d0(fF8, file);
            break;
        }
    }
    return true;
}
}   // namespace f4m_1402f0da0
