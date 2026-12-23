// src/f4staging/f4blk_142be0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142bed000
namespace f4m_142bed000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9e38;
void FUN_141001390(void *object);

void FUN_142bed000() { FUN_141001390(&DAT_145ad9e38); }
}   // namespace f4m_142bed000

// @f4 0x142bed010
namespace f4m_142bed010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9e50;
void FUN_141001390(void *object);

void FUN_142bed010() { FUN_141001390(&DAT_145ad9e50); }
}   // namespace f4m_142bed010

// @f4 0x142bed020
namespace f4m_142bed020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9e00;
void FUN_1410c9550(void *object);

void FUN_142bed020() { FUN_1410c9550(&DAT_145ad9e00); }
}   // namespace f4m_142bed020

// @f4 0x142bed030
namespace f4m_142bed030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9e18;
void FUN_141001390(void *object);

void FUN_142bed030() { FUN_141001390(&DAT_145ad9e18); }
}   // namespace f4m_142bed030

// @f4 0x142bed040
namespace f4m_142bed040 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad9e98;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bed040()
{
    if (DAT_145ad9e98.heap.data) {
        FUN_14086eb80(&DAT_145ad9e98, 0, DAT_145ad9e98.base.size);
        DAT_145ad9e98.heap.Deallocate();
        DAT_145ad9e98.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ad9e98.base);
    FUN_141b11250(&DAT_145ad9e98.heap);
}
}   // namespace f4m_142bed040

// @f4 0x142bed0a0
namespace f4m_142bed0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f30;
void FUN_141b41e60(void *object);

void FUN_142bed0a0() { FUN_141b41e60(&DAT_145ad9f30); }
}   // namespace f4m_142bed0a0

// @f4 0x142bed0b0
namespace f4m_142bed0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f10;
void FUN_141b41e60(void *object);

void FUN_142bed0b0() { FUN_141b41e60(&DAT_145ad9f10); }
}   // namespace f4m_142bed0b0

// @f4 0x142bed0c0
namespace f4m_142bed0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f20;
void FUN_141b41e60(void *object);

void FUN_142bed0c0() { FUN_141b41e60(&DAT_145ad9f20); }
}   // namespace f4m_142bed0c0

// @f4 0x142bed0d0
namespace f4m_142bed0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ed0;
void FUN_141b41e60(void *object);

void FUN_142bed0d0() { FUN_141b41e60(&DAT_145ad9ed0); }
}   // namespace f4m_142bed0d0

// @f4 0x142bed0e0
namespace f4m_142bed0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ef0;
void FUN_141b41e60(void *object);

void FUN_142bed0e0() { FUN_141b41e60(&DAT_145ad9ef0); }
}   // namespace f4m_142bed0e0

// @f4 0x142bed0f0
namespace f4m_142bed0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f00;
void FUN_141b41e60(void *object);

void FUN_142bed0f0() { FUN_141b41e60(&DAT_145ad9f00); }
}   // namespace f4m_142bed0f0

// @f4 0x142bed100
namespace f4m_142bed100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ec0;
void FUN_141b41e60(void *object);

void FUN_142bed100() { FUN_141b41e60(&DAT_145ad9ec0); }
}   // namespace f4m_142bed100

// @f4 0x142bed110
namespace f4m_142bed110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9ee0;
void FUN_141b41e60(void *object);

void FUN_142bed110() { FUN_141b41e60(&DAT_145ad9ee0); }
}   // namespace f4m_142bed110

// @f4 0x142bed140
namespace f4m_142bed140 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bed140()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed140

// @f4 0x142bed1a0
namespace f4m_142bed1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed1a0()
{
}
}   // namespace f4m_142bed1a0

// @f4 0x142bed1b0
namespace f4m_142bed1b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed1b0()
{
}
}   // namespace f4m_142bed1b0

// @f4 0x142bed1c0
namespace f4m_142bed1c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed1c0()
{
}
}   // namespace f4m_142bed1c0

