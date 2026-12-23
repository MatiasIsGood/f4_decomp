// src/f4staging/f4blk_142bd0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142bd9080
namespace f4m_142bd9080 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "fChancesToPlayAlternateIntro:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14378a868;

void SettingDestructor_fChancesToPlayAlternateIntro_General()
{
    DAT_14378a868 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14378a868);

    FUN_141c91ef0(&DAT_14378a868);
}
}   // namespace f4m_142bd9080

// @f4 0x142bd90c0
namespace f4m_142bd90c0 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "sIntroMovie:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14378a850;

void SettingDestructor_sIntroMovie_General()
{
    DAT_14378a850 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14378a850);

    FUN_141c91ef0(&DAT_14378a850);
}
}   // namespace f4m_142bd90c0

// @f4 0x142bd9100
namespace f4m_142bd9100 {
extern "C" void FUN_140024120();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_145edb528;

// src: STRING "sIntroSequence:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14378a838;

void SettingDestructor_sIntroSequence_General()
{
    DAT_14378a838 = &DAT_142c4a930;

    FUN_140024120();
    DAT_145edb528->Remove(&DAT_14378a838);

    FUN_141c91ef0(&DAT_14378a838);
}
}   // namespace f4m_142bd9100

// @f4 0x142bd9180
namespace f4m_142bd9180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73be8;
void FUN_141b41e60(void *object);

void FUN_142bd9180() { FUN_141b41e60(&DAT_145a73be8); }
}   // namespace f4m_142bd9180

// @f4 0x142bd9190
namespace f4m_142bd9190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c10;
void FUN_141b41e60(void *object);

void FUN_142bd9190() { FUN_141b41e60(&DAT_145a73c10); }
}   // namespace f4m_142bd9190

// @f4 0x142bd91a0
namespace f4m_142bd91a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c08;
void FUN_141b41e60(void *object);

void FUN_142bd91a0() { FUN_141b41e60(&DAT_145a73c08); }
}   // namespace f4m_142bd91a0

// @f4 0x142bd91b0
namespace f4m_142bd91b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c18;
void FUN_141b41e60(void *object);

void FUN_142bd91b0() { FUN_141b41e60(&DAT_145a73c18); }
}   // namespace f4m_142bd91b0

// @f4 0x142bd91c0
namespace f4m_142bd91c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c20;
void FUN_141b41e60(void *object);

void FUN_142bd91c0() { FUN_141b41e60(&DAT_145a73c20); }
}   // namespace f4m_142bd91c0

// @f4 0x142bd91d0
namespace f4m_142bd91d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73bf0;
void FUN_141b41e60(void *object);

void FUN_142bd91d0() { FUN_141b41e60(&DAT_145a73bf0); }
}   // namespace f4m_142bd91d0

// @f4 0x142bd91e0
namespace f4m_142bd91e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73bf8;
void FUN_141b41e60(void *object);

void FUN_142bd91e0() { FUN_141b41e60(&DAT_145a73bf8); }
}   // namespace f4m_142bd91e0

// @f4 0x142bd91f0
namespace f4m_142bd91f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c28;
void FUN_141b41e60(void *object);

void FUN_142bd91f0() { FUN_141b41e60(&DAT_145a73c28); }
}   // namespace f4m_142bd91f0

// @f4 0x142bd9200
namespace f4m_142bd9200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c30;
void FUN_141b41e60(void *object);

void FUN_142bd9200() { FUN_141b41e60(&DAT_145a73c30); }
}   // namespace f4m_142bd9200

// @f4 0x142bd9210
namespace f4m_142bd9210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73be0;
void FUN_141b41e60(void *object);

void FUN_142bd9210() { FUN_141b41e60(&DAT_145a73be0); }
}   // namespace f4m_142bd9210

// @f4 0x142bd9220
namespace f4m_142bd9220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a73c00;
void FUN_141b41e60(void *object);

void FUN_142bd9220() { FUN_141b41e60(&DAT_145a73c00); }
}   // namespace f4m_142bd9220

// @f4 0x142bd9230
namespace f4m_142bd9230 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140d1f1a0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a73b58;
extern ElementArray DAT_145a73b40;
extern ElementArray DAT_145a73b28;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140d1f1a0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bd9230() {
    DestroyArray(&DAT_145a73b58);
    DestroyArray(&DAT_145a73b40);
    DestroyArray(&DAT_145a73b28);
}
}   // namespace f4m_142bd9230

// @f4 0x142bd9320
namespace f4m_142bd9320 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140d1f1b0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a73bb8;
extern ElementArray DAT_145a73ba0;
extern ElementArray DAT_145a73b88;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_140d1f1b0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142bd9320() {
    DestroyArray(&DAT_145a73bb8);
    DestroyArray(&DAT_145a73ba0);
    DestroyArray(&DAT_145a73b88);
}
}   // namespace f4m_142bd9320

