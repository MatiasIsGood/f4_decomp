// src/f4staging/f4blk_142090000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142091df0
namespace f4m_142091df0 {
// Scaleform::GFx::AS3::Tracer::EmitGetAbsObject2   // src: PC_PDB_2019 0x142091df0

namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

namespace TR { class State; }

// src: PDB 1.10.155 (SPtr<Instances::fl::GlobalObjectCPP>)
struct GlobalObjectRef
{
    Object* pObject;
};

// src: PDB 1.10.155 (HashSetLH<SPtr<GASRefCountBase>, ...>)
class AbsObjectSet
{
public:
    void* pTable;                       // 0x00
};

class VMAbcFile;

// src: PDB 1.10.155 (Scaleform::GFx::AS3::VM), only the read fields
class VM
{
public:
    unsigned char   Base[0x290];        // 0x000
    GlobalObjectRef GlobalObject;       // 0x290
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::VMAbcFile)
class VMAbcFile
{
public:
    unsigned char Base[0x28];           // 0x000  VMFile (ref-counted) part
    VM*           VMRef;                // 0x028  owning VM
    unsigned char FileData[0x70];       // 0x030
    AbsObjectSet  AbsObjects;           // 0x0a0  objects referenced by this file
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::CallFrame)
class CallFrame
{
public:
    unsigned char Base[0x28];           // 0x000
    VMAbcFile*    pFile;                // 0x028  ABC file being executed
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::Value)
class Value
{
public:
    unsigned long    Flags;             // 0x00  type / flags
    unsigned long    Reserved;          // 0x04
    unsigned __int64 Bonus;             // 0x08
    void*            VStr;              // 0x10  VS union value
};

class Tracer
{
public:
    unsigned char    Base[0x20];        // 0x00
    const CallFrame* CF;                // 0x20  const CallFrame& current frame

    void FUN_142091df0(TR::State& st, const Value& value);
};

void FUN_1420c2d80(Tracer* tracer, int opcode, unsigned __int64 operand);
void FUN_142054280(AbsObjectSet& set, AbsObjectSet& hash, Object* const& object);

void Tracer::FUN_142091df0(TR::State& st, const Value& value)
{
    int kind = (int)(value.Flags & 0x1F);   // type of the value being resolved
    int offset;

    switch (kind)
    {
    case 11:
        offset = 6;
        break;
    case 12:
        offset = 0;
        break;
    case 13:
        offset = 2;
        break;
    case 14:
        offset = 4;
        break;
    default:
        offset = -1;
        break;
    }
    FUN_1420c2d80(this, 0xB5, (unsigned __int64)value.VStr + offset);

    VMAbcFile* pFile = CF->pFile;
    if (value.VStr != pFile->VMRef->GlobalObject.pObject)
        FUN_142054280(pFile->AbsObjects, pFile->AbsObjects, (Object*)value.VStr);
}

}}}
}   // namespace f4m_142091df0

// @f4 0x142091e90
namespace f4m_142091e90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_142091df0(Object*, void*, void*);
void FUN_142092cc0(Object*, void*);
Object5* FUN_1420ae7f0(void*, void*, void*, unsigned char);

bool FUN_142091e90(Object* apArg1, void* apArg2, Object4* apArg3, unsigned char apArg4)
{
    Object5* result = (Object5*)(FUN_1420ae7f0(apArg1->m20->m28->m28, apArg3, apArg3, apArg4));
    if ((apArg3->m0 & 0x1f) != 0xd)
    {
        unsigned char result2 = result->vf3();
        if (result2 == 0)
        {
            return 0;
        }
    }
    if (apArg4 != 0)
    {
        FUN_142092cc0(apArg1, apArg2);
    }
    FUN_142091df0(apArg1, apArg2, apArg3);
    return true;
}
}   // namespace f4m_142091e90