// @f4 0x142bed1d0
namespace f4m_142bed1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed1d0()
{
}
}   // namespace f4m_142bed1d0

// @f4 0x142bed1e0
namespace f4m_142bed1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9f60;
void FUN_1410c9550(void *object);

void FUN_142bed1e0() { FUN_1410c9550(&DAT_145ad9f60); }
}   // namespace f4m_142bed1e0

// @f4 0x142bed1f0
namespace f4m_142bed1f0 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145ad9fe0;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bed1f0()
{
    DAT_145ad9fe0.~CreatorRegistrations();
}
}   // namespace f4m_142bed1f0

// @f4 0x142bed230
namespace f4m_142bed230 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145ad9f78;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bed230()
{
    DAT_145ad9f78.~CreatorRegistrations();
}
}   // namespace f4m_142bed230

// @f4 0x142bed270
namespace f4m_142bed270 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145ad9fb0;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bed270()
{
    DAT_145ad9fb0.~CreatorRegistrations();
}
}   // namespace f4m_142bed270

// @f4 0x142bed2b0
namespace f4m_142bed2b0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ada100;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bed2b0()
{
    if (DAT_145ada100.heap.data) {
        FUN_14086eb80(&DAT_145ada100, 0, DAT_145ada100.base.size);
        DAT_145ada100.heap.Deallocate();
        DAT_145ada100.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ada100.base);
    FUN_141b11250(&DAT_145ada100.heap);
}
}   // namespace f4m_142bed2b0

// @f4 0x142bed310
namespace f4m_142bed310 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffdc0;
extern void* DAT_145ad9fa8;

void FUN_142bed310()
{
    DAT_145ad9fa8 = &DAT_142cffdc0;
}
}   // namespace f4m_142bed310

// @f4 0x142bed320
namespace f4m_142bed320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada1d8;
void FUN_141b41e60(void *object);

void FUN_142bed320() { FUN_141b41e60(&DAT_145ada1d8); }
}   // namespace f4m_142bed320

// @f4 0x142bed330
namespace f4m_142bed330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada1c8;
void FUN_141b41e60(void *object);

void FUN_142bed330() { FUN_141b41e60(&DAT_145ada1c8); }
}   // namespace f4m_142bed330

// @f4 0x142bed340
namespace f4m_142bed340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada1b8;
void FUN_141b41e60(void *object);

void FUN_142bed340() { FUN_141b41e60(&DAT_145ada1b8); }
}   // namespace f4m_142bed340

// @f4 0x142bed350
namespace f4m_142bed350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada198;
void FUN_141b41e60(void *object);

void FUN_142bed350() { FUN_141b41e60(&DAT_145ada198); }
}   // namespace f4m_142bed350

// @f4 0x142bed360
namespace f4m_142bed360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada148;
void FUN_141b41e60(void *object);

void FUN_142bed360() { FUN_141b41e60(&DAT_145ada148); }
}   // namespace f4m_142bed360

// @f4 0x142bed370
namespace f4m_142bed370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada168;
void FUN_141b41e60(void *object);

void FUN_142bed370() { FUN_141b41e60(&DAT_145ada168); }
}   // namespace f4m_142bed370

// @f4 0x142bed380
namespace f4m_142bed380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada188;
void FUN_141b41e60(void *object);

void FUN_142bed380() { FUN_141b41e60(&DAT_145ada188); }
}   // namespace f4m_142bed380

// @f4 0x142bed390
namespace f4m_142bed390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada178;
void FUN_141b41e60(void *object);

void FUN_142bed390() { FUN_141b41e60(&DAT_145ada178); }
}   // namespace f4m_142bed390

// @f4 0x142bed3a0
namespace f4m_142bed3a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada138;
void FUN_141b41e60(void *object);

void FUN_142bed3a0() { FUN_141b41e60(&DAT_145ada138); }
}   // namespace f4m_142bed3a0

