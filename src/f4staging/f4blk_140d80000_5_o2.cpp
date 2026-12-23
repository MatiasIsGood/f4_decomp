// src/f4staging/f4blk_140d80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140d85010
namespace f4m_140d85010 {
struct Object;
struct Actor;

struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

struct Actor
{
    void SetPlayerResistingArrest(bool, void*);

};

extern Object* DAT_145aa4388;
void FUN_1405a55c0(void*, bool, bool);  // TESFaction::SetPCAnEnemy (src: PDB 1.10.155)
void FUN_1405a6080(void*);  // TESFaction::SetUpResistArrestTimeStamp (src: PDB 1.10.155)
void FUN_1405a60d0(void*);  // TESFaction::RemoveResistArrestTimeStamp (src: PDB 1.10.155)
void FUN_140e2cc70(void*, bool);  // AIProcess::SetEndAlarm (src: PDB 1.10.155)
void FUN_140e447d0(void*, bool);  // AIProcess::SetArrested (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void Actor::SetPlayerResistingArrest(bool chase, void* faction)
{
    if (faction != NULL)
    {
        if (chase)
        {
            FUN_1405a55c0(faction, true, true);
            FUN_140e2cc70(DAT_145aa4388->unknown300, false);
            FUN_140e447d0(DAT_145aa4388->unknown300, false);
            FUN_1405a6080(faction);
            return;
        }
        FUN_1405a60d0(faction);
    }
}
}   // namespace f4m_140d85010

// @f4 0x140d85160
namespace f4m_140d85160 {
void FUN_140d77c50(void* self, void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7, bool b8) throw();
void FUN_140d852d0(void* self, void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7) throw();

struct Obj_140d85160
{
    void FUN_140d85160(void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7, bool b8);
};

void Obj_140d85160::FUN_140d85160(void* a, float f2, float f3, void* p4, void* p5, bool b6, bool b7, bool b8)
{
    if (p4 || p5)
    {
        FUN_140d77c50(this, a, f2, f3, p4, p5, b8, false, false);
        FUN_140d852d0(this, a, f2, f3, p4, p5, b6, b7);
    }
}
}   // namespace f4m_140d85160

// @f4 0x140d85230
namespace f4m_140d85230 {
struct Arg1;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	char padc0[0x8];
	float fc8;
	char padcc[0x4];
	Memberd0_Arg1 kd0;
};

unsigned __int64 FUN_14040f290(Arg1*);
void FUN_140d85160(unsigned __int64, void*, float, float, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char);

void FUN_140d85230(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2, unsigned char auiArg3, unsigned char auiArg4)
{
	unsigned __int64 v0 = apArg1->ub8;
	unsigned __int64 r0 = FUN_14040f290(apArg1);
	unsigned __int64 v1 = r0;
	FUN_140d85160(auiArg0, &apArg1->kd0, apArg1->fc8, 0.0f, v0, v1, (unsigned char)((unsigned char)auiArg2), (unsigned char)((unsigned char)auiArg3), (unsigned char)((unsigned char)auiArg4));
}
}   // namespace f4m_140d85230

// @f4 0x140d85d90
namespace f4m_140d85d90 {
// addr: 0x140d85d90
// src: reasoned from PC_PDB_2019 0x140d85d90

class BSScrapArrayAllocator;

extern float DAT_143792b80;

void FUN_141b10d00(void* array);
void FUN_141b10d50(void* array, void* functor, uint32_t capacity, uint32_t itemSize);
void FUN_141b10fc0(void* array);
void FUN_141b114b0(void* allocator);
bool FUN_140d85b20(void* actor, void* followers);
float FUN_140d85e50(void* actor, void* followers, float spacing);

struct ScrapArray_140d85d90 {
    void* heap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

float FUN_140d85d90(void* actor)
{
    float result = 0.0f;
    ScrapArray_140d85d90 followers;
    followers.heap = 0;
    followers.data = 0;
    followers.capacity = 0;
    FUN_141b10d00(&followers.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(&followers));
    FUN_141b10d50(&followers.base, &functor, 0x20, 8);
    if (FUN_140d85b20(actor, &followers))
        result = FUN_140d85e50(actor, &followers, DAT_143792b80);
    if (followers.data) {
        FUN_141b114b0(&followers);
        followers.base.size = 0;
    }
    FUN_141b10fc0(&followers.base);
    return result;
}
}   // namespace f4m_140d85d90

// @f4 0x140d85e50
namespace f4m_140d85e50 {
class ScrapHeap;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return this->size; }
    T GetAt(unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class ActorMover
{
public:
    bool DidPathingFail() const;
};

class ActorState
{
public:
    float GetMovementRadius() const { return vtable->doGetMovementRadius(this); }

private:
    struct VTable
    {
        void* precedingMethods[0x58 / sizeof(void*)];
        float (*doGetMovementRadius)(const ActorState*);
    };

    const VTable* vtable;
};

class Actor
{
public:
    ActorMover* GetCurrentActorMover() const;
    float ComputeOffsetForFollowers(const BSScrapArray<Actor*>& followers, float spacing);

private:
    char precedingActorState[0x128];
    ActorState actorState;
};

// src: PC_PDB_2019 0x140d85e50
float Actor::ComputeOffsetForFollowers(const BSScrapArray<Actor*>& followers, float spacing)
{
    float offset = 0.0f;
    if (followers.GetSize()) {
        for (unsigned int index = 0; index < followers.GetSize(); ++index) {
            if (!followers.GetAt(index)->GetCurrentActorMover()->DidPathingFail())
                offset += followers.GetAt(index)->actorState.GetMovementRadius() * 2.0f + spacing;
        }
        offset -= followers.GetAt(0)->actorState.GetMovementRadius();
        offset += actorState.GetMovementRadius();
    }
    return offset;
}
}   // namespace f4m_140d85e50
