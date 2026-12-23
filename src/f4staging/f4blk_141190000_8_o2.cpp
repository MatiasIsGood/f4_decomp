// src/f4staging/f4blk_141190000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141198380
namespace f4m_141198380 {
struct Object;
struct Localm18;

struct Member28_Object
{
	char data[0x8];
};

struct Member30_Object
{
	char data[0x30];
};

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	Member28_Object k28;
	Member30_Object k30;
	Member60_Object k60;
};

struct Localm18
{
	char pad00[0x10];
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_141024c40(void*, unsigned __int64);
void FUN_140e8f060(void*, unsigned __int64);
void FUN_140f3fe10(void*, unsigned __int64);
void FUN_14248b260(void*, void*);
void FUN_140f3fe30(void*);

void FUN_141198380(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_14108bbf0(auiArg1, apThis->u8);
	FUN_14108bbf0(auiArg1, apThis->u10);
	FUN_14108bbf0(auiArg1, apThis->u18);
	FUN_14108bbf0(auiArg1, apThis->u20);
	FUN_141024c40(&apThis->k30, auiArg1);
	FUN_140e8f060(&apThis->k28, auiArg1);
	FUN_140f3fe10(&kLocalm18, auiArg1);
	FUN_14248b260(&apThis->k60, &kLocalm18);
	FUN_140f3fe30(&kLocalm18);
}
}   // namespace f4m_141198380

// @f4 0x141198870
namespace f4m_141198870 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* DAT_146a8c8f0;

void FUN_1410c7fd0(CombatContext* context, bool flag);
void FUN_1410c7be0(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner141198870 {
    CombatTask* task;

    void FUN_141198870();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner141198870::FUN_141198870()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = DAT_146a8c8f0;
        FUN_1410c7fd0(context, true);
        FUN_1410c7be0(context);
    } else if (!task->IsRunning()) {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_141198870

// @f4 0x141198920
namespace f4m_141198920 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* FUN_14108b190(void* source);

void FUN_141198920(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = FUN_14108b190(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace f4m_141198920