// @f4 0x142bed3b0
namespace f4m_142bed3b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada128;
void FUN_141b41e60(void *object);

void FUN_142bed3b0() { FUN_141b41e60(&DAT_145ada128); }
}   // namespace f4m_142bed3b0

// @f4 0x142bed3c0
namespace f4m_142bed3c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada158;
void FUN_141b41e60(void *object);

void FUN_142bed3c0() { FUN_141b41e60(&DAT_145ada158); }
}   // namespace f4m_142bed3c0

// @f4 0x142bed3d0
namespace f4m_142bed3d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada1a8;
void FUN_141b41e60(void *object);

void FUN_142bed3d0() { FUN_141b41e60(&DAT_145ada1a8); }
}   // namespace f4m_142bed3d0

// @f4 0x142bed3e0
namespace f4m_142bed3e0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bed3e0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed3e0

// @f4 0x142bed440
namespace f4m_142bed440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed440()
{
}
}   // namespace f4m_142bed440

// @f4 0x142bed450
namespace f4m_142bed450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed450()
{
}
}   // namespace f4m_142bed450

// @f4 0x142bed460
namespace f4m_142bed460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed460()
{
}
}   // namespace f4m_142bed460

// @f4 0x142bed470
namespace f4m_142bed470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed470()
{
}
}   // namespace f4m_142bed470

// @f4 0x142bed480
namespace f4m_142bed480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada228;
void FUN_141001390(void *object);

void FUN_142bed480() { FUN_141001390(&DAT_145ada228); }
}   // namespace f4m_142bed480

// @f4 0x142bed490
namespace f4m_142bed490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada218;
void FUN_141001390(void *object);

void FUN_142bed490() { FUN_141001390(&DAT_145ada218); }
}   // namespace f4m_142bed490

// @f4 0x142bed4a0
namespace f4m_142bed4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada250;
void FUN_1410c9550(void *object);

void FUN_142bed4a0() { FUN_1410c9550(&DAT_145ada250); }
}   // namespace f4m_142bed4a0

// @f4 0x142bed4b0
namespace f4m_142bed4b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada238;
void FUN_1410c9550(void *object);

void FUN_142bed4b0() { FUN_1410c9550(&DAT_145ada238); }
}   // namespace f4m_142bed4b0

// @f4 0x142bed4c0
namespace f4m_142bed4c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada2a8;

void FUN_142bed4c0()
{
    DAT_145ada2a8 = &DAT_142d096b8;
}
}   // namespace f4m_142bed4c0

// @f4 0x142bed4d0
namespace f4m_142bed4d0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c69d00[];
extern unsigned char DAT_142c69d18[];
extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada278;
extern void* DAT_145ada280;
extern void* DAT_145ada288;
extern void* DAT_145ada290;
extern void* DAT_145ada298;
extern void* DAT_145ada2a0;

void* FUN_142bed4d0()
{
    DAT_145ada2a0 = DAT_142d096b8;
    DAT_145ada298 = DAT_142d096b8;
    DAT_145ada290 = DAT_142d096b8;
    DAT_145ada288 = DAT_142d096b8;
    DAT_145ada280 = DAT_142c69d00;
    DAT_145ada278 = DAT_142c69d18;
    return DAT_142c69d18;
}
}   // namespace f4m_142bed4d0

// @f4 0x142bed510
namespace f4m_142bed510 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ada320;
void FUN_14086eb80(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bed510()
{
    if (DAT_145ada320.heap.data) {
        FUN_14086eb80(&DAT_145ada320, 0, DAT_145ada320.base.size);
        DAT_145ada320.heap.Deallocate();
        DAT_145ada320.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145ada320.base);
    FUN_141b11250(&DAT_145ada320.heap);
}
}   // namespace f4m_142bed510

// @f4 0x142bed570
namespace f4m_142bed570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada268;

