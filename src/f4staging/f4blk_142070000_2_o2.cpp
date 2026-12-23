// src/f4staging/f4blk_142070000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142072030
namespace f4m_142072030 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
};

void FUN_142080fd0(void*, void*);

Object* FUN_142072030(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u0 = apArg1->u0;
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	FUN_142080fd0(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_142072030

// @f4 0x142072070
namespace f4m_142072070 {
extern "C" void FUN_1421281b0(void* ptr);
extern "C" void FUN_142128e20(void* ptr);

struct Pair_142072070 {
    void* first;
    void* second;
};

extern "C" Pair_142072070* FUN_142072070(Pair_142072070* self, Pair_142072070* other)
{
    void* p = other->first;
    if (p != nullptr) {
        FUN_1421281b0(p);
    }
    void* q = self->first;
    if (q != nullptr) {
        FUN_142128e20(q);
    }
    self->first = other->first;
    self->second = other->second;
    return self;
}
}   // namespace f4m_142072070

// @f4 0x1420720d0
namespace f4m_1420720d0 {
namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class VMAbcFile;

            namespace Instances {
                namespace fl {
                    class Namespace;
                }
            }
            namespace ClassTraits {
                class Traits;
            }
            namespace Abc {
                struct TraitInfo;
            }

            // src: PC_PDB_2019 (class name)
            template <class T>
            class SPtr {
            public:
                SPtr& operator=(const SPtr& other);

                T* pObject;
            };

            // src: PC_PDB_2019 (class and member names, layout)
            class SlotInfo {
            public:
                SlotInfo& operator=(const SlotInfo& other);

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;                                     // 04
                SPtr<const Instances::fl::Namespace> pNs;           // 08
                SPtr<const ClassTraits::Traits> CTraits;            // 10
                SPtr<VMAbcFile> File;                               // 18
                const Abc::TraitInfo* TI;                           // 20
            };

            // src: PC_PDB_2019 0x1420720d0
            SlotInfo& SlotInfo::operator=(const SlotInfo& other)
            {
                if (this != &other) {
                    ReadOnly = other.ReadOnly;
                    DontEnum = other.DontEnum;
                    DontDelete = other.DontDelete;
                    Internal = other.Internal;
                    CppBinding = other.CppBinding;
                    BindType = other.BindType;
                    pNs = other.pNs;
                    CTraits = other.CTraits;
                    File = other.File;
                    TI = other.TI;
                    ValueInd = other.ValueInd;
                }
                return *this;
            }
        }
    }
}
}   // namespace f4m_1420720d0

// @f4 0x1420721b0
namespace f4m_1420721b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void FUN_14210ebf0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);

Object* FUN_1420721b0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	unsigned __int64 v0 = apArg1->u18;
	if (v0)
	{
	FUN_14210ebf0(v0);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	apThis->u18 = apArg1->u18;
	unsigned __int64 v2 = apArg1->u20;
	if (v2)
	{
	FUN_14210ebf0(v2);
	}
	unsigned __int64 v3 = apThis->u20;
	if (v3)
	{
	FUN_14210ec90(v3);
	}
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace f4m_1420721b0

// @f4 0x142072240
namespace f4m_142072240 {
void FUN_142080fd0(void* apThis);

void* FUN_142072240(void* apThis)
{
	FUN_142080fd0(apThis);
	return apThis;
}
}   // namespace f4m_142072240

// @f4 0x142072260
namespace f4m_142072260 {
void FUN_1420810c0(void* apThis);

void* FUN_142072260(void* apThis)
{
	FUN_1420810c0(apThis);
	return apThis;
}
}   // namespace f4m_142072260

// @f4 0x142072280
namespace f4m_142072280 {
void FUN_142081180(void* apThis);

void* FUN_142072280(void* apThis)
{
	FUN_142081180(apThis);
	return apThis;
}
}   // namespace f4m_142072280

// @f4 0x1420722a0
namespace f4m_1420722a0 {
void FUN_142081240(void* apThis);

void* FUN_1420722a0(void* apThis)
{
	FUN_142081240(apThis);
	return apThis;
}
}   // namespace f4m_1420722a0

// @f4 0x1420722c0
namespace f4m_1420722c0 {
void FUN_142180e50(void* apThis);

void* FUN_1420722c0(void* apThis)
{
	FUN_142180e50(apThis);
	return apThis;
}
}   // namespace f4m_1420722c0

// @f4 0x1420722e0
namespace f4m_1420722e0 {
void FUN_1420812d0();

void *FUN_1420722e0(void *object) {
  FUN_1420812d0();
  return object;
}
}   // namespace f4m_1420722e0

// @f4 0x142072300
namespace f4m_142072300 {
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
	char pad08[0x18];
	unsigned int u20;
};

void FUN_142124340(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_142072300(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_142124340(auiArg0, apArg1->p0->u0, apArg1->p0->u20);
	return auiArg0;
}
}   // namespace f4m_142072300

// @f4 0x142072330
namespace f4m_142072330 {
extern "C" void FUN_142124340(void* self, void* ptr, uint64_t value);

extern "C" void* FUN_142072330(void* self, uint64_t* handle)
{
    uint64_t raw = *handle;
    uint64_t base = raw & 0xFFFFFFFFFFFFFFFCULL;
    uint8_t* obj = reinterpret_cast<uint8_t*>(base + 0xC);
    uint64_t value = *reinterpret_cast<uint64_t*>(obj - 0xC) & 0x7FFFFFFFFFFFFFFFULL;
    FUN_142124340(self, obj, value);
    return self;
}
}   // namespace f4m_142072330

// @f4 0x142072870
namespace f4m_142072870 {
void FUN_142124340(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_142072870(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_142124340(auiArg0, auiArg1, auiArg2 | 0xffffffffffffffff);
	return auiArg0;
}
}   // namespace f4m_142072870

// @f4 0x142072a30
namespace f4m_142072a30 {
// src: Scaleform SDK (WeakPtr<C> compared with a raw pointer): resolves the weak pointer through its proxy (an
// object whose count dropped to 0 counts as null; a proxy whose object is gone is released and forgotten), then
// compares with the given pointer. Class names reasoned.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

struct Object142072a30
{
    void* vtable;       // 00
    int32_t RefCount;   // 08
};

// src: Scaleform SDK (WeakPtrProxy)
struct WeakPtrProxy142072a30
{
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }

    int32_t RefCount;              // 00
    Object142072a30* pObject;      // 08
};

// src: Scaleform SDK (WeakPtr<C>)
struct WeakPtr142072a30
{
    bool operator==(Object142072a30* p);

    WeakPtrProxy142072a30* pProxy;
};

bool WeakPtr142072a30::operator==(Object142072a30* p)
{
    Object142072a30* object = 0;
    if (pProxy) {
        if (pProxy->pObject) {
            object = pProxy->pObject;
            if (object->RefCount == 0)
                object = 0;
        } else {
            pProxy->Release();
            pProxy = 0;
        }
    }
    return object == p;
}

}   // Scaleform
}   // namespace f4m_142072a30

// @f4 0x142072cb0
namespace f4m_142072cb0 {
int FUN_142936c92(const char* a, const char* b, size_t count);

struct StringView_142072cb0
{
    const char* data;   // 0x00
    size_t length;      // 0x08
};

// src: PC_PDB_2019 0x142072cb0
bool FUN_142072cb0(const StringView_142072cb0& a, const StringView_142072cb0& b)
{
    return b.length == a.length &&
           (b.data == a.data ||
            (a.data && b.data && FUN_142936c92(a.data, b.data, a.length) == 0));
}
}   // namespace f4m_142072cb0
