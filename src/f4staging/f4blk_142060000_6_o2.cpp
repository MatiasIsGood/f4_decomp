// src/f4staging/f4blk_142060000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142066030
namespace f4m_142066030 {
typedef uint64_t code_t(...);

extern char DAT_142eb4190[];
void FUN_14207a0f0(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t * FUN_142158950(uint64_t *a1);
uint64_t * FUN_14215be20(uint64_t *a1, int64_t a2);
void FUN_1421aca00(void*);

struct ASStringNode
{
    uint8_t pad0[0x18];
    int refCount;
};

__forceinline void Help_1(uint64_t *& a1, uint64_t& u6)
{
    a1[1] = u6;
}

uint64_t * FUN_142066030(uint64_t *a1, int64_t a2)
{
  int64_t l3;
  int64_t l4;
  int64_t * __restrict pl5;
  uint64_t u6;
  int64_t h8;
  int64_t h10;
  uint64_t a3;
  int64_t l2;

  u6 = *(uint64_t *)(a2 + 0x18);
  Help_1(a1, u6);
  *(uint32_t *)(a1 + 4) = 1;
  *(uint8_t *)(a1 + 5) = 1;
  a1[6] = a2;
  *a1 = (uint64_t)(DAT_142eb4190);
  pl5 = (int64_t *)FUN_142158950(&a3);
  l3 = *pl5;
  l2 = *(int64_t *)(0x198 + a2);
  pl5 = *(int64_t **)(l3 + 200);
  l4 = *(pl5 + 0x19);
  u6 = (**(code_t **)(*pl5 + 0x20))(pl5, &h10);
  h8 = l3;
  FUN_14207a0f0(0x30 + l2, u6, l4, (uint64_t)(&h8));
  {
    ASStringNode* node = (ASStringNode*)h10;
    if (--node->refCount == 0) FUN_1421aca00(node);
  }
  a1[7] = l3;
  pl5 = (int64_t *)FUN_14215be20(&a3, a2);
  l3 = *pl5;
  l2 = *(int64_t *)(a2 + 0x198);
  pl5 = *(int64_t **)(l3 + 200);
  l4 = pl5[0x19];
  u6 = (**(code_t **)(*pl5 + 0x20))(pl5, &h10);
  h8 = l3;
  FUN_14207a0f0(l2 + 0x30, u6, l4, (uint64_t)(&h8));
  {
    ASStringNode* node = (ASStringNode*)h10;
    if (--node->refCount == 0) FUN_1421aca00(node);
  }
  a1[8] = l3;
  return a1;
}
}   // namespace f4m_142066030

// @f4 0x142066170
namespace f4m_142066170 {
void FUN_142069330(void*);
void FUN_142083f40(void*);

void FUN_142066170(void* apArg1)
{
    FUN_142083f40(apArg1);
    FUN_142069330(apArg1);
}
}   // namespace f4m_142066170

// @f4 0x1420661b0
namespace f4m_1420661b0 {
void FUN_14208f620(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1420661b0(ObjectData* object)
{
    FUN_14208f620(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_1420661b0

// @f4 0x142066490
namespace f4m_142066490 {
struct ObjectArray
{
    void** entries;
    uint64_t count;
};

class ObjectManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void** entries);
};

void FUN_14210ec90(void* item);

extern ObjectManager* DAT_146577eb0;

void FUN_142066490(ObjectArray* object)
{
    uint64_t count = object->count;
    void** entries = object->entries;
    void** item = entries + count - 1;
    for (uint64_t remaining = count; remaining != 0; --remaining)
    {
        void* current = *item;
        if (current != NULL)
            FUN_14210ec90(current);
        --item;
    }
    DAT_146577eb0->unknown060(object->entries);
}
}   // namespace f4m_142066490

// @f4 0x1420664f0
namespace f4m_1420664f0 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;
extern "C" void FUN_14210ecb0(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void FUN_1420664f0(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            FUN_14210ecb0(*p);
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_1420664f0

// @f4 0x142066610
namespace f4m_142066610 {
extern "C" void FUN_14206ccf0(void* self);
extern "C" void* DAT_146577eb0;

struct Container_142066610 {
    void* data;
    uint64_t count;
};

extern "C" void FUN_142066610(Container_142066610* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            FUN_14206ccf0(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(DAT_146577eb0, data);
}
}   // namespace f4m_142066610

// @f4 0x142066700
namespace f4m_142066700 {
void FUN_14208f620(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142066700(ObjectData* object)
{
    FUN_14208f620(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_142066700

// @f4 0x142066740
namespace f4m_142066740 {
struct Object
{
    void* unknown000;
    void* unknown008;
};

class GlobalObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* value);
};

extern GlobalObject* DAT_146577eb0;

void FUN_14208f620(void* first, void* second);

void FUN_142066740(Object* object)
{
    FUN_14208f620(object->unknown000, object->unknown008);
    void* value = object->unknown000;
    DAT_146577eb0->unknown060(value);
}
}   // namespace f4m_142066740

// @f4 0x142066770
namespace f4m_142066770 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142066770(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142066770

// @f4 0x1420667a0
namespace f4m_1420667a0 {
// Destroys a run of 0x20-byte elements and their owned resources.  src: reasoned name
extern "C" void FUN_14208ecc0(void* elements, uint64_t count);

// The allocation manager singleton that owns the element block.  src: shared symbol map
extern "C" uint8_t* DAT_146577eb0;

// The manager whose twelfth virtual slot releases a tracked block.  src: reasoned name
class AllocationManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Detach(void* block);  // 0x60
};

// A heap block and its element count.  src: reasoned name
struct ManagedArray {
    void* elements;   // 0x00
    uint64_t count;   // 0x08
};

// Destroys the elements and releases the block through the manager.  src: reasoned name
void ManagedArray_Release(ManagedArray* self)
{
    FUN_14208ecc0(self->elements, self->count);

    if (self->elements != NULL)
        ((AllocationManager*)DAT_146577eb0)->Detach(self->elements);
}
}   // namespace f4m_1420667a0

// @f4 0x142066890
namespace f4m_142066890 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142066890(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142066890

// @f4 0x1420668e0
namespace f4m_1420668e0 {
void FUN_14208ecc0(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1420668e0(ObjectData* object)
{
    FUN_14208ecc0(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_1420668e0

// @f4 0x142066950
namespace f4m_142066950 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142066950(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142066950

// @f4 0x142066c80
namespace f4m_142066c80 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;
extern "C" void FUN_14210ec90(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void FUN_142066c80(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            FUN_14210ec90(*p);
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_142066c80

// @f4 0x142066ce0
namespace f4m_142066ce0 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;
extern "C" void FUN_14210ecb0(void* p);

struct GArray {
    void** m_data;
    uint64_t m_size;
};

void FUN_142066ce0(GArray* self) {
    uint64_t n = self->m_size;
    void** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            FUN_14210ecb0(*p);
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_142066ce0

// @f4 0x142066e00
namespace f4m_142066e00 {
extern "C" void FUN_14206ccf0(void* self);
extern "C" void* DAT_146577eb0;

struct Container_142066610 {
    void* data;
    uint64_t count;
};

extern "C" void FUN_142066e00(Container_142066610* self)
{
    uint64_t count = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x30;
    p += count * 0x30;
    if (count != 0) {
        do {
            FUN_14206ccf0(p);
            p -= 0x30;
        } while (--count);
    }
    void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
    void* data = self->data;
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xc])(DAT_146577eb0, data);
}
}   // namespace f4m_142066e00

// @f4 0x142066ef0
namespace f4m_142066ef0 {
void FUN_14208f620(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142066ef0(ObjectData* object)
{
    FUN_14208f620(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_142066ef0

// @f4 0x142066f30
namespace f4m_142066f30 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142066f30(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142066f30

// @f4 0x142066f60
namespace f4m_142066f60 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14208f620(void* apA, void* apB);

void FUN_142066f60(void** apThis)
{
	FUN_14208f620(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142066f60

// @f4 0x142066f90
namespace f4m_142066f90 {
void FUN_14208ecc0(void* first, void* second);

struct ObjectData
{
    void* unknown000;
    void* unknown008;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* entry);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142066f90(ObjectData* object)
{
    FUN_14208ecc0(object->unknown000, object->unknown008);
    void* entry = object->unknown000;
    if (entry != NULL)
        DAT_146577eb0->unknown060(entry);
}
}   // namespace f4m_142066f90