void FUN_142bed570()
{
    DAT_145ada268 = &DAT_142d096b8;
}
}   // namespace f4m_142bed570

// @f4 0x142bed580
namespace f4m_142bed580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada458;
void FUN_141b41e60(void *object);

void FUN_142bed580() { FUN_141b41e60(&DAT_145ada458); }
}   // namespace f4m_142bed580

// @f4 0x142bed590
namespace f4m_142bed590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada468;
void FUN_141b41e60(void *object);

void FUN_142bed590() { FUN_141b41e60(&DAT_145ada468); }
}   // namespace f4m_142bed590

// @f4 0x142bed5a0
namespace f4m_142bed5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada448;
void FUN_141b41e60(void *object);

void FUN_142bed5a0() { FUN_141b41e60(&DAT_145ada448); }
}   // namespace f4m_142bed5a0

// @f4 0x142bed5b0
namespace f4m_142bed5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3a8;
void FUN_141b41e60(void *object);

void FUN_142bed5b0() { FUN_141b41e60(&DAT_145ada3a8); }
}   // namespace f4m_142bed5b0

// @f4 0x142bed5c0
namespace f4m_142bed5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada378;
void FUN_141b41e60(void *object);

void FUN_142bed5c0() { FUN_141b41e60(&DAT_145ada378); }
}   // namespace f4m_142bed5c0

// @f4 0x142bed5d0
namespace f4m_142bed5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3d8;
void FUN_141b41e60(void *object);

void FUN_142bed5d0() { FUN_141b41e60(&DAT_145ada3d8); }
}   // namespace f4m_142bed5d0

// @f4 0x142bed5e0
namespace f4m_142bed5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada388;
void FUN_141b41e60(void *object);

void FUN_142bed5e0() { FUN_141b41e60(&DAT_145ada388); }
}   // namespace f4m_142bed5e0

// @f4 0x142bed5f0
namespace f4m_142bed5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada398;
void FUN_141b41e60(void *object);

void FUN_142bed5f0() { FUN_141b41e60(&DAT_145ada398); }
}   // namespace f4m_142bed5f0

// @f4 0x142bed600
namespace f4m_142bed600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3c8;
void FUN_141b41e60(void *object);

void FUN_142bed600() { FUN_141b41e60(&DAT_145ada3c8); }
}   // namespace f4m_142bed600

// @f4 0x142bed610
namespace f4m_142bed610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada438;
void FUN_141b41e60(void *object);

void FUN_142bed610() { FUN_141b41e60(&DAT_145ada438); }
}   // namespace f4m_142bed610

// @f4 0x142bed620
namespace f4m_142bed620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada428;
void FUN_141b41e60(void *object);

void FUN_142bed620() { FUN_141b41e60(&DAT_145ada428); }
}   // namespace f4m_142bed620

// @f4 0x142bed630
namespace f4m_142bed630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada408;
void FUN_141b41e60(void *object);

void FUN_142bed630() { FUN_141b41e60(&DAT_145ada408); }
}   // namespace f4m_142bed630

// @f4 0x142bed640
namespace f4m_142bed640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3f8;
void FUN_141b41e60(void *object);

void FUN_142bed640() { FUN_141b41e60(&DAT_145ada3f8); }
}   // namespace f4m_142bed640

// @f4 0x142bed650
namespace f4m_142bed650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3e8;
void FUN_141b41e60(void *object);

void FUN_142bed650() { FUN_141b41e60(&DAT_145ada3e8); }
}   // namespace f4m_142bed650

// @f4 0x142bed660
namespace f4m_142bed660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada418;
void FUN_141b41e60(void *object);

void FUN_142bed660() { FUN_141b41e60(&DAT_145ada418); }
}   // namespace f4m_142bed660

// @f4 0x142bed670
namespace f4m_142bed670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada348;
void FUN_141b41e60(void *object);

void FUN_142bed670() { FUN_141b41e60(&DAT_145ada348); }
}   // namespace f4m_142bed670

