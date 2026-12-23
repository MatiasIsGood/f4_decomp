// src/f4staging/f4blk_142200000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142201070
namespace f4m_142201070 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_142201070(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142201070

// @f4 0x1422010d0
namespace f4m_1422010d0 {
extern const unsigned char DAT_142ecaa68[];
extern const unsigned char DAT_142ecaa78[];
extern const unsigned char DAT_142ecaa90[];
extern unsigned __int64 DAT_146577eb0;

extern "C" void FUN_14210ec90(void* p);
extern "C" void FUN_14210ebf0(void* p);
extern "C" void FUN_1422fc1a0(void* p);
extern "C" void FUN_14203f5b0(void* p);
extern "C" void FUN_14203fc30(void* p);
extern "C" void FUN_142040300(void* p);
extern "C" void FUN_14212b230(void* p);
extern "C" void FUN_14212b0f0(void* p);

struct HeapVtable {
    char reserved00[0x60];
    void (*freeMemory)(void* heap, void* block);
};

struct HeapObject {
    HeapVtable* vftable;
};

static void freeBlock(void* block)
{
    HeapObject* heap = *(HeapObject**)&DAT_146577eb0;
    ((HeapVtable*)heap->vftable)->freeMemory(heap, block);
}

struct GFxArray {
    void* data;
    char reserved08[0x10];
    ~GFxArray() {
        if (data)
            freeBlock(data);
    }
};

struct LoadUpdateSync {
    char reserved00[0x10];
    char mMutex[0x28];
    char waitCondition[8];
    bool loadFinished;
    char reserved41[7];
};

struct Ptr {
    void* pObject;
    Ptr(void* p) : pObject(p) {
        if (p)
            FUN_14210ebf0(p);
    }
    void Release() {
        void* p = pObject;
        if (p)
            FUN_14210ec90(p);
        pObject = nullptr;
    }
    ~Ptr() {
        if (pObject)
            FUN_14210ec90(pObject);
    }
};

struct LoadTaskData {
    char reserved00[0xf8];
    Ptr pFrameUpdate;
};

struct LoadProcessObj {
    void* loaderTaskVftable;
    char reserved08[0x18];
    void* logBaseVftable;
    char reserved28[8];
    Ptr pBindProcess;
    Ptr pLoadData;
    char reserved40[0x10];
    char processInfo[0x310];
    Ptr pJpegTables;
    char reserved368[0x60];
    GFxArray frameTags[2];
    GFxArray initActionTags;
};

void FUN_1422010d0(LoadProcessObj* self)
{
    self->loaderTaskVftable = (void*)DAT_142ecaa78;
    self->logBaseVftable = (void*)DAT_142ecaa90;

    {
        self->pJpegTables.Release();

        Ptr frameUpdate(((LoadTaskData*)self->pLoadData.pObject)->pFrameUpdate.pObject);

        FUN_1422fc1a0(&self->processInfo);
        self->pLoadData.Release();
        self->pBindProcess.Release();

        if (frameUpdate.pObject) {
            LoadUpdateSync* sync = (LoadUpdateSync*)frameUpdate.pObject;
            FUN_14203f5b0(sync->mMutex);
            sync->loadFinished = true;
            FUN_14203fc30(sync->waitCondition);
            FUN_142040300(sync->mMutex);
        }
    }

    {
        struct OI { char pad[0x18]; void* data; }* ov = (struct OI*)((char*)self + 0x3e0);
        if (ov->data) freeBlock(ov->data);
    }
    {
        GFxArray* array = &self->frameTags[2];
        for (int i = 1; i >= 0; --i) {
            void* data = (--array)->data;
            if (data)
                freeBlock(data);
        }
    }

    self->pJpegTables.~Ptr();
    FUN_14212b230(&self->processInfo);
    self->pLoadData.~Ptr();
    self->pBindProcess.~Ptr();

    self->logBaseVftable = (void*)DAT_142ecaa68;

    FUN_14212b0f0(self);
}
}   // namespace f4m_1422010d0

// @f4 0x142201230
namespace f4m_142201230 {
struct Object2
{
    void* m0;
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

struct Object4
{
    void* m0;
    int m8;
};

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    unsigned __int64 m80;
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ecaa60[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_142128e20(void*);

void FUN_142201230(Object* apArg1)
{
    apArg1->m0 = DAT_142ecaa60;
    unsigned __int64 value2 = (&apArg1->m80)[0];
    void* value3 = (uint8_t*)apArg1->m78 + (value2 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value2;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            FUN_142128e20(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    if (apArg1->m78 != 0)
    {
        DAT_146577eb0->vf12(apArg1->m78);
    }
    Object4* sub = (Object4*)(((unsigned __int64)apArg1->m68) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if (apArg1->m60 != 0)
    {
        FUN_14210ec90(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        FUN_14210ec90(apArg1->m58);
    }
    if (apArg1->m50 != 0)
    {
        FUN_14210ec90(apArg1->m50);
    }
    if (apArg1->m48 != 0)
    {
        FUN_14210ec90(apArg1->m48);
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    if (apArg1->m38 != 0)
    {
        FUN_14210ec90(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        FUN_14210ec90(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        FUN_14210ec90(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142201230

// @f4 0x142201360
namespace f4m_142201360 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_142201360(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        FUN_14210ec90(apArg1->m48);
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    if (apArg1->m38 != 0)
    {
        FUN_14210ec90(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        FUN_14210ec90(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        FUN_14210ec90(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142201360

// @f4 0x142201410
namespace f4m_142201410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void FUN_14210ead0(void*);

void FUN_142201410(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2();
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142201410

// @f4 0x142201440
namespace f4m_142201440 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_142201440(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 3;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142201440

// @f4 0x1422014a0
namespace f4m_1422014a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422014a0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422014a0

// @f4 0x1422014e0
namespace f4m_1422014e0 {
// src: PC_PDB_2019 0x1422014e0
namespace Scaleform
{
	namespace GFx
	{
		class FileOpener;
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

	template class Ptr<GFx::FileOpener>;
}
}   // namespace f4m_1422014e0

// @f4 0x142201520
namespace f4m_142201520 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201520(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201520

// @f4 0x142201560
namespace f4m_142201560 {
// src: PC_PDB_2019 0x142201560

namespace Scaleform
{
namespace GFx
{
class FontCompactorParams
{
public:
    void FUN_14210ec90() const;
};
}

template <typename T>
class Ptr
{
public:
    const Ptr& operator=(T& src)
    {
        if (pObject)
            pObject->FUN_14210ec90();
        pObject = &src;
        return *this;
    }

    T* pObject;
};

template class Ptr<GFx::FontCompactorParams>;
}
}   // namespace f4m_142201560

// @f4 0x1422015a0
namespace f4m_1422015a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422015a0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422015a0

// @f4 0x1422015e0
namespace f4m_1422015e0 {
// src: PC_PDB_2019 0x1422015e0
namespace Scaleform
{
	namespace GFx
	{
		class FontPackParams;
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

	template class Ptr<GFx::FontPackParams>;
}
}   // namespace f4m_1422015e0

// @f4 0x142201620
namespace f4m_142201620 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201620(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201620

// @f4 0x142201660
namespace f4m_142201660 {
// src: PC_PDB_2019 0x142201660
namespace Scaleform
{
	namespace GFx
	{
		class ImageCreator;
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

	template class Ptr<GFx::ImageCreator>;
}
}   // namespace f4m_142201660

// @f4 0x1422016a0
namespace f4m_1422016a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422016a0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422016a0

// @f4 0x1422016e0
namespace f4m_1422016e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422016e0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422016e0

// @f4 0x142201720
namespace f4m_142201720 {
// src: PC_PDB_2019 0x142201720
namespace Scaleform
{
	namespace GFx
	{
		class ImagePackParamsBase;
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

	template class Ptr<GFx::ImagePackParamsBase>;
}
}   // namespace f4m_142201720

// @f4 0x142201760
namespace f4m_142201760 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201760(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201760

// @f4 0x1422017a0
namespace f4m_1422017a0 {
// src: PC_PDB_2019 0x1422017a0
namespace Scaleform
{
	namespace GFx
	{
		class ImportVisitor;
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

	template class Ptr<GFx::ImportVisitor>;
}
}   // namespace f4m_1422017a0

// @f4 0x1422017e0
namespace f4m_1422017e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422017e0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422017e0

// @f4 0x142201820
namespace f4m_142201820 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201820(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201820

// @f4 0x142201860
namespace f4m_142201860 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201860(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201860

// @f4 0x1422018a0
namespace f4m_1422018a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422018a0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422018a0

// @f4 0x1422018e0
namespace f4m_1422018e0 {
namespace Scaleform {
namespace GFx { class MovieDefBindStates; }
void FUN_14210ec90(void* obj) throw();

template<class T> class Ptr
{
public:
    const Ptr<T>& operator=(T& src);
    T* pObject;
};
}

// src: PC_PDB_2019 0x1422018e0
template<>
const Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>& Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::operator=(Scaleform::GFx::MovieDefBindStates& src)
{
    if (pObject)
        FUN_14210ec90(pObject);
    pObject = &src;
    return *this;
}
}   // namespace f4m_1422018e0

// @f4 0x142201920
namespace f4m_142201920 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201920(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201920

// @f4 0x142201960
namespace f4m_142201960 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201960(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201960

// @f4 0x1422019a0
namespace f4m_1422019a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422019a0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422019a0

// @f4 0x1422019e0
namespace f4m_1422019e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422019e0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422019e0

// @f4 0x142201a20
namespace f4m_142201a20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201a20(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201a20

// @f4 0x142201a60
namespace f4m_142201a60 {
// src: PC_PDB_2019 0x142201a60
namespace Scaleform
{
	namespace GFx
	{
		class URLBuilder;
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

	template class Ptr<GFx::URLBuilder>;
}
}   // namespace f4m_142201a60

// @f4 0x142201aa0
namespace f4m_142201aa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201aa0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201aa0

// @f4 0x142201ae0
namespace f4m_142201ae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142201ae0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142201ae0

// @f4 0x142201b20
namespace f4m_142201b20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};


void* FUN_142201b20(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2->m8);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142201b20

// @f4 0x142201c30
namespace f4m_142201c30 {
void FUN_140003110(void *object);

extern void *DAT_142ecaa68;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142201c30(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ecaa68;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142201c30

// @f4 0x142201c60
namespace f4m_142201c60 {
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

void* FUN_142201c60(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201c60

// @f4 0x142201ca0
namespace f4m_142201ca0 {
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

void* FUN_142201ca0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201ca0

// @f4 0x142201ce0
namespace f4m_142201ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca9d8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142201ce0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca9d8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142201ce0

// @f4 0x142201d10
namespace f4m_142201d10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca9d8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142201d10(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca9d8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142201d10

// @f4 0x142201d40
namespace f4m_142201d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca9d8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142201d40(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca9d8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142201d40

// @f4 0x142201d70
namespace f4m_142201d70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca9d8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142201d70(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca9d8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142201d70

// @f4 0x142201da0
namespace f4m_142201da0 {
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

void* FUN_142201da0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201da0

// @f4 0x142201de0
namespace f4m_142201de0 {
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
void FUN_1422010d0(void*, int);

void* FUN_142201de0(void* apArg1, int apArg2)
{
    FUN_1422010d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201de0

// @f4 0x142201e20
namespace f4m_142201e20 {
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
void FUN_142201230(void*, int);

void* FUN_142201e20(void* apArg1, int apArg2)
{
    FUN_142201230(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201e20

// @f4 0x142201e60
namespace f4m_142201e60 {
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
void FUN_142201360(void*, int);

void* FUN_142201e60(void* apArg1, int apArg2)
{
    FUN_142201360(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201e60

// @f4 0x142201ea0
namespace f4m_142201ea0 {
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
void FUN_14206c200(void*, int);

void* FUN_142201ea0(void* apArg1, int apArg2)
{
    FUN_14206c200(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201ea0

// @f4 0x142201ee0
namespace f4m_142201ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca9d8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142201ee0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca9d8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142201ee0

// @f4 0x142201f10
namespace f4m_142201f10 {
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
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
void FUN_14210ead0(void*);

void* FUN_142201f10(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2(apArg2);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142201f10
