// src/f4staging/f4blk_141110000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141114000
namespace f4m_141114000 {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int FUN_142936bcc(void (__cdecl* function)(void));

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void FUN_141b41d40(BSFixedString* self, const char* name);

// The one-time "CombatBehaviorTreeNodeObject" name, its construction flag and
// the destructor the exit handler runs.
extern "C" BSFixedString DAT_145ad91d8;
extern "C" uint32_t DAT_145ad91e0;
extern "C" char DAT_142bec180;

// Returns the shared name of a node object, building it on first use.  src: RTTI
BSFixedString* FUN_141114000()
{
    if ((DAT_145ad91e0 & 1) == 0) {
        DAT_145ad91e0 |= 1;
        FUN_141b41d40(&DAT_145ad91d8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142bec180));
    }
    return &DAT_145ad91d8;
}
}   // namespace f4m_141114000

// @f4 0x141114060
namespace f4m_141114060 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad9220;
extern FixedString DAT_145ad9218;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bec190();

// Combat behavior tree node object (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData...>).
struct CombatBehaviorNodeObject
{
    void* vtable;

    const FixedString* FUN_141114060() const;
};

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorNodeObject::FUN_141114060() const
{
    if (!(DAT_145ad9220 & 1))
    {
        DAT_145ad9220 |= 1;
        FUN_141b41d40(&DAT_145ad9218, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bec190);
    }
    return &DAT_145ad9218;
}
}   // namespace f4m_141114060

// @f4 0x1411140c0
namespace f4m_1411140c0 {
void FUN_141112a60();

void FUN_1411140c0(void)
{
    FUN_141112a60();
    return;
}
}   // namespace f4m_1411140c0

// @f4 0x1411140d0
namespace f4m_1411140d0 {
extern "C" uint64_t FUN_1411140d0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);
    
    masked_idx &= r8;
    masked_idx *= 0x38;
    
    return masked_idx + rdx;
}
}   // namespace f4m_1411140d0

// @f4 0x1411140f0
namespace f4m_1411140f0 {
extern "C" uint64_t FUN_1411140f0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x4);
    uint64_t masked_idx = static_cast<uint64_t>(val - 1);
    
    masked_idx &= r8;
    masked_idx *= 0x38;
    
    return masked_idx + rdx;
}
}   // namespace f4m_1411140f0

// @f4 0x141114110
namespace f4m_141114110 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141114110(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141114110

// @f4 0x141114120
namespace f4m_141114120 {
struct EntryNode0120_141114120
{
    void* data;
};

void FUN_141114120(uint32_t* bucketCount, void* bucket)
{
    if (!bucket)
        return;

    uint32_t count = *(uint32_t*)((uint8_t*)bucketCount + 4);
    if (!count)
        return;

    EntryNode0120_141114120* entry = (EntryNode0120_141114120*)((uint8_t*)bucket + 0x30);
    while (count--) {
        entry->data = 0;
        entry = (EntryNode0120_141114120*)((uint8_t*)entry + 0x38);
    }
}
}   // namespace f4m_141114120

// @f4 0x141114680
namespace f4m_141114680 {
struct SoundManager;
struct SoundRequestData;

struct SoundRequest
{
    const SoundRequestData* Data() const
    {
        return reinterpret_cast<const SoundRequestData*>(reinterpret_cast<const uint8_t*>(this) + 8);
    }
};

struct ScheduledSound
{
    float startTime;
    float delay;

    uint8_t& Revision()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x2e);
    }
};

struct SoundSchedule
{
    float duration;
    ScheduledSound* timeBuckets[20];
    ScheduledSound* last;
    ScheduledSound* current;
};

struct SoundTransition
{
    SoundManager* source;
};

struct SoundManager
{
    SoundSchedule& Schedule()
    {
        return *reinterpret_cast<SoundSchedule*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }

    const SoundRequest*& DeferredRequest()
    {
        return *reinterpret_cast<const SoundRequest**>(reinterpret_cast<uint8_t*>(this) + 0x1c0);
    }

    SoundTransition& Transition()
    {
        return *reinterpret_cast<SoundTransition*>(reinterpret_cast<uint8_t*>(this) + 0x1d0);
    }
};