// @f4 0x142bed680
namespace f4m_142bed680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3b8;
void FUN_141b41e60(void *object);

void FUN_142bed680() { FUN_141b41e60(&DAT_145ada3b8); }
}   // namespace f4m_142bed680

// @f4 0x142bed690
namespace f4m_142bed690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada358;
void FUN_141b41e60(void *object);

void FUN_142bed690() { FUN_141b41e60(&DAT_145ada358); }
}   // namespace f4m_142bed690

// @f4 0x142bed6a0
namespace f4m_142bed6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada368;
void FUN_141b41e60(void *object);

void FUN_142bed6a0() { FUN_141b41e60(&DAT_145ada368); }
}   // namespace f4m_142bed6a0

// @f4 0x142bed6d0
namespace f4m_142bed6d0 {
extern char DAT_1458cd038;

// Stand-in for the refcounted objects the table holds (Q5 flagged until include/ has the class).
class Handle_142bed6d0 {
public:
    virtual void Slot0_142bed6d0();
    virtual void Slot1_142bed6d0();

    long m_count;   // +0x08
};

void FUN_142bed6d0()
{
    int i = 0x1fffff;
    char* end = &DAT_1458cd038;
    for (; i >= 0; i--) {
        end -= 0x10;
        Handle_142bed6d0* node = *(Handle_142bed6d0**)end;
        if (node) {
            long count = _InterlockedDecrement(&node->m_count);
            if ((count & 0x3ff) == 0) {
                node->Slot1_142bed6d0();
            }
        }
    }
}
}   // namespace f4m_142bed6d0

// @f4 0x142bed730
namespace f4m_142bed730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed730()
{
}
}   // namespace f4m_142bed730

// @f4 0x142bed740
namespace f4m_142bed740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed740()
{
}
}   // namespace f4m_142bed740

// @f4 0x142bed750
namespace f4m_142bed750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed750()
{
}
}   // namespace f4m_142bed750

// @f4 0x142bed760
namespace f4m_142bed760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed760()
{
}
}   // namespace f4m_142bed760

// @f4 0x142bed770
namespace f4m_142bed770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada4a8;
void FUN_1410c9550(void *object);

void FUN_142bed770() { FUN_1410c9550(&DAT_145ada4a8); }
}   // namespace f4m_142bed770

// @f4 0x142bed780
namespace f4m_142bed780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada4e0;
void FUN_141b41e60(void *object);

void FUN_142bed780() { FUN_141b41e60(&DAT_145ada4e0); }
}   // namespace f4m_142bed780

// @f4 0x142bed790
namespace f4m_142bed790 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bed790() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed790

// @f4 0x142bed7f0
namespace f4m_142bed7f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed7f0()
{
}
}   // namespace f4m_142bed7f0

// @f4 0x142bed800
namespace f4m_142bed800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed800()
{
}
}   // namespace f4m_142bed800

// @f4 0x142bed810
namespace f4m_142bed810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed810()
{
}
}   // namespace f4m_142bed810

// @f4 0x142bed820
namespace f4m_142bed820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed820()
{
}
}   // namespace f4m_142bed820

// @f4 0x142bed830
namespace f4m_142bed830 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada518;

void FUN_142bed830()
{
    DAT_145ada518 = &DAT_142d096b8;
}
}   // namespace f4m_142bed830

// @f4 0x142bed840
namespace f4m_142bed840 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bed840() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed840

// @f4 0x142bed8a0
namespace f4m_142bed8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed8a0()
{
}
}   // namespace f4m_142bed8a0

// @f4 0x142bed8b0
namespace f4m_142bed8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed8b0()
{
}
}   // namespace f4m_142bed8b0

// @f4 0x142bed8c0
namespace f4m_142bed8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed8c0()
{
}
}   // namespace f4m_142bed8c0

