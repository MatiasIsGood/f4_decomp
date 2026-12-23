// src/f4staging/f4blk_142390000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14239b020
namespace f4m_14239b020 {
class FUN_14239b020_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
};

// Reasoned: calls virtual 0x10 on the object, if any (the owner is not used).
struct FUN_14239b020_Owner
{
    void FUN_14239b020(FUN_14239b020_Object* object);
};

void FUN_14239b020_Owner::FUN_14239b020(FUN_14239b020_Object* object)
{
    if (object)
        object->Unk02();
}
}   // namespace f4m_14239b020

// @f4 0x14239b040
namespace f4m_14239b040 {
// Does nothing (an empty override or callback).
void FUN_14239b040()
{
}
}   // namespace f4m_14239b040

// @f4 0x14239b050
namespace f4m_14239b050 {
void FUN_14210ec90(void*);

void FUN_14239b050(void*, void* object)
{
    if (object != 0) {
        FUN_14210ec90(object);
    }
}
}   // namespace f4m_14239b050

// @f4 0x14239b060
namespace f4m_14239b060 {
struct Object
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void FUN_14232de40(void* field, uint64_t value, uint64_t index);
extern "C" void FUN_14239c150(Object* object, uint64_t value, void* target);

void FUN_14239b060(Object* object, uint64_t value, void* target)
{
    FUN_14232de40(&object->child, (uint32_t)value, (uint32_t)(uintptr_t)target);
    FUN_14239c150(object, value, target);
}
}   // namespace f4m_14239b060

// @f4 0x14239b0b0
namespace f4m_14239b0b0 {
void FUN_14239b1d0(unsigned __int64);
void FUN_14239c150(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14239b0b0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_14239b1d0(auiArg0 + 0x40);
	FUN_14239c150(auiArg0, auiArg1, auiArg2);
}
}   // namespace f4m_14239b0b0

// @f4 0x14239b0f0
namespace f4m_14239b0f0 {
struct Object
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void FUN_14232de40(void* field, uint64_t value, uint64_t index);
extern "C" void FUN_14239c150(Object* object, uint64_t value, void* target);

void FUN_14239b0f0(Object* object, uint64_t value, void* target)
{
    FUN_14232de40(&object->child, (uint32_t)value, (uint32_t)(uintptr_t)target);
    FUN_14239c150(object, value, target);
}
}   // namespace f4m_14239b0f0

// @f4 0x14239b140
namespace f4m_14239b140 {
struct Object
{
    uint8_t unknown000[0x38];
    void* child;
};

extern "C" void FUN_14232df20(void* field, uint64_t value, uint64_t index);
extern "C" void FUN_14239c150(Object* object, uint64_t value, void* target);

void FUN_14239b140(Object* object, uint64_t value, void* target)
{
    FUN_14232df20(&object->child, (uint32_t)value, (uint32_t)(uintptr_t)target);
    FUN_14239c150(object, value, target);
}
}   // namespace f4m_14239b140

