// src/f4staging/f4blk_140d20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x140d2a230
namespace f4m_140d2a230 {
struct RefCounted {
    virtual void DeleteThis(int);
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142d3b7a8[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145a73d50[];

__int64 FUN_140d298d0(__int64) throw();
unsigned char FUN_140d32380(__int64, __int64);
int FUN_141b66da0(__int64, __int64);

__int64 FUN_140d2a230(__int64 a0)
{
    __int64 zero;
    union {
    RefCounted* item;
    unsigned char pad_1[4]; };
    long refs;
    
    RefCounted** p;
    int i;
    

    zero = 0;
    *(__int64*)(((char*)a0)) = (__int64)DAT_142d3b7a8;

    unsigned char popped;

    do {
        item = (RefCounted*)zero;
        popped = FUN_140d32380(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 0x30));
            if (refs == 0)
                item->DeleteThis(1);
        }
    } while (popped != 0);
    __int64 coll;

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        FUN_141b66da0(coll, a0);

    FUN_140d298d0(a0 + 0xe88);

    p = (RefCounted**)((char*)a0 + 0x280);
    i = 63;
    do {
        RefCounted* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 0x30));
            if (refs == 0)
                obj->DeleteThis(1);
        }
    } while (--i >= 0);
    __int64 vt;

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145a73d50 = zero;
    *(__int64*)((char*)a0) = vt;
    return vt;
}
}   // namespace f4m_140d2a230

// @f4 0x140d2a620
namespace f4m_140d2a620 {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void FUN_140d2a620(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace f4m_140d2a620

// @f4 0x140d2a680
namespace f4m_140d2a680 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// Sixty-four reference-counted pointers; FUN_140d2a680 releases them last to first.
struct PointerArray64
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void FUN_140d2a680();
};

void PointerArray64::FUN_140d2a680()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a680

// @f4 0x140d2a6d0
namespace f4m_140d2a6d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixteen reference-counted pointers; FUN_140d2a6d0 releases them last to first.
struct PointerArray16
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void FUN_140d2a6d0();
};

void PointerArray16::FUN_140d2a6d0()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a6d0

// @f4 0x140d2a720
namespace f4m_140d2a720 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two thousand and forty-eight reference-counted pointers; FUN_140d2a720 releases them last to first.
struct PointerArray2048
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void FUN_140d2a720();
};

void PointerArray2048::FUN_140d2a720()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a720

// @f4 0x140d2a770
namespace f4m_140d2a770 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; FUN_140d2a770 releases them last to first.
struct PointerArray64B
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void FUN_140d2a770();
};

void PointerArray64B::FUN_140d2a770()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a770

// @f4 0x140d2a7c0
namespace f4m_140d2a7c0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; FUN_140d2a7c0 releases them last to first.
struct CountAt30PointerArray64
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void FUN_140d2a7c0();
};

void CountAt30PointerArray64::FUN_140d2a7c0()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a7c0

// @f4 0x140d2a810
namespace f4m_140d2a810 {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void FUN_140d2a810(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace f4m_140d2a810

// @f4 0x140d2a860
namespace f4m_140d2a860 {
extern "C" {
void FUN_1401bdc10(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_140d2a860(void** arr)
{
    void** cur = arr + 0x40;
    for (int32_t i = 0x3f; i >= 0; --i) {
        --cur;
        long* p = static_cast<long*>(*cur);
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_1401bdc10(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, 0);
        }
    }
}
}   // namespace f4m_140d2a860

// @f4 0x140d2a8e0
namespace f4m_140d2a8e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; FUN_140d2a8e0 releases them last to first.
struct PointerArray64C
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void FUN_140d2a8e0();
};

void PointerArray64C::FUN_140d2a8e0()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a8e0

// @f4 0x140d2a930
namespace f4m_140d2a930 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two thousand and forty-eight reference-counted pointers; FUN_140d2a930 releases them last to first.
struct PointerArray2048B
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void FUN_140d2a930();
};

void PointerArray2048B::FUN_140d2a930()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a930

// @f4 0x140d2a980
namespace f4m_140d2a980 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixteen reference-counted pointers; FUN_140d2a980 releases them last to first.
struct PointerArray16B
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void FUN_140d2a980();
};

void PointerArray16B::FUN_140d2a980()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a980

// @f4 0x140d2a9d0
namespace f4m_140d2a9d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Sixty-four reference-counted pointers; FUN_140d2a9d0 releases them last to first.
struct PointerArray64D
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void FUN_140d2a9d0();
};

void PointerArray64D::FUN_140d2a9d0()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2a9d0

// @f4 0x140d2aa20
namespace f4m_140d2aa20 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; FUN_140d2aa20 releases them last to first.
struct CountAt30PointerArray64B
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void FUN_140d2aa20();
};

void CountAt30PointerArray64B::FUN_140d2aa20()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140d2aa20

// @f4 0x140d2aa90
namespace f4m_140d2aa90 {
struct RefCounted_140d2aa90
{
    virtual void unk00();
    virtual void unk08();
    long refCount;                          
};

struct SubObject_140d2aa90
{
    uint64_t unk00;                         
};

struct EffectQueue_140d2aa90
{
    void* vtable;                           
    uint8_t unk08Data[0x78];                
    RefCounted_140d2aa90* entries[2048];    
    uint8_t unk4080[0x10408];               
    SubObject_140d2aa90 subObject;          
};

extern uint8_t DAT_142d3b748;

extern "C" void FUN_140d296b0(void* object);

void FUN_140d2aa90(EffectQueue_140d2aa90* queue)
{
    queue->vtable = &DAT_142d3b748;
    FUN_140d296b0(&queue->subObject);

    RefCounted_140d2aa90** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        RefCounted_140d2aa90* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->unk08();
        }
    }
}
}   // namespace f4m_140d2aa90

