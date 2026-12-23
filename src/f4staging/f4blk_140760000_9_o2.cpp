// src/f4staging/f4blk_140760000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140769bc0
namespace f4m_140769bc0 {
struct Obj
{
    void** vtable; // +0x0
    long refCount; // +0x8

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            ((void (*)(Obj*, int))vtable[0])(this, 1);
        }
    }
};

struct Object3
{
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void find(void*, float, void*);
};

struct StackObj58
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct StackObj78
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct StackObjc8
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct StackObja8
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct BigObj
{
    uint8_t pad0[0x170];
    float m170;
    uint8_t pad174[0x22c];
    float m3a0;
};

struct Frame
{
    unsigned short goalTri; // +0x0
    unsigned short reserved; // +0x2
    unsigned short startTri; // +0x4
    Obj* startMesh; // +0x8
    Obj* goalMesh; // +0x10
    StackObj58 infos; // +0x18
    int req1; // +0x30
    StackObj78 ignoreBadNodes; // +0x38
    int req2; // +0x50
    uint32_t reserved2; // +0x54
    uint8_t retPoint[0x10]; // +0x58
    StackObja8 goalNode; // +0x68
    StackObjc8 startNode; // +0x88
    uint8_t retLoc[0x38]; // +0xa8
    uint8_t storage[0x150]; // +0xe0
    uint8_t search[0x1e0]; // +0x230
};

extern "C" Object3* DAT_145a060e0;
extern "C" void FUN_14077b5a0(void*);
extern "C" void FUN_14078c1b0(void*, void*, void*, void*);
extern "C" void FUN_14078c230(void*);
extern "C" void FUN_14078c5b0(void*, void*, void*, void*, void*, void*, float);
extern "C" void FUN_140797970(void*);
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b114b0(void*);
extern "C" void FUN_142488de0(void*, void*);
extern "C" void FUN_1424891c0(void*);
extern "C" void FUN_1424892e0(void*, void*);
extern "C" bool FUN_1424898f0(void*, void*, void*);
extern "C" bool FUN_142489a90(Obj*);

void* FUN_140769bc0(void* apThis, void* aStartLocation, void* aGoalLocation, void* afMaxPathingDistance, float apArg5)
{
    Frame f;
    float maxDist;

    if (FUN_142489a90((Obj*)aGoalLocation))
    {
        f.startMesh = 0;
        if (FUN_1424898f0(aGoalLocation, &f.startMesh, &f.startTri))
        {
            f.startNode.m0 = f.startMesh;
            f.startNode.m8 = f.startTri;
            if (f.startMesh != 0)
            {
                f.startMesh->Release();
            }

            f.goalNode.m0 = 0;
            f.goalNode.m8 = 0xffff;
            if (FUN_142489a90((Obj*)afMaxPathingDistance))
            {
                f.goalMesh = 0;
                if (FUN_1424898f0(afMaxPathingDistance, &f.goalMesh, &f.goalTri))
                {
                    f.goalNode.m0 = f.goalMesh;
                    f.goalNode.m8 = f.goalTri;
                }
                if (f.goalMesh != 0)
                {
                    f.goalMesh->Release();
                }
            }

            FUN_140797970(f.storage);
            f.infos.m0 = 0;
            f.infos.m8 = 0;
            f.infos.m10 = 0;
            FUN_141b10d00(&f.req1);
            maxDist = ((BigObj*)aGoalLocation)->m3a0;
            DAT_145a060e0->find(aGoalLocation, apArg5, &f.infos);
            f.ignoreBadNodes.m0 = 0;
            f.ignoreBadNodes.m8 = 0;
            f.ignoreBadNodes.m10 = 0;
            FUN_141b10d00(&f.req2);
            FUN_14078c1b0(f.search, f.storage, &f.infos, &f.ignoreBadNodes);
            FUN_14078c5b0(f.search, f.retPoint, aGoalLocation, &f.startNode, afMaxPathingDistance, &f.goalNode, apArg5);
            FUN_142488de0(f.retLoc, aGoalLocation);
            FUN_1424892e0(f.retLoc, f.retPoint);
            FUN_142488de0(aStartLocation, f.retLoc);
            FUN_1424891c0(f.retLoc);
            FUN_14078c230(f.search);
            if (f.ignoreBadNodes.m8 != 0)
            {
                FUN_141b114b0(&f.ignoreBadNodes);
                f.req2 = 0;
            }
            FUN_141b10fc0(&f.req2);
            if (f.infos.m8 != 0)
            {
                FUN_141b114b0(&f.infos);
                f.req1 = 0;
            }
            FUN_141b10fc0(&f.req1);
            FUN_14077b5a0(f.storage);
        }
        else
        {
            FUN_142488de0(aStartLocation, aGoalLocation);
            if (f.startMesh != 0)
            {
                f.startMesh->Release();
            }
        }
    }
    else
    {
        FUN_142488de0(aStartLocation, aGoalLocation);
    }
    return aStartLocation;
}
}   // namespace f4m_140769bc0
