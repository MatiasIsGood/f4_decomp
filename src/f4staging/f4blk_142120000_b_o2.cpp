// src/f4staging/f4blk_142120000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x14212b000
namespace f4m_14212b000 {
struct Object_1421275e0;

struct Allocator_14212b000 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* block);
};

extern Object_1421275e0* DAT_146577eb0;

struct RefBlock_14212b000 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Object_14212b000 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void FUN_14212b000(Object_14212b000* object)
{
    if (object->unk30 != 0)
        (*reinterpret_cast<Allocator_14212b000**>(&DAT_146577eb0))->Free((void*)object->unk30);

    RefBlock_14212b000* block28 = (RefBlock_14212b000*)(object->unk28 & ~(uint64_t)3);
    if (_InterlockedDecrement(&block28->refCount) == 0)
        (*reinterpret_cast<Allocator_14212b000**>(&DAT_146577eb0))->Free(block28);

    RefBlock_14212b000* block20 = (RefBlock_14212b000*)(object->unk20 & ~(uint64_t)3);
    if (_InterlockedDecrement(&block20->refCount) == 0)
        (*reinterpret_cast<Allocator_14212b000**>(&DAT_146577eb0))->Free(block20);
}
}   // namespace f4m_14212b000

// @f4 0x14212b070
namespace f4m_14212b070 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0x2f];
    unsigned char m70; // +0x70
};

extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eb9f38[];
extern unsigned char DAT_142eb9f48[];
extern unsigned char DAT_142eb9f50[];
extern unsigned char DAT_142eb9f78[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_14211e360(void*);
void FUN_14212ae30(void*);
void FUN_14212bd50(Object*);

void FUN_14212b070(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9f48;
    apArg1->m10 = DAT_142eb9f50;
    apArg1->m18 = DAT_142eb9f78;
    FUN_14212bd50(apArg1);
    FUN_14212ae30(&apArg1->m70);
    FUN_14211e360(&apArg1->m40);
    if (apArg1->m28 != 0)
    {
        FUN_14210ec90(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    apArg1->m18 = DAT_142eb9f38;
    apArg1->m10 = DAT_142eae6e8;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14212b070

// @f4 0x14212b0f0
namespace f4m_14212b0f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_14212f8e0(void*, void*);

void FUN_14212b0f0(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9f18;
    FUN_14212f8e0(apArg1->m18->m60, apArg1);
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb9f00;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14212b0f0

// @f4 0x14212b140
namespace f4m_14212b140 {
// src: PC_PDB_2019 0x14212b140

namespace Scaleform {
namespace GFx {

struct Heap {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void ReleaseInstance(void* object) = 0;
};

extern Heap* DAT_146577eb0;

struct RefObject {
    void* vtable;
    volatile long RefCount;
};

struct ExporterInfoImpl {
    char head[0x20];
    uintptr_t mFirst;
    uintptr_t mSecond;
    void* mThird;
    char tail[0x10];
};

struct MovieHeaderData {
    unsigned long FileLength;
    int Version;
    char pad0[8];
    float FrameRect[4];
    float FPS;
    unsigned int FrameCount;
    unsigned int SWFFlags;
    char pad1[4];
    ExporterInfoImpl mExporterInfo;

    ~MovieHeaderData();
};

MovieHeaderData::~MovieHeaderData() {
    void* plain = mExporterInfo.mThird;
    if (plain)
        DAT_146577eb0->ReleaseInstance(plain);

    RefObject* second = reinterpret_cast<RefObject*>(mExporterInfo.mSecond & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(&second->RefCount) == 0)
        DAT_146577eb0->ReleaseInstance(second);

    RefObject* first = reinterpret_cast<RefObject*>(mExporterInfo.mFirst & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(&first->RefCount) == 0)
        DAT_146577eb0->ReleaseInstance(first);
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14212b140

// @f4 0x14212b1b0
namespace f4m_14212b1b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    void* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_142128e20(void*);
void FUN_14212f8e0(void*, void*);

void FUN_14212b1b0(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        FUN_142128e20(apArg1->m40);
    }
    if (apArg1->m30 != 0)
    {
        FUN_14210ec90(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        FUN_142128e20(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        FUN_142128e20(apArg1->m20);
    }
    Object2* value = apArg1->m18;
    apArg1->m0 = DAT_142eb9f18;
    FUN_14212f8e0(value->m60, apArg1);
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb9f00;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14212b1b0

// @f4 0x14212b230
namespace f4m_14212b230 {
namespace Scaleform {

class SysAllocBase_14212b230 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

}

extern Scaleform::SysAllocBase_14212b230* DAT_146577eb0;

namespace Scaleform {

struct StringNode_14212b230 {
    char pad00[8];
    volatile long RefCount;     // 0x08
};

class String {
public:
    ~String() throw()
    {
        StringNode_14212b230* node = (StringNode_14212b230*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            DAT_146577eb0->Free(node);
    }
    uintptr_t pData;
};

namespace GFx {

class Stream
{
public:
    virtual ~Stream();
    char pad08[0x268];
};

struct HeapBuffer
{
    ~HeapBuffer() throw()
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
    void* p;
};

struct MovieHeaderData
{
    char pad00[0x50];
    String name;            // 0x50 (0x2d0)
    String path;            // 0x58 (0x2d8)
    HeapBuffer buffer;      // 0x60 (0x2e0)
    char pad68[0x18];
};

struct SWFProcessInfo
{
    ~SWFProcessInfo();

    Stream stream;                  // 0x000
    uint32_t FileStartPos;          // 0x270
    uint32_t FileEndPos;
    uint32_t NextActionBlock;
    uint32_t pad27c;
    MovieHeaderData Header;         // 0x280
    uint16_t FileAttributes;        // 0x300
};

// src: PC_PDB_2019 0x14212b230
SWFProcessInfo::~SWFProcessInfo()
{
}

} }
}   // namespace f4m_14212b230

// @f4 0x14212b2c0
namespace f4m_14212b2c0 {
struct IntArray_14212b2c0 {
    uint32_t* data;
    uint64_t size;
};

void FUN_14212f410(IntArray_14212b2c0* dest, uint64_t count);

IntArray_14212b2c0* FUN_14212b2c0(IntArray_14212b2c0* dest, IntArray_14212b2c0* source)
{
    FUN_14212f410(dest, source->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = source->data[i];
    }

    return dest;
}
}   // namespace f4m_14212b2c0

// @f4 0x14212b310
namespace f4m_14212b310 {
// src: PC_PDB_2019 0x14212b310

namespace Scaleform {

template <typename T, int SID>
struct AllocatorGH {};

struct ArrayDefaultPolicy {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayData {
    T* Data;
    size_t Size;

    void Resize(size_t newSize);
};

template <typename ArrayDataT>
class ArrayBase {
public:
    ArrayDataT Data;

    const ArrayBase& operator=(const ArrayBase& a) {
        Data.Resize(a.Data.Size);
        for (size_t i = 0; i < Data.Size; i++) {
            Data.Data[i] = a.Data.Data[i];
        }
        return *this;
    }
};

template const ArrayBase<ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>>&
ArrayBase<ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>>::operator=(
    const ArrayBase<ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>>& a);

} // namespace Scaleform
}   // namespace f4m_14212b310

// @f4 0x14212b370
namespace f4m_14212b370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_14212b370(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14212b370

// @f4 0x14212b3b0
namespace f4m_14212b3b0 {
struct RefTarget_14212b3b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct RefHolder_14212b3b0 {
    RefTarget_14212b3b0* target;
};

RefHolder_14212b3b0* FUN_14212b3b0(RefHolder_14212b3b0* holder, RefTarget_14212b3b0* value)
{
    RefTarget_14212b3b0* current = holder->target;
    if (current)
        current->unk10();
    holder->target = value;
    return holder;
}
}   // namespace f4m_14212b3b0

// @f4 0x14212b3f0
namespace f4m_14212b3f0 {
// src: PC_PDB_2019 0x14212b3f0
namespace Scaleform
{
	namespace GFx
	{
		class LoadProcess;
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::LoadProcess>;
}
}   // namespace f4m_14212b3f0

// @f4 0x14212b430
namespace f4m_14212b430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_14212b430(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14212b430

// @f4 0x14212b470
namespace f4m_14212b470 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_14212b470(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14212b470

// @f4 0x14212b4b0
namespace f4m_14212b4b0 {
// src: PC_PDB_2019 0x14212b4b0
namespace Scaleform
{
	namespace GFx
	{
		class MovieDataDef;
	}
	void FUN_142128e20(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_142128e20(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::MovieDataDef>;
}
}   // namespace f4m_14212b4b0

// @f4 0x14212b4f0
namespace f4m_14212b4f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421281b0(void*, void*);
void FUN_142128e20(void*);

void* FUN_14212b4f0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1421281b0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_142128e20(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14212b4f0

// @f4 0x14212b530
namespace f4m_14212b530 {
// src: PC_PDB_2019 0x14212b530
namespace Scaleform
{
	namespace GFx
	{
		class Resource;
	}
	void FUN_142128e20(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_142128e20(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::Resource>;
}
}   // namespace f4m_14212b530

// @f4 0x14212b7d0
namespace f4m_14212b7d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eb9f38[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14212b7d0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eb9f38;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14212b7d0

// @f4 0x14212b800
namespace f4m_14212b800 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_14212b800(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b800

// @f4 0x14212b840
namespace f4m_14212b840 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_14212b840(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b840

// @f4 0x14212b880
namespace f4m_14212b880 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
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
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;
void FUN_140003110(void*);
void FUN_14210ec90(void*, int);

void* FUN_14212b880(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8, apArg2);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b880

// @f4 0x14212b8e0
namespace f4m_14212b8e0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14212b070(void*, int);

void* FUN_14212b8e0(void* apArg1, int apArg2)
{
    FUN_14212b070(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b8e0

// @f4 0x14212b920
namespace f4m_14212b920 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_14212f8e0(void*, void*);

void* FUN_14212b920(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb9f18;
    FUN_14212f8e0(apArg1->m18->m60, apArg1);
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb9f00;
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b920

// @f4 0x14212b990
namespace f4m_14212b990 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14212b1b0(void*, int);

void* FUN_14212b990(void* apArg1, int apArg2)
{
    FUN_14212b1b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b990

// @f4 0x14212b9d0
namespace f4m_14212b9d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb9f00[];
void FUN_14210ead0(Object*, int);

void* FUN_14212b9d0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb9f00;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14212b9d0

// @f4 0x14212ba30
namespace f4m_14212ba30 {
// src: PC_PDB_2019 0x14212ba30
// Scaleform/GFx/GFx_LoaderImpl.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
    }

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace GFx
    {
        class State : public RefCountImplCore
        {
        public:
            enum StateType
            {
                State_None
            };

            StateType SType;
        };

        class StateBagImpl
        {
        public:
            struct StatePtr
            {
                State* pState;
            };

            struct StatePtrHashOp
            {
                UPInt operator()(const StatePtr& p) const { return (UPInt)p.pState->SType; }
            };
        };
    }
}

typedef Scaleform::GFx::StateBagImpl::StatePtr NodeType;
typedef Scaleform::HashSetBase<NodeType, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<NodeType, 2>,
                               Scaleform::HashsetCachedEntry<NodeType, Scaleform::GFx::StateBagImpl::StatePtrHashOp> > HashSetType;

template <>
void HashSetType::Assign(void* pmemAddr, const SelfType& src)
{
    Clear();
    if (src.IsEmpty() == false)
    {
        SetCapacity(pmemAddr, src.GetSize());

        ConstIterator it;
        for (it = src.Begin(); it != src.End(); ++it)
        {
            Add(pmemAddr, *it);
        }
    }
}
}   // namespace f4m_14212ba30

// @f4 0x14212be30
namespace f4m_14212be30 {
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

void FUN_14212be30(Object* object)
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
}   // namespace f4m_14212be30

// @f4 0x14212be90
namespace f4m_14212be90 {
struct Object_1421275e0;

struct MemoryManagerVtbl_14212be90;

struct MemoryManager_14212be90
{
    MemoryManagerVtbl_14212be90* vtbl;
};

struct MemoryManagerVtbl_14212be90
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_14212be90* self, void* block);
};

struct RefCountedBlock_14212be90
{
    uint64_t unk00;
    long refCount;
};

struct Handle_14212be90
{
    uint64_t marker;
    uint64_t unk08;
    RefCountedBlock_14212be90* block;
    void* child;
};

extern Object_1421275e0* DAT_146577eb0;

void FUN_14210ec90(void* ptr);

void FUN_14212be90(Handle_14212be90* handle)
{
    void* child = handle->child;
    if (child != 0)
        FUN_14210ec90(child);

    RefCountedBlock_14212be90* block = (RefCountedBlock_14212be90*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<MemoryManager_14212be90**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<MemoryManager_14212be90**>(&DAT_146577eb0)), block);

    handle->marker = 0xfffffffffffffffe;
}
}   // namespace f4m_14212be90