// @f4 0x142bd9410
namespace f4m_142bd9410 {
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
void DestroyNiPtrArray_142bd9410() {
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
}   // namespace f4m_142bd9410

// @f4 0x142bd94e0
namespace f4m_142bd94e0 {
extern unsigned char DAT_142d3afc0[];
extern void* DAT_14378a928;
void FUN_140fa9cb0(void*);
void FUN_140fa9d50(unsigned char);

void FUN_142bd94e0()
{
    DAT_14378a928 = DAT_142d3afc0;
    FUN_140fa9d50(1);
    FUN_140fa9cb0(&DAT_14378a928);
}
}   // namespace f4m_142bd94e0

// @f4 0x142bd9510
namespace f4m_142bd9510 {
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
void DestroyNiPtrArray_142bd9510() {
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
}   // namespace f4m_142bd9510

// @f4 0x142bd9570
namespace f4m_142bd9570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9570()
{
}
}   // namespace f4m_142bd9570

// @f4 0x142bd9580
namespace f4m_142bd9580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9580()
{
}
}   // namespace f4m_142bd9580

// @f4 0x142bd9590
namespace f4m_142bd9590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9590()
{
}
}   // namespace f4m_142bd9590

// @f4 0x142bd95a0
namespace f4m_142bd95a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd95a0()
{
}
}   // namespace f4m_142bd95a0

// @f4 0x142bd95b0
namespace f4m_142bd95b0 {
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
void DestroyNiPtrArray_142bd95b0() {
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
}   // namespace f4m_142bd95b0

// @f4 0x142bd9610
namespace f4m_142bd9610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9610()
{
}
}   // namespace f4m_142bd9610

// @f4 0x142bd9620
namespace f4m_142bd9620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9620()
{
}
}   // namespace f4m_142bd9620

// @f4 0x142bd9630
namespace f4m_142bd9630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9630()
{
}
}   // namespace f4m_142bd9630

// @f4 0x142bd9640
namespace f4m_142bd9640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9640()
{
}
}   // namespace f4m_142bd9640

// @f4 0x142bd9650
namespace f4m_142bd9650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9650()
{
}
}   // namespace f4m_142bd9650

// @f4 0x142bd9660
namespace f4m_142bd9660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9660()
{
}
}   // namespace f4m_142bd9660

// @f4 0x142bd96b0
namespace f4m_142bd96b0 {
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
void DestroyNiPtrArray_142bd96b0() {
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
}   // namespace f4m_142bd96b0

// @f4 0x142bd9710
namespace f4m_142bd9710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9710()
{
}
}   // namespace f4m_142bd9710

// @f4 0x142bd9720
namespace f4m_142bd9720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9720()
{
}
}   // namespace f4m_142bd9720

// @f4 0x142bd9730
namespace f4m_142bd9730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9730()
{
}
}   // namespace f4m_142bd9730

// @f4 0x142bd9740
namespace f4m_142bd9740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9740()
{
}
}   // namespace f4m_142bd9740

// @f4 0x142bd9750
namespace f4m_142bd9750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9750()
{
}
}   // namespace f4m_142bd9750

// @f4 0x142bd9760
namespace f4m_142bd9760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9760()
{
}
}   // namespace f4m_142bd9760

// @f4 0x142bd9770
namespace f4m_142bd9770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9770()
{
}
}   // namespace f4m_142bd9770

// @f4 0x142bd9780
namespace f4m_142bd9780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9780()
{
}
}   // namespace f4m_142bd9780

// @f4 0x142bd9790
namespace f4m_142bd9790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd9790()
{
}
}   // namespace f4m_142bd9790

// @f4 0x142bd97a0
namespace f4m_142bd97a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd97a0()
{
}
}   // namespace f4m_142bd97a0

// @f4 0x142bd97b0
namespace f4m_142bd97b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd97b0()
{
}
}   // namespace f4m_142bd97b0

// @f4 0x142bd97c0
namespace f4m_142bd97c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd97c0()
{
}
}   // namespace f4m_142bd97c0

// @f4 0x142bd97d0
namespace f4m_142bd97d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd97d0()
{
}
}   // namespace f4m_142bd97d0

// @f4 0x142bd97e0
namespace f4m_142bd97e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd97e0()
{
}
}   // namespace f4m_142bd97e0

// @f4 0x142bd97f0
namespace f4m_142bd97f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd97f0()
{
}
}   // namespace f4m_142bd97f0

// @f4 0x142bd9800
namespace f4m_142bd9800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bd9800() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bd9800

// @f4 0x142bd9810
namespace f4m_142bd9810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceae0;
void FUN_141b41e60(void *object);

void FUN_142bd9810() { FUN_141b41e60(&DAT_1458ceae0); }
}   // namespace f4m_142bd9810

// @f4 0x142bd9820
namespace f4m_142bd9820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c0;
void FUN_141b41e60(void *object);

void FUN_142bd9820() { FUN_141b41e60(&DAT_1459da1c0); }
}   // namespace f4m_142bd9820