// @f4 0x142bed910
namespace f4m_142bed910 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bed910() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed910

// @f4 0x142bed970
namespace f4m_142bed970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed970()
{
}
}   // namespace f4m_142bed970

// @f4 0x142bed980
namespace f4m_142bed980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed980()
{
}
}   // namespace f4m_142bed980

// @f4 0x142bed990
namespace f4m_142bed990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bed990()
{
}
}   // namespace f4m_142bed990

// @f4 0x142bed9a0
namespace f4m_142bed9a0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bed9a0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed9a0

// @f4 0x142beda00
namespace f4m_142beda00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beda00()
{
}
}   // namespace f4m_142beda00

// @f4 0x142beda10
namespace f4m_142beda10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beda10()
{
}
}   // namespace f4m_142beda10

// @f4 0x142beda20
namespace f4m_142beda20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142beda20()
{
}
}   // namespace f4m_142beda20

// @f4 0x142beda30
namespace f4m_142beda30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145ada5e8;

void FUN_142beda30()
{
    DAT_145ada5e8 = &DAT_142c69d18;
}
}   // namespace f4m_142beda30

// @f4 0x142beda40
namespace f4m_142beda40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145ada5f0;

void FUN_142beda40()
{
    DAT_145ada5f0 = &DAT_142c69d18;
}
}   // namespace f4m_142beda40

// @f4 0x142beda50
namespace f4m_142beda50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145ada600;

void FUN_142beda50()
{
    DAT_145ada600 = &DAT_142c69d00;
}
}   // namespace f4m_142beda50

// @f4 0x142beda60
namespace f4m_142beda60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145ada5e0;

void FUN_142beda60()
{
    DAT_145ada5e0 = &DAT_142c69d18;
}
}   // namespace f4m_142beda60

// @f4 0x142beda70
namespace f4m_142beda70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145ada5f8;

void FUN_142beda70()
{
    DAT_145ada5f8 = &DAT_142c69d00;
}
}   // namespace f4m_142beda70

// @f4 0x142beda80
namespace f4m_142beda80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada610;

void FUN_142beda80()
{
    DAT_145ada610 = &DAT_142d096b8;
}
}   // namespace f4m_142beda80

// @f4 0x142beda90
namespace f4m_142beda90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada608;

void FUN_142beda90()
{
    DAT_145ada608 = &DAT_142d096b8;
}
}   // namespace f4m_142beda90

// @f4 0x142bedaa0
namespace f4m_142bedaa0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bedaa0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bedaa0

// @f4 0x142bedb00
namespace f4m_142bedb00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bedb00()
{
}
}   // namespace f4m_142bedb00

// @f4 0x142bedb10
namespace f4m_142bedb10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bedb10()
{
}
}   // namespace f4m_142bedb10

// @f4 0x142bedb20
namespace f4m_142bedb20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bedb20()
{
}
}   // namespace f4m_142bedb20

// @f4 0x142bedb30
namespace f4m_142bedb30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_145ada8a8;

void FUN_142bedb30()
{
    DAT_145ada8a8 = &DAT_142d484d8;
}
}   // namespace f4m_142bedb30

// @f4 0x142bedb40
namespace f4m_142bedb40 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145ada8e0;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bedb40()
{
    DAT_145ada8e0.~CreatorRegistrations();
}
}   // namespace f4m_142bedb40

// @f4 0x142bedb80
namespace f4m_142bedb80 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations DAT_145ada8b0;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bedb80()
{
    DAT_145ada8b0.~CreatorRegistrations();
}
}   // namespace f4m_142bedb80

// @f4 0x142bedc00
namespace f4m_142bedc00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada890;

void FUN_142bedc00()
{
    DAT_145ada890 = &DAT_142d096b8;
}
}   // namespace f4m_142bedc00

// @f4 0x142bedc10
namespace f4m_142bedc10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada898;