uint32_t FUN_141114140(SoundTransition* transition, const SoundRequestData* request);
void FUN_1411e6ac0(SoundManager* manager, const SoundRequest* request);
void FUN_14086baf0(SoundManager* manager);
void FUN_140869810(SoundSchedule* schedule, ScheduledSound* sound);

inline void ApplyTransitionDelay(SoundSchedule& schedule, ScheduledSound* current, float delay)
{
    if (delay > 0.0f)
    {
        delay = delay * 2.0f + 1024.0f;
        if (delay >= FLT_MAX)
            return;
    }
    else
    {
        delay = 0.0f;
    }

    current->delay = delay;
    ++current->Revision();
    FUN_140869810(&schedule, current);
}

bool FUN_141114680(SoundManager* manager, const SoundRequest* request)
{
    const uint32_t status = FUN_141114140(&manager->Transition(), request->Data());
    if (status == 5)
    {
        FUN_1411e6ac0(manager, request);
        FUN_14086baf0(manager);
    }
    else if (status == 2)
    {
        manager->DeferredRequest() = request;
    }
    else if (status == 3)
    {
        ScheduledSound* current = manager->Schedule().current;
        float delay = manager->Transition().source->Schedule().current->delay;
        ApplyTransitionDelay(manager->Schedule(), current, delay);
    }
    return status == 1;
}
}   // namespace f4m_141114680

// @f4 0x141114990
namespace f4m_141114990 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141108ee0(void* self, void* param);

struct Container_141114990 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_141114990(Container_141114990* self, Container_141114990* param_rdx, void* param_r8)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* entry = (uint8_t*)param_rdx->unk00 + oldSize;
    if (entry != nullptr) {
        *(uint32_t*)(entry + 0x10) = 0xff7fffff;
        *(uint32_t*)(entry + 0x14) = 0xff7fffff;
        *(uint64_t*)(entry + 0) = 0;
        *(uint64_t*)(entry + 8) = 0;
    }
    uint8_t* target = (uint8_t*)param_rdx->unk00 + param_rdx->unk120;
    FUN_141108ee0(target, param_r8);
}
}   // namespace f4m_141114990

// @f4 0x141114aa0
namespace f4m_141114aa0 {
// Byte stack the behavior tree builds its contexts on.
struct CombatBehaviorStack
{
    uint8_t* data;        // 0x00
    uint32_t capacity;    // 0x08
    uint32_t top;         // 0x0c
    uint8_t pad10[0x110];
    uint32_t nodeOffset;  // 0x120

    uint32_t Allocate(uint32_t size);
};

void FUN_14086c050(CombatBehaviorStack* stack, uint32_t size);

// Reserves size bytes on top of the stack and returns their offset.
inline uint32_t CombatBehaviorStack::Allocate(uint32_t size)
{
    uint32_t newTop = top + size;
    FUN_14086c050(this, newTop);
    uint32_t offset = top;
    top = newTop;
    return offset;
}

// Lateral attack location search state: two references and two scores starting at the lowest float.
struct LateralAttackLocationData
{
    void* first;
    void* second;
    float bestScore;
    float secondScore;

    LateralAttackLocationData() : first(0), second(0), bestScore(-3.402823466e+38f), secondScore(-3.402823466e+38f) {}
};

void FUN_141108110(void* node, void* source);

struct FindLateralAttackLocationNode
{
    void FUN_141114aa0(CombatBehaviorStack* stack, void* source);
};

// Pushes fresh search state onto the stack, then hands over to the node recorded on the stack.
void FindLateralAttackLocationNode::FUN_141114aa0(CombatBehaviorStack* stack, void* source)
{
    uint32_t offset = stack->Allocate(sizeof(LateralAttackLocationData));
    new (stack->data + offset) LateralAttackLocationData();
    FUN_141108110(stack->data + stack->nodeOffset, source);
}
}   // namespace f4m_141114aa0