// @f4 0x140d2ab60
namespace f4m_140d2ab60 {
// src: PDB 1.10.155
void FUN_140d29330(void* object);

// src: PDB 1.10.155
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::~QueueWithOverflow
void FUN_140d2ab60(void* self) {
    char* base = (char*)self;
    FUN_140d29330(base + 0xe08);

    void** item = (void**)(base + 0x200);
    for (int i = 63; i >= 0; --i) {
        --item;
        void* ptr = *item;
        if (ptr != 0) {
            long* refCount = (long*)ptr + 2;
            if (_InterlockedDecrement(refCount) == 0) {
                (*(void (__fastcall***)(void*, __int64))ptr)[0](ptr, 1);
            }
        }
    }
}
}   // namespace f4m_140d2ab60

// @f4 0x140d2abc0
namespace f4m_140d2abc0 {
// FUN_140d2abc0: runs FUN_140d29450 on its part at +0xE08, then FUN_140d2a860 on itself.
// src: reasoned (name unknown)
struct Inner_140d2abc0 {
    uint64_t unk00;  // 00

    void FUN_140d29450();
};

struct Object_140d2abc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner_140d2abc0 part;  // E08

    void FUN_140d2a860();
    void FUN_140d2abc0();
};

void Object_140d2abc0::FUN_140d2abc0()
{
    part.FUN_140d29450();
    FUN_140d2a860();
}
}   // namespace f4m_140d2abc0

// @f4 0x140d2ac50
namespace f4m_140d2ac50 {
// A reference-counted object: virtual table at +0x00, atomic count at +0x08,
// second virtual slot releases the object.  src: reasoned name (layout shared
// with the engine's other counted objects and the virtual-call ABI).
struct RefCounted {
    virtual void Retain();
    virtual void Release();
    volatile long refCount;
};

void FUN_140d296b0(void* subObject);

// Owner of sixteen reference-counted slots at +0x00; its nested container at
// +0x688 is cleared before the slots are released.  src: reasoned name.
struct Owner {
    RefCounted* slots[16];

    void releaseAll();
};

void Owner::releaseAll()
{
    FUN_140d296b0(reinterpret_cast<uint8_t*>(this) + 0x688);
    RefCounted** end = slots + 16;
    for (int i = 15; i >= 0; --i)
    {
        RefCounted* obj = *--end;
        if (obj)
        {
            long remaining = _InterlockedDecrement(&obj->refCount);
            if (remaining == 0)
                obj->Release();
        }
    }
}
}   // namespace f4m_140d2ac50

// @f4 0x140d2ad60
namespace f4m_140d2ad60 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_140d2ad60 {
public:
    virtual ~RefObject_140d2ad60();
    char pad[0x30 - 8];
    long refCount;      // 0x30
};

struct Holder_140d2ad60 {
    RefObject_140d2ad60* items[64];     // 0x000
    char pad[0xe08 - 0x200];
    char tail[8];                       // 0xe08
};

void FUN_140d298d0(void* tail) throw();

void FUN_140d2ad60(Holder_140d2ad60* self)
{
    FUN_140d298d0(self->tail);
    RefObject_140d2ad60** p = self->items + 64;
    for (int i = 63; i >= 0; --i) {
        --p;
        RefObject_140d2ad60* obj = *p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            delete obj;
    }
}
}   // namespace f4m_140d2ad60

// @f4 0x140d2ade0
namespace f4m_140d2ade0 {
struct RefCounted_140d2ade0
{
    virtual void unk00();
    virtual void unk08();
    long refCount;                          
};

struct SubObject_140d2ade0
{
    uint64_t unk00;                         
};

struct EffectQueue_140d2ade0
{
    void* vtable;                           
    uint8_t unk08Data[0x78];                
    RefCounted_140d2ade0* entries[2048];    
    uint8_t unk4080[0x10408];               
    SubObject_140d2ade0 subObject;          
};

extern uint8_t DAT_142d3b748;

extern "C" void FUN_140d296b0(void* object);

void FUN_140d2ade0(EffectQueue_140d2ade0* queue)
{
    queue->vtable = &DAT_142d3b748;
    FUN_140d296b0(&queue->subObject);

    RefCounted_140d2ade0** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        RefCounted_140d2ade0* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->unk08();
        }
    }
}
}   // namespace f4m_140d2ade0

// @f4 0x140d2aed0
namespace f4m_140d2aed0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class IGCQueue;

class QueueArray_140d2aed0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void Clear() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    ~QueueArray_140d2aed0() throw() { Clear(); }
};

class IDDQueueCollection;
extern IDDQueueCollection* DAT_145a73d10;   // IDDQueueCollection::pInstance

template <class T>
class BSTSingletonExplicit
{
public:
    ~BSTSingletonExplicit() throw() { DAT_145a73d10 = 0; }
};

// src: RTTI
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    virtual ~IDDQueueCollection() throw();

    QueueArray_140d2aed0 QueuesToPumpA;
};

// src: PC_PDB_2019 0x140d2aed0
IDDQueueCollection::~IDDQueueCollection() throw()
{
    QueuesToPumpA.Clear();
}
}   // namespace f4m_140d2aed0

// @f4 0x140d2af90
namespace f4m_140d2af90 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140d2af90(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140d2af90

// @f4 0x140d2afd0
namespace f4m_140d2afd0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140d2afd0(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140d2afd0