void FUN_142bedc10()
{
    DAT_145ada898 = &DAT_142d096b8;
}
}   // namespace f4m_142bedc10

// @f4 0x142bedc20
namespace f4m_142bedc20 {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
};
extern CreatorRegistrations DAT_145ada7f0;

// Exit-time destructor of the registrations: the last one is destroyed first.
void FUN_142bedc20()
{
    DAT_145ada7f0.~CreatorRegistrations();
}
}   // namespace f4m_142bedc20

// @f4 0x142bedc50
namespace f4m_142bedc50 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada7b0;
extern void* DAT_145ada7b8;
extern void* DAT_145ada7c0;
extern void* DAT_145ada7c8;

void* FUN_142bedc50()
{
    DAT_145ada7c8 = DAT_142d096b8;
    DAT_145ada7c0 = DAT_142d096b8;
    DAT_145ada7b8 = DAT_142d096b8;
    DAT_145ada7b0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedc50

// @f4 0x142bedc80
namespace f4m_142bedc80 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada7d0;
extern void* DAT_145ada7d8;
extern void* DAT_145ada7e0;
extern void* DAT_145ada7e8;

void* FUN_142bedc80()
{
    DAT_145ada7e8 = DAT_142d096b8;
    DAT_145ada7e0 = DAT_142d096b8;
    DAT_145ada7d8 = DAT_142d096b8;
    DAT_145ada7d0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedc80

// @f4 0x142bedcb0
namespace f4m_142bedcb0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada870;
extern void* DAT_145ada878;
extern void* DAT_145ada880;
extern void* DAT_145ada888;

void* FUN_142bedcb0()
{
    DAT_145ada888 = DAT_142d096b8;
    DAT_145ada880 = DAT_142d096b8;
    DAT_145ada878 = DAT_142d096b8;
    DAT_145ada870 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedcb0

// @f4 0x142bedce0
namespace f4m_142bedce0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada850;
extern void* DAT_145ada858;
extern void* DAT_145ada860;
extern void* DAT_145ada868;

void* FUN_142bedce0()
{
    DAT_145ada868 = DAT_142d096b8;
    DAT_145ada860 = DAT_142d096b8;
    DAT_145ada858 = DAT_142d096b8;
    DAT_145ada850 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedce0

// @f4 0x142bedd10
namespace f4m_142bedd10 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada830;
extern void* DAT_145ada838;
extern void* DAT_145ada840;
extern void* DAT_145ada848;

void* FUN_142bedd10()
{
    DAT_145ada848 = DAT_142d096b8;
    DAT_145ada840 = DAT_142d096b8;
    DAT_145ada838 = DAT_142d096b8;
    DAT_145ada830 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedd10

// @f4 0x142bedd40
namespace f4m_142bedd40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada6f0;
extern void* DAT_145ada6f8;
extern void* DAT_145ada700;
extern void* DAT_145ada708;

void* FUN_142bedd40()
{
    DAT_145ada708 = DAT_142d096b8;
    DAT_145ada700 = DAT_142d096b8;
    DAT_145ada6f8 = DAT_142d096b8;
    DAT_145ada6f0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedd40

// @f4 0x142bedd70
namespace f4m_142bedd70 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada710;
extern void* DAT_145ada718;
extern void* DAT_145ada720;
extern void* DAT_145ada728;

void* FUN_142bedd70()
{
    DAT_145ada728 = DAT_142d096b8;
    DAT_145ada720 = DAT_142d096b8;
    DAT_145ada718 = DAT_142d096b8;
    DAT_145ada710 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedd70

// @f4 0x142bedda0
namespace f4m_142bedda0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada810;
extern void* DAT_145ada818;
extern void* DAT_145ada820;
extern void* DAT_145ada828;

void* FUN_142bedda0()
{
    DAT_145ada828 = DAT_142d096b8;
    DAT_145ada820 = DAT_142d096b8;
    DAT_145ada818 = DAT_142d096b8;
    DAT_145ada810 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedda0

// @f4 0x142beddd0
namespace f4m_142beddd0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada790;
extern void* DAT_145ada798;
extern void* DAT_145ada7a0;
extern void* DAT_145ada7a8;

void* FUN_142beddd0()
{
    DAT_145ada7a8 = DAT_142d096b8;
    DAT_145ada7a0 = DAT_142d096b8;
    DAT_145ada798 = DAT_142d096b8;
    DAT_145ada790 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beddd0

// @f4 0x142bede00
namespace f4m_142bede00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada6d0;
extern void* DAT_145ada6d8;
extern void* DAT_145ada6e0;
extern void* DAT_145ada6e8;

void* FUN_142bede00()
{
    DAT_145ada6e8 = DAT_142d096b8;
    DAT_145ada6e0 = DAT_142d096b8;
    DAT_145ada6d8 = DAT_142d096b8;
    DAT_145ada6d0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede00

// @f4 0x142bede30
namespace f4m_142bede30 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada690;
extern void* DAT_145ada698;
extern void* DAT_145ada6a0;
extern void* DAT_145ada6a8;

void* FUN_142bede30()
{
    DAT_145ada6a8 = DAT_142d096b8;
    DAT_145ada6a0 = DAT_142d096b8;
    DAT_145ada698 = DAT_142d096b8;
    DAT_145ada690 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede30

// @f4 0x142bede60
namespace f4m_142bede60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada6b0;
extern void* DAT_145ada6b8;
extern void* DAT_145ada6c0;
extern void* DAT_145ada6c8;

void* FUN_142bede60()
{
    DAT_145ada6c8 = DAT_142d096b8;
    DAT_145ada6c0 = DAT_142d096b8;
    DAT_145ada6b8 = DAT_142d096b8;
    DAT_145ada6b0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede60

// @f4 0x142bede90
namespace f4m_142bede90 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada770;
extern void* DAT_145ada778;
extern void* DAT_145ada780;
extern void* DAT_145ada788;

void* FUN_142bede90()
{
    DAT_145ada788 = DAT_142d096b8;
    DAT_145ada780 = DAT_142d096b8;
    DAT_145ada778 = DAT_142d096b8;
    DAT_145ada770 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bede90

// @f4 0x142bedec0
namespace f4m_142bedec0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada730;
extern void* DAT_145ada738;
extern void* DAT_145ada740;
extern void* DAT_145ada748;

void* FUN_142bedec0()
{
    DAT_145ada748 = DAT_142d096b8;
    DAT_145ada740 = DAT_142d096b8;
    DAT_145ada738 = DAT_142d096b8;
    DAT_145ada730 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedec0

// @f4 0x142bedef0
namespace f4m_142bedef0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ada750;
extern void* DAT_145ada758;
extern void* DAT_145ada760;
extern void* DAT_145ada768;

void* FUN_142bedef0()
{
    DAT_145ada768 = DAT_142d096b8;
    DAT_145ada760 = DAT_142d096b8;
    DAT_145ada758 = DAT_142d096b8;
    DAT_145ada750 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bedef0

// @f4 0x142bedf20
namespace f4m_142bedf20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada8a0;

void FUN_142bedf20()
{
    DAT_145ada8a0 = &DAT_142d096b8;
}
}   // namespace f4m_142bedf20

// @f4 0x142bedf30
namespace f4m_142bedf30 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bedf30()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bedf30

// @f4 0x142bedf90
namespace f4m_142bedf90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bedf90()
{
}
}   // namespace f4m_142bedf90

// @f4 0x142bedfa0
namespace f4m_142bedfa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bedfa0()
{
}
}   // namespace f4m_142bedfa0

// @f4 0x142bedfb0
namespace f4m_142bedfb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bedfb0()
{
}
}   // namespace f4m_142bedfb0

// @f4 0x142bedfc0
namespace f4m_142bedfc0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bedfc0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bedfc0
