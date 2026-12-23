// src/f4staging/f4blk_142750000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1427590c0
namespace f4m_1427590c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427590c0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427590c0

// @f4 0x142759100
namespace f4m_142759100 {
void FUN_142758910(void*);

void* FUN_142759100(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142758910(ptr);
    return apArg1;
}
}   // namespace f4m_142759100

// @f4 0x142759120
namespace f4m_142759120 {
struct PoolNode142759120 {
    char pad[0x30];
    void* next;
    char pad38[0x30];
    uint32_t count;
};

struct NodePool142759120 {
    char pad[8];
    uint32_t used;
    uint32_t kind;
    PoolNode142759120* head;
    void* tail;
};

void FUN_141b13830(NodePool142759120* pool);
PoolNode142759120* FUN_141b138a0(NodePool142759120* pool, uint32_t size);

// src: reasoned name (initializes the pool and allocates its first node)
NodePool142759120* InitNodePool(NodePool142759120* pool)
{
    FUN_141b13830(pool);
    pool->kind = 6;
    pool->used = 0;
    pool->head = 0;
    pool->tail = 0;
    PoolNode142759120* node = FUN_141b138a0(pool, 0x80);
    node->count = 0;
    node->next = 0;
    pool->head = node;
    return pool;
}
}   // namespace f4m_142759120

// @f4 0x142759170
namespace f4m_142759170 {
uint64_t FUN_1426ed160(uint64_t);

uint64_t FUN_142759170(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value101;
    if (!(value101 != 1)) {
        if (!(arg1 + 0x8 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (value391 & 0xfffffffffffffffeULL);
            if (!((value391 & 0xfffffffffffffffeULL) == 0)) {
                FUN_1426ed160((value391 & 0xfffffffffffffffeULL));
            }
            const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value571;
        }
    } else {
        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value831;
    }
    result = arg1;
    return result;
}
}   // namespace f4m_142759170

// @f4 0x1427592c0
namespace f4m_1427592c0 {
extern void* DAT_14307d5b0;

struct Node_1427592c0
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    Node_1427592c0* next;              
};

struct Pool_1427592c0
{
    void* vtable;                      
    long lock;                         
    Node_1427592c0* head;              
    Node_1427592c0 nodes[1024];        
};

Pool_1427592c0* FUN_1427592c0(Pool_1427592c0* pool)
{
    pool->vtable = &DAT_14307d5b0;
    Node_1427592c0* first = &pool->nodes[0];
    pool->lock = 0;
    pool->head = 0;

    Node_1427592c0* node = first;
    for (int i = 1023; i >= 0; --i)
    {
        node->next = 0;
        ++node;
    }

    pool->head = first;

    while (_InterlockedCompareExchange((long*)&pool->lock, 1, 0) != 0)
    {
    }
    _mm_mfence();

    Node_1427592c0* current = first;
    for (uint64_t i = 0; i < 1023; ++i)
    {
        current->next = current + 1;
        ++current;
    }
    current->next = 0;

    _mm_mfence();
    _InterlockedCompareExchange((long*)&pool->lock, 0, 1);

    return pool;
}
}   // namespace f4m_1427592c0

// @f4 0x142759350
namespace f4m_142759350 {
struct Obj;

Obj* FUN_142759350(Obj* self)
{
    return self;
}
}   // namespace f4m_142759350

// @f4 0x142759360
namespace f4m_142759360 {
struct Holder;

Holder* FUN_142759360(Holder* self)
{
    return self;
}
}   // namespace f4m_142759360

// @f4 0x142759370
namespace f4m_142759370 {
// src: RTTI (vtable of BSScript::Internal::CachedErrorMessageImpl<lambda_0333d019...>);
// the two helpers are the base constructor and the smart-pointer member constructor.
extern "C" void FUN_14270a120(void* self);
extern "C" void* FUN_141b41ca0(void* self);
extern "C" char DAT_14307f920[];

void* FUN_142759370(void* self, uint64_t message)
{
    FUN_14270a120(self);
    *(uint64_t*)((char*)self + 8) = message;
    *(uint64_t*)self = (uint64_t)&DAT_14307f920;
    FUN_141b41ca0((char*)self + 0x10);
    return self;
}
}   // namespace f4m_142759370