// @f4 0x142bd9830
namespace f4m_142bd9830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bd9830() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bd9830

// @f4 0x142bd9840
namespace f4m_142bd9840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceae8;
void FUN_141b41e60(void *object);

void FUN_142bd9840() { FUN_141b41e60(&DAT_1458ceae8); }
}   // namespace f4m_142bd9840

// @f4 0x142bd9850
namespace f4m_142bd9850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c8;
void FUN_141b41e60(void *object);

void FUN_142bd9850() { FUN_141b41e60(&DAT_1459da1c8); }
}   // namespace f4m_142bd9850

// @f4 0x142bd9860
namespace f4m_142bd9860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bd9860() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bd9860

// @f4 0x142bd9870
namespace f4m_142bd9870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bd9870() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bd9870

// @f4 0x142bd9880
namespace f4m_142bd9880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bd9880() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bd9880

// @f4 0x142bd9890
namespace f4m_142bd9890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bd9890() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bd9890

// @f4 0x142bd98a0
namespace f4m_142bd98a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bd98a0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bd98a0

// @f4 0x142bd98b0
namespace f4m_142bd98b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bd98b0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bd98b0

// @f4 0x142bd98c0
namespace f4m_142bd98c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bd98c0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bd98c0

// @f4 0x142bd98d0
namespace f4m_142bd98d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bd98d0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bd98d0

// @f4 0x142bd98e0
namespace f4m_142bd98e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bd98e0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bd98e0

// @f4 0x142bd98f0
namespace f4m_142bd98f0 {
struct RefObject_142bd98f0
{
    virtual ~RefObject_142bd98f0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd98f0* DAT_145aa4368;

void FUN_142bd98f0()
{
    RefObject_142bd98f0* object = DAT_145aa4368;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd98f0

// @f4 0x142bd9910
namespace f4m_142bd9910 {
struct RefObject_142bd9910
{
    virtual ~RefObject_142bd9910();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9910* DAT_145aa4380;

void FUN_142bd9910()
{
    RefObject_142bd9910* object = DAT_145aa4380;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9910

// @f4 0x142bd9930
namespace f4m_142bd9930 {
struct RefObject_142bd9930
{
    virtual ~RefObject_142bd9930();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9930* DAT_145aa4360;

void FUN_142bd9930()
{
    RefObject_142bd9930* object = DAT_145aa4360;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9930

// @f4 0x142bd9950
namespace f4m_142bd9950 {
struct RefObject_142bd9950
{
    virtual ~RefObject_142bd9950();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9950* DAT_145aa4370;

void FUN_142bd9950()
{
    RefObject_142bd9950* object = DAT_145aa4370;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9950

// @f4 0x142bd9970
namespace f4m_142bd9970 {
struct RefObject_142bd9970
{
    virtual ~RefObject_142bd9970();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9970* DAT_145aa4378;

void FUN_142bd9970()
{
    RefObject_142bd9970* object = DAT_145aa4378;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9970

// @f4 0x142bd9990
namespace f4m_142bd9990 {
struct RefObject_142bd9990
{
    virtual ~RefObject_142bd9990();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bd9990* DAT_145aa4358;

void FUN_142bd9990()
{
    RefObject_142bd9990* object = DAT_145aa4358;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bd9990

// @f4 0x142bd99b0
namespace f4m_142bd99b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14378e480;
void FUN_140173ae0(void *object);

void FUN_142bd99b0() { FUN_140173ae0(&DAT_14378e480); }
}   // namespace f4m_142bd99b0

// @f4 0x142bd99c0
namespace f4m_142bd99c0 {
struct WatchRefHandle
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

struct WatchedReference
{
    unsigned char precedingBases[0x20];
    WatchRefHandle handleRef;
};

extern BSTArrayHeapAllocator DAT_145aa43a0;
extern BSTArrayBase DAT_145aa43b0;

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x142bd99c0
void DestroyComplexWatchRefsA()
{
    WatchedReference** entry = static_cast<WatchedReference**>(DAT_145aa43a0.data);
    if (entry != nullptr)
    {
        const uint32_t count = DAT_145aa43b0.size;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                WatchedReference* reference = *entry;
                if (reference != nullptr)
                {
                    WatchRefHandle* handle = &reference->handleRef;
                    if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                        handle->DeleteThis();
                }
                ++entry;
            } while (--remaining != 0);
        }
        DAT_145aa43a0.Deallocate();
        DAT_145aa43b0.size = 0;
    }
    FUN_141b10fc0(&DAT_145aa43b0);
    FUN_141b11250(&DAT_145aa43a0);
}
}   // namespace f4m_142bd99c0

// @f4 0x142bd9a50
namespace f4m_142bd9a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa43b8;
void FUN_141b50370(void *object);

void FUN_142bd9a50() { FUN_141b50370(&DAT_145aa43b8); }
}   // namespace f4m_142bd9a50