// @f4 0x14239b190
namespace f4m_14239b190 {
void FUN_14232df30(unsigned __int64);
void FUN_14239c150(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14239b190(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_14232df30(auiArg0 + 0x48);
	FUN_14239c150(auiArg0, auiArg1, auiArg2);
}
}   // namespace f4m_14239b190

// @f4 0x14239b1d0
namespace f4m_14239b1d0 {
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef unsigned long long size_t;

extern void FUN_14239a350(uint64_t, uint64_t);
extern void FUN_14239b380(uint64_t, uint64_t, uint64_t);
extern "C" void * memmove(void *, const void *, size_t);

void FUN_14239b1d0(int64_t *argument1,int64_t argument2,int64_t argument3)
{
  if (argument1[1] == argument3) {
    FUN_14239b380((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(0));
    return;
  }
  FUN_14239a350((uint64_t)(*argument1 + argument2 * 0x10), (uint64_t)(argument3));
  memmove((void *)(*argument1 + argument2 * 0x10), (const void *)((argument2 + argument3) * 0x10 + *argument1), (size_t)(((argument1[1] - argument2) - argument3) * 0x10));
  argument1[1] = argument1[1] - argument3;
  return;
}
}   // namespace f4m_14239b1d0

// @f4 0x14239b270
namespace f4m_14239b270 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace Render { namespace ComplexPrimitiveBundle { struct InstanceEntry { char data[16]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14239b270
	template <>
	void ArrayDataBase<Render::ComplexPrimitiveBundle::InstanceEntry, AllocatorLH<Render::ComplexPrimitiveBundle::InstanceEntry, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::ComplexPrimitiveBundle::InstanceEntry, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::ComplexPrimitiveBundle::InstanceEntry*)Alloc::Realloc(Data, sizeof(Render::ComplexPrimitiveBundle::InstanceEntry) * capacity);
			else
				Data = (Render::ComplexPrimitiveBundle::InstanceEntry*)Alloc::Alloc(pheapAddr, sizeof(Render::ComplexPrimitiveBundle::InstanceEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_14239b270

// @f4 0x14239b310
namespace f4m_14239b310 {
struct Entry
{
    void* unknown000;
    uint64_t unknown008;
};

struct Object
{
    Entry* entries;
    uint64_t count;
};

extern unsigned char DAT_143873020[];

void FUN_14239b380(Object* object, Object* other, uint64_t count);

void FUN_14239b310(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_14239b380(object, object, count);
    if (count > oldCount)
    {
        Entry* entry = object->entries + oldCount;
        count -= oldCount;
        while (count != 0)
        {
            if (entry)
            {
                entry->unknown000 = &DAT_143873020;
                entry->unknown008 = 0;
            }
            ++entry;
            --count;
        }
    }
}
}   // namespace f4m_14239b310

// @f4 0x14239b380
namespace f4m_14239b380 {
// A 16-byte entry.
struct Entry_14239b380
{
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_14239a350(Entry_14239b380* entries, uint64_t count); // destroys entries, last to first

struct Allocator_14239b380;

// A resizable array of 16-byte entries.
struct Array_14239b380
{
    void FUN_14239b380(Allocator_14239b380* allocator, uint64_t newSize);
    void FUN_14239b270(Allocator_14239b380* allocator, uint64_t capacity); // reallocates the storage

    Entry_14239b380* data;     // 0x00
    uint64_t         size;     // 0x08
    uint64_t         capacity; // 0x10
};

// Resizes the array, destroying removed entries and shrinking or growing the storage as needed.
void Array_14239b380::FUN_14239b380(Allocator_14239b380* allocator, uint64_t newSize)
{
    if (newSize < size)
    {
        FUN_14239a350(data + newSize, size - newSize);
        if (newSize < capacity >> 1)
        {
            FUN_14239b270(allocator, newSize);
        }
    }
    else if (newSize > capacity)
    {
        FUN_14239b270(allocator, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_14239b380

// @f4 0x14239b420
namespace f4m_14239b420 {
namespace Scaleform {
class RefCountNTSImpl;
namespace Render {
class Bundle;
class BundleEntry;
}
}
namespace Scaleform {
namespace Render {
class Bundle {
public:
    void RemoveEntry(Scaleform::Render::BundleEntry *);
};
class BundleEntry {
public:
    void SetBundle(Scaleform::Render::Bundle * b, unsigned __int64 indexHint);
};
}
class RefCountNTSImpl {
public:
    void Release() const;
};
}

// src: PC_PDB_2019 0x14239b420
void Scaleform::Render::BundleEntry::SetBundle(Scaleform::Render::Bundle * b, unsigned __int64 indexHint)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)b;
    struct { uint8_t *v; } w_v1;

    w_v1.v = *(uint8_t **)(self + 0x28);
    if ((w_v1.v != (uint8_t *)0x0) && (w_v1.v != a1)) {
        *(int *)(w_v1.v + 8) = *(int *)(w_v1.v + 8) + 1;
        w_v1.v = *(uint8_t **)(self + 0x28);
        ((Scaleform::Render::Bundle *)(w_v1.v))->RemoveEntry((Scaleform::Render::BundleEntry *)(self));
        if (w_v1.v != (uint8_t *)0x0) {
            ((Scaleform::RefCountNTSImpl *)((uint8_t *)w_v1.v))->Release();
        }
    }
    if (a1 != (uint8_t *)0x0) {
        *(int *)(a1 + 8) = *(int *)(a1 + 8) + 1;
    }
    if (*(uint8_t **)(self + 0x28) != (uint8_t *)0x0) {
        ((Scaleform::RefCountNTSImpl *)(*(uint8_t **)(self + 0x28)))->Release();
    }
    *(short *)(self + 0x12) = (short)indexHint;
    *(uint8_t **)(self + 0x28) = a1;
    return;
}
}   // namespace f4m_14239b420

// @f4 0x14239b570
namespace f4m_14239b570 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object2
{
    virtual void vf0();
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
    virtual void* vf14(void*, int, void*);
};

struct StackObj40
{
    int m0;
    StackObj40(int a) : m0(a) {}
};

extern Object2* DAT_146577eb0;
void FUN_14210ecb0(void*);
bool FUN_142326520(uint32_t);
void* FUN_142397e20(void*, uint32_t, bool);
void FUN_14239b420(void*, void*, uint64_t);
bool FUN_14239bc10(void*, int, int);

struct SKI_BlendMode
{
    virtual bool FUN_14239b570(void* d, Object* p, void* tr, void* r, void* ibundles);
};

bool SKI_BlendMode::FUN_14239b570(void* d, Object* p, void* tr, void* r, void* ibundles)
{
    if (!p->m28)
    {
        uint32_t mode = (uint32_t)(uintptr_t)d;
        StackObj40 tmp(0x43);
        void* mem = DAT_146577eb0->vf14(tr, 0x90, &tmp);
        void* bundle;
        if (mem)
        {
            bundle = FUN_142397e20(mem, mode, FUN_142326520(mode) ? FUN_14239bc10(ibundles, 6, 7) : false);
        }
        else
        {
            bundle = 0;
        }
        FUN_14239b420(p, bundle, 0);
        if (bundle)
        {
            FUN_14210ecb0(bundle);
        }
    }
    return p->m28 != 0;
}
}   // namespace f4m_14239b570

// @f4 0x14239b640
namespace f4m_14239b640 {
extern "C" void* FUN_142397f50(void* self);
extern "C" void FUN_14239b420(void* self, void* a, uint32_t b);
extern "C" void FUN_14210ecb0(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_14239b640 {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" bool FUN_14239b640(void* a, void* b, Cls_14239b640* self, void* d)
{
    if (self->unk28 == nullptr) {
        void* vtblOwner = DAT_146577eb0;
        uint32_t local = 0x43;
        void** vtbl = *reinterpret_cast<void***>(vtblOwner);
        void* rax = reinterpret_cast<void*(*)(void*, void*, uint32_t, uint32_t*)>(vtbl[0xe])(vtblOwner, d, 0x58, &local);
        void* rbx;
        if (rax != nullptr) {
            rbx = FUN_142397f50(rax);
        } else {
            rbx = nullptr;
        }
        FUN_14239b420(self, rbx, 0);
        if (rbx != nullptr) {
            FUN_14210ecb0(rbx);
        }
    }
    return self->unk28 != nullptr;
}
}   // namespace f4m_14239b640

// @f4 0x14239b6d0
namespace f4m_14239b6d0 {
namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace Render {

class TreeCacheRoot;
class Renderer2DImpl;
class FilterSet;

class SortKeyInterface {
public:
    uint8_t pad00[8];
    uint32_t Type;
};

class SortKey {
public:
    SortKeyInterface* pImpl;
    void* Data;
};

class Bundle : public RefCountNTSImpl {
};

class FilterBundle : public Bundle {
public:
    FilterBundle(FilterSet* pfilterSet, bool mask) throw();
    uint8_t pad00[0x90];
};

class BundleEntry {
public:
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    unsigned short ChainHeight;
    unsigned short IndexHint;
    SortKey Key;
    Bundle* pBundle;
    bool Removed;
    void* pSourceNode;

    void SetBundle(Bundle* pbundle, size_t key);
};

class BundleIterator {
public:
    BundleEntry* pFirst;
    BundleEntry* pLast;
};

class SKI_Filter {
public:
    virtual ~SKI_Filter();
    virtual bool UpdateBundleEntry(void* d, BundleEntry* p, TreeCacheRoot* tr, Renderer2DImpl*, const BundleIterator& ibundles);
    uint8_t pad08[8];
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x14239b6d0
bool SKI_Filter::UpdateBundleEntry(void* d, BundleEntry* p, TreeCacheRoot* tr, Renderer2DImpl*, const BundleIterator& ibundles) {
    if (!p->pBundle) {
        AllocInfo info(0x43);
        void* mem = DAT_146577eb0->AllocAutoHeap(tr, sizeof(FilterBundle), &info);
        FilterBundle* b;
        if (mem) {
            bool mask = false;
            int depth = 0;
            BundleEntry* e = ibundles.pFirst;
            BundleEntry* last = ibundles.pLast;
            if (e) {
                do {
                    if (depth == 1) {
                        uint32_t t = e->Key.pImpl->Type;
                        if (t - 4 <= 1) {
                            mask = true;
                            break;
                        }
                    }
                    uint32_t t = e->Key.pImpl->Type;
                    if (t == 9) {
                        --depth;
                        if (depth <= 0) {
                            break;
                        }
                    } else if (t == 8) {
                        ++depth;
                    }
                    if (e == last) {
                        break;
                    }
                    e = e->pNextPattern;
                } while (e);
            }
            b = new (mem) FilterBundle(static_cast<FilterSet*>(d), mask);
        } else {
            b = nullptr;
        }
        p->SetBundle(b, 0);
        if (b) {
            b->Release();
        }
    }
    return p->pBundle != nullptr;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14239b6d0

// @f4 0x14239b7c0
namespace f4m_14239b7c0 {
// FUN_14239b7c0: when the target has no object at +0x28 yet, creates one (0x68 bytes, stat 0x43,
// allocated from the heap that owns a_owner), hands it to the target and drops the local
// reference. Returns whether the target now has its object.

struct AllocInfo
{
    uint32_t statId;
};

class ScaleformHeap
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07();
    virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0a(); virtual void Unk_0b();
    virtual void Unk_0c(); virtual void Unk_0d();
    virtual void* AllocAutoHeap(const void* a_owner, uint64_t a_size, AllocInfo* a_info);
};

extern ScaleformHeap* DAT_146577eb0;

struct CreatedObject;

CreatedObject* FUN_1423981a0(void* a_memory) throw();
void FUN_14210ecb0(CreatedObject* a_object) throw();

struct ObjectTarget
{
    void FUN_14239b420(CreatedObject* a_object, int a_unk) throw();

    unsigned char pad00[0x28];
    CreatedObject* object;
};

bool FUN_14239b7c0(void* a_unused1, void* a_unused2, ObjectTarget* a_target, const void* a_owner)
{
    if (!a_target->object) {
        AllocInfo info;
        info.statId = 0x43;
        void* memory = DAT_146577eb0->AllocAutoHeap(a_owner, 0x68, &info);
        CreatedObject* created = memory ? FUN_1423981a0(memory) : 0;
        a_target->FUN_14239b420(created, 0);
        if (created) {
            FUN_14210ecb0(created);
        }
    }
    return a_target->object != 0;
}
}   // namespace f4m_14239b7c0

// @f4 0x14239b850
namespace f4m_14239b850 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace Render
{

struct Object_14239b850;
struct Object2_14239b850;
struct Object3_14239b850;
struct Object4_14239b850;
struct Object5_14239b850;

struct Object_14239b850
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object2_14239b850
{
    virtual void vf0();
    virtual void* vf1(void*, Object_14239b850*, void*);
    virtual void* vf2(void*);
};

struct Object3_14239b850
{
    virtual void vf0();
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
    virtual Object4_14239b850* vf14(void*, int, void*);
};

struct Object4_14239b850
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object5_14239b850* m40; // +0x40
    unsigned char m48; // +0x48
};

struct Object5_14239b850
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct StackObj50_14239b850
{
    int m0; // +0x0
};

extern Object3_14239b850* DAT_146577eb0;
extern unsigned char DAT_142f00950[];
extern unsigned char DAT_1438a05a0[];
void* FUN_14210ecb0(Object4_14239b850*);
void* FUN_14232a860(void*, void*, void*);
void* FUN_142397fc0(Object4_14239b850*, void*, void*);
void* FUN_14239b420(void*, Object4_14239b850*, int);

struct SKI_Primitive
{
    bool UpdateBundleEntry(void* d, Object_14239b850* p, void* tr, void* r);
};

// src: PC_PDB_2019 0x14239b850
bool SKI_Primitive::UpdateBundleEntry(void* d, Object_14239b850* p, void* tr, void* r)
{
    StackObj50_14239b850 tmp;
    if (p->m28 == 0)
    {
        ((Object2_14239b850*)DAT_1438a05a0)->vf1(d, p, tr);
        tmp.m0 = 0x43;
        Object4_14239b850* result2 = (Object4_14239b850*)(DAT_146577eb0->vf14(tr, 0xa8, &tmp));
        Object4_14239b850* value7;
        if (result2 != 0)
        {
            FUN_142397fc0(result2, tr, r);
            Object5_14239b850* value4 = result2->m40;
            result2->m0 = DAT_142f00950;
            FUN_14232a860(&result2->m48, value4->m50, d);
            value7 = result2;
        }
        else
        {
            value7 = 0;
        }
        FUN_14239b420(p, value7, 0);
        if (value7 != 0)
        {
            FUN_14210ecb0(value7);
        }
        ((Object2_14239b850*)DAT_1438a05a0)->vf2(d);
    }
    return (p->m28 != 0);
}
}
}
}   // namespace f4m_14239b850

// @f4 0x14239b930
namespace f4m_14239b930 {
extern "C" void* DAT_146577eb0;
extern "C" void* FUN_1423982c0(void* self, void* a);
extern "C" void FUN_14239b420(void* self, void* a, uint32_t b);
extern "C" void FUN_14210ecb0(void* self);

struct Cls_14239b930 {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" bool FUN_14239b930(void* a, void* b, Cls_14239b930* self, void* d)
{
    if (self->unk28 == nullptr) {
        void* mgr = DAT_146577eb0;
        uint32_t local = 0x43;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        void* obj = reinterpret_cast<void*(*)(void*, void*, uint32_t, uint32_t*)>(vtbl[0x0e])(mgr, d, 0xb0, &local);
        void* rbx;
        if (obj != nullptr) {
            rbx = FUN_1423982c0(obj, b);
        } else {
            rbx = nullptr;
        }
        FUN_14239b420(self, rbx, 0);
        if (rbx != nullptr) {
            FUN_14210ecb0(rbx);
        }
    }
    return self->unk28 != nullptr;
}
}   // namespace f4m_14239b930

// @f4 0x14239b9c0
namespace f4m_14239b9c0 {
// Makes sure the movie object has its 0x58-byte helper: when it has none, creates one on the given heap from the
// source, hands it over and drops the local reference.  Returns whether the object now has a helper.

struct AllocInfo
{
	uint32_t statID;  // 00
};

class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void* AllocAutoHeap(const void* a_heapAddr, uint64_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* DAT_146577eb0;

struct Helper
{
	void FUN_14210ecb0();  // release
};

Helper* FUN_142398960(void* a_memory, void* a_source);  // constructs the helper in place

struct MovieObject
{
	void FUN_14239b420(Helper* a_helper, uint32_t a_flags);  // set helper

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	Helper* helper;   // 28
};

struct HelperInstaller
{
	bool FUN_14239b9c0(void* a_source, MovieObject* a_object, const void* a_heapAddr);
};

bool HelperInstaller::FUN_14239b9c0(void* a_source, MovieObject* a_object, const void* a_heapAddr)
{
	if (!a_object->helper) {
		AllocInfo info = { 0x43 };
		void* memory = DAT_146577eb0->AllocAutoHeap(a_heapAddr, 0x58, &info);
		Helper* helper = memory ? FUN_142398960(memory, a_source) : 0;
		a_object->FUN_14239b420(helper, 0);
		if (helper)
			helper->FUN_14210ecb0();
	}
	return a_object->helper != 0;
}
}   // namespace f4m_14239b9c0

// @f4 0x14239ba50
namespace f4m_14239ba50 {
struct AllocInfo
{
    uint32_t statId;
};

struct MemoryHeap
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};

extern MemoryHeap* DAT_146577eb0;

struct Child
{
    Child* FUN_142398a70(void* source);
    void FUN_14210ecb0();
};

struct Parent
{
    uint8_t unk00[0x28];
    Child* child;

    void FUN_14239b420(Child* value, bool notify);
};

struct ChildFactory
{
    bool FUN_14239ba50(void* source, Parent* parent, const void* heapOwner);
};

bool ChildFactory::FUN_14239ba50(void* source, Parent* parent, const void* heapOwner)
{
    if (!parent->child)
    {
        AllocInfo info = {0x43};
        void* memory = DAT_146577eb0->AllocAutoHeap(heapOwner, 0xa0, &info);
        Child* created = memory ? static_cast<Child*>(memory)->FUN_142398a70(source) : 0;
        parent->FUN_14239b420(created, false);
        if (created)
            created->FUN_14210ecb0();
    }
    return parent->child != 0;
}
}   // namespace f4m_14239ba50

// @f4 0x14239bae0
namespace f4m_14239bae0 {
// Always false (a trivial override).
bool FUN_14239bae0()
{
    return false;
}
}   // namespace f4m_14239bae0

// @f4 0x14239baf0
namespace f4m_14239baf0 {
extern "C" bool FUN_14239c740(void* self, uint64_t* out, void* arg);
extern "C" void FUN_14210ebf0(void* self);
extern "C" void FUN_14210ec90(void* self);

struct Cls_14239baf0 {
    uint8_t unk00[0x40];
    uint8_t* unk40;
};

struct Cls_14239baf0_arg {
    uint8_t unk00[0x38];
    void* unk38;
};

extern "C" void FUN_14239baf0(Cls_14239baf0* self, Cls_14239baf0_arg* arg)
{
    uint64_t out;
    if (!FUN_14239c740(self, &out, arg)) {
        return;
    }
    void* rcx = arg->unk38;
    uint8_t* rbx = self->unk40 + (out << 4);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0xe])(rcx);
    void* rdi = rax;
    if (rax != nullptr) {
        FUN_14210ebf0(rax);
    }
    void* old = *reinterpret_cast<void**>(rbx + 8);
    if (old != nullptr) {
        FUN_14210ec90(old);
    }
    *reinterpret_cast<void**>(rbx + 8) = rdi;
}
}   // namespace f4m_14239baf0

// @f4 0x14239bb60
namespace f4m_14239bb60 {
uint64_t FUN_14239c740(uint64_t, uint64_t, uint64_t);
class DispatchInterface14239bb60_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14232ed50(uint64_t, uint32_t, uint64_t);

uint64_t FUN_14239bb60(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = FUN_14239c740(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14239bb60_28*>(value2)->Invoke();
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = FUN_14232ed50(arg1 + 0x48, value5, callResult2);
    return callResult3;
}
}   // namespace f4m_14239bb60

// @f4 0x14239bc10
namespace f4m_14239bc10 {
struct Node_14239bc10 {
    Node_14239bc10* next;   
    uint64_t unk08;         
    uint64_t unk10;         
    void* data;             
};

struct List_14239bc10 {
    Node_14239bc10* head;   
    Node_14239bc10* tail;   
};

struct Data_14239bc10 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t count;         
};

bool FUN_14239bc10(List_14239bc10* list, uint32_t matchValue, uint32_t otherValue)
{
    Node_14239bc10* node = list->head;
    Node_14239bc10* tail = list->tail;
    int balance = 0;

    if (node == 0)
        return false;

    for (;;) {
        if (balance == 1) {
            Data_14239bc10* data = (Data_14239bc10*)node->data;
            uint32_t remaining = data->count - 4;
            if (remaining <= (uint32_t)balance)
                return true;
        }

        Data_14239bc10* data = (Data_14239bc10*)node->data;
        uint32_t count = data->count;
        if (count == otherValue) {
            --balance;
            if (balance > 0)
                goto advance;
            return false;
        }
        if (count == matchValue)
            ++balance;

    advance:
        if (node == tail)
            return false;
        node = node->next;
        if (node == 0)
            return false;
    }
}
}   // namespace f4m_14239bc10

// @f4 0x14239bc70
namespace f4m_14239bc70 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt0Equals(const uint64_t* fields, uint64_t expected) {
    return fields[0] == expected;
}
}   // namespace f4m_14239bc70

// @f4 0x14239bc80
namespace f4m_14239bc80 {
struct Manager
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
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_14239bc80(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_14239bc80

// @f4 0x14239bd80
namespace f4m_14239bd80 {
struct Buffer
{
    void** items;
    uint64_t count;
};

extern "C" void FUN_14239c3c0(Buffer* object, uint64_t count);
extern "C" void FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_14239bd80(Buffer* object, uint64_t index, void* const& source)
{
    FUN_14239c3c0(object, object->count + 1);
    uint64_t count = object->count;
    if (index < count - 1)
    {
        void** items = object->items;
        FUN_142936d6e(&items[index + 1], &items[index], (count - index - 1) * 8);
    }
    void** slot = &object->items[index];
    if (slot != NULL)
        *slot = source;
}
}   // namespace f4m_14239bd80

// @f4 0x14239bdf0
namespace f4m_14239bdf0 {
void* FUN_142936d6e(void* destination, const void* source, size_t byteCount);

struct DisplayEntry;

struct DisplayArray
{
    DisplayEntry** entries;
    size_t count;
};

void FUN_14239c3c0(DisplayArray* array, size_t count);

struct DisplayList
{
    void* owner;
    void* heap;
    DisplayArray children;

    void FUN_14239bdf0(size_t index, DisplayEntry* entry);
};

void DisplayList::FUN_14239bdf0(size_t index, DisplayEntry* entry)
{
    DisplayArray& array = children;
    FUN_14239c3c0(&array, array.count + 1);
    const size_t count = array.count;
    if (index < count - 1)
    {
        DisplayEntry** first = array.entries + index;
        FUN_142936d6e(first + 1, first, (count - index - 1) * sizeof(*first));
    }
    new (array.entries + index) DisplayEntry*(entry);
}
}   // namespace f4m_14239bdf0

// @f4 0x14239be80
namespace f4m_14239be80 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Bundle.cpp, BundleEntryRangeMatcher::Match
// src: PC_PDB_2019 0x14239be80

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;

template<class T> class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {

class BundleEntry;
class Bundle { public: void Release(); };
class SortKey;

enum SortKeyFlags
{
    SKF_RangeStart          = 0x1000,
    SKF_MatchNoOverlap      = 0x2000,
    SKF_MatchSingleOverlap  = 0x4000,
    SKF_MatchNever          = 0x8000
};

enum SortKeyType { SortKey_None };

enum SortKeyTransition
{
    SKT_Skip,
    SKT_Replace,
    SKT_End
};

typedef void* SortKeyData;

struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}
    virtual void AddRef(SortKeyData) { }
    virtual void Release(SortKeyData) { }
    virtual SortKeyTransition GetRangeTransition(SortKeyData, const SortKey&) { return SKT_Skip; }
};

class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
public:
    unsigned    GetFlags() const { return pImpl->Flags; }

    bool MatchNoOverlap(const SortKey& other)
    {
        if (GetFlags() & SKF_MatchNever)
            return false;
        return (Data == other.Data) && (pImpl == other.pImpl) && (GetFlags() & SKF_MatchNoOverlap);
    }

    bool IsRangeStartKey() const { return (GetFlags() & SKF_RangeStart) != 0; }

    SortKeyTransition GetRangeTransition(const SortKey& other) const
    {
        return pImpl->GetRangeTransition(Data, other);
    }
};

class TreeCacheNode
{
public:
    char   pad[0x48];
    UInt16 Depth;
};

class BundleEntry
{
    friend class BundleEntryRange;
    friend class BundleEntryRangeMatcher;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
};

class BundleEntryRange
{
    friend class BundleEntryRangeMatcher;
    BundleEntry*  pFirst;
    BundleEntry*  pLast;
    UInt32        Length;
public:
    unsigned     GetLength() const  { return (unsigned)(Length & ~0x80000000u); }
    BundleEntry* GetFirst() const   { return pFirst; }
    BundleEntry* GetLast() const    { return pLast; }
};

enum { Bundle_MergeLengthLimit = 8 };

class BundleEntryRangeMatcher : public BundleEntryRange
{
    mutable BundleEntry* pLastEntries[Bundle_MergeLengthLimit];
    mutable UPInt        LastEntryCount;

    inline BundleEntry* getLastEntry(UPInt index) const;
    inline void         setLastEntry(UPInt index, BundleEntry* entry) const;

public:
    bool Match(BundleEntryRange& other, unsigned *mergeDepth = 0) const;
};

inline BundleEntry* BundleEntryRangeMatcher::getLastEntry(UPInt index) const
{
    return (index < LastEntryCount) ? pLastEntries[index] : 0;
}
inline void BundleEntryRangeMatcher::setLastEntry(UPInt index, BundleEntry* entry) const
{
    if (index >= LastEntryCount)
    {
        if (index >= Bundle_MergeLengthLimit)
            return;
        while (LastEntryCount < index)
            pLastEntries[LastEntryCount++] = 0;
        LastEntryCount++;
    }
    pLastEntries[index] = entry;
}

bool BundleEntryRangeMatcher::Match(BundleEntryRange& other, unsigned *mergeDepth) const
{
    if (other.GetLength() > GetLength())
        return false;

    BundleEntry* p0 = pFirst;
    BundleEntry* p1 = other.pFirst;

    if (!p0 || !p1)
        return (p1 == 0);

    enum { KeyStackLimit = 6 };
    unsigned    keyStackTop = 0;
    unsigned    matchTop = 0;
    SortKey*    keyStack[KeyStackLimit];
    UPInt       chainIndex = 0;

    do {
        bool mergedItem = false;
        if ((matchTop == keyStackTop) && (p0->Key.MatchNoOverlap(p1->Key)))
        {
            if (mergeDepth)
            {
                BundleEntry* chain = getLastEntry(chainIndex);
                if (!chain)
                    chain = p0;
                while(chain->pChain)
                    chain = chain->pChain;

                chain->pChain = p1;
                chain->ChainHeight = (UInt16)(chain->pSourceNode->Depth - *mergeDepth);

                setLastEntry(chainIndex, p1);
            }

            p1 = (p1 != other.GetLast()) ? p1->pNextPattern : 0;
            mergedItem = true;
        }

        if (p0->Key.IsRangeStartKey())
        {
            if (keyStackTop == KeyStackLimit)
                return false;
            keyStack[keyStackTop++] = &p0->Key;
            if (mergedItem)
                matchTop++;
        }

        else if (keyStackTop != 0)
        {
            SortKeyTransition t =
                keyStack[keyStackTop-1]->GetRangeTransition(p0->Key);

            if (t != SKT_Skip)
            {
                if ((matchTop == keyStackTop) && !mergedItem)
                    return false;

                if (t == SKT_End)
                {
                    if (matchTop == keyStackTop)
                        matchTop--;
                    keyStackTop--;
                }
                else
                {
                    keyStack[keyStackTop-1] = &p0->Key;
                }
            }
        }

        if (p0 == GetLast())
            break;
        p0 = p0->pNextPattern;
        chainIndex++;

    } while(p1);

    return (p1 == 0);
}

}}
}   // namespace f4m_14239be80