// @f4 0x1427593b0
namespace f4m_1427593b0 {
extern void* DAT_14307fb48[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427593b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb48;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427593b0

// @f4 0x1427593f0
namespace f4m_1427593f0 {
extern void* DAT_14307f8f0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427593f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8f0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427593f0

// @f4 0x142759430
namespace f4m_142759430 {
extern void* DAT_14307fa40[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759430(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa40;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759430

// @f4 0x142759470
namespace f4m_142759470 {
extern void* DAT_14307f878[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759470(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f878;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759470

// @f4 0x1427594b0
namespace f4m_1427594b0 {
extern void* DAT_14307f938[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427594b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f938;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427594b0

// @f4 0x1427594f0
namespace f4m_1427594f0 {
extern void* DAT_14307fb30[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427594f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb30;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427594f0

// @f4 0x142759530
namespace f4m_142759530 {
struct CachedErrorMessageStorage {
    const void* const* vtable;
    const void* messageContext;
    unsigned char messageData;
};

extern const void* const DAT_14307fb18[];
void FUN_14270a120(CachedErrorMessageStorage* message);
void FUN_141b41ca0(void* messageData);

// src: RTTI CachedErrorMessageImpl; REASONED initializes the cached message and its context.
CachedErrorMessageStorage* InitializeCachedErrorMessage(CachedErrorMessageStorage* message,
                                                       const void* context) {
    FUN_14270a120(message);
    message->messageContext = context;
    message->vtable = DAT_14307fb18;
    FUN_141b41ca0(&message->messageData);
    return message;
}
}   // namespace f4m_142759530

// @f4 0x142759570
namespace f4m_142759570 {
extern char DAT_14307f998;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_142759570(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_14307f998;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_142759570

// @f4 0x1427595b0
namespace f4m_1427595b0 {
extern void* DAT_14307f9b0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427595b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9b0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427595b0

// @f4 0x1427595f0
namespace f4m_1427595f0 {
extern void* DAT_14307f8d8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427595f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8d8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427595f0

// @f4 0x142759630
namespace f4m_142759630 {
extern void* DAT_14307f968[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759630(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f968;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759630

// @f4 0x142759670
namespace f4m_142759670 {
extern void* DAT_14307fa10[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759670(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa10;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759670

// @f4 0x1427596b0
namespace f4m_1427596b0 {
extern void* DAT_14307faa0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427596b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307faa0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427596b0

// @f4 0x1427596f0
namespace f4m_1427596f0 {
extern void* DAT_14307f8c0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427596f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8c0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427596f0

// @f4 0x142759730
namespace f4m_142759730 {
extern void* DAT_14307f890[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759730(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f890;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759730

// @f4 0x142759770
namespace f4m_142759770 {
extern void* DAT_14307f9c8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759770(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9c8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759770

// @f4 0x1427597b0
namespace f4m_1427597b0 {
extern void* DAT_14307fae8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427597b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fae8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427597b0

// @f4 0x1427597f0
namespace f4m_1427597f0 {
extern void* DAT_14307fa28[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427597f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa28;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427597f0

// @f4 0x142759830
namespace f4m_142759830 {
extern void* DAT_14307f8a8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759830(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f8a8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759830

// @f4 0x142759870
namespace f4m_142759870 {
extern void* DAT_14307fa58[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759870(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa58;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759870

// @f4 0x1427598b0
namespace f4m_1427598b0 {
extern void* DAT_14307fad0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427598b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fad0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427598b0

// @f4 0x1427598f0
namespace f4m_1427598f0 {
extern void* DAT_14307fa70[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427598f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa70;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427598f0

// @f4 0x142759930
namespace f4m_142759930 {
extern void* DAT_14307f908[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759930(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f908;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759930

// @f4 0x142759970
namespace f4m_142759970 {
extern void* DAT_14307fbc0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759970(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fbc0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759970

// @f4 0x1427599b0
namespace f4m_1427599b0 {
extern void* DAT_14307fa88[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427599b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fa88;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427599b0

// @f4 0x1427599f0
namespace f4m_1427599f0 {
extern void* DAT_14307f950[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427599f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f950;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427599f0

// @f4 0x142759a30
namespace f4m_142759a30 {
extern void* DAT_14307fb90[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759a30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb90;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759a30

// @f4 0x142759a70
namespace f4m_142759a70 {
extern void* DAT_14307f848[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759a70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f848;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759a70

// @f4 0x142759ab0
namespace f4m_142759ab0 {
extern void* DAT_14307f860[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759ab0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f860;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759ab0

// @f4 0x142759af0
namespace f4m_142759af0 {
extern void* DAT_14307fb60[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759af0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb60;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759af0

// @f4 0x142759b30
namespace f4m_142759b30 {
extern void* DAT_14307f980[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759b30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f980;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759b30

// @f4 0x142759b70
namespace f4m_142759b70 {
extern void* DAT_14307f9f8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759b70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9f8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759b70

// @f4 0x142759bb0
namespace f4m_142759bb0 {
extern void* DAT_14307fb00[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759bb0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb00;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759bb0

// @f4 0x142759bf0
namespace f4m_142759bf0 {
extern void* DAT_14307fab8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759bf0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fab8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759bf0

// @f4 0x142759c30
namespace f4m_142759c30 {
extern void* DAT_14307fb78[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759c30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fb78;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759c30

// @f4 0x142759c70
namespace f4m_142759c70 {
extern void* DAT_14307f9e0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759c70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307f9e0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759c70

// @f4 0x142759cb0
namespace f4m_142759cb0 {
extern void* DAT_14307fba8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142759cb0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307fba8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142759cb0

// @f4 0x142759d00
namespace f4m_142759d00 {
void FUN_142759d20(void* apThis);

void* FUN_142759d00(void* apThis)
{
	FUN_142759d20(apThis);
	return apThis;
}
}   // namespace f4m_142759d00

// @f4 0x142759d20
namespace f4m_142759d20 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    T* _p;
};
namespace BSScript {
class Stack;
namespace Internal {
class IFuncCallQuery;
struct SuspendedStack {
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;
};
}  // namespace Internal
}  // namespace BSScript
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x142759d20
template <>
ObjQueueBase<
    PtrMultiProdCons<BSScript::Internal::SuspendedStack, 256, 0>,
    BSScript::Internal::SuspendedStack,
    128,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 128; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_142759d20

// @f4 0x142759f20
namespace f4m_142759f20 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_142759f20(void* apArg1)
{
    memset(apArg1, 0, 0x800);
    *(int*)((uint8_t*)apArg1 + 0x800) = 0;
    *(int*)((uint8_t*)apArg1 + 0x900) = 0;
    *(int*)((uint8_t*)apArg1 + 0x880) = 0;
    *(int*)((uint8_t*)apArg1 + 0x980) = 0;
    return apArg1;
}
}   // namespace f4m_142759f20