// @f4 0x141114b10
namespace f4m_141114b10 {
void FUN_14086c050(void*, int);

void FUN_141114b10(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_141114b10

// @f4 0x141114be0
namespace f4m_141114be0 {
// Reference-counted object: the count at +8, deletion through the second virtual.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

struct SubRecord198
{
	void* m_data;  // 00
};

void FUN_1408aaae0(SubRecord198* a_record, LoadSource* a_source);
NiRefObject* FUN_14108b190(LoadSource* a_source);

struct SubRecordA0
{
	void* m_data;  // 00
};

void FUN_1411ecfc0(SubRecordA0* a_record, LoadSource* a_source);

class LoadedObjectWithRecords;

void FUN_141114b40(LoadedObjectWithRecords* a_object, LoadSource* a_source);

// Loads the first part through FUN_141114b40, then the object pointer at +0x30, the records at +0x38 and +0x40 and
// the record at +0xa0 from the source.
class LoadedObjectWithRecords
{
public:
	void FUN_141114be0(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	SubRecord198           m_first;   // 38
	SubRecord198           m_second;  // 40
	void*                  unk48;     // 48
	void*                  unk50;     // 50
	void*                  unk58;     // 58
	void*                  unk60;     // 60
	void*                  unk68;     // 68
	void*                  unk70;     // 70
	void*                  unk78;     // 78
	void*                  unk80;     // 80
	void*                  unk88;     // 88
	void*                  unk90;     // 90
	void*                  unk98;     // 98
	SubRecordA0            m_third;   // A0
};

void LoadedObjectWithRecords::FUN_141114be0(LoadSource* a_source)
{
	FUN_141114b40(this, a_source);
	m_object = FUN_14108b190(a_source);
	FUN_1408aaae0(&m_first, a_source);
	FUN_1408aaae0(&m_second, a_source);
	FUN_1411ecfc0(&m_third, a_source);
}
}   // namespace f4m_141114be0

// @f4 0x141114c60
namespace f4m_141114c60 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void UpdatePath(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    int mode;
    uint32_t unkBC;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t subD0_00;
    uint64_t subD0_08;
    uint64_t subD0_10;
    uint64_t subD0_18;
    uint64_t subD0_20;
    uint64_t subD0_28;
    uint64_t subD0_30;
    uint64_t subD0_38;
    uint64_t subD0_40;
    uint64_t subD0_48;
    uint64_t subD0_50;
    uint64_t subD0_58;
    uint64_t subD0_60;
    uint64_t subD0_68;
    uint64_t subD0_70;
    uint64_t subD0_78;
    uint64_t subD0_80;
    uint64_t subD0_88;
    uint64_t subD0_90;
    uint64_t subD0_98;
    uint64_t subD0_a0;
    uint64_t subD0_a8;
    uint64_t subD0_b0;
    uint64_t sub188;
};

extern "C" {
void FUN_140878840(CombatPathT* self, void* arg);
void FUN_141114be0(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::UpdatePath(void* arg) {
    FUN_140878840(this, arg);
    FUN_141114be0(&subD0_00, arg);
    FUN_1411dd5b0(&sub188, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141114c60

// @f4 0x141114dd0
namespace f4m_141114dd0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_141114dd0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub1_18;
    uint64_t sub1_20;
    uint64_t sub1_28;
    uint64_t sub1_30;
    uint64_t sub1_38;
    uint64_t sub1_40;
    uint64_t sub1_48;
    uint64_t sub1_50;
    uint64_t sub1_58;
    uint64_t sub1_60;
    uint64_t sub1_68;
    uint64_t sub1_70;
    uint64_t sub1_78;
    uint64_t sub1_80;
    uint64_t sub1_88;
    uint64_t sub1_90;
    uint64_t sub1_98;
    uint64_t sub1_a0;
    uint64_t sub1_a8;
    uint64_t sub1_b0;
    uint64_t sub2;
};

extern "C" {
void FUN_140878a10(CombatPathT* self, void* arg);
void FUN_141114be0(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_141114dd0(void* arg) {
    FUN_140878a10(this, arg);
    FUN_141114be0(&sub1_00, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141114dd0

// @f4 0x141114f40
namespace f4m_141114f40 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_141114f40(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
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
    uint64_t sub2;
};

extern "C" {
void FUN_1408abd00(CombatPathT* self, void* arg);
void FUN_141114be0(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_141114f40(void* arg) {
    FUN_1408abd00(this, arg);
    FUN_141114be0(&sub1, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141114f40
