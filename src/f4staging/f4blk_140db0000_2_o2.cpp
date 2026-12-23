// src/f4staging/f4blk_140db0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140db2280
namespace f4m_140db2280 {
void FUN_140f2a540(char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140db2280(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x318));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg1 + 0x10));
        FUN_140f2a540(value1, value2);
    }
    return 1;
}
}   // namespace f4m_140db2280

// @f4 0x140db22b0
namespace f4m_140db22b0 {
void FUN_140d73770(void*, float, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140db22b0(void* arg0, char* arg1, void* arg2, void* arg3)
{
    float value1 = *reinterpret_cast<float*>((arg1 + 0x18));
    FUN_140d73770(arg0, value1, arg2, arg3);
    return 1;
}
}   // namespace f4m_140db22b0

// @f4 0x140db22d0
namespace f4m_140db22d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual float vf14(Object*);
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};


int FUN_140e44ad0(void*, float);
void FUN_140e44b80(void*, void*, int, int);
void FUN_140e492f0(void*, unsigned char);

int FUN_140db22d0(Object3* apArg1, Object* apArg2)
{
    void* value2 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        Object2* value = apArg2->m10;
        _InterlockedIncrement((long*)&apArg2->m10->m8);
        if (value != 0)
        {
            if (apArg1->m300 != 0)
            {
                if (value->vf14(apArg2) > 0.0f && (FUN_140e44ad0(apArg1->m300, 0.0f)) == 0)
                {
                    FUN_140e44b80(apArg1->m300, apArg1, 0, 0);
                    FUN_140e492f0(apArg1->m300, 1);
                }
            }
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->vf0(1);
            }
        }
        value2 = value;
    }
    return 1;
}
}   // namespace f4m_140db22d0

// @f4 0x140db2370
namespace f4m_140db2370 {
// Processes one element and returns 1 to continue.  src: reasoned name
extern "C" int FUN_140db0fc0(void* aSelf, void* aElement);

// One element of the container.  src: reasoned name
struct Element
{
    char m_auData[0x50];
};

// The element container.  src: reasoned name
struct ElementContainer
{
    char pad000[0x10];
    Element* m_pElements;    // 0x10
    char pad018[0x08];
    unsigned int m_uCount;   // 0x20
};

// Processes the container's elements until one reports it is done.
// src: reasoned name
void FUN_140db2370(void* self, ElementContainer* container)
{
    int result = 1;
    for (unsigned int i = 0; i < container->m_uCount; ++i)
    {
        if (result != 1)
            break;
        result = FUN_140db0fc0(self, &container->m_pElements[i]);
    }
}
}   // namespace f4m_140db2370

// @f4 0x140db23d0
namespace f4m_140db23d0 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class MovementMessagePathCleared;
class Actor;

bool HasOptionalByteAt10Offset57F(const unsigned char* const* process);

class AIProcess {
public:
    enum FADE_STATE { kFadedOut = 2 };
    enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess = 0 };

    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(processType); }
    FADE_STATE GetFadeState() const;
    bool ShouldRestoreFadeOnPathCleared() const
    {
        return HasOptionalByteAt10Offset57F(reinterpret_cast<const unsigned char* const*>(this));
    }
    void ForceFadeToNormal(Actor* actor);

private:
    char beforeProcessType[0xdf];
    uint8_t processType;
};

class Actor {
public:
    BSContainer::ForEachResult OnPathCleared(const MovementMessagePathCleared& message);

private:
    AIProcess::PROCESS_TYPE GetCurrentProcessType() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessType() : AIProcess::kInvalidProcess;
    }

    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140db23d0
BSContainer::ForEachResult Actor::OnPathCleared(const MovementMessagePathCleared&)
{
    if (GetCurrentProcessType() == AIProcess::kHighProcess &&
        pCurrentProcess->GetFadeState() == AIProcess::kFadedOut && pCurrentProcess->ShouldRestoreFadeOnPathCleared()) {
        pCurrentProcess->ForceFadeToNormal(this);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140db23d0

// @f4 0x140db2430
namespace f4m_140db2430 {
// Reasoned: hands the object to the visitor (virtual at 0x38) and continues.
class FUN_140db2430_Visitor
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void Visit(void* object); // 0x38
};

int32_t FUN_140db2430(void* object, FUN_140db2430_Visitor* visitor)
{
    visitor->Visit(object);
    return 1;
}
}   // namespace f4m_140db2430

// @f4 0x140db2460
namespace f4m_140db2460 {
extern void* DAT_145ac6b70;
void FUN_140def220(void*, void*, void*);

void FUN_140db2460(void* apArg1, void* apArg2)
{
    FUN_140def220(DAT_145ac6b70, apArg1, apArg2);
}
}   // namespace f4m_140db2460

// @f4 0x140db2770
namespace f4m_140db2770 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Arg1
{
	unsigned int u0;
};

unsigned char FUN_140e386a0(unsigned __int64, Object*, unsigned int);

unsigned char FUN_140db2770(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = FUN_140e386a0(v0, apThis, apArg1->u0);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_140db2770
