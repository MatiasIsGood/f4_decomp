// src/f4staging/f4blk_142140000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142149750
namespace f4m_142149750 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
namespace Scaleform { namespace Render {
class HAL {
public:
    virtual ~HAL();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
};
namespace D3D1x {
class ShaderManager { public: virtual ~ShaderManager(); uint64_t unk08; };
class ShaderInterface;
}
template <class SManager, class SInterface>
class __declspec(novtable) ShaderHAL : public HAL {
public:
    void* FUN_142149750(unsigned int flags);   // scalar deleting destructor (unnamed)
    SManager SManager_;   // 358
};
}}

using namespace Scaleform::Render;
typedef ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface> D3DShaderHAL;

// unnamed scalar deleting destructor of ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>
template <>
void* D3DShaderHAL::FUN_142149750(unsigned int flags) {
    this->D3DShaderHAL::~ShaderHAL();
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_142149750

// @f4 0x142149ca0
namespace f4m_142149ca0 {
void FUN_140003110(void*);
void FUN_14210ead0(void*);

namespace Scaleform {

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    // src: PC_PDB_2019 0x14210ec90
    void Release();
};

}

struct RenderTarget_142149ca0
{
    virtual void Method00();
    virtual void Method08();
    virtual void Release();
};

struct TargetPointer_142149ca0
{
    RenderTarget_142149ca0* object;

    ~TargetPointer_142149ca0()
    {
        if (object)
            object->Release();
    }
};

struct SharedPointer_142149ca0
{
    Scaleform::RefCountVImpl* object;

    ~SharedPointer_142149ca0()
    {
        if (object)
            object->Release();
    }
};

struct MatrixData_142149ca0
{
    char pad000[0x288];

    ~MatrixData_142149ca0()
    {
        FUN_14210ead0(this);
    }
};

struct MatrixState_142149ca0
{
    MatrixData_142149ca0 data;
    SharedPointer_142149ca0 shared;
    char pad290[0x30];
};

struct RenderTargetEntry_142149ca0
{
    TargetPointer_142149ca0 renderTarget;
    char pad008[8];
    MatrixState_142149ca0 oldMatrixState;
};

// src: PC_PDB_2019 0x142149ca0
RenderTargetEntry_142149ca0* FUN_142149ca0(RenderTargetEntry_142149ca0* entry, unsigned int flags)
{
    entry->~RenderTargetEntry_142149ca0();
    if (flags & 1)
        FUN_140003110(entry);
    return entry;
}
}   // namespace f4m_142149ca0
